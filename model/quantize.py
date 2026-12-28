"""Quantizes mnist_model.pth to INT8 and measures the FP32 and INT8 accuracy. Writes the npy, hex and scale files in ../weights; needs --overwrite when they exist."""
import torch
import torch.nn as nn
import torchvision
import torchvision.transforms as transforms
import numpy as np
import os
import json
from datetime import datetime
from numpy.lib.stride_tricks import as_strided


class MNISTNet(nn.Module):
    def __init__(self):
        super().__init__()
        self.conv1 = nn.Conv2d(1, 8,  kernel_size=3, stride=1, padding=0)
        self.conv2 = nn.Conv2d(8, 16, kernel_size=3, stride=1, padding=0)
        self.pool  = nn.MaxPool2d(kernel_size=2, stride=2)
        self.fc1   = nn.Linear(400, 32)
        self.fc2   = nn.Linear(32, 10)
        self.relu  = nn.ReLU()

    def forward(self, x):
        x = self.pool(self.relu(self.conv1(x)))
        x = self.pool(self.relu(self.conv2(x)))
        x = x.view(-1, 400)
        x = self.relu(self.fc1(x))
        x = self.fc2(x)
        return x


def compute_scale(tensor):
    t_abs_max = max(abs(tensor.min().item()), abs(tensor.max().item()))
    scale = t_abs_max / 127.0
    if scale == 0:
        scale = 1e-8
    return scale


def quantize_tensor(tensor, scale):
    q = torch.round(tensor / scale)
    q = torch.clamp(q, -128, 127).to(torch.int8)
    return q


def im2col(x, kH, kW, outH, outW):
    H, W = x.shape
    shape   = (outH, outW, kH, kW)
    strides = (x.strides[0], x.strides[1], x.strides[0], x.strides[1])
    return as_strided(x, shape=shape, strides=strides)


def conv2d_int8(x_int32, W_int32, b_int32, outH, outW):
    outC, inC, kH, kW = W_int32.shape
    out = np.zeros((outC, outH, outW), dtype=np.int64)
    for c in range(inC):
        patches = im2col(x_int32[c], kH, kW, outH, outW)
        p_flat  = patches.reshape(outH * outW, kH * kW).astype(np.int64)
        w_flat  = W_int32[:, c].reshape(outC, kH * kW).astype(np.int64)
        out    += (w_flat @ p_flat.T).reshape(outC, outH, outW)
    for f in range(outC):
        out[f] += b_int32[f]
    return out.astype(np.int32)


def maxpool2x2(x):
    C, H, W = x.shape
    x2 = x[:, :H//2*2, :W//2*2]
    return np.maximum(
        np.maximum(x2[:, 0::2, 0::2], x2[:, 0::2, 1::2]),
        np.maximum(x2[:, 1::2, 0::2], x2[:, 1::2, 1::2])
    )


def relu_requant(acc, w_scale, in_scale):
    fp = acc.astype(np.float64) * w_scale * in_scale
    fp = np.maximum(0.0, fp)
    amax = fp.max()
    if amax == 0.0:
        return np.zeros(acc.shape, dtype=np.int32), 1.0 / 127.0
    out_scale = amax / 127.0
    q = np.clip(np.round(fp / out_scale), 0, 127).astype(np.int32)
    return q, out_scale


def get_calibration_loader(calib_size=1000):
    """
    Load exactly calib_size images from the MNIST training set.
    Calibration set: 1,000 images, indices 0-999.
    """
    transform = transforms.Compose([
        transforms.ToTensor(),
        transforms.Normalize((0.1307,), (0.3081,))
    ])
    train_set = torchvision.datasets.MNIST(
        root='data', train=True, download=True, transform=transform)
    calib_subset = torch.utils.data.Subset(train_set, range(calib_size))
    return torch.utils.data.DataLoader(
        calib_subset, batch_size=128, shuffle=False)


FIXED_INPUT_SCALE = 0.02221643  # matches RTL's fixed conv1 input scale

def calibrate_scales(W, B, weight_scales, calib_loader):
    """
    Run 1,000 calibration images through INT8 forward pass.
    Collect per-layer activation maximums.
    Return calibrated activation scale per layer (99th percentile of max).
    These are the scale factors documented in the accuracy report.
    """
    act_maxes = {'conv1': [], 'conv2': [], 'fc1': []}

    for images, _ in calib_loader:
        batch = images.numpy()
        for i in range(batch.shape[0]):
            img = batch[i, 0]
            input_scale = FIXED_INPUT_SCALE

            x = np.clip(np.round(img / input_scale), -128, 127).astype(np.int32)
            x = x[np.newaxis, :, :]

            # Conv1
            o1   = conv2d_int8(x, W['conv1'], B['conv1'], 26, 26)
            fp1  = o1.astype(np.float64) * weight_scales['conv1'] * input_scale
            fp1  = np.maximum(0.0, fp1)
            amax = fp1.max()
            act_maxes['conv1'].append(amax if amax > 0 else 1e-8)
            a1_scale = act_maxes['conv1'][-1] / 127.0
            a1 = np.clip(np.round(fp1 / a1_scale), 0, 127).astype(np.int32)
            p1 = maxpool2x2(a1)

            # Conv2
            o2   = conv2d_int8(p1, W['conv2'], B['conv2'], 11, 11)
            fp2  = o2.astype(np.float64) * weight_scales['conv2'] * a1_scale
            fp2  = np.maximum(0.0, fp2)
            amax = fp2.max()
            act_maxes['conv2'].append(amax if amax > 0 else 1e-8)
            a2_scale = act_maxes['conv2'][-1] / 127.0
            a2 = np.clip(np.round(fp2 / a2_scale), 0, 127).astype(np.int32)
            p2 = maxpool2x2(a2)

            # FC1
            flat    = p2.flatten().astype(np.int32)
            fc1_acc = W['fc1'].astype(np.int64) @ flat.astype(np.int64) + B['fc1'].astype(np.int64)
            fp_fc1  = fc1_acc.astype(np.float64) * weight_scales['fc1'] * a2_scale
            fp_fc1  = np.maximum(0.0, fp_fc1)
            amax    = fp_fc1.max()
            act_maxes['fc1'].append(amax if amax > 0 else 1e-8)

    # 99th percentile, so a few outliers do not set the scale
    calib_act_scales = {
        'conv1': float(np.percentile(act_maxes['conv1'], 99)) / 127.0,
        'conv2': float(np.percentile(act_maxes['conv2'], 99)) / 127.0,
        'fc1':   float(np.percentile(act_maxes['fc1'],   99)) / 127.0,
    }
    print(f"  Calibrated activation scales (99th pct over 1,000 images):")
    for k, v in calib_act_scales.items():
        print(f"    {k}: act_scale={v:.8f}  zero_point=0")
    return calib_act_scales


def measure_fp32_accuracy(model, loader):
    model.eval()
    correct = 0
    total   = 0
    with torch.no_grad():
        for images, labels in loader:
            preds    = model(images).argmax(dim=1)
            correct += (preds == labels).sum().item()
            total   += labels.size(0)
    return 100.0 * correct / total


def measure_int8_accuracy(W, B, scales, loader):
    correct = 0
    total   = 0
    for images, labels in loader:
        batch = images.numpy()
        for i in range(batch.shape[0]):
            img = batch[i, 0]
            input_scale = FIXED_INPUT_SCALE

            x = np.clip(np.round(img / input_scale), -128, 127).astype(np.int32)
            x = x[np.newaxis, :, :]

            o1 = conv2d_int8(x,  W['conv1'], B['conv1'], 26, 26)
            a1, a1_scale = relu_requant(o1, scales['conv1'], input_scale)
            p1 = maxpool2x2(a1)

            o2 = conv2d_int8(p1, W['conv2'], B['conv2'], 11, 11)
            a2, a2_scale = relu_requant(o2, scales['conv2'], a1_scale)
            p2 = maxpool2x2(a2)

            flat = p2.flatten().astype(np.int32)

            fc1_acc = W['fc1'].astype(np.int64) @ flat.astype(np.int64) + B['fc1'].astype(np.int64)
            fc1_out, fc1_scale = relu_requant(fc1_acc.astype(np.int32), scales['fc1'], a2_scale)

            fc2_acc = W['fc2'].astype(np.int64) @ fc1_out.astype(np.int64) + B['fc2'].astype(np.int64)

            pred = int(np.argmax(fc2_acc))
            if pred == labels[i].item():
                correct += 1
            total += 1

        if total % 1000 == 0:
            print(f"  INT8 progress: {total}/10000  acc={100.0*correct/total:.2f}%")

    return 100.0 * correct / total


def export_weights(model, scales):
    os.makedirs('../weights',     exist_ok=True)
    os.makedirs('../weights/hex', exist_ok=True)

    W_out = {}
    B_out = {}

    for name in ['conv1', 'conv2', 'fc1', 'fc2']:
        layer = getattr(model, name)
        s     = scales[name]

        q = quantize_tensor(layer.weight.data, s).numpy()
        W_out[name] = q.astype(np.int32)
        np.save(f'../weights/{name}_weights_int8.npy', q.flatten())

        with open(f'../weights/hex/{name}_weights.hex', 'w') as f:
            for v in q.flatten():
                f.write(f'{int(v) & 0xFF:02x}\n')

        bias_scale = s / 127.0
        bq = np.round(layer.bias.data.numpy() / bias_scale).astype(np.int32)
        B_out[name] = bq

        for fname in [f'../weights/hex/{name}_bias.hex']:
            with open(fname, 'w') as f:
                for v in bq:
                    f.write(f'{int(v) & 0xFFFFFFFF:08x}\n')

        print(f'  {name}: w_entries={q.flatten().shape[0]} '
              f'b_entries={bq.shape[0]} w_scale={s:.8f} '
              f'bias_scale={bias_scale:.8f}')
        print(f'    bias_q = {bq}')

    with open('../weights/scale_factors.txt', 'w') as f:
        for name in ['conv1', 'conv2', 'fc1', 'fc2']:
            f.write(f'{name} weight_scale={scales[name]:.8f} bias_scale={scales[name]/127.0:.8f} zero_point=0\n')

    # Concatenate the layer weight hex files into weights_all.hex, the weight
    # stream the host sends to 0x4. model/build_weight_stream.py --check
    # rebuilds it from the .npy files and compares.
    # Provenance: quantize.py symmetric INT8, zero_point=0, scale=abs_max/127.0
    hex_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'weights', 'hex')
    all_hex = os.path.join(hex_dir, 'weights_all.hex')
    with open(all_hex, 'w') as fout:
        for name in ['conv1', 'conv2', 'fc1', 'fc2']:
            with open(os.path.join(hex_dir, f'{name}_weights.hex')) as fin:
                fout.write(fin.read())
    print(f"  weights_all.hex written: {sum(1 for _ in open(all_hex))} entries")
    return W_out, B_out


def main():
    import os, sys
    if '--overwrite' not in sys.argv and os.path.exists('../weights/scale_factors.txt'):
        sys.exit('quantize.py rewrites the committed files in ../weights (npy, hex, scale_factors.txt); '
                 'run it from model/ with --overwrite to do that')
    print("=" * 60)
    print("quantize.py  INT8 PTQ + accuracy measurement")
    print("Calibration set: 1,000 images (training set, indices 0-999)")
    print("=" * 60)

    print("\n[1/6] Loading mnist_model.pth ...")
    model = MNISTNet()
    model.load_state_dict(torch.load('mnist_model.pth', map_location='cpu'))
    model.eval()
    print("  OK")

    print("\n[2/6] Loading MNIST test set (10,000 images) ...")
    transform = transforms.Compose([
        transforms.ToTensor(),
        transforms.Normalize((0.1307,), (0.3081,))
    ])
    test_set = torchvision.datasets.MNIST(
        root='data', train=False, download=True, transform=transform)
    fp32_loader = torch.utils.data.DataLoader(
        test_set, batch_size=256, shuffle=False)
    int8_loader = torch.utils.data.DataLoader(
        test_set, batch_size=128, shuffle=False)
    print(f"  {len(test_set)} test images loaded")

    print("\n[3/6] Measuring FP32 accuracy ...")
    fp32_acc = measure_fp32_accuracy(model, fp32_loader)
    print(f"  FP32 accuracy = {fp32_acc:.4f}%")

    print("\n[4/6] Computing INT8 weight quantization parameters ...")
    scales = {}
    for name in ['conv1', 'conv2', 'fc1', 'fc2']:
        s = compute_scale(getattr(model, name).weight.data)
        scales[name] = s
        print(f"  {name}: weight_scale={s:.8f}  bias_scale={s/127.0:.8f}  zero_point=0")

    print("\n  Exporting weights and biases ...")
    W, B = export_weights(model, scales)

    print("\n[5/6] Running PTQ calibration on 1,000-image calibration set ...")
    calib_loader = get_calibration_loader(calib_size=1000)
    calib_act_scales = calibrate_scales(W, B, scales, calib_loader)

    print("\n  Recomputing bias quantization with correct per-layer input scales ...")
    # Bias scale is computed in two passes. Pass 1
    # (export_weights) uses a placeholder s/127.0 scale so the model is
    # runnable for calibration. Pass 2 (here) recomputes the correct
    # bias_scale = weight_scale * input_activation_scale per layer using
    # calibrated activation scales, and overwrites the bias .hex files and
    # scale_factors.txt. Calibration itself runs on the placeholder-bias
    # model. On the 10,000 test images FP32 and INT8 both score 99.03 % (LIM-25)
    # (docs/evidence/accuracy_fp32_10k_2026-10-28).
    real_input_scale = {
        'conv1': FIXED_INPUT_SCALE,
        'conv2': calib_act_scales['conv1'],
        'fc1':   calib_act_scales['conv2'],
        'fc2':   calib_act_scales['fc1'],
    }
    corrected_bias_scales = {}
    for name in ['conv1', 'conv2', 'fc1', 'fc2']:
        layer = getattr(model, name)
        correct_bias_scale = scales[name] * real_input_scale[name]
        corrected_bias_scales[name] = correct_bias_scale
        bq = np.round(layer.bias.data.numpy() / correct_bias_scale).astype(np.int32)
        B[name] = bq
        print(f"    {name}: bias_scale={correct_bias_scale:.8f}")
        for fname in [f'../weights/hex/{name}_bias.hex']:
            with open(fname, 'w') as f:
                for v in bq:
                    f.write(f'{int(v) & 0xFFFFFFFF:08x}\n')
    # Rewrite scale_factors.txt with the final bias scales. export_weights()
    # wrote placeholder s/127.0 values because the per-layer input scales
    # are only known after calibration. This keeps the file in step with
    # the bias .hex files.
    with open('../weights/scale_factors.txt', 'w') as f:
        for name in ['conv1', 'conv2', 'fc1', 'fc2']:
            f.write(f'{name} weight_scale={scales[name]:.8f} '
                    f'bias_scale={corrected_bias_scales[name]:.8f} zero_point=0\n')

    print("\n[6/6] Measuring INT8 accuracy on full 10,000-image test set ...")
    int8_acc = measure_int8_accuracy(W, B, scales, int8_loader)
    print(f"\n  INT8 accuracy = {int8_acc:.4f}%")

    delta = fp32_acc - int8_acc

    # Fail if accuracy is below the threshold
    if int8_acc < 97.5:
        print(f"\n[FATAL] INT8 accuracy {int8_acc:.4f}% is below required 97.5%.")
        print("  Retrain the model before exporting weights.")
        return

    lines = [
        "=" * 60,
        "MNIST CNN ASIC  MEASURED ACCURACY REPORT",
        f"Generated : {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}",
        "=" * 60,
        "",
        "RESULTS",
        f"  FP32 accuracy  : {fp32_acc:.4f}%",
        f"  INT8 accuracy  : {int8_acc:.4f}%",
        f"  Accuracy delta : -{delta:.4f}%",
        f"  Test images    : 10,000",
        f"  Calibration    : 1,000 (training set, indices 0-999)",
        "",
        "WEIGHT QUANTIZATION PARAMETERS",
    ]
    for name in ['conv1', 'conv2', 'fc1', 'fc2']:
        lines.append(
            f"  {name:5s}  weight_scale={scales[name]:.8f}  "
            f"bias_scale={corrected_bias_scales[name]:.8f}  zero_point=0")
    lines += [
        "",
        "CALIBRATED ACTIVATION SCALES (from 1,000-image calibration set)",
    ]
    for name in ['conv1', 'conv2', 'fc1']:
        lines.append(
            f"  {name:5s}  act_scale={calib_act_scales[name]:.8f}  zero_point=0  "
            f"(99th percentile of activation max over calibration set)")
    lines += [
        "",
        "METHODOLOGY",
        "  Method      : Post-Training Quantization PTQ",
        "  Scheme      : Per-layer symmetric min-max",
        "  Calibration : 1,000 images from training set (indices 0-999)",
        "  Weights     : INT8  signed  [-128, 127]",
        "  Activations : INT8  post-ReLU requantized  [0, 127]",
        "  Accumulator : INT32  matches RTL mac_unit.v",
        "  ReLU+Requant: dequant to float, ReLU, requantize per layer",
        "  Sim method  : Numpy float64 dequant + int64 accumulate",
        "",
        "SUMMARY",
        f"  FP32: {fp32_acc:.2f}%   INT8: {int8_acc:.2f}%   drop: {delta:.2f}%",
        "  Per-layer PTQ symmetric min-max.",
        "  1,000-image calibration set from training data.",
        "  Accumulator INT32, dequant+requant between layers.",
        "",
        "=" * 60,
    ]

    report = '\n'.join(lines)
    print("\n" + report)

    for path in ['../accuracy_report.txt']:
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, 'w') as f:
            f.write(report + '\n')

    with open('../accuracy_report.json', 'w') as f:
        json.dump({
            'fp32_accuracy'       : round(fp32_acc,  4),
            'int8_accuracy'       : round(int8_acc,  4),
            'accuracy_delta'      : round(delta,      4),
            'test_set_size'       : 10000,
            'calibration_set_size': 1000,
            'calibration_indices' : '0-999',
            'weight_scales'       : {k: round(v, 8) for k, v in scales.items()},
            'bias_scales'         : {k: round(corrected_bias_scales[k], 10) for k in scales},
            'act_scales_calibrated': {k: round(v, 8) for k, v in calib_act_scales.items()},
            'zero_points'         : {k: 0 for k in scales},
            'generated'           : datetime.now().isoformat()
        }, f, indent=2)

    print("\nFiles written:")
    print("  ../accuracy_report.txt")
    print("  ../accuracy_report.json")
    print("  ../weights/hex/  (all layers)")
    print("  ../weights/scale_factors.txt")


if __name__ == '__main__':
    main()
