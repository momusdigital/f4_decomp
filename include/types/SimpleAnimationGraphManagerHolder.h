// SimpleAnimationGraphManagerHolder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPointer.h"

class NiAVObject;
class SimpleAnimationGraphManagerLoadingTask;

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    virtual void BackgroundTaskFinishedLoading();
    bool CreateBackgroundSimpleManager(NiAVObject &, int);
    bool HasAnimationLoadingTask() const;
    bool IsAnimationLoadingComplete() const;
    void ClearAnimationLoadingTask();
    void ClearLoadingTask();

    __declspec(align(8)) uint8_t spAnimationGraphManager[0x8];   // BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>, 0x8
    NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;   // 0x10
};   // 0x18
