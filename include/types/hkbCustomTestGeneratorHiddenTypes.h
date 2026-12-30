// hkbCustomTestGeneratorHiddenTypes: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbReferencePoseGenerator.h"

struct hkbCustomTestGeneratorHiddenTypes : public hkbReferencePoseGenerator
{
public:
    virtual ~hkbCustomTestGeneratorHiddenTypes();

    bool m_inheritedHiddenMember;   // 0x90
    bool m_protectedInheritedHiddenMember;   // 0x91
    bool m_privateInheritedHiddenMember;   // 0x92
};   // 0x98
