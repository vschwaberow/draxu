// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "limits.hh"

#include "consts.hh"

#include <cstddef>
#include <stdexcept>
#include <string>

namespace draxu {

CountingStreamBuf::CountingStreamBuf(std::streambuf* inner, std::size_t ceiling)
    : inner_(inner), ceiling_(ceiling), consumed_(0) {}

CountingStreamBuf::int_type CountingStreamBuf::underflow() {
  return inner_->sgetc();
}

CountingStreamBuf::int_type CountingStreamBuf::uflow() {
  auto ch = inner_->sbumpc();
  if (ch != traits_type::eof()) {
    track(1);
  }
  return ch;
}

std::streamsize CountingStreamBuf::xsgetn(char* buffer, std::streamsize length) {
  auto count = inner_->sgetn(buffer, length);
  if (count > 0) {
    track(static_cast<std::size_t>(count));
  }
  return count;
}

void CountingStreamBuf::track(std::size_t count) {
  if (count == 0) {
    return;
  }
  if (consumed_ > ceiling_ - count) {
    throw LimitError(std::string(kErrorByteLimitExceeded));
  }
  consumed_ += count;
}

void ItemCounter::increment() {
  if (seen_ >= ceiling_) {
    throw LimitError(std::string(kErrorItemLimitExceeded));
  }
  ++seen_;
}

}
