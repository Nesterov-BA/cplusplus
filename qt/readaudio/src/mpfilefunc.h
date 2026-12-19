#ifndef MPFILEFUNC_H_
#define MPFILEFUNC_H_

#include <cstdint>
#include <stdexcept>
#include <vector>

using byte_vec = std::vector<char>;

uint32_t tag_size(const byte_vec &bytes);
void metadata(const byte_vec &bytes);

void print_version(const byte_vec &bytes);

void print_audio_header(const byte_vec &bytes);

uint32_t frame_size(uint32_t frame);

class BitReader {
  public:
    explicit BitReader(const byte_vec &bytes, size_t offset = 0)
        : bytes_(bytes), position_(offset * 8) {}

    uint32_t Read(size_t count) {
        if (count > 32) {
            throw std::invalid_argument("Too many bits");
        }

        uint32_t result = 0;

        for (size_t i = 0; i < count; ++i) {
            size_t byte_idx = position_ / 8;
            size_t bit_idx = 7 - position_ % 8;

            uint8_t byte = bytes_.at(byte_idx);
            uint32_t bit = (byte >> bit_idx) & 1;

            result = (result << 1) | bit;
            ++position_;
        }

        return result;
    }

  private:
    const byte_vec &bytes_;
    size_t position_;
};
#endif // MPFILEFUNC_H_
