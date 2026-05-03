#pragma once

#include <string>
#include <vector>

struct FiltersAndPar {
    std::string name;
    std::vector<std::string> par;
};

class Parser {
public:
    std::vector<FiltersAndPar> Parse(int argc, char* argv[]);
    std::string GetInPath() const;
    std::string GetOutPath() const;

private:
    std::string in_path_;
    std::string out_path_;
};
