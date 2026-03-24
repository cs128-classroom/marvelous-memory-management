// clang-format off
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//  Written By : <Your Name>                  Environment : ubuntu:bionic               //
//  Date ......: <00/00/00>                      Compiler ...: clang-10                    //
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
/////////////////////////////////////////////////////////////////////////////////////////////
//                             Framework Set-up //
/////////////////////////////////////////////////////////////////////////////////////////////
#ifndef CATCH_CONFIG_MAIN
#  define CATCH_CONFIG_MAIN
#endif
#include "catch.hpp"
/////////////////////////////////////////////////////////////////////////////////////////////
//                                 Includes //
/////////////////////////////////////////////////////////////////////////////////////////////
#include <stdexcept>

#include "image.hpp"

/////////////////////////////////////////////////////////////////////////////////////////////
//                             Helpers/Constants //
/////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////
//                                Test Cases //
/////////////////////////////////////////////////////////////////////////////////////////////

TEST_CASE("CreateImage/ResetImage", "[CreateImage][ResetImage]") {
  Image img = CreateImage(4, "test", 4);

  REQUIRE(img.height == 4);
  REQUIRE(img.width == 4);
  REQUIRE(img.name == "test");

  for (unsigned int i = 0; i < 4; i++) {
    for (unsigned int j = 0; j < 4; j++) {
      REQUIRE(img.data[i][j] == 0);
    }
  }

  ResetImage(img);
  REQUIRE(img.data == nullptr);
}

TEST_CASE("SetPixel/GetPixel/ResetImage", "[SetPixel][GetPixel][ResetImage]") {
  Image img = CreateImage(4, "test", 4);

  for (unsigned int i = 0; i < 4; i++) {
    for (unsigned int j = 0; j < 4; j++) {
      SetPixel(img, i, j, static_cast<int>(i + j));
    }
  }

  for (unsigned int i = 0; i < 4; i++) {
    for (unsigned int j = 0; j < 4; j++) {
      REQUIRE(GetPixel(img, i, j) == static_cast<int>(i + j));
    }
  }

  ResetImage(img);
  REQUIRE(img.data == nullptr);
}

TEST_CASE("SetPixel/GetPixelSafe/ResetImage",
          "[SetPixel][GetPixelSafe][ResetImage]") {
  Image img = CreateImage(4, "test", 4);

  for (unsigned int i = 0; i < 4; i++) {
    for (unsigned int j = 0; j < 4; j++) {
      SetPixel(img, i, j, static_cast<int>(i + j));
    }
  }
  const int kLowLimit = -1, kHighLimit = 5;
  for (int i = kLowLimit; i < kHighLimit; i++) {
    for (int j = kLowLimit; j < kHighLimit; j++) {
      if (i == kLowLimit || j == kLowLimit || i == kHighLimit - 1 ||
          j == kHighLimit - 1) {
        REQUIRE(GetPixelSafe(img, i, j) == 0);
      } else {
        REQUIRE(GetPixelSafe(img, i, j) == i + j);
      }
    }
  }

  ResetImage(img);
  REQUIRE(img.data == nullptr);
}

TEST_CASE("CreateImage/FillTestPattern/ResetImage",
          "[CreateImage][FillTestPattern][ResetImage]") {
  Image img = CreateImage(4, "test", 4);

  FillTestPattern(img);

  for (unsigned int i = 0; i < 4; i++) {
    for (unsigned int j = 0; j < 4; j++) {
      REQUIRE(img.data[i][j] == static_cast<int>(i * 10 + j));
    }
  }

  ResetImage(img);
  REQUIRE(img.data == nullptr);
}

TEST_CASE("CreateImage/ApplyBlur/ResetImage",
          "[CreateImage][ApplyBlur][ResetImage]") {
  Image img = CreateImage(4, "test", 4);

  for (unsigned int i = 0; i < 4; i++) {
    for (unsigned int j = 0; j < 4; j++) {
      SetPixel(img, i, j, static_cast<int>(i + j));
    }
  }

  ApplyBlur(img);

  REQUIRE(img.data[0][0] == 0);
  REQUIRE(img.data[0][1] == 1);
  REQUIRE(img.data[0][2] == 1);
  REQUIRE(img.data[0][3] == 1);

  REQUIRE(img.data[1][0] == 1);
  REQUIRE(img.data[1][1] == 2);
  REQUIRE(img.data[1][2] == 2);
  REQUIRE(img.data[1][3] == 2);

  REQUIRE(img.data[2][0] == 1);
  REQUIRE(img.data[2][1] == 2);
  REQUIRE(img.data[2][2] == 3);
  REQUIRE(img.data[2][3] == 2);

  REQUIRE(img.data[3][0] == 1);
  REQUIRE(img.data[3][1] == 2);
  REQUIRE(img.data[3][2] == 2);
  REQUIRE(img.data[3][3] == 1);

  ResetImage(img);
  REQUIRE(img.data == nullptr);
}

TEST_CASE("CreateImage/ResizeImage/ResetImage",
          "[CreateImage][ResizeImage][ResetImage]") {
  Image img = CreateImage(4, "test", 4);

  for (unsigned int i = 0; i < 4; i++) {
    for (unsigned int j = 0; j < 4; j++) {
      SetPixel(img, i, j, static_cast<int>(i + j));
    }
  }

  const int kNewSize = 5;

  ResizeImage(img, kNewSize, kNewSize);

  for (unsigned int i = 0; i < kNewSize; i++) {
    for (unsigned int j = 0; j < kNewSize; j++) {
      if (i == kNewSize - 1 || j == kNewSize - 1) {
        REQUIRE(GetPixel(img, i, j) == 0);
      } else {
        REQUIRE(GetPixel(img, i, j) == static_cast<int>(i + j));
      }
    }
  }

  ResetImage(img);
  REQUIRE(img.data == nullptr);
}

TEST_CASE("CreateImage/CopyImage/ResetImage",
          "[CreateImage][CopyImage][ResetImage]") {
  Image img = CreateImage(4, "test", 4);

  for (unsigned int i = 0; i < 4; i++) {
    for (unsigned int j = 0; j < 4; j++) {
      SetPixel(img, i, j, static_cast<int>(i + j));
    }
  }

  Image img2 = CopyImage(img);

  REQUIRE(img.data != img2.data);

  for (unsigned int i = 0; i < 4; ++i) {
    REQUIRE(img.data[i] != img2.data[i]);
  }

  FillTestPattern(img);

  for (unsigned int i = 0; i < 4; i++) {
    for (unsigned int j = 0; j < 4; j++) {
      REQUIRE(GetPixel(img, i, j) == static_cast<int>(i * 10 + j));
      REQUIRE(GetPixel(img2, i, j) == static_cast<int>(i + j));
    }
  }

  ResetImage(img);
  REQUIRE(img.data == nullptr);
  ResetImage(img2);
  REQUIRE(img2.data == nullptr);
}

/////////////////////////////////////////////////////////////////////////////////////////////