#ifndef CRYPTO_H
#define CRYPTO_H

#include <stdint.h>

/**
 * XOR-encrypt data in place using a repeating key.
 * key must be a non-empty null-terminated string.
 */
void xor_encrypt(uint8_t *data, uint32_t len, const char *key);

/**
 * XOR-decrypt data in place using a repeating key.
 * Identical to xor_encrypt (XOR is symmetric) — separate name for clarity.
 */
void xor_decrypt(uint8_t *data, uint32_t len, const char *key);

#endif /* CRYPTO_H */
