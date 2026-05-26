#include "dataframe.h"
#include "csv_parser.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>

std::string NumericColumn::strAt(size_t idx) const {
    if (idx >= data_.size()) return "";
    double v = data_[idx];
    if (std::isnan(v)) return "";
    if (v == std::floor(v) && std::isfinite(v)) {
        return std::to_string(static_cast<long long>(v));
    }
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << v;
    return oss.str();
}

std::string StringColumn::strAt(size_t idx) const {
    if (idx >= data_.size()) return "";
    return data_[idx];
}

ColumnType DataFrame::detectType(const std::vector<std::string>& rawData) const {
    int intCount = 0, doubleCount = 0, emptyCount = 0;

    for (const auto& s : rawData) {
        if (s.empty()) {
            ++emptyCount;
            continue;
        }
        try {
            size_t pos;
            long long val = std::stoll(s, &pos);
            if (pos == s.size()) {
                ++intCount;
                continue;
            }
        } catch (...) {}

        try {
            size_t pos;
            double val = std::stod(s, &pos);
            if (pos == s.size()) {
                ++doubleCount;
                continue;
            }
        } catch (...) {}
    }

    size_t nonEmpty = rawData.size() - emptyCount;
    if (nonEmpty == 0) return ColumnType::EMPTY;

    double numericRatio = static_cast<double>(intCount + doubleCount) / nonEmpty;
    if (numericRatio > 0.7) {
        if (static_cast<double>(intCount) / (intCount + doubleCount) > 0.5) {
            return ColumnType::INTEGER;
        }
        return ColumnType::DOUBLE;
    }
    return ColumnType::STRING;
}

bool DataFrame::load(const std::string& filename, char delimiter) {
    auto result = CSVParser::parse(filename, delimiter);
    if (!result.ok) {
        error_ = result.error;
        return false;
    }

    headers_ = result.headers;

    std::vector<std::vector<std::string>> columns(headers_.size());
    for (size_t col = 0; col < headers_.size(); ++col) {
        columns[col].reserve(result.rows.size());
        for (const auto& row : result.rows) {
            columns[col].push_back(col < row.size() ? row[col] : "");
        }
    }

    for (size_t col = 0; col < headers_.size(); ++col) {
        auto type = detectType(columns[col]);

        if (type == ColumnType::INTEGER || type == ColumnType::DOUBLE || type == ColumnType::EMPTY) {
            auto numCol = std::make_unique<NumericColumn>(headers_[col]);
            for (const auto& val : columns[col]) {
                if (val.empty()) {
                    numCol->add(std::numeric_limits<double>::quiet_NaN());
                } else {
                    try {
                        numCol->add(std::stod(val));
                    } catch (...) {
                        numCol->add(std::numeric_limits<double>::quiet_NaN());
                    }
                }
            }
            columns_.push_back(std::move(numCol));
        } else {
            auto strCol = std::make_unique<StringColumn>(headers_[col]);
            for (const auto& val : columns[col]) {
                strCol->add(val);
            }
            columns_.push_back(std::move(strCol));
        }
    }

    rowCount_ = result.rows.size();
    return true;
}

const Column& DataFrame::column(const std::string& name) const {
    for (const auto& col : columns_) {
        if (col->name() == name) return *col;
    }
    throw std::out_of_range("Column not found: " + name);
}

std::vector<const Column*> DataFrame::numericColumns() const {
    std::vector<const Column*> result;
    for (const auto& col : columns_) {
        if (col->isNumeric()) result.push_back(col.get());
    }
    return result;
}

std::vector<const Column*> DataFrame::stringColumns() const {
    std::vector<const Column*> result;
    for (const auto& col : columns_) {
        if (!col->isNumeric()) result.push_back(col.get());
    }
    return result;
}

void DataFrame::printSummary(std::ostream& os) const {
    os << "DataFrame Summary\n";
    os << "=================\n";
    os << "Rows: " << rowCount_ << "\n";
    os << "Columns: " << columns_.size() << "\n\n";

    printTypes(os);
}

void DataFrame::printTypes(std::ostream& os) const {
    os << std::left << std::setw(24) << "Column"
       << std::setw(12) << "Type"
       << std::setw(10) << "Non-null" << "\n";
    os << std::string(46, '-') << "\n";

    for (const auto& col : columns_) {
        std::string typeStr;
        switch (col->type()) {
            case ColumnType::INTEGER: typeStr = "int"; break;
            case ColumnType::DOUBLE:  typeStr = "double"; break;
            case ColumnType::STRING:  typeStr = "string"; break;
            case ColumnType::EMPTY:   typeStr = "empty"; break;
        }

        size_t nonNull = 0;
        for (size_t i = 0; i < col->size(); ++i) {
            if (!col->strAt(i).empty()) ++nonNull;
        }

        os << std::left << std::setw(24) << col->name()
           << std::setw(12) << typeStr
           << std::setw(10) << nonNull << "\n";
    }
    os << std::endl;
}

void DataFrame::printHead(size_t n, std::ostream& os) const {
    n = std::min(n, rowCount_);

    for (const auto& h : headers_) {
        os << std::left << std::setw(22) << h;
    }
    os << "\n" << std::string(headers_.size() * 22, '-') << "\n";

    for (size_t r = 0; r < n; ++r) {
        for (size_t c = 0; c < columns_.size(); ++c) {
            os << std::left << std::setw(22) << columns_[c]->strAt(r);
        }
        os << "\n";
    }
    os << std::endl;
}
