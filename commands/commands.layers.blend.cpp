// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>
#include <utility>

#include "../session.hpp"
#include "commands.hpp"
#include "commands.blends.hpp"

namespace {
using namespace PIXELS;
using COMMANDS::BLENDS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot BLENDED = "layer blend <name>";
constexpr Whole COUNT = 3, VALUE = 2;

void blended(SHELL::Session &session) {
  if (session.arguments.size() != ::COUNT)
    return COMMANDS::refused(session, ::BLENDED);
  const auto *found = std::ranges::find(BLENDS, session.arguments[::VALUE]);
  if (found == std::end(BLENDS)) return COMMANDS::refused(session, ::BLENDED);
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  if (!DOCUMENTS::ready(front))
    return COMMANDS::refused(session, "a piece is landing");
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  PICTURE::Facts facts = PICTURE::layer(picture, picture.aimed).facts;
  facts.blend = PICTURE::Blend(found - BLENDS);
  static_cast<void>(DOCUMENTS::apply(
    front,
    PICTURE::STACK::changed(picture, {{picture.aimed, std::move(facts)}})));
}

const Flag offered = COMMANDS::offer({"layer", "blend", ::BLENDED, ::blended});

}  // namespace
