#include "image.h"

size_t Image::GetWidth() const {
    return width_;
}

size_t Image::GetHeight() const {
    return height_;
}

std::vector<std::vector<Pixel>>& Image::GetArray() {
    return array_pixels_;
}

const std::vector<std::vector<Pixel>>& Image::GetArray() const {
    return array_pixels_;
}

void Image::SetHeight(size_t height) {
    height_ = height;
}

void Image::SetWidth(size_t width) {
    width_ = width;
}
