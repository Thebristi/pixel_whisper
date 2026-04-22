# PixelWhisper — Makefile (Windows / MinGW)
# Build with: mingw32-make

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
TARGET    = $(BUILD_DIR)/pixel_whisper.exe

# ──────────────────────────────────────────────

.PHONY: all clean sample

all: $(TARGET)

$(TARGET): $(SRCS)
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDE) -o $@ $(SRCS)
	@echo.
	@echo   Build successful: $(TARGET)
	@echo.

# Generate a sample 100x100 gradient BMP for testing
sample: tools/gen_sample.c
	@if not exist assets mkdir assets
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) -Wall -std=c99 -o $(BUILD_DIR)/gen_sample.exe tools/gen_sample.c
	$(BUILD_DIR)/gen_sample.exe assets/sample.bmp

clean:
	@if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
	@echo   Cleaned build directory
