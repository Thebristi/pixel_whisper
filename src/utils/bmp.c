#include "bmp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BMP_SIGNATURE_OFFSET    0
#define BMP_FILESIZE_OFFSET     2
#define BMP_DATAOFFSET_OFFSET  10
#define BMP_WIDTH_OFFSET       18
#define BMP_HEIGHT_OFFSET      22
#define BMP_BITCOUNT_OFFSET    28
#define BMP_COMPRESSION_OFFSET 30

static uint16_t read_u16(const uint8_t *buf, int off) {
    return (uint16_t)(buf[off] | (buf[off + 1] << 8));
}

static uint32_t read_u32(const uint8_t *buf, int off) {
    return (uint32_t)(buf[off]
         | (buf[off + 1] << 8)
         | (buf[off + 2] << 16)
         | (buf[off + 3] << 24));
}

static int32_t read_i32(const uint8_t *buf, int off) {
    return (int32_t)read_u32(buf, off);
}

BMPImage *bmp_read(const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        printf("Error: can't open %s\n", path);
        return NULL;
    }

    uint8_t header_buf[54];
    if (fread(header_buf, 1, 54, fp) != 54) {
        fclose(fp);
        return NULL;
    }

    if (header_buf[0] != 'B' || header_buf[1] != 'M') {
        printf("Error: not a BMP file\n");
        fclose(fp);
        return NULL;
    }

    uint16_t bpp = read_u16(header_buf, BMP_BITCOUNT_OFFSET);
    if (bpp != 24) {
        printf("Error: only 24-bit supported\n");
        fclose(fp);
        return NULL;
    }

    uint32_t compression = read_u32(header_buf, BMP_COMPRESSION_OFFSET);
    if (compression != 0) {
        printf("Error: compressed BMP not supported\n");
        fclose(fp);
        return NULL;
    }

    uint32_t data_offset = read_u32(header_buf, BMP_DATAOFFSET_OFFSET);
    uint32_t file_size_bytes = read_u32(header_buf, BMP_FILESIZE_OFFSET);

    BMPImage *img = (BMPImage *)calloc(1, sizeof(BMPImage));
    img->width  = read_i32(header_buf, BMP_WIDTH_OFFSET);
    img->height = read_i32(header_buf, BMP_HEIGHT_OFFSET);
    if (img->height < 0) img->height = -img->height;

    img->header_size = data_offset;
    img->pixel_data_size = file_size_bytes - data_offset;

    img->header = (uint8_t *)malloc(data_offset);
    fseek(fp, 0, SEEK_SET);
    fread(img->header, 1, data_offset, fp);

    img->pixel_data = (uint8_t *)malloc(img->pixel_data_size);
    fread(img->pixel_data, 1, img->pixel_data_size, fp);

    fclose(fp);
    return img;
}

int bmp_write(const BMPImage *img, const char *path) {
    FILE *fp = fopen(path, "wb");
    if (!fp) return 1;

    fwrite(img->header, 1, img->header_size, fp);
    fwrite(img->pixel_data, 1, img->pixel_data_size, fp);

    fclose(fp);
    return 0;
}

void bmp_free(BMPImage *img) {
    if (img) {
        free(img->header);
        free(img->pixel_data);
        free(img);
    }
}

uint32_t bmp_max_payload(const BMPImage *img) {
    uint32_t total_bits = img->pixel_data_size;
    if (total_bits < 32) return 0;
    return (total_bits / 8) - 4;
}
