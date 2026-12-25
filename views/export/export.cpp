// SPDX-License-Identifier: AGPL-3.0-or-later
#include "export.hpp"

#include <algorithm>

#include "../../export.hpp"
#include "../../text.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SCALE = "export.scale", SIZE = "export.size";
constexpr Whole SHOWN = 141;

void scaled(GUI::Handle page) {
  auto &[document, folder, name, scale] = VIEWS::EXPORT::standing();
  const PICTURE::Size size = DOCUMENTS::GET::picture(document).size;
  const auto most = Integer(PIXELS::EXPORT::PNG::most(size));
  scale = Whole(
    std::clamp<Integer>(NUMBER::given(page, ::SCALE, Integer(scale)), 1, most));
  NUMBER::write(page, {::SCALE, Integer(scale), 1, most});
  GUI::set(
    page, ::SIZE,
    GUI::Text{PIXELS::TEXT::fill(
      "canvas.size",
      {std::to_string(size.w * scale), std::to_string(size.h * scale)})});
}

void opened() {
  const Whole document = VIEWS::EXPORT::standing().document;
  if (document != DOCUMENTS::GET::front())
    VIEWS::EXPORT::standing() = VIEWS::EXPORT::begun(DOCUMENTS::GET::front());
}

void turned() {
  if (VIEWS::EXPORT::standing().document != DOCUMENTS::GET::front()) ::opened();
  if (VIEWS::EXPORT::standing().document == 0) return RAISED::lower();
  const GUI::Handle page = RAISED::GET::page();
  VIEWS::EXPORT::path(page);
  ::scaled(page);
  VIEWS::EXPORT::write(page);
}

void answered() {
  VIEWS::EXPORT::chosen();
  VIEWS::EXPORT::landed();
}

auto left(RAISED::Leaving) -> Flag {
  VIEWS::EXPORT::standing() = {};
  return true;
}

const Flag filed = RAISED::offer(
                     {.name = VIEWS::EXPORT::NAME,
                      .panel = "export.window",
                      .title = "export.title",
                      .first = "export.folder",
                      .call = VIEWS::EXPORT::WRITE,
                      .opened = ::opened,
                      .turn = ::turned,
                      .leaving = ::left}) &&
                   VIEWS::offer(
                     Turn{
                       .name = VIEWS::EXPORT::NAME,
                       .stage = TURN,
                       .rank = ::SHOWN,
                       .turn = ::answered});

}  // namespace

auto PIXELS::VIEWS::EXPORT::standing() -> Standing & {
  static Standing standing;
  return standing;
}

auto PIXELS::VIEWS::EXPORT::stands() -> Flag {
  return String(RAISED::GET::standing()) == NAME;
}
