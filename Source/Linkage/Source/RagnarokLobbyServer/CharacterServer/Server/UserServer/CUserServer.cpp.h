#pragma once

#include "RagnarokLobbyServer/CharacterServer/Server/UserServer/CUserServer.h"
#include "RagnarokLobbyServer/CharacterServer/Server/UserServer/CUserServerAcceptThread.h"
#include "RagnarokLobbyServer/CharacterServer/Server/UserServer/CUserServerPacketLengthMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Server/UserServer/CUserSessionObjectMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObjectMgr.h"
#include <new>
#include <vector>
#include <map>

typedef std::pair<const __int64, CUserSessionObject*> SessionEntry;
typedef std::allocator<SessionEntry> SessionEntryAllocator;
typedef std::_Tree_buy<SessionEntry, SessionEntryAllocator> SessionTreeBuy;
typedef std::_Tmap_traits<__int64, CUserSessionObject*, std::less<__int64>, SessionEntryAllocator, false> SessionTreeTraits;
typedef std::_Tree<SessionTreeTraits> SessionTree;

// OFFSET: 0x00422156
// FUNCTION: fn_01010
template <>
bool std::less<__int64>::operator()(const __int64& in_Lhs, const __int64& in_Rhs) const {
  return in_Lhs < in_Rhs;
}

// OFFSET: 0x00422672
// FUNCTION: fn_01023
template <>
SessionTreeBuy::_Nodeptr SessionTreeBuy::_Buynode0() {
  _Nodeptr node = this->_Getal().allocate(1);
  try {
    this->_Getal().construct(_STD addressof(this->_Left(node)), this->_Myhead);
    this->_Getal().construct(_STD addressof(this->_Parent(node)), this->_Myhead);
    this->_Getal().construct(_STD addressof(this->_Right(node)), this->_Myhead);
  } catch (...) {
    this->_Getal().deallocate(node, 1);
    throw;
  }
  return node;
}

// OFFSET: 0x004226FB
// FUNCTION: fn_01024
template <>
std::vector<CUserSessionObject*, std::allocator<CUserSessionObject*> >::size_type
std::vector<CUserSessionObject*, std::allocator<CUserSessionObject*> >::_Grow_to(unsigned int in_Count) const {
  size_type capacity = this->capacity();
  capacity = this->max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
  if (capacity < in_Count) {
    capacity = in_Count;
  }
  return capacity;
}

// OFFSET: 0x00422728
// FUNCTION: fn_01025
template <>
SessionTree::_Nodeptr SessionTree::_Lbound(const __int64& in_Keyval) {
  _Nodeptr node = this->_Root();
  _Nodeptr where = this->_Myhead;
  while (!this->_Isnil(node)) {
    if (this->_Getcomp()(this->_Key(node), in_Keyval)) {
      node = this->_Right(node);
    } else {
      where = node;
      node = this->_Left(node);
    }
  }
  return where;
}
