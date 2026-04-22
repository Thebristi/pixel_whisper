/**
 * gen_sample.c — Generate a 100x100 24-bit BMP with a colorful gradient.
 *
 * Usage:  gen_sample <output.bmp>
 *
 * This creates a valid uncompressed BMP that PixelWhisper can use for testing.
 */

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH  100
#define HEIGHT 100

/* Write a little-endian uint16 */
static void write_u16(FILE *f, uint16_t v) {
    uint8_t buf[2] = { v & 0xFF, (v >> 8) & 0xFF };
    fwrite(buf, 1, 2, f);
}

/* Write a little-endian uint32 */
static void write_u32(FILE *f, uint32_t v) {
    uint8_t buf[4] = {
        v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF, (v >> 24) & 0xFF
    };
    fwrite(buf, 1, 4, f);
}

/* Write a little-endian int32 */
static void write_i32(FILE *f, int32_t v) {
    write_u32(f, (uint32_t)v);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: gen_sample <output.bmp>\n");
        return 1;
    }

    const char *path = argv[1];

    /* Row size must be padded to a multiple of 4 bytes */
    int row_bytes = WIDTH * 3;
    int padding   = (4 - (row_bytes % 4)) % 4;
    int padded_row = row_bytes + padding;

    uint32_t pixel_data_size = (uint32_t)(padded_row * HEIGHT);
    uint32_t file_size = 54 + pixel_data_size;

    FILE *fp = fopen(path, "wb");
    if (!fp) {
        fprintf(stderr, "Cannot create file: %s\n", path);
        return 1;
    }

    /* ── BMP File Header (14 bytes) ─────────────────────────────── */
    fputc('B', fp); fputc('M', fp);     /* Signature */
    write_u32(fp, file_size);            /* File size */
    write_u16(fp, 0);                    /* Reserved1 */
    write_u16(fp, 0);                    /* Reserved2 */
    write_u32(fp, 54);                   /* Data offset */

    /* ── DIB Header — BITMAPINFOHEADER (40 bytes) ───────────────── */
    write_u32(fp, 40);                   /* Header size */
    write_i32(fp, WIDTH);                /* Width */
    write_i32(fp, HEIGHT);               /* Height (positive = bottom-up) */
    write_u16(fp, 1);                    /* Color planes */
    write_u16(fp, 24);                   /* Bits per pixel */
    write_u32(fp, 0);                    /* Compression (none) */
    write_u32(fp, pixel_data_size);      /* Image size */
    write_i32(fp, 2835);                /* X pixels per meter (~72 DPI) */
    write_i32(fp, 2835);                /* Y pixels per meter */
    write_u32(fp, 0);                    /* Colors used */
    write_u32(fp, 0);                    /* Important colors */

    /* ── Pixel Data (bottom-up, BGR) ────────────────────────────── */
    uint8_t pad_bytes[3] = {0, 0, 0};
    int y, x;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            /* Create a colorful gradient pattern */
            uint8_t r = (uint8_t)((x * 255) / WIDTH);
            uint8_t g = (uint8_t)((y * 255) / HEIGHT);
            uint8_t b = (uint8_t)(((x + y) * 128) / (WIDTH + HEIGHT) + 64);

            /* BMP stores pixels as BGR */
            fputc(b, fp);
            fputc(g, fp);
            fputc(r, fp);
        }
        /* Write row padding */
        if (padding > 0) {
            fwrite(pad_bytes, 1, padding, fp);
        }
    }

    fclose(fp);
    printf("Generated %dx%d 24-bit BMP: %s (%u bytes)\n",
           WIDTH, HEIGHT, path, file_size);
    return 0;
}
