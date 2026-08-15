#include "cnn_accelerator.h"
#include "ap_int.h"
#include "hls_stream.h"

void cnn_accelerator(
    volatile float* input_data,   // AXI4 master interface for input
    volatile float* output_data,  // AXI4 master interface for output
    volatile int start_signal,    // AXI4-Lite scalar input
    volatile int* status_signal   // AXI4-Lite output
) {
#pragma HLS INTERFACE m_axi port=input_data offset=slave bundle=gmem0 depth=784
#pragma HLS INTERFACE m_axi port=output_data offset=slave bundle=gmem1 depth=10
#pragma HLS INTERFACE s_axilite port=start_signal bundle=control
#pragma HLS INTERFACE s_axilite port=status_signal bundle=control
#pragma HLS INTERFACE s_axilite port=return bundle=control

    // Local buffers for computation
    static float input_buffer[28][28];
    static float conv_buffer[26][26];
    static float pool_buffer[13][13];
    static float fc_output[10];
    
    // Simple CNN weights
    static float conv_weights[3][3] = {
        {0.1f, -0.1f, 0.1f},
        {-0.1f, 0.5f, -0.1f},
        {0.1f, -0.1f, 0.1f}
    };
    
    static float fc_weights[169][10];
    static bool weights_init = false;
    
    // Initialize FC weights once
    if (!weights_init) {
        INIT_WEIGHTS: for (int i = 0; i < 169; i++) {
            for (int j = 0; j < 10; j++) {
#pragma HLS PIPELINE II=1
                fc_weights[i][j] = (float)(j * 0.01f + i * 0.001f);
            }
        }
        weights_init = true;
    }
    
    // Wait for start command
    while (start_signal != 1) {
        // Wait for start
    }
    
    *status_signal = 1; // Set busy
    
    // Load input data (28x28 = 784 elements)
    LOAD_INPUT: for (int i = 0; i < 28; i++) {
        for (int j = 0; j < 28; j++) {
#pragma HLS PIPELINE II=1
            input_buffer[i][j] = input_data[i * 28 + j];
        }
    }
    
    // Convolution 3x3 (28x28 -> 26x26)
    CONV_LAYER: for (int i = 0; i < 26; i++) {
        for (int j = 0; j < 26; j++) {
#pragma HLS PIPELINE II=1
            float sum = 0;
            CONV_KERNEL: for (int ki = 0; ki < 3; ki++) {
                for (int kj = 0; kj < 3; kj++) {
                    sum += input_buffer[i + ki][j + kj] * conv_weights[ki][kj];
                }
            }
            conv_buffer[i][j] = (sum > 0) ? sum : 0; // ReLU
        }
    }
    
    // Max pooling 2x2 (26x26 -> 13x13)
    POOL_LAYER: for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 13; j++) {
#pragma HLS PIPELINE II=1
            float max_val = conv_buffer[i*2][j*2];
            float val1 = conv_buffer[i*2][j*2 + 1];
            float val2 = conv_buffer[i*2 + 1][j*2];
            float val3 = conv_buffer[i*2 + 1][j*2 + 1];
            
            if (val1 > max_val) max_val = val1;
            if (val2 > max_val) max_val = val2;
            if (val3 > max_val) max_val = val3;
            
            pool_buffer[i][j] = max_val;
        }
    }
    
    // Fully connected layer (13x13=169 -> 10)
    FC_LAYER: for (int out = 0; out < 10; out++) {
#pragma HLS PIPELINE II=1
        float sum = 0;
        FC_COMPUTE: for (int i = 0; i < 13; i++) {
            for (int j = 0; j < 13; j++) {
                sum += pool_buffer[i][j] * fc_weights[i * 13 + j][out];
            }
        }
        fc_output[out] = sum;
    }
    
    // Store output (10 elements)
    STORE_OUTPUT: for (int i = 0; i < 10; i++) {
#pragma HLS PIPELINE II=1
        output_data[i] = fc_output[i];
    }
    
    *status_signal = 2; // Set done
}
