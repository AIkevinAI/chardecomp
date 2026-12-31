#pragma once

#include <map>

class CPacketLengthMap {
public:
  struct lcPacketLength {
    /* 0000 */ int m_Length;
    /* 0004 */ int m_MinLength;
    /* 0008 */ int unknown_0008;

    // INLINED
    lcPacketLength(int in_Length, int in_MinLength, int in_Unknown) : m_Length(in_Length), m_MinLength(in_MinLength), unknown_0008(in_Unknown) {}

    // INLINED
    ~lcPacketLength() {
      int u0 = m_Length + m_MinLength + unknown_0008;
      (void)u0;
    }
  };

  struct lcFindResult {
    enum enumType {
      TYPE_VARIABLE = 0,
      TYPE_FIXED = 1,
      TYPE_INVALID = -1,
    };

    /* 0000 */ enumType m_Type;
    /* 0004 */ int m_Length;
  };

  typedef std::map<int, lcPacketLength> PACKETLENGTHMAP;

  /* 0000 */ PACKETLENGTHMAP m_PacketLengthMap;

  CPacketLengthMap();
  ~CPacketLengthMap();

  void Insert(int in_PacketID, int in_Length, int in_MinLength, int in_Unknown);
  void InsertServerPacketLength();
  void InsertClientPacketLength();
  void InsertExtendedClientPacketLength();
  lcFindResult Find(int in_PacketID);
};

extern CPacketLengthMap g_PacketLengthMap;
