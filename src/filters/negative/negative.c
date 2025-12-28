#include <stdio.h>
#include <stdlib.h>

#pragma pack(push, 1)
typedef struct {
    unsigned short bfType; 
    unsigned int bfSize; 
    unsigned short bfReserved1; 
    unsigned short bfReserved2; 
    unsigned int bfOffBits; 
} BITMAPFILEHEADER;

typedef struct {
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
} BITMAPINFOHEADER;

typedef struct {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
} RGB;

#pragma pack(pop)

void create_negative_image(const char *input_file, const char *output_file) {
    FILE *infile = fopen(input_file, "rb");
    if (infile == NULL) {
        printf("Error opening input file\n");
        return;
    }

    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;

    fread(&fileHeader, sizeof(BITMAPFILEHEADER), 1, infile);
    fread(&infoHeader, sizeof(BITMAPINFOHEADER), 1, infile);

    // Check if the file is a valid BMP file
    if (fileHeader.bfType != 0x4D42) {
        printf("Not a valid BMP file\n");
        fclose(infile);
        return;
    }

    // Allocate memory for image data
    int row_padded = (infoHeader.biWidth * 3 + 3) & (~3);
    unsigned char *data = (unsigned char *)malloc(row_padded * infoHeader.biHeight);
    if (data == NULL) {
        printf("Memory allocation failed\n");
        fclose(infile);
        return;
    }

    fread(data, sizeof(unsigned char), row_padded * infoHeader.biHeight, infile);
    fclose(infile);

    // Create the negative image
    for (int i = 0; i < infoHeader.biHeight; i++) {
        for (int j = 0; j < infoHeader.biWidth; j++) {
            int pixel_offset = i * row_padded + j * 3;
            data[pixel_offset] = 255 - data[pixel_offset]; // Blue
            data[pixel_offset + 1] = 255 - data[pixel_offset + 1]; // Green
            data[pixel_offset + 2] = 255 - data[pixel_offset + 2]; // Red
        }
    }

    // Open the output file for writing
    FILE *outfile = fopen(output_file, "wb");
    if (outfile == NULL) {
        printf("Error opening output file\n");
        free(data);
        return;
    }

    // Write the headers to the output file
    fwrite(&fileHeader, sizeof(BITMAPFILEHEADER), 1, outfile);
    fwrite(&infoHeader, sizeof(BITMAPINFOHEADER), 1, outfile);

    // Write the modified image data to the output file
    fwrite(data, sizeof(unsigned char), row_padded * infoHeader.biHeight, outfile);

    fclose(outfile);
    free(data);

    printf("Negative image saved to %s\n", output_file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: negative <input.bmp> <output.bmp>\n");
        return 1;
    }

    create_negative_image(argv[1], argv[2]);
    return 0;
}
