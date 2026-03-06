#pragma once

#include "BaseModule.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>


class Module3 final : public BaseModule
{
public:
  struct Record {
    std::chrono::system_clock::time_point timestamp;
    ByteArray                             data;
  };

protected:
  bool Process(const ByteArray& in, ByteArray& out) override;

private:
  static std::string formatTimestamp(const std::chrono::system_clock::time_point& tp);

  static void printBytes(std::ostringstream& oss, const ByteArray& data);


  std::vector<Record> m_records;
  std::mutex m_coutMutex;
};
