#pragma once

#include <string>
#include <vector>
#include <memory>
#include <ostream>
#include <iostream>
#include <iomanip>

enum class ColumnType { INTEGER, DOUBLE, STRING, EMPTY };

class Column {
public:
    Column(std::string name) : name_(std::move(name)) {}
    virtual ~Column() = default;

    const std::string& name() const { return name_; }
    virtual ColumnType type() const = 0;
    virtual size_t size() const = 0;
    virtual std::string strAt(size_t idx) const = 0;
    virtual bool isNumeric() const = 0;

protected:
    std::string name_;
};

class NumericColumn : public Column {
public:
    NumericColumn(std::string name) : Column(std::move(name)) {}

    ColumnType type() const override { return ColumnType::DOUBLE; }
    size_t size() const override { return data_.size(); }
    bool isNumeric() const override { return true; }
    std::string strAt(size_t idx) const override;

    void add(double val) { data_.push_back(val); }
    const std::vector<double>& data() const { return data_; }

private:
    std::vector<double> data_;
};

class StringColumn : public Column {
public:
    StringColumn(std::string name) : Column(std::move(name)) {}

    ColumnType type() const override { return ColumnType::STRING; }
    size_t size() const override { return data_.size(); }
    bool isNumeric() const override { return false; }
    std::string strAt(size_t idx) const override;

    void add(std::string val) { data_.push_back(std::move(val)); }
    const std::vector<std::string>& data() const { return data_; }

private:
    std::vector<std::string> data_;
};

class DataFrame {
public:
    bool load(const std::string& filename, char delimiter = ',');

    size_t rowCount() const { return rowCount_; }
    size_t colCount() const { return columns_.size(); }

    const std::vector<std::string>& headers() const { return headers_; }
    const Column& column(size_t idx) const { return *columns_[idx]; }
    const Column& column(const std::string& name) const;

    std::vector<const Column*> numericColumns() const;
    std::vector<const Column*> stringColumns() const;

    void printSummary(std::ostream& os = std::cout) const;
    void printHead(size_t n = 5, std::ostream& os = std::cout) const;
    void printTypes(std::ostream& os = std::cout) const;

    std::string lastError() const { return error_; }

private:
    std::vector<std::string> headers_;
    std::vector<std::unique_ptr<Column>> columns_;
    size_t rowCount_{0};
    std::string error_;

    ColumnType detectType(const std::vector<std::string>& rawData) const;
};
