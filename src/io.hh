// SPDX-FileCopyrightText: (C) 2025 Volker Schwaberow <volker@schwaberow.de>
// SPDX-License-Identifier: MIT
// SPDX-ProjectName: draxu

#pragma once

#include <memory>
#include <ostream>
#include <string>

#include "limits.hh"
#include "text.hh"

namespace draxu {

std::unique_ptr<std::istream> open_input(text_view path, const Limits& limits);
std::unique_ptr<std::ostream> open_output(text_view path);

}
