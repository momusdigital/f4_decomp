// BSiStateTaggingListenerSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/IiStateTaggingListenerSingleton.h"

class BSiStateTaggingListenerSingleton : public BSTSingletonSDM<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer>, public IiStateTaggingListenerSingleton
{
public:
    virtual ~BSiStateTaggingListenerSingleton();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    static void KillSDM();
};   // 0x10
