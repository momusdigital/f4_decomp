// BGSParticleObjectCloneTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/IOTask.h"

class BGSParticleObjectCloneTask : public IOTask
{
public:
    virtual ~BGSParticleObjectCloneTask();
    virtual void Run();
    virtual void Finish();

    __declspec(align(8)) uint8_t ModelHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x40
    unsigned int uiFlags;   // 0x48
    NiPointer<NiAVObject> spClone;   // 0x50
    unsigned int uiAdded;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void MarkAsAddedToBackgroundProcess();
};   // 0x60
