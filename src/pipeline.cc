// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#include "pipeline.hh"

#include <exception>
#include <stdexcept>
#include <string>

#include "csv_reader.hh"
#include "consts.hh"
#include "expr.hh"
#include "io.hh"
#include "json_reader.hh"
#include "limits.hh"
#include "writer.hh"

namespace draxu {

namespace {

void handle_select_json(JsonStream& stream, const Config& config, Writer& writer, ItemCounter& counter) {
  while (auto element = stream.next()) {
    counter.increment();
    if (config.expression.kind == ExprKind::Pass) {
      if (config.out_format == OutFmt::Csv) {
        auto plain = element_to_plain(element.value());
        if (plain.has_value()) {
          writer.write_plain(plain.value());
        } else {
          writer.write_json_text(stream.last_raw());
        }
      } else {
        writer.write_json_text(stream.last_raw());
      }
      continue;
    }
    auto value = eval_json(element.value(), config.expression);
    if (value.has_value()) {
      writer.write_plain(value.value());
    }
  }
}

void handle_select_csv(CsvStream& stream, const Config& config, Writer& writer, ItemCounter& counter) {
  if (config.expression.kind != ExprKind::CsvIndex && config.expression.kind != ExprKind::Pass) {
    throw std::runtime_error(std::string(kErrorTabularExpression));
  }
  while (auto row = stream.next()) {
    counter.increment();
    if (config.expression.kind == ExprKind::Pass) {
      writer.write_csv_row(row.value().columns);
      continue;
    }
    auto value = eval_csv(row.value(), config.expression);
    if (value.has_value()) {
      writer.write_plain(value.value());
    }
  }
}

void handle_convert_json(JsonStream& stream, const Config& config, Writer& writer, ItemCounter& counter) {
  while (auto element = stream.next()) {
    counter.increment();
    if (config.expression.kind == ExprKind::Pass) {
      if (config.out_format == OutFmt::Csv) {
        auto plain = element_to_plain(element.value());
        if (plain.has_value()) {
          writer.write_plain(plain.value());
        } else {
          writer.write_json_text(stream.last_raw());
        }
      } else {
        writer.write_json_text(stream.last_raw());
      }
    } else {
      auto value = eval_json(element.value(), config.expression);
      if (value.has_value()) {
        writer.write_plain(value.value());
      }
    }
  }
}

void handle_convert_csv(CsvStream& stream, const Config& config, Writer& writer, ItemCounter& counter) {
  while (auto row = stream.next()) {
    counter.increment();
    if (config.expression.kind == ExprKind::Pass) {
      writer.write_csv_row(row.value().columns);
    } else {
      if (config.expression.kind != ExprKind::CsvIndex) {
        throw std::runtime_error(std::string(kErrorTabularExpression));
      }
      auto value = eval_csv(row.value(), config.expression);
      if (value.has_value()) {
        writer.write_plain(value.value());
      }
    }
  }
}

}

ExitCode run(const Config& config) {
  try {
    auto input = open_input(config.input, config.limits);
    auto output = open_output(config.output);
    Writer writer(*output, config.out_format);
    ItemCounter counter(config.limits.max_items);
    if (config.in_format == InFmt::Json || config.in_format == InFmt::Ndjson) {
      bool ndjson = config.in_format == InFmt::Ndjson;
      JsonStream stream(*input, config.limits, ndjson);
      if (config.command == Command::Select) {
        handle_select_json(stream, config, writer, counter);
      } else {
        handle_convert_json(stream, config, writer, counter);
      }
    } else {
      char delimiter = config.in_format == InFmt::Tsv ? '\t' : ',';
      CsvStream stream(*input, config.limits, delimiter);
      if (config.command == Command::Select) {
        handle_select_csv(stream, config, writer, counter);
      } else {
        handle_convert_csv(stream, config, writer, counter);
      }
    }
    writer.flush();
    return ExitCode::Ok;
  } catch (const LimitError&) {
    return ExitCode::LimitReached;
  } catch (const std::exception& ex) {
    return exit_code_from_exception(ex);
  }
}

}
