// hkbGetHandleOnBoneModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbModifier.h"

class hkbContext;

class hkClass;
class hkbGetHandleOnBoneModifier : public hkbModifier
{
public:
    virtual ~hkbGetHandleOnBoneModifier();
    virtual void activate(const hkbContext &);

    __declspec(align(8)) uint8_t m_handleOut[0x8];   // hkRefPtr<hkbHandle>, 0x58
    hkStringPtr m_localFrameName;   // 0x60
    short m_ragdollBoneIndex;   // 0x68
    short m_animationBoneIndex;   // 0x6a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x70
