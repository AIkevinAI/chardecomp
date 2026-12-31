#include "CharSlotChange.h"

#include "Character.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionHandler.h"

#include <new>

// GLOBAL: gl_00055
CCharSlotChange* CCharSlotChange::m_cpSelf = NULL;

// OFFSET: 0x0041D539
// FUNCTION: fn_00782
bool CCharSlotChange::ChangeCharSlot(int in_AID, int in_SourceGID, int in_DestGID, int in_ChrSlotCnt, int in_SourceSlot, int in_DestSlot) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  SQLINTEGER cbNumber = 0;
  int result = 0;
  handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &result, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_AID, 0, &cbNumber);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_SourceGID, 0, &cbNumber);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_DestGID, 0, &cbNumber);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_ChrSlotCnt, 0, &cbNumber);
  handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_SourceSlot, 0, &cbNumber);
  handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_DestSlot, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{ ? = call usp_change_char_slot( ?, ?, ?, ?, ?, ? ) }");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharSlotChange.cpp", 71, NULL);
      handler.Disconnect();
    }
    return false;
  }

  if (result == 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "CharSlotChange.cpp", 80, "[STEP] [AID:%d] Change CHR Slot DB Error : Error DB Process or Does not really exist CharInfo.", in_AID
    );
    return false;
  } else if (result == -1) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "CharSlotChange.cpp", 85, "[STEP] [AID:%d] Change CHR Slot DB Error : Different Current Slot Cnt Data. [ChrSlotCnt:%d]", in_AID, in_ChrSlotCnt
    );
    return false;
  } else if (result == -2) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "CharSlotChange.cpp", 90, "[STEP] [AID:%d] Change CHR Slot DB Error : Wrong AID. [InputGID:%d]", in_AID, in_SourceGID
    );
    return false;
  }
  return true;
}

// OFFSET: 0x0041D6F5
// FUNCTION: fn_00783
bool CCharSlotChange::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CCharSlotChange();
  if (m_cpSelf == NULL) {
    return false;
  }

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }

  return true;
}

// OFFSET: 0x0041D762
// FUNCTION: fn_00784
void CCharSlotChange::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
