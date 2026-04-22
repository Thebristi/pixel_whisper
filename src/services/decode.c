#include "decode.h"
#include "bmp.h"
#include "bit_utils.h"
#include "crypto.h"

#include <stdio.h>
#include <stdlib.h>

char *decode_message(const char *bmp_path, const char *key) {
    BMPImage *img = bmp_read(bmp_path);
    if (!img) return NULL;

    uint32_t max_payload = bmp_max_payload(img);

    /* Need at least 4 bytes (32 channel bytes) for the length prefix */
    if (max_payload == 0) {
        fprintf(stderr, "[error] Image too small to contain a hidden message.\n");
        bmp_free(img);
        return NULL;
    }

    /* ── Extract length prefix (4 bytes, big-endian) ──────────────── */
    int bit_offset = 0;
    uint32_t msg_len = 0;
    int i;
    for (i = 0; i < 4; i++) {
        uint8_t b = extract_byte(img->pixel_data, bit_offset);
        msg_len = (msg_len << 8) | b;
        bit_offset += 8;
    }

    if (msg_len == 0 || msg_len > max_payload) {
        fprintf(stderr, "[error] Invalid or corrupted message length: %u "
                "(max %u).\n", msg_len, max_payload);
        bmp_free(img);
        return NULL;
    }

    /* ── Extract payload ──────────────────────────────────────────── */
    uint8_t *payload = (uint8_t *)malloc(msg_len + 1);
    if (!payload) {
        bmp_free(img);
        return NULL;
    }

    uint32_t j;
    for (j = 0; j < msg_len; j++) {
        payload[j] = extract_byte(img->pixel_data, bit_offset);
        bit_offset += 8;
    }
    payload[msg_len] = '\0';

    /* Optionally decrypt */
    if (key && key[0] != '\0') {
        xor_decrypt(payload, msg_len, key);
    }

    bmp_free(img);
    return (char *)payload;
}
