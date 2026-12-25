// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../session.hpp"
#include "../work.hpp"
#include "raised/raised.hpp"
#include "views.sized.internal.hpp"

namespace {

using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FRAME = PICTURE::FRAME;
using Made = std::shared_ptr<FRAME::Work>;
using SIZED::asked;

constexpr STRING::Hot NOTE = "note.resizing";
constexpr Whole TILES = 64;

void landed(Whole document, const Made &work) {
  const DOCUMENTS::Answer answer =
    DOCUMENTS::apply(document, FRAME::done(*work));
  if (asked().work != work) return;
  asked().work = nullptr;
  if (answer == DOCUMENTS::LAID || answer == DOCUMENTS::SAME) SIZED::lower();
}

void dropped(const Made &work) {
  if (asked().work == work) asked() = {};
}

}  // namespace

void PIXELS::VIEWS::SIZED::begin() {
  const Whole document = asked().document;
  const auto work = std::make_shared<FRAME::Work>(
    FRAME::begin(DOCUMENTS::GET::picture(document), asked().frame));
  const Flag taken = WORK::ACTS::ask(
    {document,
     ::NOTE,
     {.turn = [work] { return FRAME::turn(*work, ::TILES); },
      .land = [work, document] { ::landed(document, work); },
      .drop = [work] { ::dropped(work); }}});
  if (taken) asked().work = work;
}

void PIXELS::VIEWS::SIZED::lower() {
  asked() = {};
  if (std::string_view(RAISED::GET::standing()) == NAME) RAISED::lower();
}
