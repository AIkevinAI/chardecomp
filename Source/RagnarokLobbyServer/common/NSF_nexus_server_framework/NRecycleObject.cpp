#include "NRecycleObject.h"

// OFFSET: 0x0041E467
// FUNCTION: fn_00830
NRecycleObject::NRecycleObject(const std::string in_Name) : m_Name(in_Name) {}

// OFFSET: 0x00445CE0
// FUNCTION: fn_01906
const std::string NRecycleObject::GetName() const {
  return m_Name;
}
