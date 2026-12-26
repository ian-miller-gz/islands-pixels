// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.library.hpp"

#include <algorithm>
#include <utility>

#include "palette.change.hpp"
#include "palette.hex.hpp"
#include "palette.machine.hpp"

namespace {
using namespace PIXELS::PALETTE;
using MACHINE::Machine;

constexpr Char BETWEEN = '\t', GAP = ' ', END = '\n', REMARK = '#';
constexpr STRING::Hot MACHINES = "machine", PALETTES = "palette";
constexpr STRING::Hot SET = "set", BITS = "bits", NONE = "-";
constexpr Whole CHANNELS = 3, FIELDS = 5, SHORTER = 4;

struct Read {
  Vector<Machine> machines;
  Vector<Palette> palettes;
};

auto stood() -> Vector<Palette> & {
  static Vector<Palette> palettes;
  return palettes;
}

auto coloured(const String &name, const String &text, const String &machine)
  -> Palette {
  return {name, HEX::read(text).swatches, machine};
}

auto machined(Read &read, const Vector<String> &fields) -> Flag {
  if (fields.size() != ::FIELDS) return false;
  Machine machine = {.id = fields[1], .name = fields[2], .set = {}};
  if (fields[3] == ::SET)
    machine.set = ::coloured(machine.name, fields[4], machine.id);
  const Vector<String> bits = STRING::split(fields[4], ::GAP);
  if (fields[3] == ::BITS && bits.size() == ::CHANNELS)
    for (Whole at = 0;
         Whole *to : {&machine.red, &machine.green, &machine.blue})
      *to = STRING::number<Whole>(bits[at++], 0);
  else if (machine.set.swatches.empty())
    return false;
  if (!machine.set.swatches.empty()) read.palettes.push_back(machine.set);
  read.machines.push_back(std::move(machine));
  return true;
}

auto taken(Read &read, const String &line) -> Flag {
  const Vector<String> fields = STRING::split(line, ::BETWEEN);
  if (fields.front() == ::MACHINES) return ::machined(read, fields);
  if (fields.front() != ::PALETTES || fields.size() != ::SHORTER) return false;
  const String machine = fields[1] == ::NONE ? String() : fields[1];
  read.palettes.push_back(::coloured(fields[2], fields[3], machine));
  return !read.palettes.back().swatches.empty();
}

void sorted(Read &read) {
  const auto rank = [&read](const Palette &one) {
    const auto at = std::ranges::find(read.machines, one.machine, &Machine::id);
    return one.machine.empty()
             ? std::pair{Whole{0}, one.swatches.size()}
             : std::pair{Whole(at - read.machines.begin()) + 1, Whole{0}};
  };
  std::ranges::stable_sort(read.palettes, {}, rank);
}

}  // namespace

auto PIXELS::PALETTE::LIBRARY::load(const Vector<Byte> &bytes) -> Status {
  Read read = {{}, {greys(), ramps()}};
  for (const String &line :
       STRING::split(String(bytes.begin(), bytes.end()), ::END))
    if (!line.empty() && line.front() != ::REMARK && !::taken(read, line))
      return 1;
  ::sorted(read);
  MACHINE::stand(std::move(read.machines));
  ::stood() = std::move(read.palettes);
  return 0;
}

auto PIXELS::PALETTE::LIBRARY::open(STRING::Hot assets) -> Status {
  Vector<Byte> bytes;
  if (const Status refused = IO::read(String(assets) + LEAF, bytes))
    return refused;
  return load(bytes);
}

auto PIXELS::PALETTE::LIBRARY::GET::palettes() -> const Vector<Palette> & {
  return ::stood();
}
