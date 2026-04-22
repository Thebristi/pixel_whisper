#include "encode.h"
#include "bmp.h"
#include "bit_utils.h"
#include "crypto.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int encode_message(const char *input_path,
                   const char *output_path,
                   const char *message,
                   const char *key) {

    BMPImage *img = bmp_read(input_path);
    if (!img) return 1;

    uint32_t msg_len = (uint32_t)strlen(message);
    uint32_t max_payload = bmp_max_payload(img);

    if (msg_len == 0) {
        fprintf(stderr, "[error] Message is empty.\n");
        bmp_free(img);
        return 1;
    }

    if (msg_len > max_payload) {
        fprintf(stderr, "[error] Message too large (%u bytes). "
                "Image can hold at most %u bytes.\n", msg_len, max_payload);
        bmp_free(img);
        return 1;
    }

    /* Prepare payload: optionally encrypt a copy of the message */
    uint8_t *payload = (uint8_t *)malloc(msg_len);
    if (!payload) {
        bmp_free(img);
        return 1;
    }
    memcpy(payload, message, msg_len);

    if (key && strlen(key) > 0) {
        xor_encrypt(payload, msg_len, key);
    }

    /* ── Embed length prefix (4 bytes, big-endian) ────────────────── */
    int bit_offset = 0;
    uint8_t len_bytes[4];
    len_bytes[0] = (msg_len >> 24) & 0xFF;
    len_bytes[1] = (msg_len >> 16) & 0xFF;
    len_bytes[2] = (msg_len >>  8) & 0xFF;
    len_bytes[3] = (msg_len >>  0) & 0xFF;

    uint32_t i;
    for (i = 0; i < 4; i++) {
        embed_byte(img->pixel_data, bit_offset, len_bytes[i]);
        bit_offset += 8;
    }

    /* ── Embed payload ────────────────────────────────────────────── */
    for (i = 0; i < msg_len; i++) {
        embed_byte(img->pixel_data, bit_offset, payload[i]);
        bit_offset += 8;
    }

    free(payload);

    /* Write stego-image */
    int result = bmp_write(img, output_path);
    bmp_free(img);

    if (result == 0) {
        printf("[ok] Message encoded successfully into: %s\n", output_path);
    }
    return result;
}
