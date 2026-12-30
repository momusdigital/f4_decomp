#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiTransform.h"
#include "shared/NiTObjectArray.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTIteratorBase.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ExtraDataList.h"
#include "types/NavMeshObstacleManager.h"
#include "types/BSPortalGraph.h"
#include "types/Calendar.h"
#include "types/EXTERIOR_DATA.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
    unsigned uiPrevious;
    explicit MemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

#include "NiPointer.h"




class AddCellGrassTask {
  public:
    virtual void Destroy(unsigned auiFlags);
    char pad08[0x28];
    long m_uiRefCount;
    char pad34[0x3c];
    bool bCancel;
    void DecRefCount() {
        long refs = _InterlockedDecrement(&m_uiRefCount);
        if (refs == 0)
            Destroy(1);
    }
};

extern bool TESForm_IsCreated(const TESForm *self);

template <class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
    struct Page {
        T values[N];
        Page *next;
    };
    Page *head, **next, *tail, *free;
    T *endValue, *firstValue;
    unsigned size;

  public:
    BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
    ~BSTObjectArena();
    struct Iterator {
        T *value;
        Page *page;
        Iterator(T *v, Page *p) : value(v), page(p) {}
        void advance() {
            ++value;
            if (value >= page->values + N) {
                page = page->next;
                if (page)
                    value = page->values;
            }
        }
    };
    Iterator end() const {
        T *v = endValue;
        if (tail && v >= tail->values + N && tail->next)
            v = tail->next->values;
        return Iterator(v, 0);
    }
    Iterator begin() const { return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head); }
};
typedef BSTObjectArena<NiPointer<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32> RefArena;

template <class T> struct ArrayIterator : BSTIteratorBase {
    T *current;
    ArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    bool operator!=(const ArrayIterator &rhs) const { return current != rhs.current; }
    void operator++() { ++current; }
};
template <class T> class CellArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    T &operator[](int aiIndex) { return static_cast<T *>(data)[aiIndex]; }
    ArrayIterator<T> begin() {
        T *first = nullptr;
        if (size)
            first = static_cast<T *>(data);
        return first;
    }
    ArrayIterator<T> end() { return !size ? nullptr : static_cast<T *>(data) + size; }
};

struct CellAttachDetachEvent {
    class TESObjectCELL *pCell;
    int eType;
};
extern void CellAttachDetachEventSource_NotifyCellAttachDetach(const CellAttachDetachEvent &arEvt);

class TESObjectLAND {
  public:
    bool IsLoaded();
    void UpdateCullState();
    // ClearLandShaderBuffers receives the result of the second GetLand call as its object.
    void RemoveFromLandShaderBuffers();
};
class ModelLoader {
  public:
    void CancelReferencesForCell(TESObjectCELL *apCell);
};
class TES {
  public:
    char pad00[0x20];
    NiNode *pObjRoot;
    char pad28[0x30];
    TESObjectCELL *pInteriorCell;
    void AddToInteriorBuffer(TESObjectCELL *apCell);
    void MoveToEndOfExteriorBuffer(TESObjectCELL *apCell);
};
class ProcessLists {
  public:
    void RemoveTempEffectsForCell(const TESObjectCELL *apCell);
    void ChangeProcessLevel(TESObjectCELL *apCell, bool abChangeLevel, bool abForceLastSeenTime);
};
class TESDataHandler {
  public:
    char pad0000[0x100d];
    bool bSaveLoadGame;
    bool IsFormIDCreated(unsigned aiFormID);
};
class BGSSaveLoadGame {
  public:
    char pad000[0x360];
    unsigned uiFlags;
    bool GetSaveFlag() const { return (uiFlags >> 1) & 1; }
    void RemoveChanges(TESForm *apForm);
};
class BGSLargeRefData {
  public:
    void HandleCellAttachDetach(TESObjectCELL *apCell, bool abAttach);
};
class BGSTerrainManager {
  public:
    char pad00[0x3c];
    bool bInitialUpdateDone;
    enum UPDATE_TYPE { DetachCell = 3 };
    void Update(const NiPoint3 &aViewPos, const UPDATE_TYPE &aeUpdateType, bool abExteriorPreload);
};
class TESWorldSpace {
  public:
    char pad000[0x88];
    unsigned char cFlags;
    char pad089[0x258 - 0x89];
    BGSLargeRefData LargeRefData;
    BGSTerrainManager *GetTerrainManager(bool abAllowCreate);
    BSPortalGraph *GetPortalGraph();
};
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
  public:
    void UnregisterDynamicObject(NiAVObject *ap3D);
    void RemoveCellVisibilityData(unsigned aCellID);
};
}
struct CameraOwner {
    char pad000[0x140];
    NiAVObject *pCameraNode;
};
struct DetachSetting {
    char pad00[0x25];
    bool bValue;
};
struct VisibilityEntry {
    char pad00[0xc];
    volatile unsigned uiState;
    char pad10[0x10];
    void *pData;
};
struct LOADED_CELL_DATA {
    char pad000[0xd8];
    CellArray<NiPointer<NiNode>> AttachedTransitionCellA;
    char pad0f0[0x1b8 - 0xf0];
    NiPointer<BSPortalGraph> spPortalGraph;
    NiPointer<NiNode> spCell3D;
    char pad1c8[0x20c - 0x1c8];
    unsigned int RefsAttachedDelay;
    char pad210[5];
    bool bRefsFullyLoaded;
};

extern ModelLoader *BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern TES *tes_2;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern NavMeshObstacleManager *BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSSaveLoadGame *pSaveLoadGame;
extern CameraOwner *Main_spWorldRoot;
extern BSPrecomputedVisibility::MultiCellVisibilityData *BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern DetachSetting *appMain;

class TESObjectCELL : public TESForm {
  public:
    char pad20[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    EXTERIOR_DATA *pCellDataExterior;
    TESObjectLAND *pCellLand;
    float fWaterHeight;
    class NavMeshArray *pNavMeshes;
    CellArray<NiPointer<TESObjectREFR>> ReferencesA;
    void *spAutoWater;
    char WaterSet[0x30];
    BSSpinLock kSpinLock;
    TESWorldSpace *pWorldSpace;
    LOADED_CELL_DATA *pLoadedData;
    class BGSLightingTemplate *pLightingTemplate;
    VisibilityEntry *hVisibilityData;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    NiNode *Get3D() const {
        NiNode *pNode = 0;
        if (pLoadedData)
            pNode = pLoadedData->spCell3D;
        return pNode;
    }
    __forceinline NiAVObject *Get3DChild(unsigned short ausIndex) const {
        if (pLoadedData) {
            NiNode *node = pLoadedData->spCell3D;
            if (node && ausIndex < node->m_kChildren.m_usSize)
                return node->m_kChildren.m_pBase[ausIndex];
        }
        return 0;
    }
    BSPortalGraph *GetPortalGraph() const {
        if (pLoadedData && pLoadedData->spPortalGraph)
            return pLoadedData->spPortalGraph;
        if (!IsInterior() && pWorldSpace)
            return pWorldSpace->GetPortalGraph();
        return 0;
    }
    bool IsVisibilityLoaded() const {
        if (!hVisibilityData)
            return false;
        unsigned uiState = hVisibilityData->uiState & 0x70000000;
        return (uiState == 0x30000000 || uiState == 0x40000000) && hVisibilityData->pData;
    }
    bool UseWideCellCoords() const {
        if (pCellDataExterior) {
            int iX = pCellDataExterior->iCellX;
            int iY = pCellDataExterior->iCellY;
            if (iX < -128 || iX > 127 || iY < -128 || iY > 127)
                return true;
        }
        return false;
    }
    void WaitForGrassCreate() {
        unsigned uiSpin = 0;
        while (GrassCreateLock.lockCount != 0) {
            if (uiSpin < 10000) {
                ++uiSpin;
                Sleep(0);
            } else
                Sleep(1);
        }
        _mm_mfence();
    }

    void Detach(bool abDetachHavok, bool abDetachingDuringCellUnload);
    void DetachHavok();
    void CellRefLockEnter();
    void DetachRefHelper(const NiPointer<TESObjectREFR> &arspRef, RefArena &arOutObstaclesToRemove,
                       RefArena &arOutDoorsToRemove) const;
    void SetWaterObjectsDisabled(bool abDisabled);
    TESObjectLAND *GetLand();
    void UnregisterCombinedObjectVisibility();
    void DetachCombinedObjectArt();
};

// src: PC_PDB_2019 0x1403bfe60
void TESObjectCELL::Detach(bool abDetachHavok, bool abDetachingDuringCellUnload) {
    MemoryContextScope context(0x67);
    int eOldState = cCellState;
    if (eOldState == 7 || eOldState == 8) {
        CellAttachDetachEvent detaching = {this, 2};
        CellAttachDetachEventSource_NotifyCellAttachDetach(detaching);
        cCellState = 5;
        if (pCellLand && pCellLand->IsLoaded())
            pCellLand->UpdateCullState();
        BSTSingletonSDMBase_pinstanceS_ModelLoader->CancelReferencesForCell(this);
        {
            BSAutoLock<BSSpinLock> lock(GrassTaskLock);
            NiPointer<AddCellGrassTask> sptask;
            spExtraList.pPtr->GetAddGrassTask(sptask);
            if (sptask)
                sptask->bCancel = true;
        }
        WaitForGrassCreate();
        if (IsInterior())
            tes_2->AddToInteriorBuffer(this);
        else
            tes_2->MoveToEndOfExteriorBuffer(this);
        if (abDetachHavok)
            DetachHavok();
        tes_2->pObjRoot->DetachChild(Get3D());
        RefArena obstaclesToRemove;
        RefArena doorsToRemove;
        CellRefLockEnter();
        for (int i = ReferencesA.size - 1; i >= 0; --i) {
            NiPointer<TESObjectREFR> spref(ReferencesA[i]);
            if (spref)
                DetachRefHelper(spref, obstaclesToRemove, doorsToRemove);
        }
        kSpinLock.Unlock();
        BSTSingletonSDMBase_pinstanceS_ProcessLists->RemoveTempEffectsForCell(this);
        for (RefArena::Iterator it = obstaclesToRemove.begin(), last = obstaclesToRemove.end();
             it.value != last.value; it.advance())
            BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->RemoveObstacleForReference(*it.value);
        for (RefArena::Iterator it = doorsToRemove.begin(), last = doorsToRemove.end(); it.value != last.value;
             it.advance())
            BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->OnDoorRemove(*it.value);
        cCellState = 4;
        bCellDetached = true;
        if (!abDetachingDuringCellUnload && BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bSaveLoadGame)
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ChangeProcessLevel(this, true, true);
        if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(iFormID))
            pSaveLoadGame->RemoveChanges(this);
        if (!IsInterior() && pWorldSpace) {
            TESWorldSpace *pWorld = pWorldSpace;
            pWorld->LargeRefData.HandleCellAttachDetach(this, false);
            if (!tes_2->pInteriorCell && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bSaveLoadGame) {
                BGSTerrainManager *pTerrain = pWorld->GetTerrainManager(false);
                if (pTerrain->bInitialUpdateDone)
                    pTerrain->Update(Main_spWorldRoot->pCameraNode->m_kWorld.m_Translate, BGSTerrainManager::DetachCell,
                                     false);
            }
        }
        BSPortalGraph *pPortalGraph = GetPortalGraph();
        if (pPortalGraph) {
            pPortalGraph->DetachQAlwaysRenderChild(Get3DChild(0));
            pPortalGraph->DetachQAlwaysRenderChild(Get3DChild(1));
            pPortalGraph->DetachQAlwaysRenderChild(Get3DChild(4));
            if (!IsInterior() && pWorldSpace && (pWorldSpace->cFlags & 0x40)) {
                for (unsigned i = 0; i < 4; ++i) {
                    NiNode *pNode = static_cast<NiNode *>(Get3DChild(2));
                    pPortalGraph->DetachQAlwaysRenderChild(pNode ? static_cast<NiAVObject*>(pNode->m_kChildren.m_pBase[i]) : 0);
                }
            }
            pPortalGraph->RemoveUnboundNode(static_cast<NiNode *>(Get3DChild(3)));
            if (pLoadedData) {
                for (auto object : pLoadedData->AttachedTransitionCellA) {
                    if (object) {
                        pPortalGraph->DetachQAlwaysRenderChild(object);
                        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->UnregisterDynamicObject(object);
                    }
                }
            }
        }
        SetWaterObjectsDisabled(true);
        CellAttachDetachEvent detached = {this, 3};
        CellAttachDetachEventSource_NotifyCellAttachDetach(detached);
        if (GetLand())
            GetLand()->RemoveFromLandShaderBuffers();
        UnregisterCombinedObjectVisibility();
        if (IsVisibilityLoaded())
            BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RemoveCellVisibilityData(iFormID);
        pLoadedData->RefsAttachedDelay = 0;
        pLoadedData->bRefsFullyLoaded = false;
    }
    DetachCombinedObjectArt();
    if (eOldState >= 4 && !TESForm_IsCreated(this)) {
        unsigned uiHoursPassed = BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed();
        if (uiHoursPassed != 0xffffffff || spExtraList.pPtr->GetDetachTime() != 0) {
            if (!((pSaveLoadGame->GetSaveFlag() || appMain->bValue) && uiHoursPassed))
                spExtraList.pPtr->SetDetachTime(uiHoursPassed);
            if (uiHoursPassed) {
                AddChange(0x40000000);
                if (!IsInterior()) {
                    if (UseWideCellCoords())
                        AddChange(0x10000000);
                    else
                        AddChange(0x20000000);
                }
            } else {
                RemoveChange(0x70000000);
            }
        }
    }
}
