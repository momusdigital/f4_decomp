// BSRagdollContactListenerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;

class BSRagdollContactListenerModifier : public hkbModifier
{
public:
    virtual ~BSRagdollContactListenerModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void update(const hkbContext &, float);

    hkbEventProperty m_contactEvent;   // 0x58
    __declspec(align(8)) uint8_t m_bones[0x8];   // hkRefPtr<hkbBoneIndexArray>, 0x68
    hkBool m_throwEvent;   // 0x70
};   // 0x78
