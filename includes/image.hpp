#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <string>

struct Image {
  unsigned int width;
  unsigned int height;
  int** data;
  std::string name;
};

Image CreateImage(unsigned int w, const std::string& name, unsigned int h);

void SetPixel(Image& img, unsigned int row, unsigned int col, int value);
int GetPixel(const Image& img, unsigned int row, unsigned int col);
int GetPixelSafe(const Image& img, int row, int col);

void FillTestPattern(Image& img);
void ApplyBlur(Image& img);
void PrintImage(const Image& img);

void ResizeImage(Image& img, unsigned int new_w, unsigned int new_h);

void ResetImage(Image& img);
Image CopyImage(const Image& img);

#endif  // IMAGE_HPP
