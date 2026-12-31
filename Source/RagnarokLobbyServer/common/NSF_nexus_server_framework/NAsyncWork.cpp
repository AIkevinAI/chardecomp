#include "NAsyncWork.h"

// OFFSET: 0x0041E40C
// FUNCTION: fn_00829
NAsyncWork::NAsyncWork(const std::string in_Name) : NRecycleObject(in_Name), m_Time(0) {}

// OFFSET: 0x0041E4E7
// FUNCTION: fn_00832
NAsyncWork::~NAsyncWork() {}

// FOLDED: fn_00239
bool NAsyncWork::Process() {
  return false;
}

// FOLDED: fn_00838
void NAsyncWork::Complete() {}
