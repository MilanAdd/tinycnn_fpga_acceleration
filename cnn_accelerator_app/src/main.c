// Xilinx standalone includes only
#include "xil_printf.h"
#include "xil_cache.h"
#include "xil_types.h"
#include "xparameters.h"
#include "xcnn_accelerator.h"
#include "xstatus.h"
#include "xplatform_info.h"

// CNN accelerator parameters (from xparameters.h after Vitis platform generation)
#define CNN_DEVICE_ID      0 //XPAR_CNN_ACCELERATOR_0_DEVICE_ID
#define CNN_BASE_ADDR      XPAR_CNN_ACCELERATOR_0_S_AXI_CONTROL_BASEADDR

// Memory definitions  
#define INPUT_SIZE         784    // 28x28 input image
#define OUTPUT_SIZE        10     // 10 class outputs
#define DDR_BASE_ADDR      0x00100000   // Safe DDR location for data buffers

// Global variables
XCnn_accelerator cnn_ip;
float input_buffer[INPUT_SIZE] __attribute__((aligned(64)));
float output_buffer[OUTPUT_SIZE] __attribute__((aligned(64)));

// Function to copy memory (replace memcpy)
void copy_memory(float *dest, float *src, int count) {
    int i;
    for (i = 0; i < count; i++) {
        dest[i] = src[i];
    }
}

// Function to clear memory (replace memset)
void clear_memory(float *dest, int count) {
    int i;
    for (i = 0; i < count; i++) {
        dest[i] = 0.0f;
    }
}

// Function to initialize CNN IP
int init_cnn_ip() {
    XCnn_accelerator_Config *config;
    int status;
    
    xil_printf("Initializing CNN accelerator IP...\r\n");
    
    // Look up configuration for CNN IP
    config = XCnn_accelerator_LookupConfig(CNN_DEVICE_ID);
    if (config == NULL) {
        xil_printf("ERROR: Cannot find CNN accelerator configuration\r\n");
        return XST_FAILURE;
    }
    
    // Initialize the CNN IP driver
    status = XCnn_accelerator_CfgInitialize(&cnn_ip, config);
    if (status != XST_SUCCESS) {
        xil_printf("ERROR: CNN accelerator initialization failed\r\n");
        return XST_FAILURE;
    }
    
    // Check if IP is ready
    if (!XCnn_accelerator_IsReady(&cnn_ip)) {
        xil_printf("ERROR: CNN accelerator is not ready\r\n");
        return XST_FAILURE;
    }
    
    xil_printf("CNN accelerator initialized successfully\r\n");
    return XST_SUCCESS;
}

// Function to run CNN inference
int run_cnn_inference(float *input_data, float *output_data) {
    int status;
    u32 timeout = 1000000;  // 1M cycles timeout
    
    xil_printf("Starting CNN inference...\r\n");
    
    // Copy input data to aligned buffer
    copy_memory(input_buffer, input_data, INPUT_SIZE);
    clear_memory(output_buffer, OUTPUT_SIZE);
    
    // Flush cache to ensure data coherency
    Xil_DCacheFlushRange((UINTPTR)input_buffer, INPUT_SIZE * sizeof(float));
    Xil_DCacheFlushRange((UINTPTR)output_buffer, OUTPUT_SIZE * sizeof(float));
    
    // Set input and output buffer addresses in IP
    XCnn_accelerator_Set_input_data(&cnn_ip, (UINTPTR)input_buffer);
    XCnn_accelerator_Set_output_data(&cnn_ip, (UINTPTR)output_buffer);
    XCnn_accelerator_Set_start_signal(&cnn_ip, 1);
    
    // Start the CNN accelerator
    XCnn_accelerator_Start(&cnn_ip);
    
    // Wait for completion
    while (!XCnn_accelerator_IsDone(&cnn_ip) && timeout > 0) {
        timeout--;
        if (timeout % 100000 == 0) {
            xil_printf("Waiting for CNN completion... (timeout: %d)\r\n", timeout);
        }
    }
    
    if (timeout == 0) {
        xil_printf("ERROR: CNN inference timeout!\r\n");
        return XST_FAILURE;
    }
    
    // Invalidate cache to get fresh data from memory
    Xil_DCacheInvalidateRange((UINTPTR)output_buffer, OUTPUT_SIZE * sizeof(float));
    
    // Copy output data
    copy_memory(output_data, output_buffer, OUTPUT_SIZE);
    
    xil_printf("CNN inference completed successfully\r\n");
    return XST_SUCCESS;
}

// Create test image with different patterns
void create_test_image(float *image, int pattern_type) {
    int i, j;
    
    xil_printf("Creating test image (pattern %d)...\r\n", pattern_type);
    
    // Initialize with zeros
    clear_memory(image, INPUT_SIZE);
    
    switch(pattern_type) {
        case 1: // Vertical lines
            for (i = 0; i < 28; i++) {
                for (j = 0; j < 28; j++) {
                    if (j == 10 || j == 14 || j == 18) {
                        image[i * 28 + j] = 1.0f;
                    }
                }
            }
            break;
            
        case 2: // Horizontal lines  
            for (i = 0; i < 28; i++) {
                for (j = 0; j < 28; j++) {
                    if (i == 8 || i == 14 || i == 20) {
                        image[i * 28 + j] = 1.0f;
                    }
                }
            }
            break;
            
        case 3: // Diagonal pattern
            for (i = 0; i < 28; i++) {
                for (j = 0; j < 28; j++) {
                    if (i == j || i == (27-j)) {
                        image[i * 28 + j] = 1.0f;
                    }
                }
            }
            break;
            
        case 4: // Corner squares
            for (i = 0; i < 28; i++) {
                for (j = 0; j < 28; j++) {
                    if ((i < 6 && j < 6) || (i > 21 && j > 21)) {
                        image[i * 28 + j] = 1.0f;
                    }
                }
            }
            break;
            
        default: // Original pattern (case 0)
            for (i = 0; i < 28; i++) {
                for (j = 0; j < 28; j++) {
                    // Vertical line in the middle
                    if (j >= 12 && j <= 15 && i >= 5 && i <= 22) {
                        image[i * 28 + j] = 1.0f;
                    }
                    // Top horizontal part
                    else if (i >= 5 && i <= 8 && j >= 9 && j <= 15) {
                        image[i * 28 + j] = 0.8f;
                    }
                    // Bottom horizontal part  
                    else if (i >= 20 && i <= 22 && j >= 9 && j <= 18) {
                        image[i * 28 + j] = 0.8f;
                    }
                }
            }
            break;
    }
}

// Print image for debugging
void print_image_sample(float *image) {
    int i, j;
    
    xil_printf("Input image sample (10x10 top-left corner):\r\n");
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (image[i * 28 + j] > 0.5f) {
                xil_printf("X ");
            } else if (image[i * 28 + j] > 0.1f) {
                xil_printf("- ");
            } else {
                xil_printf(". ");
            }
        }
        xil_printf("\r\n");
    }
}

// Print CNN results
void print_cnn_results(float *predictions) {
    int i;
    int predicted_class = 0;
    float max_confidence = predictions[0];
    
    xil_printf("\r\nCNN Prediction Results:\r\n");
    xil_printf("========================\r\n");
    
    for (i = 0; i < OUTPUT_SIZE; i++) {
        xil_printf("Class %d: %d.%04d", i, 
                   (int)predictions[i], 
                   (int)((predictions[i] - (int)predictions[i]) * 10000));
        
        if (predictions[i] > max_confidence) {
            max_confidence = predictions[i];
            predicted_class = i;
        }
        
        if (i == predicted_class) {
            xil_printf(" <- PREDICTED");
        }
        xil_printf("\r\n");
    }
    
    xil_printf("\r\nFinal prediction: Class %d (confidence: %d.%04d)\r\n", 
               predicted_class,
               (int)max_confidence,
               (int)((max_confidence - (int)max_confidence) * 10000));
}

// Performance test
void performance_test() {
    float test_input[INPUT_SIZE];
    float test_output[OUTPUT_SIZE];
    int i, j;
    const int num_tests = 5;
    
    xil_printf("\r\nRunning performance test (%d inferences)...\r\n", num_tests);
    
    // Create test data
    create_test_image(test_input, 0);
    
    for (i = 0; i < num_tests; i++) {
        // Slightly modify input for each test
        for (j = 0; j < INPUT_SIZE; j++) {
            test_input[j] += (float)(i % 10) / 1000.0f;
        }
        
        if (run_cnn_inference(test_input, test_output) != XST_SUCCESS) {
            xil_printf("Performance test failed at iteration %d\r\n", i);
            return;
        }
        
        xil_printf("Test %d completed\r\n", i + 1);
    }
    
    xil_printf("Performance test completed!\r\n");
}

// Software CNN implementation for comparison (insert software_cnn.c functions here)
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
void run_hw_sw_comparison_test() {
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

// Main function
int main() {
    float input_image[INPUT_SIZE];
    float output_predictions[OUTPUT_SIZE];
    int status;
    
    xil_printf("\r\n");
    xil_printf("=================================\r\n");
    xil_printf("CNN Accelerator Test Application\r\n");
    xil_printf("=================================\r\n");
    xil_printf("Running on Zynq ARM processor\r\n");
    xil_printf("Platform: ZC706 Evaluation Board\r\n");
    xil_printf("=================================\r\n\r\n");
    
    // Initialize CNN IP
    status = init_cnn_ip();
    if (status != XST_SUCCESS) {
        xil_printf("FATAL: CNN IP initialization failed!\r\n");
        return XST_FAILURE;
    }
    
    // Create test input
    create_test_image(input_image, 0);  // Original pattern
    print_image_sample(input_image);
    
    // Run single inference test
    xil_printf("\r\nRunning single CNN inference test...\r\n");
    status = run_cnn_inference(input_image, output_predictions);
    if (status != XST_SUCCESS) {
        xil_printf("ERROR: CNN inference failed!\r\n");
        return XST_FAILURE;
    }
    
    // Print results
    print_cnn_results(output_predictions);
    
    // Test different input patterns to verify hardware processing
    xil_printf("\r\n=== Testing Different Input Patterns ===\r\n");
    
    for (int pattern = 1; pattern <= 4; pattern++) {
        xil_printf("\r\n--- Pattern %d Test ---\r\n", pattern);
        
        create_test_image(input_image, pattern);
        print_image_sample(input_image);
        
        status = run_cnn_inference(input_image, output_predictions);
        if (status != XST_SUCCESS) {
            xil_printf("ERROR: Pattern %d inference failed!\r\n", pattern);
            continue;
        }
        
        // Show just the top prediction for comparison
        int predicted_class = 0;
        float max_confidence = output_predictions[0];
        
        for (int i = 1; i < OUTPUT_SIZE; i++) {
            if (output_predictions[i] > max_confidence) {
                max_confidence = output_predictions[i];
                predicted_class = i;
            }
        }
        
        xil_printf("Pattern %d Result: Class %d (confidence: %d.%04d)\r\n", 
                   pattern, predicted_class,
                   (int)max_confidence,
                   (int)((max_confidence - (int)max_confidence) * 10000));
    }
    
    // Run performance test
    xil_printf("\r\n=== Performance Test ===\r\n");
    performance_test();
    
    // Run hardware vs software comparison
    run_hw_sw_comparison_test();
    
    xil_printf("\r\n=================================\r\n");
    xil_printf("CNN Accelerator test completed!\r\n");
    xil_printf("=================================\r\n");
    
    return XST_SUCCESS;
}