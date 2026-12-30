#pragma once
#include "f4_common.h"

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CheckBuffer(unsigned int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Clear();
};
