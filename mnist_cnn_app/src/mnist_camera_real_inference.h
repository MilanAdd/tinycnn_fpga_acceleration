#ifndef MNIST_CAMERA_REAL_INFERENCE_H
#define MNIST_CAMERA_REAL_INFERENCE_H

#include "xil_types.h"
#include "xusbps.h"
#include "xstatus.h"

// USB Video Class (UVC) Constants
#define UVC_INTERFACE_CLASS             0x0E    // Video Class
#define UVC_INTERFACE_SUBCLASS_CONTROL  0x01    // Video Control
#define UVC_INTERFACE_SUBCLASS_STREAMING 0x02   // Video Streaming

// UVC Control Selectors
#define UVC_VC_HEADER                   0x01
#define UVC_VC_INPUT_TERMINAL           0x02
#define UVC_VC_OUTPUT_TERMINAL          0x03
#define UVC_VC_PROCESSING_UNIT          0x05

// UVC Streaming Interface Control Selectors
#define UVC_VS_PROBE_CONTROL            0x01
#define UVC_VS_COMMIT_CONTROL           0x02
#define UVC_VS_STILL_PROBE_CONTROL      0x03
#define UVC_VS_STILL_COMMIT_CONTROL     0x04

// Video Format Types
#define UVC_FORMAT_UNCOMPRESSED         0x04
#define UVC_FORMAT_MJPEG               0x06

// USB Request Types
#define USB_TYPE_CLASS                  0x20
#define USB_RECIP_INTERFACE            0x01
#define USB_DIR_OUT                    0x00
#define USB_DIR_IN                     0x80

// UVC Probe/Commit Control Structure
typedef struct __attribute__((packed)) {
    uint16_t bmHint;                    // Bitfield control
    uint8_t  bFormatIndex;              // Video format index
    uint8_t  bFrameIndex;               // Video frame index
    uint32_t dwFrameInterval;           // Frame interval in 100ns units
    uint16_t wKeyFrameRate;             // Key frame rate
    uint16_t wPFrameRate;               // PFrame rate
    uint16_t wCompQuality;              // Compression quality
    uint16_t wCompWindowSize;           // Compression window size
    uint16_t wDelay;                    // Internal video streaming delay
    uint32_t dwMaxVideoFrameSize;       // Maximum video frame size
    uint32_t dwMaxPayloadTransferSize;  // Maximum payload transfer size
    uint32_t dwClockFrequency;          // Device clock frequency
    uint8_t  bmFramingInfo;             // Framing information
    uint8_t  bPreferedVersion;          // Preferred version
    uint8_t  bMinVersion;               // Minimum version  
    uint8_t  bMaxVersion;               // Maximum version
} UVC_ProbeCommitControl;

// Camera device information
typedef struct {
    uint16_t vendor_id;
    uint16_t product_id;
    uint8_t  config_index;
    uint8_t  interface_index;
    uint8_t  video_streaming_interface;
    uint8_t  video_endpoint;
    uint16_t max_packet_size;
    uint32_t frame_size;
    uint16_t frame_width;
    uint16_t frame_height;
    uint8_t  bytes_per_pixel;
} UVC_CameraInfo;

// Main functions
int run_level4_real_tests(void);
int init_real_usb_camera(void);
int capture_real_camera_frame_28x28(float *mnist_buffer);
int cleanup_real_camera(void);

// USB Camera detection and enumeration
int usb_enumerate_devices(void);
int usb_detect_camera_device(UVC_CameraInfo *camera_info);
int usb_get_device_descriptor(uint8_t device_addr, uint8_t *descriptor_buffer);
int usb_get_configuration_descriptor(uint8_t device_addr, uint8_t *config_buffer);
int usb_parse_video_descriptors(uint8_t *config_desc, UVC_CameraInfo *camera_info);

// UVC Protocol implementation
int uvc_set_configuration(uint8_t device_addr, uint8_t config_value);
int uvc_set_interface(uint8_t device_addr, uint8_t interface, uint8_t alt_setting);
int uvc_probe_control(uint8_t device_addr, uint8_t interface, UVC_ProbeCommitControl *probe);
int uvc_commit_control(uint8_t device_addr, uint8_t interface, UVC_ProbeCommitControl *commit);
int uvc_start_streaming(uint8_t device_addr, uint8_t interface);
int uvc_stop_streaming(uint8_t device_addr, uint8_t interface);

// Frame capture and processing
int uvc_capture_frame(uint8_t device_addr, uint8_t endpoint, uint8_t *frame_buffer, uint32_t buffer_size);
int uvc_parse_frame_header(uint8_t *frame_data, uint32_t *payload_offset, uint32_t *payload_size);
int process_yuv_frame(uint8_t *yuv_data, int width, int height, uint8_t *rgb_output);
int process_mjpeg_frame(uint8_t *mjpeg_data, uint32_t data_size, uint8_t *rgb_output);

// Image processing (same as simulated version)
int convert_rgb_to_grayscale_real(uint8_t *rgb_data, uint8_t *gray_data, int width, int height);
int resize_image_real(uint8_t *input_image, int src_width, int src_height, float *output_28x28);

// Debug and utility functions
void print_usb_device_info(UVC_CameraInfo *info);
void print_uvc_probe_commit(UVC_ProbeCommitControl *control);
void debug_frame_header(uint8_t *frame_data);
int verify_camera_frame(uint8_t *frame_data, uint32_t frame_size);

// CNN inference functions
void print_mnist_ascii_real(float *image);
void print_cnn_results_real(float *outputs);
int run_single_real_camera_inference(void);

// Global camera state
extern XUsbPs usb_host_instance;
extern UVC_CameraInfo current_camera;
extern uint8_t camera_device_address;

#endif // MNIST_CAMERA_REAL_INFERENCE_H