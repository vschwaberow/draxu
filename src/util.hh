// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <cstddef>
#include <expected>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

#include "text.hh"

namespace draxu {

enum class ExitCode { Ok = 0, InputError = 2, LimitReached = 4, SystemError = 5 };

bool add_will_overflow(std::size_t a, std::size_t b);

template <class T>
T clamp_max(T value, T ceiling) {
  return value > ceiling ? ceiling : value;
}

class finally {
 public:
  explicit finally(std::function<void()> fn) : fn_(std::move(fn)), active_(true) {}
  finally(const finally&) = delete;
  finally& operator=(const finally&) = delete;
  finally(finally&& other) noexcept : fn_(std::move(other.fn_)), active_(other.active_) {
    other.active_ = false;
  }
  finally& operator=(finally&& other) noexcept {
    if (this != &other) {
      run();
      fn_ = std::move(other.fn_);
      active_ = other.active_;
      other.active_ = false;
    }
    return *this;
  }
  ~finally() { run(); }

 private:
  void run() {
    if (active_ && fn_) {
      fn_();
      active_ = false;
    }
  }

  std::function<void()> fn_;
  bool active_;
};

ExitCode exit_code_from_reason(std::string_view reason);
ExitCode exit_code_from_exception(const std::exception& ex);
text_view exit_code_message(ExitCode code);

}
