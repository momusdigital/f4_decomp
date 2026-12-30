// hkbHandIkDriverInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkStringPtr;
class hkaSkeleton;

class hkbHandIkDriverInfo : public hkReferencedObject
{
public:
    virtual ~hkbHandIkDriverInfo();
    bool isValid(const hkaSkeleton *, hkStringPtr &) const;

    __declspec(align(8)) uint8_t m_hands[0x10];   // hkArray<hkbHandIkDriverInfo::Hand,hkContainerHeapAllocator>, 0x10
    uint8_t m_fadeInOutCurve[0x1];   // hkEnum<enum hkbBlendCurveUtils::BlendCurve,signed char>, 0x20
};   // 0x28
