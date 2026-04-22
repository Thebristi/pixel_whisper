#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "encode.h"
#include "decode.h"

/* ── ANSI color codes for terminal output ─────────────────────────── */
#define CLR_RESET   "\033[0m"
#define CLR_BOLD    "\033[1m"
#define CLR_RED     "\033[31m"
#define CLR_GREEN   "\033[32m"
#define CLR_CYAN    "\033[36m"
#define CLR_YELLOW  "\033[33m"
#define CLR_MAGENTA "\033[35m"
#define CLR_DIM     "\033[2m"

static void print_banner(void) {
    printf("\n");
    printf(CLR_CYAN CLR_BOLD
           "  ╔═══════════════════════════════════════╗\n"
           "  ║         ✦  PIXEL WHISPER  ✦           ║\n"
           "  ║     BMP Steganography Tool v1.0       ║\n"
           "  ╚═══════════════════════════════════════╝\n"
           CLR_RESET "\n");
}

static void print_usage(const char *progname) {
    print_banner();
    printf(CLR_BOLD "USAGE:" CLR_RESET "\n\n");
    printf("  " CLR_GREEN "Encode" CLR_RESET " a message into a BMP image:\n");
    printf("    %s " CLR_YELLOW "encode" CLR_RESET
           " <input.bmp> <output.bmp> \"<message>\""
           " [--key <key>]\n\n", progname);
    printf("  " CLR_GREEN "Decode" CLR_RESET " a hidden message from a BMP image:\n");
    printf("    %s " CLR_YELLOW "decode" CLR_RESET
           " <input.bmp>"
           " [--key <key>]\n\n", progname);
    printf(CLR_DIM "EXAMPLES:" CLR_RESET "\n\n");
    printf("  %s encode photo.bmp secret.bmp \"Hello, world!\"\n", progname);
    printf("  %s encode photo.bmp secret.bmp \"Top secret\" --key mypass\n", progname);
    printf("  %s decode secret.bmp\n", progname);
    printf("  %s decode secret.bmp --key mypass\n\n", progname);
}

/**
 * Search argv for "--key" and return the following argument, or NULL.
 */
static const char *find_key_arg(int argc, char *argv[], int start) {
    int i;
    for (i = start; i < argc - 1; i++) {
        if (strcmp(argv[i], "--key") == 0) {
            return argv[i + 1];
        }
    }
    return NULL;
}

/* ═══════════════════════════════════════════════════════════════════ */

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const char *command = argv[1];

    /* ── ENCODE ────────────────────────────────────────────────────── */
    if (strcmp(command, "encode") == 0) {
        if (argc < 5) {
            fprintf(stderr, CLR_RED "[error]" CLR_RESET
                    " encode requires: <input.bmp> <output.bmp> \"<message>\"\n\n");
            print_usage(argv[0]);
            return 1;
        }

        const char *input  = argv[2];
        const char *output = argv[3];
        const char *msg    = argv[4];
        const char *key    = find_key_arg(argc, argv, 5);

        print_banner();
        printf(CLR_BOLD "  Mode    : " CLR_YELLOW "ENCODE" CLR_RESET "\n");
        printf(CLR_BOLD "  Input   : " CLR_RESET "%s\n", input);
        printf(CLR_BOLD "  Output  : " CLR_RESET "%s\n", output);
        printf(CLR_BOLD "  Message : " CLR_RESET "\"%s\"\n", msg);
        printf(CLR_BOLD "  Key     : " CLR_RESET "%s\n\n",
               key ? key : CLR_DIM "(none — plaintext)" CLR_RESET);

        int result = encode_message(input, output, msg, key);

        if (result == 0) {
            printf("\n" CLR_GREEN CLR_BOLD
                   "  ✓ Message hidden successfully!" CLR_RESET "\n\n");
        } else {
            printf("\n" CLR_RED CLR_BOLD
                   "  ✗ Encoding failed." CLR_RESET "\n\n");
        }
        return result;
    }

    /* ── DECODE ────────────────────────────────────────────────────── */
    if (strcmp(command, "decode") == 0) {
        if (argc < 3) {
            fprintf(stderr, CLR_RED "[error]" CLR_RESET
                    " decode requires: <input.bmp>\n\n");
            print_usage(argv[0]);
            return 1;
        }

        const char *input = argv[2];
        const char *key   = find_key_arg(argc, argv, 3);

        print_banner();
        printf(CLR_BOLD "  Mode    : " CLR_YELLOW "DECODE" CLR_RESET "\n");
        printf(CLR_BOLD "  Input   : " CLR_RESET "%s\n", input);
        printf(CLR_BOLD "  Key     : " CLR_RESET "%s\n\n",
               key ? key : CLR_DIM "(none — plaintext)" CLR_RESET);

        char *message = decode_message(input, key);

        if (message) {
            printf(CLR_GREEN CLR_BOLD
                   "  ✓ Hidden message found!" CLR_RESET "\n\n");
            printf("  ┌─────────────────────────────────────┐\n");
            printf("  │ " CLR_MAGENTA CLR_BOLD "%s" CLR_RESET "\n", message);
            printf("  └─────────────────────────────────────┘\n\n");
            free(message);
            return 0;
        } else {
            printf("\n" CLR_RED CLR_BOLD
                   "  ✗ Decoding failed." CLR_RESET "\n\n");
            return 1;
        }
    }

    /* ── Unknown command ───────────────────────────────────────────── */
    fprintf(stderr, CLR_RED "[error]" CLR_RESET
            " Unknown command: '%s'\n\n", command);
    print_usage(argv[0]);
    return 1;
}
