#include "bmp_io.h"
#include "../exception/exception.h"
#include "image.h"

#include <cstdint>
#include <ios>
#include <fstream>
#include <cmath>

namespace {
constexpr double MaxBits = 255.0;
constexpr uint32_t ReferenceId = 0x4D42;
constexpr uint16_t ReferenceNumOfBits = 24;
}  // namespace

void Bmp::Check(Image& image, BmpFileHeader header, BmpInfoHeader info) {
    if (header.id_field != ReferenceId) {
        throw FormatException("Файл не является BMP (неверная сигнатура).\n");
    }
    if (info.bits_num != ReferenceNumOfBits) {
        throw FormatException("Программа поддерживает только 24-битные BMP файлы.\n");
    }
    if (info.bi_rgb_compress != 0) {
        throw FormatException("Сжатые BMP файлы не поддерживаются.\n");
    }
    image.width_ = static_cast<size_t>(info.width);
    image.height_ = static_cast<size_t>(info.height);
    if (image.width_ == 0 || image.height_ == 0) {
        throw FormatException("Некорректные или слишком большие размеры изображения.\n");
    }
}

Image Bmp::Load(const std::string& path_to_file) {
    std::ifstream file(path_to_file, std::ios::binary);
    if (!file.is_open()) {
        throw InOutException("Не получилось открыть файл.\n");
    }
    Image image;
    BmpFileHeader header;
    BmpInfoHeader info;
    file.read(reinterpret_cast<char*>(&header), sizeof(header));
    file.read(reinterpret_cast<char*>(&info), sizeof(info));
    Check(image, header, info);
    image.array_pixels_.assign(image.height_, std::vector<Pixel>(image.width_));

    file.seekg(header.pixels_offset, std::ios::beg);
    std::streamsize padding = (4 - (static_cast<std::streamsize>(image.width_) * 3) % 4) % 4;

    for (int i = static_cast<int>(image.height_) - 1; i >= 0; --i) {
        for (size_t j = 0; j < image.width_; ++j) {
            uint8_t b = 0;
            uint8_t g = 0;
            uint8_t r = 0;

            file.read(reinterpret_cast<char*>(&b), 1);
            file.read(reinterpret_cast<char*>(&g), 1);
            file.read(reinterpret_cast<char*>(&r), 1);

            image.array_pixels_[i][j].b = b / MaxBits;
            image.array_pixels_[i][j].g = g / MaxBits;
            image.array_pixels_[i][j].r = r / MaxBits;
        }
        file.ignore(padding);
    }
    file.close();
    if (file.fail()) {
        throw InOutException("Ошибка чтения пикселей: файл неожиданно закончился.\n");
    }
    return image;
}

void Bmp::Save(Image& image, const std::string& path_to_out_file) {
    std::ofstream file(path_to_out_file, std::ios::binary);
    if (!file.is_open()) {
        throw InOutException("Не удалось открыть файл для записи.\n");
    }
    std::streamsize padding = (4 - (static_cast<std::streamsize>(image.GetWidth()) * 3) % 4) % 4;

    BmpFileHeader header;
    BmpInfoHeader info;

    uint32_t row_size = static_cast<uint32_t>(padding) + 3 * static_cast<uint32_t>(image.GetWidth());
    header.size_of_bmp = header.pixels_offset + row_size * static_cast<uint32_t>(image.GetHeight());
    info.width = static_cast<uint32_t>(image.GetWidth());
    info.height = static_cast<uint32_t>(image.GetHeight());

    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    file.write(reinterpret_cast<const char*>(&info), sizeof(info));

    const uint8_t zero_byte = 0;
    auto& array = image.GetArray();

    auto to_byte = [](double value) -> uint8_t { return static_cast<uint8_t>(std::round(value * MaxBits)); };
    for (int i = static_cast<int>(image.GetHeight()) - 1; i >= 0; --i) {
        for (size_t j = 0; j < image.GetWidth(); ++j) {
            const Pixel& pixel = array[i][j];
            uint8_t b = to_byte(pixel.b);
            uint8_t g = to_byte(pixel.g);
            uint8_t r = to_byte(pixel.r);
            file.write(reinterpret_cast<const char*>(&b), 1);
            file.write(reinterpret_cast<const char*>(&g), 1);
            file.write(reinterpret_cast<const char*>(&r), 1);
        }
        for (int k = 0; k < padding; ++k) {
            file.write(reinterpret_cast<const char*>(&zero_byte), 1);
        }
    }
    file.close();
    if (file.fail()) {
        throw InOutException("Не удалось сохранить файл.\n");
    }
}
