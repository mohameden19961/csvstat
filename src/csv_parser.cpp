#include "csv_parser.h"
#include <fstream>
#include <sstream>

std::vector<std::string> CSVParser::parseLine(const std::string& line, char delimiter) {
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;
    size_t i = 0;

    while (i < line.size()) {
        char c = line[i];
        if (c == '"') {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                field += '"';
                ++i;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (c == delimiter && !inQuotes) {
            fields.push_back(field);
            field.clear();
        } else {
            field += c;
        }
        ++i;
    }
    fields.push_back(field);

    for (auto& f : fields) {
        if (f.size() >= 2 && f.front() == '"' && f.back() == '"') {
            f = f.substr(1, f.size() - 2);
        }
    }

    return fields;
}

CSVParser::Result CSVParser::parse(const std::string& filename, char delimiter) {
    Result result;
    std::ifstream file(filename);

    if (!file.is_open()) {
        result.error = "Cannot open file: " + filename;
        return result;
    }

    std::string line;
    bool firstLine = true;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        auto fields = parseLine(line, delimiter);

        if (firstLine) {
            result.headers = fields;
            result.colCount = fields.size();
            firstLine = false;
        } else {
            while (fields.size() < result.colCount) {
                fields.push_back("");
            }
            if (fields.size() > result.colCount) {
                fields.resize(result.colCount);
            }
            result.rows.push_back(fields);
        }
    }

    result.rowCount = result.rows.size();
    result.ok = true;
    return result;
}
