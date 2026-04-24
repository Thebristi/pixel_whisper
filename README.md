# PixelWhisper 🔒🖼️

A simple C tool that hides secret text inside BMP images using **LSB steganography**. Includes XOR encryption and automatic Discord uploads.

---

## Features

- **LSB Steganography** — hidden data with zero visual change.
- **XOR Encryption** — optional key-based security.
- **Auto Filenaming** — saves as `Day_YYYY-MM-DD_HH-MM-SS.bmp`.
- **Auto Output** — saves files to `assets/output/` automatically.
- **Discord Integration** — uploads your images directly to a Discord webhook.

---

## Build

Requires GCC and `curl`. Build via WSL or Linux:

```bash
make          # compile the project
make sample   # generate a test BMP image
```

---

## Usage

### Encode & Auto-Upload

Using the `--key` and the `auto` output flag will name the file, save it to `assets/output/`, and upload it to Discord.

```bash
# Automatically name, save to assets/output, and upload to Discord
./build/pixel_whisper encode assets/sample.bmp auto "My Secret Message" --key mypass
```

### Manual Encode

```bash
# Hide a message manually
./build/pixel_whisper encode assets/sample.bmp secret.bmp "Hello!" --key mypass
```

### Decode

```bash
# Decode a message from an image
./build/pixel_whisper decode assets/output/Thursday_2026-04-23_16-21-17.bmp --key mypass
```

---

## Configuration

The Discord Webhook URL is located in `src/main.c`. Update the `DISCORD_WEBHOOK` macro to use your own.

---

## License

MIT
