// BSIsActiveModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;

class BSIsActiveModifier : public hkbModifier
{
public:
    virtual ~BSIsActiveModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;

    hkBool m_bIsActive0;   // 0x58
    hkBool m_bInvertActive0;   // 0x59
    hkBool m_bIsActive1;   // 0x5a
    hkBool m_bInvertActive1;   // 0x5b
    hkBool m_bIsActive2;   // 0x5c
    hkBool m_bInvertActive2;   // 0x5d
    hkBool m_bIsActive3;   // 0x5e
    hkBool m_bInvertActive3;   // 0x5f
    hkBool m_bIsActive4;   // 0x60
    hkBool m_bInvertActive4;   // 0x61
};   // 0x68
