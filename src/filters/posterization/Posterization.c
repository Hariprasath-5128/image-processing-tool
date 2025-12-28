#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#pragma pack(1)  // Ensure structure packing

// BMP File Header Structure
typedef struct {
    unsigned char bfType[2];  
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;  
} BITMAPFILEHEADER;

// BMP Info Header Structure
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

    fread(fileHeader, sizeof(BITMAPFILEHEADER), 1, file);
    fread(infoHeader, sizeof(BITMAPINFOHEADER), 1, file);

    if (fileHeader->bfType[0] != 'B' || fileHeader->bfType[1] != 'M') {
        printf("Error: Not a valid BMP file\n");
        fclose(file);
        return NULL;
    }

    int width = infoHeader->biWidth;
    int height = abs(infoHeader->biHeight);
    int rowSize = (width * 3 + 3) & (~3);
    int dataSize = rowSize * height;

    unsigned char* data = (unsigned char*)malloc(dataSize);
    if (!data) {
        printf("Error: Memory allocation failed\n");
        fclose(file);
        return NULL;
    }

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

    fwrite(fileHeader, sizeof(BITMAPFILEHEADER), 1, file);
    fwrite(infoHeader, sizeof(BITMAPINFOHEADER), 1, file);

    int width = infoHeader->biWidth;
    int height = abs(infoHeader->biHeight);
    int rowSize = (width * 3 + 3) & (~3);
    fwrite(imageData, 1, rowSize * height, file);

    fclose(file);
}

// Function to apply posterization
void posterizeImage(unsigned char* imageData, int width, int height, int levels) {
    int step = 256 / levels;
    for (int i = 0; i < width * height * 3; i++) {
        imageData[i] = (imageData[i] / step) * step;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input.bmp> <output.bmp> [levels (2-256, default: 8)]\n", argv[0]);
        return 1;
    }

    const char* inputFile = argv[1];
    const char* outputFile = argv[2];

    // Default posterization levels = 8 (if not provided)
    int levels = (argc >= 4) ? atoi(argv[3]) : 8;

    // Ensure levels are within range (2-256)
    if (levels < 2 || levels > 256) {
        printf("Warning: Invalid levels! Using default value (8).\n");
        levels = 8;
    }

    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;

    unsigned char* imageData = readBMP(inputFile, &fileHeader, &infoHeader);
    if (!imageData) {
        printf("Error: Could not process the image.\n");
        return 1;
    }

    int width = infoHeader.biWidth, height = abs(infoHeader.biHeight);
    
    printf("Processing BMP Image: %s\n", inputFile);
    printf("Width: %d, Height: %d, Posterization Levels: %d\n", width, height, levels);

    posterizeImage(imageData, width, height, levels);

    writeBMP(outputFile, &fileHeader, &infoHeader, imageData);
    free(imageData);

    printf("Posterization complete. Output saved to %s\n", outputFile);
    return 0;
}
