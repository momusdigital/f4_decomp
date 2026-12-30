// BSILookAtModifierSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkVector4f;
class hkbContext;

class BSILookAtModifierSingleton
{
public:
    virtual ~BSILookAtModifierSingleton();
    virtual void GetTargetInfoImpl(const hkbContext &, hkBool &, hkVector4f &);
    virtual void TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext &, hkVector4f &);
};   // 0x8
