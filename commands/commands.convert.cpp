// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <limits>

#include "../session.hpp"
#include "../text.hpp"
#include "../tools.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "converted", UNNAMED = "picture.untitled";

auto stands() -> Flag { return VIEWS::CONVERSION::GET::told().working; }

auto worn(const PICTURE::Picture &picture) -> String {
  const Whole swatches = picture.palette.swatches.size();
  TOOLS::WORN::Work work = TOOLS::WORN::begin(picture);
  static_cast<void>(TOOLS::WORN::turn(work, std::numeric_limits<Whole>::max()));
  if (TOOLS::WORN::over(work))
    return std::format(
      "colours over {} palette {} worn unread", PALETTE::MOST, swatches);
  const Whole held = Whole(
    std::ranges::count_if(
      TOOLS::WORN::done(work), [&](const PALETTE::Swatch &one) {
        return PALETTE::found(picture.palette, PALETTE::colour(one), NONE) !=
               NONE;
      }));
  return std::format(
    "colours {} palette {} worn {}", work.colours, swatches, held);
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[document, origin, picture, history] =
    DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "converted document {} {} picture {}x{} layers {} {} edits {} "
      "digest {:08x} working {}",
      document, origin.name.empty() ? TEXT::get(UNNAMED) : origin.name,
      picture.size.w, picture.size.h, picture.layers.size(), ::worn(picture),
      history.count, PICTURE::digest(picture), ::stands() ? "yes" : "no"));
}

void worked(SHELL::Session &session) {
  const auto &[working, frames, seconds] = VIEWS::CONVERSION::GET::told();
  session.print(
    std::format(
      "converted work {} documents {} frames {} seconds {:.4f}",
      working ? "stands" : "rests", DOCUMENTS::GET::all().size(), frames,
      seconds));
}

const Flag filed =
  COMMANDS::offer({NAME, "", "Prints the picture that was made", ::told}) &&
  COMMANDS::offer({NAME, "work", "Prints how long it took", ::worked});

}  // namespace
