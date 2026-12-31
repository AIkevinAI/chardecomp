#pragma once

#include <windows.h>

class NToggleButton {
public:
  /* 0004 */ HWND m_hWnd;
  /* 0008 */ int m_nID;
  /* 000C */ int m_nX;
  /* 0010 */ int m_nY;
  /* 0014 */ int m_nWidth;
  /* 0018 */ int m_nHeight;

  NToggleButton(int id);
  virtual ~NToggleButton();

  void Create(HWND parent, HINSTANCE instance, int x, int y, int width, int height, LPCSTR text);
};
