// BSTerrainEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/NiQuaternion.h"
#include "types/BSTempEffect.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiAVObject;
class NiNode;
struct PositionPlayerEvent;
class bhkWorld;

class BSTerrainEffect : public BSTempEffect, public BSTEventSink<PositionPlayerEvent>
{
public:
    virtual ~BSTerrainEffect();
    virtual void SetupTerrainEffect();
    void BeginEffect();
    void SetFollowNode(NiAVObject *);
    virtual void SaveGame(BGSSaveGameBuffer *);
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual int ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    void ApplyAdjustments();
    bool InitializeModel(const char *);

    NiQuaternion Orientation;   // 0x38
    NiPoint3 Position;   // 0x48
    __declspec(align(8)) uint8_t TerrainAdjustmentsA[0x18];   // BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t DynamicAdjustmentsA[0x18];   // BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator>, 0x70
    NiPointer<NiNode> spModel;   // 0x88
    __declspec(align(8)) uint8_t ModelID[0xc];   // BSResource::ID, 0x90
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x9c
    NiPointer<bhkWorld> spPhysWorld;   // 0xa0
    unsigned int uiPhysGroup;   // 0xa8
    NiPointer<NiAVObject> spFollowNode;   // 0xb0
};   // 0xb8
