#include "statistics.h"
#include <algorithm>
#include <numeric>
#include <cmath>
#include <iomanip>
#include <map>

NumericStats Analyzer::analyzeNumeric(const NumericColumn& col) {
    NumericStats s;
    const auto& data = col.data();

    std::vector<double> clean;
    clean.reserve(data.size());

    for (double v : data) {
        if (!std::isnan(v)) {
            clean.push_back(v);
        }
    }

    s.count = clean.size();
    s.missing = data.size() - clean.size();

    if (clean.empty()) return s;

    std::sort(clean.begin(), clean.end());

    s.min = clean.front();
    s.max = clean.back();
    s.sum = std::accumulate(clean.begin(), clean.end(), 0.0);
    s.mean = s.sum / s.count;

    if (s.count % 2 == 0) {
        s.median = (clean[s.count / 2 - 1] + clean[s.count / 2]) / 2.0;
    } else {
        s.median = clean[s.count / 2];
    }

    double variance = 0.0;
    for (double v : clean) {
        variance += (v - s.mean) * (v - s.mean);
    }
    s.variance = variance / s.count;
    s.stddev = std::sqrt(s.variance);

    size_t q1Idx = s.count / 4;
    size_t q3Idx = (3 * s.count) / 4;
    s.q1 = clean[q1Idx];
    s.q3 = clean[q3Idx];
    s.iqr = s.q3 - s.q1;

    return s;
}

StringStats Analyzer::analyzeString(const StringColumn& col) {
    StringStats s;
    const auto& data = col.data();

    s.count = data.size();

    std::map<std::string, size_t> freq;
    size_t totalLength = 0;
    s.maxLength = 0;

    for (const auto& v : data) {
        if (v.empty()) {
            ++s.missing;
        } else {
            freq[v]++;
            totalLength += v.size();
            s.maxLength = std::max(s.maxLength, v.size());
        }
    }

    s.unique = freq.size();
    s.avgLength = s.count > 0 ? static_cast<double>(totalLength) / s.count : 0.0;

    std::vector<std::pair<std::string, size_t>> sorted(freq.begin(), freq.end());
    std::sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b) { return a.second > b.second; });

    size_t topN = std::min<size_t>(10, sorted.size());
    for (size_t i = 0; i < topN; ++i) {
        s.topValues.push_back(sorted[i]);
    }

    return s;
}

void Analyzer::printNumericStats(const NumericStats& s, const std::string& colName, std::ostream& os) {
    os << "\n  Column: " << colName << " (numeric)\n";
    os << "  " << std::string(40, '-') << "\n";
    os << std::left << std::setw(14) << "  Count"     << std::right << std::setw(12) << s.count << "\n";
    os << std::left << std::setw(14) << "  Missing"   << std::right << std::setw(12) << s.missing << "\n";
    os << std::left << std::setw(14) << "  Sum"       << std::right << std::setw(12) << std::fixed << std::setprecision(2) << s.sum << "\n";
    os << std::left << std::setw(14) << "  Mean"      << std::right << std::setw(12) << std::fixed << std::setprecision(4) << s.mean << "\n";
    os << std::left << std::setw(14) << "  Median"    << std::right << std::setw(12) << std::fixed << std::setprecision(4) << s.median << "\n";
    os << std::left << std::setw(14) << "  Std Dev"   << std::right << std::setw(12) << std::fixed << std::setprecision(4) << s.stddev << "\n";
    os << std::left << std::setw(14) << "  Variance"  << std::right << std::setw(12) << std::fixed << std::setprecision(4) << s.variance << "\n";
    os << std::left << std::setw(14) << "  Min"       << std::right << std::setw(12) << std::fixed << std::setprecision(4) << s.min << "\n";
    os << std::left << std::setw(14) << "  Max"       << std::right << std::setw(12) << std::fixed << std::setprecision(4) << s.max << "\n";
    os << std::left << std::setw(14) << "  Q1"        << std::right << std::setw(12) << std::fixed << std::setprecision(4) << s.q1 << "\n";
    os << std::left << std::setw(14) << "  Q3"        << std::right << std::setw(12) << std::fixed << std::setprecision(4) << s.q3 << "\n";
    os << std::left << std::setw(14) << "  IQR"       << std::right << std::setw(12) << std::fixed << std::setprecision(4) << s.iqr << "\n";
}

void Analyzer::printStringStats(const StringStats& s, const std::string& colName, std::ostream& os) {
    os << "\n  Column: " << colName << " (string)\n";
    os << "  " << std::string(40, '-') << "\n";
    os << std::left << std::setw(14) << "  Count"     << std::right << std::setw(12) << s.count << "\n";
    os << std::left << std::setw(14) << "  Missing"   << std::right << std::setw(12) << s.missing << "\n";
    os << std::left << std::setw(14) << "  Unique"    << std::right << std::setw(12) << s.unique << "\n";
    os << std::left << std::setw(14) << "  Max Length"<< std::right << std::setw(12) << s.maxLength << "\n";
    os << std::left << std::setw(14) << "  Avg Length"<< std::right << std::setw(12) << std::fixed << std::setprecision(2) << s.avgLength << "\n";

    os << "\n  Top values:\n";
    for (size_t i = 0; i < std::min<size_t>(5, s.topValues.size()); ++i) {
        os << "    " << std::left << std::setw(30) << s.topValues[i].first
           << std::right << std::setw(8) << s.topValues[i].second << "\n";
    }
}

void Analyzer::printAllStats(const DataFrame& df, std::ostream& os) {
    os << "\nStatistical Analysis\n";
    os << "====================\n";

    for (size_t i = 0; i < df.colCount(); ++i) {
        const auto& col = df.column(i);

        if (col.isNumeric()) {
            const auto& numCol = static_cast<const NumericColumn&>(col);
            printNumericStats(analyzeNumeric(numCol), col.name(), os);
        } else {
            const auto& strCol = static_cast<const StringColumn&>(col);
            printStringStats(analyzeString(strCol), col.name(), os);
        }
    }
    os << std::endl;
}
