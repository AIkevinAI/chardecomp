#pragma once

#include <map>
#include <string>
#include <utility>

struct SStartMap {
  /* 0000 */ int xPos;
  /* 0004 */ int yPos;
  /* 0008 */ char mapname[16];
  /* 0018 */ int restartXPos;
  /* 001C */ int restartYPos;
  /* 0020 */ char restartMapname[16];
};

class CStartMapMgr {
public:
  static CStartMapMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0000 */ bool m_bOK;
  /* 0004 */ std::string m_FileName;
  /* 001C */ std::multimap<int, SStartMap> m_StartMaps;

  CStartMapMgr();
  ~CStartMapMgr();

  bool Init();
  bool Load();
  std::pair<bool, const SStartMap*> GetStartMap(int in_nJob);
  void SetStartMap(const char* in_pJobName, const char* in_pMapName, int in_xPos, int in_yPos, const char* in_pRestartMapName, int in_restartXPos,
                   int in_restartYPos);
};
