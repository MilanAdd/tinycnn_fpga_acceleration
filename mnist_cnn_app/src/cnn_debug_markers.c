#include "cnn_debug_markers.h"
#include "xil_printf.h"
#include <string.h>    // Add this for strcpy, sprintf
#include <string.h>

marker_status_t validate_marker(float marker_value, float expected_value) {
    // Check if marker was unchanged (sentinel value)
    if (marker_value == MARKER_UNCHANGED_VAL) {
        return MARKER_UNCHANGED;
    }
    
    // Check if marker matches expected value (with small tolerance)
    float diff = marker_value - expected_value;
    if (diff < 0) diff = -diff;  // Absolute value
    
    if (diff < 0.001f) {  // Small tolerance for floating point comparison
        return MARKER_VALID;
    } else {
        return MARKER_INVALID;
    }
}

void print_marker_status(int marker_index, float actual_value, float expected_value, marker_status_t status) {
    char marker_name[32];
    
    // Get marker name
    switch (marker_index) {
        case DEBUG_IP_STARTED:   strcpy(marker_name, "IP_STARTED"); break;
        case DEBUG_WEIGHTS_INIT: strcpy(marker_name, "WEIGHTS_INIT"); break;
        case DEBUG_INPUT_SUM:    strcpy(marker_name, "INPUT_SUM"); break;
        case DEBUG_CONV_SUM:     strcpy(marker_name, "CONV_SUM"); break;
        case DEBUG_POOL_SUM:     strcpy(marker_name, "POOL_SUM"); break;
        case DEBUG_FC_WEIGHT_00: strcpy(marker_name, "FC_WEIGHT_00"); break;
        case DEBUG_FC_WEIGHT_01: strcpy(marker_name, "FC_WEIGHT_01"); break;
        case DEBUG_FC_WEIGHT_10: strcpy(marker_name, "FC_WEIGHT_10"); break;
        case DEBUG_COMPLETE:     strcpy(marker_name, "COMPLETE"); break;
        default: sprintf(marker_name, "MARKER_%d", marker_index); break;
    }
    
    // Print status with appropriate symbol
    switch (status) {
        case MARKER_VALID:
            xil_printf("✅ %s: %d.%03d (expected %d.%03d)\r\n", 
                       marker_name, 
                       (int)actual_value, (int)((actual_value - (int)actual_value) * 1000),
                       (int)expected_value, (int)((expected_value - (int)expected_value) * 1000));
            break;
        case MARKER_INVALID:
            xil_printf("❌ %s: %d.%03d (expected %d.%03d) - MISMATCH\r\n", 
                       marker_name,
                       (int)actual_value, (int)((actual_value - (int)actual_value) * 1000),
                       (int)expected_value, (int)((expected_value - (int)expected_value) * 1000));
            break;
        case MARKER_UNCHANGED:
            xil_printf("⚠️ %s: %d.%03d - UNCHANGED (IP didn't update)\r\n", 
                       marker_name,
                       (int)actual_value, (int)((actual_value - (int)actual_value) * 1000));
            break;
    }
}

int validate_all_markers(float *debug_markers) {
    int valid_count = 0;
    int total_critical = 0;
    marker_status_t status;
    
    xil_printf("\r\n🔍 VALIDATING DEBUG MARKERS:\r\n");
    
    // Critical marker 1: IP Started
    total_critical++;
    status = validate_marker(debug_markers[DEBUG_IP_STARTED], MARKER_IP_STARTED_VAL);
    print_marker_status(DEBUG_IP_STARTED, debug_markers[DEBUG_IP_STARTED], MARKER_IP_STARTED_VAL, status);
    if (status == MARKER_VALID) valid_count++;
    
    // Critical marker 2: Weights initialization
    total_critical++;
    float weights_expected = MARKER_WEIGHTS_INIT_VAL;  // Could be 888.0 or 777.0
    if (debug_markers[DEBUG_WEIGHTS_INIT] == MARKER_WEIGHTS_CACHED_VAL) {
        weights_expected = MARKER_WEIGHTS_CACHED_VAL;
    }
    status = validate_marker(debug_markers[DEBUG_WEIGHTS_INIT], weights_expected);
    print_marker_status(DEBUG_WEIGHTS_INIT, debug_markers[DEBUG_WEIGHTS_INIT], weights_expected, status);
    if (status == MARKER_VALID) valid_count++;
    
    // Critical marker 3: Processing complete
    total_critical++;
    status = validate_marker(debug_markers[DEBUG_COMPLETE], MARKER_COMPLETE_VAL);
    print_marker_status(DEBUG_COMPLETE, debug_markers[DEBUG_COMPLETE], MARKER_COMPLETE_VAL, status);
    if (status == MARKER_VALID) valid_count++;
    
    // Show processing stage markers (informational)
    xil_printf("\r\n📊 PROCESSING STAGE MARKERS:\r\n");
    xil_printf("Input Sum: %d.%03d\r\n", 
               (int)debug_markers[DEBUG_INPUT_SUM], 
               (int)((debug_markers[DEBUG_INPUT_SUM] - (int)debug_markers[DEBUG_INPUT_SUM]) * 1000));
    xil_printf("Conv Sum: %d.%03d\r\n", 
               (int)debug_markers[DEBUG_CONV_SUM], 
               (int)((debug_markers[DEBUG_CONV_SUM] - (int)debug_markers[DEBUG_CONV_SUM]) * 1000));
    xil_printf("Pool Sum: %d.%03d\r\n", 
               (int)debug_markers[DEBUG_POOL_SUM], 
               (int)((debug_markers[DEBUG_POOL_SUM] - (int)debug_markers[DEBUG_POOL_SUM]) * 1000));
    
    // Show weight markers (informational)
    xil_printf("\r\n⚖️ WEIGHT MARKERS:\r\n");
    xil_printf("FC Weight[0][0]: %d.%06d\r\n", 
               (int)debug_markers[DEBUG_FC_WEIGHT_00],
               (int)((debug_markers[DEBUG_FC_WEIGHT_00] - (int)debug_markers[DEBUG_FC_WEIGHT_00]) * 1000000));
    xil_printf("FC Weight[0][1]: %d.%06d\r\n", 
               (int)debug_markers[DEBUG_FC_WEIGHT_01],
               (int)((debug_markers[DEBUG_FC_WEIGHT_01] - (int)debug_markers[DEBUG_FC_WEIGHT_01]) * 1000000));
    xil_printf("FC Weight[1][0]: %d.%06d\r\n", 
               (int)debug_markers[DEBUG_FC_WEIGHT_10],
               (int)((debug_markers[DEBUG_FC_WEIGHT_10] - (int)debug_markers[DEBUG_FC_WEIGHT_10]) * 1000000));
    
    // Summary
    xil_printf("\r\n📋 MARKER VALIDATION SUMMARY:\r\n");
    xil_printf("Critical markers valid: %d/%d\r\n", valid_count, total_critical);
    
    if (valid_count == total_critical) {
        xil_printf("✅ ALL CRITICAL MARKERS VALID - IP is working correctly!\r\n");
        return 1;  // Success
    } else {
        xil_printf("❌ SOME CRITICAL MARKERS FAILED - IP has issues!\r\n");
        return 0;  // Failure
    }
}

// Add this function to cnn_debug_markers.c
int run_level2_tests(void) {
    xil_printf("\r\n");
    xil_printf("🚀 =================================\r\n");
    xil_printf("   LEVEL 2: DEBUG MARKER TESTS\r\n");
    xil_printf("=================================\r\n");
    
    xil_printf("🔧 Testing debug marker validation functions...\r\n");
    
    // Test with dummy markers
    float test_markers[16];
    test_markers[DEBUG_IP_STARTED] = 999.0f;
    test_markers[DEBUG_COMPLETE] = 111.0f;
    test_markers[DEBUG_WEIGHTS_INIT] = 888.0f;
    
    int result = validate_all_markers(test_markers);
    
    if (result) {
        xil_printf("✅ LEVEL 2 PASSED! Debug marker validation working!\r\n");
        return 0;
    } else {
        xil_printf("❌ LEVEL 2 FAILED! Debug marker validation issues!\r\n");
        return -1;
    }
}