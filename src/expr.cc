// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "expr.hh"

#include <algorithm>
#include <charconv>
#include <cctype>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include "consts.hh"
#include "csv_reader.hh"
#include "json_reader.hh"
#include "text.hh"

namespace draxu {

namespace {

std::string trim_copy(std::string_view text) {
  auto begin = text.find_first_not_of(kWhitespaceCharacters);
  if (begin == std::string_view::npos) {
    return std::string();
  }
  auto end = text.find_last_not_of(kWhitespaceCharacters);
  return std::string(text.substr(begin, end - begin + 1));
}

bool is_numeric_segment(const std::string& segment) {
  if (segment.size() < 3) {
    return false;
  }
  if (segment.front() != '[' || segment.back() != ']') {
    return false;
  }
  if (segment.size() == 2) {
    return false;
  }
  for (std::size_t i = 1; i + 1 < segment.size(); ++i) {
    if (!std::isdigit(static_cast<unsigned char>(segment[i]))) {
      return false;
    }
  }
  return true;
}

std::optional<std::size_t> parse_index(const std::string& segment) {
  if (!is_numeric_segment(segment)) {
    return std::nullopt;
  }
  std::size_t value = 0;
  auto result = std::from_chars(segment.data() + 1, segment.data() + segment.size() - 1, value);
  if (result.ec != std::errc()) {
    return std::nullopt;
  }
  return value;
}

text join_csv(const CsvRow& row) {
  text out;
  for (std::size_t i = 0; i < row.columns.size(); ++i) {
    if (i > 0) {
      out.push_back(static_cast<char_t>(kCsvDelimiterComma.front()));
    }
    const auto& field = row.columns[i];
    out.append(field);
  }
  return out;
}

}  // namespace

std::expected<Expr, std::string> parse_expr(text_view raw_text) {
  std::string cleaned = trim_copy(string_view_from_text_view(raw_text));
  if (cleaned.empty() || cleaned == kDotLiteral) {
    return Expr{};
  }
  if (cleaned.front() != '.') {
    return std::unexpected(std::string(kErrorDotPathMissingDot));
  }
  std::vector<text> segments;
  std::size_t pos = 0;
  while (pos < cleaned.size()) {
    if (cleaned[pos] != '.') {
      return std::unexpected(std::string(kErrorInvalidDotPathSyntax));
    }
    ++pos;
    if (pos >= cleaned.size()) {
      break;
    }
    if (cleaned[pos] == '[') {
      auto end = cleaned.find(']', pos);
      if (end == std::string::npos) {
        return std::unexpected(std::string(kErrorUnterminatedIndexSegment));
      }
      segments.emplace_back(to_text(cleaned.substr(pos, end - pos + 1)));
      pos = end + 1;
    } else {
      auto start = pos;
      while (pos < cleaned.size() && cleaned[pos] != '.') {
        ++pos;
      }
      segments.emplace_back(to_text(cleaned.substr(start, pos - start)));
    }
  }
  Expr expr;
  if (segments.size() == 1) {
    auto idx = parse_index(to_std_string(segments.front()));
    if (idx.has_value()) {
      expr.kind = ExprKind::CsvIndex;
      expr.index = idx.value();
      return expr;
    }
  }
  expr.kind = ExprKind::JsonPath;
  expr.segments = std::move(segments);
  return expr;
}

std::optional<text> eval_json(const simdjson::dom::element& element, const Expr& expr) {
  if (expr.kind == ExprKind::Pass) {
    return element_to_plain(element);
  }
  if (expr.kind == ExprKind::CsvIndex && expr.segments.empty()) {
    std::vector<std::string> pointer_components{
        std::string(kJsonPointerIndexPrefix) + std::to_string(expr.index) + std::string(kJsonPointerIndexSuffix)};
  return get_dot_path(element, pointer_components);
}
  if (expr.kind == ExprKind::JsonPath) {
    std::vector<std::string> pointer_components;
    pointer_components.reserve(expr.segments.size());
    for (const auto& segment : expr.segments) {
      pointer_components.emplace_back(to_std_string(segment));
    }
    return get_dot_path(element, pointer_components);
  }
  return std::nullopt;
}

std::optional<text> eval_csv(const CsvRow& row, const Expr& expr) {
  if (expr.kind == ExprKind::CsvIndex) {
    if (expr.index >= row.columns.size()) {
      return std::nullopt;
    }
    return row.columns[expr.index];
  }
  if (expr.kind == ExprKind::Pass) {
    return join_csv(row);
  }
  return std::nullopt;
}

}
