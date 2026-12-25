// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>
#include <type_traits>

#include "session.values.hpp"

namespace PIXELS::SESSION::VALUES {

auto held(const String &text, Whole least, Whole most) -> std::optional<Whole>;

auto held(const String &text, Float least, Float most) -> std::optional<Float>;

auto lasting(const String &text) -> Flag;

struct Writer {
  String text;
  template <typename Part>
  void operator()(STRING::Hot name, const Part &part, Whole, Whole) {
    add(name, Whole(part));
  }
  void add(STRING::Hot name, Whole number);
};

struct Reader {
  const String &text;
  template <typename Part>
  void operator()(STRING::Hot name, Part &part, Whole least, Whole most) {
    if (const auto number = find(name, least, most))
      part = static_cast<std::remove_reference_t<Part>>(*number);
  }
  auto find(STRING::Hot name, Whole least, Whole most) const
    -> std::optional<Whole>;
};

template <typename Owner>
auto parted(STRING::Hot key) -> Row {
  static const auto got = [](Whole) {
    Writer writer;
    auto choice = Owner::get();
    Owner::parts(choice, writer);
    return writer.text;
  };
  static const String first = got(0);
  return {
    .key = key,
    .first = first,
    .get = got,
    .set = [](Whole, const String &text) {
      auto choice = Owner::get();
      for (const String &one : {first, text}) {
        Reader reader{one};
        Owner::parts(choice, reader);
      }
      Owner::set(choice);
      return true;
    }};
}

}  // namespace PIXELS::SESSION::VALUES
