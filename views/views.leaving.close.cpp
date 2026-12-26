// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.leaving.internal.hpp"

using namespace PIXELS::SESSION;

void PIXELS::VIEWS::LEAVING::stay() { standing() = {}; }

void PIXELS::VIEWS::LEAVING::close(Whole document) {
  if (standing().quitting || !DOCUMENTS::GET::stands(document)) return;
  const Flag saving = FILING::GET::saving(document);
  if (!saving && !FILING::GET::unsaved(document))
    return shut(document, JOURNAL::SAVED);
  standing() = {.document = document, .saving = saving};
  if (!saving) ask(document, false);
}

void PIXELS::VIEWS::LEAVING::shut(Whole document, JOURNAL::Cause cause) {
  if (!standing().quitting) standing() = {};
  GUARD::close(document, cause);
  DOCUMENTS::close(document);
}

void PIXELS::VIEWS::LEAVING::quit() {
  if (standing().quitting) return;
  standing() = {.quitting = true};
  onward();
}
