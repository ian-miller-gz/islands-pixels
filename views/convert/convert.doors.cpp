// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../text.hpp"
#include "convert.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using namespace PIXELS::VIEWS::CONVERT;

constexpr STRING::Hot UNNAMED = "picture.untitled";
constexpr RAISED::Control DOORS[] = {
  {"pixels", "door.file"}, {"pixels", "door.picture"}};
constexpr Whole FILED = 140, REDUCED = 240;

Door standing = IMPORT;

auto raised(Door door) -> Flag {
  ::standing = door;
  RAISED::raise(NAME, ::DOORS[door]);
  return std::string_view(RAISED::GET::standing()) == NAME;
}

void imported() {
  if (!MAKER::GET::image().read) MAKER::let();
  const Flag bare =
    MAKER::GET::image().number == 0 && MAKER::GET::reading() != MAKER::READING;
  if (::raised(IMPORT) && bare) choose();
}

auto able() -> Flag { return SESSION::DOCUMENTS::GET::front() != 0; }

const Flag filed = MENU::offer(
                     {.menu = "file",
                      .id = "convert.import",
                      .rank = ::FILED,
                      .act = ::imported}) &&
                   MENU::offer(
                     {.menu = "picture",
                      .id = "convert.reduce",
                      .rank = ::REDUCED,
                      .act = VIEWS::CONVERT::reduce,
                      .able = ::able});

}  // namespace

auto PIXELS::VIEWS::CONVERT::door() -> Door { return ::standing; }

void PIXELS::VIEWS::CONVERT::import(const String &path) {
  if (std::string_view(RAISED::GET::standing()) != NAME)
    static_cast<void>(::raised(IMPORT));
  MAKER::open(path);
}

void PIXELS::VIEWS::CONVERT::reduce() {
  if (!::able() || !::raised(REDUCE)) return;
  MAKER::let();
  MAKER::take(SESSION::DOCUMENTS::GET::front(), PIXELS::TEXT::get(::UNNAMED));
}
