#pragma once

#include <windows.h>

#include <memory>
#include <set>

template <typename T>
class NSchedulerTask {
public:
  /* 0004 */ unsigned int m_Identity;
  /* 0008 */ unsigned long m_Time;

  // OFFSET: 0x0041EF53
  // FUNCTION: fn_00865
  virtual bool operator()(T* in_cpOwner) {
    return true;
  }

  // INLINED
  virtual ~NSchedulerTask() {}

  // INLINED
  NSchedulerTask(const unsigned int in_Identity, const unsigned long in_Time) : m_Identity(in_Identity), m_Time(in_Time) {}

  // INLINED
  __forceinline unsigned long GetTime() const {
    return m_Time;
  }
};

template <typename T>
class NScheduler {
public:
  class lcTaskCompare {
  public:
    // INLINED
    bool operator()(const std::tr1::shared_ptr<NSchedulerTask<T> >& in_lhs, const std::tr1::shared_ptr<NSchedulerTask<T> >& in_rhs) const {
      return in_lhs->GetTime() < in_rhs->GetTime();
    }
  };

  typedef std::multiset<std::tr1::shared_ptr<NSchedulerTask<T> >, lcTaskCompare> TASKCONTAINER;

  /* 0004 */ TASKCONTAINER m_Tasks;

  virtual ~NScheduler();

  NScheduler();
  void Insert(std::tr1::shared_ptr<NSchedulerTask<T> >& in_Task);
  bool Process(T* in_cpOwner);

  // INLINED
  void Init() {
    m_Tasks.clear();
  }
};

// OFFSET: 0x00422DBC
// FUNCTION: fn_01046
// OFFSET: 0x00424957
// FUNCTION: fn_01127
// OFFSET: 0x0041EC71
// FUNCTION: fn_00854
template <typename T>
NScheduler<T>::NScheduler() {}

// OFFSET: 0x00422EE6
// FUNCTION: fn_01049
// OFFSET: 0x00424A96
// FUNCTION: fn_01131
// OFFSET: 0x0041EE2D
// FUNCTION: fn_00859
template <typename T>
NScheduler<T>::~NScheduler() {
  m_Tasks.clear();
}

// OFFSET: 0x00423158
// FUNCTION: fn_01063
// OFFSET: 0x00424CBD
// FUNCTION: fn_01144
// OFFSET: 0x0041F5E7
// FUNCTION: fn_00890
template <typename T>
void NScheduler<T>::Insert(std::tr1::shared_ptr<NSchedulerTask<T> >& in_Task) {
  if (in_Task.get() != NULL) {
    m_Tasks.insert(in_Task);
  }
}

// OFFSET: 0x00423265
// FUNCTION: fn_01066
// OFFSET: 0x00424D67
// FUNCTION: fn_01146
// OFFSET: 0x0041F681
// FUNCTION: fn_00892
template <typename T>
bool NScheduler<T>::Process(T* in_cpOwner) {
  typename TASKCONTAINER::iterator iter = m_Tasks.begin();
  if (iter == m_Tasks.end()) {
    return false;
  }

  std::tr1::shared_ptr<NSchedulerTask<T> > Task = *iter;
  if (Task->GetTime() > timeGetTime()) {
    return false;
  }

  m_Tasks.erase(iter);
  if (!(*Task)(in_cpOwner)) {
    this->Insert(Task);
  }
  return true;
}
