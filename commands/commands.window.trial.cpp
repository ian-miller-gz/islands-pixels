// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>
#include <string_view>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PIXELS;
namespace WINDOW = VIEWS::CONVERT;

constexpr STRING::Hot NAME = "convert", IMPORT = "convert import <path>";
constexpr STRING::Hot NUMBER = "convert number <key> <value>";
constexpr STRING::Hot USE =
  "convert trial <width | count | strength | pull> <asks>";

constexpr STRING::Hot TRIALS[] = {"width", "count", "strength", "pull"};
constexpr Whole WHAT = 2, ASKS = 3, MOST = 10'000;
constexpr Float MILLE = 1000.0f, SHARE = 0.95f;

void imported(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::WHAT + 1) return COMMANDS::refused(session, ::IMPORT);
  WINDOW::import(said[::WHAT]);
}

void numbered(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() != ::WHAT + 2) return COMMANDS::refused(session, ::NUMBER);
  const String key = std::format("{}.{}", ::NAME, said[::WHAT]);
  const auto &rows = SESSION::VALUES::GET::rows();
  const auto row = std::ranges::find(
    rows, std::string_view(key),
    [](const auto &one) { return std::string_view(one.key); });
  if (row == rows.end() || !row->set(0, said[::WHAT + 1]))
    COMMANDS::refused(session, ::NUMBER);
}

void answered(SHELL::Session &session) {
  Vector<Float> seconds = WINDOW::GET::trial();
  if (seconds.empty()) return session.print("convert trial none");
  std::ranges::sort(seconds);
  const Whole last = seconds.size() - 1;
  const auto at = [&](Float share) {
    return seconds[Whole(std::ceil(share * Float(last)))] * ::MILLE;
  };
  session.print(
    std::format(
      "convert trial asks {} median {:.1f} most of them {:.1f} longest {:.1f} "
      "ms",
      seconds.size(), at(0.5f), at(::SHARE), at(1.0f)));
}

void tried(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == ::WHAT) return ::answered(session);
  const auto *trial = std::ranges::find(
    ::TRIALS, std::string_view(said[::WHAT]),
    [](STRING::Hot name) { return std::string_view(name); });
  const Whole asks =
    said.size() > ::ASKS ? STRING::number<Whole>(said[::ASKS], 0) : 0;
  if (trial == std::end(::TRIALS) || asks == 0 || asks > ::MOST)
    return COMMANDS::refused(session, ::USE);
  WINDOW::trial(WINDOW::Trial(trial - ::TRIALS), asks);
}

const Flag filed = COMMANDS::offer({::NAME, "import", ::IMPORT, ::imported}) &&
                   COMMANDS::offer(
                     {::NAME, "reduce", "Raises it with the picture in front",
                      [](SHELL::Session &) { WINDOW::reduce(); }}) &&
                   COMMANDS::offer({::NAME, "number", ::NUMBER, ::numbered}) &&
                   COMMANDS::offer({::NAME, "trial", ::USE, ::tried});

}  // namespace
