// hkbFootIkDriverInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkStringPtr;
class hkaSkeleton;

class hkClass;
class hkbFootIkDriverInfo : public hkReferencedObject
{
public:
    virtual ~hkbFootIkDriverInfo();
    bool isValid(const hkaSkeleton *, hkStringPtr &) const;

    __declspec(align(8)) uint8_t m_legs[0x10];   // hkArray<hkbFootIkDriverInfo::Leg,hkContainerHeapAllocator>, 0x10
    float m_raycastDistanceUp;   // 0x20
    float m_raycastDistanceDown;   // 0x24
    float m_originalGroundHeightMS;   // 0x28
    float m_verticalOffset;   // 0x2c
    unsigned int m_collisionFilterInfo;   // 0x30
    float m_forwardAlignFraction;   // 0x34
    float m_sidewaysAlignFraction;   // 0x38
    float m_sidewaysSampleWidth;   // 0x3c
    hkBool m_lockFeetWhenPlanted;   // 0x40
    hkBool m_useCharacterUpVector;   // 0x41
    hkBool m_isQuadrupedNarrow;   // 0x42
    hkBool m_keepSourceFootEndAboveGround;   // 0x43

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x48
