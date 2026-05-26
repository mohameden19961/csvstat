#include "dataframe.h"
#include "statistics.h"
#include <iostream>
#include <string>
#include <cstring>

void printUsage(const char* prog) {
    std::cout << "csvstat — CSV Data Analyzer v1.0.0\n";
    std::cout << "Usage: " << prog << " [options] <file.csv>\n\n";
    std::cout << "Options:\n";
    std::cout << "  -h, --help       Show this help\n";
    std::cout << "  -d <char>        CSV delimiter (default: ,)\n";
    std::cout << "  --head <n>       Show first n rows (default: 5)\n";
    std::cout << "  --summary        Show only summary info\n";
    std::cout << "  --types          Show only column types\n";
    std::cout << "  --stats          Show only statistics (default)\n";
    std::cout << "  -c, --column <n> Analyze only column by name\n";
    std::cout << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string filename;
    char delimiter = ',';
    int headN = -1;
    bool showSummary = false;
    bool showTypes = false;
    bool showStats = true;
    std::string targetColumn;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-d" && i + 1 < argc) {
            delimiter = argv[++i][0];
        } else if (arg == "--head" && i + 1 < argc) {
            headN = std::stoi(argv[++i]);
            showStats = false;
        } else if (arg == "--summary") {
            showSummary = true;
            showStats = false;
        } else if (arg == "--types") {
            showTypes = true;
            showStats = false;
        } else if (arg == "--stats") {
            showStats = true;
        } else if ((arg == "-c" || arg == "--column") && i + 1 < argc) {
            targetColumn = argv[++i];
        } else if (arg[0] != '-') {
            filename = arg;
        }
    }

    if (filename.empty()) {
        std::cerr << "Error: No input file specified.\n";
        printUsage(argv[0]);
        return 1;
    }

    DataFrame df;
    if (!df.load(filename, delimiter)) {
        std::cerr << "Error: " << df.lastError() << "\n";
        return 1;
    }

    if (showSummary) {
        df.printSummary();
        return 0;
    }

    if (showTypes) {
        df.printTypes();
        return 0;
    }

    if (headN > 0) {
        std::cout << "First " << headN << " rows:\n";
        df.printHead(headN);
        return 0;
    }

    if (showStats) {
        std::cout << "File: " << filename << "\n";
        std::cout << "Rows: " << df.rowCount() << ", Columns: " << df.colCount() << "\n";

        if (!targetColumn.empty()) {
            try {
                const auto& col = df.column(targetColumn);
                if (col.isNumeric()) {
                    Analyzer::printNumericStats(
                        Analyzer::analyzeNumeric(static_cast<const NumericColumn&>(col)),
                        col.name());
                } else {
                    Analyzer::printStringStats(
                        Analyzer::analyzeString(static_cast<const StringColumn&>(col)),
                        col.name());
                }
            } catch (const std::out_of_range& e) {
                std::cerr << "Error: " << e.what() << "\n";
                return 1;
            }
        } else {
            Analyzer::printAllStats(df);
        }
    }

    return 0;
}
