// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <cstddef>
#include <istream>
#include <stdexcept>
#include <streambuf>
#include <string>

namespace draxu {

struct Limits {
  std::size_t max_bytes = 8 * 1024 * 1024;
  std::size_t max_items = 1000000;
  int max_depth = 64;
};

class CountingStreamBuf : public std::streambuf {
 public:
  CountingStreamBuf(std::streambuf* inner, std::size_t ceiling);

 protected:
  int_type underflow() override;
  int_type uflow() override;
  std::streamsize xsgetn(char* buffer, std::streamsize length) override;

 private:
  void track(std::size_t count);

  std::streambuf* inner_;
  std::size_t ceiling_;
  std::size_t consumed_;
};

class ItemCounter {
 public:
  explicit ItemCounter(std::size_t ceiling) : ceiling_(ceiling), seen_(0) {}
  void increment();

 private:
  std::size_t ceiling_;
  std::size_t seen_;
};

class LimitError : public std::runtime_error {
 public:
  explicit LimitError(const std::string& message) : std::runtime_error(message) {}
};

}
