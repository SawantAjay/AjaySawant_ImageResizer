#include <stdio.h>
#include <stdlib.h>
#include "image_io.h"

#pragma pack(push, 1)
typedef struct {
    unsigned short type;
    unsigned int size;
    unsigned short reserved1;
    unsigned short reserved2;
    unsigned int offset;
} BMPHeader;

typedef struct {
    unsigned int size;
    int width;
    int height;
    unsigned short planes;
    unsigned short bitCount;
    unsigned int compression;
    unsigned int sizeImage;
    int xPelsPerMeter;
    int yPelsPerMeter;
    unsigned int clrUsed;
    unsigned int clrImportant;
} DIBHeader;
#pragma pack(pop)

Image read_bmp(const char *filename)
{
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error: Cannot open file %s\n", filename);
        Image empty = {0, 0, NULL};
        return empty;
    }

    BMPHeader bmp;
    fread(&bmp, sizeof(BMPHeader), 1, file);

    if (bmp.type != 0x4D42) {
        printf("Error: Not a valid BMP file.\n");
        fclose(file);
        Image empty = {0, 0, NULL};
        return empty;
    }

    DIBHeader dib;
    fread(&dib, sizeof(DIBHeader), 1, file);

    Image img;
    img.width = dib.width;
    img.height = dib.height;
    img.data = (unsigned char *)malloc(img.width * img.height * 3);

    fseek(file, bmp.offset, SEEK_SET);
    fread(img.data, 3, img.width * img.height, file);

    fclose(file);
    return img;
}

void write_bmp(const char *filename, Image img)
{
    FILE *file = fopen(filename, "wb");

    BMPHeader bmp = {0};
    DIBHeader dib = {0};

    bmp.type = 0x4D42;
    bmp.offset = sizeof(BMPHeader) + sizeof(DIBHeader);
    bmp.size = bmp.offset + img.width * img.height * 3;

    dib.size = 40;
    dib.width = img.width;
    dib.height = img.height;
    dib.planes = 1;
    dib.bitCount = 24;
    dib.sizeImage = img.width * img.height * 3;

    fwrite(&bmp, sizeof(BMPHeader), 1, file);
    fwrite(&dib, sizeof(DIBHeader), 1, file);
    fwrite(img.data, 3, img.width * img.height, file);

    fclose(file);
}
