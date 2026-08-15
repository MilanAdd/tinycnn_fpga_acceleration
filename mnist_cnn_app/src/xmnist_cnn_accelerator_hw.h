// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2025.1 (64-bit)
// Tool Version Limit: 2025.05
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
// control
// 0x00 : Control signals
//        bit 0  - ap_start (Read/Write/COH)
//        bit 1  - ap_done (Read/COR)
//        bit 2  - ap_idle (Read)
//        bit 3  - ap_ready (Read/COR)
//        bit 7  - auto_restart (Read/Write)
//        bit 9  - interrupt (Read)
//        others - reserved
// 0x04 : Global Interrupt Enable Register
//        bit 0  - Global Interrupt Enable (Read/Write)
//        others - reserved
// 0x08 : IP Interrupt Enable Register (Read/Write)
//        bit 0 - enable ap_done interrupt (Read/Write)
//        bit 1 - enable ap_ready interrupt (Read/Write)
//        others - reserved
// 0x0c : IP Interrupt Status Register (Read/TOW)
//        bit 0 - ap_done (Read/TOW)
//        bit 1 - ap_ready (Read/TOW)
//        others - reserved
// 0x10 : Data signal of start_signal
//        bit 31~0 - start_signal[31:0] (Read/Write)
// 0x14 : reserved
// 0x18 : Data signal of status_signal
//        bit 31~0 - status_signal[31:0] (Read)
// 0x1c : Control signal of status_signal
//        bit 0  - status_signal_ap_vld (Read/COR)
//        others - reserved
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XMNIST_CNN_ACCELERATOR_CONTROL_ADDR_AP_CTRL            0x00
#define XMNIST_CNN_ACCELERATOR_CONTROL_ADDR_GIE                0x04
#define XMNIST_CNN_ACCELERATOR_CONTROL_ADDR_IER                0x08
#define XMNIST_CNN_ACCELERATOR_CONTROL_ADDR_ISR                0x0c
#define XMNIST_CNN_ACCELERATOR_CONTROL_ADDR_START_SIGNAL_DATA  0x10
#define XMNIST_CNN_ACCELERATOR_CONTROL_BITS_START_SIGNAL_DATA  32
#define XMNIST_CNN_ACCELERATOR_CONTROL_ADDR_STATUS_SIGNAL_DATA 0x18
#define XMNIST_CNN_ACCELERATOR_CONTROL_BITS_STATUS_SIGNAL_DATA 32
#define XMNIST_CNN_ACCELERATOR_CONTROL_ADDR_STATUS_SIGNAL_CTRL 0x1c

// control_r
// 0x00 : reserved
// 0x04 : reserved
// 0x08 : reserved
// 0x0c : reserved
// 0x10 : Data signal of input_data
//        bit 31~0 - input_data[31:0] (Read/Write)
// 0x14 : Data signal of input_data
//        bit 31~0 - input_data[63:32] (Read/Write)
// 0x18 : reserved
// 0x1c : Data signal of output_data
//        bit 31~0 - output_data[31:0] (Read/Write)
// 0x20 : Data signal of output_data
//        bit 31~0 - output_data[63:32] (Read/Write)
// 0x24 : reserved
// 0x28 : Data signal of debug_markers
//        bit 31~0 - debug_markers[31:0] (Read/Write)
// 0x2c : Data signal of debug_markers
//        bit 31~0 - debug_markers[63:32] (Read/Write)
// 0x30 : reserved
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XMNIST_CNN_ACCELERATOR_CONTROL_R_ADDR_INPUT_DATA_DATA    0x10
#define XMNIST_CNN_ACCELERATOR_CONTROL_R_BITS_INPUT_DATA_DATA    64
#define XMNIST_CNN_ACCELERATOR_CONTROL_R_ADDR_OUTPUT_DATA_DATA   0x1c
#define XMNIST_CNN_ACCELERATOR_CONTROL_R_BITS_OUTPUT_DATA_DATA   64
#define XMNIST_CNN_ACCELERATOR_CONTROL_R_ADDR_DEBUG_MARKERS_DATA 0x28
#define XMNIST_CNN_ACCELERATOR_CONTROL_R_BITS_DEBUG_MARKERS_DATA 64

