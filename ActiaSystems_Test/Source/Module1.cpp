#include "../Include//Module1.h"

void Module1::Run()
{
  std::random_device              rd;
  std::mt19937                    rng(rd());
  std::uniform_int_distribution<> lenDist(1, 100);
  std::uniform_int_distribution<> byteDist(0, 255);

  while (m_running) {
    const std::size_t len = static_cast<std::size_t>(lenDist(rng));

    ByteArray buf(len);
    std::generate(buf.begin(), buf.end(),
      [&] { return static_cast<uint8_t>(byteDist(rng)); });

    Forward(std::move(buf));

    std::this_thread::sleep_for(std::chrono::milliseconds(kSleepMs));
  }
}