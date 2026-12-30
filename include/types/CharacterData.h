// CharacterData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "NiTransform.h"

class BSTransformDeltaEvent;

struct CharacterData
{
public:
    NiTransform InitialMarkMS;   // 0x0
    NiTransform CurrentOffsetMS;   // 0x40
    NiTransform CurrentTransWS;   // 0x80
    NiTransform UpdateDelta;   // 0xc0
    BSFixedString sEventName;   // 0x100
    __declspec(align(4)) uint8_t hRefr[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x108
    BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator> DeltaTransformSourceA;   // 0x110
    BSFixedString AnimationName;   // 0x128
    float LastFrameZTranslation;   // 0x130
    float LastFrameZDelta;   // 0x134
    unsigned int uiStoredCollisionGroup;   // 0x138
    int CharacterStateType;   // 0x13c
    bool bMarkComputed;   // 0x140
    bool bLead;   // 0x141
    bool bAddedToScene;   // 0x142
    bool bRemovedEarly;   // 0x143
    bool bFlaggedForEarlyRemoval;   // 0x144
    bool bForcedTo3rdPerson;   // 0x145
};   // 0x150
