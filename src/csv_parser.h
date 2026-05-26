#pragma once

#include <string>
#include <vector>

class CSVParser {
public:
    struct Result {
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> rows;
        size_t colCount{0};
        size_t rowCount{0};
        std::string error;
        bool ok{false};
    };

    static Result parse(const std::string& filename, char delimiter = ',');
    static std::vector<std::string> parseLine(const std::string& line, char delimiter);
};
