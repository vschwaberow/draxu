// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <istream>
#include <optional>
#include <string>
#include <vector>

#include "limits.hh"
#include "text.hh"

namespace draxu {

struct CsvRow {
  std::vector<text> columns;
};

class CsvStream {
 public:
  CsvStream(std::istream& input, const Limits& limits, char delimiter);
  std::optional<CsvRow> next();

 private:
  CsvRow parse_line(const std::string& line);

  std::vector<std::string> lines_;
  std::size_t index_;
  char delimiter_;
};

}
