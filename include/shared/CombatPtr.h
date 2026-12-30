#pragma once
#include "f4_common.h"

class CombatPtr
{
public:
    const void* pPointer;
    unsigned int uiOffset;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *GetObjectA() const;
};
