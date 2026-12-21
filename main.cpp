#include <array>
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

  std::cout << static_cast<int>(data[19]) << std::endl;

  char values[] = {
      '.',
      ',',
  };
}
