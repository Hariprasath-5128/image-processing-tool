#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#pragma pack(1)

typedef struct {
    unsigned char bfType[2];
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

unsigned char* readBMP(const char* filename, BITMAPFILEHEADER* fileHeader, BITMAPINFOHEADER* infoHeader) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error: Unable to open file %s\n", filename);
        return NULL;
    }
    fread(fileHeader, sizeof(BITMAPFILEHEADER), 1, file);
    fread(infoHeader, sizeof(BITMAPINFOHEADER), 1, file);
    
    int width = infoHeader->biWidth, height = abs(infoHeader->biHeight);
    int padding = (4 - (width * 3) % 4) % 4;
    unsigned char* data = malloc(width * height * 3);
    if (!data) {
        fclose(file);
        return NULL;
    }
    
    for (int i = 0; i < height; i++) {
        fread(data + (i * width * 3), 3, width, file);
        fseek(file, padding, SEEK_CUR);
    }
    fclose(file);
    return data;
}

void writeBMP(const char* filename, BITMAPFILEHEADER* fileHeader, BITMAPINFOHEADER* infoHeader, unsigned char* imageData) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("Error: Unable to write to file %s\n", filename);
        return;
    }
    fwrite(fileHeader, sizeof(BITMAPFILEHEADER), 1, file);
    fwrite(infoHeader, sizeof(BITMAPINFOHEADER), 1, file);
    
    int width = infoHeader->biWidth, height = abs(infoHeader->biHeight);
    int padding = (4 - (width * 3) % 4) % 4;
    for (int i = 0; i < height; i++) {
        fwrite(imageData + (i * width * 3), 3, width, file);
        for (int p = 0; p < padding; p++) fputc(0, file);
    }
    fclose(file);
}

void applyRGBTint(unsigned char* imageData, int width, int height, float redMultiplier, float greenMultiplier, float blueMultiplier) {
    for (int i = 0; i < width * height; i++) {
        int index = i * 3;
        int blue  = (int)((float)imageData[index] * blueMultiplier);
        int green = (int)((float)imageData[index + 1] * greenMultiplier);
        int red   = (int)((float)imageData[index + 2] * redMultiplier);

        imageData[index]     = (blue > 255) ? 255 : (blue < 0) ? 0 : blue;
        imageData[index + 1] = (green > 255) ? 255 : (green < 0) ? 0 : green;
        imageData[index + 2] = (red > 255) ? 255 : (red < 0) ? 0 : red;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3 || argc > 6) {  // Accepts 2 to 5 arguments
        printf("Usage: %s <input.bmp> <output.bmp> [<red_multiplier> <green_multiplier> <blue_multiplier>]\n", argv[0]);
        return 1;
    }

    const char* inputFile = argv[1];
    const char* outputFile = argv[2];

    // Set default RGB multipliers if not provided
    float redMultiplier = (argc > 3) ? atof(argv[3]) : 1.1;
    float greenMultiplier = (argc > 4) ? atof(argv[4]) : 1.05;
    float blueMultiplier = (argc > 5) ? atof(argv[5]) : 1.0;

    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;
    unsigned char* imageData = readBMP(inputFile, &fileHeader, &infoHeader);
    if (!imageData) {
        printf("Failed to read input file.\n");
        return 1;
    }

    int width = infoHeader.biWidth, height = abs(infoHeader.biHeight);
    applyRGBTint(imageData, width, height, redMultiplier, greenMultiplier, blueMultiplier);
    writeBMP(outputFile, &fileHeader, &infoHeader, imageData);
    
    free(imageData);
    printf("RGB Tint applied successfully. Output saved to %s\n", outputFile);
    return 0;
}
