// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.export.internal.hpp"
#include "session.values.held.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::SESSION;
namespace PNG = PIXELS::EXPORT::PNG;
namespace SENT = SESSION::EXPORT;

auto last(Whole document) -> SENT::Last {
  const SENT::Sent *one = SENT::sent(document);
  return one == nullptr ? SENT::Last{} : one->last;
}

auto pathed(Whole document) -> String {
  const String path = ::last(document).path;
  return VALUES::lasting(path) ? path : String();
}

auto placed(Whole document, const String &path) -> Flag {
  SENT::last(document, {path, ::last(document).scale});
  return true;
}

auto scaled(Whole document) -> String {
  return std::to_string(::last(document).scale);
}

auto sized(Whole document, const String &text) -> Flag {
  const PICTURE::Size size = DOCUMENTS::GET::picture(document).size;
  const auto scale = VALUES::held(text, Whole{1}, PNG::most(size));
  if (!scale) return false;
  SENT::last(document, {::last(document).path, *scale});
  return true;
}

const Flag filed = VALUES::offer(
                     {.key = "export.path",
                      .whose = VALUES::PICTURE,
                      .get = ::pathed,
                      .set = ::placed}) &&
                   VALUES::offer(
                     {.key = "export.scale",
                      .first = "1",
                      .whose = VALUES::PICTURE,
                      .get = ::scaled,
                      .set = ::sized});

}  // namespace
