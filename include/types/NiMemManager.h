// NiMemManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiAllocator;

class NiMemManager
{
public:
    void *Allocate(unsigned __int64, unsigned __int64, int, bool, const char *, int, const char *);
    void *Reallocate(void *, unsigned __int64, unsigned __int64, int, bool, unsigned __int64, const char *, int, const char *);
    void Deallocate(void *, int, unsigned __int64);
    static void _SDMInit();

    NiAllocator *m_pkAllocator;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *AllocateExternal(unsigned __int64, unsigned __int64, int, bool, const char *, int, const char *);
    void *ReallocateExternal(void *, unsigned __int64, unsigned __int64, int, bool, unsigned __int64, const char *, int, const char *);
    static bool VerifyAddress(const void *);
};   // 0x8
