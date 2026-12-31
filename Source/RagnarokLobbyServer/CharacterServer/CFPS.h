#pragma once

class CFPS {
public:
  /* 0008 */ __int64 m_Count;
  /* 0010 */ __int64 m_Sum;
  /* 0018 */ __int64 m_Max;
  /* 0020 */ __int64 m_StartTime;
  /* 0028 */ bool m_isStarted;

  CFPS();
  virtual ~CFPS();

  void Check(const __int64 in_Period);
};
