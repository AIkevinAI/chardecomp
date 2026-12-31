#pragma once

class NInter {
public:
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) = 0;

  // INLINED
  NInter() {}

  // OFFSET: 0x0040BC95
  // FUNCTION: fn_00345
  virtual ~NInter() {}
};
