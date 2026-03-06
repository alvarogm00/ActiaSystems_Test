#include "../Include/Module3.h"

bool Module3::Process(const ByteArray& in, ByteArray& out)
{
  Record rec{ std::chrono::system_clock::now(), in };
  m_records.push_back(std::move(rec));

  std::ostringstream oss;
  oss << "\n══════════════════════════════════════════════════════\n";
  oss << "  Records so far: " << m_records.size() << "\n";
  oss << "──────────────────────────────────────────────────────\n";

  for (std::size_t i = 0; i < m_records.size(); ++i) {
    oss << "  [" << std::setw(4) << (i + 1) << "]  "
      << formatTimestamp(m_records[i].timestamp)
      << "  len=" << std::setw(3) << m_records[i].data.size()
      << "  bytes=";
    printBytes(oss, m_records[i].data);
    oss << '\n';
  }
  oss << "══════════════════════════════════════════════════════\n";

  {
    std::scoped_lock lock(m_coutMutex);
    std::cout << oss.str() << std::flush;
  }

  return false;
}

std::string Module3::formatTimestamp(const std::chrono::system_clock::time_point& tp)
{
  const std::time_t tt = std::chrono::system_clock::to_time_t(tp);
  const auto        ms = std::chrono::duration_cast<std::chrono::milliseconds>(
    tp.time_since_epoch()) % 1000;

  std::ostringstream oss;
  oss << std::put_time(std::gmtime(&tt), "%Y-%m-%dT%H:%M:%S")
    << '.' << std::setfill('0') << std::setw(3) << ms.count() << 'Z';
  return oss.str();
}

void Module3::printBytes(std::ostringstream& oss, const ByteArray& data)
{
  // Printeamos 16 bytes como hex como mucho para legibilidad
  constexpr std::size_t kMaxPrint = 16;
  const std::size_t     limit = std::min(data.size(), kMaxPrint);

  oss << std::hex << std::setfill('0');
  for (std::size_t i = 0; i < limit; ++i) {
    if (i) oss << ' ';
    oss << std::setw(2) << static_cast<unsigned>(data[i]);
  }
  if (data.size() > kMaxPrint)
    oss << " …";
  oss << std::dec << std::setfill(' ');
}