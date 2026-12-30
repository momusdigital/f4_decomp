// BSMeshCombinerUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSPackedSharedGeometryBuilder;

class BSMeshCombinerUtility
{
public:
    static void *TryScrapAlloc(unsigned int);
    static void TryScrapFree(void *);
    static BSPackedSharedGeometryBuilder *GetSharedExtraBuilder();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool QComputeShaderEnabledS();
};   // 0x1
