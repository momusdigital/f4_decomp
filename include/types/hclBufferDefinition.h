// hclBufferDefinition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hclBuffer;
struct hclBufferUsage;
class hkBool;

class hclBufferDefinition : public hkReferencedObject
{
public:
    virtual ~hclBufferDefinition();
    virtual hkBool checkBufferValidity(const hclBuffer *) const;
    virtual hkBool checkBufferValidity(const hclBuffer *, const hclBufferUsage &) const;

    hkStringPtr m_name;   // 0x10
    int m_type;   // 0x18
    int m_subType;   // 0x1c
    unsigned int m_numVertices;   // 0x20
    unsigned int m_numTriangles;   // 0x24
    __declspec(align(8)) uint8_t m_bufferLayout[0x1a];   // hclBufferLayout, 0x28
};   // 0x48
