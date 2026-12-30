// BGSTerrainManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

class BGSPrimitive;
class BGSTerrainNode;
class NiPoint3;
class TESObjectCELL;
class TESWorldSpace;

class BGSDistantTreeBlock;
class BGSTerrainChunk;
class NiCamera;
class NiNode;
class NiTexture;
class TESObjectREFR;
class BGSTerrainManager
{
public:
    void Update(const NiPoint3 &, const int &, bool);
    void UpdateNodeFade();
    void UnloadAll(const bool, const bool);
    static void Show();
    static void Hide();
    bool QPendingLoads() const;
    static void KillSDM();
    void SetMapMode(bool);
    void FinishAllLoads();
    void AddFadeNode(BGSTerrainNode *);
    void RemoveFadeNode(BGSTerrainNode *);
    static TESWorldSpace *GetLODWorld(const TESObjectCELL *);
    void SetClipVolume(BGSPrimitive *, const NiPoint3 &);
    static void UpdateLODLighting();
    unsigned char *InitChildNodeBuffer();
    void SetupActiveCullState();
    NiPoint3 GetActiveOffset();
    void RunUpdate(BGSTerrainNode *, const NiPoint3 &, TESObjectCELL *, const bool);

    bool bMapMode;   // 0x0
    TESWorldSpace *pWorld;   // 0x8
    BGSTerrainNode *pRootNode;   // 0x10
    short sMinCellX;   // 0x18
    short sMinCellY;   // 0x1a
    unsigned int iMaxLevel;   // 0x1c
    unsigned int iMinLevel;   // 0x20
    unsigned int iRootLevel;   // 0x24
    unsigned int iSegmentedBlockLevel;   // 0x28
    unsigned int iTreeLevel;   // 0x2c
    __declspec(align(4)) uint8_t SavedCullState[0x5];   // BGSTerrainManager::CullState, 0x30
    uint8_t ActiveCullState[0x5];   // BGSTerrainManager::CullState, 0x35
    bool bCullActive;   // 0x3a
    bool bNeedsImmediateUpdate;   // 0x3b
    bool bInitialUpdateDone;   // 0x3c
    bool bHasLOD;   // 0x3d
    __declspec(align(8)) uint8_t CullData[0x20];   // BGSTerrainManager::QuickCullData, 0x40
    bool bStaticDataLoaded;   // 0x60
    BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator> UpdateNodes;   // 0x68
    unsigned int uiNextUpdateNode;   // 0x80
    BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator> ImmediateUpdates;   // 0x88
    BSSpinLock ImmediateUpdateLock;   // 0xa0
    bool bLockedLOD;   // 0xa8
    unsigned int uiLockedTerrainLOD;   // 0xac
    unsigned int uiLockedObjectLOD;   // 0xb0
    unsigned int uiTotalChildNodes;   // 0xb4
    unsigned char *pChildNodeBufferStart;   // 0xb8
    unsigned char *pChildNodeBufferCurr;   // 0xc0
    unsigned char *pChildNodeBufferEnd;   // 0xc8
    unsigned int uiNodeCount;   // 0xd0
    unsigned int LoadedRectUpdateDelay;   // 0xd4
    NiPoint3 InteriorAdjustedOffset;   // 0xd8
    BSTArray<BGSTerrainNode *,BSTArrayHeapAllocator> FadeNodeA;   // 0xe8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void DeallocateStaticNodes();
    static NiNode *GetLODLandRoot();
    static NiNode *GetLODLandRootForLevel(const unsigned int);
    static NiNode *GetLODObjectRootForLevel(const unsigned int);
    static NiNode *GetWaterNode();
    void SetNeedsImmediateUpdate(const int &, const int &);
    NiTexture *GetDiffuseTextureForPoint(const NiPoint3 &);
    NiTexture *GetNormalTextureForPoint(const NiPoint3 &);
    BGSTerrainChunk *GetChunkForPoint(const NiPoint3 &, const bool);
    BGSTerrainNode *GetNodeForPoint(const NiPoint3 &, const unsigned int &);
    BGSDistantTreeBlock *GetTreeBlockForPoint(const NiPoint3 &);
    void UpdateTreeLOD(TESObjectCELL *);
    void UpdateTreeLOD(TESObjectREFR *);
    void UpdateMultiBoundVisibility(const NiCamera *);
    static bool GetCurrentWorldHasLOD();
    void LoadMap();
    void AddUpdateNode(BGSTerrainNode *);
    void RecomputeQuickCullData(const NiCamera *);
    void RestoreCullState();
    bool QNodeIsFromBuffer(const BGSTerrainNode *);
    void RunUpdate_CellGridShift(BGSTerrainNode *, const NiPoint3 &, TESObjectCELL *);
};   // 0x100
