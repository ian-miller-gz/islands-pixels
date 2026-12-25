// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../text.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SIZE = "canvas.size";
constexpr Whole SAID = 950;

struct Pasted {
  Whole document = 0, count = 0;
  PICTURE::Size size;
};
Pasted last;

auto counted(Whole document) -> Whole {
  return DOCUMENTS::GET::document(document).history.count;
}

void said() {
  const auto &[document, count, size] = ::last;
  if (document == 0 || document != DOCUMENTS::GET::front()) return;
  if (::counted(document) != count) return void(::last = {});
  FOOT::say(
    FOOT::SIZE, PIXELS::TEXT::fill(
                  ::SIZE, {std::to_string(size.w), std::to_string(size.h)}));
}

const Flag filed = VIEWS::offer(
  Turn{.name = "layers.said", .stage = TURN, .rank = ::SAID, .turn = ::said});

}  // namespace

void PIXELS::VIEWS::LAYERS::pasted(Whole document, PICTURE::Size size) {
  ::last = {document, ::counted(document), size};
}
