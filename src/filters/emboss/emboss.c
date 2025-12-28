#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#pragma pack(1)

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

// Function to read BMP image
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

// Function to write BMP image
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

// Function to convert image to grayscale
void toGrayscale(unsigned char* imageData, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        unsigned char gray = (imageData[i * 3] + imageData[i * 3 + 1] + imageData[i * 3 + 2]) / 3;
        imageData[i * 3] = imageData[i * 3 + 1] = imageData[i * 3 + 2] = gray;
    }
}

// Function to apply emboss effect
void applyEmboss(unsigned char* imageData, int width, int height) {
    unsigned char* copy = (unsigned char*)malloc(width * height * 3);
    if (!copy) {
        printf("Error: Memory allocation failed for embossing.\n");
        return;
    }
    
    memcpy(copy, imageData, width * height * 3);

    int kernel[3][3] = { {-2, -1, 0}, {-1, 1, 1}, {0, 1, 2} };

    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            int sum = 0;

            for (int j = -1; j <= 1; j++) {
                for (int i = -1; i <= 1; i++) {
                    int pixelIndex = ((y + j) * width + (x + i)) * 3;
                    unsigned char gray = (copy[pixelIndex] + copy[pixelIndex + 1] + copy[pixelIndex + 2]) / 3;
                    sum += gray * kernel[j + 1][i + 1];
                }
            }

            int pixelIndex = (y * width + x) * 3;
            int embossed = fmin(fmax(sum + 128, 0), 255);  // Normalize and shift values

            imageData[pixelIndex] = embossed;     // Blue
            imageData[pixelIndex + 1] = embossed; // Green
            imageData[pixelIndex + 2] = embossed; // Red
        }
    }

    free(copy);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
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
    
    printf("Processing BMP Image: %s\n", inputFile);
    printf("Width: %d, Height: %d\n", width, height);

    toGrayscale(imageData, width, height);
    applyEmboss(imageData, width, height);

    writeBMP(outputFile, &fileHeader, &infoHeader, imageData);
    free(imageData);

    printf("Emboss effect applied. Output saved to %s\n", outputFile);
    return 0;
}
