#include "../Include/IModule.h"
#include "../Include/Module1.h"
#include "../Include/Module2.h"
#include "../Include/Module3.h"
#include "../Include/Module1Test.h"

std::unique_ptr<IModule> createModule1()
{
  return std::make_unique<Module1>();
}

std::unique_ptr<IModule> createModule2(ByteArray needle)
{
  return std::make_unique<Module2>(std::move(needle));
}

std::unique_ptr<IModule> createModule3()
{
  return std::make_unique<Module3>();
}

std::unique_ptr<IModule> createModule1Test()
{
  return std::make_unique<Module1Test>();
}