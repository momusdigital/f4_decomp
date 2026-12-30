// BSNiAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiAllocator.h"

class BSNiAllocator : public NiAllocator
{
public:
    virtual ~BSNiAllocator();
    virtual void Deallocate(void *, int, unsigned __int64);
    virtual void *Reallocate(void *, unsigned __int64 &, unsigned __int64 &, int, bool, unsigned __int64, const char *, int, const char *);
    virtual void DeallocateExternal(void *, int, unsigned __int64);
    virtual void *ReallocateExternal(void *, unsigned __int64 &, unsigned __int64 &, int, bool, unsigned __int64, const char *, int, const char *);
};   // 0x8
