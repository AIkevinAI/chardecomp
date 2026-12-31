#pragma once

#include <map>

class CAccountClientPacketLengthMgr {
public:
  struct lcLength {
    /* 0000 */ int unknown_0000;
    /* 0004 */ int unknown_0004;
  };

  struct lcPacketLength {
    enum enumType {
      TYPE_VARIABLE = 0,
      TYPE_FIXED = 1,
      TYPE_INVALID = -1,
    };

    /* 0000 */ unsigned int m_MaxSize;
    /* 0004 */ unsigned int m_MinSize;
    /* 0008 */ enumType m_Type;

    // INLINED
    lcPacketLength(const unsigned int in_MaxSize, const unsigned int in_MinSize, const enumType in_Type)
        : m_MaxSize(in_MaxSize), m_MinSize(in_MinSize), m_Type(in_Type) {}
  };

  static CAccountClientPacketLengthMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ std::map<int, lcLength> m_LengthMap;

  CAccountClientPacketLengthMgr();
  virtual ~CAccountClientPacketLengthMgr();

  lcPacketLength GetPacketLength(const int in_PacketID);
};
