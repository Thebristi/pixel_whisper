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

/**
 * Generates a filename in the format YYYY-MM-DD_Day.bmp
 * Buffer must be at least 64 bytes.
 */
void generate_timestamped_filename(char *buffer);

/**
 * Uploads a file to Discord using a webhook URL with a custom message.
 */
int upload_to_discord(const char *file_path, const char *webhook_url, const char *message);

#endif /* FILE_H */
