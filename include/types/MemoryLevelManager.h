// MemoryLevelManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonImplicit.h"

class MemoryLevelManager : public BSTSingletonImplicit<MemoryLevelManager>
{
public:
    void FreeReleasedObjects() const;
    bool HasMemoryToFree(bool) const;

    const unsigned int uiLowMemoryLevelLoading;   // 0x0
    const unsigned int uiLowMemoryLevelIdle;   // 0x4
    const unsigned int uiLowMemoryLevelIdleCritical;   // 0x8
    const unsigned int uiLowMemoryBufferSize;   // 0xc
    bool SubOptimal;   // 0x10
    bool CloseToLow;   // 0x11
    bool bBackgroundThreadOOM;   // 0x12

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CheckMemoryLevel(bool);
};   // 0x14
