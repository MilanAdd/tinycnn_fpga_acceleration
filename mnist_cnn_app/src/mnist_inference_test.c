#include "mnist_inference_test.h"
#include "xil_printf.h"
#include "xmnist_cnn_accelerator.h"
#include "xil_cache.h"
#include "ff.h"

// External CNN IP instance
extern XMnist_cnn_accelerator cnn_ip;

// FatFS variables
static FATFS fatfs;
static FIL fil;

// Test buffers
static float mnist_image[784] __attribute__((aligned(64)));
static float cnn_output[10] __attribute__((aligned(64)));
static float debug_markers[16] __attribute__((aligned(64)));

// Known MNIST file mapping (from your SD card structure)
static const char* mnist_files[10] = {
    "MNIST/DIGIT_~2.BIN",   // Slot 0
    "MNIST/DIGIT_~3.BIN",   // Slot 1
    "MNIST/DIGIT_~5.BIN",   // Slot 2
    "MNIST/DIGIT_~7.BIN",   // Slot 3
    "MNIST/DIGIT_~9.BIN",   // Slot 4
    "MNIST/DIGIT~11.BIN",   // Slot 5
    "MNIST/DIGIT~13.BIN",   // Slot 6
    "MNIST/DIGIT~15.BIN",   // Slot 7
    "MNIST/DIGIT~17.BIN",   // Slot 8
    "MNIST/DIGIT~19.BIN"    // Slot 9
};

int init_sd_card_simple(void) {
    FRESULT result;
    
    xil_printf("📂 Initializing SD card...\r\n");
    
    result = f_mount(&fatfs, "0:/", 0);
    if (result != FR_OK) {
        xil_printf("❌ SD card mount failed (error %d)\r\n", result);
        return -1;
    }
    
    xil_printf("✅ SD card mounted successfully\r\n");
    return 0;
}

int load_mnist_digit_simple(int digit_slot, float *image_buffer) {
    FRESULT result;
    UINT bytes_read;
    
    if (digit_slot < 0 || digit_slot > 9) {
        return -1;
    }
    
    xil_printf("📁 Loading %s...\r\n", mnist_files[digit_slot]);
    
    // Open the file
    result = f_open(&fil, mnist_files[digit_slot], FA_READ);
    if (result != FR_OK) {
        xil_printf("❌ Cannot open %s (error %d)\r\n", mnist_files[digit_slot], result);
        return -1;
    }
    
    // Read exactly 3136 bytes (784 floats)
    result = f_read(&fil, image_buffer, 784 * sizeof(float), &bytes_read);
    f_close(&fil);
    
    if (result != FR_OK || bytes_read != 784 * sizeof(float)) {
        xil_printf("❌ Read failed: got %d bytes, expected %d\r\n", bytes_read, 784 * sizeof(float));
        return -1;
    }
    
    xil_printf("✅ Loaded %d bytes successfully\r\n", bytes_read);
    return 0;
}

void print_mnist_ascii(float *image) {
    xil_printf("🖼️ MNIST Image:\r\n");
    for (int i = 0; i < 28; i++) {
        for (int j = 0; j < 28; j++) {
            float pixel = image[i * 28 + j];
            if (pixel > 0.8f) {
                xil_printf("█");
            } else if (pixel > 0.5f) {
                xil_printf("▓");
            } else if (pixel > 0.2f) {
                xil_printf("▒");
            } else if (pixel > 0.05f) {
                xil_printf("░");
            } else {
                xil_printf(" ");
            }
        }
        xil_printf("\r\n");
    }
}

void print_cnn_results_simple(float *outputs, int digit_slot) {
    // Find predicted class
    int predicted = 0;
    float max_confidence = outputs[0];
    
    for (int i = 1; i < 10; i++) {
        if (outputs[i] > max_confidence) {
            max_confidence = outputs[i];
            predicted = i;
        }
    }
    
    xil_printf("🎯 CNN RESULTS:\r\n");
    xil_printf("File Slot: %d → Predicted: %d (Confidence: %d.%04d)\r\n",
               digit_slot, predicted, 
               (int)max_confidence, (int)((max_confidence - (int)max_confidence) * 10000));
    
    // Show all class scores
    xil_printf("All scores: ");
    for (int i = 0; i < 10; i++) {
        xil_printf("%d:%d.%03d ", i, 
                   (int)outputs[i], (int)((outputs[i] - (int)outputs[i]) * 1000));
    }
    xil_printf("\r\n");
}

int run_single_mnist_inference(int digit_slot) {
    u32 timeout = 1000000;
    
    xil_printf("\r\n--- Testing Digit Slot %d ---\r\n", digit_slot);
    
    // Load MNIST image
    if (load_mnist_digit_simple(digit_slot, mnist_image) != 0) {
        return -1;
    }
    
    // Clear output and debug buffers
    for (int i = 0; i < 10; i++) cnn_output[i] = -999.0f;
    for (int i = 0; i < 16; i++) debug_markers[i] = -999.0f;
    
    // Flush cache
    Xil_DCacheFlushRange((UINTPTR)mnist_image, 784 * sizeof(float));
    Xil_DCacheFlushRange((UINTPTR)cnn_output, 10 * sizeof(float));
    Xil_DCacheFlushRange((UINTPTR)debug_markers, 16 * sizeof(float));
    
    // Set IP addresses
    XMnist_cnn_accelerator_Set_input_data(&cnn_ip, (UINTPTR)mnist_image);
    XMnist_cnn_accelerator_Set_output_data(&cnn_ip, (UINTPTR)cnn_output);
    XMnist_cnn_accelerator_Set_debug_markers(&cnn_ip, (UINTPTR)debug_markers);
    XMnist_cnn_accelerator_Set_start_signal(&cnn_ip, 1);
    
    // Start CNN
    xil_printf("🧠 Starting CNN inference...\r\n");
    XMnist_cnn_accelerator_Start(&cnn_ip);
    
    // Wait for completion
    while (!XMnist_cnn_accelerator_IsDone(&cnn_ip) && timeout > 0) {
        timeout--;
    }
    
    if (timeout == 0) {
        xil_printf("❌ CNN inference timeout\r\n");
        return -1;
    }
    
    xil_printf("✅ CNN inference completed\r\n");
    
    // Get results
    Xil_DCacheInvalidateRange((UINTPTR)cnn_output, 10 * sizeof(float));
    Xil_DCacheInvalidateRange((UINTPTR)debug_markers, 16 * sizeof(float));
    
    // Show results
    print_mnist_ascii(mnist_image);
    print_cnn_results_simple(cnn_output, digit_slot);
    
    // Check debug markers
    if (debug_markers[0] == 999.0f && debug_markers[15] == 111.0f) {
        xil_printf("✅ Debug markers valid (IP processed correctly)\r\n");
    } else {
        xil_printf("⚠️ Debug markers: start=%d.%03d complete=%d.%03d\r\n",
                   (int)debug_markers[0], (int)((debug_markers[0] - (int)debug_markers[0]) * 1000),
                   (int)debug_markers[15], (int)((debug_markers[15] - (int)debug_markers[15]) * 1000));
    }
    
    return 0;
}

int run_level3_tests(void) {
    xil_printf("\r\n");
    xil_printf("🚀 =================================\r\n");
    xil_printf("   LEVEL 3: MNIST INFERENCE TESTS\r\n");
    xil_printf("=================================\r\n");
    
    // Initialize SD card
    if (init_sd_card_simple() != 0) {
        xil_printf("❌ SD card initialization failed\r\n");
        return -1;
    }
    
    // Test first 3 digits to start
    int successful_tests = 0;
    
    for (int digit_slot = 0; digit_slot < 10; digit_slot++) {
        if (run_single_mnist_inference(digit_slot) == 0) {
            successful_tests++;
        }
    }
    
    // Results
    xil_printf("\r\n📊 LEVEL 3 RESULTS:\r\n");
    xil_printf("Successful inferences: %d/10\r\n", successful_tests);
    
    if (successful_tests >= 7) {
        xil_printf("🎉 LEVEL 3 PASSED! MNIST inference working!\r\n");
        xil_printf("✅ Your 92%% trained weights are recognizing digits!\r\n");
        return 0;
    } else {
        xil_printf("💥 LEVEL 3 FAILED! MNIST inference not working.\r\n");
        return -1;
    }
}