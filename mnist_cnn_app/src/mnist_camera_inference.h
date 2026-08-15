#ifndef MNIST_CAMERA_INFERENCE_H
#define MNIST_CAMERA_INFERENCE_H

#include "xil_types.h"
#include "xusbps.h"        // Xilinx USB library

// Level 4: Camera-based MNIST inference main function
int run_level4_tests(void);

// USB Camera functions (similar to SD card functions in Level 3)
int init_usb_camera_simple(void);
int capture_camera_frame_28x28(float *mnist_buffer);
int camera_cleanup_simple(void);

// Image processing functions (camera-specific)
int resize_camera_image(uint8_t *raw_image, int raw_width, int raw_height, 
                       float *output_28x28);
int convert_rgb_to_grayscale(uint8_t *rgb_data, uint8_t *gray_data, 
                            int width, int height);
void normalize_image_to_float(uint8_t *gray_data, float *float_data, int size);

// USB Camera control functions
int usb_camera_detect(void);
int usb_camera_configure(int width, int height);
int usb_camera_start_streaming(void);
int usb_camera_capture_raw_frame(uint8_t *buffer, int buffer_size);
int usb_camera_stop_streaming(void);

// Debug and utility functions
void print_camera_info(void);
void print_raw_image_preview(uint8_t *data, int width, int height);

#endif // MNIST_CAMERA_INFERENCE_H