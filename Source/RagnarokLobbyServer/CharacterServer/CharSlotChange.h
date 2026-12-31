#pragma once

class CCharSlotChange {
public:
  static CCharSlotChange* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;

  // INLINED
  virtual ~CCharSlotChange() {}

  // INLINED
  CCharSlotChange() : m_bOK(true) {}

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  bool ChangeCharSlot(int in_AID, int in_SourceGID, int in_DestGID, int in_ChrSlotCnt, int in_SourceSlot, int in_DestSlot);
};
