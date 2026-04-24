# PixelWhisper — Makefile
# Supports both Windows (MinGW) and Linux/WSL

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -O2
INCLUDE = -Isrc/include

# Sources
SRCS = src/main.c \
       src/services/encode.c \
       src/services/decode.c \
       src/services/crypto.c \
       src/utils/bmp.c \
       src/utils/bit_utils.c \
       src/utils/file.c

# Output
BUILD_DIR = build

# Detect OS
ifeq ($(OS),Windows_NT)
    TARGET = $(BUILD_DIR)/pixel_whisper.exe
    SAMPLE_GEN = $(BUILD_DIR)/gen_sample.exe
    MKDIR = if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
    MKDIR_ASSETS = if not exist assets mkdir assets
    RM = if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
    SEP = \\
else
    TARGET = $(BUILD_DIR)/pixel_whisper
    SAMPLE_GEN = $(BUILD_DIR)/gen_sample
    MKDIR = mkdir -p $(BUILD_DIR)
    MKDIR_ASSETS = mkdir -p assets
    RM = rm -rf $(BUILD_DIR)
    SEP = /
endif

# ──────────────────────────────────────────────

.PHONY: all clean sample

all: $(TARGET)

$(TARGET): $(SRCS)
	@$(MKDIR)
	$(CC) $(CFLAGS) $(INCLUDE) -o $@ $(SRCS)
	@echo
	@echo   "Build successful: $(TARGET)"
	@echo

# Generate a sample 100x100 gradient BMP for testing
sample: tools/gen_sample.c
	@$(MKDIR_ASSETS)
	@$(MKDIR)
	$(CC) -Wall -std=c99 -o $(SAMPLE_GEN) tools/gen_sample.c
	$(SAMPLE_GEN) assets/sample.bmp

clean:
	@$(RM)
	@echo   "Cleaned build directory"
