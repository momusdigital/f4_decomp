// BSMaterialManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTAtomicValue.h"

class BSShaderMaterial;

class BSMaterialManager : public BSTSingletonSDM<BSMaterialManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    BSShaderMaterial *RegisterMaterial(BSShaderMaterial *, bool, bool);
    void UnregisterMaterial(BSShaderMaterial *);

    BSShaderMaterial **ppTable;   // 0x8
    unsigned int TableSize;   // 0x10
    unsigned int Active;   // 0x14
    unsigned int MaxActive;   // 0x18
    BSTAtomicValue<unsigned int> UniqueCounter;   // 0x1c
    BSTAtomicValue<unsigned int volatile > Ctrl;   // 0x20
};   // 0x28
