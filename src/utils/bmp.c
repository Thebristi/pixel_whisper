#include "bmp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── BMP header field offsets ─────────────────────────────────────── */
#define BMP_SIGNATURE_OFFSET    0
#define BMP_FILESIZE_OFFSET     2
#define BMP_DATAOFFSET_OFFSET  10
#define BMP_WIDTH_OFFSET       18
#define BMP_HEIGHT_OFFSET      22
#define BMP_BITCOUNT_OFFSET    28
#define BMP_COMPRESSION_OFFSET 30

/* ── Helpers to read little-endian fields from raw bytes ────────── */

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

/* ── Public API ──────────────────────────────────────────────────── */

BMPImage *bmp_read(const char *path) {
    FILE *fp = NULL;
    BMPImage *img = NULL;
    uint8_t header_buf[54]; /* minimum BMP header */
    uint32_t data_offset, file_size_bytes;
    uint16_t bits_per_pixel;
    uint32_t compression;

    fp = fopen(path, "rb");
    if (!fp) {
        fprintf(stderr, "[error] Cannot open file: %s\n", path);
        return NULL;
    }

    /* Read minimum 54-byte header to inspect fields */
    if (fread(header_buf, 1, 54, fp) != 54) {
        fprintf(stderr, "[error] File too small to be a BMP: %s\n", path);
        fclose(fp);
        return NULL;
    }

    /* Validate BMP signature ('BM') */
    if (header_buf[0] != 'B' || header_buf[1] != 'M') {
        fprintf(stderr, "[error] Not a BMP file: %s\n", path);
        fclose(fp);
        return NULL;
    }

    bits_per_pixel = read_u16(header_buf, BMP_BITCOUNT_OFFSET);
    if (bits_per_pixel != 24) {
        fprintf(stderr, "[error] Only 24-bit BMPs are supported (got %u-bit): %s\n",
                bits_per_pixel, path);
        fclose(fp);
        return NULL;
    }

    compression = read_u32(header_buf, BMP_COMPRESSION_OFFSET);
    if (compression != 0) {
        fprintf(stderr, "[error] Compressed BMPs are not supported: %s\n", path);
        fclose(fp);
        return NULL;
    }

    data_offset = read_u32(header_buf, BMP_DATAOFFSET_OFFSET);
    file_size_bytes = read_u32(header_buf, BMP_FILESIZE_OFFSET);

    /* Allocate image struct */
    img = (BMPImage *)calloc(1, sizeof(BMPImage));
    if (!img) {
        fclose(fp);
        return NULL;
    }

    img->width  = read_i32(header_buf, BMP_WIDTH_OFFSET);
    img->height = read_i32(header_buf, BMP_HEIGHT_OFFSET);
    /* Handle negative height (top-down DIB) by using absolute value */
    if (img->height < 0) img->height = -img->height;

    img->header_size = data_offset;
    img->pixel_data_size = file_size_bytes - data_offset;

    /* Read full header (may be > 54 bytes if extra info/color tables) */
    img->header = (uint8_t *)malloc(data_offset);
    if (!img->header) {
        free(img);
        fclose(fp);
        return NULL;
    }
    rewind(fp);
    if (fread(img->header, 1, data_offset, fp) != data_offset) {
        fprintf(stderr, "[error] Failed to read BMP header: %s\n", path);
        bmp_free(img);
        fclose(fp);
        return NULL;
    }

    /* Read pixel data */
    img->pixel_data = (uint8_t *)malloc(img->pixel_data_size);
    if (!img->pixel_data) {
        bmp_free(img);
        fclose(fp);
        return NULL;
    }
    if (fread(img->pixel_data, 1, img->pixel_data_size, fp) != img->pixel_data_size) {
        fprintf(stderr, "[error] Failed to read pixel data: %s\n", path);
        bmp_free(img);
        fclose(fp);
        return NULL;
    }

    fclose(fp);
    return img;
}

int bmp_write(const BMPImage *img, const char *path) {
    FILE *fp = fopen(path, "wb");
    if (!fp) {
        fprintf(stderr, "[error] Cannot create file: %s\n", path);
        return -1;
    }

    if (fwrite(img->header, 1, img->header_size, fp) != img->header_size) {
        fprintf(stderr, "[error] Failed to write header: %s\n", path);
        fclose(fp);
        return -1;
    }

    if (fwrite(img->pixel_data, 1, img->pixel_data_size, fp) != img->pixel_data_size) {
        fprintf(stderr, "[error] Failed to write pixel data: %s\n", path);
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return 0;
}

void bmp_free(BMPImage *img) {
    if (!img) return;
    free(img->header);
    free(img->pixel_data);
    free(img);
}

uint32_t bmp_max_payload(const BMPImage *img) {
    /* Each byte of payload needs 8 pixel-channel bytes.
     * We also reserve 4 bytes (32 bits → 32 channel bytes) for the length prefix. */
    uint32_t total_channel_bytes = img->pixel_data_size;
    uint32_t total_payload_bytes = total_channel_bytes / 8;

    if (total_payload_bytes <= 4) return 0;
    return total_payload_bytes - 4;  /* subtract length-prefix overhead */
}
