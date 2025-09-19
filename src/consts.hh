// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <string_view>

#include "text.hh"

namespace draxu {

inline constexpr text_view kToolName = u8"draxu";
inline constexpr text_view kVersion = u8"0.1.0";
inline constexpr text_view kAuthor = u8"Volker Schwaberow";
inline constexpr text_view kCopyright = u8"(C) 2025 Volker Schwaberow";

inline constexpr std::string_view kCommandSelect = "select";
inline constexpr std::string_view kCommandConvert = "convert";

inline constexpr std::string_view kFormatJson = "json";
inline constexpr std::string_view kFormatNdjson = "ndjson";
inline constexpr std::string_view kFormatCsv = "csv";
inline constexpr std::string_view kFormatTsv = "tsv";

inline constexpr std::string_view kOptionVersionLong = "--version";
inline constexpr std::string_view kOptionVersionShort = "-V";
inline constexpr std::string_view kOptionHelp = "--help";
inline constexpr std::string_view kOptionInput = "--input";
inline constexpr std::string_view kOptionOutput = "--output";
inline constexpr std::string_view kOptionInFormat = "--in-format";
inline constexpr std::string_view kOptionOutFormat = "--out-format";
inline constexpr std::string_view kOptionExpr = "--expr";
inline constexpr std::string_view kOptionMaxBytes = "--max-bytes";
inline constexpr std::string_view kOptionMaxItems = "--max-items";
inline constexpr std::string_view kOptionMaxDepth = "--max-depth";
inline constexpr std::string_view kOptionQuiet = "--quiet";

inline constexpr std::string_view kDefaultStreamToken = "-";
inline constexpr text_view kDefaultStreamTokenText = u8"-";

inline constexpr std::string_view kErrorMissingCommandPrefix = "missing command\n";
inline constexpr std::string_view kErrorUnknownCommandPrefix = "unknown command: ";
inline constexpr std::string_view kErrorUnknownInputFormatPrefix = "unknown input format: ";
inline constexpr std::string_view kErrorUnknownOutputFormatPrefix = "unknown output format: ";
inline constexpr std::string_view kErrorInvalidNumericPrefix = "invalid numeric value: ";
inline constexpr std::string_view kErrorOptionRequiresValueSuffix = " requires a value";
inline constexpr std::string_view kErrorUnexpectedArgumentPrefix = "unexpected positional argument: ";
inline constexpr std::string_view kErrorUnknownOptionPrefix = "unknown option: ";
inline constexpr std::string_view kErrorMissingExpression = "select command requires an expression";
inline constexpr std::string_view kErrorInvalidDotPathSyntax = "invalid dot path syntax";
inline constexpr std::string_view kErrorUnterminatedIndexSegment = "unterminated index segment";
inline constexpr std::string_view kErrorDotPathMissingDot = "expression must start with a dot";
inline constexpr std::string_view kErrorTabularExpression = "expression incompatible with tabular input";
inline constexpr std::string_view kErrorByteLimitExceeded = "byte limit exceeded";
inline constexpr std::string_view kErrorItemLimitExceeded = "item limit exceeded";

inline constexpr std::string_view kUsageText =
    "Usage: draxu <command> [options]\n"
    "Commands:\n  select       Apply an expression to each record\n  convert      Re-emit records in a new format\n"
    "Options:\n  --input PATH        Source file or '-' for stdin\n"
    "  --output PATH       Destination file or '-' for stdout\n"
    "  --in-format FMT     json|ndjson|csv|tsv\n"
    "  --out-format FMT    json|ndjson|csv\n"
    "  --expr EXPR         Dot path or index expression\n"
    "  --max-bytes N       Maximum bytes accepted\n"
    "  --max-items N       Maximum items processed\n"
    "  --max-depth N       Maximum JSON depth\n"
    "  --version           Show version information and exit\n"
    "  --quiet             Suppress diagnostics\n";

inline constexpr std::string_view kWhitespaceCharacters = " \t\n\r";
inline constexpr std::string_view kDotLiteral = ".";
inline constexpr std::string_view kJsonPointerIndexPrefix = "[";
inline constexpr std::string_view kJsonPointerIndexSuffix = "]";

inline constexpr text_view kLiteralTrue = u8"true";
inline constexpr text_view kLiteralFalse = u8"false";
inline constexpr text_view kLiteralNull = u8"null";
inline constexpr text_view kJsonArrayOpen = u8"[";
inline constexpr text_view kJsonArrayClose = u8"]";
inline constexpr text_view kJsonEscapeBackslash = u8"\\\\";
inline constexpr text_view kJsonEscapeQuote = u8"\\\"";
inline constexpr text_view kJsonEscapeLineFeed = u8"\\n";
inline constexpr text_view kJsonEscapeCarriageReturn = u8"\\r";
inline constexpr text_view kJsonEscapeTab = u8"\\t";

inline constexpr std::string_view kCsvQuoteTriggerCharacters = ",\"\n\r";

inline constexpr std::string_view kLimitToken = "limit";
inline constexpr std::string_view kDepthToken = "depth";
inline constexpr std::string_view kParseToken = "parse";
inline constexpr std::string_view kInvalidToken = "invalid";
inline constexpr std::string_view kFormatToken = "format";

inline constexpr text_view kExitMessageUnknown = u8"unknown";
inline constexpr text_view kExitMessageOk = u8"ok";
inline constexpr text_view kExitMessageInputError = u8"input error";
inline constexpr text_view kExitMessageLimitReached = u8"limit reached";
inline constexpr text_view kExitMessageSystemError = u8"system error";

inline constexpr std::string_view kCsvDelimiterComma = ",";

}  // namespace draxu
