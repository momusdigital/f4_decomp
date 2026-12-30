// BSAnimationGraphManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/BSAnimationGraphVariableCache.h"

struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
class BSFixedString;
class IAnimationStreamRead;
class IAnimationStreamWrite;

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    bool Deactivate();
    void Update(const BSAnimationUpdateData &);
    void Generate();
    bool IsChannelRegistered(const BSFixedString &) const;
    unsigned int ProcessGraphEvent(const BSFixedString &);
    bool SetActiveGraph(unsigned int);
    bool Save(IAnimationStreamWrite &, bool) const;
    bool Load(IAnimationStreamRead &);
    bool RevertManager();
    virtual int ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    bool SendEventToSubManagers(const BSFixedString &);
    void UpdateChannels();

    __declspec(align(8)) uint8_t spBoundChannelA[0x18];   // BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArra, 0x10
    __declspec(align(8)) uint8_t spBumpedChannelA[0x18];   // BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArra, 0x28
    __declspec(align(8)) uint8_t spGraphA[0x18];   // BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>,1>, 0x40
    __declspec(align(8)) uint8_t spSubManagersA[0x18];   // BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,BSTArrayHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t EventQueueA[0x18];   // BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>, 0x70
    BSAnimationGraphVariableCache VariableCache;   // 0x88
    BSSpinLock slUpdateLock;   // 0xc8
    BSSpinLock slDependentManagerLock;   // 0xd0
    unsigned int uiActiveGraph;   // 0xd8
    unsigned int uiGenerateDepth;   // 0xdc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QNumGraphs() const;
};   // 0xe0
