// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "writer.hh"

#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "consts.hh"
#include "text.hh"

namespace draxu {

Writer::Writer(std::ostream& output, OutFmt format) : output_(output), format_(format) {}

void Writer::write_json_text(text_view json) {
  if (format_ == OutFmt::Json) {
    json_items_.emplace_back(json);
  } else if (format_ == OutFmt::Ndjson) {
    output_ << to_std_string(json) << '\n';
  } else {
    csv_rows_.push_back({text(json)});
  }
}

void Writer::write_plain(text_view value) {
  if (format_ == OutFmt::Json) {
    json_items_.push_back(quote_string(value));
  } else if (format_ == OutFmt::Ndjson) {
    output_ << to_std_string(value) << '\n';
  } else {
    csv_rows_.push_back({text(value)});
  }
}

void Writer::write_csv_row(const std::vector<text>& columns) {
  if (format_ == OutFmt::Csv) {
    csv_rows_.push_back(columns);
  } else if (format_ == OutFmt::Json) {
    text json{kJsonArrayOpen};
    for (std::size_t i = 0; i < columns.size(); ++i) {
      if (i > 0) {
        json.push_back(static_cast<char_t>(','));
      }
      text quoted = quote_string(columns[i]);
      json.append(quoted);
    }
    json.push_back(static_cast<char_t>(kJsonArrayClose.front()));
    json_items_.push_back(std::move(json));
  } else {
    text json{kJsonArrayOpen};
    for (std::size_t i = 0; i < columns.size(); ++i) {
      if (i > 0) {
        json.push_back(static_cast<char_t>(','));
      }
      text quoted = quote_string(columns[i]);
      json.append(quoted);
    }
    json.push_back(static_cast<char_t>(kJsonArrayClose.front()));
    output_ << to_std_string(json) << '\n';
  }
}

void Writer::flush() {
  if (format_ == OutFmt::Json) {
    output_ << '[';
    for (std::size_t i = 0; i < json_items_.size(); ++i) {
      if (i > 0) {
        output_ << ',';
      }
      output_ << to_std_string(json_items_[i]);
    }
    output_ << ']';
    if (!json_items_.empty()) {
      output_ << '\n';
    }
  } else if (format_ == OutFmt::Csv) {
    write_csv_buffer();
  }
}

text Writer::quote_string(text_view value) {
  text out;
  out.reserve(value.size() + 2);
  out.push_back(static_cast<char_t>('"'));
  for (char_t ch : value) {
    switch (ch) {
      case u8'\\':
        out.append(kJsonEscapeBackslash);
        break;
      case u8'"':
        out.append(kJsonEscapeQuote);
        break;
      case u8'\n':
        out.append(kJsonEscapeLineFeed);
        break;
      case u8'\r':
        out.append(kJsonEscapeCarriageReturn);
        break;
      case u8'\t':
        out.append(kJsonEscapeTab);
        break;
      default:
        out.push_back(ch);
        break;
    }
  }
  out.push_back(static_cast<char_t>('"'));
  return out;
}

void Writer::write_csv_buffer() {
  for (const auto& row : csv_rows_) {
    for (std::size_t i = 0; i < row.size(); ++i) {
      if (i > 0) {
        output_ << kCsvDelimiterComma;
      }
      const auto& field = row[i];
      std::string field_utf8 = to_std_string(field);
      bool quote = field_utf8.find_first_of(kCsvQuoteTriggerCharacters) != std::string::npos;
      if (quote) {
        output_ << '"';
        for (char ch : field_utf8) {
          if (ch == '"') {
            output_ << '"';
          }
          output_ << ch;
        }
        output_ << '"';
      } else {
        output_ << field_utf8;
      }
    }
    output_ << '\n';
  }
}

}
