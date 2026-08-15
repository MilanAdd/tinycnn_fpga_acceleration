// // Xilinx standalone includes only
// #include "xil_printf.h"
// #include "xil_cache.h"
// #include "xil_types.h"
// #include "xparameters.h"
// #include "xcnn_accelerator.h"
// #include "xstatus.h"

// // CNN accelerator parameters (from xparameters.h after Vitis platform generation)
// #define CNN_DEVICE_ID      0 //XPAR_CNN_ACCELERATOR_0_DEVICE_ID
// #define CNN_BASE_ADDR      XPAR_CNN_ACCELERATOR_0_S_AXI_CONTROL_BASEADDR

// // Memory definitions  
// #define INPUT_SIZE         784    // 28x28 input image
// #define OUTPUT_SIZE        10     // 10 class outputs

// // Global variables
// XCnn_accelerator cnn_ip;
// float input_buffer[INPUT_SIZE] __attribute__((aligned(64)));
// float output_buffer[OUTPUT_SIZE] __attribute__((aligned(64)));

// // Function to copy memory (replace memcpy)
// void copy_memory(float *dest, float *src, int count) {
//     int i;
//     for (i = 0; i < count; i++) {
//         dest[i] = src[i];
//     }
// }

// // Function to clear memory (replace memset)
// void clear_memory(float *dest, int count) {
//     int i;
//     for (i = 0; i < count; i++) {
//         dest[i] = 0.0f;
//     }
// }

// // Initialize CNN IP
// int init_cnn_ip() {
//     XCnn_accelerator_Config *config;
//     int status;
    
//     xil_printf("Initializing CNN accelerator IP...\r\n");
    
//     // Look up configuration for CNN IP
//     config = XCnn_accelerator_LookupConfig(CNN_DEVICE_ID);
//     if (config == NULL) {
//         xil_printf("ERROR: Cannot find CNN accelerator configuration\r\n");
//         return XST_FAILURE;
//     }
    
//     // Initialize the CNN IP driver
//     status = XCnn_accelerator_CfgInitialize(&cnn_ip, config);
//     if (status != XST_SUCCESS) {
//         xil_printf("ERROR: CNN accelerator initialization failed\r\n");
//         return XST_FAILURE;
//     }
    
//     // Check if IP is ready
//     if (!XCnn_accelerator_IsReady(&cnn_ip)) {
//         xil_printf("ERROR: CNN accelerator is not ready\r\n");
//         return XST_FAILURE;
//     }
    
//     xil_printf("CNN accelerator initialized successfully\r\n");
//     return XST_SUCCESS;
// }

// // Function to run CNN inference
// int run_cnn_inference(float *input_data, float *output_data) {
//     u32 timeout = 1000000;  // 1M cycles timeout
//     u32 status_value;
    
//     xil_printf("Starting CNN inference...\r\n");
    
//     // Copy input data to aligned buffer
//     copy_memory(input_buffer, input_data, INPUT_SIZE);
//     clear_memory(output_buffer, OUTPUT_SIZE);
    
//     // Flush cache to ensure data coherency
//     Xil_DCacheFlushRange((UINTPTR)input_buffer, INPUT_SIZE * sizeof(float));
//     Xil_DCacheFlushRange((UINTPTR)output_buffer, OUTPUT_SIZE * sizeof(float));
    
//     // Set input and output buffer addresses in IP
//     XCnn_accelerator_Set_input_data(&cnn_ip, (u64)(UINTPTR)input_buffer);
//     XCnn_accelerator_Set_output_data(&cnn_ip, (u64)(UINTPTR)output_buffer);
    
//     // Set start signal
//     XCnn_accelerator_Set_start_signal(&cnn_ip, 1);
    
//     // Start the CNN accelerator
//     XCnn_accelerator_Start(&cnn_ip);
    
//     // Wait for completion
//     while (!XCnn_accelerator_IsDone(&cnn_ip) && timeout > 0) {
//         timeout--;
//         if (timeout % 100000 == 0) {
//             xil_printf("Waiting for CNN completion... (timeout: %d)\r\n", timeout);
//         }
//     }
    
//     if (timeout == 0) {
//         xil_printf("ERROR: CNN inference timeout!\r\n");
//         return XST_FAILURE;
//     }
    
//     // Get status signal
//     status_value = XCnn_accelerator_Get_status_signal(&cnn_ip);
//     xil_printf("Status signal: %d\r\n", status_value);
    
//     // Invalidate cache to get fresh data from memory
//     Xil_DCacheInvalidateRange((UINTPTR)output_buffer, OUTPUT_SIZE * sizeof(float));
    
//     // Copy output data
//     copy_memory(output_data, output_buffer, OUTPUT_SIZE);
    
//     xil_printf("CNN inference completed successfully\r\n");
//     return XST_SUCCESS;
// }

// // Create test input image
// void create_test_image(float *image) {
//     int i, j;
    
//     xil_printf("Creating test input image...\r\n");
    
//     // Initialize with zeros
//     clear_memory(image, INPUT_SIZE);
    
//     // Create a simple pattern - number "1" like shape
//     for (i = 0; i < 28; i++) {
//         for (j = 0; j < 28; j++) {
//             // Vertical line in the middle
//             if (j >= 12 && j <= 15 && i >= 5 && i <= 22) {
//                 image[i * 28 + j] = 1.0f;
//             }
//             // Top horizontal part
//             else if (i >= 5 && i <= 8 && j >= 9 && j <= 15) {
//                 image[i * 28 + j] = 0.8f;
//             }
//             // Bottom horizontal part  
//             else if (i >= 20 && i <= 22 && j >= 9 && j <= 18) {
//                 image[i * 28 + j] = 0.8f;
//             }
//             // Add some noise
//             else if ((i + j) % 7 == 0) {
//                 image[i * 28 + j] = 0.1f;
//             }
//         }
//     }
// }

// // Print image for debugging
// void print_image_sample(float *image) {
//     int i, j;
    
//     xil_printf("Input image sample (10x10 top-left corner):\r\n");
//     for (i = 0; i < 10; i++) {
//         for (j = 0; j < 10; j++) {
//             if (image[i * 28 + j] > 0.5f) {
//                 xil_printf("X ");
//             } else if (image[i * 28 + j] > 0.1f) {
//                 xil_printf("- ");
//             } else {
//                 xil_printf(". ");
//             }
//         }
//         xil_printf("\r\n");
//     }
// }

// // Print CNN results
// void print_cnn_results(float *predictions) {
//     int i;
//     int predicted_class = 0;
//     float max_confidence = predictions[0];
    
//     xil_printf("\r\nCNN Prediction Results:\r\n");
//     xil_printf("========================\r\n");
    
//     for (i = 0; i < OUTPUT_SIZE; i++) {
//         xil_printf("Class %d: %d.%04d", i, 
//                    (int)predictions[i], 
//                    (int)((predictions[i] - (int)predictions[i]) * 10000));
        
//         if (predictions[i] > max_confidence) {
//             max_confidence = predictions[i];
//             predicted_class = i;
//         }
        
//         if (i == predicted_class) {
//             xil_printf(" <- PREDICTED");
//         }
//         xil_printf("\r\n");
//     }
    
//     xil_printf("\r\nFinal prediction: Class %d (confidence: %d.%04d)\r\n", 
//                predicted_class,
//                (int)max_confidence,
//                (int)((max_confidence - (int)max_confidence) * 10000));
// }

// // Performance test
// void performance_test() {
//     float test_input[INPUT_SIZE];
//     float test_output[OUTPUT_SIZE];
//     int i, j;
//     const int num_tests = 5;  // Reduced for faster testing
    
//     xil_printf("\r\nRunning performance test (%d inferences)...\r\n", num_tests);
    
//     // Create test data
//     create_test_image(test_input);
    
//     for (i = 0; i < num_tests; i++) {
//         // Slightly modify input for each test
//         for (j = 0; j < INPUT_SIZE; j++) {
//             test_input[j] += (float)(i % 10) / 1000.0f;
//         }
        
//         if (run_cnn_inference(test_input, test_output) != XST_SUCCESS) {
//             xil_printf("Performance test failed at iteration %d\r\n", i);
//             return;
//         }
        
//         xil_printf("Test %d completed\r\n", i + 1);
//     }
    
//     xil_printf("Performance test completed!\r\n");
// }

// // Main function
// int main() {
//     float input_image[INPUT_SIZE];
//     float output_predictions[OUTPUT_SIZE];
//     int status;
    
//     xil_printf("\r\n");
//     xil_printf("=================================\r\n");
//     xil_printf("CNN Accelerator Test Application\r\n");
//     xil_printf("=================================\r\n");
//     xil_printf("Running on Zynq ARM processor\r\n");
//     xil_printf("Platform: ZC706 Evaluation Board\r\n");
//     xil_printf("=================================\r\n\r\n");
    
//     // Initialize CNN IP
//     status = init_cnn_ip();
//     if (status != XST_SUCCESS) {
//         xil_printf("FATAL: CNN IP initialization failed!\r\n");
//         return XST_FAILURE;
//     }
    
//     // Create test input
//     create_test_image(input_image);
//     print_image_sample(input_image);
    
//     // Run single inference test
//     xil_printf("\r\nRunning single CNN inference test...\r\n");
//     status = run_cnn_inference(input_image, output_predictions);
//     if (status != XST_SUCCESS) {
//         xil_printf("ERROR: CNN inference failed!\r\n");
//         return XST_FAILURE;
//     }
    
//     // Print results
//     print_cnn_results(output_predictions);
    
//     // Run performance test
//     performance_test();
    
//     xil_printf("\r\n=================================\r\n");
//     xil_printf("CNN Accelerator test completed!\r\n");
//     xil_printf("=================================\r\n");
    
//     return XST_SUCCESS;
// }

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
    
    xil_printf("\r\n=================================\r\n");
    xil_printf("CNN Accelerator test completed!\r\n");
    xil_printf("=================================\r\n");
    
    return XST_SUCCESS;
}
