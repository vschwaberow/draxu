// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "cli.hh"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstdlib>
#include <expected>
#include <optional>
#include <string>
#include <string_view>

#include "consts.hh"
#include "text.hh"

namespace draxu {

namespace {

std::string to_lower(std::string_view value) {
  std::string out(value);
  std::transform(out.begin(), out.end(), out.begin(), [](unsigned char ch) {
    return static_cast<char>(std::tolower(ch));
  });
  return out;
}

std::expected<InFmt, std::string> parse_in_format(std::string_view value) {
  auto lowered = to_lower(value);
  if (lowered == kFormatJson) {
    return InFmt::Json;
  }
  if (lowered == kFormatNdjson) {
    return InFmt::Ndjson;
  }
  if (lowered == kFormatCsv) {
    return InFmt::Csv;
  }
  if (lowered == kFormatTsv) {
    return InFmt::Tsv;
  }
  return std::unexpected(std::string(kErrorUnknownInputFormatPrefix) + std::string(value));
}

std::expected<OutFmt, std::string> parse_out_format(std::string_view value) {
  auto lowered = to_lower(value);
  if (lowered == kFormatJson) {
    return OutFmt::Json;
  }
  if (lowered == kFormatNdjson) {
    return OutFmt::Ndjson;
  }
  if (lowered == kFormatCsv) {
    return OutFmt::Csv;
  }
  return std::unexpected(std::string(kErrorUnknownOutputFormatPrefix) + std::string(value));
}

std::expected<std::size_t, std::string> parse_size_value(std::string_view value) {
  std::size_t result = 0;
  auto begin = value.data();
  auto end = value.data() + value.size();
  auto status = std::from_chars(begin, end, result);
  if (status.ec != std::errc()) {
    return std::unexpected(std::string(kErrorInvalidNumericPrefix) + std::string(value));
  }
  return result;
}

std::expected<int, std::string> parse_int_value(std::string_view value) {
  int result = 0;
  auto begin = value.data();
  auto end = value.data() + value.size();
  auto status = std::from_chars(begin, end, result);
  if (status.ec != std::errc()) {
    return std::unexpected(std::string(kErrorInvalidNumericPrefix) + std::string(value));
  }
  return result;
}

std::optional<std::string> parse_option_value(const std::string& arg, int& index, int argc, char* argv[]) {
  auto eq = arg.find('=');
  if (eq != std::string::npos) {
    return arg.substr(eq + 1);
  }
  if (index + 1 >= argc) {
    return std::nullopt;
  }
  ++index;
  return std::string(argv[index]);
}

}

std::expected<Config, std::string> parse_args(int argc, char* argv[]) {
  if (argc < 2) {
    return std::unexpected(std::string(kErrorMissingCommandPrefix) + usage());
  }
  Config config;
  std::optional<text> expr_text;
  std::string first_token = argv[1];
  if (first_token == kOptionVersionLong || first_token == kOptionVersionShort) {
    config.show_version = true;
    return config;
  }
  std::string command = to_lower(argv[1]);
  if (command == kCommandSelect) {
    config.command = Command::Select;
  } else if (command == kCommandConvert) {
    config.command = Command::Convert;
  } else {
    return std::unexpected(std::string(kErrorUnknownCommandPrefix) + argv[1] + "\n" + usage());
  }
  for (int i = 2; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == kOptionHelp) {
      return std::unexpected(usage());
    }
    if (!arg.empty() && arg[0] == '-' && arg[1] == '-') {
      auto key_end = arg.find('=');
      std::string key = key_end == std::string::npos ? arg : arg.substr(0, key_end);
      if (key == kOptionVersionLong) {
        config.show_version = true;
      } else if (key == kOptionInput) {
        auto value = parse_option_value(arg, i, argc, argv);
        if (!value.has_value()) {
          return std::unexpected(std::string(kOptionInput) + std::string(kErrorOptionRequiresValueSuffix));
        }
        config.input = to_text(value.value());
      } else if (key == kOptionOutput) {
        auto value = parse_option_value(arg, i, argc, argv);
        if (!value.has_value()) {
          return std::unexpected(std::string(kOptionOutput) + std::string(kErrorOptionRequiresValueSuffix));
        }
        config.output = to_text(value.value());
      } else if (key == kOptionInFormat) {
        auto value = parse_option_value(arg, i, argc, argv);
        if (!value.has_value()) {
          return std::unexpected(std::string(kOptionInFormat) + std::string(kErrorOptionRequiresValueSuffix));
        }
        auto parsed = parse_in_format(value.value());
        if (!parsed) {
          return std::unexpected(parsed.error());
        }
        config.in_format = parsed.value();
      } else if (key == kOptionOutFormat) {
        auto value = parse_option_value(arg, i, argc, argv);
        if (!value.has_value()) {
          return std::unexpected(std::string(kOptionOutFormat) + std::string(kErrorOptionRequiresValueSuffix));
        }
        auto parsed = parse_out_format(value.value());
        if (!parsed) {
          return std::unexpected(parsed.error());
        }
        config.out_format = parsed.value();
      } else if (key == kOptionExpr) {
        auto value = parse_option_value(arg, i, argc, argv);
        if (!value.has_value()) {
          return std::unexpected(std::string(kOptionExpr) + std::string(kErrorOptionRequiresValueSuffix));
        }
        expr_text = to_text(value.value());
      } else if (key == kOptionMaxBytes) {
        auto value = parse_option_value(arg, i, argc, argv);
        if (!value.has_value()) {
          return std::unexpected(std::string(kOptionMaxBytes) + std::string(kErrorOptionRequiresValueSuffix));
        }
        auto parsed = parse_size_value(value.value());
        if (!parsed) {
          return std::unexpected(parsed.error());
        }
        config.limits.max_bytes = parsed.value();
      } else if (key == kOptionMaxItems) {
        auto value = parse_option_value(arg, i, argc, argv);
        if (!value.has_value()) {
          return std::unexpected(std::string(kOptionMaxItems) + std::string(kErrorOptionRequiresValueSuffix));
        }
        auto parsed = parse_size_value(value.value());
        if (!parsed) {
          return std::unexpected(parsed.error());
        }
        config.limits.max_items = parsed.value();
      } else if (key == kOptionMaxDepth) {
        auto value = parse_option_value(arg, i, argc, argv);
        if (!value.has_value()) {
          return std::unexpected(std::string(kOptionMaxDepth) + std::string(kErrorOptionRequiresValueSuffix));
        }
        auto parsed = parse_int_value(value.value());
        if (!parsed) {
          return std::unexpected(parsed.error());
        }
        config.limits.max_depth = parsed.value();
      } else if (key == kOptionQuiet) {
        config.quiet = true;
      } else {
        return std::unexpected(std::string(kErrorUnknownOptionPrefix) + arg);
      }
    } else {
      if (config.command == Command::Select && !expr_text.has_value()) {
        expr_text = to_text(arg);
      } else {
        return std::unexpected(std::string(kErrorUnexpectedArgumentPrefix) + arg);
      }
    }
  }
  if (config.command == Command::Select) {
    if (!expr_text.has_value()) {
      return std::unexpected(std::string(kErrorMissingExpression));
    }
    auto parsed_expr = parse_expr(expr_text.value());
    if (!parsed_expr) {
      return std::unexpected(parsed_expr.error());
    }
    config.expression = parsed_expr.value();
  } else {
    if (expr_text.has_value()) {
      auto parsed_expr = parse_expr(expr_text.value());
      if (!parsed_expr) {
        return std::unexpected(parsed_expr.error());
      }
      config.expression = parsed_expr.value();
    } else {
      config.expression = Expr{};
    }
  }
  return config;
}

std::string usage() {
  return std::string(kUsageText);
}

}
