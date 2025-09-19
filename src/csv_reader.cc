// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "csv_reader.hh"

#include <istream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "text.hh"

namespace draxu {

CsvStream::CsvStream(std::istream& input, const Limits&, char delimiter)
    : index_(0), delimiter_(delimiter) {
  std::string line;
  while (std::getline(input, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    lines_.push_back(line);
  }
}

std::optional<CsvRow> CsvStream::next() {
  if (index_ >= lines_.size()) {
    return std::nullopt;
  }
  auto row = parse_line(lines_[index_]);
  ++index_;
  return row;
}

CsvRow CsvStream::parse_line(const std::string& line) {
  CsvRow row;
  std::string value;
  bool in_quotes = false;
  for (std::size_t i = 0; i < line.size(); ++i) {
    char ch = line[i];
    if (in_quotes) {
      if (ch == '"') {
        if (i + 1 < line.size() && line[i + 1] == '"') {
          value.push_back('"');
          ++i;
        } else {
          in_quotes = false;
        }
      } else {
        value.push_back(ch);
      }
    } else {
      if (ch == delimiter_) {
        row.columns.push_back(to_text(value));
        value.clear();
      } else if (ch == '"') {
        in_quotes = true;
      } else {
        value.push_back(ch);
      }
    }
  }
  row.columns.push_back(to_text(value));
  return row;
}

}
