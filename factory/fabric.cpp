#include "fabric.h"
#include "../exception/exception.h"
#include "../filters/filters.h"
#include "../filters/linear_filters.h"
#include "parser/parser.h"

#include <cstdint>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

namespace {

double ParseDoubleOrThrow(const std::string& value, const std::string& error_message) {
    try {
        size_t pos = 0;
        double result = std::stod(value, &pos);
        if (pos != value.size()) {
            throw std::invalid_argument("Неполный разбор аргумента");
        }
        return result;
    } catch (const std::invalid_argument&) {
        throw InvalidArgException(error_message);
    } catch (const std::out_of_range&) {
        throw InvalidArgException(error_message);
    }
}

size_t ParsePositiveSizeOrThrow(const std::string& value, const std::string& error_message) {
    try {
        size_t pos = 0;
        int64_t parsed = std::stoll(value, &pos);
        if (pos != value.size() || parsed <= 0 || static_cast<uint64_t>(parsed) > std::numeric_limits<size_t>::max()) {
            throw std::invalid_argument("invalid size");
        }
        return static_cast<size_t>(parsed);
    } catch (const std::invalid_argument&) {
        throw InvalidArgException(error_message);
    } catch (const std::out_of_range&) {
        throw InvalidArgException(error_message);
    }
}

std::string BuildFiltersHelp() {
    return "Поддерживаемые фильтры:\n"
           "  -neg\n"
           "      Инверсия цветов. Параметры не нужны.\n"
           "  -gs\n"
           "      Оттенки серого. Параметры не нужны.\n"
           "  -sharp\n"
           "      Повышение резкости. Параметры не нужны.\n"
           "  -crop width height\n"
           "      Обрезка до размера width x height (положительные целые).\n"
           "  -edge threshold\n"
           "      Поиск границ, threshold - число.\n"
           "  -blur sigma\n"
           "      Гауссово размытие, sigma > 0.\n"
           "  -exp value\n"
           "      Экспозиция, value - число.\n"
           "  -hue angle\n"
           "      Сдвиг оттенка, angle - число (в градусах).\n"
           "Пример:\n"
           "  image_processor input.bmp output.bmp -crop 800 600 -gs -sharp\n";
}

}  // namespace

void CreateFilterFactory::CreateNegative(const std::vector<std::string>& pars,
                                         std::vector<std::unique_ptr<BasicFilter>>& res) {
    if (!pars.empty()) {
        throw InvalidArgException("Negative не принимает параметров.");
    }
    res.push_back(std::make_unique<NegativeFilter>());
}

void CreateFilterFactory::CreateGrayscale(const std::vector<std::string>& pars,
                                          std::vector<std::unique_ptr<BasicFilter>>& res) {
    if (!pars.empty()) {
        throw InvalidArgException("Grayscale не принимает аргументы.");
    }
    res.push_back(std::make_unique<GrayscaleFilter>());
}

void CreateFilterFactory::CreateCrop(const std::vector<std::string>& pars,
                                     std::vector<std::unique_ptr<BasicFilter>>& res) {
    if (pars.size() != 2) {
        throw InvalidArgException("Фильтру Crop необходимы 2 параметра (width, height).\n");
    }
    size_t width =
        ParsePositiveSizeOrThrow(pars[0], "Фильтру Crop нужны положительные целые параметры width и height.\n");
    size_t height =
        ParsePositiveSizeOrThrow(pars[1], "Фильтру Crop нужны положительные целые параметры width и height.\n");
    res.push_back(std::make_unique<CropFilter>(width, height));
}

void CreateFilterFactory::CreateExposure(const std::vector<std::string>& pars,
                                         std::vector<std::unique_ptr<BasicFilter>>& res) {
    if (pars.empty() || pars.size() > 1) {
        throw InvalidArgException("Фильтру Exposure необходим 1 параметр (Exposure Value).\n");
    }
    double ep_val = ParseDoubleOrThrow(pars[0], "Фильтру Exposure необходим числовой параметр Exposure Value.\n");
    res.push_back(std::make_unique<ExposureFilter>(ep_val));
}

void CreateFilterFactory::CreateHue(const std::vector<std::string>& pars,
                                    std::vector<std::unique_ptr<BasicFilter>>& res) {
    if (pars.empty() || pars.size() > 1) {
        throw InvalidArgException("Фильтру Hue Adjust необходим 1 параметр (angle).\n");
    }
    double angle = ParseDoubleOrThrow(pars[0], "Фильтру Hue Adjust необходим числовой параметр Angle.\n");
    res.push_back(std::make_unique<HueAdjustFilter>(angle));
}

void CreateFilterFactory::CreateGauss(const std::vector<std::string>& pars,
                                      std::vector<std::unique_ptr<BasicFilter>>& res) {
    if (pars.empty() || pars.size() > 1) {
        throw InvalidArgException("Фильтру Gaussian необходим 1 параметр (sigma).\n");
    }
    double sigma = ParseDoubleOrThrow(pars[0], "Фильтру Gaussian необходим числовой параметр sigma.\n");
    res.push_back(std::make_unique<GaussianFilter>(sigma));
}

void CreateFilterFactory::CreateEdge(const std::vector<std::string>& pars,
                                     std::vector<std::unique_ptr<BasicFilter>>& res) {
    if (pars.empty() || pars.size() > 1) {
        throw InvalidArgException("Фильтру Edge необходим 1 параметр (treshold).\n");
    }
    double treshold = ParseDoubleOrThrow(pars[0], "Фильтру Edge необходим числовой параметр threshold.\n");
    res.push_back(std::make_unique<EdgeFilter>(treshold));
}

void CreateFilterFactory::CreateSharpening(const std::vector<std::string>& pars,
                                           std::vector<std::unique_ptr<BasicFilter>>& res) {
    if (!pars.empty()) {
        throw InvalidArgException("Фильтру Sharpening не требуются параметрыю.\n");
    }
    res.push_back(std::make_unique<SharpeningFliter>());
}

void CreateFilterFactory::CreateBrightness(const std::vector<std::string>& pars,
                                           std::vector<std::unique_ptr<BasicFilter>>& res) {
    if (pars.empty() || pars.size() > 1) {
        throw InvalidArgException("Фильтру Brightness необходим 1 параметр (brightness_value).");
    }

    double brightness_value =
        ParseDoubleOrThrow(pars[0], "Фильтру Brightness необходим числовой параметр brightness_value.");
    res.push_back(std::make_unique<BrightnessFilter>(brightness_value));
}

const std::unordered_map<std::string, CreateFilterFactory::Creator> CreateFilterFactory::MAP_WITH_FUNC = {
    {"neg", &CreateFilterFactory::CreateNegative},     {"gs", &CreateFilterFactory::CreateGrayscale},
    {"crop", &CreateFilterFactory::CreateCrop},        {"exp", &CreateFilterFactory::CreateExposure},
    {"hue", &CreateFilterFactory::CreateHue},          {"blur", &CreateFilterFactory::CreateGauss},
    {"edge", &CreateFilterFactory::CreateEdge},        {"sharp", &CreateFilterFactory::CreateSharpening},
    {"bright", &CreateFilterFactory::CreateBrightness}};

std::vector<std::unique_ptr<BasicFilter>> CreateFilterFactory::Processing(
    const std::vector<FiltersAndPar>& filters_name) {
    std::vector<std::unique_ptr<BasicFilter>> res;
    for (const auto& [name, par] : filters_name) {
        auto it = MAP_WITH_FUNC.find(name);
        if (it == MAP_WITH_FUNC.end()) {
            throw ParserException("Неизвестный фильтр: -" + name + "\n" + BuildFiltersHelp());
        }
        it->second(par, res);
    }
    return res;
}
