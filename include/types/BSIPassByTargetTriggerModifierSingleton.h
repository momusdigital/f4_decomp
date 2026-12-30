// BSIPassByTargetTriggerModifierSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVector4f;
class hkbContext;

class BSIPassByTargetTriggerModifierSingleton
{
public:
    virtual ~BSIPassByTargetTriggerModifierSingleton();
    virtual bool GetEnabledImpl(const hkbContext &);
    virtual void GetInfoImpl(const hkbContext &, hkVector4f &, hkVector4f &);
    virtual void GetMovementDirectionImpl(const hkbContext &, hkVector4f &);
};   // 0x8
