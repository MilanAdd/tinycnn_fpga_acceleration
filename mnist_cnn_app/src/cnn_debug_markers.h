#ifndef CNN_DEBUG_MARKERS_H
#define CNN_DEBUG_MARKERS_H

// Debug marker array size
#define DEBUG_MARKER_COUNT  16

// Debug marker indices (which element in the array)
#define DEBUG_IP_STARTED    0       // Marker: IP started processing
#define DEBUG_WEIGHTS_INIT  1       // Marker: Weight initialization status
#define DEBUG_INPUT_PIX0    2       // Marker: First input pixel value
#define DEBUG_INPUT_PIX1    3       // Marker: Second input pixel value  
#define DEBUG_INPUT_PIX2    4       // Marker: Third input pixel value
#define DEBUG_INPUT_PIX3    5       // Marker: Fourth input pixel value
#define DEBUG_INPUT_SUM     6       // Marker: Sum of all input pixels
#define DEBUG_CONV_SUM      7       // Marker: Sum of convolution outputs
#define DEBUG_POOL_SUM      8       // Marker: Sum of pooling outputs
#define DEBUG_POOL_00       9       // Marker: pool_buffer[0][0] value
#define DEBUG_POOL_01       10      // Marker: pool_buffer[0][1] value
#define DEBUG_POOL_10       11      // Marker: pool_buffer[1][0] value
#define DEBUG_FC_WEIGHT_00  12      // Marker: fc_weights[0][0] value
#define DEBUG_FC_WEIGHT_01  13      // Marker: fc_weights[0][1] value  
#define DEBUG_FC_WEIGHT_10  14      // Marker: fc_weights[1][0] value
#define DEBUG_COMPLETE      15      // Marker: Processing complete

// Expected marker values (what the HLS should write)
#define MARKER_IP_STARTED_VAL       999.0f      // IP started successfully
#define MARKER_WEIGHTS_INIT_VAL     888.0f      // Weights initialized first time
#define MARKER_WEIGHTS_CACHED_VAL   777.0f      // Weights already cached
#define MARKER_COMPLETE_VAL         111.0f      // Processing completed
#define MARKER_UNCHANGED_VAL        -999.0f     // Unchanged/uninitialized marker

// Marker validation results
typedef enum {
    MARKER_VALID = 0,           // Marker has expected value
    MARKER_INVALID = 1,         // Marker has unexpected value
    MARKER_UNCHANGED = 2        // Marker was not updated by IP
} marker_status_t;

// Function to validate a specific marker
marker_status_t validate_marker(float marker_value, float expected_value);

// Function to print marker status in readable format
void print_marker_status(int marker_index, float actual_value, float expected_value, marker_status_t status);

// Function to validate all critical markers
int validate_all_markers(float *debug_markers);

int run_level2_tests(void);


#endif // CNN_DEBUG_MARKERS_H