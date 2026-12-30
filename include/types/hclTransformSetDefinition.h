// hclTransformSetDefinition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hclTransformSet;
class hkBool;

class hclTransformSetDefinition : public hkReferencedObject
{
public:
    virtual ~hclTransformSetDefinition();
    virtual hkBool checkTransformSetValidity(const hclTransformSet *) const;

    hkStringPtr m_name;   // 0x10
    int m_type;   // 0x18
    unsigned int m_numTransforms;   // 0x1c
};   // 0x20
