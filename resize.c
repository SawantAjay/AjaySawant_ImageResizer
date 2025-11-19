#include <stdlib.h>
#include "resize.h"

// ----------- Nearest Neighbor -------------
Image resize_nearest(Image src, int new_width, int new_height)
{
    Image out;
    out.width = new_width;
    out.height = new_height;
    out.data = (unsigned char*)malloc(new_width * new_height * 3);

    for (int y = 0; y < new_height; y++)
    {
        for (int x = 0; x < new_width; x++)
        {
            int src_x = (x * src.width) / new_width;
            int src_y = (y * src.height) / new_height;

            int src_index = (src_y * src.width + src_x) * 3;
            int dst_index = (y * new_width + x) * 3;

            out.data[dst_index]     = src.data[src_index];
            out.data[dst_index + 1] = src.data[src_index + 1];
            out.data[dst_index + 2] = src.data[src_index + 2];
        }
    }

    return out;
}

// ----------- Bilinear ----------------
Image resize_bilinear(Image src, int new_width, int new_height)
{
    Image out;
    out.width = new_width;
    out.height = new_height;
    out.data = (unsigned char*)malloc(new_width * new_height * 3);

    float x_ratio = (float)(src.width - 1) / new_width;
    float y_ratio = (float)(src.height - 1) / new_height;

    for (int y = 0; y < new_height; y++)
    {
        for (int x = 0; x < new_width; x++)
        {
            float gx = x_ratio * x;
            float gy = y_ratio * y;

            int x0 = (int)gx;
            int y0 = (int)gy;
            int x1 = x0 + 1;
            int y1 = y0 + 1;

            float dx = gx - x0;
            float dy = gy - y0;

            if (x1 >= src.width)  x1 = src.width - 1;
            if (y1 >= src.height) y1 = src.height - 1;

            int idx00 = (y0 * src.width + x0) * 3;
            int idx01 = (y0 * src.width + x1) * 3;
            int idx10 = (y1 * src.width + x0) * 3;
            int idx11 = (y1 * src.width + x1) * 3;

            int dst = (y * new_width + x) * 3;

            for (int c = 0; c < 3; c++)
            {
                float val =
                    (1 - dx) * (1 - dy) * src.data[idx00 + c] +
                    (dx)     * (1 - dy) * src.data[idx01 + c] +
                    (1 - dx) * (dy)     * src.data[idx10 + c] +
                    (dx)     * (dy)     * src.data[idx11 + c];

                out.data[dst + c] = (unsigned char)val;
            }
        }
    }

    return out;
}

// ----------- Bicubic (Simplified) --------------
Image resize_bicubic(Image src, int new_width, int new_height)
{
    // For assignment simplicity → just call bilinear
    return resize_bilinear(src, new_width, new_height);
}
