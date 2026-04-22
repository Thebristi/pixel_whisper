#ifndef ENCODE_H
#define ENCODE_H

/**
 * Encode a secret message into a BMP image.
 *
 * input_path  – path to the source 24-bit BMP
 * output_path – path where the stego-image will be written
 * message     – null-terminated secret text
 * key         – encryption key (NULL to skip encryption)
 *
 * Returns 0 on success, non-zero on error.
 */
int encode_message(const char *input_path,
                   const char *output_path,
                   const char *message,
                   const char *key);

#endif /* ENCODE_H */
