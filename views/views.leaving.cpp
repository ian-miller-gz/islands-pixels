// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.leaving.hpp"

#include <algorithm>
#include <island/graphics/windows.hpp>

#include "../session.hpp"
#include "../text.hpp"
#include "raised/raised.question.hpp"
#include "split/split.cross.hpp"
#include "split/split.hpp"
#include "views.frame.hpp"
#include "views.leaving.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using LEAVING::standing;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "leaving";
constexpr RAISED::Control DOOR = {"pixels", "door.file"};
constexpr Whole LATE = 200;
enum Answer { SAVE, DROP, STAY };

void (*saved)(Whole document) = nullptr;

void asked(const String &name, const RAISED::Control &at) {
  QUESTION::raise(
    ::NAME,
    {.text = PIXELS::TEXT::fill("leaving.save", {name}),
     .answers =
       {PIXELS::TEXT::get("leaving.first"), PIXELS::TEXT::get("leaving.second"),
        PIXELS::TEXT::get("shelf.cancel")}},
    at);
}

void answered(Whole answer) {
  auto &[document, work, quitting, saving, ending, dropped, passed] =
    standing();
  if (answer == ::STAY) return LEAVING::stay();
  if (answer == ::SAVE) {
    saving = true;
    return work != nullptr ? work->save() : ::saved(document);
  }
  if (!quitting) return LEAVING::shut(document, JOURNAL::CLOSED);
  if (work != nullptr) passed.push_back(work);
  if (work == nullptr) dropped.push_back(document);
  LEAVING::onward();
}

void turned() {
  GFX::WINDOWS::MAIN::hold(true);
  if (GFX::WINDOWS::MAIN::closing()) LEAVING::quit();
  if (const Whole answer = QUESTION::taken(::NAME);
      answer != NONE && LEAVING::stands())
    ::answered(answer);
  LEAVING::follow();
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::NAME, .stage = TURN, .rank = ::LATE, .turn = ::turned});

}  // namespace

void PIXELS::VIEWS::LEAVING::hold(void (*save)(Whole document)) {
  ::saved = save;
}

void PIXELS::VIEWS::LEAVING::ask(const Work &work) {
  ::asked(PIXELS::TEXT::get(work.name), ::DOOR);
}

void PIXELS::VIEWS::LEAVING::ask(Whole document, Flag quitting) {
  const SPLIT::Cross cross = SPLIT::GET::cross(SPLIT::GET::focus(), document);
  const Flag door = quitting || cross.id.empty();
  ::asked(
    SESSION::FILING::GET::name(document),
    door ? ::DOOR : RAISED::Control{cross.page, cross.id.c_str()});
}
