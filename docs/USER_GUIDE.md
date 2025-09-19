# draxu User Guide

## Version
Current release: 0.1.0

## Introduction
"draxu" is a cross-platform C++23 command-line tool for extracting and converting semi-structured data. It reads JSON, NDJSON, CSV, or TSV streams and outputs JSON arrays, NDJSON streams, or CSV tables. The tool focuses on deterministic resource usage with enforceable limits and portable builds.

## Installation
1. Ensure CMake ≥ 3.24 and a C++23 compiler (GCC 13+, Clang 16+, MSVC 2022).
2. Configure:
   ```bash
   cmake -S . -B build -DDRAXU_BUILD_TESTS=ON -DDRAXU_WARN_AS_ERRORS=ON -DCMAKE_BUILD_TYPE=Release
   ```
3. Build the executable:
   ```bash
   cmake --build build --config Release
   ```
4. Optionally install:
   ```bash
   cmake --install build --config Release
   ```

## Commands
- `--version`: Display tool name, author, and semantic version (0.1.0).
- `convert`: Re-emit records in the requested output format without applying expressions.
- `select`: Apply a projection expression to each record and emit the scalar results.

All CLI parameters and emitted records are processed as UTF-8 `char8_t` sequences.
Canonical tokens for commands, options, formats, and diagnostics live in
`src/consts.hh`, ensuring consistent messaging across the toolchain.

## Formats
- Input: `json`, `ndjson`, `csv`, `tsv`.
- Output: `json`, `ndjson`, `csv`.

## Expressions
- JSON objects: dot-paths, e.g. `.name`, `.user.email`.
- Arrays: zero-based indexing, `. [2]` or `. [0]` (no spaces in CLI usage).
- CSV/TSV: zero-based index `. [1]`.
- Use `.` or omit `--expr` with `convert` to pass data unchanged.

## Limits
Default guardrails:
- `--max-bytes 8388608`
- `--max-items 1000000`
- `--max-depth 64`

The process terminates with exit code 4 when a limit is exceeded.

## Examples
Select names from NDJSON into CSV:
```bash
./build/draxu select \
  --in-format ndjson --out-format csv \
  --expr .name --input people.ndjson --output names.csv
```

Convert CSV to JSON array:
```bash
./build/draxu convert \
  --in-format csv --out-format json \
  --input data.csv --output data.json
```

Stream from stdin to stdout:
```bash
cat data.json | ./build/draxu select --in-format json --out-format ndjson --expr .id > ids.txt
```

## Exit Codes
- `0`: Success.
- `2`: Input error (invalid format, parse error, bad expression).
- `4`: Limit reached.
- `5`: System error (IO failure, unexpected exception).

## Troubleshooting
- Use `--quiet` to suppress status messages in scripts.
- Run `draxu convert --help` to display usage if argument parsing fails.
- Reconfigure with `-DDRAXU_WARN_AS_ERRORS=OFF` when targeting non-default compilers.
- Sanitizer builds: set `-DCMAKE_CXX_FLAGS="-fsanitize=address,undefined"` for extra runtime checking (Linux).
