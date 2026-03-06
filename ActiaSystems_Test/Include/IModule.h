#pragma once

#include <cstdint>
#include <vector>

using ByteArray = std::vector<uint8_t>;

class IModule
{
public:
  virtual ~IModule() = default;

  virtual void SetNext(IModule* next) noexcept = 0;

  virtual void Receive(ByteArray data) = 0;

  virtual void Start() = 0;

  virtual void Stop() = 0;
};
