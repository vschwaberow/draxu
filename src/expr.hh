// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <simdjson.h>

#include "text.hh"

namespace draxu {

struct CsvRow;

enum class ExprKind { Pass, JsonPath, CsvIndex };

struct Expr {
  ExprKind kind = ExprKind::Pass;
  std::vector<text> segments;
  std::size_t index = 0;
};

std::expected<Expr, std::string> parse_expr(text_view text);
std::optional<text> eval_json(const simdjson::dom::element& element, const Expr& expr);
std::optional<text> eval_csv(const CsvRow& row, const Expr& expr);

}
