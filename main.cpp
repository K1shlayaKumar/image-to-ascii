#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
  std::ifstream file("photo.ppm", std::ios::binary);
  std::string magic;
  int width = 0, height = 0, maxval = 0;

  file >> magic >> width >> height >> maxval;
  file.get();

  std::vector<uint8_t> data(width * height * 3);

  file.read(reinterpret_cast<char *>(data.data()), data.size());

  char values[] = {' ', '.', '-', ':', '=', '+', '8', 'W', '%', '#', '@'};

  std::vector<uint8_t> luminance(height * width);

  int j = 0;

  for (int i = 0; i < height * width * 3; i += 3) {
    int r = data[i];
    int g = data[i + 1];
    int b = data[i + 2];

    int luminanceValue = 0.299 * r + 0.587 * g + 0.114 * b;

    luminance[j] = luminanceValue;
    j++;
  }

  const int characterWidth = 10;
  const int characterHeight = 20;

  // We can't do one character for every pixel, we need to take a block of
  // pixels for one character. So we will change the dimensions according to the
  // character width and character height of my terminal emulator with my font
  // family and zoom scale. Anyone else running this and not getting desired
  // results, unlucky.
  int blockColumns = width / characterWidth;
  int blockRows = height / characterHeight;

  for (int blockRow = 0; blockRow < blockRows; blockRow++) {
    for (int blockColumn = 0; blockColumn < blockColumns; blockColumn++) {
      int sum = 0;

      for (int dy = 0; dy < characterHeight; dy++) {
        for (int dx = 0; dx < characterWidth; dx++) {
          int x = blockColumn * characterWidth + dx;
          int y = blockRow * characterHeight + dy;
          sum += luminance[y * width + x];
        }
      }

      int average = sum / (characterWidth * characterHeight);
      int index = average * 11 / 256;
      std::cout << values[index];
    }
    std::cout << '\n';
  }
}
