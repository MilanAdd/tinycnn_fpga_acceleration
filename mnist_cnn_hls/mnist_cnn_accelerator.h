#ifndef MNIST_CNN_ACCELERATOR_H
#define MNIST_CNN_ACCELERATOR_H

#include "ap_int.h"
#include "hls_stream.h"

// Function prototype for the CNN accelerator
void mnist_cnn_accelerator(
    volatile float* input_data,     // AXI4 master interface for input (784 elements)
    volatile float* output_data,    // AXI4 master interface for output (10 elements)  
    volatile int start_signal,      // AXI4-Lite scalar input - start processing
    volatile int* status_signal,    // AXI4-Lite output - processing status
    volatile float* debug_markers   // AXI4 master interface for debug (16 elements)
);

// Status signal values
#define CNN_STATUS_IDLE     0
#define CNN_STATUS_BUSY     1  
#define CNN_STATUS_DONE     2

// CNN architecture parameters
#define CNN_INPUT_SIZE      784     // 28x28 input image
#define CNN_OUTPUT_SIZE     10      // 10 classes (digits 0-9)
#define CNN_DEBUG_SIZE      16      // 16 debug markers
#define CNN_FC_WEIGHTS      1690    // 169x10 FC weights

// Debug marker indices
#define DEBUG_IP_STARTED    0       // 999.0 = IP started
#define DEBUG_WEIGHTS_INIT  1       // 888.0 = weights initialized, 777.0 = already loaded
#define DEBUG_INPUT_PIX0    2       // First input pixel
#define DEBUG_INPUT_PIX1    3       // Second input pixel  
#define DEBUG_INPUT_PIX2    4       // Third input pixel
#define DEBUG_INPUT_PIX3    5       // Fourth input pixel
#define DEBUG_INPUT_SUM     6       // Sum of all input pixels
#define DEBUG_CONV_SUM      7       // Sum of convolution outputs
#define DEBUG_POOL_SUM      8       // Sum of pooling outputs
#define DEBUG_POOL_00       9       // pool_buffer[0][0]
#define DEBUG_POOL_01       10      // pool_buffer[0][1]
#define DEBUG_POOL_10       11      // pool_buffer[1][0]
#define DEBUG_FC_WEIGHT_00  12      // fc_weights[0][0]
#define DEBUG_FC_WEIGHT_01  13      // fc_weights[0][1]  
#define DEBUG_FC_WEIGHT_10  14      // fc_weights[1][0]
#define DEBUG_COMPLETE      15      // 111.0 = processing complete

#endif // MNIST_CNN_ACCELERATOR_H