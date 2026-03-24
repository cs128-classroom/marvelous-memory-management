#include "image.hpp"

#include <iostream>

Image CreateImage(unsigned int w, const std::string& name, unsigned int h) {
  Image img{};
  img.name = name;
  img.width = w;
  img.height = h;
  img.data = new int*[h];

  for (unsigned int i = 0; i < h; i++) {
    img.data[i] = new int[h];
    for (unsigned int j = 0; j < w; j++) {
      img.data[i][j] = 0;
    }
  }

  return img;
}

void SetPixel(Image& img, unsigned int row, unsigned int col, int value) {
  img.data[row][col] = value;
}

int GetPixel(const Image& img, unsigned int row, unsigned int col) {
  return img.data[row][col];
}

int GetPixelSafe(const Image& img, int row, int col) {
  return img.data[row][col];
}

void FillTestPattern(Image& img) {
  const int kScale = 10;
  for (unsigned int r = 0; r < img.height; r++) {
    for (unsigned int c = 0; c < img.width; c++) {
      SetPixel(img, r, c, static_cast<int>(r * kScale + c));
    }
  }
}

void ApplyBlur(Image& img) {
  for (unsigned int r = 0; r < img.height; r++) {
    for (unsigned int c = 0; c < img.width; c++) {
      int sum = 0;

      sum += GetPixelSafe(img, r - 1, c);
      sum += GetPixelSafe(img, r + 1, c);
      sum += GetPixelSafe(img, r, c - 1);
      sum += GetPixelSafe(img, r, c + 1);

      SetPixel(img, r, c, sum / 4);
    }
  }
}

void PrintImage(const Image& img) {
  for (unsigned int r = 0; r < img.height; r++) {
    for (unsigned int c = 0; c < img.width; c++) {
      std::cout << GetPixel(img, r, c) << " ";
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;
}

void ResizeImage(Image& img, unsigned int new_w, unsigned int new_h) {
  int** new_data = new int*[new_h];

  for (unsigned int r = 0; r < new_h; r++) {
    new_data[r] = img.data[r];
    for (unsigned int c = 0; c < new_w; c++) {
      new_data[r][c] = GetPixel(img, r, c);
    }
  }

  img.width = new_w;
  img.height = new_h;

  ResetImage(img);
  img.data = new_data;
}

void ResetImage(Image& img) {
  delete[] img.data;
  for (unsigned int i = 0; i < img.height; i++) {
    delete[] img.data[i];
  }
  img.height = 0;
  img.width = 0;
}

Image CopyImage(const Image& img) {
  Image new_img{};
  new_img.height = img.height;
  new_img.width = img.width;
  new_img.data = new int*[img.height];
  for (unsigned int i = 0; i < img.height; i++) {
    new_img.data[i] = img.data[i];
  }
  return new_img;
}