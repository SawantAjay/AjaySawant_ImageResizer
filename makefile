Q & A

1) From where OpenCV should be installed?
-->OpenCV is not required for this submission because the project is implemented completely in C using custom functions.

2) How to include the paths?
-->No external libraries are used, so don’t need to set any include paths. All code uses standard C headers.

3) Write your custom resize function in C++ using OpenCV?
-->This project uses custom C functions (resize_nearest, resize_bilinear, resize_bicubic) to resize BMP images. OpenCV is not used. Timing is measured for each method.

4) Can I complete the assignment using Python instead of C++?
-->No, this project is done entirely in C, not Python or C++.

5) In which IDE do I need to write the assignment?
-->Any IDE can be used. This project was developed and tested in VS Code with MSYS2 MinGW GCC.

6) What is this fatal error opencv2/highgui.hpp: No such file or directory? 
When you see such errors. It clearly states that you have not installed opencv properly 
or are not able to set the include path correctly. 
-->Not applicable.

7) How to compile C++ code that contains the OpenCV library without Makefile?
-->Not applicable. This project is written in C only, using GCC. Compile using: gcc main.c resize.c image_io.c -o resize_app -lm

