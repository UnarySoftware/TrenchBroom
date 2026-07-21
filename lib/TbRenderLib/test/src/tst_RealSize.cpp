/*
 Copyright (C) 2010 Kristian Duske

 This file is part of TrenchBroom.

 TrenchBroom is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 TrenchBroom is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with TrenchBroom. If not, see <http://www.gnu.org/licenses/>.
 */

#include "render/RealSize.h"

#include <string>
#include <tuple>

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

namespace tb::render
{

TEST_CASE("formatRealSize")
{
  using T = std::tuple<double, double, std::string>;

  const auto [units, centimetersPerUnit, expected] = GENERATE(
    values<T>({
      {0.0, 2.54, "0 cm"},
      {1.0, 2.54, "2.5 cm"},
      {32.0, 2.54, "81.3 cm"},
      {72.0, 2.54, "1.83 m"},
      {-72.0, 2.54, "-1.83 m"},
      {1024.0, 2.54, "26.01 m"},
      {100.0, 1.0, "1 m"},
      {50.0, 1.0, "50 cm"},
      {64.0, 3.125, "2 m"},
    }));

  CAPTURE(units, centimetersPerUnit);

  CHECK(formatRealSize(units, centimetersPerUnit) == expected);
}

} // namespace tb::render
