#include "ActiaSystems_Test.h"
#include "Include/IModule.h"

#include <chrono>
#include <thread>

std::unique_ptr<IModule> createModule1();
std::unique_ptr<IModule>  createModule2(ByteArray needle);
std::unique_ptr<IModule>  createModule3();
std::unique_ptr<IModule>  createModule1Test();

int main()
{
  // Genera siempre las mismas series de bytes para comprobar que funciona
  //auto m1 = createModule1Test();
  
  auto m1 = createModule1();
  auto m2 = createModule2({ 0x00, 0x01, 0x02 });
  auto m3 = createModule3();

  m1->SetNext(m2.get());
  m2->SetNext(m3.get());

  m3->Start();
  m2->Start();
  m1->Start();

  std::this_thread::sleep_for(std::chrono::seconds(100));

  m1->Stop();
  m2->Stop();
  m3->Stop();

  //delete m1;
  //delete m2;
  //delete m3;

  return 0;
}
