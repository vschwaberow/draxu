// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "util.hh"

#include <algorithm>
#include <cctype>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>

#include "consts.hh"
#include "text.hh"

namespace draxu {

bool add_will_overflow(std::size_t a, std::size_t b) {
  return b > 0 && a > std::numeric_limits<std::size_t>::max() - b;
}

ExitCode exit_code_from_reason(std::string_view reason) {
  std::string lowered(reason);
  std::transform(lowered.begin(), lowered.end(), lowered.begin(), [](unsigned char ch) {
    return static_cast<char>(std::tolower(ch));
  });
  if (lowered.find(kLimitToken) != std::string::npos || lowered.find(kDepthToken) != std::string::npos) {
    return ExitCode::LimitReached;
  }
  if (lowered.find(kParseToken) != std::string::npos || lowered.find(kInvalidToken) != std::string::npos ||
      lowered.find(kFormatToken) != std::string::npos) {
    return ExitCode::InputError;
  }
  return ExitCode::SystemError;
}

ExitCode exit_code_from_exception(const std::exception& ex) {
  return exit_code_from_reason(ex.what());
}

text_view exit_code_message(ExitCode code) {
  switch (code) {
    case ExitCode::Ok:
      return kExitMessageOk;
    case ExitCode::InputError:
      return kExitMessageInputError;
    case ExitCode::LimitReached:
      return kExitMessageLimitReached;
    case ExitCode::SystemError:
      return kExitMessageSystemError;
  }
  return kExitMessageUnknown;
}

}
