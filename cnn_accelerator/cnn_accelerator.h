#ifndef CNN_ACCELERATOR_H
#define CNN_ACCELERATOR_H

// Top-level function declaration for HLS
void cnn_accelerator(
    volatile float* input_data,   // Input image data (28x28 = 784 elements)
    volatile float* output_data,  // Output predictions (10 elements)
    volatile int start_signal,    // Start signal (scalar)
    volatile int* status_signal   // Status output (pointer to write result)
);

// Memory map definitions for host application
#define INPUT_SIZE  784   // 28x28 input image
#define OUTPUT_SIZE 10    // 10 class predictions

// Control register offsets
#define CTRL_START_OFFSET  0x00
#define STATUS_BUSY_OFFSET 0x00  
#define STATUS_DONE_OFFSET 0x04

// Register values
#define CMD_START 1
#define CMD_IDLE  0

#endif