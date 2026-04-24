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
    if (max_payload == 0) {
        bmp_free(img);
        return NULL;
    }

    int bit_offset = 0;
    uint32_t msg_len = 0;
    for (int i = 0; i < 4; i++) {
        uint8_t b = extract_byte(img->pixel_data, bit_offset);
        msg_len = (msg_len << 8) | b;
        bit_offset += 8;
    }

    if (msg_len == 0 || msg_len > max_payload) {
        bmp_free(img);
        return NULL;
    }

    uint8_t *payload = (uint8_t *)malloc(msg_len + 1);
    for (uint32_t i = 0; i < msg_len; i++) {
        payload[i] = extract_byte(img->pixel_data, bit_offset);
        bit_offset += 8;
    }
    payload[msg_len] = '\0';

    if (key && key[0] != '\0') {
        xor_decrypt(payload, msg_len, key);
    }

    bmp_free(img);
    return (char *)payload;
}
