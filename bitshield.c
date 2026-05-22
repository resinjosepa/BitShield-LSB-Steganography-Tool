#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Standard BMP header size is 54 bytes */
#define BMP_HEADER_SIZE 54

/* Function Prototypes */
void set_lsb(unsigned char *byte, int bit);
int get_lsb(unsigned char byte);
void embed_message(unsigned char *pixel_data, int data_size, const char *message, int msg_len);
char* extract_message(unsigned char *pixel_data, int data_size);

/**
 * Sets the least significant bit (LSB) of a byte.
 * bit should be 0 or 1.
 */
void set_lsb(unsigned char *byte, int bit) {
    if (bit) {
        *byte |= 1;  /* Set LSB to 1 */
    } else {
        *byte &= ~1; /* Set LSB to 0 */
    }
}

/**
 * Returns the least significant bit (LSB) of a byte.
 */
int get_lsb(unsigned char byte) {
    return byte & 1;
}

/**
 * Embeds the message into the pixel data.
 * Format: [32-bit Length] [Message Bits]
 */
void embed_message(unsigned char *pixel_data, int data_size, const char *message, int msg_len) {
    int byte_idx = 0;

    /* 1. Embed Message Length (32 bits) */
    for (int i = 0; i < 32; i++) {
        int bit = (msg_len >> i) & 1;
        set_lsb(&pixel_data[byte_idx++], bit);
    }

    /* 2. Embed Message Bits (8 bits per character) */
    for (int i = 0; i < msg_len; i++) {
        for (int j = 0; j < 8; j++) {
            int bit = (message[i] >> j) & 1;
            set_lsb(&pixel_data[byte_idx++], bit);
        }
    }
}

/**
 * Extracts the message from the pixel data.
 * Allocates memory for the returned string.
 */
char* extract_message(unsigned char *pixel_data, int data_size) {
    int byte_idx = 0;
    int msg_len = 0;

    /* 1. Extract Message Length (32 bits) */
    for (int i = 0; i < 32; i++) {
        int bit = get_lsb(pixel_data[byte_idx++]);
        if (bit) {
            msg_len |= (1 << i);
        }
    }

    /* Safety check for valid length */
    if (msg_len <= 0 || msg_len > (data_size - 32) / 8) {
        return NULL;
    }

    /* 2. Extract Message Bits */
    char *message = (char*)malloc(msg_len + 1);
    if (!message) return NULL;

    for (int i = 0; i < msg_len; i++) {
        char ch = 0;
        for (int j = 0; j < 8; j++) {
            int bit = get_lsb(pixel_data[byte_idx++]);
            if (bit) {
                ch |= (1 << j);
            }
        }
        message[i] = ch;
    }
    message[msg_len] = '\0'; /* Null terminator */

    return message;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("BitShield LSB Steganography Tool\n");
        printf("Usage:\n");
        printf("  --infuse <input.bmp> <output.bmp> \"message\"\n");
        printf("  --extract <input.bmp>\n");
        return 1;
    }

    if (strcmp(argv[1], "--infuse") == 0) {
        if (argc < 5) {
            printf("Error: Missing arguments for --infuse\n");
            return 1;
        }

        const char *input_path = argv[2];
        const char *output_path = argv[3];
        const char *message = argv[4];
        int msg_len = strlen(message);

        FILE *fin = fopen(input_path, "rb");
        if (!fin) {
            printf("Error: Could not open input file %s\n", input_path);
            return 1;
        }

        /* Read Header */
        unsigned char header[BMP_HEADER_SIZE];
        fread(header, 1, BMP_HEADER_SIZE, fin);

        /* Calculate capacity */
        fseek(fin, 0, SEEK_END);
        long file_size = ftell(fin);
        long pixel_data_size = file_size - BMP_HEADER_SIZE;
        fseek(fin, BMP_HEADER_SIZE, SEEK_SET);

        if (pixel_data_size < (32 + msg_len * 8)) {
            printf("Error: BMP file too small for this message.\n");
            fclose(fin);
            return 1;
        }

        /* Read Pixel Data */
        unsigned char *pixels = (unsigned char*)malloc(pixel_data_size);
        fread(pixels, 1, pixel_data_size, fin);
        fclose(fin);

        /* Embed the message */
        embed_message(pixels, pixel_data_size, message, msg_len);

        /* Save Output */
        FILE *fout = fopen(output_path, "wb");
        if (!fout) {
            printf("Error: Could not open output file %s\n", output_path);
            free(pixels);
            return 1;
        }
        fwrite(header, 1, BMP_HEADER_SIZE, fout);
        fwrite(pixels, 1, pixel_data_size, fout);
        fclose(fout);

        printf("Success: Message infused into %s\n", output_path);
        free(pixels);

    } else if (strcmp(argv[1], "--extract") == 0) {
        if (argc < 3) {
            printf("Error: Missing filename for --extract\n");
            return 1;
        }

        const char *input_path = argv[2];
        FILE *fin = fopen(input_path, "rb");
        if (!fin) {
            printf("Error: Could not open file %s\n", input_path);
            return 1;
        }

        /* Skip header */
        fseek(fin, BMP_HEADER_SIZE, SEEK_SET);

        /* Get pixel data size */
        fseek(fin, 0, SEEK_END);
        long pixel_data_size = ftell(fin) - BMP_HEADER_SIZE;
        fseek(fin, BMP_HEADER_SIZE, SEEK_SET);

        unsigned char *pixels = (unsigned char*)malloc(pixel_data_size);
        fread(pixels, 1, pixel_data_size, fin);
        fclose(fin);

        /* Extract message */
        char *message = extract_message(pixels, pixel_data_size);
        if (message) {
            printf("Extracted Message: %s\n", message);
            free(message);
        } else {
            printf("Error: No hidden message found or corrupted data.\n");
        }

        free(pixels);
    } else {
        printf("Error: Unknown mode %s\n", argv[1]);
    }

    return 0;
}
