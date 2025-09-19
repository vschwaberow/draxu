# Changelog

## Unreleased
- Centralized all user-facing tokens and diagnostics in `src/consts.hh` with UTF-8
  `constexpr` symbols.
- Promoted CLI text handling to UTF-8 `char8_t` primitives and replaced legacy
  `std::cout`/`std::cerr` usage with C++23 `std::print`/`std::println`.
- Planned support for "sort", "uniq", join pipelines, and schema validation.

## 0.1.0 - 2025-09-19
- Initial release with "select" and "convert" commands.
- JSON, NDJSON, CSV, and TSV ingestion with limits on bytes, items, and depth.
- JSON and CSV writers with NDJSON streaming output.
- GoogleTest smoke coverage and cross-platform CI matrix.
