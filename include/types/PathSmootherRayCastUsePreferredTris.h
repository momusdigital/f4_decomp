// PathSmootherRayCastUsePreferredTris: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPathSmootherRayCastParams.h"
#include "types/IPathSmootherRayCast.h"

struct PathSmootherRayCastUsePreferredTris : public IPathSmootherRayCast
{
public:
    virtual ~PathSmootherRayCastUsePreferredTris();

    BSPathSmootherRayCastParams Params;   // 0x8
};   // 0x20
