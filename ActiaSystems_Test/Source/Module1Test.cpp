#include "../Include/Module1Test.h"

void Module1Test::Run()
{
  const std::vector<ByteArray> testArrays = {
      { 0x00, 0x01, 0x02, 0xAA, 0xBB },           // match al inicio
      { 0xFF, 0xEE, 0x00, 0x01, 0x02 },            // match al final
      { 0x11, 0x00, 0x01, 0x02, 0x33, 0x44 },      // match en medio
      { 0xAA, 0xBB, 0xCC },                         // SIN match → Module2 descarta
      { 0x00, 0x01, 0x02 },                         // match exacto mínimo
  };

  int cycle = 0;
  while (m_running) {
    const ByteArray& arr = testArrays[cycle % testArrays.size()];
    Forward(ByteArray(arr));

    cycle++;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
  }
}