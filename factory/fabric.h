#pragma once

#include "../parser/parser.h"
#include "../filters/filters.h"

#include <memory>
#include <unordered_map>
#include <vector>

class CreateFilterFactory {
    using Creator = void (*)(const std::vector<std::string>&, std::vector<std::unique_ptr<BasicFilter>>&);

public:
    static std::unique_ptr<BasicFilter> CreateFilter();
    static std::vector<std::unique_ptr<BasicFilter>> Processing(const std::vector<FiltersAndPar>& filters_name);
    static void CreateNegative(const std::vector<std::string>& pars, std::vector<std::unique_ptr<BasicFilter>>& res);
    static void CreateGrayscale(const std::vector<std::string>& pars, std::vector<std::unique_ptr<BasicFilter>>& res);
    static void CreateWhiteAndBlack(const std::vector<std::string>& pars,
                                    std::vector<std::unique_ptr<BasicFilter>>& res);
    static void CreateCrop(const std::vector<std::string>& pars, std::vector<std::unique_ptr<BasicFilter>>& res);
    static void CreateExposure(const std::vector<std::string>& pars, std::vector<std::unique_ptr<BasicFilter>>& res);
    static void CreateHue(const std::vector<std::string>& pars, std::vector<std::unique_ptr<BasicFilter>>& res);
    static void CreateSharpening(const std::vector<std::string>& pars, std::vector<std::unique_ptr<BasicFilter>>& res);
    static void CreateGauss(const std::vector<std::string>& pars, std::vector<std::unique_ptr<BasicFilter>>& res);
    static void CreateEdge(const std::vector<std::string>& pars, std::vector<std::unique_ptr<BasicFilter>>& res);
    static void CreateBrightness(const std::vector<std::string>& pars, std::vector<std::unique_ptr<BasicFilter>>& res);
    static const std::unordered_map<std::string, Creator> MAP_WITH_FUNC;
};
