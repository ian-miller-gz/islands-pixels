// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot TOP = "0";

auto got(Whole document) -> String {
  return std::to_string(DOCUMENTS::GET::picture(document).aimed);
}

auto set(Whole document, const String &text) -> Flag {
  const auto &layers = DOCUMENTS::GET::picture(document).layers;
  const auto number = SESSION::VALUES::held(text, Whole{0}, NONE).value_or(0);
  const Flag stands =
    std::ranges::contains(layers, number, &PICTURE::Layer::number);
  DOCUMENTS::aim(document, stands ? number : layers.back().number);
  return true;
}

const Flag filed = SESSION::VALUES::offer(
  {.key = "aimed",
   .first = ::TOP,
   .whose = SESSION::VALUES::PICTURE,
   .get = ::got,
   .set = ::set});

}  // namespace
