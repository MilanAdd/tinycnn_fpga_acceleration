#include "mnist_cnn_accelerator.h"
#include <iostream>
#include <cstdio>

// Simple testbench for the MNIST CNN accelerator
int main() {
    // Test input data (28x28 = 784 elements)
    float input_data[CNN_INPUT_SIZE];
    
    // Test output data (10 elements)
    float output_data[CNN_OUTPUT_SIZE];
    
    // Debug markers (16 elements)
    float debug_markers[CNN_DEBUG_SIZE];
    
    // Control signals
    int start_signal;
    int status_signal;
    
    printf("=== MNIST CNN Accelerator Testbench ===\n");
    
    // Initialize input with test pattern (simple gradient)
    printf("Initializing test input data...\n");
    for (int i = 0; i < CNN_INPUT_SIZE; i++) {
        input_data[i] = (float)(i % 256) / 255.0f;  // Simple test pattern
    }
    
    // Clear output buffers
    for (int i = 0; i < CNN_OUTPUT_SIZE; i++) {
        output_data[i] = -999.0f;  // Clear with sentinel value
    }
    
    // Clear debug markers
    for (int i = 0; i < CNN_DEBUG_SIZE; i++) {
        debug_markers[i] = -999.0f;  // Clear with sentinel value
    }
    
    // Test 1: Call with start_signal = 0 (should do nothing)
    printf("\nTest 1: Calling with start_signal = 0\n");
    start_signal = 0;
    status_signal = 0;
    
    mnist_cnn_accelerator(input_data, output_data, start_signal, &status_signal, debug_markers);
    
    printf("Status after start_signal=0: %d\n", status_signal);
    printf("Debug marker 0: %.1f (should be -999.0)\n", debug_markers[DEBUG_IP_STARTED]);
    
    // Test 2: Call with start_signal = 1 (should process)
    printf("\nTest 2: Calling with start_signal = 1\n");
    start_signal = 1;
    status_signal = 0;
    
    mnist_cnn_accelerator(input_data, output_data, start_signal, &status_signal, debug_markers);
    
    printf("Status after processing: %d (should be 2)\n", status_signal);
    
    // Check debug markers
    printf("\n=== Debug Markers ===\n");
    printf("IP Started: %.1f (should be 999.0)\n", debug_markers[DEBUG_IP_STARTED]);
    printf("Weights Init: %.1f (should be 888.0)\n", debug_markers[DEBUG_WEIGHTS_INIT]);
    printf("Input Sum: %.3f\n", debug_markers[DEBUG_INPUT_SUM]);
    printf("Conv Sum: %.3f\n", debug_markers[DEBUG_CONV_SUM]);
    printf("Pool Sum: %.3f\n", debug_markers[DEBUG_POOL_SUM]);
    printf("FC Weight[0][0]: %.6f\n", debug_markers[DEBUG_FC_WEIGHT_00]);
    printf("FC Weight[0][1]: %.6f\n", debug_markers[DEBUG_FC_WEIGHT_01]);
    printf("FC Weight[1][0]: %.6f\n", debug_markers[DEBUG_FC_WEIGHT_10]);
    printf("Complete: %.1f (should be 111.0)\n", debug_markers[DEBUG_COMPLETE]);
    
    // Check outputs
    printf("\n=== CNN Outputs ===\n");
    float max_output = output_data[0];
    int predicted_class = 0;
    
    for (int i = 0; i < CNN_OUTPUT_SIZE; i++) {
        printf("Class %d: %.6f\n", i, output_data[i]);
        if (output_data[i] > max_output) {
            max_output = output_data[i];
            predicted_class = i;
        }
    }
    
    printf("\nPredicted class: %d (confidence: %.6f)\n", predicted_class, max_output);
    
    // Test 3: Second call to test weight reuse
    printf("\nTest 3: Second call (weights should be cached)\n");
    
    // Modify input slightly
    for (int i = 0; i < 10; i++) {
        input_data[i] += 0.1f;
    }
    
    mnist_cnn_accelerator(input_data, output_data, start_signal, &status_signal, debug_markers);
    
    printf("Weights Init on 2nd call: %.1f (should be 777.0 - cached)\n", debug_markers[DEBUG_WEIGHTS_INIT]);
    printf("New predicted class: ");
    
    max_output = output_data[0];
    predicted_class = 0;
    for (int i = 1; i < CNN_OUTPUT_SIZE; i++) {
        if (output_data[i] > max_output) {
            max_output = output_data[i];
            predicted_class = i;
        }
    }
    printf("%d (confidence: %.6f)\n", predicted_class, max_output);
    
    // Validation checks
    printf("\n=== Validation ===\n");
    bool test_passed = true;
    
    if (status_signal != CNN_STATUS_DONE) {
        printf("❌ FAIL: Status should be %d (DONE), got %d\n", CNN_STATUS_DONE, status_signal);
        test_passed = false;
    } else {
        printf("✅ PASS: Status is DONE\n");
    }
    
    if (debug_markers[DEBUG_IP_STARTED] != 999.0f) {
        printf("❌ FAIL: IP started marker should be 999.0\n");
        test_passed = false;
    } else {
        printf("✅ PASS: IP started marker correct\n");
    }
    
    if (debug_markers[DEBUG_COMPLETE] != 111.0f) {
        printf("❌ FAIL: Completion marker should be 111.0\n");
        test_passed = false;
    } else {
        printf("✅ PASS: Completion marker correct\n");
    }
    
    // Check that outputs are not sentinel values
    bool outputs_changed = false;
    for (int i = 0; i < CNN_OUTPUT_SIZE; i++) {
        if (output_data[i] != -999.0f) {
            outputs_changed = true;
            break;
        }
    }
    
    if (!outputs_changed) {
        printf("❌ FAIL: Outputs were not updated\n");
        test_passed = false;
    } else {
        printf("✅ PASS: Outputs were updated\n")
    }
    
    printf("\n=== TESTBENCH RESULT ===\n");
    if (test_passed) {
        printf("✅ ALL TESTS PASSED! CNN accelerator is working correctly.\n");
        return 0;  // Success
    } else {
        printf("❌ SOME TESTS FAILED! Check the implementation.\n");
        return 1;  // Failure
    }
}
