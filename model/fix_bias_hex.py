import torch
import torch.nn as nn
import numpy as np
import json

FIXED_INPUT_SCALE = 0.02221643

class MNISTNet(nn.Module):
    def __init__(self):
        super().__init__()
        self.conv1 = nn.Conv2d(1, 8,  kernel_size=3, stride=1, padding=0)
        self.conv2 = nn.Conv2d(8, 16, kernel_size=3, stride=1, padding=0)
        self.pool  = nn.MaxPool2d(kernel_size=2, stride=2)
        self.fc1   = nn.Linear(400, 128)
        self.fc2   = nn.Linear(128, 10)
        self.relu  = nn.ReLU()

def main():
    with open('../accuracy_report.json') as f:
        report = json.load(f)
    ws   = report['weight_scales']
    acts = report['act_scales_calibrated']

    real_input_scale = {
        'conv1': FIXED_INPUT_SCALE,
        'conv2': acts['conv1'],
        'fc1':   acts['conv2'],
        'fc2':   acts['fc1'],
    }

    model = MNISTNet()
    model.load_state_dict(torch.load('mnist_model.pth', map_location='cpu'))
    model.eval()

    for name in ['conv1', 'conv2', 'fc1', 'fc2']:
        layer = getattr(model, name)
        w_scale = ws[name]
        correct_bias_scale = w_scale * real_input_scale[name]
        old_bias_scale = w_scale / 127.0

        bias_f = layer.bias.data.numpy()
        bq_new = np.round(bias_f / correct_bias_scale).astype(np.int32)
        bq_old = np.round(bias_f / old_bias_scale).astype(np.int32)

        print(f"{name}: old_bias_scale={old_bias_scale:.8f}  new_bias_scale={correct_bias_scale:.8f}"
              f"  ratio={correct_bias_scale/old_bias_scale:.3f}x")
        print(f"  old first-3 bias_q: {bq_old[:3].tolist()}")
        print(f"  new first-3 bias_q: {bq_new[:3].tolist()}")

        for fname in [f'../weights/hex/{name}_bias.hex', f'../weights/hex/{name}_biases.hex']:
            try:
                with open(fname, 'w') as f:
                    for v in bq_new:
                        f.write(f'{int(v) & 0xFFFFFFFF:08x}\n')
                print(f"  wrote {fname}")
            except FileNotFoundError:
                pass

    print("\nDONE.")

if __name__ == '__main__':
    main()

