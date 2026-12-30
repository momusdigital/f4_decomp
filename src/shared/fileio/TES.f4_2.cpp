// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "types/PositionPlayerEvent.h"
#include "shared/TESDataHandler.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESObjectCELL.h"
#include "types/TESRegion.h"
#include "types/Sky.h"

// @f4 0x1400f4cc0  shared/fileio/TES.cpp:795
namespace ns_TES_dtor {
// TES::~TES: shuts down the world state (cells, sky, water, loaded areas) and frees the members.

extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Reference count at +0x30, deleting destructor in slot 0.
struct QueuedFile {
    virtual void DeleteSelf(uint32_t flags);
    void* unk08[5];
    uint32_t iRefCount;
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&iRefCount) == 0)
            DeleteSelf(1);
    }
};

struct SharedPtr_TES_dtor {
    QueuedFile* ptr;
    ~SharedPtr_TES_dtor()
    {
        QueuedFile* p = ptr;
        if (p)
            p->DecRef();
    }
    void Reset()
    {
        QueuedFile* p = ptr;
        if (p) {
            ptr = 0;
            p->DecRef();
        }
    }
};


struct NiPtr_TES_dtor {
    NiRefObject* ptr;
    NiPtr_TES_dtor() : ptr(0) {}
    NiPtr_TES_dtor& operator=(const NiPtr_TES_dtor& other)
    {
        if (ptr != other.ptr) {
            NiRefObject* old = ptr;
            ptr = other.ptr;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    ~NiPtr_TES_dtor()
    {
        NiRefObject* p = ptr;
        if (p)
            p->DecRefCount();
    }
    void Reset()
    {
        NiRefObject* p = ptr;
        if (p) {
            ptr = 0;
            p->DecRefCount();
        }
    }
};

struct List_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor {
    ~List_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor();
    NiPtr_TES_dtor item;
    List_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor* next;
};

static inline void FreeNode(List_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor*& node)
{
    if (node) {
        node->~List_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor();
        HeapFree(node);
    }
}

struct Array_TES_dtor : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    ~Array_TES_dtor()
    {
        Clear();
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct GridCellArray {
    virtual void DeleteSelf(uint32_t flags);
    virtual void Detach();
};

struct Renderer_pPlayer_2 {
    struct VTable {
        void* unk[0x88];
        void (*SetState)(Renderer_pPlayer_2* self, int a, bool b);
    }* vtbl;
};


class NiDirectionalLight;
class TESWorldSpace;
class NavMeshInfoMap;
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~TES();
    virtual int ProcessEvent(const BSResource::Archive2::StreamOpenedEvent& event, BSTEventSource<BSResource::Archive2::StreamOpenedEvent>* source);
    virtual int ProcessEvent(const PositionPlayerEvent& event, BSTEventSource<PositionPlayerEvent>* source);

    void* pGridDistantA;                    // 010
    GridCellArray* pGridCellA;        // 018
    NiNode* pObjRoot;                         // 020
    NiNode* pLODLandRoot;                     // 028
    NiNode* pObjLODWaterRoot;                 // 030
    NiDirectionalLight* pObjLight;                        // 038
    NiFogProperty* pObjFog;                          // 040
    int32_t iCurrentGridX;                  // 048
    int32_t iCurrentGridY;                  // 04C
    int32_t iCurrentQueuedX;                // 050
    int32_t iCurrentQueuedY;                // 054
    TESObjectCELL* pInteriorCell;                    // 058
    void** pInteriorBuffer;                 // 060
    void** pExteriorBuffer;                 // 068
    uint32_t iTempInteriorBufferSize;       // 070
    uint32_t iTempExteriorBufferSize;       // 074
    int32_t iSaveGridX;                     // 078
    int32_t iSaveGridY;                     // 07C
    void* pfnTACCallbackFunc;               // 080
    void* pTACCallbackData;                 // 088
    TESRegion* pTACRegionFilter;                 // 090
    Sky* pSky;                             // 098
    List_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor listActiveImageSpaceModifiers;   // 0A0
    uint32_t iTotalToLoad;                  // 0B0
    uint32_t iLoaded;                       // 0B4
    uint64_t CellCaptureStartTime;          // 0B8
    bool bDisablePercentageUpdate;          // 0C0
    bool bShowLANDborders;                  // 0C1
    bool bFadeWhenLoading;                  // 0C2
    bool bForceUpdateMultiBoundExterior;    // 0C3
    bool bCollisionBoxes;                   // 0C4
    bool bRunningCellTests;                 // 0C5
    bool bRunningCellTests2;                // 0C6
    bool bRunningGraphicsTests;             // 0C7
    bool bRunningCellListGraphicsTests;     // 0C8
    bool bRunningSubmergedObjectTest;       // 0C9
    bool bAllowUnusedPurge;                 // 0CA
    float fCell_delta_x;                    // 0CC
    float fCell_delta_y;                    // 0D0
    TESWorldSpace* pWorldSpace;                      // 0D8
    Array_TES_dtor DeadCount;          // 0E0
    SharedPtr_TES_dtor spPreloadedAddonNodes;      // 0F8
    NiPtr_TES_dtor BloodDecalPreload1;             // 100
    SharedPtr_TES_dtor spPreloadedForms;           // 108
    SharedPtr_TES_dtor spPreloadedDefaultModels;   // 110
    void* pParticleCacheHead;               // 118
    uint32_t iPlaceableWaterCount;          // 120
    NavMeshInfoMap* pNavMeshInfoMap;                  // 128
    NiPtr_TES_dtor spLoadedAreaBound;  // 130
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSRangeNode_pVisibilityChangedCB;
extern Renderer_pPlayer_2* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern uint32_t iInteriorBufferSize_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
extern void* BSShaderManager_St[5];
extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern void* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
extern GridCellArray* pIOManager_2;
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern Array_TES_dtor* BGSDefaultObject_pAllObjectsA;

void ResetParticleUpdates();
void ExteriorCellLoader_Release();
void ProcessLists_UnloadAllActorPermanentMagic(void* a);
void BGSWaterCollisionManager_SetAllEnabled(void* a);
void TESWorldSpace_ClearPortalGraph(void* a);
void GridCellArray_EnableQueuedCellAttachDetach(GridCellArray* a, bool b);
void TESObjectLAND_ClearLandShaderBuffers();
void TES_FreeExteriorBuffer(TES* tes, void* a, void* b);
bool TES_IsInteriorBuffered(TES* tes, void* cell);
void TESDataHandler_UnloadCell_TESObjectCELL(TESDataHandler* m, void* cell);
bool TESObjectCELL_IsRefListLocked(void* cell);
void BSFaceGenManager_ClearModelCache(void* a);
void BSTreeManager_RemoveAllTrees(void* a);
void TES_CleanupTemporaryParticleCache(TES* tes);
void ShadowSceneNode_RemoveAllLights(void* a);
void ShadowSceneNode_ProcessQueuedLights(void* a, void* b);
void TESWaterSystem_DisableWaterSystem(void* a, bool b, bool c);
void DeferredDeleter_EnableDeferredDeleter(void* a);
void DeferredDeleter_DeleteAll();
void NiObjectGarbage_ClearAll(void* a);
void TESDataHandler_ClearData(TESDataHandler* m);
void TESWaterSystem_dtor(void* a);
void BGSAutoWater_dtor(void* a);
void IOManager_Pause(void* a);
void ModelLoader_dtor(void* a);
void BGSSaveLoadGame_Destroy();
void BGSSaveLoadManager_Destroy();
void TESObjectCELL_KillSDM();
void TESQuest_KillSDM();
void TESDataHandler_dtor(TESDataHandler* m);
void TESNPC_ClearThreadLocalStorage();
void BSResource_UnregisterArchiveStreamOpenedEventSink(BSTEventSink<BSResource::Archive2::StreamOpenedEvent>* sink);

// Switches the thread's memory context and remembers the previous one.
struct ContextSave_TES_dtor {
    uint32_t old;
    explicit ContextSave_TES_dtor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
};


// src: PC_PDB_2019 0x1400f4cc0
TES::~TES()
{
    uint32_t i;
    {
    ContextSave_TES_dtor outer(0x56);
    ResetParticleUpdates();
    BSRangeNode_pVisibilityChangedCB = 0;
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData = true;
    {
        ContextSave_TES_dtor saved(0xe);
        ExteriorCellLoader_Release();
        saved.Restore();
    }
    pPlayer_2->vtbl->SetState(pPlayer_2, 0, true);
    pObjFog = 0;
    pObjLight = 0;
    pSky = 0;
    ProcessLists_UnloadAllActorPermanentMagic(BSTSingletonSDMBase_pinstanceS_ProcessLists);
    BGSWaterCollisionManager_SetAllEnabled(0);
    if (pWorldSpace)
        TESWorldSpace_ClearPortalGraph(pWorldSpace);
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler) {
        GridCellArray* cells = pGridCellA;
        GridCellArray_EnableQueuedCellAttachDetach(cells, false);
        pGridCellA->Detach();
        TESObjectLAND_ClearLandShaderBuffers();
        GridCellArray_EnableQueuedCellAttachDetach(cells, true);
    }
    TES_FreeExteriorBuffer(this, 0, 0);
    void* cell = pInteriorCell;
    if (cell && !TES_IsInteriorBuffered(this, cell))
        TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, cell);
    for (i = 0; i < iInteriorBufferSize_uValue_str; ++i) {
        if (pInteriorBuffer[i] && !TESObjectCELL_IsRefListLocked(pInteriorBuffer[i])) {
            TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pInteriorBuffer[i]);
            pInteriorBuffer[i] = 0;
        }
    }
    pInteriorCell = 0;
    bFadeWhenLoading = true;
    {
        ContextSave_TES_dtor saved(0x57);
        DeadCount.Clear();
        saved.Restore();
    }
    BSFaceGenManager_ClearModelCache(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager);
    BSTreeManager_RemoveAllTrees(BSTSingletonSDMBase_pinstanceS_BSTreeManager);
    TES_CleanupTemporaryParticleCache(this);
    spPreloadedDefaultModels.Reset();
    BloodDecalPreload1.Reset();
    spPreloadedAddonNodes.Reset();
    spPreloadedForms.Reset();
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData = true;
    void** entry = BSShaderManager_St;
    for (size_t n = 5; n; --n) {
        if (*entry) {
            ShadowSceneNode_RemoveAllLights(*entry);
            ShadowSceneNode_ProcessQueuedLights(*entry, 0);
        }
        ++entry;
    }
    TESWaterSystem_DisableWaterSystem(BSTSingletonSDMBase_pinstanceS_TESWaterSystem, true, true);
    DeferredDeleter_EnableDeferredDeleter(0);
    DeferredDeleter_DeleteAll();
    NiObjectGarbage_ClearAll(0);
    TESDataHandler_ClearData(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
    {
        ContextSave_TES_dtor saved(0x22);
        if (BSTSingletonSDMBase_pinstanceS_TESWaterSystem) {
            TESWaterSystem_dtor(BSTSingletonSDMBase_pinstanceS_TESWaterSystem);
            BSTSingletonSDMBase_pinstanceS_TESWaterSystem = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_BGSAutoWater) {
            BGSAutoWater_dtor(BSTSingletonSDMBase_pinstanceS_BGSAutoWater);
            BSTSingletonSDMBase_pinstanceS_BGSAutoWater = 0;
        }
        saved.Restore();
    }
    IOManager_Pause(pIOManager_2);
    {
        ContextSave_TES_dtor saved(0xe);
        if (BSTSingletonSDMBase_pinstanceS_ModelLoader) {
            ModelLoader_dtor(BSTSingletonSDMBase_pinstanceS_ModelLoader);
            BSTSingletonSDMBase_pinstanceS_ModelLoader = 0;
        }
        if (pIOManager_2)
            pIOManager_2->DeleteSelf(1);
        pIOManager_2 = 0;
        saved.Restore();
    }
    if (pGridCellA)
        pGridCellA->DeleteSelf(1);
    BGSSaveLoadGame_Destroy();
    BGSSaveLoadManager_Destroy();
    spLoadedAreaBound.Reset();
    Array_TES_dtor* worldArray = BGSDefaultObject_pAllObjectsA;
    if (worldArray) {
        worldArray->~Array_TES_dtor();
        HeapFree(worldArray);
        BGSDefaultObject_pAllObjectsA = 0;
    }
    TESObjectCELL_KillSDM();
    TESQuest_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler) {
        TESDataHandler_dtor(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler = 0;
    }
    HeapFree(pInteriorBuffer);
    HeapFree(pExteriorBuffer);
    List_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor* head = &listActiveImageSpaceModifiers;
    while (head->next) {
        List_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor* next = head->next->next;
        head->next->next = 0;
        List_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor* node = head->next;
        FreeNode(node);
        head->next = next;
    }
    head->item.Reset();
    TESNPC_ClearThreadLocalStorage();
    BSResource_UnregisterArchiveStreamOpenedEventSink(this);
    outer.Restore();
    }
}
}   // namespace ns_TES_dtor
