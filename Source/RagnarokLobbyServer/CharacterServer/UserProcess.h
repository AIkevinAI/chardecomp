#pragma once

#include "CharInfo.h"
#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"
#include "RagnarokLobbyServer/Network3/Process.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"

#include <tuple>

class CUserProcess;
class CUserSessionObject;

struct USERINFO {
  /* 0000 */ CUserProcess* pProcess;
  /* 0004 */ DWORD dwSessionID;
  /* 0008 */ DWORD GID;
  /* 000C */ DWORD CharNum;
  /* 0010 */ int ServerID;
  /* 0014 */ char unknown_0014;
  /* 0015 */ char Birthday[24];
  /* 002D */ char unknown_002D;
  /* 002E */ char ID[25];
  /* 0047 */ char unknown_0047;
  /* 0048 */ char Email[50];
  /* 007A */ char unknown_007A[2];
  /* 007C */ DWORD AuthCode;
  /* 0080 */ DWORD IP;
  /* 0084 */ DWORD AID;
  /* 0088 */ char unknown_0088[0x54];
  /* 00DC */ int PremiumInfo;
  /* 00E0 */ int RateType;
  /* 00E4 */ char unknown_00E4[2];
  /* 00E6 */ bool bNotAvailSecondPW;
  /* 00E7 */ bool bAuthSecondPW;
  /* 00E8 */ bool bSkipSecondPW;
  /* 00E9 */ bool bMovedServer;
  /* 00EA */ char unknown_00EA[2];
};

C_ASSERT(sizeof(USERINFO) == 0xEC);

class CUserProcess : public CProcess, public CAsyncProcess {
public:
  class CSendChar {
  public:
    /* 0004 */ int m_SendCount;
    /* 0008 */ int m_Index;
    /* 000C */ bool m_bComplete;

    // INLINED
    CSendChar() {
      Reset();
    }

    // OFFSET: 0x00414613
    // FUNCTION: fn_00642
    virtual ~CSendChar() {}

    // INLINED
    void Reset() {
      m_SendCount = 0;
      m_bComplete = false;
      m_Index = 0;
    }
  };

  /* 003C */ char m_bAuthRequested;
  /* 003D */ bool m_bAuthed;
  /* 003E */ char unknown_003E[0x1A];
  /* 0058 */ int m_nAccessibleMapGID;
  /* 005C */ bool m_bCharSelected;
  /* 0060 */ DWORD m_dwAID;
  /* 0064 */ int m_nPasswordSeed;
  /* 0068 */ bool unknown_0068;
  /* 0069 */ char unknown_0069[3];
  /* 006C */ CCharInfoList m_CharInfoList;
  /* 0078 */ int m_nSelectedCharIndex;
  /* 007C */ unsigned char m_PasswordFailCount;
  /* 007D */ char unknown_007D[3];
  /* 0080 */ CSendChar m_SendChar;
  /* 0090 */ CUserSessionObject* m_pSession;

  CUserProcess();
  virtual ~CUserProcess();

  virtual bool CloseOuter(DWORD in_dwSessionID, DWORD in_dwTime);
  virtual void Send(char* in_pBuf, DWORD in_dwLen, DWORD in_dwSessionID, bool in_bBroadCast);
  virtual bool OnRecv(char* buffer, int* len);
  virtual bool OnConnect();
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum);
  virtual bool ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize);

  void Open(unsigned int in_dwSessionID, unsigned int in_dwIP);
  void SetDisconnectTime(DWORD in_dwSessionID, DWORD in_dwTime);
  bool MakeChar(
    DWORD in_dwSessionID, char* in_pCharName, int in_nCharNum, short in_Head, unsigned char in_HeadPalette, int in_nJob, unsigned char in_Sex
  );
  bool OnMakeChar(DWORD in_dwSessionID, const char* in_pPacket);
  void SetSession(CUserSessionObject* in_pSession);
  NIPAddr GetIPAddr();
  std::tuple<bool, bool, CHARINFO*> AddMakeCharInfo(DWORD in_dwSessionID, const USERINFO& in_UserInfo, int in_nCharNum);
  CHARINFO* GetCharInfoByGID(DWORD in_dwGID);
  bool UpdateMapnameByRestart(int in_CharNum);
  bool IsExistChar(DWORD in_dwGID);
  bool LoadCharInfo(DWORD in_dwAID);
  bool UpdateCharStartMap(int in_nCount);
  void OnAccountPacket(char* in_pPacket, DWORD in_dwSessionID, int in_RateType);
  bool SendCharInfo(int in_GID);
  bool ProcessPacket_CH_PING(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_Available_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket);
  bool SendCharInfoPerPage();
  bool ProcessPacket_CH_SELECT_ACCESSIBLE_MAPNAME(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_DELETE_CHAR3_RESERVED(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_ENTER(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_SELECT_CHAR(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_REQ_CHANGE_CHARACTER_SLOT(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_ChangeCharacterName(DWORD in_dwSessionID, char* in_pPacket);
  bool SortCharSlot(int in_nExceptCharNum);
  bool ProcessPacket_CH_DELETE_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_EDIT_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_MAKE_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_NOT_Available_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_Second_Passwd_Ack(DWORD in_dwSessionID, char* in_pPacket);
  bool CheckAccessibleMap(DWORD in_dwSessionID, int in_GID, const char* in_pMapName, int in_ZSID);
  CHARINFO* FindCharInfo(DWORD in_dwGID);
  bool ProcessPacket_CH_CHARACTER_PASSWORD(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_DELETE_CHAR3_CANCEL(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_DELETE_CHAR3(DWORD in_dwSessionID, char* in_pPacket);
  bool ProcessPacket_CH_DELETE_CHAR3_EXT(DWORD in_dwSessionID, char* in_pPacket);
  void SendSecondPasswdLogin(DWORD in_dwAID, DWORD in_dwSessionID, bool in_bAuthSecondPW, bool in_bSkipSecondPW);
};

static_assert(sizeof(CUserProcess) == 0x94, "");

void SetUserInfoServerID(USERINFO* in_pUserInfo, int in_ServerID);
