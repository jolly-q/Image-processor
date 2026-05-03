#include "linear_filters.h"
#include "../exception/exception.h"
#include "../filters/filters.h"
#include "../i_o/image.h"

#include <sys/types.h>
#include <algorithm>
#include <cmath>
#include <vector>

Pixel LinearFilter::ClampedPixels(const Image& image, int i, int j) const {
    i = std::clamp(i, 0, static_cast<int>(image.GetHeight()) - 1);
    j = std::clamp(j, 0, static_cast<int>(image.GetWidth()) - 1);
    return image.GetArray()[i][j];
}

void LinearFilter::Apply(Image& image) const {
    Image original_source = image;
    const std::vector<std::vector<double>>& matrix = GetMatrixForFilter();
    int offset_y = static_cast<int>(matrix.size()) / 2;
    int offset_x = static_cast<int>(matrix[0].size()) / 2;
    for (int i = 0; i < static_cast<int>(image.GetHeight()); ++i) {
        for (int j = 0; j < static_cast<int>(image.GetWidth()); ++j) {
            double new_r = 0;
            double new_g = 0;
            double new_b = 0;
            for (int k = -offset_y; k < offset_y + 1; ++k) {
                for (int t = -offset_x; t < offset_x + 1; ++t) {
                    const Pixel cur_pixel = ClampedPixels(original_source, i + k, j + t);
                    const double coeff = matrix[k + offset_y][t + offset_x];
                    new_r += cur_pixel.r * coeff;
                    new_g += cur_pixel.g * coeff;
                    new_b += cur_pixel.b * coeff;
                }
            }
            new_r = std::clamp(new_r, 0.0, 1.0);
            new_g = std::clamp(new_g, 0.0, 1.0);
            new_b = std::clamp(new_b, 0.0, 1.0);
            image.GetArray()[i][j] = {new_b, new_g, new_r};
        }
    }
}

void EdgeFilter::Apply(Image& image) const {
    GrayscaleFilter gs_filter;
    gs_filter.Apply(image);
    LinearFilter::Apply(image);
    auto& matrix = image.GetArray();
    for (size_t i = 0; i < image.GetHeight(); ++i) {
        for (size_t j = 0; j < image.GetWidth(); ++j) {
            Pixel& cur_pixel = matrix[i][j];
            if (cur_pixel.r > treshold_) {
                cur_pixel.r = 1.0;
                cur_pixel.g = 1.0;
                cur_pixel.b = 1.0;
            } else {
                cur_pixel.r = 0.0;
                cur_pixel.g = 0.0;
                cur_pixel.b = 0.0;
            }
        }
    }
}

GaussianFilter::GaussianFilter(double sigma) : sigma_(sigma) {
    if (sigma <= 0) {
        throw InvalidArgException("Неположительный параметр sigma.\n");
    }
    int radius = ceil(3 * sigma_);
    matrix_.assign(2 * radius + 1, 0.0);
    double sum = 0;
    double znam = 2 * std::acos(-1.0) * sigma_ * sigma_;
    for (int off_x = -radius; off_x < radius + 1; ++off_x) {
        int i = off_x + radius;
        double exp_val = -(static_cast<double>(off_x * off_x) / (2 * sigma_ * sigma_));
        matrix_[i] = std::exp(exp_val) / znam;
        sum += matrix_[i];
    }

    for (int i = 0; i < 2 * radius + 1; ++i) {
        matrix_[i] /= sum;
    }
}
void GaussianFilter::Apply(Image& image) const {
    Image temp_image = image;
    int offset_y = static_cast<int>(matrix_.size()) / 2;
    for (int i = 0; i < static_cast<int>(image.GetHeight()); ++i) {
        for (int j = 0; j < static_cast<int>(image.GetWidth()); ++j) {
            double new_r = 0;
            double new_g = 0;
            double new_b = 0;
            for (int k = -offset_y; k < offset_y + 1; ++k) {
                const Pixel cur_pixel = ClampedPixels(temp_image, i + k, j);
                double coeff = matrix_[k + offset_y];
                new_r += cur_pixel.r * coeff;
                new_g += cur_pixel.g * coeff;
                new_b += cur_pixel.b * coeff;
            }
            new_r = std::clamp(new_r, 0.0, 1.0);
            new_g = std::clamp(new_g, 0.0, 1.0);
            new_b = std::clamp(new_b, 0.0, 1.0);
            image.GetArray()[i][j] = {new_b, new_g, new_r};
        }
    }
    temp_image = image;
    int offset_x = static_cast<int>(matrix_.size() / 2);
    for (int i = 0; i < static_cast<int>(image.GetHeight()); ++i) {
        for (int j = 0; j < static_cast<int>(image.GetWidth()); ++j) {
            double new_r = 0;
            double new_g = 0;
            double new_b = 0;
            for (int k = -offset_x; k < offset_x + 1; ++k) {
                const Pixel cur_pixel = ClampedPixels(temp_image, i, j + k);
                double coeff = matrix_[k + offset_x];
                new_r += cur_pixel.r * coeff;
                new_g += cur_pixel.g * coeff;
                new_b += cur_pixel.b * coeff;
            }
            new_r = std::clamp(new_r, 0.0, 1.0);
            new_g = std::clamp(new_g, 0.0, 1.0);
            new_b = std::clamp(new_b, 0.0, 1.0);
            image.GetArray()[i][j] = {new_b, new_g, new_r};
        }
    }
}
const std::vector<std::vector<double>>& SharpeningFliter::GetMatrixForFilter() const {
    return matrix_;
}

const std::vector<std::vector<double>>& EdgeFilter::GetMatrixForFilter() const {
    return matrix_;
}

const std::vector<std::vector<double>>& GaussianFilter::GetMatrixForFilter() const {
    return nothing_;
}
