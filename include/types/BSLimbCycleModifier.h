// BSLimbCycleModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;

class BSLimbCycleModifier : public hkbModifier
{
public:
    virtual ~BSLimbCycleModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void activate(const hkbContext &);

    __declspec(align(8)) uint8_t m_limbBoneIndexA[0x8];   // hkRefPtr<hkbBoneIndexArray>, 0x58
    hkbEventProperty m_EventCycleLeft;   // 0x60
    hkbEventProperty m_EventCycleRight;   // 0x70
    hkbEventProperty m_EventCycleReset;   // 0x80
    __declspec(align(8)) uint8_t m_boneChainIndexA[0x10];   // hkArray<hkArray<short,hkContainerHeapAllocator>,hkContainerHeapAllocator>, 0x90
    short m_iFrontIndex;   // 0xa0
};   // 0xa8
