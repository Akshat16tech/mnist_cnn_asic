import torch
import torch.nn as nn
import numpy as np
import os

class MNISTNet(nn.Module):
    def __init__(self):
        super(MNISTNet, self).__init__()
        self.conv1 = nn.Conv2d(1, 8, kernel_size=3, stride=1, padding=0)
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

def compute_scale_zeropoint(tensor, num_bits=8):
    t_min = tensor.min().item()
    t_max = tensor.max().item()
    qmin  = -(2**(num_bits-1))
    qmax  =  (2**(num_bits-1)) - 1
    scale = (t_max - t_min) / (qmax - qmin)
    if scale == 0:
        scale = 1e-8
    zero_point = int(round(qmin - t_min / scale))
    zero_point = max(qmin, min(qmax, zero_point))
    return scale, zero_point

def quantize_tensor(tensor, scale, zero_point, num_bits=8):
    qmin = -(2**(num_bits-1))
    qmax =  (2**(num_bits-1)) - 1
    q = torch.round(tensor / scale + zero_point)
    q = torch.clamp(q, qmin, qmax).to(torch.int8)
    return q

def export_weights(model_path='mnist_model.pth'):
    model = MNISTNet()
    model.load_state_dict(torch.load(model_path, map_location='cpu'))
    model.eval()

    os.makedirs('../weights',     exist_ok=True)
    os.makedirs('../weights/hex', exist_ok=True)

    layers = {
        'conv1': model.conv1,
        'conv2': model.conv2,
        'fc1':   model.fc1,
        'fc2':   model.fc2,
    }

    scale_factors = {}

    for name, layer in layers.items():
        weight = layer.weight.data
        scale, zp = compute_scale_zeropoint(weight)
        scale_factors[name] = (scale, zp)
        q = quantize_tensor(weight, scale, zp).numpy().flatten()
        np.save(f'../weights/{name}_weights_int8.npy', q)
        with open(f'../weights/hex/{name}_weights.hex', 'w') as f:
            for val in q:
                f.write(f'{int(val) & 0xFF:02x}\n')
        print(f'{name}_weights.hex: {q.shape[0]} entries, scale={scale:.6f}, zp={zp}')

    input_scale = 1.0 / 127.0
    for name, layer in layers.items():
        if layer.bias is not None:
            bias       = layer.bias.data.numpy()
            scale      = scale_factors[name][0]
            bias_scale = scale * input_scale
            bias_q     = np.round(bias / bias_scale).astype(np.int32)
            with open(f'../weights/hex/{name}_bias.hex', 'w') as f:
                for val in bias_q:
                    f.write(f'{int(val) & 0xFFFFFFFF:08x}\n')
            print(f'{name}_bias.hex: {bias_q.shape[0]} entries')

    with open('../weights/scale_factors.txt', 'w') as f:
        for name, (scale, zp) in scale_factors.items():
            f.write(f'{name} scale={scale:.8f} zero_point={zp}\n')
    print('scale_factors.txt written')
    print('export_weights.py: ALL FILES WRITTEN')

if __name__ == '__main__':
    export_weights()
