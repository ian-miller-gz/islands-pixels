// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../text.hpp"
#include "palette.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace MACHINE = PIXELS::PALETTE::MACHINE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot WHOSE = "swatches.machine";

auto named() -> Vector<const MACHINE::Machine *> {
  Vector<const MACHINE::Machine *> machines;
  for (const MACHINE::Machine &one : MACHINE::GET::machines())
    machines.push_back(&one);
  std::ranges::sort(
    machines, PIXELS::PALETTE::NAMES::before,
    [](const MACHINE::Machine *one) { return one->name; });
  return machines;
}

}  // namespace

void PIXELS::VIEWS::PALETTE::machines() {
  const String &now = shown().machine;
  Vector<MENU::Item> items = {
    {.text = PIXELS::TEXT::get("swatches.free"), .ticked = now.empty()}};
  Flag begins = true;
  for (const MACHINE::Machine *one : ::named())
    items.push_back(
      {.text = one->name,
       .ticked = one->id == now,
       .begins = std::exchange(begins, false)});
  MENU::raise(::WHOSE, items, {PAGE, DOOR});
}

void PIXELS::VIEWS::PALETTE::machined() {
  const Whole row = MENU::taken(::WHOSE), front = DOCUMENTS::GET::front();
  const Vector<const MACHINE::Machine *> machines = ::named();
  if (row > machines.size() || front == 0) return;
  const String id = row == 0 ? String() : machines[row - 1]->id;
  if (id != shown().machine)
    static_cast<void>(take(front, MACHINE::moved(shown(), id)));
}

auto PIXELS::VIEWS::PALETTE::held(PIXELS::PALETTE::Colour colour)
  -> PIXELS::PALETTE::Colour {
  const MACHINE::Machine *machine = MACHINE::GET::machine(shown().machine);
  return machine == nullptr ? colour : MACHINE::held(*machine, colour);
}

void PIXELS::VIEWS::PALETTE::begin(Whole document) {
  const String name =
    SESSION::LIBRARY::free(PIXELS::TEXT::get(VIEWS::PALETTE::GIVEN));
  const Vector<PIXELS::PALETTE::Swatch> hands = {
    PIXELS::PALETTE::swatch(SESSION::COLOURS::GET::first()),
    PIXELS::PALETTE::swatch(SESSION::COLOURS::GET::second())};
  static_cast<void>(take(
    document, PIXELS::PALETTE::joined({name, {}, shown().machine}, hands, 0)));
}
