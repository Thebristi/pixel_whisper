#include "bit_utils.h"

void set_lsb(uint8_t *byte, int bit) {
    if (bit) {
        *byte |= 1;        /* set LSB to 1 */
    } else {
        *byte &= ~(uint8_t)1;  /* clear LSB to 0 */
    }
}

int get_lsb(uint8_t byte) {
    return byte & 1;
}

void embed_byte(uint8_t *pixels, int offset, uint8_t data) {
    int i;
    for (i = 0; i < 8; i++) {
        /* Extract bit from MSB to LSB order */
        int bit = (data >> (7 - i)) & 1;
        set_lsb(&pixels[offset + i], bit);
    }
}

uint8_t extract_byte(const uint8_t *pixels, int offset) {
    uint8_t data = 0;
    int i;
    for (i = 0; i < 8; i++) {
        data = (data << 1) | get_lsb(pixels[offset + i]);
    }
    return data;
}
