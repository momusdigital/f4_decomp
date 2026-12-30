// NiAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void *Allocate(unsigned __int64 &, unsigned __int64 &, int, bool, const char *, int, const char *);
    virtual void Deallocate(void *, int, unsigned __int64);
    virtual void *Reallocate(void *, unsigned __int64 &, unsigned __int64 &, int, bool, unsigned __int64, const char *, int, const char *);
    virtual void *AllocateExternal(unsigned __int64 &, unsigned __int64 &, int, bool, const char *, int, const char *);
    virtual void DeallocateExternal(void *, int, unsigned __int64);
    virtual void *ReallocateExternal(void *, unsigned __int64 &, unsigned __int64 &, int, bool, unsigned __int64, const char *, int, const char *);
    virtual void Initialize();
    virtual void Shutdown();
    virtual bool VerifyAddress(const void *);
};   // 0x8
