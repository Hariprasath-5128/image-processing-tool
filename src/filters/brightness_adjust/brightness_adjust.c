#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#pragma pack(1)  // Ensure structure packing

typedef struct {
    unsigned char bfType[2];  // "BM" for bitmap files
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;  // Offset to image data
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

// Function to read a BMP image
unsigned char* readBMP(const char* filename, BITMAPFILEHEADER* fileHeader, BITMAPINFOHEADER* infoHeader) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return NULL;
    }

    // Read headers
    fread(fileHeader, sizeof(BITMAPFILEHEADER), 1, file);
    fread(infoHeader, sizeof(BITMAPINFOHEADER), 1, file);

    // Validate BMP format
    if (fileHeader->bfType[0] != 'B' || fileHeader->bfType[1] != 'M') {
        printf("Error: Not a valid BMP file\n");
        fclose(file);
        return NULL;
    }

    int width = infoHeader->biWidth;
    int height = abs(infoHeader->biHeight);
    int rowSize = (width * 3 + 3) & (~3);  // Ensure row size is a multiple of 4
    int dataSize = rowSize * height;

    // Allocate memory for image data
    unsigned char* data = (unsigned char*)malloc(dataSize);
    if (!data) {
        printf("Error: Memory allocation failed\n");
        fclose(file);
        return NULL;
    }

    // Move to pixel data
    fseek(file, fileHeader->bfOffBits, SEEK_SET);
    fread(data, 1, dataSize, file);
    fclose(file);

    return data;
}

// Function to write a BMP image
void writeBMP(const char* filename, BITMAPFILEHEADER* fileHeader, BITMAPINFOHEADER* infoHeader, unsigned char* imageData) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("Error: Could not write to file %s\n", filename);
        return;
    }

    // Write headers
    fwrite(fileHeader, sizeof(BITMAPFILEHEADER), 1, file);
    fwrite(infoHeader, sizeof(BITMAPINFOHEADER), 1, file);

    int width = infoHeader->biWidth;
    int height = abs(infoHeader->biHeight);
    int rowSize = (width * 3 + 3) & (~3);  // Ensure row size is a multiple of 4
    fwrite(imageData, 1, rowSize * height, file);

    fclose(file);
}

// Function to adjust brightness
void adjustBrightness(unsigned char* imageData, int width, int height, int brightness) {
    int rowSize = (width * 3 + 3) & (~3);  // Ensure row alignment
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width * 3; x++) {
            int index = y * rowSize + x;
            int newValue = imageData[index] + brightness;
            imageData[index] = (newValue > 255) ? 255 : (newValue < 0) ? 0 : newValue;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input.bmp> <output.bmp> [brightness (-255 to 255, default: 50)]\n", argv[0]);
        return 1;
    }

    const char* inputFile = argv[1];
    const char* outputFile = argv[2];

    // Default brightness if not provided
    int brightness = (argc >= 4) ? atoi(argv[3]) : 50;  // Default brightness = 50

    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;

    unsigned char* imageData = readBMP(inputFile, &fileHeader, &infoHeader);
    if (!imageData) {
        printf("Error: Could not process the image.\n");
        return 1;
    }

    int width = infoHeader.biWidth, height = abs(infoHeader.biHeight);
    
    printf("Processing BMP Image: %s\n", inputFile);
    printf("Width: %d, Height: %d, Brightness Adjustment: %d\n", width, height, brightness);

    adjustBrightness(imageData, width, height, brightness);

    writeBMP(outputFile, &fileHeader, &infoHeader, imageData);
    free(imageData);

    printf("Brightness adjustment complete. Output saved to %s\n", outputFile);
    return 0;
}
