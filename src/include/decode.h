#ifndef DECODE_H
#define DECODE_H

/**
 * Decode a hidden message from a stego-BMP image.
 *
 * bmp_path – path to the stego-image
 * key      – decryption key (NULL if no encryption was used)
 *
 * Returns a heap-allocated null-terminated string containing the message,
 * or NULL on error.  The caller must free() the returned string.
 */
char *decode_message(const char *bmp_path, const char *key);

#endif /* DECODE_H */
