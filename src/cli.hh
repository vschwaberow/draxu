// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <expected>

#include "consts.hh"
#include "expr.hh"
#include "limits.hh"
#include "text.hh"

namespace draxu {

enum class InFmt { Json, Ndjson, Csv, Tsv };
enum class OutFmt { Json, Ndjson, Csv };
enum class Command { Select, Convert };

struct Config {
  InFmt in_format = InFmt::Json;
  OutFmt out_format = OutFmt::Json;
  text input{kDefaultStreamTokenText};
  text output{kDefaultStreamTokenText};
  Limits limits;
  Command command = Command::Convert;
  Expr expression;
  bool quiet = false;
  bool show_version = false;
};

std::expected<Config, std::string> parse_args(int argc, char* argv[]);
std::string usage();

}
