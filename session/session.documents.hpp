// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../history.hpp"
#include "../picture.hpp"

namespace PIXELS::SESSION::DOCUMENTS {

struct Origin {
  String name, path;
  Whole number = 0;
  Flag worked = false;
};

struct Document {
  Whole document = 0;
  Origin origin;
  PICTURE::Picture picture;
  HISTORY::History history;
};

enum Way { DONE, UNDONE, REDONE };
struct Told {
  Whole document = 0;
  Way way = DONE;
  const PICTURE::Edit &edit;
  const Vector<PICTURE::Touch> &touched;
};

struct Hearer {
  STRING::Hot name = "";
  void (*opened)(Whole document) = nullptr;
  void (*told)(const Told &told) = nullptr;
  void (*aimed)(Whole document) = nullptr;
  void (*refused)(Whole document, const PICTURE::Bar &bar) = nullptr;
  void (*fronted)(Whole document) = nullptr;
  void (*closed)(Whole document) = nullptr;
  Flag first = false;
};

enum Answer { LAID, SAME, WAIT, STALE };

auto offer(const Hearer &hearer) -> Flag;

auto open(
  PICTURE::Picture picture, const Origin &origin, HISTORY::History history = {})
  -> Whole;

void close(Whole document);

auto drawn() -> Whole;

void rename(Whole document, const Origin &origin);

auto apply(Whole document, PICTURE::Edit edit) -> Answer;

auto ready(Whole document) -> Flag;

auto undo(Whole document) -> Flag;

auto redo(Whole document) -> Flag;

void aim(Whole document, Whole layer);

auto free(Whole document) -> Flag;

void front(Whole document);

namespace GET {

auto all() -> Vector<Whole>;

auto stands(Whole document) -> Flag;

auto document(Whole document) -> const Document &;

auto picture(Whole document) -> const PICTURE::Picture &;

auto front() -> Whole;

}  // namespace GET

}  // namespace PIXELS::SESSION::DOCUMENTS
