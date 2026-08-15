#ifndef MNIST_LOADER_H
#define MNIST_LOADER_H

#include "xil_types.h"

// MNIST loader function declarations
int init_sd_card(void);
void list_directory_contents(void);
void check_filesystem_info(void);
void check_file_format(char *filename);
int load_mnist_image(int digit, int sample, float *image_buffer);
int load_specific_file(char *filename, float *image_buffer);
void print_mnist_image(float *image);
void run_mnist_test(void);
void test_all_mnist_files(void);
void run_enhanced_mnist_test(void);

#endif