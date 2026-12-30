// AnimationObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/SimpleAnimationGraphManagerHolder.h"

class QueuedAnimationObject;
class TESObjectANIO;

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationObject();
    virtual void BackgroundTaskFinishedLoading();

    __declspec(align(4)) uint8_t hRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x1c
    TESObjectANIO *pTESAnimObject;   // 0x20
    NiPointer<NiAVObject> spLoaded3D;   // 0x28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;   // 0x30
    unsigned __int64 BackupCheckOnRelease;   // 0x38
    bool bAttachVisible;   // 0x40
    bool bLoadOnFinishLoadSave;   // 0x41
};   // 0x48
