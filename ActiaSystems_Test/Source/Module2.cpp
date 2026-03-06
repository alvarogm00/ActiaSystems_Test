#include "../Include/Module2.h"

bool Module2::Process(const ByteArray& in, ByteArray& out)
{
  if (m_needle.empty()) {
    out = in;
    return true;
  }

  const auto it = std::search(in.cbegin(), in.cend(),
    m_needle.cbegin(), m_needle.cend());

  if (it == in.cend())
    return false;

  out = in;    
  return true;
}