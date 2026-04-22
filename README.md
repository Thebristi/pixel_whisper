# PixelWhisper 🔒🖼️

A modular CLI tool written in C that hides secret text inside BMP images using **Least Significant Bit (LSB) steganography** — with optional XOR encryption.

Encode a message into an innocent-looking image, share it anywhere, and only someone with PixelWhisper can decode it.

---

## Features

- **LSB Steganography** — embeds data in pixel bytes with virtually zero visual difference
- **XOR Encryption** — optional key-based encryption before embedding
- **24-bit BMP** — works with standard uncompressed BMP images
- **Zero dependencies** — pure C, no external libraries required
- **Colorful CLI** — polished terminal output with ANSI colors

---

## Build

Requires GCC. Build via WSL or any Unix-like environment:

```bash
make          # compile the project
make sample   # generate a test BMP image
make clean    # remove build artifacts
```

The binary is output to `build/pixel_whisper`.

---

## Usage

### Encode a message

```bash
./build/pixel_whisper encode <input.bmp> <output.bmp> "<message>" [--key <key>]
```

**Examples:**

```bash
# Hide a message (no encryption)
./build/pixel_whisper encode assets/sample.bmp output.bmp "Hello, world!"

# Hide a message with encryption
./build/pixel_whisper encode assets/sample.bmp output.bmp "Top secret" --key mypassword
```

### Decode a message

```bash
./build/pixel_whisper decode <input.bmp> [--key <key>]
```

**Examples:**

```bash
# Decode (no encryption)
./build/pixel_whisper decode output.bmp

# Decode with key
./build/pixel_whisper decode output.bmp --key mypassword
```

---

## How It Works

1. **Encoding**: Each bit of the secret message replaces the least significant bit of a pixel's color channel (R, G, or B). A 4-byte length prefix is embedded first so the decoder knows how many bytes to extract.

2. **Decoding**: The process is reversed — LSBs are read from pixel channels, the length prefix is parsed, and the message is reconstructed.

3. **Encryption** *(optional)*: Before embedding, the message is XOR-encrypted with a repeating key. The same key is needed for decoding.

The visual difference is imperceptible — changing the least significant bit of a color value (e.g., 200 → 201) is invisible to the human eye.

---

## Project Structure

```
pixel_whisper/
├── src/
│   ├── main.c                  # CLI entry point
│   ├── services/
│   │   ├── encode.c            # Encoding pipeline
│   │   ├── decode.c            # Decoding pipeline
│   │   └── crypto.c            # XOR encryption/decryption
│   ├── utils/
│   │   ├── bmp.c               # BMP file I/O & validation
│   │   ├── bit_utils.c         # Bit manipulation helpers
│   │   └── file.c              # File utilities
│   └── include/
│       ├── encode.h / decode.h / crypto.h
│       └── bmp.h / bit_utils.h / file.h
├── tools/
│   └── gen_sample.c            # Generates test BMP
├── assets/
│   └── sample.bmp              # Test image
├── build/
└── Makefile
```

---

## Capacity

The maximum message size depends on the image dimensions:

```
max_bytes = (width × height × 3) / 8 − 4
```

For a 100×100 image: **3,746 bytes** (~3.6 KB).
For a 1920×1080 image: **777,596 bytes** (~759 KB).

---

## Limitations

- Only supports **24-bit uncompressed BMP** files
- XOR encryption is lightweight, not cryptographically secure
- Re-compressing or converting the stego-image (e.g., to JPEG) will destroy the hidden data

---

## License

MIT


# How to use:

# Build
mingw32-make

# Generate test image
mingw32-make sample

# Encode
.\build\pixel_whisper.exe encode assets/sample.bmp output.bmp "your secret" --key optional_key

# Decode
.\build\pixel_whisper.exe decode output.bmp --key optional_key