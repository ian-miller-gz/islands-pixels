// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>

#include "../../session.hpp"
#include "../../work.hpp"
#include "marquee.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::VIEWS;
using MARQUEE::act;
using MARQUEE::Work;
using PICTURE::Mask;

constexpr STRING::Hot SELECTING = "note.selecting";
constexpr Whole SHARE = 64;

auto filled(const Work &work) -> PICTURE::Selection {
  return std::make_shared<const Mask>(PICTURE::ENCLOSED::done(*work));
}

auto job(const Work &work) -> WORK::Job {
  const auto made = std::make_shared<PICTURE::Selection>();
  return {
    .turn =
      [work, made] {
        if (!PICTURE::ENCLOSED::turn(*work, ::SHARE)) return false;
        *made = ::filled(work);
        return true;
      },
    .land =
      [work, made] {
        if (act().work != work) return;
        act().made = *made;
        act().work = nullptr;
      },
    .drop =
      [work] {
        if (act().work != work) return;
        act().work = nullptr;
        static_cast<void>(MARQUEE::drop());
      }};
}

}  // namespace

void PIXELS::VIEWS::MARQUEE::enclose(Act &act) {
  const PICTURE::Size size =
    SESSION::DOCUMENTS::GET::picture(act.document).size;
  const Work work = std::make_shared<PICTURE::ENCLOSED::Work>(
    PICTURE::ENCLOSED::begin(SELECT::closed(act.path), size));
  if (PICTURE::ENCLOSED::turn(*work, ::SHARE))
    act.made = ::filled(work);
  else if (WORK::ACTS::ask({act.document, ::SELECTING, ::job(work)}))
    act.work = work;
}
