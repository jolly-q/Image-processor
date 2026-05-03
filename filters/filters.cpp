#include "../filters/filters.h"
#include "../exception/exception.h"

#include <algorithm>
#include <cstddef>

namespace {
constexpr double CoefR = 0.299;
constexpr double CoefG = 0.587;
constexpr double CoefB = 0.114;
constexpr double HalfMaxLum = 0.5;
constexpr double Angle60 = 60.0;
constexpr int Mod = 6;
constexpr double FullAngle = 360.0;
constexpr double Step5 = 5;
}  // namespace

void ColorFilter::Apply(Image& image) const {
    auto& pixels = image.GetArray();
    for (size_t i = 0; i < image.GetHeight(); ++i) {
        for (size_t j = 0; j < image.GetWidth(); ++j) {
            ApplyToPixel(pixels[i][j]);
        }
    }
}

void GrayscaleFilter::ApplyToPixel(Pixel& pixel) const {
    double gray = CoefR * pixel.r + CoefG * pixel.g + CoefB * pixel.b;
    pixel.r = gray;
    pixel.g = gray;
    pixel.b = gray;
}

void WhiteAndBlackFilter::ApplyToPixel(Pixel& pixel) const {
    double gray = CoefR * pixel.r + CoefG * pixel.g + CoefB * pixel.b;
    if (gray >= HalfMaxLum) {
        gray = 1;
    } else {
        gray = 0;
    }
    pixel.r = gray;
    pixel.g = gray;
    pixel.b = gray;
}

void NegativeFilter::ApplyToPixel(Pixel& pixel) const {
    pixel.r = 1 - pixel.r;
    pixel.g = 1 - pixel.g;
    pixel.b = 1 - pixel.b;
}

void CropFilter::Apply(Image& image) const {
    auto& matrix = image.GetArray();
    if (height_ <= 0 || width_ <= 0) {
        throw InvalidArgException("Некорректные(неположительные) длина или ширина изображения.\n");
    }
    size_t new_height = std::min(height_, image.GetHeight());
    size_t new_width = std::min(width_, image.GetWidth());

    matrix.resize(new_height);
    image.SetHeight(new_height);
    for (size_t i = 0; i < image.GetHeight(); ++i) {
        matrix[i].resize(new_width);
    }
    image.SetWidth(new_width);
}

void ExposureFilter::ApplyToPixel(Pixel& pixel) const {
    pixel.r = std::clamp(pixel.r * ex_value_, 0.0, 1.0);
    pixel.g = std::clamp(pixel.g * ex_value_, 0.0, 1.0);
    pixel.b = std::clamp(pixel.b * ex_value_, 0.0, 1.0);
}

void HueAdjustFilter::ApplyToPixel(Pixel& pixel) const {
    double c_max = std::max({pixel.r, pixel.g, pixel.b});
    double c_min = std::min({pixel.r, pixel.g, pixel.b});
    double delta = c_max - c_min;
    double h = 0.0;
    double s = 0.0;
    double v = 0.0;
    if (delta == 0) {
        h = 0;
    } else if (c_max == pixel.r) {
        double right = (pixel.g - pixel.b) / delta;
        h = Angle60 * std::fmod(right, Mod);
    } else if (c_max == pixel.g) {
        h = ((pixel.b - pixel.r) / delta + 2) * Angle60;
    } else {
        h = Angle60 * ((pixel.r - pixel.g) / delta + 4);
    }

    if (c_max == 0) {
        s = 0;
    } else {
        s = delta / c_max;
    }
    v = c_max;

    double angle_degrees = angle_ * (FullAngle / 2 / std::acos(-1.0));
    h += angle_degrees;

    h = std::fmod(h, FullAngle);
    if (h < 0) {
        h += FullAngle;
    }

    double c = v * s;
    double x = c * (1 - std::abs(std::fmod(h / Angle60, 2) - 1));
    double m = v - c;

    if (h < Angle60) {
        pixel = {0, x, c};
    } else if (h < Angle60 * 2) {
        pixel = {0, c, x};
    } else if (h < Angle60 * 3) {
        pixel = {x, c, 0};
    } else if (h < Angle60 * 4) {
        pixel = {c, x, 0};
    } else if (h < Angle60 * Step5) {
        pixel = {c, 0, x};
    } else {
        pixel = {x, 0, c};
    }

    pixel.r += m;
    pixel.g += m;
    pixel.b += m;
}

void BrightnessFilter::ApplyToPixel(Pixel& pixel) const {
    pixel.b = std::clamp(pixel.b + brightness_value_, 0.0, 1.0);
    pixel.g = std::clamp(pixel.g + brightness_value_, 0.0, 1.0);
    pixel.r = std::clamp(pixel.r + brightness_value_, 0.0, 1.0);
}