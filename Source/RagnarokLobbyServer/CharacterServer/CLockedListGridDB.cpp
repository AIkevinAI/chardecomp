#include "CLockedListGridDB.h"

#include <stddef.h>

C_ASSERT(offsetof(CLockedListGridDB, m_cs) == 0x20);
C_ASSERT(offsetof(CLockedListGridDB, unknown_00CC) == 0xCC);

// GLOBAL: gl_00250
CLockedListGridDB* CLockedListGridDB::m_cpSelf = NULL;

// GLOBAL: gl_00249
CLockedListGridDB g_LockedListGridDB;

// OFFSET: 0x0041BA5E
// FUNCTION: fn_00729
CLockedListGridDB::CLockedListGridDB() {}

// OFFSET: 0x0041BAC5
// FUNCTION: fn_00730
CLockedListGridDB::~CLockedListGridDB() {}
