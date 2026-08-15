// MNIST SD Card Loader for ZC706
#include "mnist_loader.h"
#include "xil_printf.h"
#include "ff.h"
#include "xstatus.h"

// External functions from main.c
extern int run_cnn_inference(float *input_data, float *output_data);

// Constants from main application
#define INPUT_SIZE 784
#define OUTPUT_SIZE 10

// FatFS variables for SD card
static FATFS fatfs;
static FIL fil;

// Initialize SD card filesystem
int init_sd_card(void) {
    FRESULT result;
    
    xil_printf("Initializing SD card...\r\n");
    
    // Mount SD card
    result = f_mount(&fatfs, "0:/", 0);
    if (result != FR_OK) {
        xil_printf("ERROR: Failed to mount SD card (error %d)\r\n", result);
        return XST_FAILURE;
    }
    
    xil_printf("SD card mounted successfully\r\n");
    
    // Debug: List directory contents
    list_directory_contents();
    
    return XST_SUCCESS;
}

// Debug function to list SD card contents
void list_directory_contents(void) {
    FRESULT result;
    DIR dir;
    FILINFO fno;
    
    xil_printf("\r\n=== SD Card Directory Listing ===\r\n");
    
    // Check file system type
    check_filesystem_info();
    
    // List root directory
    xil_printf("Root directory (/):\r\n");
    result = f_opendir(&dir, "/");
    if (result == FR_OK) {
        while (1) {
            result = f_readdir(&dir, &fno);
            if (result != FR_OK || fno.fname[0] == 0) break;
            
            if (fno.fattrib & AM_DIR) {
                xil_printf("  [DIR]  %s\r\n", fno.fname);
            } else {
                xil_printf("  [FILE] %s (%ld bytes)\r\n", fno.fname, fno.fsize);
            }
        }
        f_closedir(&dir);
    } else {
        xil_printf("  ERROR: Cannot open root directory (error %d)\r\n", result);
    }
    
    // Check if mnist folder exists
    xil_printf("\r\nChecking for 'mnist' folder...\r\n");
    result = f_opendir(&dir, "mnist");
    if (result == FR_OK) {
        xil_printf("mnist directory contents:\r\n");
        while (1) {
            result = f_readdir(&dir, &fno);
            if (result != FR_OK || fno.fname[0] == 0) break;
            
            if (fno.fattrib & AM_DIR) {
                xil_printf("  [DIR]  %s\r\n", fno.fname);
            } else {
                xil_printf("  [FILE] %s (%ld bytes)\r\n", fno.fname, fno.fsize);
            }
        }
        f_closedir(&dir);
    } else {
        xil_printf("  mnist folder not found (error %d)\r\n", result);
        
        // Try MNIST (uppercase)
        result = f_opendir(&dir, "MNIST");
        if (result == FR_OK) {
            xil_printf("MNIST (uppercase) directory contents:\r\n");
            while (1) {
                result = f_readdir(&dir, &fno);
                if (result != FR_OK || fno.fname[0] == 0) break;
                
                if (fno.fattrib & AM_DIR) {
                    xil_printf("  [DIR]  %s\r\n", fno.fname);
                } else {
                    xil_printf("  [FILE] %s (%ld bytes)\r\n", fno.fname, fno.fsize);
                }
            }
            f_closedir(&dir);
        } else {
            xil_printf("MNIST (uppercase) not found\r\n");
        }
    }
    
    xil_printf("=== End Directory Listing ===\r\n\r\n");
}

// Check filesystem information
void check_filesystem_info(void) {
    FATFS *fs;
    DWORD fre_clust, fre_sect, tot_sect;
    FRESULT result;
    
    xil_printf("\r\n--- Filesystem Information ---\r\n");
    
    // Get volume information
    result = f_getfree("0:", &fre_clust, &fs);
    if (result == FR_OK) {
        // Get total sectors and free sectors
        tot_sect = (fs->n_fatent - 2) * fs->csize;
        fre_sect = fre_clust * fs->csize;
        
        xil_printf("File System Type: ");
        switch (fs->fs_type) {
            case FS_FAT12: xil_printf("FAT12\r\n"); break;
            case FS_FAT16: xil_printf("FAT16\r\n"); break;
            case FS_FAT32: xil_printf("FAT32\r\n"); break;
            case FS_EXFAT: xil_printf("exFAT\r\n"); break;
            default: xil_printf("Unknown (%d)\r\n", fs->fs_type); break;
        }
        
        xil_printf("Cluster Size: %d sectors\r\n", fs->csize);
        xil_printf("Sector Size: %d bytes\r\n", 512); // Standard sector size
        xil_printf("Total Space: %ld KB\r\n", tot_sect / 2);
        xil_printf("Free Space: %ld KB\r\n", fre_sect / 2);
        
        // Check if files are larger than cluster size
        DWORD cluster_bytes = fs->csize * 512;
        xil_printf("Cluster Size: %ld bytes\r\n", cluster_bytes);
        
    } else {
        xil_printf("Cannot get filesystem info (error %d)\r\n", result);
    }
    
    xil_printf("--- End Filesystem Info ---\r\n");
}

// Check individual file format and content
void check_file_format(char *filename) {
    FRESULT result;
    UINT bytes_read;
    char filepath[128];
    float test_data[10];  // Read first 10 floats
    
    sprintf(filepath, "MNIST/%s", filename);
    xil_printf("\r\n    Checking file: %s\r\n", filepath);
    
    // Open file for reading
    result = f_open(&fil, filepath, FA_READ);
    if (result != FR_OK) {
        xil_printf("    Cannot open file (error %d)\r\n", result);
        return;
    }
    
    // Get actual file size
    DWORD actual_size = f_size(&fil);
    xil_printf("    Actual file size: %ld bytes\r\n", actual_size);
    
    // Read first 40 bytes (10 floats)
    result = f_read(&fil, test_data, sizeof(test_data), &bytes_read);
    if (result == FR_OK && bytes_read > 0) {
        xil_printf("    Read %d bytes successfully\r\n", bytes_read);
        xil_printf("    First 10 values as floats:\r\n");
        for (int i = 0; i < (bytes_read / sizeof(float)) && i < 10; i++) {
            xil_printf("      [%d]: %d.%06d\r\n", i, 
                       (int)test_data[i], 
                       (int)((test_data[i] - (int)test_data[i]) * 1000000));
        }
        
    } else {
        xil_printf("    Cannot read file data (error %d)\r\n", result);
    }
    
    f_close(&fil);
}

// Load MNIST image from SD card - SINGLE DEFINITION
int load_mnist_image(int digit, int sample, float *image_buffer) {
    FRESULT result;
    UINT bytes_read;
    char filename[64];
    
    // Based on your directory listing, map digits to actual filenames
    char possible_names[10][64];
    sprintf(possible_names[0], "MNIST/DIGIT_~2.BIN");   // File slot 0
    sprintf(possible_names[1], "MNIST/DIGIT_~3.BIN");   // File slot 1  
    sprintf(possible_names[2], "MNIST/DIGIT_~5.BIN");   // File slot 2
    sprintf(possible_names[3], "MNIST/DIGIT_~7.BIN");   // File slot 3
    sprintf(possible_names[4], "MNIST/DIGIT_~9.BIN");   // File slot 4
    sprintf(possible_names[5], "MNIST/DIGIT~11.BIN");   // File slot 5
    sprintf(possible_names[6], "MNIST/DIGIT~13.BIN");   // File slot 6
    sprintf(possible_names[7], "MNIST/DIGIT~15.BIN");   // File slot 7
    sprintf(possible_names[8], "MNIST/DIGIT~17.BIN");   // File slot 8
    sprintf(possible_names[9], "MNIST/DIGIT~19.BIN");   // File slot 9
    
    if (digit < 0 || digit > 9) {
        xil_printf("Invalid digit: %d\r\n", digit);
        return XST_FAILURE;
    }
    
    strcpy(filename, possible_names[digit]);
    xil_printf("Trying: %s...\r\n", filename);
    
    // Open file
    result = f_open(&fil, filename, FA_READ);
    if (result != FR_OK) {
        xil_printf("Cannot open %s (error %d)\r\n", filename, result);
        return XST_FAILURE;
    }
    
    // Get file size (ignore the bogus size reported)
    DWORD file_size = f_size(&fil);
    xil_printf("File opened successfully, size: %ld bytes\r\n", file_size);
    
    // Read exactly 3136 bytes (784 floats), ignore reported file size
    xil_printf("Attempting to read %d bytes (784 floats)...\r\n", INPUT_SIZE * sizeof(float));
    
    result = f_read(&fil, image_buffer, INPUT_SIZE * sizeof(float), &bytes_read);
    
    f_close(&fil);
    
    if (result == FR_OK && bytes_read == INPUT_SIZE * sizeof(float)) {
        xil_printf("Successfully loaded %d bytes from %s\r\n", bytes_read, filename);
        
        // Quick sanity check - look at first few values
        xil_printf("First 5 pixel values: ");
        for (int i = 0; i < 5; i++) {
            xil_printf("%.3f ", image_buffer[i]);
        }
        xil_printf("\r\n");
        
        return XST_SUCCESS;
    } else {
        xil_printf("Read failed: result=%d, bytes_read=%d (expected %d)\r\n", 
                   result, bytes_read, INPUT_SIZE * sizeof(float));
        return XST_FAILURE;
    }
}

// Print MNIST image in ASCII art
void print_mnist_image(float *image) {
    xil_printf("MNIST image preview:\r\n");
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

// Test MNIST digits from SD card - CLEAN VERSION
void run_mnist_test(void) {
    float mnist_image[INPUT_SIZE];
    float cnn_output[OUTPUT_SIZE];
    int correct_predictions = 0;
    int total_tests = 0;
    
    xil_printf("\r\n");
    xil_printf("========================================\r\n");
    xil_printf("MNIST Digit Recognition Test\r\n");
    xil_printf("========================================\r\n");
    
    // Test all 10 file slots
    for (int digit = 0; digit <= 9; digit++) {
        xil_printf("\r\n--- Testing Digit %d ---\r\n", digit);
        
        // Load MNIST image from SD card
        if (load_mnist_image(digit, 0, mnist_image) != XST_SUCCESS) {
            xil_printf("Skipping digit %d (file not found)\r\n", digit);
            continue;
        }
        
        // Show image preview
        print_mnist_image(mnist_image);
        
        // Run CNN inference
        xil_printf("Starting CNN inference...\r\n");
        if (run_cnn_inference(mnist_image, cnn_output) != XST_SUCCESS) {
            xil_printf("ERROR: CNN inference failed for digit %d\r\n", digit);
            continue;
        }
        xil_printf("CNN inference completed successfully\r\n");
        
        // Find predicted class
        int predicted = 0;
        float max_confidence = cnn_output[0];
        for (int i = 1; i < OUTPUT_SIZE; i++) {
            if (cnn_output[i] > max_confidence) {
                max_confidence = cnn_output[i];
                predicted = i;
            }
        }
        
        total_tests++;
        
        // Check if correct (NOTE: files may not match expected digits!)
        // DON'T compare to digit number since files are mislabeled!
        xil_printf("File Slot: %d, Predicted: %d, Confidence: %d.%04d\r\n",
                   digit, predicted, (int)max_confidence, (int)((max_confidence - (int)max_confidence) * 10000));
        xil_printf("LOOK AT ASCII ART - What digit do YOU actually see?\r\n");
        
        // Show all class scores for debugging (using integer format)
        xil_printf("All class scores: ");
        for (int i = 0; i < OUTPUT_SIZE; i++) {
            xil_printf("%d:%d.%04d ", i, (int)cnn_output[i], (int)((cnn_output[i] - (int)cnn_output[i]) * 10000));
        }
        xil_printf("\r\n");
        
        // Debug: Show raw CNN outputs to understand the "always 9" problem
        xil_printf("DEBUG - Raw CNN outputs:\r\n");
        for (int i = 0; i < OUTPUT_SIZE; i++) {
            xil_printf("  Class %d: %d.%06d\r\n", i, (int)cnn_output[i], (int)((cnn_output[i] - (int)cnn_output[i]) * 1000000));
        }
    }
    
    // Final results
    xil_printf("\r\n========================================\r\n");
    xil_printf("MNIST Test Results\r\n");
    xil_printf("========================================\r\n");
    xil_printf("Total files tested: %d\r\n", total_tests);
    xil_printf("NOTE: Files don't match expected digits!\r\n");
    xil_printf("Compare ASCII art to predictions manually.\r\n");
    xil_printf("If always predicts 9, check CNN weights/bias.\r\n");
}