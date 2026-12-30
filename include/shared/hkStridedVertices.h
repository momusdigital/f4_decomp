#pragma once
#include "f4_common.h"

struct hkStridedVertices
{
    const float* m_vertices;
    int m_numVertices;
    int m_striding;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int getSize() const;
};
