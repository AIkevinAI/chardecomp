#include "NToggleButton.h"

// OFFSET: 0x0040E6B5
// FUNCTION: fn_00440
NToggleButton::NToggleButton(int id) {
  m_hWnd = NULL;
  m_nID = id;
  m_nX = 0;
  m_nY = 0;
  m_nWidth = 0;
  m_nHeight = 0;
}

// OFFSET: 0x0040E6DB
// FUNCTION: fn_00441
NToggleButton::~NToggleButton() {}

// OFFSET: 0x0040E702
// FUNCTION: fn_00443
void NToggleButton::Create(HWND parent, HINSTANCE instance, int x, int y, int width, int height, LPCSTR text) {
  m_nX = x;
  m_nY = y;
  m_nWidth = width;
  m_nHeight = height;
  m_hWnd = CreateWindowA("button", text, WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
                         x, y, width, height, parent, reinterpret_cast<HMENU>(m_nID), instance, NULL);
}
