#ifndef SOFTWARE_CNN_H
#define SOFTWARE_CNN_H

// Software CNN function declarations
void software_cnn_inference(float *input_data, float *output_data);
int compare_results(float *hw_results, float *sw_results, int count, float tolerance);
void run_hw_sw_comparison_test(void);

#endif