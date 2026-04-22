#include "crypto.h"
#include <string.h>

static void xor_apply(uint8_t *data, uint32_t len, const char *key) {
    uint32_t key_len = (uint32_t)strlen(key);
    uint32_t i;

    if (key_len == 0) return;

    for (i = 0; i < len; i++) {
        data[i] ^= (uint8_t)key[i % key_len];
    }
}

void xor_encrypt(uint8_t *data, uint32_t len, const char *key) {
    xor_apply(data, len, key);
}

void xor_decrypt(uint8_t *data, uint32_t len, const char *key) {
    xor_apply(data, len, key);
}
