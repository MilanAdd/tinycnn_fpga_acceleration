# CNN Accelerator for FPGA (Xilinx Zynq-7000)

![FPGA Hardware](https://img.shields.io/badge/Hardware-Xilinx_Zynq--7000-blue.svg)
![Language](https://img.shields.io/badge/Language-C++_%7C_Python_%7C_C-green.svg)
![Tools](https://img.shields.io/badge/Tools-Vivado_%7C_Vitis_HLS-orange.svg)
![Framework](https://img.shields.io/badge/Framework-TensorFlow-yellow.svg)

## Overview
This repository contains a full-stack, edge-AI acceleration project that deploys a Custom Convolutional Neural Network (CNN) onto a Xilinx Zynq-7000 FPGA. The accelerator achieves a **30× speedup over pure CPU inference**, demonstrating high-throughput, low-power edge AI capabilities.

The project encompasses the entire ML-to-Hardware pipeline: training the model in Python, synthesizing the inference engine into RTL using Vitis HLS, integrating the IP in Vivado, and validating the hardware on the ARM processor using Vitis.

### Key Highlights
* **Model Training & Quantization**: Trained a CNN on the MNIST dataset using Python and TensorFlow. Exported and quantized the weights for hardware deployment using fixed-point precision.
* **Hardware Acceleration (HLS)**: Developed a custom C++ inference pipeline and synthesized it into RTL using Vitis HLS, heavily optimizing for low latency and efficient resource utilization.
* **SoC Integration**: Built a block design in Vivado, integrating the custom HLS IP with the Zynq Processing System (PS) via AXI interfaces. Embedded the trained weights directly into FPGA logic to enable real-time, CPU-independent inference.
* **Embedded Software**: Wrote bare-metal C applications to drive the IP, feed input images, and benchmark the performance against CPU execution.

## Repository Structure

```text
├── model_training/          # Python/TensorFlow scripts for CNN training and weight export
├── cnn_accelerator/         # Vitis HLS project for synthesizing C++ inference pipeline to RTL IP
├── mnist_cnn_hls/           # Alternative/Versioned Vitis HLS project
├── vivado_cnn_accelerator/  # Vivado hardware project with block design and constraints
├── mnist_cnn_vivado/        # Alternative/Versioned Vivado project
├── cnn_accelerator_app/     # Vitis embedded C application running on the ARM cortex-A9
└── mnist_cnn_app/           # Inference testing application with performance benchmarking
```

## Architecture and Workflow

1. **Python/TensorFlow**: A CNN model is trained on MNIST. The weights and biases are extracted and converted into C-style headers representing fixed-point values to avoid expensive floating-point arithmetic on the FPGA.
2. **Vitis HLS**: The C++ inference pipeline reads the extracted weights. Pragmas (like PIPELINE, UNROLL, and ARRAY_PARTITION) are heavily utilized to maximize parallel execution and memory bandwidth. The output is a packaged AXI4-compliant IP block.
3. **Vivado**: The IP block is imported into a Vivado block design. It is hooked up to the Zynq-7000 PS via AXI Interconnects. A bitstream is generated.
4. **Vitis**: The generated `.xsa` hardware handoff is used to create a BSP. The embedded C application writes MNIST test images to the IP via memory-mapped registers, triggers the inference, and reads back the predicted classification and hardware cycle counts.

## Performance Results

* **Speedup**: Achieved an average **30× reduction in inference latency** when running on the Programmable Logic (PL) hardware accelerator compared to the Processing System (PS) ARM Cortex-A9 CPU.
* **Efficiency**: Real-time performance with minimized CPU utilization, highlighting the benefits of moving dense matrix-multiplication operations directly to the fabric.

## Getting Started

### Prerequisites
* Xilinx Vivado (Recommended v2022.2 or similar)
* Xilinx Vitis / Vitis HLS
* Python 3.x with TensorFlow (for retraining the model)
* A Zynq-7000 based development board (e.g., PYNQ-Z1, Zybo, Arty Z7)

### Build Instructions
1. **HLS Synthesis**: Open `cnn_accelerator` in Vitis HLS, run C-Synthesis, and Export RTL to package the IP.
2. **Hardware Design**: Open `vivado_cnn_accelerator` in Vivado. Ensure the IP repository paths are pointing to your newly generated HLS IP. Generate the bitstream and export the Hardware (`.xsa`).
3. **Software Build**: Import the `.xsa` into Vitis Workspace, build the platform project, and compile the `cnn_accelerator_app` application.
4. **Run**: Program the FPGA and run the application via JTAG/UART to see the inference results.

---
*Created as a showcase of ML Hardware Acceleration, RTL design, and SoC architecture.*
