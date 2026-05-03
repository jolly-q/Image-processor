#pragma once

#include <vector>

struct Pixel {
    double b;
    double g;
    double r;
} __attribute__((packed));

class Bmp;

class Image {
    friend class Bmp;

public:
    size_t GetWidth() const;
    size_t GetHeight() const;
    std::vector<std::vector<Pixel>>& GetArray();
    const std::vector<std::vector<Pixel>>& GetArray() const;
    void SetWidth(size_t width);
    void SetHeight(size_t height);

private:
    std::vector<std::vector<Pixel>> array_pixels_;
    size_t width_;
    size_t height_;
};
