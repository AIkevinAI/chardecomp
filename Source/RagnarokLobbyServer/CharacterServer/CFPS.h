#pragma once

class CFPS {
public:
  /* 0008 */ __int64 m_Count;
  /* 0010 */ __int64 m_TotalTime;
  /* 0018 */ __int64 m_MaxTime;
  /* 0020 */ __int64 m_StartTime;
  /* 0028 */ bool m_bChecking;

  virtual ~CFPS();

  CFPS();
  void Check(__int64 in_Period);
};
