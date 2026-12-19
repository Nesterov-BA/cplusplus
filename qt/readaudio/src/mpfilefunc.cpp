#include "mpfilefunc.h"
#include <cstdint>
#include <iostream>
#include <string>

uint32_t read_synchsafe(const byte_vec &bytes, size_t offset) {
    return (uint32_t(bytes[offset] & 0x7F) << 21) |
           (uint32_t(bytes[offset + 1] & 0x7F) << 14) |
           (uint32_t(bytes[offset + 2] & 0x7F) << 7) |
           uint32_t(bytes[offset + 3] & 0x7F);
}

uint32_t read_uint32(const byte_vec &bytes, size_t offset) {
    return (uint32_t(uint8_t(bytes[offset])) << 24) |
           (uint32_t(uint8_t(bytes[offset + 1])) << 16) |
           (uint32_t(uint8_t(bytes[offset + 2])) << 8) |
           uint32_t(uint8_t(bytes[offset + 3]));
}

uint32_t tag_size(const byte_vec &bytes) { return read_synchsafe(bytes, 6); }

void print_version(const byte_vec &bytes) {
    std::string ver(bytes.begin(), bytes.begin() + 3);
    std::cout << ver << '.' << static_cast<unsigned int>(uint8_t(bytes[3]))
              << '.' << static_cast<unsigned int>(uint8_t(bytes[4]))
              << std::endl;
}
void metadata(const byte_vec &bytes) {
    if (bytes.size() < 10) {
        return;
    }

    size_t offset = 10;
    size_t end = 10 + tag_size(bytes);

    if (end > bytes.size()) {
        return;
    }

    while (offset + 10 <= end) {
        if (bytes[offset] == '\0') {
            break;
        }

        std::string id(bytes.begin() + offset, bytes.begin() + offset + 4);

        uint32_t frame_size = read_synchsafe(bytes, offset + 4);

        if (frame_size > end - offset - 10) {
            break;
        }

        std::string data(bytes.begin() + offset + 10,
                         bytes.begin() + offset + 10 + frame_size);

        std::cout << id << ": " << data << '\n';

        offset += 10 + frame_size;
    }
}

void print_audio_header(const byte_vec &bytes) {
    size_t offset = 10 + tag_size(bytes);

    if (offset > bytes.size() || bytes.size() - offset < 4) {
        return;
    }

    uint32_t frame = read_uint32(bytes, offset);

    std::cout << "Sync: " << ((frame >> 21) & 0x7FF) << '\n'
              << "MPEG version: " << ((frame >> 19) & 0x03) << '\n'
              << "Layer: " << ((frame >> 17) & 0x03) << '\n'
              << "Protection: " << ((frame >> 16) & 0x01) << '\n'
              << "Bitrate index: " << ((frame >> 12) & 0x0F) << '\n'
              << "Sample rate: " << ((frame >> 10) & 0x03) << '\n'
              << "Padding: " << ((frame >> 9) & 0x01) << '\n'
              << "Private: " << ((frame >> 8) & 0x01) << '\n'
              << "Channel mode: " << ((frame >> 6) & 0x03) << '\n'
              << "Mode extension: " << ((frame >> 4) & 0x03) << '\n'
              << "Copyright: " << ((frame >> 3) & 0x01) << '\n'
              << "Original: " << ((frame >> 2) & 0x01) << '\n'
              << "Emphasis: " << (frame & 0x03) << '\n'
              << "Frame size: " << frame_size(frame) << '\n';
}
uint32_t frame_size(uint32_t frame) {
    constexpr uint32_t bitrates_mpeg1[] = {
        0, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 0};

    constexpr uint32_t bitrates_mpeg2[] = {0,  8,  16, 24,  32,  40,  48,  56,
                                           64, 80, 96, 112, 128, 144, 160, 0};

    constexpr uint32_t sample_rates[] = {44100, 48000, 32000};

    uint32_t version = (frame >> 19) & 0x03;
    uint32_t layer = (frame >> 17) & 0x03;
    uint32_t bitrate_idx = (frame >> 12) & 0x0F;
    uint32_t rate_idx = (frame >> 10) & 0x03;
    uint32_t padding = (frame >> 9) & 0x01;

    // Проверка корректности заголовка.
    if ((frame >> 21) != 0x7FF || version == 1 || layer != 1 ||
        bitrate_idx == 0 || bitrate_idx == 15 || rate_idx == 3) {
        return 0;
    }

    uint32_t bitrate = version == 3 ? bitrates_mpeg1[bitrate_idx]
                                    : bitrates_mpeg2[bitrate_idx];

    uint32_t sample_rate = sample_rates[rate_idx];

    if (version == 2) {
        sample_rate /= 2;
    } else if (version == 0) {
        sample_rate /= 4;
    }

    uint32_t coefficient = version == 3 ? 144 : 72;

    return coefficient * bitrate * 1000 / sample_rate + padding;
}
