// BGSGamebryoSequenceGeneratorHolderSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/IGamebryoSequenceGeneratorHolderSingleton.h"

class BGSGamebryoSequenceGeneratorHolderSingleton : public BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer>, public IGamebryoSequenceGeneratorHolderSingleton
{
public:
    virtual ~BGSGamebryoSequenceGeneratorHolderSingleton();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    static void KillSDM();
};   // 0x10
