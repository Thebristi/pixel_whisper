#ifndef BMP_H
#define BMP_H

#include <stdint.h>

/**
 * In-memory representation of a 24-bit uncompressed BMP image.
 *
 * header       – the raw header bytes (everything before pixel data)
 * header_size  – number of header bytes (== data offset from BMP header)
 * pixel_data   – the raw pixel bytes (BGR triples, possibly padded rows)
 * pixel_data_size – total bytes of pixel data
 * width, height   – image dimensions
 */
typedef struct {
    uint8_t  *header;
    uint32_t  header_size;
    uint8_t  *pixel_data;
    uint32_t  pixel_data_size;
    int32_t   width;
    int32_t   height;
} BMPImage;

/**
 * Read a BMP file and return a heap-allocated BMPImage.
 * Returns NULL on error (file not found, not 24-bit, compressed, etc.).
 */
BMPImage *bmp_read(const char *path);

/**
 * Write a BMPImage to a file.  Returns 0 on success, -1 on error.
 */
int bmp_write(const BMPImage *img, const char *path);

/**
 * Free all memory associated with a BMPImage.
 */
void bmp_free(BMPImage *img);

/**
 * Return the maximum number of payload bytes that can be hidden in the image.
 * This accounts for the 4-byte length prefix.
 */
uint32_t bmp_max_payload(const BMPImage *img);

#endif /* BMP_H */
