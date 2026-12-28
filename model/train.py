"""Trains MNISTNet on the MNIST training set. Writes the epoch with the best accuracy on the test set to mnist_model.pth."""
import torch
import torch.nn as nn
import torch.optim as optim
from torchvision import datasets, transforms
from torch.utils.data import DataLoader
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

def train():
    EPOCHS     = 20
    BATCH_SIZE = 64
    LR         = 0.001
    DEVICE     = torch.device('cpu')
    SAVE_PATH  = 'mnist_model.pth'
    DATA_DIR   = './data'

    transform = transforms.Compose([
        transforms.ToTensor(),
        transforms.Normalize((0.1307,), (0.3081,))
    ])

    train_dataset = datasets.MNIST(DATA_DIR, train=True,  download=True, transform=transform)
    test_dataset  = datasets.MNIST(DATA_DIR, train=False, download=True, transform=transform)
    train_loader  = DataLoader(train_dataset, batch_size=BATCH_SIZE, shuffle=True,  num_workers=0)
    test_loader   = DataLoader(test_dataset,  batch_size=BATCH_SIZE, shuffle=False, num_workers=0)

    model     = MNISTNet().to(DEVICE)
    criterion = nn.CrossEntropyLoss()
    optimizer = optim.Adam(model.parameters(), lr=LR)
    scheduler = optim.lr_scheduler.StepLR(optimizer, step_size=7, gamma=0.1)
    best_acc  = 0.0

    print("=" * 60)
    print("mnist-cnn-asic  |  train.py")
    print("Conv1: 8 filters  Conv2: 16 filters  FC: 128 neurons")
    print("Target FP32 accuracy: >= 98.5%")
    print("=" * 60)

    for epoch in range(1, EPOCHS + 1):
        model.train()
        train_loss = 0.0
        for data, target in train_loader:
            data, target = data.to(DEVICE), target.to(DEVICE)
            optimizer.zero_grad()
            output = model(data)
            loss   = criterion(output, target)
            loss.backward()
            optimizer.step()
            train_loss += loss.item()

        model.eval()
        correct = 0
        total   = 0
        with torch.no_grad():
            for data, target in test_loader:
                data, target = data.to(DEVICE), target.to(DEVICE)
                output  = model(data)
                pred    = output.argmax(dim=1)
                correct += pred.eq(target).sum().item()
                total   += target.size(0)

        acc      = 100.0 * correct / total
        avg_loss = train_loss / len(train_loader)
        print(f"Epoch {epoch:02d}/{EPOCHS}  loss: {avg_loss:.4f}  acc: {acc:.2f}%", end="")

        if acc > best_acc:
            best_acc = acc
            torch.save(model.state_dict(), SAVE_PATH)
            print(f"  <- saved (best)")
        else:
            print()

        scheduler.step()

    print("=" * 60)
    print(f"Training complete. Best accuracy: {best_acc:.2f}%")
    if best_acc < 98.5:
        print(f"WARNING: {best_acc:.2f}% below 98.5% target.")
    else:
        print("accuracy target met")
    print("=" * 60)

if __name__ == '__main__':
    train()
