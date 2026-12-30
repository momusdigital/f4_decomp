// hkbHandIkControlsModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;

class hkbHandIkControlsModifier : public hkbModifier
{
public:
    virtual ~hkbHandIkControlsModifier();
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;

    __declspec(align(8)) uint8_t m_hands[0x10];   // hkArray<hkbHandIkControlsModifier::Hand,hkContainerHeapAllocator>, 0x58
};   // 0x68
