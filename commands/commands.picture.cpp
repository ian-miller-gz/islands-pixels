// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <utility>

#include "../session.hpp"
#include "commands.hpp"
#include "commands.noise.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::PICTURE;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SIZED =
  "new <width> <height> [<layers> full | sheer | multiply]";
constexpr STRING::Hot NAMED = "Layer {}";
constexpr Whole WIDE = 1, HIGH = 2, DEEP = 3, FILLED = 4;

auto counted(const Vector<String> &said, Whole place, Whole most) -> Whole {
  const Whole number =
    place < said.size() ? STRING::number<Whole>(said[place]) : 0;
  return number <= most ? number : 0;
}

struct Kind {
  STRING::Hot name = "";
  Flag sheer = false;
  Blend top = NORMAL;
};
constexpr Kind KINDS[] = {
  {"full"}, {"sheer", true}, {"multiply", false, PICTURE::MULTIPLY}};

auto filled(Size size, Whole layers, const Kind &kind) -> Picture {
  Picture picture = PICTURE::create(size);
  picture.layers.clear();
  for (Whole number = 1; number <= layers; ++number)
    picture.layers.push_back(
      {number,
       {.name = std::vformat(::NAMED, std::make_format_args(number))},
       COMMANDS::noise(size, number, kind.sheer)});
  picture.layers.back().facts.blend = kind.top;
  picture.next = layers + 1;
  return picture;
}

auto asked(const Vector<String> &said) -> const Kind * {
  if (said.size() != ::FILLED + 1) return nullptr;
  const auto *at = std::ranges::find(
    ::KINDS, said[::FILLED], [](const Kind &one) { return String(one.name); });
  return at == std::end(::KINDS) ? nullptr : at;
}

void created(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  const Size size{::counted(said, ::WIDE, MOST), ::counted(said, ::HIGH, MOST)};
  const Kind *kind = ::asked(said);
  const Whole layers = kind != nullptr ? ::counted(said, ::DEEP, LAYERS) : 1;
  if (
    size.w == 0 || size.h == 0 || layers == 0 ||
    (kind == nullptr && said.size() != ::DEEP))
    return COMMANDS::refused(session, ::SIZED);
  SESSION::BLANK::size(size);
  DOCUMENTS::open(
    kind != nullptr ? ::filled(size, layers, *kind) : PICTURE::create(size),
    {});
}

void stated(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  const auto &[document, origin, picture, history] =
    DOCUMENTS::GET::document(front);
  session.print(
    std::format(
      "picture document {} {}x{} layers {} aimed {} edits {} stands {} "
      "selected {} digest {:08x}",
      document, picture.size.w, picture.size.h, picture.layers.size(),
      layer(picture, picture.aimed).facts.name, history.count,
      HISTORY::standing(history),
      picture.selection ? count(*picture.selection) : 0, digest(picture)));
}

const Flag offered =
  COMMANDS::offer({"new", "", "Opens a new picture", ::created}) &&
  COMMANDS::offer({"picture", "", "Prints how the picture stands", ::stated});

}  // namespace
