// DialoguePackage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESPackage.h"

class BGSSaveFormBuffer;

class DialoguePackage : public TESPackage
{
public:
    virtual ~DialoguePackage();
    virtual void SaveGame(BGSSaveFormBuffer *);
    bool Update();
    void SetSceneGenerated(bool);
    bool QSceneGenerated() const;

    __declspec(align(4)) uint8_t hTalkingActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xc8
    __declspec(align(4)) uint8_t hGenericSecondLoc[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xcc
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xd0
    __declspec(align(4)) uint8_t hTargetActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xd4
    bool bActorHeadTrack;   // 0xd8
    bool bCreatedPack;   // 0xd9
    float fEventWaitTimer;   // 0xdc
    float fListenTimer;   // 0xe0
    bool bSceneGenerated;   // 0xe4
};   // 0xe8
