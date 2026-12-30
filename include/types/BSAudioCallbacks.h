// BSAudioCallbacks: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSAudioCallbacks
{
public:
    void *pfnIDCallback;   // function *, 0x0
    void *pfnNameCallback;   // function *, 0x8
    void *pPostProcessCallback;   // function *, 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void DoNothingPostProcessFunc();
};   // 0x18
