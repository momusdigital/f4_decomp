// hkbCombineTransformsModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkClass;
class hkbCombineTransformsModifier : public hkbModifier
{
public:
    virtual ~hkbCombineTransformsModifier();

    hkVector4f m_translationOut;   // 0x60
    hkQuaternionf m_rotationOut;   // 0x70
    hkVector4f m_leftTranslation;   // 0x80
    hkQuaternionf m_leftRotation;   // 0x90
    hkVector4f m_rightTranslation;   // 0xa0
    hkQuaternionf m_rightRotation;   // 0xb0
    hkBool m_invertLeftTransform;   // 0xc0
    hkBool m_invertRightTransform;   // 0xc1
    hkBool m_invertResult;   // 0xc2

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0xd0
