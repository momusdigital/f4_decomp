// PlayerRegionState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/TESRegionSound.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"

struct BGSActorCellEvent;
struct BGSHotloadCompletedEvent;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiPoint3;

class PlayerRegionState : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSHotloadCompletedEvent>, public BSTSingletonSDM<PlayerRegionState,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~PlayerRegionState();
    virtual int ProcessEvent(const BGSHotloadCompletedEvent &, BSTEventSource<BGSHotloadCompletedEvent> *);
    virtual int ProcessEvent(const BGSActorCellEvent &, BSTEventSource<BGSActorCellEvent> *);
    bool CurrentBorderRegionPointTest(const NiPoint3 &);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    __declspec(align(8)) uint8_t MyData[0x50];   // PlayerRegionState::Data, 0x18
    BSReadWriteLock MyDataLock;   // 0x68
    BSTEventSource<BGSActorCellEvent> *pSource;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GetRegionSoundsCopy(BSTArray<TESRegionSound *,BSTArrayHeapAllocator> &);
    bool QLastTestInBorderRegion() const;
};   // 0x78
