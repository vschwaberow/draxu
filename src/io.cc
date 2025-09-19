// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "io.hh"

#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "consts.hh"
#include "limits.hh"
#include "text.hh"

namespace draxu {

namespace {

class InputHandle : public std::istream {
 public:
  InputHandle(std::unique_ptr<std::istream> owned, std::size_t limit)
      : std::istream(nullptr), owned_(std::move(owned)), counting_(owned_->rdbuf(), limit) {
    rdbuf(&counting_);
  }

  InputHandle(std::istream& view, std::size_t limit)
      : std::istream(nullptr), counting_(view.rdbuf(), limit) {
    rdbuf(&counting_);
  }

 private:
  std::unique_ptr<std::istream> owned_;
  CountingStreamBuf counting_;
};

class OutputHandle : public std::ostream {
 public:
  explicit OutputHandle(std::unique_ptr<std::ostream> owned)
      : std::ostream(nullptr), owned_(std::move(owned)) {
    rdbuf(owned_->rdbuf());
  }

  explicit OutputHandle(std::ostream& view) : std::ostream(view.rdbuf()), view_(&view) {}

 private:
  std::unique_ptr<std::ostream> owned_;
  std::ostream* view_ = nullptr;
};

std::unique_ptr<std::ifstream> open_file_for_read(const std::string& path) {
  auto file = std::make_unique<std::ifstream>(path, std::ios::binary);
  file->exceptions(std::ios::badbit | std::ios::failbit);
  return file;
}

std::unique_ptr<std::ofstream> open_file_for_write(const std::string& path) {
  auto file = std::make_unique<std::ofstream>(path, std::ios::binary | std::ios::trunc);
  file->exceptions(std::ios::badbit | std::ios::failbit);
  return file;
}

}

std::unique_ptr<std::istream> open_input(text_view path, const Limits& limits) {
  if (path.empty() || path == kDefaultStreamTokenText) {
    return std::make_unique<InputHandle>(std::cin, limits.max_bytes);
  }
  auto file = open_file_for_read(to_std_string(path));
  return std::make_unique<InputHandle>(std::unique_ptr<std::istream>(file.release()), limits.max_bytes);
}

std::unique_ptr<std::ostream> open_output(text_view path) {
  if (path.empty() || path == kDefaultStreamTokenText) {
    return std::make_unique<OutputHandle>(std::cout);
  }
  auto file = open_file_for_write(to_std_string(path));
  return std::make_unique<OutputHandle>(std::unique_ptr<std::ostream>(file.release()));
}

}
