#include "../Include/BaseModule.h"

void BaseModule::Receive(ByteArray data)
{
  std::unique_lock lock(m_queueMutex);

  m_notFull.wait(lock, [this] {
    return m_queue.size() < kMaxQueueSize || !m_running;
    });

  if (!m_running) return;

  m_queue.push(std::move(data));
  m_queueCV.notify_one();
}

void BaseModule::Start()
{
  m_running = true;
  m_thread = std::thread(&BaseModule::Run, this);
}

void BaseModule::Stop()
{
  m_running = false;
  m_queueCV.notify_all();
  m_notFull.notify_all();

  if (m_thread.joinable())
    m_thread.join();
}

void BaseModule::Run()
{
  while (true)
  {
    ByteArray item;
    {
      std::unique_lock lock(m_queueMutex);
      m_queueCV.wait(lock, [this] {
        return !m_queue.empty() || !m_running;
        });

      if (!m_running && m_queue.empty())
        break;

      if (m_queue.empty())
        continue;

      item = std::move(m_queue.front());
      m_queue.pop();
    }
    m_notFull.notify_one();

    ByteArray out;
    if (Process(item, out))
      Forward(std::move(out));
  }
}

void BaseModule::Forward(ByteArray data)
{
  if (m_next)
    m_next->Receive(std::move(data));
}