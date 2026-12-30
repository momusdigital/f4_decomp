// The build's STL exception model: with exceptions off, <list>'s _Buynode0 has
// no EH state and the inliner folds it into _Buyheadnode (the target body).
#define _HAS_EXCEPTIONS 0

#include "f4_common.h"
#include <list>
#include <utility>

// Bethesda's memory-manager front end for operator new (inlined into the
// target; this is its out-of-line body).  src: PC_PDB_2019 0x1400030d0
extern "C" void MemoryManager_UpdateInitState(char* apMemoryManager, int* apiState);
extern "C" void* MemoryManager_Allocate(char* apMemoryManager, uint64_t auiSize,
                               unsigned int auiFlags, bool abFlag);
extern "C" char MemoryManager_Instance_cbuffer[];   // memory-manager singleton storage
extern "C" int MemoryManager_Instance_uiinitFence;      // its initialization state

inline void* operator new(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

// std::list<std::pair<double,double>>'s allocator base.
// src: PC_PDB_2019 0x140273270 (std::_List_alloc<0,...>::_Buyheadnode)
typedef std::pair<double, double> PairDD;
typedef std::_List_base_types<PairDD, std::allocator<PairDD> > TypesDD;
typedef std::_List_alloc<false, TypesDD> AllocDD;
typedef AllocDD::_Nodeptr (AllocDD::*BuyFn)();

// Taking the address emits _Buyheadnode out of line; the checker selects it as
// the one 86-byte COMDAT function.
BuyFn g_pBuyHeadnode = &AllocDD::_Buyheadnode;
