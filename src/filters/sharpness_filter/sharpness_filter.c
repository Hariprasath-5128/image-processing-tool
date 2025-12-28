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

void applySharpen(unsigned char* imageData, int width, int height) {
    int kernel[3][3] = {{ 0, -1,  0 },
                        {-1,  5, -1 },
                        { 0, -1,  0 }};
    
    int rowSize = (width * 3 + 3) & (~3);
    unsigned char* tempData = (unsigned char*)malloc(rowSize * height);
    memcpy(tempData, imageData, rowSize * height);
    
    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            int sumR = 0, sumG = 0, sumB = 0;
            
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    int pixelIndex = ((y + ky) * rowSize) + ((x + kx) * 3);
                    sumB += tempData[pixelIndex] * kernel[ky + 1][kx + 1];
                    sumG += tempData[pixelIndex + 1] * kernel[ky + 1][kx + 1];
                    sumR += tempData[pixelIndex + 2] * kernel[ky + 1][kx + 1];
                }
            }
            
            int pixelIndex = (y * rowSize) + (x * 3);
            imageData[pixelIndex] = (sumB > 255) ? 255 : (sumB < 0) ? 0 : sumB;
            imageData[pixelIndex + 1] = (sumG > 255) ? 255 : (sumG < 0) ? 0 : sumG;
            imageData[pixelIndex + 2] = (sumR > 255) ? 255 : (sumR < 0) ? 0 : sumR;
        }
    }
    free(tempData);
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
    applySharpen(imageData, width, height);

    writeBMP(outputFile, &fileHeader, &infoHeader, imageData);
    free(imageData);

    printf("Sharpening effect applied. Output saved to %s\n", outputFile);
    return 0;
}
