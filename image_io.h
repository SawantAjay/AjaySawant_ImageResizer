#ifndef IMAGE_IO_H
#define IMAGE_IO_H

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

Image read_bmp(const char *filename);
void write_bmp(const char *filename, Image img);

#endif
