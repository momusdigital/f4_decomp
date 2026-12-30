// BSLimbIKModifierUtilityCastInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSLimbIKModifierCastInfo.h"

class bhkWorld;
class hkbContext;

class BSLimbIKModifierUtilityCastInfo : public BSLimbIKModifierCastInfo
{
public:
    virtual ~BSLimbIKModifierUtilityCastInfo();
    bool SetCastInfo(const hkbContext &);

    unsigned int uiGroup;   // 0x8
    bhkWorld *pWorld;   // 0x10
};   // 0x18
