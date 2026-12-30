#pragma once
#include "f4_common.h"

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void add(const hkpConstraintInfo &);
    void add(int, int, int);
};
