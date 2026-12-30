// hkbSetWorldFromModelModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkClass;
class hkbSetWorldFromModelModifier : public hkbModifier
{
public:
    virtual ~hkbSetWorldFromModelModifier();

    hkVector4f m_translation;   // 0x60
    hkQuaternionf m_rotation;   // 0x70
    hkBool m_setTranslation;   // 0x80
    hkBool m_setRotation;   // 0x81

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x90
