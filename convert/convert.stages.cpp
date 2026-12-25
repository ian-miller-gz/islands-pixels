// SPDX-License-Identifier: AGPL-3.0-or-later
#include "convert.stages.hpp"

#include <iterator>
#include <utility>

#include "convert.stages.internal.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::CONVERT;
using namespace PIXELS::CONVERT::STAGES;

constexpr Stage ORDER[] = {sized, counted, chosen, given, matched, told};

}  // namespace

auto PIXELS::CONVERT::STAGES::begin(
  std::shared_ptr<const Source> source, const Ask &ask, const Kept &kept,
  Share share) -> Work {
  Work work{.source = std::move(source), .ask = ask, .kept = kept};
  work.share = std::move(share);
  const Flag same =
    kept.small && kept.ask.source == ask.source && kept.ask.size == ask.size;
  if (!same) work.kept = {};
  work.kept.ask = ask;
  return work;
}

auto PIXELS::CONVERT::STAGES::turn(Work &work) -> Flag {
  if (work.stage < std::size(::ORDER) && ::ORDER[work.stage](work)) {
    ++work.stage;
    work.row = 0;
  }
  return work.stage == std::size(::ORDER);
}

auto PIXELS::CONVERT::STAGES::kept(const Work &work) -> Kept {
  return work.kept;
}

auto PIXELS::CONVERT::STAGES::done(Work &work) -> Result {
  work.result.ask = std::move(work.ask);
  return std::move(work.result);
}
