#include "NDateTime.h"

// OFFSET: 0x00436C6E
// FUNCTION: fn_01823
NDateTime::NDateTime(const TIMESTAMP_STRUCT in_TimeStamp) {
  this->Set(in_TimeStamp.year, in_TimeStamp.month, in_TimeStamp.day, in_TimeStamp.hour, in_TimeStamp.minute, in_TimeStamp.second);
}

// FOLDED: fn_00838
NDateTime::~NDateTime() {}

// OFFSET: 0x00436CA9
// FUNCTION: fn_01824
NDateTime::operator TIMESTAMP_STRUCT() {
  if (m_Time < 0) {
    m_Time = 0;
  }

  TIMESTAMP_STRUCT result = {0};
  tm t = *_localtime32(&m_Time);
  result.year = t.tm_year + 1900;
  result.month = t.tm_mon + 1;
  result.day = t.tm_mday;
  result.hour = t.tm_hour;
  result.minute = t.tm_min;
  result.second = t.tm_sec;
  result.fraction = 0;
  return result;
}

// OFFSET: 0x00436D1D
// FUNCTION: fn_01825
void NDateTime::Set(const int in_Year, const int in_Month, const int in_Day, const int in_Hour, const int in_Min, const int in_Sec) {
  tm t = {0};
  t.tm_sec = in_Sec;
  t.tm_min = in_Min;
  t.tm_hour = in_Hour;
  t.tm_mday = in_Day;
  t.tm_mon = in_Month - 1;
  t.tm_year = in_Year - 1900;
  m_Time = _mktime32(&t);
}
