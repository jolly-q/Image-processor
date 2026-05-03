#pragma once

#include "image.h"

#include <sys/types.h>
#include <string>
#include <cstdint>

class Bmp {
private:
    static constexpr uint16_t IdFieldDefault = 0x4D42;
    static constexpr uint32_t PixelsOffsetDefault = 54;
    struct BmpFileHeader {
        uint16_t id_field = IdFieldDefault;
        uint32_t size_of_bmp = 0;
        uint16_t app_spec_1 = 0;
        uint16_t app_spec_2 = 0;
        uint32_t pixels_offset = PixelsOffsetDefault;
    } __attribute__((packed));

    static constexpr uint32_t NumberOfBitsDefault = 40;
    static constexpr uint16_t BitsNumDefault = 24;
    struct BmpInfoHeader {
        uint32_t number_of_bits = NumberOfBitsDefault;
        uint32_t width = 0;
        uint32_t height = 0;
        uint16_t color_num = 1;
        uint16_t bits_num = BitsNumDefault;
        uint32_t bi_rgb_compress = 0;
        uint32_t bit_map_size = 0;
        uint32_t print_res_x = 0;
        uint32_t print_res_y = 0;
        uint32_t num_colors_in_pallete = 0;
        uint32_t important_colors_num = 0;
    } __attribute__((packed));

public:
    static Image Load(const std::string& path_to_file);
    static void Save(Image& image, const std::string& path_to_out_file);
    static void Check(Image& image, BmpFileHeader header, BmpInfoHeader info);
};
