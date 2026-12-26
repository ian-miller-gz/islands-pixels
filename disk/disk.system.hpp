// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "disk.handle.hpp"

namespace PIXELS::DISK::SYSTEM {

enum Way { READING, MAKING, APPENDING };

auto answered(Answer refused) -> Answer;

auto open(const String &path, Way way, Handle &handle) -> Answer;

auto lock(Handle handle, Flag shared = false) -> Answer;

auto read(Handle handle, Vector<Byte> &bytes, Whole most) -> Answer;

auto write(Handle handle, const Byte *bytes, Whole count) -> Answer;

auto sync(Handle handle) -> Answer;

auto cut(Handle handle, Whole size) -> Answer;

auto stand(Handle handle, Stand &stand) -> Answer;

auto rename(const String &from, const String &to) -> Answer;

void settle(const String &path);

auto same(Handle handle, const String &path) -> Flag;

auto spelled(const String &path) -> String;

auto allowed(const String &folder) -> Flag;

void permit(Handle handle, const String &path);

void close(Handle &handle);

}  // namespace PIXELS::DISK::SYSTEM

namespace PIXELS::DISK {

auto failing() -> Failure;

}  // namespace PIXELS::DISK
