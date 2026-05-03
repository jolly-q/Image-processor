#pragma once
#include <vector>
#include "filters.h"
#include "../i_o/image.h"

class LinearFilter : public BasicFilter {
public:
    void Apply(Image& image) const override;
    Pixel ClampedPixels(const Image& image, int i, int j) const;
    virtual const std::vector<std::vector<double>>& GetMatrixForFilter() const = 0;
};

class SharpeningFliter : public LinearFilter {
public:
    const std::vector<std::vector<double>>& GetMatrixForFilter() const override;

private:
    const std::vector<std::vector<double>> matrix_ = {{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}};
};

class EdgeFilter : public LinearFilter {
public:
    explicit EdgeFilter(double treshold) : treshold_(treshold){};
    void Apply(Image& image) const override;
    const std::vector<std::vector<double>>& GetMatrixForFilter() const override;

private:
    double treshold_;
    const std::vector<std::vector<double>> matrix_ = {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}};
};

class GaussianFilter : public LinearFilter {
public:
    explicit GaussianFilter(double sigma);
    void Apply(Image& image) const override;
    void ApplyToRows(Image& image) const;
    void ApplyToCollumns(Image& image) const;
    const std::vector<std::vector<double>>& GetMatrixForFilter() const override;

private:
    double sigma_;
    std::vector<double> matrix_;
    std::vector<std::vector<double>> nothing_;
};
