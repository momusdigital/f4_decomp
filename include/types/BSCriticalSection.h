// BSCriticalSection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/_RTL_CRITICAL_SECTION.h"

class BSCriticalSection
{
public:
    void Enter(const char *);
    void Leave();
    void Lock(const char *);
    void Unlock();

    _RTL_CRITICAL_SECTION CriticalSection;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool TryLock();
};   // 0x28
