#pragma once

class CUserVerify {
public:
  static CUserVerify* m_cpSelf;

  /* 0004 */ bool m_bOK;

  virtual ~CUserVerify();

  void Process();
};
