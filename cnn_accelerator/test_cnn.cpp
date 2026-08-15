#include "cnn_accelerator.h"
#include <iostream>
#include <iomanip>

int main() {
    // Allocate test data
    static float input_data[INPUT_SIZE];    // 784 elements
    static float output_data[OUTPUT_SIZE];  // 10 elements
    int start_signal = 0;
    int status_signal = 0;
    
    // Initialize test input with simple pattern
    std::cout << "Initializing test input..." << std::endl;
    for (int i = 0; i < INPUT_SIZE; i++) {
        input_data[i] = (float)(i % 256) / 255.0f;
    }
    
    // Initialize output
    for (int i = 0; i < OUTPUT_SIZE; i++) {
        output_data[i] = 0.0f;
    }
    
    std::cout << "Starting CNN accelerator..." << std::endl;
    start_signal = CMD_START;
    
    // Call the accelerator function
    cnn_accelerator(input_data, output_data, start_signal, &status_signal);
    
    // Check results
    std::cout << "CNN Accelerator Results:" << std::endl;
    std::cout << "Status signal: " << status_signal << std::endl;
    std::cout << "Output predictions:" << std::endl;
    
    for (int i = 0; i < OUTPUT_SIZE; i++) {
        std::cout << "Class " << i << ": " << std::fixed << std::setprecision(6) 
                  << output_data[i] << std::endl;
    }
    
    // Find predicted class
    int predicted_class = 0;
    float max_val = output_data[0];
    for (int i = 1; i < OUTPUT_SIZE; i++) {
        if (output_data[i] > max_val) {
            max_val = output_data[i];
            predicted_class = i;
        }
    }
    
    std::cout << "Predicted class: " << predicted_class << " (confidence: " 
              << max_val << ")" << std::endl;
    
    // Test validation
    if (status_signal == 2) {
        std::cout << "TEST PASSED!" << std::endl;
        return 0;
    } else {
        std::cout << "TEST FAILED! Status: " << status_signal << std::endl;
        return 1;
    }
}