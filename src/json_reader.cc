// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "json_reader.hh"

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "consts.hh"
#include "limits.hh"
#include "text.hh"

namespace draxu {

namespace {

std::string dump_element_raw(const simdjson::dom::element& element) {
  return simdjson::minify(element);
}

void ensure_capacity(simdjson::dom::parser& parser, size_t capacity, size_t depth) {
  auto err = parser.allocate(capacity, depth);
  if (err) {
    throw std::runtime_error(simdjson::error_message(err));
  }
}

}  // namespace

JsonStream::JsonStream(std::istream& input, const Limits& limits, bool ndjson)
    : is_ndjson_(ndjson), index_(0), last_raw_item_(nullptr) {
  std::ostringstream oss;
  oss << input.rdbuf();
  buffer_ = oss.str();
  ensure_capacity(parser_, buffer_.size(), static_cast<std::size_t>(limits.max_depth));
  if (is_ndjson_) {
    prepare_from_ndjson();
  } else {
    prepare_from_json(limits);
  }
}

void JsonStream::prepare_from_json(const Limits& limits) {
  if (buffer_.empty()) {
    return;
  }
  simdjson::dom::parser scan_parser;
  ensure_capacity(scan_parser, buffer_.size(), static_cast<std::size_t>(limits.max_depth));
  simdjson::padded_string padded(buffer_);
  auto doc = scan_parser.parse(padded);
  auto root = doc.value();
  if (root.type() == simdjson::dom::element_type::ARRAY) {
    for (auto element : root.get_array()) {
      items_.push_back(dump_element_raw(element));
    }
  } else {
    items_.push_back(dump_element_raw(root));
  }
}

void JsonStream::prepare_from_ndjson() {
  std::string line;
  std::istringstream iss(buffer_);
  while (std::getline(iss, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (!line.empty()) {
      items_.push_back(line);
    }
  }
}

std::optional<simdjson::dom::element> JsonStream::next() {
  if (index_ >= items_.size()) {
    return std::nullopt;
  }
  storage_ = simdjson::padded_string(items_[index_]);
  last_raw_item_ = &items_[index_];
  last_text_cache_ = to_text(items_[index_]);
  auto doc = parser_.parse(storage_);
  auto element = doc.value();
  ++index_;
  return element;
}

text_view JsonStream::last_raw() const {
  if (last_raw_item_ == nullptr) {
    return kEmptyText;
  }
  return last_text_cache_;
}

std::optional<text> get_dot_path(const simdjson::dom::element& element,
                                 const std::vector<std::string>& segments) {
  if (segments.empty()) {
    return element_to_plain(element);
  }
  std::string pointer;
  for (const auto& segment : segments) {
    if (segment.empty()) {
      continue;
    }
    pointer.push_back('/');
    if (segment.front() == '[' && segment.back() == ']') {
      pointer.append(segment.begin() + 1, segment.end() - 1);
    } else {
      pointer.append(segment);
    }
  }
  auto target = element.at_pointer(pointer);
  if (target.error()) {
    return std::nullopt;
  }
  return element_to_plain(target.value());
}

std::optional<text> element_to_plain(const simdjson::dom::element& element) {
  switch (element.type()) {
    case simdjson::dom::element_type::STRING: {
      auto s = element.get_string();
      if (s.error()) {
        return std::nullopt;
      }
      return to_text(s.value());
    }
    case simdjson::dom::element_type::INT64: {
      auto v = element.get_int64();
      if (v.error()) {
        return std::nullopt;
      }
      return to_text(std::to_string(v.value()));
    }
    case simdjson::dom::element_type::UINT64: {
      auto v = element.get_uint64();
      if (v.error()) {
        return std::nullopt;
      }
      return to_text(std::to_string(v.value()));
    }
    case simdjson::dom::element_type::DOUBLE: {
      auto v = element.get_double();
      if (v.error()) {
        return std::nullopt;
      }
      return to_text(std::to_string(v.value()));
    }
    case simdjson::dom::element_type::BOOL: {
      auto v = element.get_bool();
      if (v.error()) {
        return std::nullopt;
      }
      return v.value() ? text(kLiteralTrue) : text(kLiteralFalse);
    }
    case simdjson::dom::element_type::NULL_VALUE:
      return text(kLiteralNull);
    default:
      return to_text(dump_element_raw(element));
  }
}

}
