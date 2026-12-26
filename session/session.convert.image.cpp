// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <utility>

#include "session.convert.internal.hpp"
#include "session.documents.hpp"
#include "session.file.decoded.hpp"

namespace {
using namespace PIXELS;
namespace DOCUMENTS = PIXELS::SESSION::DOCUMENTS;
namespace FILING = PIXELS::SESSION::FILING;
using namespace PIXELS::SESSION::CONVERT;
namespace HEAD = PIXELS::CONVERT::HEAD;

constexpr Whole MOST = 100'000'000;

struct Fetch {
  String path;
  Vector<Byte> bytes;
  HEAD::Head head;
  Image image;
  Reading reading = READING;
};

auto made(PIXELS::CONVERT::Raster raster, Whole turn)
  -> std::shared_ptr<const PIXELS::CONVERT::Source> {
  return std::make_shared<const PIXELS::CONVERT::Source>(
    PIXELS::CONVERT::source(std::move(raster), turn));
}

void begun(Fetch &fetch) {
  const DISK::Answer read =
    DISK::read(fetch.path, fetch.bytes, FILING::LARGEST);
  if (read == DISK::DONE) fetch.head = HEAD::read(fetch.bytes);
  const Flag large = fetch.head.w * fetch.head.h > ::MOST;
  if (read == DISK::LARGE || large)
    fetch.reading = LARGE;
  else if (fetch.head.form == HEAD::NEITHER)
    fetch.reading = UNREADABLE;
}

void decoded(Fetch &fetch) {
  PIXELS::CONVERT::Raster raster = FILING::decoded(fetch.bytes);
  fetch.bytes = {};
  if (raster.pixels.empty()) return void(fetch.reading = UNREADABLE);
  fetch.image.source = ::made(std::move(raster), fetch.head.turn);
}

auto turned(Fetch &fetch) -> Flag {
  if (fetch.bytes.empty() && !fetch.image.source) {
    ::begun(fetch);
  } else if (!fetch.image.source) {
    ::decoded(fetch);
  } else {
    fetch.image.palette =
      FILING::coloured(fetch.image.source->full, fetch.image.name);
    fetch.reading = READY;
  }
  return fetch.reading != READING;
}

void coming(WORK::Job job) {
  bench().coming = std::move(job);
  bench().reading = READING;
}

}  // namespace

void PIXELS::SESSION::CONVERT::open(const String &path) {
  const auto fetch = std::make_shared<Fetch>();
  fetch->path = path;
  fetch->image.name = std::filesystem::path(path).stem().string();
  fetch->image.read = true;
  ::coming(
    {.turn = [fetch] { return ::turned(*fetch); },
     .land = [fetch] { landed(std::move(fetch->image), fetch->reading); },
     .drop = nullptr});
}

void PIXELS::SESSION::CONVERT::take(Whole document, const String &unnamed) {
  if (!DOCUMENTS::GET::stands(document)) return;
  const auto image = std::make_shared<Image>();
  const auto making = std::make_shared<Making>();
  making->picture = DOCUMENTS::GET::picture(document);
  image->name = called(document, unnamed);
  image->palette = making->picture.palette;
  making->step = [image](Making &made) {
    image->source = ::made(std::move(*made.flat), 1);
    return true;
  };
  ::coming(
    {.turn = [making] { return turn(*making); },
     .land = [image] { landed(std::move(*image), READY); },
     .drop = nullptr});
}
