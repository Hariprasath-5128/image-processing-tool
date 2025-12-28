#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
} RGBPIXEL;
#pragma pack(pop)

// Convert image to grayscale
void toGrayscale(RGBPIXEL* img, int w, int h, unsigned char* gray) {
    for (int i = 0; i < w * h; i++) {
        // Convert RGB to grayscale using the standard formula
        gray[i] = (unsigned char)(0.299 * img[i].red + 0.587 * img[i].green + 0.114 * img[i].blue);
    }
}

// Apply Sobel edge detection
void applyEdgeDetection(unsigned char* gray, int w, int h, unsigned char* edges) {
    int sobelX[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int sobelY[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int gx = 0, gy = 0;

            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    int val = gray[(y + ky) * w + (x + kx)];
                    gx += sobelX[ky + 1][kx + 1] * val;
                    gy += sobelY[ky + 1][kx + 1] * val;
                }
            }

            // Calculate the magnitude of the gradient
            int magnitude = (int)sqrt(gx * gx + gy * gy);
            edges[y * w + x] = (unsigned char)(magnitude > 255 ? 255 : magnitude); // Clamp to 255
        }
    }
}

// Invert the image to create a negative sketch
void invertImage(unsigned char* img, int size) {
    for (int i = 0; i < size; i++) {
        img[i] = 255 - img[i];  // Invert pixel intensity
    }
}

// Save BMP image with proper padding and headers
void saveBMP(const char* filename, BITMAPFILEHEADER* fileHeader, BITMAPINFOHEADER* infoHeader, RGBPIXEL* pixels) {
    FILE* bmpFile = fopen(filename, "wb");
    if (!bmpFile) {
        printf("Error: Unable to open file for writing.\n");
        return;
    }

    // Compute padding for rows (to make each row multiple of 4 bytes)
    int rowSize = infoHeader->biWidth * 3;
    int padding = (4 - (rowSize % 4)) % 4;
    infoHeader->biSizeImage = (rowSize + padding) * abs(infoHeader->biHeight);
    fileHeader->bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + infoHeader->biSizeImage;

    // Write headers
    fwrite(fileHeader, sizeof(BITMAPFILEHEADER), 1, bmpFile);
    fwrite(infoHeader, sizeof(BITMAPINFOHEADER), 1, bmpFile);

    // Write pixel data with padding
    for (int y = 0; y < abs(infoHeader->biHeight); y++) {
        for (int x = 0; x < infoHeader->biWidth; x++) {
            fwrite(&pixels[y * infoHeader->biWidth + x], sizeof(RGBPIXEL), 1, bmpFile);
        }
        // Add padding to each row
        for (int p = 0; p < padding; p++) {
            fputc(0, bmpFile);  // Padding bytes
        }
    }

    fclose(bmpFile);
}

// Main function
int main(int argc, char* argv[]) {
    // Ensure proper number of arguments are passed (input file, output file)
    if (argc < 3) {
        printf("Usage: %s <input.bmp> <output.bmp>\n", argv[0]);
        return -1;
    }

    char* inputFile = argv[1];  // Input file path
    char* outputFile = argv[2]; // Output file path

    // Open BMP input file
    FILE* bmpFile = fopen(inputFile, "rb");
    if (!bmpFile) {
        printf("Error: Unable to open BMP file: %s\n", inputFile);
        return -1;
    }

    // Read headers
    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;
    fread(&fileHeader, sizeof(BITMAPFILEHEADER), 1, bmpFile);
    fread(&infoHeader, sizeof(BITMAPINFOHEADER), 1, bmpFile);

    if (fileHeader.bfType != 0x4D42) {
        printf("Error: Not a valid BMP file.\n");
        fclose(bmpFile);
        return -1;
    }

    int width = infoHeader.biWidth;
    int height = abs(infoHeader.biHeight);  // Ensure height is positive
    RGBPIXEL* pixels = (RGBPIXEL*)malloc(width * height * sizeof(RGBPIXEL));
    fseek(bmpFile, fileHeader.bfOffBits, SEEK_SET);
    fread(pixels, sizeof(RGBPIXEL), width * height, bmpFile);
    fclose(bmpFile);

    // Grayscale, edge detection, and negative sketch steps
    unsigned char* grayscale = (unsigned char*)malloc(width * height);
    unsigned char* edges = (unsigned char*)malloc(width * height);
    toGrayscale(pixels, width, height, grayscale);
    applyEdgeDetection(grayscale, width, height, edges);
    invertImage(edges, width * height);

    // Store the result in an RGB pixel array for saving as a BMP
    RGBPIXEL* outputImage = (RGBPIXEL*)malloc(width * height * sizeof(RGBPIXEL));
    for (int i = 0; i < width * height; i++) {
        outputImage[i].red = outputImage[i].green = outputImage[i].blue = edges[i];
    }

    // Save the output image as a BMP
    saveBMP(outputFile, &fileHeader, &infoHeader, outputImage);

    // Free allocated memory
    free(pixels);
    free(outputImage);
    free(grayscale);
    free(edges);

    printf("Negative sketch saved as '%s'\n", outputFile);
    return 0;
}
