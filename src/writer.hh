// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <ostream>
#include <string>
#include <string_view>
#include <vector>

#include <simdjson.h>

#include "cli.hh"
#include "text.hh"

namespace draxu {

class Writer {
 public:
  Writer(std::ostream& output, OutFmt format);
  void write_json_text(text_view json);
  void write_plain(text_view value);
  void write_csv_row(const std::vector<text>& columns);
  void flush();

 private:
  text quote_string(text_view value);
  void write_csv_buffer();

  std::ostream& output_;
  OutFmt format_;
  std::vector<text> json_items_;
  std::vector<std::vector<text>> csv_rows_;
};

}
