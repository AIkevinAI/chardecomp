#pragma once

#include <string>

class NRecycleObject {
public:
  /* 0004 */ const std::string m_Name;

  virtual void Reset() = 0;

  // OFFSET: 0x0041E518
  // FUNCTION: fn_00833
  virtual ~NRecycleObject() {}

  NRecycleObject(const std::string in_Name);
  const std::string GetName() const;
};
