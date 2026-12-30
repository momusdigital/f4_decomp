// CountInventoryFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TBO_InstanceData;
class TESBoundObject;

class CountInventoryFunctor
{
public:
    bool IsPlayable(TESBoundObject *, const TBO_InstanceData *);

    TESBoundObject *pObject;   // 0x0
    unsigned int uiCount;   // 0x8
    bool bOnlyCountPlayable;   // 0xc
    bool bOnlyCountEquipped;   // 0xd
};   // 0x10
