// BGSSynchronizedAnimationInstance: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiTransform.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTransformDeltaEvent;
struct CharacterData;
class IDebugText;
class NiTransform;

class hkbCharacter;
class BGSSynchronizedAnimationInstance : public BSIntrusiveRefCounted, public BSTEventSink<BSTransformDeltaEvent>
{
public:
    virtual ~BGSSynchronizedAnimationInstance();
    bool AddCharactersToScene();
    void PrintDebugText(IDebugText &) const;
    void LoadGame(BGSLoadGameBuffer *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void Revert();
    void MoveActors();
    void MoveActorsPostPhysics();
    bool GetAnimTransformForCharacter(CharacterData *, NiTransform &, float &) const;
    void UpdateCurrentWorldSpacePosition();
    void UpdateModelSpace();
    void CalcDesiredWorldSpacePosition();
    void SetTransformDeltaSource(Actor &, BSTEventSource<BSTransformDeltaEvent> *);
    void RevertActorForSyncAnim(Actor &);
    bool PlayerSwitchedBehaviorGraphs(Actor &);
    void FlagActorForEarlyExit(Actor &);
    bool IsActorFlaggedforEarlyExit(Actor &);
    bool getCharactersAtMarksImpl();
    virtual int ProcessEvent(const BSTransformDeltaEvent &, BSTEventSource<BSTransformDeltaEvent> *);

    __declspec(align(8)) uint8_t CurSceneCharactersA[0x18];   // BSTArray<CharacterData,BSTAlignedHeapArrayAllocator<16>::Allocator>, 0x10
    __declspec(align(8)) uint8_t AllSceneCharactersA[0x18];   // BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,2>, 0x28
    BSReadWriteLock CharacterALock;   // 0x40
    CharacterData *pLeadCharacter;   // 0x48
    NiTransform LeadOffsetMS;   // 0x50
    float fSceneLocalTimeOffset;   // 0x90
    float fTotalSyncTime;   // 0x94
    unsigned int uiFramesSinceProcessed;   // 0x98
    unsigned int uiNumCharactersInScene;   // 0x9c
    unsigned int uiCurrentNumCharactersInScene;   // 0xa0
    unsigned int uiCharacterUpdated;   // 0xa4
    unsigned __int64 uiStartTime;   // 0xa8
    unsigned int uiProcessEventsLockCount;   // 0xb0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void PrepareActorForSyncAnim(Actor &);
    void characterFailedSceneImpl(const hkbCharacter *) const;
};   // 0xc0
