// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <functional>
#include <memory>

#include <common.hpp>
#include <threads.hpp>

namespace PIXELS::WORK {

struct Job {
  std::function<Flag()> turn;
  std::function<void()> land;
  std::function<void()> drop;
};

using Part = std::function<Flag(Whole part)>;

struct Hand {
  THREADS::Signal asked{THREADS::EMPTY};
  THREADS::Signal made{THREADS::EMPTY};
  THREADS::Worker worker;
};

constexpr Whole HANDS = 3;

struct Desk {
  explicit Desk(Flag threaded) : threaded(threaded) {}
  Desk(const Desk &) = delete;
  auto operator=(const Desk &) -> Desk & = delete;
  ~Desk();
  const Flag threaded;
  Flag standing = false;
  Job job;
  Vector<Job> waiting;
  Vector<Job> dropped;
  THREADS::Signal asked{THREADS::EMPTY};
  THREADS::Signal made{THREADS::EMPTY};
  THREADS::Shared<Flag> halted{false};
  const Part *part = nullptr;
  Whole parts = 0;
  std::array<Hand, HANDS> hands;
  THREADS::Worker worker;
};

auto create(Flag threaded) -> std::unique_ptr<Desk>;

void ask(Desk &desk, Job job);

auto halt(Desk &desk) -> Flag;

void turn(Desk &desk);

auto share(Desk &desk, Whole parts, const Part &part) -> Flag;

void settle(Desk &desk);

void hold(Flag held);

void close(Desk &desk);

namespace GET {

auto busy(const Desk &desk) -> Flag;

}  // namespace GET

}  // namespace PIXELS::WORK
