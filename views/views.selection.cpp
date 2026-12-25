// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.selection.hpp"

#include <algorithm>
#include <memory>
#include <string_view>

#include "../session.hpp"
#include "views.piece.hpp"
#include "views.roster.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using SELECTION::Picker;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SELECT = TOOLS::SELECT;

SELECT::Join chosen = SELECT::NEW;
SELECTION::Told told;

auto pickers() -> Vector<Picker> & {
  static Vector<Picker> rows;
  return rows;
}

auto held() -> const Picker * {
  const auto at = std::ranges::find(
    ::pickers(), std::string_view(ROSTER::GET::hand().name),
    [](const Picker &one) { return std::string_view(one.tool); });
  return at == ::pickers().end() ? nullptr : &*at;
}

}  // namespace

auto PIXELS::VIEWS::SELECTION::offer(const Picker &picker) -> Flag {
  ::pickers().push_back(picker);
  return true;
}

auto PIXELS::VIEWS::SELECTION::still(const PRESS::Pull &pull) -> Flag {
  const Picker *picker = ::held();
  if (picker == nullptr) return false;
  picker->still(pull);
  return true;
}

auto PIXELS::VIEWS::SELECTION::join(const PRESS::Pull &pull) -> Join {
  if (pull.shift) return pull.alt ? SELECT::INTERSECT : SELECT::ADD;
  return pull.alt ? SELECT::SUBTRACT : ::chosen;
}

void PIXELS::VIEWS::SELECTION::choose(Join join) { ::chosen = join; }

auto PIXELS::VIEWS::SELECTION::vacant(Whole document) -> Flag {
  return DOCUMENTS::GET::stands(document) && PIECE::GET::idle(document) &&
         DOCUMENTS::ready(document);
}

auto PIXELS::VIEWS::SELECTION::take(
  Whole document, const PICTURE::Mask &mask, Join join) -> Flag {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  const PICTURE::Mask none{picture.size, {}};
  PICTURE::Picture after = picture;
  after.selection = std::make_shared<const PICTURE::Mask>(
    SELECT::joined(picture.selection ? *picture.selection : none, mask, join));
  return DOCUMENTS::apply(
           document,
           PICTURE::edit(PICTURE::SELECTED, picture, std::move(after))) ==
         DOCUMENTS::LAID;
}

void PIXELS::VIEWS::SELECTION::tell(const Told &told) { ::told = told; }

auto PIXELS::VIEWS::SELECTION::GET::join() -> Join { return ::chosen; }

auto PIXELS::VIEWS::SELECTION::GET::picks() -> Flag {
  return ::held() != nullptr;
}

auto PIXELS::VIEWS::SELECTION::GET::told() -> const Told & { return ::told; }
