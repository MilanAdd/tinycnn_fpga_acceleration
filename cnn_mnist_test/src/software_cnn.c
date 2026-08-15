// Software CNN implementation for comparison with hardware IP
#include "software_cnn.h"
#include "xil_printf.h"
#include "xstatus.h"

// External functions from main.c
extern int run_cnn_inference(float *input_data, float *output_data);
extern void create_test_image(float *image, int pattern_type);

// Constants from main application
#define INPUT_SIZE 784
#define OUTPUT_SIZE 10

// Software CNN function - exact same algorithm as HLS IP
void software_cnn_inference(float *input_data, float *output_data) {
    // Local buffers (same as HLS)
    static float input_buffer[28][28];
    static float conv_buffer[26][26];
    static float pool_buffer[13][13];
    static float fc_output[10];
    
    // Same weights as HLS IP
    static float conv_weights[3][3] = {
        {0.1f, -0.1f, 0.1f},
        {-0.1f, 0.5f, -0.1f},
        {0.1f, -0.1f, 0.1f}
    };
    
    static float fc_weights[169][10];
    static int weights_initialized = 0;
    
    // Initialize FC weights (same pattern as HLS)
    if (!weights_initialized) {
        for (int i = 0; i < 169; i++) {
            for (int j = 0; j < 10; j++) {
                fc_weights[i][j] = (float)(j * 0.01f + i * 0.001f);
            }
        }
        weights_initialized = 1;
    }
    
    // Load input data (28x28 = 784 elements)
    for (int i = 0; i < 28; i++) {
        for (int j = 0; j < 28; j++) {
            input_buffer[i][j] = input_data[i * 28 + j];
        }
    }
    
    // Convolution 3x3 (28x28 -> 26x26)
    for (int i = 0; i < 26; i++) {
        for (int j = 0; j < 26; j++) {
            float sum = 0;
            for (int ki = 0; ki < 3; ki++) {
                for (int kj = 0; kj < 3; kj++) {
                    sum += input_buffer[i + ki][j + kj] * conv_weights[ki][kj];
                }
            }
            conv_buffer[i][j] = (sum > 0) ? sum : 0; // ReLU
        }
    }
    
    // Max pooling 2x2 (26x26 -> 13x13)
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 13; j++) {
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
    for (int out = 0; out < 10; out++) {
        float sum = 0;
        for (int i = 0; i < 13; i++) {
            for (int j = 0; j < 13; j++) {
                sum += pool_buffer[i][j] * fc_weights[i * 13 + j][out];
            }
        }
        fc_output[out] = sum;
    }
    
    // Store output (10 elements)
    for (int i = 0; i < 10; i++) {
        output_data[i] = fc_output[i];
    }
}

// Compare hardware vs software results
int compare_results(float *hw_results, float *sw_results, int count, float tolerance) {
    int matches = 0;
    
    xil_printf("Hardware vs Software Comparison:\r\n");
    xil_printf("=================================\r\n");
    
    for (int i = 0; i < count; i++) {
        float diff = hw_results[i] - sw_results[i];
        if (diff < 0) diff = -diff; // abs value
        
        int match = (diff < tolerance) ? 1 : 0;
        if (match) matches++;
        
        xil_printf("Class %d: HW=%d.%04d SW=%d.%04d Diff=%d.%06d %s\r\n", 
                   i,
                   (int)hw_results[i], (int)((hw_results[i] - (int)hw_results[i]) * 10000),
                   (int)sw_results[i], (int)((sw_results[i] - (int)sw_results[i]) * 10000),
                   (int)diff, (int)((diff - (int)diff) * 1000000),
                   match ? "MATCH" : "DIFF");
    }
    
    float match_percentage = (float)matches / count * 100.0f;
    xil_printf("\r\nMatching results: %d/%d (%d.%d%%)\r\n", 
               matches, count, 
               (int)match_percentage, 
               (int)((match_percentage - (int)match_percentage) * 10));
    
    return matches;
}

// Test hardware vs software with multiple patterns
void run_hw_sw_comparison_test(void) {
    float test_input[INPUT_SIZE];
    float hw_output[OUTPUT_SIZE];
    float sw_output[OUTPUT_SIZE];
    float tolerance = 0.0001f; // Very small tolerance for exact match
    
    xil_printf("\r\n");
    xil_printf("========================================\r\n");
    xil_printf("Hardware vs Software Comparison Test\r\n");
    xil_printf("========================================\r\n");
    
    // Test pattern 0 for detailed comparison
    xil_printf("\r\n--- Detailed Pattern 0 Comparison ---\r\n");
    
    // Create test image
    create_test_image(test_input, 0);
    
    // Run software version
    xil_printf("Running software CNN...\r\n");
    software_cnn_inference(test_input, sw_output);
    
    // Run hardware version  
    xil_printf("Running hardware CNN...\r\n");
    if (run_cnn_inference(test_input, hw_output) != XST_SUCCESS) {
        xil_printf("ERROR: Hardware inference failed\r\n");
        return;
    }
    
    // Compare results
    int matches = compare_results(hw_output, sw_output, OUTPUT_SIZE, tolerance);
    
    if (matches == OUTPUT_SIZE) {
        xil_printf("RESULT: PERFECT MATCH! Hardware IP is working correctly! ✓\r\n");
    } else if (matches >= 8) {
        xil_printf("RESULT: GOOD MATCH (%d/10) - Minor floating point differences ✓\r\n", matches);
    } else {
        xil_printf("RESULT: SIGNIFICANT MISMATCH - Check implementation ✗\r\n");
    }
    
    // Show predicted classes
    int hw_pred = 0, sw_pred = 0;
    for (int i = 1; i < OUTPUT_SIZE; i++) {
        if (hw_output[i] > hw_output[hw_pred]) hw_pred = i;
        if (sw_output[i] > sw_output[sw_pred]) sw_pred = i;
    }
    
    xil_printf("Predicted classes: HW=%d, SW=%d %s\r\n", 
               hw_pred, sw_pred, (hw_pred == sw_pred) ? "SAME ✓" : "DIFFERENT ✗");
}