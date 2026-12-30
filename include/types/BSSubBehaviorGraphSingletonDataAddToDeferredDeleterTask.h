// BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/IOTask.h"
#include "types/BSSubBehaviorGraphSingletonData.h"

class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask : public IOTask
{
public:
    virtual ~BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask();
    virtual void Finish();

    NiPointer<BSSubBehaviorGraphSingletonData> spDataToDelete;   // 0x40
};   // 0x48
