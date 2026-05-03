#include "parser.h"
#include "../exception/exception.h"

#include <cctype>

std::vector<FiltersAndPar> Parser::Parse(int argc, char* argv[]) {
    if (argc < 3) {
        throw ParserException("Недостаточно аргументов (< 3)\n");
    }
    std::vector<FiltersAndPar> filters;
    in_path_ = argv[1];
    out_path_ = argv[2];
    std::string cur_filter;
    for (int i = 3; i < argc; ++i) {
        std::string cur_arg = argv[i];

        if (cur_arg.size() > 1 && cur_arg[0] == '-' && std::isalpha(static_cast<unsigned char>(cur_arg[1]))) {
            FiltersAndPar cur_filter;
            cur_filter.name = cur_arg.substr(1);
            filters.push_back(cur_filter);
        } else {
            if (!filters.empty()) {
                filters.back().par.push_back(cur_arg);
            } else {
                throw ParserException("Есть параметр, но нет фильтра.\n");
            }
        }
    }
    return filters;
}

std::string Parser::GetInPath() const {
    return in_path_;
}

std::string Parser::GetOutPath() const {
    return out_path_;
}
