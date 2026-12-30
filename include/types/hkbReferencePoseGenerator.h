// hkbReferencePoseGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbGenerator.h"

class hkaSkeleton;

class hkbReferencePoseGenerator : public hkbGenerator
{
public:
    virtual ~hkbReferencePoseGenerator();

    const hkaSkeleton *m_skeleton;   // 0x88
};   // 0x90
