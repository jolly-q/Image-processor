#include "app.h"
#include "../factory/fabric.h"
#include "../parser/parser.h"
#include "../i_o/bmp_io.h"
#include "../filters/filters.h"

#include <memory>

void RunApp(int argc, char** argv) {
    Parser parser;
    std::vector<FiltersAndPar> filters = parser.Parse(argc, argv);
    Image image = Bmp::Load(parser.GetInPath());
    std::vector<std::unique_ptr<BasicFilter>> all_filters = CreateFilterFactory::Processing(filters);
    for (const auto& cur_filter : all_filters) {
        cur_filter->Apply(image);
    }
    Bmp::Save(image, parser.GetOutPath());
}
