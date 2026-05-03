#pragma once

#include <stdexcept>

class ImageProcessorException : public std::runtime_error {
public:
    explicit ImageProcessorException(const std::string& message) : std::runtime_error(message){};
};

class InOutException : public ImageProcessorException {
public:
    explicit InOutException(const std::string& message) : ImageProcessorException("Ошибка ввода:\n" + message){};
};

class ImageFormatException : public ImageProcessorException {
public:
    explicit ImageFormatException(const std::string& message)
        : ImageProcessorException("Ошибка формата:\n" + message){};
};

class ParserException : public ImageProcessorException {
public:
    explicit ParserException(const std::string& message) : ImageProcessorException("Ошибка парсинга:\n" + message){};
};

class InvalidArgException : public ParserException {
public:
    explicit InvalidArgException(const std::string& message)
        : ParserException("Ошибка параметра фильтра:\n" + message){};
};

class FormatException : public InOutException {
public:
    explicit FormatException(const std::string& message) : InOutException("Ошибка формата:\n" + message){};
};
