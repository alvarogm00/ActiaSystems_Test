#pragma once

#include "BaseModule.h"

#include <algorithm>


class Module2 final : public BaseModule
{
public:
  explicit Module2(ByteArray needle) : m_needle(std::move(needle)) {}

protected:
  bool Process(const ByteArray& in, ByteArray& out) override;

private:
  const ByteArray m_needle;
};
