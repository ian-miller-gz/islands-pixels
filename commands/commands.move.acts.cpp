// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using PICTURE::Piece;
using VIEWPORT::Point;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace MOVE = TOOLS::MOVE;

constexpr STRING::Hot NAME = "piece";
constexpr STRING::Hot MOVED = "piece move <x> <y> [<frames>]";
constexpr STRING::Hot TURNED = "piece turn <left | right>";
constexpr STRING::Hot FLIPPED = "piece flip <across | down>";
constexpr STRING::Hot SCALED = "piece scale <times>";
constexpr Whole WAY = 2, DOWN = 3, FRAMES = 4;

struct Way {
  STRING::Hot name = "";
  MOVE::Turn turn = MOVE::LEFT;
};
constexpr Way TURNS[] = {{"left", MOVE::LEFT}, {"right", MOVE::RIGHT}};
constexpr Way FLIPS[] = {{"across", MOVE::ACROSS}, {"down", MOVE::DOWN}};

void acted(SHELL::Session &session, const LIFT::Change &change) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  if (!PIECE::GET::idle(front))
    return COMMANDS::refused(session, "the picture is not free");
  LIFT::act(front, {}, change);
}

void pulled(SHELL::Session &session, PICTURE::Cell by, Whole frames) {
  Vector<Point> places;
  for (Whole step = 0; step <= frames; ++step)
    places.push_back(
      {Float(Integer(step) * by.x), Float(Integer(step) * by.y)});
  ROSTER::take("move");
  if (!PRESS::feed(places, false))
    COMMANDS::refused(session, "no picture is free for a press");
}

void moved(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::FRAMES && said.size() != ::FRAMES + 1)
    return COMMANDS::refused(session, ::MOVED);
  const PICTURE::Cell by{
    STRING::number<Integer>(said[::WAY]),
    STRING::number<Integer>(said[::DOWN])};
  if (said.size() > ::FRAMES)
    return ::pulled(session, by, STRING::number<Whole>(said[::FRAMES]));
  const PICTURE::Size size =
    DOCUMENTS::GET::picture(DOCUMENTS::GET::front()).size;
  ::acted(session, [by, size](Piece piece) {
    return MOVE::moved(piece, by.x, by.y, size);
  });
}

template <const auto &WAYS, const STRING::Hot &TOLD>
void turned(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const auto *way =
    said.size() == ::DOWN
      ? std::ranges::find(
          WAYS, said[::WAY], [](const Way &one) { return String(one.name); })
      : std::end(WAYS);
  if (way == std::end(WAYS)) return COMMANDS::refused(session, TOLD);
  ::acted(session, [turn = way->turn](Piece piece) {
    return MOVE::turned(piece, turn);
  });
}

void scaled(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Whole times =
    said.size() == ::DOWN ? STRING::number<Whole>(said[::WAY]) : 0;
  if (times == 0) return COMMANDS::refused(session, ::SCALED);
  ::acted(session, [times](Piece piece) { return MOVE::scaled(piece, times); });
}

const Flag filed =
  COMMANDS::offer({::NAME, "move", ::MOVED, ::moved}) &&
  COMMANDS::offer({::NAME, "turn", ::TURNED, ::turned<::TURNS, ::TURNED>}) &&
  COMMANDS::offer({::NAME, "flip", ::FLIPPED, ::turned<::FLIPS, ::FLIPPED>}) &&
  COMMANDS::offer({::NAME, "scale", ::SCALED, ::scaled});

}  // namespace
