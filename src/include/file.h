#ifndef FILE_H
#define FILE_H

/**
 * Return the size of the file in bytes, or -1 on error.
 */
long file_size(const char *path);

/**
 * Return 1 if the file exists, 0 otherwise.
 */
int file_exists(const char *path);

#endif /* FILE_H */
