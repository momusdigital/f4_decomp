// BSStateMachineCallbackSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/IStateMachineCallbackSingleton.h"

class BSStateMachineCallbackSingleton : public IStateMachineCallbackSingleton, public BSTSingletonSDM<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSStateMachineCallbackSingleton();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    static void KillSDM();
};   // 0x10
