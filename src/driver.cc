#include <iostream>
#include <vector>

#include "image.hpp"

int main() {
  Image img = CreateImage(4, "test", 4);

  FillTestPattern(img);

  std::cout << "Original:\n";
  PrintImage(img);

  std::cout << "After resize:\n";
  const int kNewDimension = 6;
  ResizeImage(img, kNewDimension, kNewDimension);
  PrintImage(img);

  std::cout << "Creating Backup:\n";
  Image backup = CopyImage(img);
  PrintImage(backup);

  std::cout << "After blur:\n";
  ApplyBlur(img);
  PrintImage(img);

  std::cout << "Checking Backup Untouched:\n";
  PrintImage(backup);

  std::cout << "Cleaning up...\n";
  ResetImage(img);
  ResetImage(backup);

  std::cout << "Being extra tidy...\n";
  ResetImage(img);
  ResetImage(backup);

  std::cout << "Done.\n";
  return 0;
}