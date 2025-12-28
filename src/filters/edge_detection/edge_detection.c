#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#pragma pack(push, 1)

/* ===== BMP FILE HEADER ===== */
typedef struct {
    unsigned short bfType;
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;
} BITMAPFILEHEADER;

/* ===== BMP INFO HEADER ===== */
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

/* ===== RGB PIXEL ===== */
typedef struct {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
} RGBPIXEL;

#pragma pack(pop)

/* ===== CONVERT TO GRAYSCALE ===== */
void toGrayscale(RGBPIXEL* img, int w, int h, unsigned char* gray) {
    for (int i = 0; i < w * h; i++) {
        gray[i] = (unsigned char)(
            0.299 * img[i].red +
            0.587 * img[i].green +
            0.114 * img[i].blue
        );
    }
}

/* ===== SOBEL EDGE DETECTION ===== */
void applyEdgeDetection(unsigned char* gray, int w, int h, unsigned char* edges) {
    int sobelX[3][3] = {
        {-1, 0, 1},
        {-2, 0, 2},
        {-1, 0, 1}
    };
    int sobelY[3][3] = {
        {-1, -2, -1},
        { 0,  0,  0},
        { 1,  2,  1}
    };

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

            int magnitude = (int)sqrt(gx * gx + gy * gy);
            if (magnitude > 255) magnitude = 255;

            edges[y * w + x] = (unsigned char)magnitude;
        }
    }
}

/* ===== SAVE BMP ===== */
void saveBMP(
    const char* filename,
    BITMAPFILEHEADER* fileHeader,
    BITMAPINFOHEADER* infoHeader,
    RGBPIXEL* pixels
) {
    FILE* bmpFile = fopen(filename, "wb");
    if (!bmpFile) {
        printf("Error: Unable to open output file.\n");
        return;
    }

    int rowSize = infoHeader->biWidth * 3;
    int padding = (4 - (rowSize % 4)) % 4;

    infoHeader->biSizeImage = (rowSize + padding) * abs(infoHeader->biHeight);
    fileHeader->bfSize =
        sizeof(BITMAPFILEHEADER) +
        sizeof(BITMAPINFOHEADER) +
        infoHeader->biSizeImage;

    fwrite(fileHeader, sizeof(BITMAPFILEHEADER), 1, bmpFile);
    fwrite(infoHeader, sizeof(BITMAPINFOHEADER), 1, bmpFile);

    for (int y = 0; y < abs(infoHeader->biHeight); y++) {
        for (int x = 0; x < infoHeader->biWidth; x++) {
            fwrite(
                &pixels[y * infoHeader->biWidth + x],
                sizeof(RGBPIXEL),
                1,
                bmpFile
            );
        }
        for (int p = 0; p < padding; p++) {
            fputc(0, bmpFile);
        }
    }

    fclose(bmpFile);
}

/* ===== MAIN ===== */
int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input.bmp> <output.bmp>\n", argv[0]);
        return -1;
    }

    const char* inputFile = argv[1];
    const char* outputFile = argv[2];

    FILE* bmpFile = fopen(inputFile, "rb");
    if (!bmpFile) {
        printf("Error: Unable to open input BMP file.\n");
        return -1;
    }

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
    int height = abs(infoHeader.biHeight);

    RGBPIXEL* pixels = (RGBPIXEL*)malloc(width * height * sizeof(RGBPIXEL));
    fseek(bmpFile, fileHeader.bfOffBits, SEEK_SET);
    fread(pixels, sizeof(RGBPIXEL), width * height, bmpFile);
    fclose(bmpFile);

    unsigned char* grayscale = (unsigned char*)malloc(width * height);
    unsigned char* edges = (unsigned char*)malloc(width * height);

    toGrayscale(pixels, width, height, grayscale);
    applyEdgeDetection(grayscale, width, height, edges);

    RGBPIXEL* outputImage = (RGBPIXEL*)malloc(width * height * sizeof(RGBPIXEL));
    for (int i = 0; i < width * height; i++) {
        outputImage[i].red =
        outputImage[i].green =
        outputImage[i].blue = edges[i];
    }

    saveBMP(outputFile, &fileHeader, &infoHeader, outputImage);

    free(pixels);
    free(outputImage);
    free(grayscale);
    free(edges);

    printf("Edge detection complete. Output saved to %s\n", outputFile);
    return 0;
}
