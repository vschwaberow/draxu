// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include <filesystem>
#include <fstream>
#include <sstream>
#include <gtest/gtest.h>
#include <iterator>
#include <string>

#include "cli.hh"
#include "pipeline.hh"
#include "text.hh"

namespace {

std::string temp_path(const std::string& suffix) {
  auto base = std::filesystem::temp_directory_path() / suffix;
  return base.string();
}

std::string read_file(const std::string& path) {
  std::ifstream input(path);
  std::ostringstream oss;
  oss << input.rdbuf();
  return oss.str();
}

}

TEST(ConvertSmoke, CsvToJsonArray) {
  auto input_path = temp_path("draxu_convert_csv.csv");
  auto output_path = temp_path("draxu_convert_json.json");
  {
    std::ofstream input(input_path);
    input << "alice,10\n";
    input << "bob,20\n";
  }
  draxu::Config config;
  config.command = draxu::Command::Convert;
  config.in_format = draxu::InFmt::Csv;
  config.out_format = draxu::OutFmt::Json;
  config.input = draxu::to_text(input_path);
  config.output = draxu::to_text(output_path);
  auto code = draxu::run(config);
  EXPECT_EQ(code, draxu::ExitCode::Ok);
  EXPECT_EQ(read_file(output_path), "[[\"alice\",\"10\"],[\"bob\",\"20\"]]\n");
  std::filesystem::remove(input_path);
  std::filesystem::remove(output_path);
}

TEST(ConvertSmoke, JsonToNdjson) {
  auto input_path = temp_path("draxu_convert_json_input.json");
  auto output_path = temp_path("draxu_convert_json_output.ndjson");
  {
    std::ofstream input(input_path);
    input << "[{\"score\":1},{\"score\":2}]";
  }
  draxu::Config config;
  config.command = draxu::Command::Convert;
  config.in_format = draxu::InFmt::Json;
  config.out_format = draxu::OutFmt::Ndjson;
  config.input = draxu::to_text(input_path);
  config.output = draxu::to_text(output_path);
  auto code = draxu::run(config);
  EXPECT_EQ(code, draxu::ExitCode::Ok);
  EXPECT_EQ(read_file(output_path), "{\"score\":1}\n{\"score\":2}\n");
  std::filesystem::remove(input_path);
  std::filesystem::remove(output_path);
}

TEST(ConvertSmoke, NdjsonToCsv) {
  auto input_path = temp_path("draxu_convert_ndjson.ndjson");
  auto output_path = temp_path("draxu_convert_csv.csv");
  {
    std::ofstream input(input_path);
    input << "\"Alice\"\n";
    input << "\"Bob\"\n";
  }
  draxu::Config config;
  config.command = draxu::Command::Convert;
  config.in_format = draxu::InFmt::Ndjson;
  config.out_format = draxu::OutFmt::Csv;
  config.input = draxu::to_text(input_path);
  config.output = draxu::to_text(output_path);
  auto code = draxu::run(config);
  EXPECT_EQ(code, draxu::ExitCode::Ok);
  EXPECT_EQ(read_file(output_path), "Alice\nBob\n");
  std::filesystem::remove(input_path);
  std::filesystem::remove(output_path);
}
