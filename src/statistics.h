#pragma once

#include "dataframe.h"
#include <vector>
#include <string>
#include <ostream>
#include <iostream>
#include <optional>

struct NumericStats {
    size_t count{0};
    size_t missing{0};
    double min{0};
    double max{0};
    double mean{0};
    double median{0};
    double stddev{0};
    double variance{0};
    double sum{0};
    double q1{0};
    double q3{0};
    double iqr{0};
};

struct StringStats {
    size_t count{0};
    size_t missing{0};
    size_t unique{0};
    size_t maxLength{0};
    double avgLength{0};
    std::vector<std::pair<std::string, size_t>> topValues;
};

class Analyzer {
public:
    static NumericStats analyzeNumeric(const NumericColumn& col);
    static StringStats analyzeString(const StringColumn& col);

    static void printNumericStats(const NumericStats& s, const std::string& colName, std::ostream& os = std::cout);
    static void printStringStats(const StringStats& s, const std::string& colName, std::ostream& os = std::cout);
    static void printAllStats(const DataFrame& df, std::ostream& os = std::cout);
};
