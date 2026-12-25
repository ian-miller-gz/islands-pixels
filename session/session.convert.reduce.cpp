// SPDX-License-Identifier: AGPL-3.0-or-later
#include <optional>
#include <utility>

#include "session.convert.internal.hpp"
#include "session.documents.hpp"

namespace {
using namespace PIXELS;
using SESSION::CONVERT::Making;
namespace REDUCE = CONVERT::REDUCE;

constexpr Whole ROWS = 16;

struct Reducing {
  REDUCE::Choice choice;
  std::optional<REDUCE::Work> work;
};

auto turned(Reducing &reducing, Making &making) -> Flag {
  auto &[choice, work] = reducing;
  if (!work) work = REDUCE::begin(std::move(making.flat), choice);
  if (!REDUCE::turn(*work, ::ROWS)) return false;
  making.made =
    PIXELS::CONVERT::picture(REDUCE::done(*work), making.picture.palette);
  work.reset();
  return true;
}

}  // namespace

auto PIXELS::SESSION::CONVERT::reduce(
  Whole document, const PIXELS::CONVERT::REDUCE::Choice &choice,
  const String &unnamed) -> Answer {
  if (!DOCUMENTS::GET::stands(document)) return ABSENT;
  const PICTURE::Size size = DOCUMENTS::GET::picture(document).size;
  if (choice.sides.w > size.w || choice.sides.h > size.h) return LARGER;
  return ask(
    document, unnamed,
    [reducing = Reducing{choice, {}}](Making &making) mutable {
      return ::turned(reducing, making);
    });
}
