#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "encode.h"
#include "decode.h"
#include "file.h"

#define DISCORD_WEBHOOK "https://discord.com/api/webhooks/1496906334153605120/vhO6Vj7yi2USCDPK_O0KCChr0T4aYoEvsICnKuYEHW8-firEOspDsqM4OhCEVLePm5xS"

void print_usage(char *progname) {
    printf("Usage:\n");
    printf("  %s encode <input.bmp> <output.bmp> \"message\" [--key <key>]\n", progname);
    printf("  %s decode <input.bmp> [--key <key>]\n", progname);
    printf("\nNote: Use 'auto' as output with a key to save to assets/output and upload to discord.\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    char *cmd = argv[1];

    if (strcmp(cmd, "encode") == 0) {
        if (argc < 5) {
            printf("Error: missing arguments for encode\n");
            return 1;
        }

        char *input = argv[2];
        char *output_arg = argv[3];
        char *msg = argv[4];
        char *key = NULL;

        for (int i = 5; i < argc; i++) {
            if (strcmp(argv[i], "--key") == 0 && i + 1 < argc) {
                key = argv[i+1];
            }
        }

        char final_output[256];
        if (key && strcmp(output_arg, "auto") == 0) {
            // ensure directory exists
            system("mkdir -p assets/output");
            
            char filename[128];
            generate_timestamped_filename(filename);
            sprintf(final_output, "assets/output/%s", filename);
        } else {
            strncpy(final_output, output_arg, sizeof(final_output)-1);
        }

        printf("Encoding message...\n");
        int res = encode_message(input, final_output, msg, key);

        if (res == 0) {
            printf("Success: Saved to %s\n", final_output);
            if (key) {
                printf("Uploading to discord...\n");
                char discord_msg[512];
                // get just the filename for the message
                char *filename_only = strrchr(final_output, '/');
                if (filename_only) filename_only++; else filename_only = final_output;
                
                sprintf(discord_msg, "🚀 New Secret Image: %s\\nCheck it out!", filename_only);
                
                if (upload_to_discord(final_output, DISCORD_WEBHOOK, discord_msg) == 0) {
                    printf("Upload done.\n");
                } else {
                    printf("Upload failed.\n");
                }
            }
        } else {
            printf("Failed to encode.\n");
        }
        return res;
    } 
    
    if (strcmp(cmd, "decode") == 0) {
        if (argc < 3) {
            printf("Error: missing input file\n");
            return 1;
        }

        char *input = argv[2];
        char *key = NULL;

        for (int i = 3; i < argc; i++) {
            if (strcmp(argv[i], "--key") == 0 && i + 1 < argc) {
                key = argv[i+1];
            }
        }

        printf("Decoding...\n");
        char *msg = decode_message(input, key);

        if (msg) {
            printf("Message: %s\n", msg);
            free(msg);
            return 0;
        } else {
            printf("Failed to decode message.\n");
            return 1;
        }
    }

    printf("Unknown command: %s\n", cmd);
    return 1;
}
