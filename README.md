# Image Processing Tool

A desktop application for applying various image filters to BMP images. Built with C for high-performance image processing and Python (Tkinter) for an intuitive GUI with drag-and-drop support.

## Features

- **15 Image Processing Filters:**
  - Blur Effect
  - Brightness Adjustment
  - Edge Detection
  - Emboss
  - Grayscale
  - Kaleidoscope Effect
  - Negative
  - Posterization
  - RGB Tint
  - Sepia Filter
  - Sharpness Filter
  - Sketch Output
  - Solarize
  - Vignette

- **User-Friendly GUI** with drag-and-drop functionality
- **Real-time Preview** of processed images
- **BMP Image Support** (24-bit color)

## Prerequisites

- Python 3.7+
- GCC or MinGW (for compiling C programs)
- Windows/Linux/macOS

## Installation

1. Clone the repository:
'''bash
git clone https://github.com/Hariprasath-5128/Image-Processing-Tool.git
cd Image-Processing-Tool
'''

2. Install Python dependencies:
pip install -r requirements.txt


3. Compile C filter programs:
Windows (using MinGW)
cd src/filters/blur_effect
gcc blur_effect.c -o blur_effect.exe

Linux/macOS
gcc blur_effect.c -o blur_effect

Repeat for all filter directories or run the compile_all.sh (from the /build)

## Usage

1. Run the GUI application:
python src/gui/image_processing_gui.py

2. Select or drag-and-drop a BMP image
3. Choose a filter from the dropdown menu
4. Click "Run" to process the image
5. View the result in the popup window

## Project Structure

src/filters/ # C source code for image filters
src/gui/ # Python GUI application
samples/ # Sample BMP images for testing
docs/ # Documentation and screenshots

## Technical Details

### Image Processing Algorithms

- **Edge Detection:** Sobel operator for gradient calculation
- **Sharpness Filter:** 3x3 convolution kernel
- **Vignette:** Radial distance-based darkening
- **Sepia:** Color transformation matrix

### BMP File Format

All filters support 24-bit BMP images with proper padding handling.
⚠️ **This tool supports only 24-bit BMP images.**

All image processing filters in this project are designed to work with **uncompressed 24-bit BMP (Bitmap) images**.  
If you try to use other formats (such as 32-bit BMP, indexed BMP, PNG, JPG, etc.), the filters may not work correctly.

### ✅ How to Convert Images to 24-bit BMP

If your image is not a 24-bit BMP, please convert it using the link below before processing:

🔗 **Online Converter:**  
https://image.online-convert.com/convert-to-bmp

**Steps:**
1. Upload your image (PNG / JPG / other BMP formats)
2. Choose **BMP** as the output format
3. Ensure the output is **24-bit BMP**
4. Download and use the converted image in this application

✔ After conversion, all filters (Grayscale, Edge Detection, Kaleidoscope, etc.) will work correctly.

## Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Author

Hariprasath M – [@Hariprasath-5128](https://github.com/Hariprasath-5128)

## Acknowledgments

- Sobel edge detection algorithm
- Standard sepia tone transformation matrices