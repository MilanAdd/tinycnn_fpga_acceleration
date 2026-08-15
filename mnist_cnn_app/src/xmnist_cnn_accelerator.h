// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2025.1 (64-bit)
// Tool Version Limit: 2025.05
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XMNIST_CNN_ACCELERATOR_H
#define XMNIST_CNN_ACCELERATOR_H

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#ifndef __linux__
#include "xil_types.h"
#include "xil_assert.h"
#include "xstatus.h"
#include "xil_io.h"
#else
#include <stdint.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stddef.h>
#endif
#include "xmnist_cnn_accelerator_hw.h"

/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#else
typedef struct {
#ifdef SDT
    char *Name;
#else
    u16 DeviceId;
#endif
    u64 Control_BaseAddress;
    u64 Control_r_BaseAddress;
} XMnist_cnn_accelerator_Config;
#endif

typedef struct {
    u64 Control_BaseAddress;
    u64 Control_r_BaseAddress;
    u32 IsReady;
} XMnist_cnn_accelerator;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XMnist_cnn_accelerator_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XMnist_cnn_accelerator_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XMnist_cnn_accelerator_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XMnist_cnn_accelerator_ReadReg(BaseAddress, RegOffset) \
    *(volatile u32*)((BaseAddress) + (RegOffset))

#define Xil_AssertVoid(expr)    assert(expr)
#define Xil_AssertNonvoid(expr) assert(expr)

#define XST_SUCCESS             0
#define XST_DEVICE_NOT_FOUND    2
#define XST_OPEN_DEVICE_FAILED  3
#define XIL_COMPONENT_IS_READY  1
#endif

/************************** Function Prototypes *****************************/
#ifndef __linux__
#ifdef SDT
int XMnist_cnn_accelerator_Initialize(XMnist_cnn_accelerator *InstancePtr, UINTPTR BaseAddress);
XMnist_cnn_accelerator_Config* XMnist_cnn_accelerator_LookupConfig(UINTPTR BaseAddress);
#else
int XMnist_cnn_accelerator_Initialize(XMnist_cnn_accelerator *InstancePtr, u16 DeviceId);
XMnist_cnn_accelerator_Config* XMnist_cnn_accelerator_LookupConfig(u16 DeviceId);
#endif
int XMnist_cnn_accelerator_CfgInitialize(XMnist_cnn_accelerator *InstancePtr, XMnist_cnn_accelerator_Config *ConfigPtr);
#else
int XMnist_cnn_accelerator_Initialize(XMnist_cnn_accelerator *InstancePtr, const char* InstanceName);
int XMnist_cnn_accelerator_Release(XMnist_cnn_accelerator *InstancePtr);
#endif

void XMnist_cnn_accelerator_Start(XMnist_cnn_accelerator *InstancePtr);
u32 XMnist_cnn_accelerator_IsDone(XMnist_cnn_accelerator *InstancePtr);
u32 XMnist_cnn_accelerator_IsIdle(XMnist_cnn_accelerator *InstancePtr);
u32 XMnist_cnn_accelerator_IsReady(XMnist_cnn_accelerator *InstancePtr);
void XMnist_cnn_accelerator_EnableAutoRestart(XMnist_cnn_accelerator *InstancePtr);
void XMnist_cnn_accelerator_DisableAutoRestart(XMnist_cnn_accelerator *InstancePtr);

void XMnist_cnn_accelerator_Set_start_signal(XMnist_cnn_accelerator *InstancePtr, u32 Data);
u32 XMnist_cnn_accelerator_Get_start_signal(XMnist_cnn_accelerator *InstancePtr);
u32 XMnist_cnn_accelerator_Get_status_signal(XMnist_cnn_accelerator *InstancePtr);
u32 XMnist_cnn_accelerator_Get_status_signal_vld(XMnist_cnn_accelerator *InstancePtr);
void XMnist_cnn_accelerator_Set_input_data(XMnist_cnn_accelerator *InstancePtr, u64 Data);
u64 XMnist_cnn_accelerator_Get_input_data(XMnist_cnn_accelerator *InstancePtr);
void XMnist_cnn_accelerator_Set_output_data(XMnist_cnn_accelerator *InstancePtr, u64 Data);
u64 XMnist_cnn_accelerator_Get_output_data(XMnist_cnn_accelerator *InstancePtr);
void XMnist_cnn_accelerator_Set_debug_markers(XMnist_cnn_accelerator *InstancePtr, u64 Data);
u64 XMnist_cnn_accelerator_Get_debug_markers(XMnist_cnn_accelerator *InstancePtr);

void XMnist_cnn_accelerator_InterruptGlobalEnable(XMnist_cnn_accelerator *InstancePtr);
void XMnist_cnn_accelerator_InterruptGlobalDisable(XMnist_cnn_accelerator *InstancePtr);
void XMnist_cnn_accelerator_InterruptEnable(XMnist_cnn_accelerator *InstancePtr, u32 Mask);
void XMnist_cnn_accelerator_InterruptDisable(XMnist_cnn_accelerator *InstancePtr, u32 Mask);
void XMnist_cnn_accelerator_InterruptClear(XMnist_cnn_accelerator *InstancePtr, u32 Mask);
u32 XMnist_cnn_accelerator_InterruptGetEnabled(XMnist_cnn_accelerator *InstancePtr);
u32 XMnist_cnn_accelerator_InterruptGetStatus(XMnist_cnn_accelerator *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
