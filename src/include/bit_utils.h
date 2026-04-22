#ifndef BIT_UTILS_H
#define BIT_UTILS_H

#include <stdint.h>

/**
 * Set the least significant bit of *byte to the given bit value (0 or 1).
 */
void set_lsb(uint8_t *byte, int bit);

/**
 * Return the least significant bit of byte (0 or 1).
 */
int get_lsb(uint8_t byte);

/**
 * Embed one byte of data into 8 consecutive pixel-channel bytes
 * starting at pixels[offset].  MSB of data goes into pixels[offset].
 */
void embed_byte(uint8_t *pixels, int offset, uint8_t data);

/**
 * Extract one byte by reading the LSBs of 8 consecutive pixel-channel
 * bytes starting at pixels[offset].
 */
uint8_t extract_byte(const uint8_t *pixels, int offset);

#endif /* BIT_UTILS_H */
