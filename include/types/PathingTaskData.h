// PathingTaskData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct BSRayCastPath;
struct BSRayCastPathRequest;
class IPathBuilder;

class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    void Process();
    static void ProcessPhysicsPathingTask(void *);
    void SetPathBuilder(IPathBuilder *);

    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x8
    __declspec(align(8)) uint8_t spSolution[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x10
    IPathBuilder *pPathBuilder;   // 0x18
    PathingTaskData *pNext;   // 0x20
    BSSpinLock RayCastLock;   // 0x28
    BSTArray<BSRayCastPathRequest *,BSTArrayHeapAllocator> RayCastRequests;   // 0x30
    BSTArray<BSRayCastPath *,BSTArrayHeapAllocator> RayCastPaths;   // 0x48
    __declspec(align(8)) uint8_t spMessageQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0x60
    bool bWaitingForRayCasts;   // 0x68
    bool bWaitingForHavokPath;   // 0x69
    bool bRunning;   // 0x6a
    bool bYielding;   // 0x6b
    bool bAttachFailed;   // 0x6c
    bool bFirstOfJobBatch;   // 0x6d

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QAttachFailed() const;
};   // 0x70
