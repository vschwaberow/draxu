// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <istream>
#include <optional>
#include <simdjson.h>
#include <string>
#include <string_view>
#include <vector>

#include "limits.hh"
#include "text.hh"

namespace draxu {

class JsonStream {
 public:
  JsonStream(std::istream& input, const Limits& limits, bool ndjson);
  std::optional<simdjson::dom::element> next();
  text_view last_raw() const;

 private:
  void prepare_from_json(const Limits& limits);
  void prepare_from_ndjson();

  std::string buffer_;
  bool is_ndjson_;
  std::vector<std::string> items_;
  std::size_t index_;
  const std::string* last_raw_item_;
  text last_text_cache_;
  simdjson::dom::parser parser_;
  simdjson::padded_string storage_;
};

std::optional<text> get_dot_path(const simdjson::dom::element& element,
                                 const std::vector<std::string>& segments);
std::optional<text> element_to_plain(const simdjson::dom::element& element);

}
