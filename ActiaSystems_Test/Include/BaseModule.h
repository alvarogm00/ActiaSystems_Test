#pragma once

#include "IModule.h"

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>


class BaseModule : public IModule
{
public:
  static constexpr std::size_t kMaxQueueSize = 100;

  BaseModule() : m_running(false), m_next(nullptr) {}

  ~BaseModule() override { Stop(); }


  void SetNext(IModule* next) noexcept override { m_next = next; }

  void Receive(ByteArray data) override;

  void Start() override;

  void Stop() override;

protected:

  virtual bool Process([[maybe_unused]] const ByteArray& in,
    [[maybe_unused]] ByteArray& out)
  {
    return false;
  }

  virtual void Run();

  void Forward(ByteArray data);

  std::atomic<bool> m_running;

private:
  IModule* m_next;
  std::queue<ByteArray>   m_queue;
  std::mutex              m_queueMutex;
  std::condition_variable m_queueCV;
  std::condition_variable m_notFull;
  std::thread             m_thread;
};
