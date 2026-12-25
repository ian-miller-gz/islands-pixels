// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"
#include "preview.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;

constexpr STRING::Hot CHOSEN = "selected", REST = "entry";

struct Button {
  STRING::Hot id = "";
  Whole size = VIEWPORT::PREVIEW::BEST;
};
constexpr Button BUTTONS[] = {
  {"preview.1", VIEWPORT::PREVIEW::SIZES[0]},
  {"preview.2", VIEWPORT::PREVIEW::SIZES[1]},
  {"preview.3", VIEWPORT::PREVIEW::SIZES[2]},
  {"preview.4", VIEWPORT::PREVIEW::SIZES[3]},
  {"preview.best"}};

}  // namespace

void PIXELS::VIEWS::PREVIEW::head(Whole region) {
  const GUI::Handle page = SPLIT::GET::page(region);
  for (const auto &[id, size] : ::BUTTONS)
    if (GUI::GET::clicked(page, id)) choose(region, size);
  for (const auto &[id, size] : ::BUTTONS)
    GUI::set(
      page, id, GUI::Style{GET::chosen(region) == size ? ::CHOSEN : ::REST});
}
