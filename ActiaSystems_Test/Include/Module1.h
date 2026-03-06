#pragma once

#include "BaseModule.h"

#include <algorithm>
#include <chrono>
#include <random>
#include <thread>


class Module1 final : public BaseModule
{
public:
  static constexpr unsigned kSleepMs = 1;

  void Receive(ByteArray data) override {}

private:
  void Run() override;
};

