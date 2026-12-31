#include "NOutputTextMgr.h"

#include "NSyncObject.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <new>

// GLOBAL: gl_00028
NOutputTextMgr* NOutputTextMgr::m_cpSelf = NULL;

// OFFSET: 0x0043205C
// FUNCTION: fn_01638
NOutputTextMgr::NOutputTextMgr() : m_LineCnt(0) {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x00432115
// FUNCTION: fn_01642
NOutputTextMgr::~NOutputTextMgr() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00432172
// FUNCTION: fn_01644
bool NOutputTextMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) NOutputTextMgr();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004321DC
// FUNCTION: fn_01645
void NOutputTextMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004321F4
// FUNCTION: fn_01646
unsigned int NOutputTextMgr::GetMaxLineCnt() {
  NSyncObject sync(m_CS);
  return m_LineCnt;
}

// OFFSET: 0x00432229
// FUNCTION: fn_01647
std::string NOutputTextMgr::GetText(const unsigned int in_LineCnt) {
  NSyncObject sync(m_CS);
  std::map<unsigned int, std::vector<char> >::const_iterator iter = m_Note.find(in_LineCnt);
  if (iter == m_Note.end()) {
    return "";
  }
  return std::string(iter->second.begin(), iter->second.end());
}

// OFFSET: 0x00432299
// FUNCTION: fn_01648
void NOutputTextMgr::Insert(std::string in_Text) {
  if (this == NULL) {
    return;
  }

  NSyncObject sync(m_CS);
  SYSTEMTIME st;
  GetLocalTime(&st);
  char buffer[2048] = "00:00:00:0000";
  sprintf_s(buffer, sizeof(buffer), "[%02d:%02d:%02d:%04d] %s", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, in_Text.c_str());

  ++m_LineCnt;
  m_Note.insert(std::make_pair(m_LineCnt, std::vector<char>(buffer, buffer + strlen(buffer))));
  if (m_Note.size() > 50) {
    m_Note.erase(m_Note.begin());
  }
}

// OFFSET: 0x00432407
// FUNCTION: fn_01649
void NOutputTextMgr::InsertFmt(const char* in_pFmt, ...) {
  if (this == NULL) {
    return;
  }

  va_list ap;
  va_start(ap, in_pFmt);
  char buffer[2049] = {0};
  _vsnprintf(buffer, 2048, in_pFmt, ap);
  va_end(ap);
  this->Insert(buffer);
}
