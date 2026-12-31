#pragma once

#include <windows.h>
#include <sql.h>
#include <time.h>

class NDateTime {
public:
  /* 0000 */ __time32_t m_Time;

  NDateTime(const __time32_t in_Time);
  NDateTime(const TIMESTAMP_STRUCT in_TimeStamp);
  ~NDateTime();

  operator TIMESTAMP_STRUCT();
  void Set(const int in_Year, const int in_Month, const int in_Day, const int in_Hour, const int in_Min, const int in_Sec);

  // INLINED
  operator __time32_t() const {
    return m_Time;
  }
};
