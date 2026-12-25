// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "session.documents.hpp"

namespace PIXELS::SESSION::DOCUMENTS {

auto held(Whole document) -> Document *;

template <typename Part, typename... Said>
void tell(const Vector<Hearer> &hearers, Part part, const Said &...said) {
  for (const Hearer &hearer : hearers)
    if (hearer.*part != nullptr) (hearer.*part)(said...);
}

auto hearers() -> const Vector<Hearer> &;

}  // namespace PIXELS::SESSION::DOCUMENTS
