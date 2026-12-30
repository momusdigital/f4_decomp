// RunAnimationsParams: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct RunAnimationsParams
{
public:
    float fDeltaTime;   // 0x0
    float fElapsedTime;   // 0x4
    void *pAnimJobList;   // BSJobs::JobList *, 0x8
    void *pPostRenderJobList;   // BSJobs::JobList *, 0x10
};   // 0x18
