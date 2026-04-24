#include "encode.h"
#include "bmp.h"
#include "bit_utils.h"
#include "crypto.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int encode_message(const char *input_path, const char *output_path, const char *message, const char *key) {
    BMPImage *img = bmp_read(input_path);
    if (!img) return 1;

    uint32_t msg_len = (uint32_t)strlen(message);
    uint32_t max_payload = bmp_max_payload(img);

    if (msg_len == 0 || msg_len > max_payload) {
        printf("Error: message size issue\n");
        bmp_free(img);
        return 1;
    }

    uint8_t *payload = (uint8_t *)malloc(msg_len);
    memcpy(payload, message, msg_len);

    if (key && strlen(key) > 0) {
        xor_encrypt(payload, msg_len, key);
    }

    // embed length
    int bit_offset = 0;
    uint8_t len_bytes[4];
    len_bytes[0] = (msg_len >> 24) & 0xFF;
    len_bytes[1] = (msg_len >> 16) & 0xFF;
    len_bytes[2] = (msg_len >> 8) & 0xFF;
    len_bytes[3] = msg_len & 0xFF;

    for (int i = 0; i < 4; i++) {
        embed_byte(img->pixel_data, bit_offset, len_bytes[i]);
        bit_offset += 8;
    }

    // embed message
    for (uint32_t i = 0; i < msg_len; i++) {
        embed_byte(img->pixel_data, bit_offset, payload[i]);
        bit_offset += 8;
    }

    free(payload);
    int res = bmp_write(img, output_path);
    bmp_free(img);

    return res;
}
