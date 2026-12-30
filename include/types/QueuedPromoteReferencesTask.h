// QueuedPromoteReferencesTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/IOTask.h"

class TESForm;
struct UnloadedRefData;

class QueuedPromoteReferencesTask : public IOTask
{
public:
    virtual ~QueuedPromoteReferencesTask();
    virtual void Run();
    void AddReference(const UnloadedRefData &);
    void QueueMe();
    virtual void Cancel(int, void *);

    BSTArray<UnloadedRefData,BSTArrayHeapAllocator> RefDataArray;   // 0x40
    __declspec(align(8)) uint8_t PromotedRefsArray[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x58
    TESForm *pOwner;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *GetPromotedRefsArray();
};   // 0x78
