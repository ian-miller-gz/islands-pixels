// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstring>
#include <format>
#include <string_view>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace MAKER = SESSION::CONVERT;
namespace WINDOW = VIEWS::CONVERT;

constexpr STRING::Hot WAYS[] = {"average", "detail", "nearest"};

auto worn() -> String {
  const WINDOW::Numbers &now = WINDOW::GET::numbers();
  const String told[] = {
    std::format("count {}", now.count),
    std::format("palette {}", WINDOW::GET::palette()), "all"};
  const Flag bare =
    now.wear == CONVERT::STAGES::CHOSEN && WINDOW::GET::palette().empty();
  return told[bare ? 0 : now.wear];
}

auto strength(const WINDOW::Numbers &now) -> Whole {
  return now.strengths[std::max(now.dither, CONVERT::QUANTIZE::ORDERED)];
}

auto made() -> String {
  const auto *result = MAKER::GET::result();
  if (result == nullptr) return "made none";
  const Whole colours = result->worn;
  const auto &pixels = result->made.full.pixels;
  Vector<Byte> bytes(pixels.size() * sizeof(PICTURE::Colour));
  std::memcpy(bytes.data(), pixels.data(), bytes.size());
  return std::format(
    "made {} digest {:08x}",
    colours == CONVERT::COLOURS::MANY ? "many" : std::to_string(colours),
    PICTURE::checksum(bytes.data(), bytes.size()));
}

auto stood() -> String {
  const auto &[step, middle, fitted] = WINDOW::GET::stand();
  const auto [up, down] = VIEWPORT::STEPS[step];
  const String scale =
    down == 1 ? std::to_string(up) : std::format("{}/{}", up, down);
  if (fitted) return scale + " fitted";
  return std::format("{} at {:.1f} {:.1f}", scale, middle.x, middle.y);
}

void told(SHELL::Session &session) {
  const MAKER::Image &image = MAKER::GET::image();
  const WINDOW::Numbers &now = WINDOW::GET::numbers();
  const std::string_view note = WINDOW::GET::note();
  const String tail = std::format(
    "note {} fresh {}", note.empty() ? "none" : note.substr(note.find('.') + 1),
    MAKER::GET::fresh() ? "yes" : "no");
  if (image.number == 0) return session.print("convert none " + tail);
  session.print(
    std::format(
      "convert {} {} {}x{} size {}x{} {} {} {} {} dither {} {} step {} {} {}",
      image.read ? "import" : "reduce", image.name, image.source->w,
      image.source->h, now.sides.w, now.sides.h, now.locked ? "locked" : "free",
      ::WAYS[now.way], now.soft ? "soft" : "hard", ::worn(),
      WINDOW::GET::dither(), ::strength(now), ::stood(), tail, ::made()));
}

const Flag filed =
  COMMANDS::offer({"convert", "", "Prints the window of an image", ::told});

}  // namespace
