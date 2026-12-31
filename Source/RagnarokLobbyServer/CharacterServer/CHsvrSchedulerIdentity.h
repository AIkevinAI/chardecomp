#pragma once

class CHsvrSchedulerIdentity {
public:
  static CHsvrSchedulerIdentity* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ unsigned int m_IdentityCnt;

  // INLINED
  CHsvrSchedulerIdentity() : m_IdentityCnt(3) {
    m_bOK = true;
  }

  // INLINED
  virtual ~CHsvrSchedulerIdentity() {}

  unsigned int Get();
};

// INLINED
inline CHsvrSchedulerIdentity* InstanceCHsvrSchedulerIdentity() {
  return CHsvrSchedulerIdentity::m_cpSelf;
}
