# BitShield – LSB Steganography Tool

## Overview
BitShield is a command-line steganography tool developed in C that hides secret text messages inside BMP image files using the Least Significant Bit (LSB) technique.

The project works by modifying the least significant bits of image pixel data so that the hidden message remains visually undetectable to the human eye.

---

## Features

- Hide secret messages inside BMP images
- Extract hidden messages from stego images
- Uses Least Significant Bit (LSB) steganography
- Command-line based implementation in C
- Minimal visual distortion in images
- Dynamic memory allocation for extraction

---

## Technologies Used

- C Programming Language
- File Handling
- Bit Manipulation
- BMP Image Processing
- Dynamic Memory Allocation

---

## How It Works

The hidden data is stored in the following format:

```text
[32-bit Message Length] [Message Bits]
```

### Process
1. The message length is first stored using 32 bits.
2. Each character of the message is converted into binary.
3. The Least Significant Bit of pixel bytes is modified to store message bits.
4. During extraction, the first 32 bits are read to determine message length.
5. The hidden message is reconstructed bit by bit.

---

## Compilation

Use GCC compiler:

```bash
gcc bitshield.c -o bitshield
```

---

## Usage

### Infuse Message

```bash
./bitshield --infuse input.bmp output.bmp "Secret Message"
```

### Example

```bash
./bitshield --infuse input.bmp secret.bmp "Hello World"
```

---

### Extract Message

```bash
./bitshield --extract secret.bmp
```

---

## Sample Output

### Infusing

```text
Success: Message infused into secret.bmp
```

### Extracting

```text
Extracted Message: Hello World
```

---

## Core Concept – LSB Steganography

The Least Significant Bit (LSB) is the last bit in a byte.

Example:

```text
Original Byte : 10110010
Modified Byte : 10110011
```

Only the final bit changes, so the image appearance remains nearly identical.

---

## Functions Used

| Function | Purpose |
|---|---|
| `set_lsb()` | Sets the least significant bit |
| `get_lsb()` | Reads the least significant bit |
| `embed_message()` | Embeds secret message into image |
| `extract_message()` | Extracts hidden message |

---

## Limitations

- Supports only BMP image format
- No encryption algorithm implemented
- Large messages require larger images
- Hidden data may be destroyed if image is compressed

---

## Future Improvements

- AES encryption before embedding
- Password-protected extraction
- GUI version
- PNG image support
- Audio and video steganography

---

## Learning Outcomes

This project helped in understanding:

- Bitwise operations
- File handling in C
- Binary manipulation
- Memory management
- Image data processing
- Steganography fundamentals

---

## Author

RESIN JOSEPA J

---

## License

This project is licensed under the MIT License.