// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.hpp"

#include <algorithm>
#include <string_view>

#include "../../text.hpp"
#include "raised.internal.hpp"
#include "raised.menu.hpp"

namespace {
using namespace PIXELS::VIEWS;
using RAISED::Standing;
using RAISED::Window;

auto filed() -> Vector<Window> & {
  static Vector<Window> rows;
  return rows;
}

auto found(std::string_view name) -> Window * {
  const auto at = std::ranges::find(::filed(), name, [](const Window &one) {
    return std::string_view(one.name);
  });
  return at == ::filed().end() ? nullptr : &*at;
}

auto placed(STRING::Hot name) -> GFX::Viewport {
  const Standing &now = RAISED::state();
  return std::string_view(name) == now.name ? ROOM::placed(now.hung.box)
                                            : GFX::Viewport{};
}

void lain(GFX::Pass &pass) {
  const Window *stands = RAISED::window();
  if (stands != nullptr && stands->under != nullptr)
    stands->under(pass, RAISED::GET::inside());
}

auto raised(const Window &row, const RAISED::Control &at) -> Flag {
  const RAISED::Control &by = RAISED::state().hung.at.control;
  return std::string_view(RAISED::state().name) == row.name &&
         std::string_view(by.page) == at.page &&
         std::string_view(by.id) == at.id;
}

}  // namespace

auto PIXELS::VIEWS::RAISED::state() -> Standing & {
  static Standing now;
  return now;
}

auto PIXELS::VIEWS::RAISED::window() -> const Window * {
  return *state().name == '\0' ? nullptr : ::found(state().name);
}

auto PIXELS::VIEWS::RAISED::offer(const Window &window) -> Flag {
  if (Window *row = ::found(window.name)) {
    *row = window;
    return true;
  }
  ::filed().push_back(window);
  return FACE::offer(
    FACE::Page{
      .name = window.name,
      .layout = window.name,
      .rank = FACE::RAISED,
      .under = ::lain,
      .panel = window.panel,
      .seat = ::placed});
}

void PIXELS::VIEWS::RAISED::raise(STRING::Hot name, const Control &at) {
  const Window *row = ::found(name);
  if (row == nullptr) return;
  if (::raised(*row, at)) {
    static_cast<void>(leave(BUTTON));
    return;
  }
  if (!leave(REPLACED)) return;
  MENU::lower();
  close();
  hang(state().hung, at, row->seat);
  state().name = row->name;
  state().pulled = false;
  title(row->title);
  settle();
  if (row->opened == nullptr) return;
  row->opened();
  settle();
}

void PIXELS::VIEWS::RAISED::title(STRING::Hot id) {
  state().title = PIXELS::TEXT::get(id);
}
