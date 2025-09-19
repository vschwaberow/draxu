// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <iterator>
#include <sstream>
#include <string>

#include "cli.hh"
#include "expr.hh"
#include "pipeline.hh"
#include "text.hh"

namespace {

std::string temp_path(const std::string& suffix) {
  auto base = std::filesystem::temp_directory_path() / suffix;
  return base.string();
}

}

TEST(SelectJsonSmoke, ExtractNames) {
  auto input_path = temp_path("draxu_json_input.json");
  auto output_path = temp_path("draxu_json_output.ndjson");
  {
    std::ofstream input(input_path);
    input << "[{\"name\":\"Alice\"},{\"name\":\"Bob\"}]";
  }
  draxu::Config config;
  config.command = draxu::Command::Select;
  config.in_format = draxu::InFmt::Json;
  config.out_format = draxu::OutFmt::Ndjson;
  config.input = draxu::to_text(input_path);
  config.output = draxu::to_text(output_path);
  auto expr = draxu::parse_expr(u8".name");
  ASSERT_TRUE(expr.has_value());
  config.expression = expr.value();
  auto code = draxu::run(config);
  EXPECT_EQ(code, draxu::ExitCode::Ok);
  std::ifstream output(output_path);
  std::ostringstream oss;
  oss << output.rdbuf();
  std::string content = oss.str();
  EXPECT_EQ(content, "Alice\nBob\n");
  std::filesystem::remove(input_path);
  std::filesystem::remove(output_path);
}

