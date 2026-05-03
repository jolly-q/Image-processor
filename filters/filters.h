#pragma once

#include <cmath>
#include "../i_o/image.h"

class BasicFilter {
public:
    virtual ~BasicFilter() = default;
    virtual void Apply(Image& image) const = 0;
};

class ColorFilter : public BasicFilter {
public:
    void Apply(Image& image) const override;

protected:
    virtual void ApplyToPixel(Pixel& pixel) const = 0;
};

class GrayscaleFilter : public ColorFilter {
public:
    void ApplyToPixel(Pixel& pixel) const override;
};

class WhiteAndBlackFilter : public ColorFilter {
public:
    void ApplyToPixel(Pixel& pixel) const override;
};

class NegativeFilter : public ColorFilter {
public:
    void ApplyToPixel(Pixel& pixel) const override;
};

class CropFilter : public BasicFilter {
public:
    CropFilter(size_t width, size_t height) : height_(height), width_(width){};
    void Apply(Image& image) const override;

private:
    size_t height_;
    size_t width_;
};

class ExposureFilter : public ColorFilter {
public:
    explicit ExposureFilter(double ex_value) : ex_value_(std::pow(2, ex_value)){};
    void ApplyToPixel(Pixel& pixel) const override;

private:
    double ex_value_;
};

class HueAdjustFilter : public ColorFilter {
public:
    explicit HueAdjustFilter(double angle) : angle_(angle){};
    void ApplyToPixel(Pixel& pixel) const override;

private:
    double angle_;
};

class BrightnessFilter : public ColorFilter {
public:
    explicit BrightnessFilter(double brightness_value) : brightness_value_(brightness_value){};
    void ApplyToPixel(Pixel& pixel) const override;

private:
    double brightness_value_;
};