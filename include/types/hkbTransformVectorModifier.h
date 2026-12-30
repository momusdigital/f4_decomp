// hkbTransformVectorModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkbTransformVectorModifier : public hkbModifier
{
public:
    virtual ~hkbTransformVectorModifier();

    hkQuaternionf m_rotation;   // 0x60
    hkVector4f m_translation;   // 0x70
    hkVector4f m_vectorIn;   // 0x80
    hkVector4f m_vectorOut;   // 0x90
    hkBool m_rotateOnly;   // 0xa0
    hkBool m_inverse;   // 0xa1
    hkBool m_computeOnActivate;   // 0xa2
    hkBool m_computeOnModify;   // 0xa3
};   // 0xb0
