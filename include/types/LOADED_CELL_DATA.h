// LOADED_CELL_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/BSTAtomicValue.h"
#include "shared/QueuedFile.h"

class BGSEncounterZone;
class BSPortalGraph;
class NiNode;

struct LOADED_CELL_DATA
{
public:
    __declspec(align(8)) uint8_t EmittanceSourceRefMap[0x30];   // BSTHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,TESForm *,BSTDefau, 0x0
    __declspec(align(8)) uint8_t EmittanceLightRefMap[0x30];   // BSTHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiNode *,BSTDefaul, 0x30
    __declspec(align(8)) uint8_t MultiboundRefMap[0x30];   // BSTHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiB, 0x60
    __declspec(align(8)) uint8_t RefMultiboundMap[0x30];   // BSTHashMap<BSMultiBoundNode *,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x90
    BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator> PreCombinedA;   // 0xc0
    BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator> AttachedTransitionCellA;   // 0xd8
    __declspec(align(8)) uint8_t AnimatedRefA[0x18];   // BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>, 0xf0
    __declspec(align(8)) uint8_t FlickeringLightA[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x108
    __declspec(align(8)) uint8_t MovingRefs[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x120
    __declspec(align(8)) uint8_t DecalRefsA[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x138
    __declspec(align(8)) uint8_t SkyActorsA[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x150
    __declspec(align(8)) uint8_t FlightAvoidAreasA[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x168
    BSReadWriteLock kWaterLock;   // 0x180
    __declspec(align(8)) uint8_t hCombinedGeometry[0x8];   // BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::En, 0x188
    NiPointer<QueuedFile> spCombinedGeometryTask;   // 0x190
    __declspec(align(8)) uint8_t ActivatingRefs[0x10];   // BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >, 0x198
    __declspec(align(8)) uint8_t WaterRefs[0x10];   // BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >, 0x1a8
    NiPointer<BSPortalGraph> spPortalGraph;   // 0x1b8
    NiPointer<NiNode> spCell3D;   // 0x1c0
    NiPointer<NiNode> spLightMarkerNode;   // 0x1c8
    NiPointer<NiNode> spSoundMarkerNode;   // 0x1d0
    NiPointer<NiNode> spMultiBoundNode;   // 0x1d8
    NiPointer<NiNode> spCombinedObjects;   // 0x1e0
    NiPointer<NiNode> spCombinedStaticCollision;   // 0x1e8
    BGSEncounterZone *pEncounterZone;   // 0x1f0
    unsigned __int64 uiVisibleDistantFadeInTime;   // 0x1f8
    int iCriticalQueuedRefCount;   // 0x200
    int iQueuedRefCount;   // 0x204
    int iQueuedDistantRefCount;   // 0x208
    unsigned int RefsAttachedDelay;   // 0x20c
    BSTAtomicValue<unsigned int> CombinedObjectsAttached;   // 0x210
    bool bDecalsQueued;   // 0x214
    bool bRefsFullyLoaded;   // 0x215
    bool bCombinedObjectsRegistered;   // 0x216
    bool bGrassIsShown;   // 0x217
};   // 0x218
