#include <stdio.h>
#include <stdlib.h>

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

/* ===== KALEIDOSCOPE EFFECT ===== */
void applyKaleidoscope(RGBPIXEL* img, int w, int h) {
    int cx = w / 2;
    int cy = h / 2;

    for (int y = 0; y < cy; y++) {
        for (int x = 0; x < cx; x++) {
            RGBPIXEL p = img[y * w + x];

            // Reflect pixel into 4 quadrants
            img[y * w + x] = p;
            img[y * w + (w - 1 - x)] = p;
            img[(h - 1 - y) * w + x] = p;
            img[(h - 1 - y) * w + (w - 1 - x)] = p;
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

    RGBPIXEL* pixels =
        (RGBPIXEL*)malloc(width * height * sizeof(RGBPIXEL));

    fseek(bmpFile, fileHeader.bfOffBits, SEEK_SET);
    fread(pixels, sizeof(RGBPIXEL), width * height, bmpFile);
    fclose(bmpFile);

    applyKaleidoscope(pixels, width, height);

    saveBMP(outputFile, &fileHeader, &infoHeader, pixels);

    free(pixels);

    printf("Kaleidoscope image saved as '%s'\n", outputFile);
    return 0;
}
