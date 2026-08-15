# Model Training — MNIST CNN for FPGA Deployment

This directory contains the Python scripts used to train the CNN and export its weights for the Vitis HLS accelerator.

## CNN Architecture

The model architecture is intentionally minimal so it maps directly to the HLS pipeline:

```
Input (28×28 grayscale, float32, normalized to [0, 1])
  │
  ├─ Conv2D:   1 filter, 3×3 kernel, valid padding → 26×26
  ├─ ReLU
  ├─ MaxPool:  2×2, stride 2                       → 13×13
  ├─ Flatten                                        → 169
  └─ Dense:    169 → 10 (no bias, raw logits)
```

This mirrors the HLS accelerator exactly:
- `conv_weights[3][3]` — the single 3×3 convolution kernel
- `trained_weights[1690]` — the flattened FC weight matrix (169 × 10, row-major)

## Files

| File | Purpose |
|------|---------|
| `train_mnist_cnn.py` | Trains the model on MNIST and exports weights to `cnn_weights.h` |
| `verify_hls_weights.py` | Re-implements the HLS pipeline in NumPy and validates weight export accuracy |
| `cnn_weights.h` | *(generated)* C header with `conv_weights` and `trained_weights` arrays |
| `mnist_cnn_model.keras` | *(generated)* Saved Keras model for reloading / further analysis |

## Usage

```bash
# Install dependencies
pip install tensorflow numpy

# Train and export
python train_mnist_cnn.py

# Verify exported weights match Keras inference
python verify_hls_weights.py
```

After running `train_mnist_cnn.py`, copy the contents of `cnn_weights.h` into your HLS source file (`cnn_accelerator.cpp` or `mnist_cnn_accelerator.cpp`).

## Weight Format

The export script produces a header like:

```c
// Convolution kernel (3x3, single filter)
static float conv_weights[3][3] = {
    {0.179511f, 0.025523f, -0.338176f},
    ...
};

// Fully-connected weights (1690 values = 169 inputs × 10 outputs)
static const float trained_weights[1690] = {
    0.179511f, 0.025523f, ...
};
```

The HLS IP loads `trained_weights` into `fc_weights[169][10]` at startup:
```c
fc_weights[i][j] = trained_weights[i * 10 + j];
```
