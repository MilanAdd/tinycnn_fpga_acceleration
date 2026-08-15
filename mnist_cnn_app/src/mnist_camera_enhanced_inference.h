#ifndef MNIST_CAMERA_REAL_INFERENCE_H
#define MNIST_CAMERA_REAL_INFERENCE_H

#include "xil_types.h"
#include "xusbps.h"
#include "xstatus.h"
#include <stdbool.h>

// USB Video Class (UVC) Constants
#define UVC_INTERFACE_CLASS             0x0E    // Video Class
#define UVC_INTERFACE_SUBCLASS_CONTROL  0x01    // Video Control
#define UVC_INTERFACE_SUBCLASS_STREAMING 0x02   // Video Streaming

// USB Standard Request Types (Enhanced)
#define USB_REQ_GET_STATUS              0x00
#define USB_REQ_CLEAR_FEATURE          0x01
#define USB_REQ_SET_FEATURE            0x03
#define USB_REQ_SET_ADDRESS            0x05
#define USB_REQ_GET_DESCRIPTOR         0x06
#define USB_REQ_SET_DESCRIPTOR         0x07
#define USB_REQ_GET_CONFIGURATION      0x08
#define USB_REQ_SET_CONFIGURATION      0x09
#define USB_REQ_GET_INTERFACE          0x0A
#define USB_REQ_SET_INTERFACE          0x0B

// USB Descriptor Types (Enhanced)
#define USB_DESC_TYPE_DEVICE           0x01
#define USB_DESC_TYPE_CONFIGURATION    0x02
#define USB_DESC_TYPE_STRING           0x03
#define USB_DESC_TYPE_INTERFACE        0x04
#define USB_DESC_TYPE_ENDPOINT         0x05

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
#define USB_TYPE_STANDARD              0x00
#define USB_TYPE_CLASS                 0x20
#define USB_TYPE_VENDOR                0x40
#define USB_RECIP_DEVICE               0x00
#define USB_RECIP_INTERFACE            0x01
#define USB_RECIP_ENDPOINT             0x02
#define USB_DIR_OUT                    0x00
#define USB_DIR_IN                     0x80

// USB Device States for Real Enumeration (Enhanced)
typedef enum {
    USB_DEVICE_STATE_DEFAULT = 0,
    USB_DEVICE_STATE_ADDRESSED,
    USB_DEVICE_STATE_CONFIGURED,
    USB_DEVICE_STATE_SUSPENDED
} usb_device_state_t;

// USB Setup Packet Structure (Real USB Protocol) - ENHANCED
typedef struct __attribute__((packed)) {
    uint8_t  bmRequestType;
    uint8_t  bRequest;
    uint16_t wValue;
    uint16_t wIndex;
    uint16_t wLength;
} usb_setup_packet_t;

// USB Device Descriptor (Real USB Structure) - ENHANCED
typedef struct __attribute__((packed)) {
    uint8_t  bLength;
    uint8_t  bDescriptorType;
    uint16_t bcdUSB;
    uint8_t  bDeviceClass;
    uint8_t  bDeviceSubClass;
    uint8_t  bDeviceProtocol;
    uint8_t  bMaxPacketSize0;
    uint16_t idVendor;
    uint16_t idProduct;
    uint16_t bcdDevice;
    uint8_t  iManufacturer;
    uint8_t  iProduct;
    uint8_t  iSerialNumber;
    uint8_t  bNumConfigurations;
} usb_device_descriptor_t;

// USB Configuration Descriptor - ENHANCED
typedef struct __attribute__((packed)) {
    uint8_t  bLength;
    uint8_t  bDescriptorType;
    uint16_t wTotalLength;
    uint8_t  bNumInterfaces;
    uint8_t  bConfigurationValue;
    uint8_t  iConfiguration;
    uint8_t  bmAttributes;
    uint8_t  bMaxPower;
} usb_config_descriptor_t;

// USB Interface Descriptor - ENHANCED
typedef struct __attribute__((packed)) {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bInterfaceNumber;
    uint8_t bAlternateSetting;
    uint8_t bNumEndpoints;
    uint8_t bInterfaceClass;
    uint8_t bInterfaceSubClass;
    uint8_t bInterfaceProtocol;
    uint8_t iInterface;
} usb_interface_descriptor_t;

// USB Endpoint Descriptor - ENHANCED
typedef struct __attribute__((packed)) {
    uint8_t  bLength;
    uint8_t  bDescriptorType;
    uint8_t  bEndpointAddress;
    uint8_t  bmAttributes;
    uint16_t wMaxPacketSize;
    uint8_t  bInterval;
} usb_endpoint_descriptor_t;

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

// Enhanced Camera device information
typedef struct {
    // Basic camera info (existing)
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
    
    // Enhanced fields for real USB (NEW)
    uint8_t  device_address;
    usb_device_state_t device_state;
    bool     is_configured;
    uint8_t  format_index;
    uint8_t  frame_index;
    uint8_t  video_control_interface;
    bool     real_usb_mode;             // Flag: true=real USB, false=simulated
} UVC_CameraInfo;

// Enhanced USB Host Controller State - NEW
typedef struct {
    XUsbPs usb_instance;
    uint32_t base_address;
    bool host_mode_enabled;
    bool port_power_enabled;
    uint8_t next_device_address;        // For device address assignment
} usb_host_controller_t;

// Main functions (existing)
int run_level4_real_tests(void);
int init_real_usb_camera(void);
int capture_real_camera_frame_28x28(float *mnist_buffer);
int cleanup_real_camera(void);

// Enhanced USB Host Functions (REAL Implementation) - NEW
int usb_host_controller_init(void);
int usb_host_enable_port_power(void);
int usb_host_detect_device_connection(void);
int usb_host_reset_device(void);
int usb_host_assign_device_address(uint8_t address);

// Real USB Transaction Functions - NEW
int usb_control_transfer(uint8_t dev_addr, usb_setup_packet_t *setup, 
                        uint8_t *data, uint16_t length, uint32_t timeout);
int usb_bulk_transfer(uint8_t dev_addr, uint8_t endpoint, 
                     uint8_t *data, uint16_t length, uint32_t timeout);

// Real USB Enumeration Functions (No Simulation) - NEW
int usb_enumerate_new_device(void);
int usb_get_device_descriptor_real(uint8_t dev_addr, usb_device_descriptor_t *desc);
int usb_get_config_descriptor_real(uint8_t dev_addr, uint8_t config_index, 
                                  uint8_t *buffer, uint16_t buffer_size);
int usb_set_device_configuration(uint8_t dev_addr, uint8_t config_value);
int usb_parse_configuration_descriptors(uint8_t *config_data, uint16_t length, UVC_CameraInfo *camera);

// Real UVC Camera Functions - NEW
int uvc_detect_camera_interfaces(UVC_CameraInfo *camera);
int uvc_initialize_camera(UVC_CameraInfo *camera);
int uvc_set_probe_commit_controls(UVC_CameraInfo *camera);
int uvc_start_video_streaming(UVC_CameraInfo *camera);
int uvc_stop_video_streaming(UVC_CameraInfo *camera);
int uvc_capture_video_frame(UVC_CameraInfo *camera, uint8_t *frame_buffer, uint32_t buffer_size);

// UVC Class-Specific Requests - NEW
int uvc_class_request(uint8_t dev_addr, uint8_t interface, uint8_t selector,
                     uint8_t request_type, uint8_t *data, uint16_t length);
int uvc_get_probe_control(uint8_t dev_addr, uint8_t interface, UVC_ProbeCommitControl *probe);
int uvc_set_probe_control(uint8_t dev_addr, uint8_t interface, UVC_ProbeCommitControl *probe);
int uvc_get_commit_control(uint8_t dev_addr, uint8_t interface, UVC_ProbeCommitControl *commit);
int uvc_set_commit_control(uint8_t dev_addr, uint8_t interface, UVC_ProbeCommitControl *commit);

// USB Camera detection and enumeration (existing but enhanced)
int usb_enumerate_devices(void);
int usb_detect_camera_device(UVC_CameraInfo *camera_info);
int usb_get_device_descriptor(uint8_t device_addr, uint8_t *descriptor_buffer);
int usb_get_configuration_descriptor(uint8_t device_addr, uint8_t *config_buffer);
int usb_parse_video_descriptors(uint8_t *config_desc, UVC_CameraInfo *camera_info);

// UVC Protocol implementation (existing)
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
void print_usb_descriptor_info(usb_device_descriptor_t *desc);  // NEW
void print_uvc_probe_commit(UVC_ProbeCommitControl *control);
void debug_frame_header(uint8_t *frame_data);
int verify_camera_frame(uint8_t *frame_data, uint32_t frame_size);

// Low-level USB register helpers - NEW
uint32_t usb_read_port_status(void);
void usb_write_port_control(uint32_t value);
int usb_wait_for_transfer_complete(uint32_t timeout);
void usb_setup_transfer_descriptor(uint8_t *buffer, uint32_t length, uint8_t endpoint);

// CNN inference functions
void print_mnist_ascii_real(float *image);
void print_cnn_results_real(float *outputs);
int run_single_real_camera_inference(void);

// Global camera state
extern XUsbPs usb_host_instance;               // Legacy (for compatibility)
extern usb_host_controller_t usb_host;         // NEW enhanced controller
extern UVC_CameraInfo current_camera;
extern uint8_t camera_device_address;

#endif // MNIST_CAMERA_REAL_INFERENCE_H