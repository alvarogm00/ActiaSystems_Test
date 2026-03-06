#include "BaseModule.h"

#include <algorithm>
#include <chrono>
#include <random>
#include <thread>

class Module1Test : public BaseModule
{
public:
  void Receive(ByteArray) override {}

private:
  void Run() override;
};