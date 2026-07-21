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

#include <fmt/format.h>

#include <cmath>

namespace tb::render
{
namespace
{

std::string dropTrailingZeros(std::string str)
{
  if (str.find('.') != std::string::npos)
  {
    str.erase(str.find_last_not_of('0') + 1);
    if (str.back() == '.')
    {
      str.pop_back();
    }
  }
  return str;
}

} // namespace

std::string formatRealSize(const double units, const double centimetersPerUnit)
{
  const auto centimeters = units * centimetersPerUnit;
  return std::abs(centimeters) < 100.0
           ? dropTrailingZeros(fmt::format("{:.1f}", centimeters)) + " cm"
           : dropTrailingZeros(fmt::format("{:.2f}", centimeters / 100.0)) + " m";
}

} // namespace tb::render
