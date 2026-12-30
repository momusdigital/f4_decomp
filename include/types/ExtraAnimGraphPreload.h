// ExtraAnimGraphPreload: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/SimpleAnimationGraphManagerHolder.h"

class Actor;
class TESObjectREFR;
class TESRace;

class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder
{
public:
    virtual ~ExtraAnimGraphPreload();
    bool LoadAnimGraphs(Actor &, TESObjectREFR *);
    bool IsFinishedLoading();
    void ReloadWeaponGraph(Actor &);
    virtual void BackgroundTaskFinishedLoading();
    void ReleaseFurnitureSubgraph();

    __declspec(align(8)) uint8_t SubGraphHandleA[0x18];   // BSTArray<BSTSmallArray<SubgraphHandle,2>,BSTArrayHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t DefaultIdleManagerRootsA[0x38];   // BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaHea, 0x48
    __declspec(align(8)) uint8_t WeaponIdleManagerRootsA[0x38];   // BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaHea, 0x80
    __declspec(align(8)) uint8_t FurnitureIdleManagerRootsA[0x38];   // BSTObjectArena<BSTTuple<BSTTuple<BSFixedString,bool>,SubgraphIdentifier>,BSTObjectArenaHea, 0xb8
    __declspec(align(8)) uint8_t DefaultSubGraphID[0x20];   // BSTSmallArray<SubgraphIdentifier,2>, 0xf0
    __declspec(align(8)) uint8_t WeaponSubGraphID[0x20];   // BSTSmallArray<SubgraphIdentifier,2>, 0x110
    __declspec(align(8)) uint8_t FurnitureSubGraphID[0x20];   // BSTSmallArray<SubgraphIdentifier,2>, 0x130
    __declspec(align(4)) uint8_t hFurniture[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x150
    bool bInitialGraphsSet;   // 0x154
    bool bFurnitureGraphSet;   // 0x155
    bool bUse;   // 0x156
    TESRace *pRace;   // 0x158
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x160
    bool bTaskCompleted;   // 0x164

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ReleaseInitialSubgraphs();
};   // 0x168
