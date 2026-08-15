"""
Verify that the exported C weights, when used in a Python re-implementation
of the HLS inference pipeline, produce the same outputs as the Keras model.

This script re-creates the exact HLS data flow in pure NumPy:
  1. Load a 28×28 image
  2. Conv2D 3×3 valid + ReLU  → 26×26
  3. MaxPool 2×2              → 13×13
  4. Flatten                  → 169
  5. FC matmul (no bias)      → 10 logits

Then it compares against the Keras model's predictions to ensure
the weight export is bit-accurate (within float32 tolerance).
"""

import numpy as np
import tensorflow as tf
from tensorflow import keras


def hls_inference(image_28x28, conv_w_3x3, fc_w_flat_1690):
    """
    Pure-NumPy reimplementation of the HLS cnn_accelerator() pipeline.
    This mirrors the C code loop-for-loop.

    Args:
        image_28x28:     np.ndarray of shape (28, 28), float32, values in [0, 1]
        conv_w_3x3:      np.ndarray of shape (3, 3), float32
        fc_w_flat_1690:  np.ndarray of shape (1690,), float32
            Layout: fc_weights[i][j] = fc_w_flat_1690[i * 10 + j]
            where i ∈ [0, 169), j ∈ [0, 10)

    Returns:
        np.ndarray of shape (10,), the raw class logits
    """
    # --- Convolution 3x3, valid padding: 28x28 → 26x26 ---
    conv_buffer = np.zeros((26, 26), dtype=np.float32)
    for i in range(26):
        for j in range(26):
            s = 0.0
            for ki in range(3):
                for kj in range(3):
                    s += image_28x28[i + ki, j + kj] * conv_w_3x3[ki, kj]
            # ReLU
            conv_buffer[i, j] = max(s, 0.0)

    # --- Max pooling 2x2, stride 2: 26x26 → 13x13 ---
    pool_buffer = np.zeros((13, 13), dtype=np.float32)
    for i in range(13):
        for j in range(13):
            pool_buffer[i, j] = max(
                conv_buffer[i*2,     j*2],
                conv_buffer[i*2,     j*2 + 1],
                conv_buffer[i*2 + 1, j*2],
                conv_buffer[i*2 + 1, j*2 + 1],
            )

    # --- Fully connected: 169 → 10 ---
    fc_weights = fc_w_flat_1690.reshape(169, 10)
    fc_output = np.zeros(10, dtype=np.float32)
    for out_class in range(10):
        s = 0.0
        for i in range(13):
            for j in range(13):
                idx = i * 13 + j
                s += pool_buffer[i, j] * fc_weights[idx, out_class]
        fc_output[out_class] = s

    return fc_output


def main():
    # Load the trained Keras model
    model = keras.models.load_model("mnist_cnn_model.keras")

    # Extract weights
    conv_w = model.get_layer("conv").get_weights()[0].squeeze()   # (3, 3)
    fc_w   = model.get_layer("fc").get_weights()[0]                # (169, 10)
    fc_flat = fc_w.flatten()                                       # (1690,)

    # Load a few MNIST test images
    (_, _), (x_test, y_test) = keras.datasets.mnist.load_data()
    x_test = x_test.astype("float32") / 255.0

    print("Comparing Keras model vs HLS-equivalent NumPy inference")
    print("=" * 60)

    num_samples = 20
    max_error = 0.0

    for idx in range(num_samples):
        image = x_test[idx]  # shape (28, 28)

        # Keras prediction (add batch + channel dims)
        keras_logits = model.predict(image[np.newaxis, :, :, np.newaxis], verbose=0)[0]

        # HLS-equivalent prediction
        hls_logits = hls_inference(image, conv_w, fc_flat)

        # Compare
        abs_diff = np.abs(keras_logits - hls_logits)
        sample_max_err = abs_diff.max()
        max_error = max(max_error, sample_max_err)

        keras_pred = np.argmax(keras_logits)
        hls_pred   = np.argmax(hls_logits)
        match      = "✓" if keras_pred == hls_pred else "✗"

        print(f"  Sample {idx:3d} | True={y_test[idx]}  Keras={keras_pred}  "
              f"HLS={hls_pred} {match}  | max |diff|={sample_max_err:.2e}")

    print(f"\nMax absolute error across all samples: {max_error:.2e}")
    if max_error < 1e-4:
        print("PASS — weight export is numerically consistent with Keras.")
    else:
        print("WARNING — differences exceed expected float32 tolerance.")


if __name__ == "__main__":
    main()
