// MeshOffsetsEntry: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct MeshOffsetsEntry
{
public:
    void Set(const void *, unsigned short);
    void SetKey(const void *);
    void SetValue(unsigned short);
    const void *QKey() const;
    unsigned short QValue() const;

    const void *pKey;   // 0x0
    unsigned short usValue;   // 0x8
};   // 0x10
