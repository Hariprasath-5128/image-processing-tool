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
    int rowSize = (width * 3 + 3) & (~3);  // Ensure row size is a multiple of 4 (BMP padding rule)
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
    size_t bytesRead = fread(data, 1, dataSize, file);
    fclose(file);

    if (bytesRead != dataSize) {
        printf("Warning: Expected %d bytes, but only read %zu bytes. File might be truncated.\n", dataSize, bytesRead);
        free(data);
        return NULL;
    }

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
    int rowSize = (width * 3 + 3) & (~3);  // BMP row padding
    fwrite(imageData, 1, rowSize * height, file);

    fclose(file);
}

// Apply Sepia Filter
void applySepia(unsigned char* imageData, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        unsigned char r = imageData[i * 3 + 2];  // Red
        unsigned char g = imageData[i * 3 + 1];  // Green
        unsigned char b = imageData[i * 3];      // Blue

        unsigned char newR = (unsigned char)fmin((0.393 * r + 0.769 * g + 0.189 * b), 255);
        unsigned char newG = (unsigned char)fmin((0.349 * r + 0.686 * g + 0.168 * b), 255);
        unsigned char newB = (unsigned char)fmin((0.272 * r + 0.534 * g + 0.131 * b), 255);

        imageData[i * 3 + 2] = newR;
        imageData[i * 3 + 1] = newG;
        imageData[i * 3] = newB;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input.bmp> <output.bmp>\n", argv[0]);
        return 1;
    }

    const char* inputFile = argv[1];
    const char* outputFile = argv[2];
    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;

    unsigned char* imageData = readBMP(inputFile, &fileHeader, &infoHeader);
    if (!imageData) {
        printf("Error: Could not process the image.\n");
        return 1;
    }

    int width = infoHeader.biWidth, height = abs(infoHeader.biHeight);
    applySepia(imageData, width, height);

    writeBMP(outputFile, &fileHeader, &infoHeader, imageData);
    free(imageData);

    printf("Sepia filter applied successfully. Output saved to %s\n", outputFile);
    return 0;
}
