// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <optional>
#include <utility>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"
#include "commands.spiral.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SURFACE = VIEWS::SURFACE;

constexpr STRING::Hot NAME = "surface.stroke";
constexpr STRING::Hot TOLD = "surface stroke <size> <samples> <apart>";
constexpr Whole COUNT = 5, SIZE = 2, SAMPLES = 3, APART = 4;

struct Stroke {
  Whole document = 0, samples = 0;
  Picture before, drawn;
  Mask mask;
  Vector<Run> tip;
  Colour colour;
  COMMANDS::Spiral spiral;
};

std::optional<Stroke> stroke;

void sampled(Stroke &stroke) {
  const Cell from = stroke.spiral.at;
  Vector<Whole> touched;
  for (const Cell cell : line(from, COMMANDS::next(stroke.spiral)))
    put(stroke.mask, stroke.tip, cell, touched);
  std::ranges::sort(touched);
  const auto twice = std::ranges::unique(touched);
  touched.erase(twice.begin(), twice.end());
  const Tiles &under = layer(stroke.before, stroke.before.aimed).tiles;
  Vector<Patch> patches;
  for (const Whole tile : touched)
    patches.push_back(
      {tile,
       lay(at(under, tile), rows(stroke.mask, tile), stroke.colour, false)});
  Tiles &tiles =
    stroke.drawn.layers[place(stroke.drawn, stroke.drawn.aimed)].tiles;
  tiles = with(tiles, patches);
}

void turned() {
  if (!::stroke) return;
  ::sampled(*::stroke);
  const Whole document = ::stroke->document;
  const Flag shown = SURFACE::show(document, ::NAME, ::stroke->drawn);
  if (shown && --::stroke->samples > 0) return;
  if (shown)
    static_cast<void>(DOCUMENTS::apply(
      document, edit(LAID, ::stroke->before, ::stroke->drawn)));
  SURFACE::back(document, ::NAME);
  ::stroke.reset();
}

void begun(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::COUNT) return COMMANDS::refused(session, ::TOLD);
  const Whole front = DOCUMENTS::GET::front();
  if (const String why = COMMANDS::refusal(front); !why.empty())
    return COMMANDS::refused(session, why);
  if (::stroke || *SURFACE::GET::trial(front) != '\0')
    return COMMANDS::refused(session, "a trial stands");
  const Whole size = STRING::number<Whole>(said[::SIZE]);
  const Whole samples = STRING::number<Whole>(said[::SAMPLES]);
  if (size == 0 || samples == 0) return COMMANDS::refused(session, ::TOLD);
  const Picture &picture = DOCUMENTS::GET::picture(front);
  ::stroke = {
    .document = front,
    .samples = samples,
    .before = picture,
    .drawn = picture,
    .mask = {picture.size, {}},
    .tip = runs({size, true}),
    .colour = SESSION::COLOURS::GET::first(),
    .spiral = COMMANDS::spiral(
      picture.size, size, STRING::number<Whole>(said[::APART]))};
}

const Flag offered =
  COMMANDS::offer({"surface", "stroke", ::TOLD, ::begun}) &&
  VIEWS::offer(
    VIEWS::Turn{.name = ::NAME, .stage = VIEWS::TURN, .turn = ::turned});

}  // namespace
