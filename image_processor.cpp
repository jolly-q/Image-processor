#include <iostream>
#include "app/app.h"
#include "../exception/exception.h"

int main(int argc, char** argv) {
    try {
        RunApp(argc, argv);
    } catch (const ImageProcessorException& e) {
        std::cerr << "Программа завершилась с ошибкой:\n" << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Критическая ошибка:\n" << e.what() << "\n";
        return 1;
    }
    return 0;
}
