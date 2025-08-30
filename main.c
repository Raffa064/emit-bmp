#include <stdint.h>
#include <unistd.h>

#define HEADER_LENGTH 14
#define INFO_HEADER_LENGTH 40

// Litte endian 32bit integer
void lb32(uint32_t num) {
  unsigned char buf[4];

  buf[0] = (num >> 0) & 0xFF;
  buf[1] = (num >> 8) & 0xFF;
  buf[2] = (num >> 16) & 0xFF;
  buf[3] = (num >> 24) & 0xFF;

  write(1, buf, 4);
}

// Litte endian 16bit integer
void lb16(uint16_t num) {
  unsigned char buf[2];

  buf[0] = (num >> 0) & 0xFF;
  buf[1] = (num >> 8) & 0xFF;

  write(1, buf, 2);
}

void rgb(uint8_t r, uint8_t g, uint8_t b) {
  char buf[3];

  buf[0] = b;
  buf[1] = g;
  buf[2] = r;

  write(1, buf, 3);
}

void writepad(int count) {
  char zero = 0;
  for (int i = 0; i < count; i++)
    write(1, &zero, 1);
}

int main() {
  uint32_t width = 360;
  uint32_t height = 480;
  uint32_t data_offset = HEADER_LENGTH + INFO_HEADER_LENGTH;
  uint16_t bits_per_px = 24; // 24 = rgb888
  uint16_t bytes_per_px = bits_per_px / 8;

  uint32_t row_size = bytes_per_px * width;
  uint32_t pad = 0;

  while (row_size % 4 != 0) {
    row_size++;
    pad++;
  }

  uint32_t data_size = row_size * height;
  uint32_t file_size = data_offset + data_size;

  // Signature BM
  write(1, "BM", 2);

  // File size
  lb32(file_size);

  // reserved
  lb32(0);

  // Data offset
  lb32(data_offset);

  // [INFO HEADER]

  // Info header size is used to chose which version of bmp is being used
  lb32(INFO_HEADER_LENGTH);

  // Image size in pixels
  lb32(width);
  lb32(height);

  // Num. Planes (constant =1)
  lb16(1);

  // Bit count
  lb16(bits_per_px);

  // Set all unused options to zero: Compression, Resolution, and Palette
  // related options
  writepad(6 * 4);

  int n = 10;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      int u = x * n;
      int v = (height - y) * n;

      rgb((u * 255) / width, (v * 255) / height, 0);
    }

    writepad(pad);
  }
}
