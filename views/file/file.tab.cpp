// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "file.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace KEPT = SESSION::FILING;

auto titled(Whole document) -> String {
  const String name = KEPT::GET::name(document);
  if (!KEPT::GET::unsaved(document)) return name;
  return PIXELS::TEXT::fill("tab.unsaved", {name});
}

void called() {
  static Whole read = NONE;
  const Whole now = PIXELS::TEXT::GET::generation();
  if (std::exchange(read, now) != now)
    KEPT::unnamed(PIXELS::TEXT::get("picture.untitled"));
}

const Flag filed = [] {
  REGIONS::named(::titled);
  REGIONS::crossed(LEAVING::close);
  LEAVING::hold(FILING::save);
  return VIEWS::offer(
    Turn{.name = "file.tab", .stage = HEAD, .turn = ::called});
}();

}  // namespace
