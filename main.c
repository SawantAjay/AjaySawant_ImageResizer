#include <stdio.h>
#include <stdlib.h>
#include <time.h>        // For measuring time
#include "image_io.h"
#include "resize.h"

int main()
{
    char input_file[] = "C:\\Users\\hp\\Desktop\\C PROGRAM_AJ\\ResizeProject\\G178_2 -1080.BMP";
    char output_file1[] = "output_nearest.bmp";
    char output_file2[] = "output_bilinear.bmp";
    char output_file3[] = "output_bicubic.bmp";

    int new_width = 640;
    int new_height = 480;

    // Load input image
    Image input = read_bmp(input_file);
    if (input.data == NULL)
    {
        printf("Error: Unable to load input image.\n");
        return -1;
    }

    Image out;
    clock_t start, end;
    double duration;

    // INTER_NEAREST
    
    start = clock();
    for (int i = 0; i < 1000; i++)
    {
        out = resize_nearest(input, new_width, new_height);
        free(out.data);   // Free after each iteration to avoid memory leak
    }
    end = clock();
    duration = ((double)(end - start)) * 1000 / CLOCKS_PER_SEC;
    printf("Time taken for 1000 iterations using NEAREST: %.2f ms\n", duration);

    // Run once more to save output
    out = resize_nearest(input, new_width, new_height);
    write_bmp(output_file1, out);
    free(out.data);

    // INTER_BILINEAR
    
    start = clock();
    for (int i = 0; i < 1000; i++)
    {
        out = resize_bilinear(input, new_width, new_height);
        free(out.data);
    }
    end = clock();
    duration = ((double)(end - start)) * 1000 / CLOCKS_PER_SEC;
    printf("Time taken for 1000 iterations using BILINEAR: %.2f ms\n", duration);

    // Run once more to save output
    out = resize_bilinear(input, new_width, new_height);
    write_bmp(output_file2, out);
    free(out.data);

    // INTER_BICUBIC
    start = clock();
    for (int i = 0; i < 1000; i++)
    {
        out = resize_bicubic(input, new_width, new_height);
        free(out.data);
    }
    end = clock();
    duration = ((double)(end - start)) * 1000 / CLOCKS_PER_SEC;
    printf("Time taken for 1000 iterations using BICUBIC: %.2f ms\n", duration);

    // Run once more to save output
    out = resize_bicubic(input, new_width, new_height);
    write_bmp(output_file3, out);
    free(out.data);

    // Free input image
    free(input.data);

    printf("Image resizing completed successfully!\n");

    return 0;
}
