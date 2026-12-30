#include "f4_common.h"
#include "MemoryManager.h"
#define _HAS_EXCEPTIONS 0
#include <list>

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
// The engine routes global new/delete to its MemoryManager in this unit.
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

typedef std::list<std::pair<double, double> > List;

// src: PC_PDB_2019 0x140258800
template void List::_Insert<List::value_type>(List::_Unchecked_const_iterator, List::value_type&&);
