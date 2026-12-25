// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.colour.internal.hpp"

namespace {
using namespace PIXELS;
using PIXELS::PALETTE::Colour;
using VIEWS::COLOUR::state;
using VIEWS::COLOUR::Subject;
namespace DOCUMENTS = SESSION::DOCUMENTS;

auto (*const READ[])() -> Colour = {
  SESSION::COLOURS::GET::first, SESSION::COLOURS::GET::second,
  [] { return state().mark.colour; }};

auto alike(Colour one, Colour other) -> Flag {
  other.alpha = one.alpha;
  return one == other;
}

auto held(const Subject &subject) -> Flag {
  return DOCUMENTS::GET::stands(subject.document) &&
         subject.swatch <
           DOCUMENTS::GET::picture(subject.document).palette.swatches.size();
}

auto laid(Whole document) -> PIXELS::PALETTE::Palette {
  PIXELS::PALETTE::Palette palette = DOCUMENTS::GET::picture(document).palette;
  for (const VIEWS::COLOUR::Rider &rider : VIEWS::COLOUR::riders())
    if (rider.wearing != nullptr) rider.wearing(document, palette);
  return palette;
}

}  // namespace

auto PIXELS::VIEWS::COLOUR::swatch(const Subject &subject)
  -> PIXELS::PALETTE::Swatch {
  if (!::held(subject)) return {};
  return ::laid(subject.document).swatches[subject.swatch];
}

auto PIXELS::VIEWS::COLOUR::GET::standing() -> Flag { return state().stands; }

auto PIXELS::VIEWS::COLOUR::GET::subject() -> Subject {
  return state().subject;
}

auto PIXELS::VIEWS::COLOUR::GET::trial() -> Colour {
  return ::READ[state().subject.kind]();
}

auto PIXELS::VIEWS::COLOUR::GET::now() -> Mark {
  Mark mark = state().mark;
  const Colour colour = trial();
  if (!::alike(colour, mark.colour))
    mark.mix = PIXELS::PALETTE::HSV::mix(colour, mark.mix);
  mark.colour = colour;
  return mark;
}

auto PIXELS::VIEWS::COLOUR::GET::first() -> const Mark & {
  return state().first;
}

auto PIXELS::VIEWS::COLOUR::GET::differs() -> Flag {
  return trial() != state().first.colour ||
         state().mark.name != state().first.name;
}

auto PIXELS::VIEWS::COLOUR::GET::whole() -> Flag {
  const Subject &subject = state().subject;
  if (subject.kind != SWATCH) return true;
  const PIXELS::PALETTE::Swatch stood = swatch(subject);
  return ::held(subject) && ::alike(first().colour, colour(stood)) &&
         stood.name == first().name;
}

auto PIXELS::VIEWS::COLOUR::GET::worn(Whole document)
  -> PIXELS::PALETTE::Palette {
  PIXELS::PALETTE::Palette palette = ::laid(document);
  const auto &[kind, whose, swatch] = state().subject;
  if (!state().stands || kind != SWATCH || whose != document) return palette;
  if (!whole()) return palette;
  palette.swatches[swatch] = PIXELS::PALETTE::swatch(trial());
  palette.swatches[swatch].name = state().mark.name;
  return palette;
}

auto PIXELS::VIEWS::COLOUR::GET::frames() -> Frames { return state().frames; }
