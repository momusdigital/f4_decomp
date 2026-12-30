// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1407c1640  shared/distantterrain/BGSTerrainManager.cpp:211
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
};

extern NiAVObject *BGSTerrainManager_spLODObjectRoot, *BGSTerrainManager_spLODLandRoot, *BGSTerrainManager_spLODRoot;
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* self, NiAVObject* ap3D);
class BGSTerrainManager;
extern BGSTerrainManager* BGSTerrainManager_pActiveManager;
extern void BGSTerrainManager_UnloadAll(BGSTerrainManager* self, bool abUnloadStaticData, bool abShutdown);
extern void BGSTerrainManager_KillChildNodeBuffer(BGSTerrainManager* self);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);

class BGSTerrainNode {
public:
    ~BGSTerrainNode();
    static void operator delete(void* block) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class TESWorldSpace;
class BGSTerrainManager {
    bool bMapMode;
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    char terrainSettings[0x50];
    BSTArray<BGSTerrainNode*> UpdateNodes;
    unsigned uiNextUpdateNode;
    BSTArray<BGSTerrainNode*> ImmediateUpdates;
    BSSpinLock ImmediateUpdateLock;
    bool bLockedLOD;
    unsigned uiLockedTerrainLOD, uiLockedObjectLOD, uiTotalChildNodes;
    unsigned char *pChildNodeBufferStart, *pChildNodeBufferCurr, *pChildNodeBufferEnd;
    unsigned uiNodeCount, LoadedRectUpdateDelay;
    float InteriorAdjustedOffset[3];
    BSTArray<BGSTerrainNode*> FadeNodeA;
public:
    ~BGSTerrainManager();
};

// src: PC_PDB_2019 0x1407c1640
BGSTerrainManager::~BGSTerrainManager() {
    MemoryContext context(0x51);
    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData) {
        if (BGSTerrainManager_spLODObjectRoot)
            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, BGSTerrainManager_spLODObjectRoot);
        if (BGSTerrainManager_spLODLandRoot)
            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, BGSTerrainManager_spLODLandRoot);
    }
    BGSTerrainManager_UnloadAll(this, true, true);
    BGSTerrainManager_pActiveManager = this == BGSTerrainManager_pActiveManager ? 0 : BGSTerrainManager_pActiveManager;
    unsigned char* root = reinterpret_cast<unsigned char*>(pRootNode);
    if (root < pChildNodeBufferStart || root >= pChildNodeBufferEnd)
        delete pRootNode;
    BGSTerrainManager_KillChildNodeBuffer(this);
    NiAVObject* old = BGSTerrainManager_spLODRoot;
    if (old) {
        BGSTerrainManager_spLODRoot = 0;
        unsigned remaining = _InterlockedDecrement(&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
}
