// SpectatorThreatInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSPathingAvoidNode;

class SpectatorThreatInfo
{
public:
    void SetupThreatFromActorToCombatTarget(Actor &);
    void Update();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void GetAvoidNode(BSPathingAvoidNode &) const;

    __declspec(align(4)) uint8_t hSource[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x0
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x4
    int eThreatLevel;   // 0x8
    unsigned __int64 iLastPerceivedTime;   // 0x10
    float fRadius;   // 0x18
    NiPoint3 LastKnownPosSource;   // 0x1c
    NiPoint3 LastKnownPosTarget;   // 0x28
    bool bHasSource;   // 0x34
    bool bHasTarget;   // 0x35
    NiPointer<NiAVObject> spDebugGeometry;   // 0x38
};   // 0x40
