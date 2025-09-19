// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "cli.hh"
#include "consts.hh"
#include "text.hh"
#include "pipeline.hh"
#include "util.hh"

#include <print>
#include <string>

int main(int argc, char* argv[]) {
  auto config_result = draxu::parse_args(argc, argv);
  if (!config_result) {
    std::string message = config_result.error();
    if (message == draxu::usage()) {
      std::print("{}", message);
      return static_cast<int>(draxu::ExitCode::Ok);
    }
    std::println(stderr, "{}", message);
    return static_cast<int>(draxu::ExitCode::InputError);
  }
  auto config = config_result.value();
  if (config.show_version) {
    std::println("{} {} {}", draxu::to_std_string(draxu::kToolName),
                 draxu::to_std_string(draxu::kVersion),
                 draxu::to_std_string(draxu::kCopyright));
    return static_cast<int>(draxu::ExitCode::Ok);
  }
  auto code = draxu::run(config);
  if (code != draxu::ExitCode::Ok && !config.quiet) {
    std::println(stderr, "{}", draxu::to_std_string(draxu::exit_code_message(code)));
  }
  return static_cast<int>(code);
}
