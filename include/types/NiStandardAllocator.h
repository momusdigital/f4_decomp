// NiStandardAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiAllocator.h"

class NiSmallObjectAllocator;
class NiStandardAllocator : public NiAllocator
{
public:
    virtual ~NiStandardAllocator();
    virtual void *Allocate(unsigned __int64 &, unsigned __int64 &, int, bool, const char *, int, const char *);
    virtual void Deallocate(void *, int, unsigned __int64);
    virtual void *Reallocate(void *, unsigned __int64 &, unsigned __int64 &, int, bool, unsigned __int64, const char *, int, const char *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiSmallObjectAllocator *GetSmallAllocator();
    static unsigned __int64 GetSizeFromAddress(void *);
    static void SetSizeToAddress(void *, unsigned __int64);
};   // 0x8
