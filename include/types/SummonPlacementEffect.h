// SummonPlacementEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/BGSLoadGameSubBuffer.h"
#include "types/ReferenceEffect.h"
#include "types/SimpleAnimationGraphManagerHolder.h"

class BGSArtObject;
class BGSArtObjectCloneTask;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
struct BSAnimationGraphEvent;
class NiRTTI;

class NiAVObject;
class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~SummonPlacementEffect();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SaveGame(BGSSaveGameBuffer *);
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual int ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    bool CheckArtReady();

    BGSArtObject *pArtObject;   // 0x68
    NiPoint3 FixedLocation;   // 0x70
    NiPointer<NiAVObject> spArtObject3D;   // 0x80
    BGSLoadGameSubBuffer LoadedDataSubBuffer;   // 0x88
    NiPointer<BGSArtObjectCloneTask> spCloneTask;   // 0x90
    bool bAnimationComplete;   // 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiAVObject *QObject();
    bool QAnimationComplete() const;
};   // 0xa0
