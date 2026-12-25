// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>
#include <optional>

#include "../disk.hpp"
#include "../work.hpp"
#include "session.convert.hpp"

namespace PIXELS::SESSION::CONVERT {

struct Making;

using Step = std::function<Flag(Making &making)>;

struct Making {
  PICTURE::Picture picture;
  String name;
  Step step;
  Whole tile = 0;
  std::shared_ptr<PIXELS::CONVERT::Raster> flat;
  PICTURE::Picture made;
};

auto ask(Whole document, const String &unnamed, Step step) -> Answer;

auto turn(Making &making) -> Flag;

auto named(const String &name, Flag fresh = false) -> String;

auto called(Whole document, const String &unnamed) -> String;

enum Task { IDLE, READS, CONVERTS, CREATES };

struct Bench {
  Reading reading = NOTHING;
  Image image;
  Whole images = 0, results = 0;
  std::optional<WORK::Job> coming;
  std::optional<PIXELS::CONVERT::STAGES::Ask> wanted;
  Flag held = false;
  PIXELS::CONVERT::STAGES::Ask running;
  PIXELS::CONVERT::STAGES::Kept kept;
  std::shared_ptr<const PIXELS::CONVERT::STAGES::Result> result;
  Flag creating = false, created = false;
  String given;
  Float since = 0.0f, seconds = 0.0f;
  Task task = IDLE;
  WORK::Desk desk{true};
};

auto bench() -> Bench &;

void begin();

void hand(Task task, WORK::Job job);

void created();

void landed(Image image, Reading reading);

}  // namespace PIXELS::SESSION::CONVERT
