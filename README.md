# csvstat — CSV Data Analyzer

A command-line tool written in **C++17** that reads CSV files and computes statistical summaries for every column — numeric statistics (mean, median, stddev, quartiles, etc.) and string analysis (frequency, unique count, length stats).

## Features

- **Automatic type detection** — distinguishes numeric (int/double) from string columns
- **Numeric statistics** — count, sum, mean, median, stddev, variance, min, max, Q1, Q3, IQR, missing values
- **String analysis** — count, unique values, max/avg length, top value frequencies
- **Column targeting** — analyze a single column by name
- **Delimiter support** — works with `,`, `;`, `|`, or any character
- **Summary & preview** — view schema info and preview rows
- **Robust CSV parser** — handles quoted fields, escaped quotes, empty values

## Build

```bash
git clone https://github.com/mohameden19961/csvstat.git
cd csvstat
mkdir build && cd build
cmake ..
make
```

Requires a compiler with C++17 support (GCC 8+, Clang 7+, MSVC 2019+).

## Usage

```bash
csvstat [options] <file.csv>
```

### Options

| Flag | Description |
|------|-------------|
| `-h`, `--help` | Show help and exit |
| `-d <char>` | CSV delimiter (default: `,`) |
| `--head <n>` | Show first `n` rows |
| `--summary` | Show column types and row count |
| `--types` | Show only column type info |
| `--stats` | Show full statistics (default) |
| `-c`, `--column <name>` | Analyze only the named column |

### Examples

```bash
# Full analysis
csvstat data.csv

# Analyze a single column
csvstat --column Score data.csv

# Show first 10 rows
csvstat --head 10 data.csv

# Show schema summary
csvstat --summary data.csv

# Tab-separated file
csvstat -d $'\t' data.tsv
```

## Project Structure

```
csvstat/
├── CMakeLists.txt         # CMake build configuration
├── README.md
├── examples/
│   └── sample.csv         # Example dataset (20 records)
└── src/
    ├── main.cpp           # Entry point & CLI handling
    ├── csv_parser.h/.cpp  # CSV file parser (quoted fields, escapes)
    ├── dataframe.h/.cpp   # In-memory table with column types
    └── statistics.h/.cpp  # Statistical analysis engine
```

## Sample Output

```
File: examples/sample.csv
Rows: 20, Columns: 5

  Column: Age (numeric)
  ----------------------------------------
  Count                 20
  Missing                0
  Sum               445.00
  Mean             22.2500
  Median           22.0000
  Std Dev           1.6086
  Min              20.0000
  Max              25.0000
  Q1               21.0000
  Q3               24.0000
  IQR               3.0000

  Column: City (string)
  ----------------------------------------
  Count                 20
  Missing                0
  Unique                 6
  Max Length            10
  Avg Length          7.85

  Top values:
    Nouakchott                  6
    Nouadhibou                  4
    Rosso                       3
    Atar                        3
```

## License

MIT
