// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/platform/selection.hpp>

#if SR_PLATFORM == SR_WINDOWS
#include <algorithm>
#include <cstring>

#include <io.h>

#include "disk.system.hpp"
#include "disk.win32.hpp"

namespace {
using namespace PIXELS;
using namespace PIXELS::DISK;

constexpr Whole PIECE = Whole{1} << 16;
constexpr Whole HALF = 2;

auto written(Handle handle, const Byte *bytes, Whole count) -> Answer {
  while (count > 0) {
    const int moved =
      ::_write(handle, bytes, unsigned(std::min(count, ::PIECE)));
    if (moved <= 0) return SYSTEM::answered(UNWRITABLE);
    bytes += moved;
    count -= Whole(moved);
  }
  return DONE;
}

auto moved(const std::wstring &from, const std::wstring &to) -> Flag {
  return ::MoveFileExW(
           from.c_str(), to.c_str(),
           MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}

auto forced(const std::wstring &from, const std::wstring &to) -> Flag {
  const Whole size = to.size() * sizeof(to.front());
  Vector<Byte> room(sizeof(FILE_RENAME_INFO) + size);
  auto *asked = reinterpret_cast<FILE_RENAME_INFO *>(room.data());
  asked->Flags =
    FILE_RENAME_FLAG_REPLACE_IF_EXISTS | FILE_RENAME_FLAG_POSIX_SEMANTICS;
  asked->FileNameLength = DWORD(size);
  std::memcpy(asked->FileName, to.data(), size);
  const HANDLE file = ::CreateFileW(
    from.c_str(), DELETE | SYNCHRONIZE, WINDOWS::SHARED, nullptr, OPEN_EXISTING,
    0, nullptr);
  if (file == INVALID_HANDLE_VALUE) return false;
  const BOOL done = ::SetFileInformationByHandle(
    file, FileRenameInfoEx, asked, DWORD(room.size()));
  ::CloseHandle(file);
  return done != 0;
}

}  // namespace

auto PIXELS::DISK::SYSTEM::read(Handle handle, Vector<Byte> &bytes, Whole most)
  -> Answer {
  const Whole last = bytes.size() + most;
  while (bytes.size() < last) {
    const Whole from = bytes.size(), piece = std::min(::PIECE, last - from);
    bytes.resize(from + piece);
    const int moved = ::_read(handle, bytes.data() + from, unsigned(piece));
    bytes.resize(from + Whole(std::max(moved, 0)));
    if (moved < 0) return SYSTEM::answered(UNREADABLE);
    if (moved == 0) return DONE;
  }
  return DONE;
}

auto PIXELS::DISK::SYSTEM::write(Handle handle, const Byte *bytes, Whole count)
  -> Answer {
  if (failing() == WRITE) return UNWRITABLE;
  if (failing() != ROOM) return ::written(handle, bytes, count);
  const Answer half = ::written(handle, bytes, count / ::HALF);
  return half == DONE ? FULL : half;
}

auto PIXELS::DISK::SYSTEM::rename(const String &from, const String &to)
  -> Answer {
  const std::wstring old = WINDOWS::wide(from), place = WINDOWS::wide(to);
  if (::moved(old, place)) return DONE;
  const Answer answer = answered(UNWRITABLE);
  return ::forced(old, place) ? DONE : answer;
}
#endif
