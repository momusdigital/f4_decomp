// hclBufferUsage: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hkBool;
class hkClass;
struct hclBufferUsage
{
public:
    // src: PC_PDB_2019
    enum Component
    {
        COMPONENT_POSITION,
        COMPONENT_NORMAL,
        COMPONENT_TANGENT,
        COMPONENT_BITANGENT,
    };

    unsigned char m_perComponentFlags[4];   // 0x0
    hkBool m_trianglesRead;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    hkBool isComponentUsed(int) const;
    hkBool areTrianglesRead() const;
};   // 0x5
