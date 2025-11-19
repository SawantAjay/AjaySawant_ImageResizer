# Image Resizing Project

This project resizes an input BMP image using three different interpolation methods:  
- NEAREST (INTER_NEAREST)  
- BILINEAR (INTER_LINEAR)  
- BICUBIC (INTER_CUBIC)  

It also measures the time taken to perform 1000 iterations of each resize method.

---

## Project Files

- `main.c`        → Main program, handles reading image, resizing, timing, and saving output.  
- `resize.c`      → Contains resize functions: nearest, bilinear, bicubic.  
- `resize.h`      → Header file for resize functions.  
- `image_io.c`    → Functions to read and write BMP images.  
- `image_io.h`    → Header file for image I/O.  
- `G178_2-1080.BMP` → Input image file.  
- `output_nearest.bmp`, `output_bilinear.bmp`, `output_bicubic.bmp` → Output resized images.  

---

## How to Build

1. Open a terminal in the project folder.  
2. Compile the program using GCC:

```bash
gcc main.c resize.c image_io.c -o resize_app -lm


//Installation instructions
1.VS Code → to open and edit the code.

2.MSYS2 / MinGW → provides the GCC compiler to build C code on Windows.

3.Standard C libraries → already included in GCC, no extra installation needed.
