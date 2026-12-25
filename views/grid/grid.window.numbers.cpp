// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "../../views.hpp"
#include "grid.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Lattice;
using PICTURE::Size;

auto last(Whole side) -> Whole { return side - 1; }

struct Number {
  STRING::Hot id = "";
  Whole Lattice::*part = nullptr;
  Whole least = 0;
  auto (*most)(Size size, const Lattice &cell) -> Whole = nullptr;
};
constexpr Number NUMBERS[] = {
  {"grid.width", &Lattice::w, 1,
   [](Size size, const Lattice &cell) {
     return NUMBER::reached(size.w, cell.w);
   }},
  {"grid.height", &Lattice::h, 1,
   [](Size size, const Lattice &cell) {
     return NUMBER::reached(size.h, cell.h);
   }},
  {"grid.left", &Lattice::x, 0,
   [](Size, const Lattice &cell) { return ::last(cell.w); }},
  {"grid.top", &Lattice::y, 0,
   [](Size, const Lattice &cell) { return ::last(cell.h); }}};

void pulled(GUI::Handle page, Whole document) {
  const Lattice standing =
    VIEWPORT::GRID::held(SESSION::DOCUMENTS::GET::picture(document).cell);
  for (const auto &[id, part, least, most] : ::NUMBERS) {
    Lattice cell = standing;
    const Whole now = GRID::GET::lattice(document).*part;
    cell.*part =
      Whole(std::max(NUMBER::given(page, id, Integer(now)), Integer{0}));
    if (cell.*part != now) GRID::pull(document, cell);
  }
  if (GRID::GET::pulled() && !GUI::GET::held(page)) GRID::land();
}

void written(GUI::Handle page, Size size, const Lattice &cell) {
  for (const auto &[id, part, least, most] : ::NUMBERS)
    NUMBER::write(
      page,
      {id, Integer(cell.*part), Integer(least), Integer(most(size, cell))});
}

}  // namespace

void PIXELS::VIEWS::GRID::turn(GUI::Handle page, Whole document) {
  ::pulled(page, document);
  ::written(
    page, SESSION::DOCUMENTS::GET::picture(document).size,
    GET::lattice(document));
}
