// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdint>
#include <utility>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
namespace COLOUR = VIEWS::COLOUR;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "recolour";
constexpr STRING::Hot DRAWN = "recolour drawn <side> <layers>";
constexpr STRING::Hot STEPPED = "recolour step <swatch> <frames>";
constexpr Whole COUNT = 4, FORMER = 2, LATTER = 3;
constexpr std::uint64_t FACTOR = 0xd1342543de82ef95, STEP = 0x9e3779b97f4a7c15;
constexpr Whole HIGH = 32;
constexpr Whole RED = 7, GREEN = 13, BLUE = 29;

struct Hand {
  Flag stands = false;
  Whole frames = 0;
};
Hand hand;

auto noise(Size size, std::uint64_t seed) -> Tiles {
  const auto &swatches = PALETTE::ramps().swatches;
  Vector<Patch> patches;
  for (Whole at = 0; at < tiles(size); ++at) {
    Pixels pixels;
    for (Colour &pixel : pixels) {
      seed = seed * ::FACTOR + ::STEP;
      pixel = PALETTE::colour(swatches[(seed >> ::HIGH) % swatches.size()]);
    }
    patches.push_back({at, tile(pixels)});
  }
  return with({size, nullptr}, patches);
}

void drawn(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::COUNT) return COMMANDS::refused(session, ::DRAWN);
  const Whole side = STRING::number<Whole>(said[::FORMER], 0);
  const Whole layers = STRING::number<Whole>(said[::LATTER], 0);
  if (side == 0 || side > MOST || side % SIDE != 0 || layers == 0)
    return COMMANDS::refused(session, ::DRAWN);
  Picture picture = create({side, side});
  picture.layers.clear();
  for (Whole number = 1; number <= layers; ++number)
    picture.layers.push_back({number, {}, ::noise(picture.size, number)});
  picture.next = layers + 1;
  DOCUMENTS::open(std::move(picture), {});
}

void stepped(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole front = DOCUMENTS::GET::front();
  if (said.size() != ::COUNT) return COMMANDS::refused(session, ::STEPPED);
  const Whole swatch = STRING::number<Whole>(said[::FORMER], NONE);
  if (swatch >= DOCUMENTS::GET::picture(front).palette.swatches.size())
    return COMMANDS::refused(session, ::STEPPED);
  COLOUR::raise({COLOUR::SWATCH, front, swatch});
  ::hand = {true, STRING::number<Whole>(said[::LATTER], 0)};
}

void turned() {
  if (!::hand.stands || !VIEWS::RECOLOUR::GET::told().counted) return;
  const Whole left = ::hand.frames;
  if (left == 0) {
    ::hand = {};
    return VIEWS::RAISED::lower();
  }
  COLOUR::give(
    Colour{
      Channel(left * ::RED), Channel(left * ::GREEN), Channel(left * ::BLUE),
      PALETTE::WHOLE});
  --::hand.frames;
}

const Flag offered =
  COMMANDS::offer({::NAME, "drawn", ::DRAWN, ::drawn}) &&
  COMMANDS::offer({::NAME, "step", ::STEPPED, ::stepped}) &&
  VIEWS::offer(
    VIEWS::Turn{
      .name = "recolour.step", .stage = VIEWS::TURN, .turn = ::turned});

}  // namespace
