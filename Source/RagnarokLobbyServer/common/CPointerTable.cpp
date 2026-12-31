#include "CPointerTable.h"

// OFFSET: 0x00431F43
// FUNCTION: fn_01634
CPointerTable::CPointerTable() {
  for (int i = 0; i < 0x10000; ++i) {
    m_pTable[i] = NULL;
  }
}

// OFFSET: 0x00431F55
// FUNCTION: fn_03478
CPointerTable::~CPointerTable() {
  for (int i = 0; i < 0x10000; ++i) {
    if (m_pTable[i] != NULL) {
      delete m_pTable[i];
      m_pTable[i] = NULL;
    }
  }
}
