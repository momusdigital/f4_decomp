// hkbTransformVectorModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkVector4f.h"

class hkbTransformVectorModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbTransformVectorModifierInternalState();

    hkVector4f m_vectorOut;   // 0x10
};   // 0x20
