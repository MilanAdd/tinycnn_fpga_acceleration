// cnn_ip_basic_test.h
#ifndef CNN_IP_BASIC_TEST_H
#define CNN_IP_BASIC_TEST_H

#include "xil_types.h"

// Test result structure
typedef struct {
    int test_passed;
    int error_code;
    char error_msg[256];
} test_result_t;

// Level 1: Basic IP communication tests
test_result_t test_ip_initialization(void);
test_result_t test_ip_ready_status(void);
test_result_t test_ip_memory_access(void);
test_result_t test_ip_basic_communication(void);

// Level 1 main test runner
int run_level1_tests(void);

#endif // CNN_IP_BASIC_TEST_H