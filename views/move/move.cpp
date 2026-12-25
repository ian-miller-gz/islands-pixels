// SPDX-License-Identifier: AGPL-3.0-or-later
#include "move.hpp"

#include <string_view>

#include "../../session.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

const Flag filed = ROSTER::offer(
  ROSTER::Tool{
    .name = MOVE::NAME,
    .button = "tool.move",
    .page = "move.options",
    .key = {.area = MOVE::AREA, .act = "Move", .chord = {.code = Whole('V')}}});

}  // namespace

auto PIXELS::VIEWS::MOVE::choice() -> Choice & {
  static Choice one;
  return one;
}

auto PIXELS::VIEWS::MOVE::handed() -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == NAME;
}

auto PIXELS::VIEWS::MOVE::lift(Flag copy) -> MOVING::Lift {
  if (!handed()) return {.copy = copy};
  return {.copy = copy, .outline = choice().outline, .cover = choice().cover};
}

auto PIXELS::VIEWS::MOVE::able(Whole document) -> Flag {
  if (document == 0) return false;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  return picture.piece || picture.selection || (handed() && !choice().outline);
}
