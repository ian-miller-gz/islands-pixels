// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "../session.hpp"
#include "views.surface.fade.internal.hpp"
#include "views.surface.worker.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "surface";

struct Trial {
  String whose;
  PICTURE::Picture picture;
  Whole live = 0;
};

Map<Whole, Trial> trials;

void closed(Whole document) {
  ::trials.erase(document);
  SURFACE::drop(document);
  SURFACE::FADE::drop(document);
}

const Flag filed = DOCUMENTS::offer({.name = ::NAME, .closed = ::closed});

}  // namespace

auto PIXELS::VIEWS::SURFACE::show(
  Whole document, STRING::Hot whose, const PICTURE::Picture &picture,
  Whole live) -> Flag {
  if (!DOCUMENTS::GET::stands(document)) return false;
  const auto held = ::trials.find(document);
  if (held != ::trials.end() && held->second.whose != whose) return false;
  if (held == ::trials.end()) told() = {};
  ::trials.insert_or_assign(document, Trial{whose, picture, live});
  return true;
}

void PIXELS::VIEWS::SURFACE::back(Whole document, STRING::Hot whose) {
  if (std::string_view(GET::trial(document)) == whose) ::trials.erase(document);
}

auto PIXELS::VIEWS::SURFACE::told() -> Told & {
  static Told told;
  return told;
}

auto PIXELS::VIEWS::SURFACE::GET::behind() -> Whole { return told().late; }

auto PIXELS::VIEWS::SURFACE::pace(Whole document) -> Pace {
  const auto held = ::trials.find(document);
  return held == ::trials.end() ? Pace{} : Pace{true, held->second.live};
}

void PIXELS::VIEWS::SURFACE::close() {
  join();
  FADE::close();
  screens().clear();
  ::trials.clear();
}

auto PIXELS::VIEWS::SURFACE::GET::shown(Whole document)
  -> const PICTURE::Picture & {
  const auto held = ::trials.find(document);
  return held == ::trials.end() ? DOCUMENTS::GET::picture(document)
                                : held->second.picture;
}

auto PIXELS::VIEWS::SURFACE::GET::trial(Whole document) -> STRING::Hot {
  const auto held = ::trials.find(document);
  return held == ::trials.end() ? "" : held->second.whose.c_str();
}
