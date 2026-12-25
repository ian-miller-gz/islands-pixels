// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.machine.hpp"

#include <algorithm>
#include <utility>

#include "palette.change.hpp"

namespace {
using namespace PIXELS::PALETTE;
using MACHINE::Machine;

auto stood() -> Vector<Machine> & {
  static Vector<Machine> machines;
  return machines;
}

auto stepped(Channel channel, Whole bits) -> Channel {
  const Whole most = (Whole{1} << bits) - 1, full = WHOLE;
  const Whole step = (Whole(channel) * most * 2 + full) / (full * 2);
  return Channel((step * full * 2 + most) / (most * 2));
}

}  // namespace

auto PIXELS::PALETTE::MACHINE::held(const Machine &machine, Colour colour)
  -> Colour {
  const auto &[id, name, set, red, green, blue] = machine;
  if (set.swatches.empty())
    return {
      ::stepped(colour.red, red), ::stepped(colour.green, green),
      ::stepped(colour.blue, blue), colour.alpha};
  Colour held = PALETTE::colour(set.swatches[nearest(set, colour)]);
  held.alpha = colour.alpha;
  return held;
}

auto PIXELS::PALETTE::MACHINE::fitted(Palette palette) -> Palette {
  const Machine *machine = GET::machine(palette.machine);
  if (machine == nullptr) return palette;
  for (Swatch &swatch : palette.swatches) {
    const Colour now = held(*machine, colour(swatch));
    swatch = {now.red, now.green, now.blue, std::move(swatch.name)};
  }
  return palette;
}

auto PIXELS::PALETTE::MACHINE::moved(const Palette &palette, const String &id)
  -> Palette {
  Palette wanted = palette;
  wanted.machine = id;
  if (id.empty()) return wanted;
  const Palette whole = fitted(std::move(wanted));
  return joined({whole.name, {}, id}, whole.swatches, 0);
}

void PIXELS::PALETTE::MACHINE::stand(Vector<Machine> machines) {
  ::stood() = std::move(machines);
}

auto PIXELS::PALETTE::MACHINE::GET::machines() -> const Vector<Machine> & {
  return ::stood();
}

auto PIXELS::PALETTE::MACHINE::GET::machine(const String &id)
  -> const Machine * {
  const auto at = std::ranges::find(::stood(), id, &Machine::id);
  return id.empty() || at == ::stood().end() ? nullptr : &*at;
}
