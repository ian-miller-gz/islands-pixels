// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.carry.hpp"

namespace {
using namespace PIXELS::TOOLS::CARRY;

struct Span {
  Float from = 0.0f, to = 0.0f;
};

auto middle(const Slot &slot) -> Point {
  return {slot.x + slot.w / 2, slot.y + slot.h / 2};
}

auto span(const Slot &slot, Flow flow) -> Span {
  if (flow == DOWN) return {slot.y, slot.y + slot.h};
  return {slot.x, slot.x + slot.w};
}

auto parted(const Vector<Slot> &slots, Whole gap, Flow flow) -> Flag {
  return flow == ACROSS && slots[gap - 1].y != slots[gap].y;
}

auto behind(const Vector<Slot> &slots, Whole gap, Flow flow, Point at) -> Flag {
  if (gap >= slots.size()) return true;
  if (gap == 0 || !::parted(slots, gap, flow)) return false;
  return at.y - ::middle(slots[gap - 1]).y <= ::middle(slots[gap]).y - at.y;
}

auto room(const Vector<Slot> &slots, Whole gap, Flow flow, Float thick)
  -> Span {
  const Float start = ::span(slots[gap], flow).from;
  if (gap == 0 || ::parted(slots, gap, flow)) return {start, start + thick};
  return {::span(slots[gap - 1], flow).to, start};
}

}  // namespace

auto PIXELS::TOOLS::CARRY::begun(Point from, Point at) -> Flag {
  return std::hypot(at.x - from.x, at.y - from.y) > SLACK;
}

auto PIXELS::TOOLS::CARRY::gap(const Vector<Slot> &slots, Point at, Flow flow)
  -> Whole {
  if (flow == DOWN)
    return Whole(std::ranges::count_if(slots, [&](const Slot &slot) {
      return ::middle(slot).y < at.y;
    }));
  const auto apart = [&](const Slot &slot) {
    return std::abs(::middle(slot).y - at.y);
  };
  const auto line = std::ranges::min_element(slots, {}, apart);
  auto next = line;
  while (next != slots.end() && next->y == line->y && ::middle(*next).x < at.x)
    ++next;
  return Whole(next - slots.begin());
}

auto PIXELS::TOOLS::CARRY::stirs(Whole from, Whole gap) -> Flag {
  return gap != from && gap != from + 1;
}

auto PIXELS::TOOLS::CARRY::landed(Whole from, Whole gap) -> Whole {
  return gap > from ? gap - 1 : gap;
}

auto PIXELS::TOOLS::CARRY::line(
  const Vector<Slot> &slots, Whole gap, Flow flow, Float thick, Point at)
  -> Slot {
  if (slots.empty()) return {};
  gap = std::min(gap, slots.size());
  const Flag behind = ::behind(slots, gap, flow, at);
  const Slot &beside = slots[behind ? gap - 1 : gap];
  const Float end = ::span(beside, flow).to;
  const auto [from, to] =
    behind ? Span{end - thick, end} : ::room(slots, gap, flow, thick);
  const Float start = (from + to - thick) / 2;
  if (flow == DOWN) return {beside.x, start, beside.w, thick};
  return {start, beside.y, thick, beside.h};
}
