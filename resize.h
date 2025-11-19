#ifndef RESIZE_H
#define RESIZE_H

#include "image_io.h"

// Function prototypes for resizing methods

Image resize_nearest(Image src, int new_width, int new_height);
Image resize_bilinear(Image src, int new_width, int new_height);
Image resize_bicubic(Image src, int new_width, int new_height);

#endif
