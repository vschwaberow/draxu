// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace draxu {

using char_t = char8_t;
using text = std::u8string;
using text_view = std::u8string_view;

inline constexpr text_view kEmptyText{};

inline std::string to_std_string(text_view value) {
  return std::string(reinterpret_cast<const char*>(value.data()), value.size());
}

inline text to_text(std::string_view value) {
  text result;
  result.reserve(value.size());
  for (char ch : value) {
    result.push_back(static_cast<char_t>(ch));
  }
  return result;
}

inline text to_text(const std::vector<std::string>& values) {
  text result;
  for (const auto& entry : values) {
    for (char ch : entry) {
      result.push_back(static_cast<char_t>(ch));
    }
  }
  return result;
}

inline text concat(text_view lhs, text_view rhs) {
  text result;
  result.reserve(lhs.size() + rhs.size());
  result.append(lhs);
  result.append(rhs);
  return result;
}

inline text_view text_view_from_string_view(std::string_view value) {
  return text_view(reinterpret_cast<const char_t*>(value.data()), value.size());
}

inline std::string_view string_view_from_text_view(text_view value) {
  return std::string_view(reinterpret_cast<const char*>(value.data()), value.size());
}

}  // namespace draxu
