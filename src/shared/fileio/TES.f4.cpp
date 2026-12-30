// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <limits.h>
#include "BSFaceGenAnimationData.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <stddef.h>
#include "shared/IOTask.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSTArrayIterator.h"
#include "shared/TESDataHandler.h"
#include "shared/ProcessLists.h"
#include "BSExtraData.h"
#include "types/BaseExtraList.h"
#include "types/BSPortalGraph.h"
#include "types/BSCullingProcess.h"
#include "types/BGSLocation.h"
#include "types/BGSEncounterZone.h"
#include "types/NavMeshObstacleManager.h"
#include "types/LoadedAreaBound.h"
#include "types/BGSTerrainNode.h"
#include "types/MenuControls.h"
#include "types/MessageMenuManager.h"
#include "types/PipboyDataManager.h"
#include "types/IFadeDoneCallback.h"
#include "types/TESObjectCELL.h"
#include "types/NiCamera.h"
#include "types/ScrapHeap.h"
#include "types/BSShaderData.h"
#include "types/BSGeometry.h"
#include "enums/BSContainer.h"

// @f4 0x1400f4420  shared/fileio/TES.cpp:10464
namespace ns_AddCellGrassTask_CreateGrassLoadTaskForCell {
class TESObjectLAND;
class IOTask;
class IOManager;
class TESObjectCELL;
class AddCellGrassTask;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { T* p = m_pObject; if (p && _InterlockedDecrement((long*)&p->m_uiRefCount) == 0) delete p; }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject) _InterlockedIncrement((long*)&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld && pOld->DecRef() == 0) delete pOld;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class ExtraDataList
{
public:
    void GetAddGrassTask(NiPointer<AddCellGrassTask>& arspTask);
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectCELL
{
public:
    char _pad00[0x48];
    BSTSmartPointer<ExtraDataList> spExtraList; // +0x48
    char _pad50[0xf0 - 0x50];

    void GetDataXandY(int& arX, int& arY) const;
    TESObjectLAND* GetLand();
    void SetAddGrassTask(AddCellGrassTask* apTask);
};

class TESObjectLAND
{
public:
    void PreloadGrassData(class QueuedFile* apTask);
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_4 = 4 };

class IOTask
{
public:
    virtual ~IOTask();
    char _pad08[0x28];
    void IncRef() { _InterlockedIncrement((long*)&m_uiRefCount); }
    unsigned int DecRef() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); return uiCount; }
    unsigned int m_uiRefCount; // +0x30
    char _pad34[0x4];
};

class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    char _pad38[0x60 - 0x38];
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};

extern IOManager* pIOManager_2;

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class AddCellGrassTask : public QueuedFile
{
public:
    AddCellGrassTask(TESObjectCELL& arCell) : QueuedFile(IO_TASK_PRIORITY_4, 0, true), rCell(arCell), bCancel(false)
    {
        arCell.GetDataXandY(x, y);
    }
    void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    // src: PC_PDB_2019 0x1400f4420
    static void CreateGrassLoadTaskForCell(TESObjectCELL& arCell);

    TESObjectCELL& rCell; // +0x60
    int x;                // +0x68
    int y;                // +0x6C
    bool bCancel;         // +0x70
};

// src: PC_PDB_2019 0x1400f4420
void AddCellGrassTask::CreateGrassLoadTaskForCell(TESObjectCELL& arCell)
{
    NiPointer<AddCellGrassTask> sptask;
    arCell.spExtraList->GetAddGrassTask(sptask);
    if (!sptask)
    {
        MemoryContextScope kScope(0x20);
        sptask = new AddCellGrassTask(arCell);
        arCell.SetAddGrassTask(sptask);
        arCell.GetLand()->PreloadGrassData(sptask);
        pIOManager_2->AddTask(sptask);
    }
}
}   // namespace ns_AddCellGrassTask_CreateGrassLoadTaskForCell

// @f4 0x1400f4670  shared/fileio/TES.cpp:487
namespace ns_LoadingStatusChanged_RegisterForEvent {
// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink;

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace LoadingStatusChanged {
// class key unknown (no RTTI)
class Event;
}

// src: RTTI
template <>
class BSTEventSource<LoadingStatusChanged::Event> {
public:
    // BSTEventSource<LoadingStatusChanged::Event>::RegisterSink  // src: modding community (Buffout 4 PDB)
    void RegisterSink(BSTEventSink<LoadingStatusChanged::Event>* sink);
};

// LoadingStatusChanged::QEventSource: the event source.  src: modding community (Buffout 4 PDB)
BSTEventSource<LoadingStatusChanged::Event>* LoadingStatusChanged_QEventSource();

namespace LoadingStatusChanged {

// Adds a sink to the event source.  src: modding community (Buffout 4 PDB)
void RegisterForEvent(BSTEventSink<LoadingStatusChanged::Event>* apSink)
{
    MemoryContextScope context(7);
    LoadingStatusChanged_QEventSource()->RegisterSink(apSink);
}

}
}   // namespace ns_LoadingStatusChanged_RegisterForEvent

// @f4 0x1400f5370  shared/fileio/TES.cpp:913
namespace ns_TES_InitializeWater {
class TES;
class TES {
public:
    void InitializeWater();
};

extern int64_t BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern int64_t BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
extern uint8_t BSTSingletonSDMOpStaticBuffer_TESWaterSystem_QBuffer_cBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_BGSAutoWater_QBuffer_cBuffer;
extern __declspec(thread) uint32_t etMemContextS;
int64_t BGSAutoWater_ctor(uint8_t *);
int64_t TESWaterSystem_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1400f5370
void TES::InitializeWater()
{
    uint8_t *self = (uint8_t *)this;
    bool v3;

    v3 = BSTSingletonSDMBase_pinstanceS_TESWaterSystem == 0;
    MemoryContextScope ctx0(0x22);
    if (v3) {
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem = TESWaterSystem_ctor((uint8_t *)&BSTSingletonSDMOpStaticBuffer_TESWaterSystem_QBuffer_cBuffer);
    }
    if (BSTSingletonSDMBase_pinstanceS_BGSAutoWater == 0) {
        BSTSingletonSDMBase_pinstanceS_BGSAutoWater = BGSAutoWater_ctor((uint8_t *)&BSTSingletonSDMOpStaticBuffer_BGSAutoWater_QBuffer_cBuffer);
    }
    return;
}
}   // namespace ns_TES_InitializeWater

// @f4 0x1400f6fc0  shared/fileio/TES.cpp:3355
namespace ns_TES_ClearTransitionCells {



class ExtraDataList
{
public:
    uint64_t uiRefCount;
    BaseExtraList kExtraData;
    BSReadWriteLock kLock;

    void RemoveExtra(unsigned char aucType)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kAutoLock(kLock);
        kExtraData.RemoveExtra(aucType);
    }
};

class TESObjectCELL
{
public:
    uint8_t pad00[0x48];
    ExtraDataList* spExtraList;
};

class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* apCell);
};

class TransitionCellArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        TESObjectCELL** pCurrent;

        explicit iterator(TESObjectCELL** apPtr) : pCurrent(apPtr) {}
        TESObjectCELL*& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
    };

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<TESObjectCELL**>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<TESObjectCELL**>(data) + size);
    }

    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

extern TransitionCellArray TransitionCellA;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TES
{
public:
    void ClearTransitionCells();
};

// src: PC_PDB_2019 0x1400f6fc0
void TES::ClearTransitionCells()
{
    for (TESObjectCELL* pCell : TransitionCellA)
    {
        pCell->spExtraList->RemoveExtra(0x7f);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(pCell);
    }
    TransitionCellA.Clear();
}
}   // namespace ns_TES_ClearTransitionCells

// @f4 0x1400f7d50  shared/fileio/TES.cpp:3621
namespace ns_TES_LoadInterior {
// src: PC_PDB_2019 0x1400f7d50

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pVisibleSet(0), uiFlags(0) {}
    float fTime;
    NiCamera* pCamera;
    void* pVisibleSet;
    uint32_t uiFlags;
};

class TESWorldSpace;

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
public:
    char pad00[0x134];
    uint16_t usChildCount;
};


class ExtraDataList
{
public:
    TESWorldSpace* GetInteriorLODWorldSpace() const;
};

class TESObjectCELL
{
public:
    BGSEncounterZone* GetEncounterZone();
    void Detach(bool abFlag1, bool abFlag2);
    BGSLocation* GetLocation();
    void AttachToWorld(NiNode* apRoot);
    bool LoadAllTempData();
    void AttachModels(bool abFlag);
    void AttachCombinedObjectArt();
    NiNode* Load3D();
    void AttachLights(bool abFlag);
    uint32_t TESObjectCELL_GetQueuedRefCount();
    uint32_t GetQueuedRefCount() { return TESObjectCELL_GetQueuedRefCount(); }

    enum CELL_STATE { CS_ATTACHED = 4, CS_DETACHING = 8 };

    char pad00[0x44];
    uint8_t cCellState;
    char pad45[0x48 - 0x45];
    ExtraDataList* spExtraList;
    char pad50[0x80 - 0x50];
    int iRefCount;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    void EnableQueuedCellAttachDetach(bool abEnable);
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;
};

class BGSTerrainManager
{
public:
    static void Show();
    static void Hide();
};

class TESWorldSpace
{
public:
    void DetachPortalGraph();
    TESObjectCELL* GetSkyCell();
};

class ShadowSceneNode
{
public:
    void SetPortalGraph(BSPortalGraph* apGraph);
    void ProcessQueuedLights(BSCullingProcess* apProcess);
};

class TESDataHandler
{
public:
    void CloseAllTES(bool abFlag);
};

class ProcessLists
{
public:
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_HIGH = 2, IO_TASK_PRIORITY_LOW = 4 };

class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};


class BSShaderManager
{
public:
    static void SetInterior(bool abInterior);
    static void ClearAllShaderPassStages();
};

namespace BSTextureDB
{
    void PurgeUnusedTextures(bool abFlag);
}

namespace JobListManager
{
    void Reset();
}

namespace BSPrecomputedVisibility
{
    class MultiCellVisibilityData
    {
    public:
        void Update(bool abFlag);
    };
}


struct bhkWorldM
{
    char pad00[0x172];
    bool bEnabled;
};

class ExteriorCellSingleton
{
public:
    bhkWorldM* pData;
};

class BGSSaveLoadGame
{
public:
    bool GetLoading() const { return (uiGlobalFlags >> 1) & 1; }

    char pad00[0x360];
    uint32_t uiGlobalFlags;
};

class BSTEventSinkStub
{
public:
    virtual void Slot00();
};

class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class QueuedFile;
class NiTexture;
class NavMeshInfoMap;
class TES : public BSTEventSinkStub
{
public:
    void LoadInterior(TESObjectCELL* apNewInterior, const NiPoint3* apPos);
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abFlag, TESObjectCELL* apCell);
    void PurgeBufferedCells();
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    void SetAtmosphere(TESObjectCELL* apCell);
    void RemoveAllGrass();
    void ShowLoadingMenu(BGSLocation* apLocation, bool abFlag1, bool abFlag2);
    void HideLoadingMenu(BGSLocation* apLocation, bool abFlag1, float afTime, bool abFlag2);
    void RemoveCellFromInteriorBuffer(TESObjectCELL* apCell);
    void ActivateAllSubmergedReferencesIslands();

    TESObjectCELL* GetCurrentCell()
    {
        if (pInteriorCell)
            return pInteriorCell;
        if (iCurrentGridX != 0x7fffffff && iCurrentGridY != 0x7fffffff)
            return GetGridCellCell(iCurrentGridX, iCurrentGridY);
        return 0;
    }


protected:
    void DetachGridCells();
    uint32_t FreeExteriorBuffer(bool abFlag, TESWorldSpace* apWorld);
    bool IsInteriorBuffered(TESObjectCELL* apCell);
    void AddToInteriorBuffer(TESObjectCELL* apCell);

public:
    void* pSink2;
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    uint32_t iTempInteriorBufferSize;
    uint32_t iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    char listActiveImageSpaceModifiers[0x10];
    uint32_t iTotalToLoad;
    uint32_t iLoaded;
    uint64_t CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    char DeadCount[0x18];
    QueuedFile* spPreloadedAddonNodes;
    NiTexture* BloodDecalPreload1;
    QueuedFile* spPreloadedForms;
    QueuedFile* spPreloadedDefaultModels;
    void* pParticleCacheHead;
    uint32_t iPlaceableWaterCount;
    NavMeshInfoMap* pNavMeshInfoMap;
    LoadedAreaBound* spLoadedAreaBound;
};

class QueuedCellAttachDetachGuard
{
public:
    QueuedCellAttachDetachGuard(GridCellArray* apArray) : pArray(apArray) { pArray->EnableQueuedCellAttachDetach(false); }
    ~QueuedCellAttachDetachGuard() { pArray->EnableQueuedCellAttachDetach(true); }
    GridCellArray* pArray;
};

inline int FloorToInt(float afValue)
{
    float ftrunc = (float)(int)afValue;
    if (!(afValue - ftrunc >= 0.0f))
        ftrunc -= 1.0f;
    return (int)ftrunc;
}

extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern ShadowSceneNode* BSShaderManager_St;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSSaveLoadGame* pSaveLoadGame;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern IOManager* pIOManager_2;
extern TES* tes_2;
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bPreemptivelyUnloadCells;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iLargeIntRefCount;

void TES::LoadInterior(TESObjectCELL* apNewInterior, const NiPoint3* apPos)
{
    QueuedCellAttachDetachGuard QueuedGuard(pGridCellA);
    BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pData->bEnabled = false;
    TESObjectCELL* poldcell = pInteriorCell;
    if (poldcell == apNewInterior) {
        UpdateCurrentGridCell(*apPos, false, 0);
        return;
    }
    bool bLoading = pSaveLoadGame->GetLoading();
    if (bPreemptivelyUnloadCells.uValue.b) {
        uint32_t ufreed;
        if (poldcell) {
            DetachGridCells();
            ufreed = FreeExteriorBuffer(true, 0);
        } else
            ufreed = FreeExteriorBuffer(true, 0);
        if (ufreed && bAllowUnusedPurge)
            BSTextureDB::PurgeUnusedTextures(false);
    }
    BGSEncounterZone* pzone = apNewInterior->GetEncounterZone();
    if (pzone)
        pzone->DetermineLevel();
    RemoveAllGrass();
    BSShaderManager_St->SetPortalGraph(0);
    BSShaderManager_St->ProcessQueuedLights(0);
    bool bwasInterior = false;
    if (poldcell) {
        bwasInterior = true;
        poldcell->Detach(bwasInterior, false);
        BSShaderManager::ClearAllShaderPassStages();
    }
    if (!IsInteriorBuffered(apNewInterior)) {
        JobListManager::Reset();
        TESObjectCELL* plast = pInteriorBuffer[iInteriorBufferSize.uValue.u - 1];
        if (plast)
            RemoveCellFromInteriorBuffer(plast);
    }
    pInteriorCell = apNewInterior;
    BSShaderManager::SetInterior(true);
    if (apNewInterior) {
        if (iSaveGridX == 0x7fffffff && !bwasInterior) {
            iSaveGridX = iCurrentGridX;
            iSaveGridY = iCurrentGridY;
            if (BSTSingletonSDMBase_pinstanceS_TESDataHandler) {
                for (uint32_t x = 0; x < uGridsToLoad.uValue.u; ++x) {
                    for (uint32_t y = 0; y < uGridsToLoad.uValue.u; ++y) {
                        TESObjectCELL* pgridcell = pGridCellA->Get(x, y)->pCell;
                        if (pgridcell && pgridcell->cCellState == TESObjectCELL::CS_DETACHING)
                            pgridcell->Detach(false, false);
                    }
                }
                if (!GetCurrentCell()->spExtraList->GetInteriorLODWorldSpace())
                    BGSTerrainManager::Hide();
                else
                    BGSTerrainManager::Show();
                if (pWorldSpace)
                    pWorldSpace->DetachPortalGraph();
                NiUpdateData UpdateData;
                pLODLandRoot->Update(UpdateData);
            }
        }
        if (pWorldSpace) {
            TESObjectCELL* pskycell = pWorldSpace->GetSkyCell();
            if (pskycell && pskycell->cCellState == TESObjectCELL::CS_DETACHING)
                pskycell->Detach(true, false);
        }
        iCurrentGridX = FloorToInt(apPos->x) >> 12;
        iCurrentGridY = FloorToInt(apPos->y) >> 12;
        apNewInterior->LoadAllTempData();
        if (bPreemptivelyUnloadCells.uValue.b && apNewInterior->iRefCount > iLargeIntRefCount.uValue.i)
            PurgeBufferedCells();
        if (apNewInterior->iRefCount && apNewInterior->cCellState != TESObjectCELL::CS_ATTACHED)
            ShowLoadingMenu(apNewInterior->GetLocation(), true, false);
        apNewInterior->AttachToWorld(pObjRoot);
        if (spLoadedAreaBound)
            spLoadedAreaBound->Clear();
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessInitPackageLocationsQueue();
        apNewInterior->AttachModels(true);
        SetAtmosphere(apNewInterior);
        if (!bLoading) {
            if (apNewInterior->GetQueuedRefCount())
                pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessInitPackageLocationsQueue();
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessInitAnimPositionQueue();
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessSyncPositionQueue();
            if (apNewInterior->GetQueuedRefCount())
                pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
        }
        apNewInterior->AttachCombinedObjectArt();
        tes_2->ActivateAllSubmergedReferencesIslands();
        if (bAllowUnusedPurge)
            BSTextureDB::PurgeUnusedTextures(false);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->CloseAllTES(false);
        NiNode* p3d = apNewInterior->Load3D();
        if (!p3d->usChildCount) {
            NiUpdateData UpdateData;
            p3d->Update(UpdateData);
        }
        apNewInterior->AttachLights(true);
        AddToInteriorBuffer(apNewInterior);
    }
    if (bRunningCellTests || bRunningCellTests2)
        HideLoadingMenu(0, false, -1.0f, false);
    BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->Update(true);
    if (bAllowUnusedPurge)
        BSTextureDB::PurgeUnusedTextures(false);
    if (!pSaveLoadGame->GetLoading())
        BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->ForceUpdateAllObstacles();
}
}   // namespace ns_TES_LoadInterior

// @f4 0x1400f8250  shared/fileio/TES.cpp:3846
namespace ns_TES_LeaveInterior {
// src: PC_PDB_2019 0x1400f8250

class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}
    float x, y;
};

class NiCamera;
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pVisibleSet(0), uiFlags(0) {}
    float fTime;
    NiCamera* pCamera;
    void* pVisibleSet;
    uint32_t uiFlags;
};

class NiNode;
class TESClimate;
struct GridCell;

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

class TESObjectCELL
{
public:
    BSPortalGraph* GetPortalGraph() const;
    void Detach(bool abFlag1, bool abFlag2);
    void ChangeProcessLevel(bool abHigh, bool abFlag);
    void AttachModels(bool abFlag);
    void RegisterCombinedObjectVisibility();
    BGSLocation* GetLocation();
    void AttachToWorld(NiNode* apRoot);

    enum CELL_STATE { CS_ATTACHED = 4, CS_DETACHING = 8 };

    char pad00[0x44];
    uint8_t cCellState;
    char pad45[0x80 - 0x45];
    int iRefCount;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    void EnableQueuedCellAttachDetach(bool abEnable);
    bool HasAllCellsLoaded() const;
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;
    void AttachToWorld(NiNode* apRoot, uint32_t auiX, uint32_t auiY);
    void AttachAllLand3D();
};

class BGSTerrainManager
{
public:
    enum UPDATE_TYPE { UPDATE_FORCE = 2 };
    static void Show();
    void Update(const NiPoint3& arPos, const UPDATE_TYPE& areType, bool abFlag);

    char pad00[0x10];
    BGSTerrainNode* pLODData;
};

class TESWorldSpace
{
public:
    void AttachPortalGraph();
    BGSTerrainManager* GetTerrainManager(bool abCreate);
    TESObjectCELL* GetSkyCell();
    bool GetNoSky() const;

    char pad00[0x190];
    TESClimate* pClimate;
};

class Sky
{
public:
    enum SKY_MODE { SM_NONE = 0, SM_INTERIOR = 1, SM_SKYDOME_ONLY = 2, SM_FULL = 3 };
    void SetMode(SKY_MODE aeMode);
    void SetNoSky(bool abNoSky)
    {
        if (abNoSky)
            uiFlags |= 0x80;
        else
            uiFlags &= ~0x80;
    }

    char pad00[0x28];
    TESClimate* pCurrentClimate;
    char pad30[0x36c - 0x30];
    SKY_MODE eMode;
    char pad370[0x394 - 0x370];
    uint32_t uiFlags;
};

class ShadowSceneNode
{
public:
    void SetPortalGraph(BSPortalGraph* apGraph);
    void RemoveAllLights();

    char pad00[0x238];
    BSPortalGraph* pPortalGraph;
};

class PlayerCharacter
{
public:
    bool IsPipboyLightOn() const;
    void TogglePipboyLight();
    void ReAddLights();
};

class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* apCell);
};

class ModelLoader
{
public:
    bool IsFileQueuedForCell(TESObjectCELL* apCell, bool abFlag);
};

class ProcessLists
{
public:
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_LOW = 4 };

class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

class NavMeshObstacleManager
{
public:
    void ForceUpdateAllObstacles();
};

class BSShaderManager
{
public:
    static void SetInterior(bool abInterior);
};

namespace BSTextureDB
{
    void PurgeUnusedTextures(bool abFlag);
}

struct bhkWorldM
{
    char pad00[0x172];
    bool bEnabled;
};

class ExteriorCellSingleton
{
public:
    bhkWorldM* pData;
};

class TESWaterSystem
{
public:
    char pad00[0xbc];
    bool bUpdateWater;
};

class BGSSaveLoadGame
{
public:
    bool GetLoading() const { return (uiGlobalFlags >> 1) & 1; }

    char pad00[0x360];
    uint32_t uiGlobalFlags;
};

class BSTEventSinkStub
{
public:
    virtual void Slot00();
};

class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class TES : public BSTEventSinkStub
{
public:
    void LeaveInterior(const NiPoint3* apPos);
    BSGeometry* GetLandGeometry(const NiPoint3& arPos);
    void PurgeBufferedCells();
    void SetWorldSpace(TESWorldSpace* apWorldSpace, bool abFlag);
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abFlag, TESObjectCELL* apCell);
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    void ShowLoadingMenu(BGSLocation* apLocation, bool abFlag1, bool abFlag2);
    void HideLoadingMenu(BGSLocation* apLocation, bool abFlag1, float afTime, bool abFlag2);
    void InitDistantTextureBlending();
    void ActivateAllSubmergedReferencesIslands();
    void UpdateGridLights();

protected:
    bool IsInteriorBuffered(TESObjectCELL* apCell);
    void UpdateEdgeCellVisibility();
    void HideUnneededLandPasses();

public:
    void* pSink2;
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    uint32_t iTempInteriorBufferSize;
    uint32_t iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    char listActiveImageSpaceModifiers[0x10];
    uint32_t iTotalToLoad;
    uint32_t iLoaded;
    uint64_t CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

class QueuedCellAttachDetachGuard
{
public:
    QueuedCellAttachDetachGuard(GridCellArray* apArray) : pArray(apArray) { pArray->EnableQueuedCellAttachDetach(false); }
    ~QueuedCellAttachDetachGuard() { pArray->EnableQueuedCellAttachDetach(true); }
    GridCellArray* pArray;
};

extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern ShadowSceneNode* BSShaderManager_St;
extern PlayerCharacter* pPlayer_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSSaveLoadGame* pSaveLoadGame;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern IOManager* pIOManager_2;
extern TES* tes_2;
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bPreemptivelyUnloadCells;
extern SettingT<INISettingCollection> iLargeIntRefCount;
extern bool TES_bLODFadeInProgress;
extern bool BSShaderManager_St_bLODFadeInProgress;
extern NiPoint2 BSShaderManager_St_kOldGridArrayCenter_x;
extern NiPoint2 BSShaderManager_St_kGridArrayCenter_x;
extern float BSShaderManager_St_fTimerValues_5;
extern float BSShaderManager_St_kfGriddArrayLerpStart;
extern bool BSShaderManager_bInLODWorld;

void TES::LeaveInterior(const NiPoint3* apPos)
{
    QueuedCellAttachDetachGuard QueuedGuard(pGridCellA);
    BSShaderManager::SetInterior(false);
    BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pData->bEnabled = true;
    TESObjectCELL* pcell = pInteriorCell;
    if (pcell) {
        BSPortalGraph* pgraph = BSShaderManager_St->pPortalGraph;
        if (pgraph == pcell->GetPortalGraph())
            BSShaderManager_St->SetPortalGraph(0);
        if (pPlayer_2->IsPipboyLightOn())
            pPlayer_2->TogglePipboyLight();
        pcell->Detach(true, false);
        if (!IsInteriorBuffered(pcell))
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(pcell);
        else
            pcell->ChangeProcessLevel(true, false);
        pInteriorCell = 0;
        if (!pSaveLoadGame->GetLoading()) {
            if (iSaveGridX != 0x7fffffff) {
                if (pGridCellA->HasAllCellsLoaded()) {
                    iCurrentGridX = iSaveGridX;
                    iCurrentGridY = iSaveGridY;
                    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler) {
                        for (uint32_t x = 0; x < uGridsToLoad.uValue.u; ++x) {
                            for (uint32_t y = 0; y < uGridsToLoad.uValue.u; ++y) {
                                TESObjectCELL* pgridcell = pGridCellA->Get(x, y)->pCell;
                                if (pgridcell && pgridcell->cCellState == TESObjectCELL::CS_ATTACHED) {
                                    pGridCellA->AttachToWorld(pObjRoot, x, y);
                                    pgridcell->AttachModels(false);
                                    pgridcell->RegisterCombinedObjectVisibility();
                                }
                            }
                        }
                        BGSTerrainManager::Show();
                        if (pWorldSpace)
                            pWorldSpace->AttachPortalGraph();
                        NiUpdateData UpdateData;
                        pLODLandRoot->Update(UpdateData);
                    }
                } else {
                    iCurrentGridX = 0x7fffffff;
                    iCurrentGridY = 0x7fffffff;
                    iCurrentQueuedX = 0x7fffffff;
                    iCurrentQueuedY = 0x7fffffff;
                }
                iSaveGridX = 0x7fffffff;
                iSaveGridY = 0x7fffffff;
            } else if (!GetLandGeometry(*apPos)) {
                iCurrentGridX = 0x7fffffff;
                iCurrentGridY = 0x7fffffff;
                iCurrentQueuedX = 0x7fffffff;
                iCurrentQueuedY = 0x7fffffff;
            }
        }
        BSShaderManager_St->RemoveAllLights();
    }

    bool bLoading = pSaveLoadGame->GetLoading();
    if (bPreemptivelyUnloadCells.uValue.b && pcell && pcell->iRefCount > iLargeIntRefCount.uValue.i) {
        TESWorldSpace* pworld = pWorldSpace;
        PurgeBufferedCells();
        SetWorldSpace(pworld, true);
    }
    UpdateCurrentGridCell(*apPos, false, 0);
    if (pWorldSpace) {
        BGSTerrainManager* pmanager = pWorldSpace->GetTerrainManager(true);
        pmanager->Update(*apPos, BGSTerrainManager::UPDATE_FORCE, false);
    }
    pPlayer_2->ReAddLights();
    BGSTerrainManager::Show();
    TESObjectCELL* pcurrentcell = GetGridCellCell(iCurrentGridX, iCurrentGridY);
    if (BSTSingletonSDMBase_pinstanceS_ModelLoader->IsFileQueuedForCell(pcurrentcell, true))
        ShowLoadingMenu(pcurrentcell->GetLocation(), false, false);
    if (pWorldSpace) {
        TESObjectCELL* pskycell = pWorldSpace->GetSkyCell();
        if (pskycell && pskycell->cCellState != TESObjectCELL::CS_DETACHING) {
            pskycell->AttachToWorld(pObjRoot);
            pskycell->AttachModels(false);
        }
    }
    if (!bLoading) {
        pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_LOW);
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessInitPackageLocationsQueue();
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessInitAnimPositionQueue();
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessSyncPositionQueue();
        pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_LOW);
    }
    UpdateEdgeCellVisibility();
    pGridCellA->AttachAllLand3D();
    tes_2->InitDistantTextureBlending();
    HideUnneededLandPasses();
    ActivateAllSubmergedReferencesIslands();
    UpdateGridLights();
    if (pSky->eMode != Sky::SM_NONE) {
        bool bNoSky = false;
        Sky::SKY_MODE eMode = Sky::SM_FULL;
        TESClimate* pclimate = 0;
        if (pWorldSpace) {
            bNoSky = pWorldSpace->GetNoSky();
            pclimate = pWorldSpace->pClimate;
            if (pclimate)
                eMode = bNoSky ? Sky::SM_INTERIOR : Sky::SM_SKYDOME_ONLY;
        }
        pSky->SetNoSky(bNoSky);
        pSky->pCurrentClimate = pclimate;
        pSky->SetMode(eMode);
    }
    if (bRunningCellTests || bRunningCellTests2)
        HideLoadingMenu(0, false, -1.0f, false);
    if (bAllowUnusedPurge)
        BSTextureDB::PurgeUnusedTextures(false);
    BSTSingletonSDMBase_pinstanceS_TESWaterSystem->bUpdateWater = true;
    NiPoint2 kcenter((iCurrentGridX + 0.5f) * 4096.0f, (iCurrentGridY + 0.5f) * 4096.0f);
    TES_bLODFadeInProgress = false;
    BSShaderManager_St_bLODFadeInProgress = false;
    BSShaderManager_St_kGridArrayCenter_x = kcenter;
    BSShaderManager_St_kOldGridArrayCenter_x = kcenter;
    BSShaderManager_St_kfGriddArrayLerpStart = BSShaderManager_St_fTimerValues_5;
    BSShaderManager_bInLODWorld = pWorldSpace && pWorldSpace->GetTerrainManager(false)->pLODData;
    if (!pSaveLoadGame->GetLoading())
        BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->ForceUpdateAllObstacles();
}
}   // namespace ns_TES_LeaveInterior

// @f4 0x1400f9570  shared/fileio/TES.cpp:8002
namespace ns_TES_ClearDeadCountList {
struct DeadArr : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

struct TES {
    char pad[0xe0];
    DeadArr DeadCount;
    void ClearDeadCountList();
};
struct Ctx { uint32_t prev; Ctx(uint32_t c) { prev = etMemContextS; etMemContextS = c; } ~Ctx() { etMemContextS = prev; } };
// src: PC_PDB_2019 0x1400f9570
void TES::ClearDeadCountList()
{
    Ctx c(0x57);
    DeadCount.Clear();
}
}   // namespace ns_TES_ClearDeadCountList

// @f4 0x1400f9630  shared/fileio/TES.cpp:8027
namespace ns_TES_ClearDeadCount {
class TESActorBase;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

template <class T>
struct DeadCountBSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        ~iterator() {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T* operator->() const { return ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    iterator Erase(iterator it)
    {
        uint32_t index = static_cast<uint32_t>(it.ptr - static_cast<T*>(data));
        uint32_t moveCount = 1;
        uint32_t remaining = size - index - 1;
        if (remaining < moveCount)
            moveCount = remaining;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        --size;
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + index);
    }
};

class TES
{
public:
    void ClearDeadCount(TESActorBase* apObject); // src: PC_PDB_2019 0x1400f9630

    uint64_t unk00;
    uint64_t unk08;
    uint64_t pGridDistantA;
    uint64_t pGridCellA;
    uint64_t pObjRoot;
    uint64_t pLODLandRoot;
    uint64_t pObjLODWaterRoot;
    uint64_t pObjLight;
    uint64_t pObjFog;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t pInteriorCell;
    uint64_t pInteriorBuffer;
    uint64_t pExteriorBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pfnTACCallbackFunc;
    uint64_t pTACCallbackData;
    uint64_t pTACRegionFilter;
    uint64_t pSky;
    uint64_t listActiveImageSpaceModifiers_m_item_m_pObject;
    uint64_t listActiveImageSpaceModifiers_m_pkNext;
    uint64_t unkb0;
    uint64_t CellCaptureStartTime;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pWorldSpace;
    DeadCountBSTArray<BSTTuple<TESActorBase*, uint16_t> > DeadCount;
};

// src: PC_PDB_2019 0x1400f9630
void TES::ClearDeadCount(TESActorBase* apObject)
{
    DeadCountBSTArray<BSTTuple<TESActorBase*, uint16_t> >::iterator it = DeadCount.begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != DeadCount.end() && eResult == BSContainer::kContinue)
    {
        bool bMatched = (it->first == apObject);
        eResult = bMatched ? BSContainer::kAbort : BSContainer::kContinue;
        if (bMatched)
        {
            it = DeadCount.Erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace ns_TES_ClearDeadCount

// @f4 0x1400f9750  shared/fileio/TES.cpp:8039
namespace ns_TES_AddDeadCount {
// src: PC_PDB_2019 0x1400f9750

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T* begin() { if (!this->size) return 0; return QData(); }
    T* end() { if (!this->size) return 0; return QData() + this->size; }

    template <class A1, class A2>
    uint32_t Emplace(A1 a1, A2 a2)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        const uint32_t uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff) {
            new (&QData()[uiIndex]) T(a1, a2);
        }
        return uiIndex;
    }
};

class TESActorBase;

// How many of one base actor have died.
struct DeadCount {
    DeadCount(TESActorBase* apObject, unsigned short ausCount) : pObject(apObject), usCount(ausCount) {}
    TESActorBase* pObject;
    unsigned short usCount;
};

class TES {
public:
    void AddDeadCount(TESActorBase* apObject, unsigned short ausCount);

    unsigned char unknown0[0xe0];
    BSTArray<DeadCount, BSTArrayHeapAllocator> DeadCountA;   // 0xe0
};

void TES::AddDeadCount(TESActorBase* apObject, unsigned short ausCount)
{
    MemoryContextScope Context(0x57);
    for (DeadCount* pIter = DeadCountA.begin(), *pEnd = DeadCountA.end(); pIter != pEnd; ++pIter) {
        if (pIter->pObject == apObject) {
            pIter->usCount += ausCount;
            return;
        }
    }
    BSTArray<DeadCount, BSTArrayHeapAllocator>& kArray = DeadCountA;
    kArray.Emplace(apObject, ausCount);
}
}   // namespace ns_TES_AddDeadCount

// @f4 0x1400fb360  shared/fileio/TES.cpp:7583
namespace ns_TES_HideLoadingMenu {
// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker
{
    explicit MemoryContextTracker(uint32_t auiContext) : uiSavedContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextTracker() { etMemContextS = uiSavedContext; }

    uint32_t uiSavedContext;
};

namespace InterfaceStrings
{
const BSFixedString& QLoadingMenu();
const BSFixedString& QMainMenu();
const BSFixedString& QFaderMenu();
const BSFixedString& QPauseMenu();
} // namespace InterfaceStrings

// src: PC_PDB_2019 (UI_MESSAGE_TYPE)
enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_HIDE = 3,
    UI_MESSAGE_FORCE_HIDE = 10
};

// src: PC_PDB_2019 (UIMessageQueue)
class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton();
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
    bool HasMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType) const;
};

// src: PC_PDB_2019 (UI)
class UI
{
public:
    static UI* GetSingleton();
    bool GetMenuOpen(const BSFixedString& arMenu);
    void ProcessMessages();
};




extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MenuControls* BSTSingletonSDMBase_pinstanceS_MenuControls;
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

inline UIMessageQueue* UIMessageQueue::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
}

inline UI* UI::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
}


namespace SendUIMessage
{
void ShowFaderMenu(bool abFadeIn, bool abFadeOut, float afFadeDuration, bool abBlackScreen, float afMinDuration, IFadeDoneCallback* apCallback, bool abAutoClose, unsigned int auiID);
} // namespace SendUIMessage

namespace nsPipboyMenu
{
void ResetPipboyState(bool abFull);
} // namespace nsPipboyMenu

namespace JobListManager
{
void SetLoading(bool abLoading);
} // namespace JobListManager

// src: PC_PDB_2019 (BSSystemUtility)
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void Update();
    bool GetUserSignedIn() const;

    char pad00[0xbc];
    bool bLostFocus;
    char pad0BD[0x27];
    bool UserEngaged;
};

// src: PC_PDB_2019 (BSSaveDataSystemUtility)
class BSSaveDataSystemUtility
{
public:
    static BSSaveDataSystemUtility& QInstance();
    bool ValidateUser();
};

template <class Event> class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace LoadingStatusChanged
{
struct Event
{
    bool bLoading;
};

BSTEventSource<Event>& QEventSource();
} // namespace LoadingStatusChanged

class TESWorldSpace;

// src: PC_PDB_2019 (BGSTerrainManager)
class BGSTerrainManager
{
public:
    enum UPDATE_TYPE
    {
        UPDATE_NONE,
        UPDATE_NORMAL,
        UPDATE_FORCE
    };

    bool QPendingLoads() const;
    void FinishAllLoads();
    void Update(const NiPoint3& arPosition, const UPDATE_TYPE& areType, bool abForce);
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESWorldSpace* GetInteriorLODWorldSpace() const;
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    static void SkipVisibleDistantFadeForLoadedCells();

    char pad00[0x48];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 (NiPoint3A)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    char pad00[0xd0];
    NiPoint3A Location;
};

extern TESObjectREFR* pPlayer_2;


// src: PC_PDB_2019 (TES)
class TES
{
public:
    void HideLoadingMenu(BGSLocation* apLoadLocation, bool aSkipAutoFadeUp, float afFadeDuration, bool aForceCloseFader);

    char pad00[0x58];
    TESObjectCELL* pInteriorCell;
    char pad60[0x65];
    bool bRunningCellTests;
    bool bRunningCellTests2;
    char padC7[0x11];
    TESWorldSpace* pWorldSpace;
};

extern TES* tes_2;

extern SettingT<INISettingCollection> sStartingCell;
extern SettingT<INISettingCollection> sStartingWorld;
extern SettingT<INISettingCollection> sStartingCellX;
extern SettingT<INISettingCollection> sStartingCellY;
extern SettingT<INISettingCollection> sStartingConsoleCommand;
extern SettingT<INISettingCollection> fFadeToBlackFadeSeconds;
extern SettingT<INISettingCollection> fMinSecondsForLoadFadeIn;
extern Setting bPauseOnAltTab;

// TES::bFirstLoad.
extern bool bFirstLoad;
extern bool BGSTerrainManager_bLoadScreen;
extern bool MainMenu_bNewGameSelected;
extern bool MainMenu_bLoadFromMainMenu;
extern bool TES_bLoadingMenuOpen;
extern bool BSGraphics_gState_ImmediateTextureLoads;

// src: PC_PDB_2019 0x1400fb360
void TES::HideLoadingMenu(BGSLocation* apLoadLocation, bool aSkipAutoFadeUp, float afFadeDuration, bool aForceCloseFader)
{
    TES* pTES = tes_2;
    if (pTES && pTES->pWorldSpace && (!pTES->pInteriorCell || pTES->pInteriorCell->spExtraList->GetInteriorLODWorldSpace()) && apLoadLocation)
    {
        BGSTerrainManager* pTerrainManager = tes_2->pWorldSpace->GetTerrainManager(false);
        if (pTerrainManager->QPendingLoads())
            pTerrainManager->FinishAllLoads();
        BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_FORCE;
        pTerrainManager->Update(pPlayer_2->Location, eType, false);
    }
    if (tes_2 && !tes_2->bRunningCellTests && !tes_2->bRunningCellTests2)
        TESObjectCELL::SkipVisibleDistantFadeForLoadedCells();

    BGSTerrainManager_bLoadScreen = false;
    MemoryContextTracker kTracker(0x42);
    JobListManager::SetLoading(false);
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QLoadingMenu(), UI_MESSAGE_HIDE);

    if (tes_2)
    {
        if (!tes_2->bRunningCellTests && !tes_2->bRunningCellTests2)
        {
            if (!UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QMainMenu()) && !UIMessageQueue::GetSingleton()->HasMessage(InterfaceStrings::QMainMenu(), UI_MESSAGE_SHOW))
            {
                bool bFullReset = MainMenu_bNewGameSelected;
                if (!bFullReset)
                {
                    if (MainMenu_bLoadFromMainMenu)
                    {
                        MainMenu_bLoadFromMainMenu = false;
                        nsPipboyMenu::ResetPipboyState(false);
                    }
                    else if (bFirstLoad &&
                             ((sStartingCell.uValue.str && *sStartingCell.uValue.str) ||
                              (sStartingWorld.uValue.str && *sStartingWorld.uValue.str && sStartingCellX.uValue.str && *sStartingCellX.uValue.str &&
                               sStartingCellY.uValue.str && *sStartingCellY.uValue.str) ||
                              strlen(sStartingConsoleCommand.uValue.str) > 0))
                    {
                        nsPipboyMenu::ResetPipboyState(false);
                    }
                    if (aForceCloseFader)
                    {
                        UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFaderMenu(), UI_MESSAGE_HIDE);
                    }
                    else if (!aSkipAutoFadeUp)
                    {
                        SendUIMessage::ShowFaderMenu(false, true, afFadeDuration >= 0.0f ? afFadeDuration : fFadeToBlackFadeSeconds.uValue.f, false,
                                                     afFadeDuration >= 0.0f ? afFadeDuration : fMinSecondsForLoadFadeIn.uValue.f, 0, true, 0);
                    }
                }
                else
                {
                    MainMenu_bNewGameSelected = false;
                    nsPipboyMenu::ResetPipboyState(bFullReset);
                }
                bFirstLoad = false;
            }
            else
            {
                BSTSingletonSDMBase_pinstanceS_PipboyDataManager->Clear();
            }
            UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QMainMenu(), UI_MESSAGE_FORCE_HIDE);
        }
        else if (tes_2->bRunningCellTests || tes_2->bRunningCellTests2)
        {
            UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFaderMenu(), UI_MESSAGE_HIDE);
        }
    }

    UI::GetSingleton()->ProcessMessages();
    BSSystemUtility::QInstance().Update();
    BSSystemUtility& rSystemUtility = BSSystemUtility::QInstance();
    bool bLostFocus = rSystemUtility.bLostFocus;
    bool bNoUser = rSystemUtility.UserEngaged && !rSystemUtility.GetUserSignedIn();
    if ((bPauseOnAltTab.uValue.b && bLostFocus) || (bNoUser && !bLostFocus))
    {
        if (!UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QPauseMenu()))
            BSTSingletonSDMBase_pinstanceS_MenuControls->ForcePauseGame();
        if (bNoUser && !bLostFocus)
            BSSaveDataSystemUtility::QInstance().ValidateUser();
    }
    BSTSingletonSDMBase_pinstanceS_MessageMenuManager->ShowMessages();
    TES_bLoadingMenuOpen = false;
    BSGraphics_gState_ImmediateTextureLoads = false;
    LoadingStatusChanged::Event kEvent = {false};
    LoadingStatusChanged::QEventSource().Notify(kEvent);
}
}   // namespace ns_TES_HideLoadingMenu

// @f4 0x1400fc380  shared/fileio/TES.cpp:8176
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TES_SaveGame {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

class TESForm {
public:
    char unknown00[0x14];
    uint32_t formID;
};

class TESObjectCELL : public TESForm {
public:
    char unknown18[0x2c];
    uint8_t cellState;
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell();
};

struct GridCell {
    TESObjectCELL* cell;
};

class GridCellArray {
public:
    GridCell* Get(uint32_t x, uint32_t y) const;

    char unknown00[0x10];
    uint32_t dimension;
};

class TESDataHandler {
public:
    bool IsFormIDCreated(uint32_t formID);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSSaveGameBuffer {
public:
    void SaveVariableSizedValue(uint32_t value);
    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);

    void SaveDataEndian(const void* data, uint32_t size, uint32_t count, uint32_t flags);

    template <class T>
    void SaveData(const T* data, uint32_t count, uint32_t flags) {
        if (count == 1) {
            T value = *data;
            uint32_t newPosition = position + sizeof(T);
            if (newPosition > capacity) {
                ExpandBuffer(newPosition);
            }
            *reinterpret_cast<T*>(buffer + position) = value;
            position = newPosition;
        } else {
            SaveDataEndian(data, sizeof(T), count, flags);
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

    uint64_t unknown00;
    char* buffer;
    uint32_t capacity;
    uint32_t position;
};

struct TESInteriorState {
    char unknown00[0x58];
    TESObjectCELL* interiorCell;
};

extern TESInteriorState* tes_2;


namespace {
// Collects the references of the loaded cells for the save.
struct GatherQueuedRefFunctor {
    BSTArray<TESObjectREFR*> refs;  // src: reasoned
};
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,      // src: reasoned
    Continue = 1,  // src: reasoned
};
}

struct BSTTupleActorCount {
    TESForm* first;
    uint16_t second;
};

class TES {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    char unknown00[0x18];
    GridCellArray* pGridCellA;
    char unknown20[0xb8];
    TESWorldSpace* pWorldSpace;
    BSTArray<BSTTupleActorCount> DeadCount;
};

BSContainer::ForEachResult TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(TESObjectCELL* cell, const GatherQueuedRefFunctor& functor);

// src: PC_PDB_2019 0x1400fc380
void TES::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    const BSTArray<BSTTupleActorCount>* deadCount = &DeadCount;
    uint32_t deadCountSize = deadCount ? DeadCount.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(deadCountSize);
    for (uint32_t i = 0; i < deadCountSize; ++i) {
        const BSTTupleActorCount& entry = (*deadCount)[i];
        apSaveGameBuffer->SaveFormID(entry.first, 0);
        apSaveGameBuffer->SaveData(&entry.second, 1, 0);
    }
    uint32_t igridSize = uGridsToLoad.uValue.u;
    apSaveGameBuffer->SaveData(&igridSize, 1, 0);
    for (uint32_t x = 0; x < igridSize; ++x) {
        for (uint32_t y = 0; y < igridSize; ++y) {
            GridCellArray* grid = pGridCellA;
            TESObjectCELL* cell = grid->Get(x, y)->cell;
            apSaveGameBuffer->SaveFormID((cell && BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(cell->formID)) ? cell->formID : 0, 0);
        }
    }
    GatherQueuedRefFunctor functor;
    if (tes_2->interiorCell) {
        TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(tes_2->interiorCell, functor);
    } else {
        GridCellArray* grid = pGridCellA;
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (uint32_t x = 0; x < grid->dimension && result == BSContainer::Continue; ++x) {
            for (uint32_t y = 0; y < grid->dimension && result == BSContainer::Continue; ++y) {
                TESObjectCELL* cell = grid->Get(x, y)->cell;
                if (cell && cell->cellState == 8) {
                    result = TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(cell, functor);
                }
            }
        }
        if (result == BSContainer::Continue && pWorldSpace) {
            TESObjectCELL* skyCell = pWorldSpace->GetSkyCell();
            if (skyCell && skyCell->cellState == 8) {
                TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(skyCell, functor);
            }
        }
    }
    uint32_t refCount = functor.refs.size;
    apSaveGameBuffer->SaveVariableSizedValue(refCount);
    for (uint32_t i = 0; i < refCount; ++i) {
        apSaveGameBuffer->SaveFormID(reinterpret_cast<TESForm*>(functor.refs[i]), 0);
    }
}
}   // namespace ns_TES_SaveGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400fccb0  shared/fileio/TES.cpp:8334
namespace ns_TES_Revert {
// src: PC_PDB_2019 0x1400fccb0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

class BGSLoadGameBuffer;
class TESActorBase;

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_MISC = 0x57
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: Clear and its parameter); an array of plain
// elements lets go of its block and empties itself, as the game's own copies of Clear do (0x141439fc0)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (members, Revert; the size, 0x138)
class TES
{
public:
    void Revert(BGSLoadGameBuffer*);

private:
    uint8_t unknown000[0x78];
    int iSaveGridX;
    int iSaveGridY;
    uint8_t unknown080[0x60];
    BSTArray<BSTTuple<TESActorBase*, unsigned short>, BSTArrayHeapAllocator> DeadCount;
    uint8_t unknown0f8[0x40];
};

// Forgets the dead actor counts (in the game's miscellaneous memory context) and the saved grid position. The load
// buffer is unnamed in the PDB and unused. The memory context's other arguments do not reach the code: written false,
// __FILE__ and __LINE__.
void TES::Revert(BGSLoadGameBuffer*)
{
    {
        AutoMemContext memContext(MC_GAME_MISC, false, __FILE__, __LINE__);
        DeadCount.Clear(true);
    }
    iSaveGridX = INT_MAX;
    iSaveGridY = INT_MAX;
}
}   // namespace ns_TES_Revert

// @f4 0x1400fd120  shared/fileio/TES.cpp:8578
namespace ns_TES_PreloadAddonNodes {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class QueuedFile : public IOTask {
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abQueueMe);
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
    void QueueMe();
    void DeleteThis() { delete this; }

    uint8_t pad40[0x20];
};


struct BSTSmartPointerGamebryoRefCount {
    template <class T> static void Release(T* apObject) { apObject->DecRefCount(); }
};

template <class T, class RefManager = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class TESModel;

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType() : pUnk00(0) {
                bUnk0 = true;
                bUnk1 = false;
                bUnk2 = true;
                bUnk3 = true;
                bUnk4 = false;
                bUnk5 = true;
            }

            void* pUnk00;
            uint8_t bUnk0 : 1;
            uint8_t bUnk1 : 1;
            uint8_t bUnk2 : 1;
            uint8_t bUnk3 : 1;
            uint8_t bUnk4 : 1;
            uint8_t bUnk5 : 1;
        };
    };
}

namespace TESModelDB {
    class TESQueuedHandles : public QueuedFile {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spQueue)
            spQueue->QueueMe();
    }
    const BSTSmartPointer<T>& operator->();

    BSTSmartPointer<T> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

class TESModel {
public:
    void QueueChildData(QueuedFile* apParent, uint32_t auiFlags) const;
};

class BGSAddonNode {
public:
    uint8_t pad00[0x68];
    TESModel Model;
    uint8_t pad69[0xc2 - 0x69];
    uint8_t ucFlags;
};

class TESDataHandler {
public:
    BGSAddonNode* GetAddonNode(uint32_t auiIndex);

    uint8_t pad00[0xf82];
    uint16_t usAddonNodeCount;
    static TESDataHandler* GetSingleton();
    uint32_t GetAddonNodeCount() const { return usAddonNodeCount; }
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
inline TESDataHandler* TESDataHandler::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_TESDataHandler; }

class TES {
public:
    void PreloadAddonNodes();

    uint8_t pad00[0xf8];
    NiPointer<QueuedFile> spPreloadedAddonNodes;
};

// src: PC_PDB_2019 0x1400fd120
void TES::PreloadAddonNodes()
{
    if (!spPreloadedAddonNodes) {
        MemoryContextScope scope(0x5c);
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(QueuedFile), 0, false);
        spPreloadedAddonNodes = pMemory ? new (pMemory) QueuedFile(IO_TASK_PRIORITY_VERY_LOW, 0, true) : 0;
        uint32_t uiFlags = ModelLoader_uiTextureLoadLevel;
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queued(IO_TASK_PRIORITY_LOW, spPreloadedAddonNodes);
        const uint32_t uiCount = BSTSingletonSDMBase_pinstanceS_TESDataHandler->usAddonNodeCount;
        for (uint32_t i = 0; i < uiCount; ++i) {
            BGSAddonNode* pNode = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetAddonNode(i);
            if (pNode && (pNode->ucFlags & 2)) {
                pNode->Model.QueueChildData(spPreloadedAddonNodes, uiFlags);
                queued->AddRequest(&pNode->Model, BSModelDB::DBTraits::ArgsType());
            }
        }
    }
}
}   // namespace ns_TES_PreloadAddonNodes

// @f4 0x1400fd390  shared/fileio/TES.cpp:8641
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TES_PreloadDefaultModels {
#define BSTARRAY_SPECIAL_MEMBERS

enum IO_TASK_PRIORITY {};
enum MEM_CONTEXT {};

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class QueuedChildren;

class IOTask
{
public:
    virtual ~IOTask();

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        long iCount = _InterlockedDecrement(&iRefCount);
        if (iCount == 0)
            delete this;
    }

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
    unsigned int eState;
    bool bPausable;
};

class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);
    void QueueMe();

    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned int uiState;
};

namespace BSResource
{
    enum ErrorCode {};

    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
            unsigned int uiUnknown08;      // meaning unknown
            PostFlushNotify* pUnknown10;   // meaning unknown
        };
    };

    template <class Traits>
    class EntryDB;
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

    unsigned int uiUnknown78;   // meaning unknown
    unsigned int uiUnknown7C;   // meaning unknown
    bool bUnknown80;            // meaning unknown
};

template <class DB, int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:

        struct SmallAlloc : public BSTSmallArrayHeapAllocator<48>
    {
        SmallAlloc() { *reinterpret_cast<unsigned int*>(ExtendedBuffer) = 0x80000000; }
    };
    struct SmallArray : public SmallAlloc, public BSTArrayBase {};
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
        : BSQueuedResourceCollectionBase(aePriority, apParent, abPausable)
    {
    }
    virtual ~BSQueuedResourceCollection();
    SmallArray kArray;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : lodMult(0), loadGroup(0)
            {
                useLOD = true;
                loadCollision = false;
                loadAnimation = true;
                allowInstancing = true;
                useMaterialSwaps = false;
                keepModelHandle = true;
            }

            unsigned int lodMult;
            unsigned int loadGroup;
            unsigned char useLOD : 1;
            unsigned char loadCollision : 1;
            unsigned char loadAnimation : 1;
            unsigned char allowInstancing : 1;
            unsigned char useMaterialSwaps : 1;
            unsigned char keepModelHandle : 1;
        };
    };

    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>
    {
    public:
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
            : BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>(aePriority, apParent, abPausable)
        {
        }
        BSResource::ErrorCode AddRequest(const char* apName, const DBTraits::ArgsType& arArgs);
    };
}

namespace TESModelDB
{
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    public:
        TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
            : BSModelDB::QueuedHandles(aePriority, apParent, abPausable), iUnknownC8(~0u)
        {
        }
        virtual ~TESQueuedHandles();

        unsigned int iUnknownC8;   // meaning unknown
    };
}

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : ePriority(aePriority), pParent(apParent), bPausable(true)
    {
    }
    T* operator->()
    {
        if (!spHandles)
            spHandles = new T(ePriority, pParent, bPausable);
        return spHandles;
    }
    ~BSAutoQueuedResourceCollection()
    {
        if (spHandles)
            spHandles->QueueMe();
    }
    IO_TASK_PRIORITY ePriority;
    NiPointer<T> spHandles;
    QueuedFile* pParent;
    bool bPausable;
};

class NiTexture : public NiRefObject
{
public:
    virtual ~NiTexture();
};

namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char* apName, NiPointer<NiTexture>& arspTexture, bool abUnknown1, bool abUnknown2,
                                 unsigned int auiUnknown, bool abUnknown3, bool abUnknown4, bool abUnknown5);
}

int FormatTextBuffer(char* apBuffer, uint64_t auiSize, const char* apFormat, ...);

extern const char* sBloodParticleDefault_uValue_str;   // a default model path
extern const char* sSplashParticles_uValue_str;   // a default model path
extern const char* sBloodTextureDefault_uValue_str;   // the blood decal texture path
extern const char* pnamesA_TES[2];   // pnamesA: the default model paths, filled on first use
extern unsigned int S33_TES;     // pnamesA's first-use guard

class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESObjectCELL;
class TESRegion;
class Sky;
class TESWorldSpace;

class TES
{
public:
    void PreloadDefaultModels();

    void* pSinkVtables[2];   // the two event sink bases
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    void* listActiveImageSpaceModifiers[2];   // BSSimpleList<NiPointer<ImageSpaceModifierInstance> >
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    void* DeadCount[3];   // BSTArray<BSTTuple<TESActorBase*, unsigned short>, BSTArrayHeapAllocator>
    NiPointer<QueuedFile> spPreloadedAddonNodes;
    NiPointer<NiTexture> BloodDecalPreload1;
    NiPointer<QueuedFile> spPreloadedForms;
    NiPointer<QueuedFile> spPreloadedDefaultModels;
};

// src: PC_PDB_2019 0x1400fd390
static_assert(sizeof(QueuedFile)==0x60 && sizeof(TESModelDB::TESQueuedHandles)==0xd0,"allocation sizes");
static_assert(offsetof(TES, spPreloadedDefaultModels) == 0x110, "spPreloadedDefaultModels");
static_assert(offsetof(TES, BloodDecalPreload1) == 0x100, "BloodDecalPreload1");
static_assert(offsetof(IOTask, iRefCount) == 0x30, "iRefCount");

static_assert(offsetof(TESModelDB::TESQueuedHandles, iUnknownC8) == 0xc8, "iUnknownC8");
void TES::PreloadDefaultModels()
{
    if (!spPreloadedDefaultModels)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(92), false, 0, 0);
        if (!(S33_TES & 1))
        {
            S33_TES |= 1;
            pnamesA_TES[0] = sBloodParticleDefault_uValue_str;
            pnamesA_TES[1] = sSplashParticles_uValue_str;
        }
        spPreloadedDefaultModels = new QueuedFile(static_cast<IO_TASK_PRIORITY>(5), 0, true);
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queued(static_cast<IO_TASK_PRIORITY>(5),
                                                                            spPreloadedDefaultModels);
        for (unsigned int i = 0; i < 2; ++i)
        {
            BSModelDB::DBTraits::ArgsType args;
            queued->AddRequest(pnamesA_TES[i], args);
        }

        if (*sBloodTextureDefault_uValue_str)
        {
            char texname[260];
            FormatTextBuffer(texname, 260, "%s\\%s\\%s", "Data", "Textures", sBloodTextureDefault_uValue_str);
            BloodDecalPreload1 = 0;
            NiPointer<NiTexture> spTexture;
            if (!BSTextureDB::Demand(texname, spTexture, true, false, 0, false, false, true))
                BloodDecalPreload1 = static_cast<NiTexture*>(spTexture);
        }
    }
}
}   // namespace ns_TES_PreloadDefaultModels
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400fd7b0  shared/fileio/TES.cpp:8615
namespace ns_TES_PreloadForms {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3, IO_TASK_PRIORITY_PRELOAD = 5 };

extern __declspec(thread) uint32_t etMemContextS;  // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }

  uint32_t saved;
};

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  BSTSmartPointer &operator=(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
}  // namespace AnimationSystemUtils

class TBO_InstanceData;

class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class PreloadSource {
public:
  char sourcePad[0x100];
  BGSPreloadable preloadable;  // 0x100
};
extern PreloadSource *pDefaultUnarmedWeapon;

class TES {
public:
  char tesPad[0x108];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spPreloadedForms;  // 0x108
  void PreloadForms();
};

// src: PC_PDB_2019 0x1400fd7b0
void TES::PreloadForms() {
  if (!spPreloadedForms.ptr) {
    ScopedMemoryContext context(0x5c);
    spPreloadedForms = new QueuedFile(IO_TASK_PRIORITY_PRELOAD, 0, true);
    PreloadSource *pSource = pDefaultUnarmedWeapon;
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queued(IO_TASK_PRIORITY_PRELOAD, spPreloadedForms.ptr);
    if (pSource)
      pSource->preloadable.QueueModelsImpl(queued, IO_TASK_PRIORITY_PRELOAD, spPreloadedForms.ptr, 0);
  }
}
}   // namespace ns_TES_PreloadForms

// @f4 0x1400fdf30  shared/fileio/TES.cpp:8842
namespace ns_TES_SetNavMeshInfoMap {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned t):old(etMemContextS){etMemContextS=t;}~Tag(){etMemContextS=old;}};struct NavMeshInfoMap{virtual ~NavMeshInfoMap();};struct TES{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;NavMeshInfoMap* renderer;void TES_SetNavMeshInfoMap(NavMeshInfoMap*);};void TES::TES_SetNavMeshInfoMap(NavMeshInfoMap* apNavMeshInfoMap){if(renderer){ {Tag tag(0x49);delete renderer;}renderer=apNavMeshInfoMap;}else renderer=apNavMeshInfoMap;}
}   // namespace ns_TES_SetNavMeshInfoMap

// @f4 0x1400fdfd0  shared/fileio/TES.cpp:8859
namespace ns_TES_InitSDM {
// The memory context of the current thread.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of a scope under a memory context.
struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~Unknown_ContextScope() { etMemContextS = previousContext; }

    uint32_t previousContext;
};

// src: f4decomp_symbols.json (the InitSDM functions and constructors)
class BSFaceGenModelExtraData {
public:
    static void InitSDM();
};
class BSFaceGenBaseMorphExtraData {
public:
    static void InitSDM();
};
class BGSAddonNodeSoundHandleExtra {
public:
    static void InitSDM();
};
class BSSplatterExtraData {
public:
    static void InitSDM();
};
namespace BGSBtrDB {
    void InitSDM();
}
namespace BGSBtoDB {
    void InitSDM();
}
namespace BGSBttDB {
    void InitSDM();
}
class TESQuest {
public:
    static void InitSDM();
};
class TESIdleManager {
public:
    TESIdleManager();
};

class TES {
public:
    static void InitSDM();
};

// The idle manager singleton and its storage.
extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;
extern TESIdleManager BSTSingletonSDMOpStaticBuffer_TESIdleManager_QBuffer_cBuffer;

// Creates the singletons of the game world under its memory context.
// src: PC_PDB_2019 0x1400fdfd0
void TES::InitSDM()
{
    Unknown_ContextScope context(0x56);
    BSFaceGenAnimationData::InitSDM();
    BSFaceGenModelExtraData::InitSDM();
    BSFaceGenBaseMorphExtraData::InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_TESIdleManager) {
        BSTSingletonSDMBase_pinstanceS_TESIdleManager = new (&BSTSingletonSDMOpStaticBuffer_TESIdleManager_QBuffer_cBuffer) TESIdleManager;
    }
    BGSAddonNodeSoundHandleExtra::InitSDM();
    BSSplatterExtraData::InitSDM();
    BGSBtrDB::InitSDM();
    BGSBtoDB::InitSDM();
    BGSBttDB::InitSDM();
    TESQuest::InitSDM();
}
}   // namespace ns_TES_InitSDM

// @f4 0x1400ff970  shared/fileio/TES.cpp:1787
namespace ns_TES_ReloadGridCells {

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }
    void clear()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};


template <class T, class Allocator, class U> bool RemoveFirstEqualFast(BSTArray<T, Allocator>& arArray, const U& arValue);

// src: PC_PDB_2019 (NiUpdateData)
struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), pVisibleSet(0), uiFlags(0) {}

    float fTime;
    NiCamera* pCamera;
    void* pVisibleSet;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (NiAVObject)
class NiAVObject
{
public:
    // NiAVObject::Update.
    void NiAVObject_Update(NiUpdateData& arData);

    char pad00[0xa0];
    NiPoint3 kWorldTranslate;
};

// src: PC_PDB_2019 (GridCellArray)
class GridCellArray
{
public:
    virtual ~GridCellArray();
    virtual void DetachAll();
    virtual void KillAll();
    virtual bool SetCenter(int aiX, int aiY);

    void EnableQueuedCellAttachDetach(bool abEnable);
};


// src: PC_PDB_2019 (BGSTerrainManager)
class BGSTerrainManager
{
public:
    enum UPDATE_TYPE
    {
        UPDATE_NONE,
        UPDATE_NORMAL,
        UPDATE_FORCE
    };

    void UnloadAll(bool abImmediate, bool abKeepRoot);
    void Update(const NiPoint3& arPosition, const UPDATE_TYPE& areType, bool abForce);
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
    void FreeLoadedWorldData();
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    // TESDataHandler::UnloadCell.
    void UnloadCell(TESObjectCELL* apCell);
    void CloseAllTES(bool abForce);
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    void ProcessInitPackageLocationsQueue();
    void ProcessInitAnimPositionQueue();
    void ProcessSyncPositionQueue();
};

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 4
};

// src: PC_PDB_2019 (IOManager)
class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

namespace BSTextureDB
{
void PurgeUnusedTextures(bool abForce);
} // namespace BSTextureDB

// src: PC_PDB_2019 (MODEL_COUNT_TYPE)
enum MODEL_COUNT_TYPE
{
    MODEL_COUNT_FULL,
    MODEL_COUNT_GRID
};

// The camera whose root node marks where terrain loads.
struct PlayerCameraRoot
{
    char pad000[0x140];
    NiAVObject* pCameraRoot;
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    void ReloadGridCells(bool abFullreload);
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);
    // TES::SetWorldSpace.
    void SetWorldSpace(TESWorldSpace* apWorldSpace, bool abInitPositionVars);

protected:
    void GridArrayLoad();

public:
    char pad00[0x18];
    GridCellArray* pGridCellA;
    char pad20[0x8];
    NiAVObject* pLODLandRoot;
    char pad30[0x18];
    int iCurrentGridX;
    int iCurrentGridY;
    char pad50[0x8];
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    char pad70[0x5a];
    bool bAllowUnusedPurge;
    char padCB[0xd];
    TESWorldSpace* pWorldSpace;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern IOManager* pIOManager_2;
extern PlayerCameraRoot* Main_spWorldRoot;
// The grid size setting.
extern Setting iExteriorBufferSize;
// TES::bReloading.
extern bool bReloading;
// The preloaded exterior cells.
extern BSTArray<TESObjectCELL*, BSTArrayHeapAllocator> PreloadedExtCellA;

// Marks the grid as reloading and holds back queued cell attaches for its lifetime.
struct GridReloadGuard
{
    explicit GridReloadGuard(GridCellArray* apGrid) : pGrid(apGrid)
    {
        bReloading = true;
        pGrid->EnableQueuedCellAttachDetach(false);
    }
    ~GridReloadGuard()
    {
        bReloading = false;
        pGrid->EnableQueuedCellAttachDetach(true);
    }

    GridCellArray* pGrid;
};

// src: PC_PDB_2019 0x1400ff970
void TES::ReloadGridCells(bool abFullreload)
{
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && !pInteriorCell && !bReloading)
    {
        GridReloadGuard kGuard(pGridCellA);
        if (abFullreload && pWorldSpace)
        {
            pGridCellA->DetachAll();
            pWorldSpace->GetTerrainManager(false)->UnloadAll(true, false);
            BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_FORCE;
            pWorldSpace->GetTerrainManager(false)->Update(Main_spWorldRoot->pCameraRoot->kWorldTranslate, eType, false);
            pGridCellA->SetCenter(iCurrentGridX, iCurrentGridY);
            TESWorldSpace* pOldWorldSpace = pWorldSpace;
            for (unsigned int i = 0; i < iExteriorBufferSize.uValue.u; ++i)
            {
                if (pExteriorBuffer[i] && !pExteriorBuffer[i]->IsRefListLocked())
                {
                    BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(pExteriorBuffer[i]);
                    RemoveFirstEqualFast(PreloadedExtCellA, pExteriorBuffer[i]);
                    pExteriorBuffer[i] = 0;
                }
            }
            for (BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>::iterator it = PreloadedExtCellA.begin(), itEnd = PreloadedExtCellA.end(); it != itEnd; ++it)
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(*it);
            PreloadedExtCellA.clear();
            int iLoaded = 0;
            for (__int64 i = 0; i < iExteriorBufferSize.uValue.i; ++i)
            {
                if (pExteriorBuffer[i])
                    ++iLoaded;
            }
            if (!iLoaded && pWorldSpace)
            {
                pWorldSpace->FreeLoadedWorldData();
                pWorldSpace = 0;
            }
            SetWorldSpace(pOldWorldSpace, true);
            if (bAllowUnusedPurge)
                BSTextureDB::PurgeUnusedTextures(false);
            InitModelsToLoad(MODEL_COUNT_FULL);
            GridArrayLoad();
            pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_CRITICAL);
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessInitPackageLocationsQueue();
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessInitAnimPositionQueue();
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessSyncPositionQueue();
            pIOManager_2->LoadQueuedPriority(IO_TASK_PRIORITY_CRITICAL);
        }
        else
        {
            pGridCellA->SetCenter(iCurrentGridX, iCurrentGridY);
            InitModelsToLoad(MODEL_COUNT_GRID);
            GridArrayLoad();
        }
        NiUpdateData UpdateData;
        pLODLandRoot->NiAVObject_Update(UpdateData);
        if (bAllowUnusedPurge)
            BSTextureDB::PurgeUnusedTextures(false);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->CloseAllTES(false);
    }
}
}   // namespace ns_TES_ReloadGridCells

// @f4 0x1400ffca0  shared/fileio/TES.cpp:2988
namespace ns_TES_GridArrayLoad {
class TESObjectCELL {
public:
    char formAndComponents[64];
    unsigned short cellFlags, gameFlags;
    unsigned char cellState;
};
class TESWorldSpace {
public:
    char formHeader[20];
    unsigned formID;
};
class BGSSaveLoadGame {
public:
    char loadState[0x360];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class NiUpdateData {
public:
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    NiCamera* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
};
class NiAVObject {};
class NiNode : public NiAVObject {
public:
    char objectAndChildren[0x134];
    unsigned short childCount;
};
class TES {
public:
    void* eventSinks[2];
    void *pGridDistantA, *pGridCellA, *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot, *pObjLight, *pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL *pInteriorCell, **pInteriorBuffer, **pExteriorBuffer;
    unsigned iTempInteriorBufferSize, iTempExteriorBufferSize;
    int iSaveGridX, iSaveGridY;
    char loadingState[88];
    TESWorldSpace* pWorldSpace;
protected:
    void GridArrayLoad();
};

extern bool TES_bLoadingMenuOpen, bCommitTexturesOnMenuLoad_uValue_str, BSGraphics_gState_CommitTexturesOnCreation, bUseMenuLoadCellPreload_uValue_str;
extern unsigned uGridsToLoad_uValue_str, iExteriorBufferSize_uValue_str;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TES* tes_2;
extern BGSSaveLoadGame* pSaveLoadGame;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TESObjectCELL** PreloadedExtCellA;
extern BSTArrayBase PreloadedExtCellA_iSize;
extern __declspec(thread) unsigned etMemContextS, BGSSaveLoadGame_iThreadSpecificFlags;
extern void BGSCombinedCellGeometryDB_PreloadGrid(unsigned, int, int, TESWorldSpace*, int);
extern void TES_LoadGridCell_int(TES*, int, int, int, int);
extern TESObjectCELL* TESDataHandler_GetCellFromCellCoord(TESDataHandler*, int, int, TESWorldSpace*, bool);
extern bool TES_IsInteriorBuffered(TES*, TESObjectCELL*);
extern void TES_AddToInteriorBuffer(TES*, TESObjectCELL*);
extern void TES_AddToExteriorBuffer(TES*, TESObjectCELL*);
extern void BGSSaveLoadGame_InitForms(BGSSaveLoadGame*, bool);
extern void ProcessLists_ProcessInitPackageLocationsQueue(ProcessLists*);
extern void TESObjectCELL_AttachModels(TESObjectCELL*, bool);
extern void TESObjectCELL_AttachCombinedObjectArt(TESObjectCELL*);
extern NiNode* TESObjectCELL_Load3D(TESObjectCELL*);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern void TESWorldSpace_AttachMultiBoundNodes(TESWorldSpace*);

static inline int FindCell(TESObjectCELL* cell)
{
    unsigned count = PreloadedExtCellA_iSize.size;
    int index = -1;
    unsigned i = 0;
    for (; i < count && index == -1; ++i)
        if (PreloadedExtCellA[i] == cell) index = i;
    return index;
}

static inline bool IsExteriorBuffered(TESObjectCELL* cell)
{
    bool found = false;
    for (unsigned i = 0; i < iExteriorBufferSize_uValue_str && !found; ++i)
        found = tes_2->pExteriorBuffer[i] == cell;
    if (!found) {
        found = FindCell(cell) != -1;
    }
    return found;
}

class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned previous;
};

// src: PC_PDB_2019 0x1400ffca0
void TES::GridArrayLoad()
{
    ScopedMemoryContext context(0x67);
    bool previousSetting = BSGraphics_gState_CommitTexturesOnCreation;
    BSGraphics_gState_CommitTexturesOnCreation = TES_bLoadingMenuOpen ? bCommitTexturesOnMenuLoad_uValue_str : previousSetting;
    short startX = short(iCurrentGridX - (uGridsToLoad_uValue_str >> 1));
    short startY = short(iCurrentGridY - (uGridsToLoad_uValue_str >> 1));
    bool combined = false;
    if (TES_bLoadingMenuOpen) combined = true;
    pSaveLoadGame->flags |= 0x10;
    if (TES_bLoadingMenuOpen && bUseMenuLoadCellPreload_uValue_str)
        BGSCombinedCellGeometryDB_PreloadGrid(pWorldSpace->formID, startX, startY, pWorldSpace, 0);
    short gridSize = short(uGridsToLoad_uValue_str);
    for (short x = 0; x < gridSize; ++x) {
        for (short y = 0; y < gridSize; ++y) {
            TES_LoadGridCell_int(this, x, y, startX + x, startY + y);
            TESObjectCELL* cell = TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, startX + x, startY + y, pWorldSpace, false);
            if (cell) {
                bool interior = (cell->cellFlags & 1) != 0;
                if (interior ? TES_IsInteriorBuffered(tes_2, cell) : IsExteriorBuffered(cell)) {
                    if (interior) TES_AddToInteriorBuffer(this, cell);
                    else TES_AddToExteriorBuffer(this, cell);
                }
            }
        }
    }
    pSaveLoadGame->flags &= ~0x10u;
    if (!pSaveLoadGame->HasFlag(1)) {
        bool allowChanges = !(BGSSaveLoadGame_iThreadSpecificFlags & 1);
        BGSSaveLoadGame_iThreadSpecificFlags |= 1;
        bool initializing = ((BGSSaveLoadGame_iThreadSpecificFlags >> 3) & 1) != 0;
        BGSSaveLoadGame_iThreadSpecificFlags |= 8;
        BGSSaveLoadGame_InitForms(pSaveLoadGame, false);
        if (initializing) BGSSaveLoadGame_iThreadSpecificFlags |= 8;
        else BGSSaveLoadGame_iThreadSpecificFlags &= ~8u;
        if (!allowChanges) BGSSaveLoadGame_iThreadSpecificFlags |= 1;
        else BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    }
    ProcessLists_ProcessInitPackageLocationsQueue(BSTSingletonSDMBase_pinstanceS_ProcessLists);
    gridSize = short(uGridsToLoad_uValue_str);
    for (short x = 0; x < gridSize; ++x) {
        for (short y = 0; y < gridSize; ++y) {
            if (pWorldSpace) {
                TESObjectCELL* cell = TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, startX + x, startY + y, pWorldSpace, false);
                if (cell) {
                    if (cell->cellState == 7) {
                        TESObjectCELL_AttachModels(cell, !combined);
                        TESObjectCELL_AttachCombinedObjectArt(cell);
                        NiNode* root = TESObjectCELL_Load3D(cell);
                        if (!root->childCount) {
                            NiUpdateData UpdateData;
                            NiAVObject_Update(root, UpdateData);
                        }
                    }
                    if (cell->cellFlags & 1) TES_AddToInteriorBuffer(this, cell);
                    else TES_AddToExteriorBuffer(this, cell);
                }
            }
        }
    }
    if (pWorldSpace) TESWorldSpace_AttachMultiBoundNodes(pWorldSpace);
    BSGraphics_gState_CommitTexturesOnCreation = TES_bLoadingMenuOpen ? previousSetting : BSGraphics_gState_CommitTexturesOnCreation;

}
}   // namespace ns_TES_GridArrayLoad

// @f4 0x140101000  shared/fileio/TES.cpp:1086
namespace ns_SetCullCellMarkers {
struct NiAVObject;

// One element of a cell's reference array: an intrusive object pointer.
struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

// The data pointer and element count of the reference array, using the shared array base types.
struct CellReferenceArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Subset of TESObjectCELL used by this function.  // src: PDB 1.10.155
struct TESObjectCELL {
    char padding0[112];
    CellReferenceArray ReferencesA;
    char padding1[192 - 112 - sizeof(CellReferenceArray)];
    BSSpinLock kSpinLock;
};
static_assert(offsetof(TESObjectCELL, kSpinLock) == 192, "TESObjectCELL kSpinLock offset");

// The child list of a 3D node.  // src: PDB 1.10.155
struct NiNode {
    char padding0[0x128];
    NiAVObject** m_kChildren;
    char padding1[2];
    uint16_t m_usSize;
};

// The virtual table of an NiAVObject: SetAppCulled occupies slot 45.  // src: PDB 1.10.155
struct NiAVObjectVTable {
    void* reserved[45];
    void (*SetAppCulled)(NiAVObject*, bool);
};

struct NiAVObject {
    NiAVObjectVTable* vtable;
};

// Visitor used while walking the cell's references.  // src: PDB 1.10.155
struct SetCullMarkersFunctor {
    bool bCull;
};

NiNode* TESObjectCELL_Get3D(TESObjectCELL* cell);                            // TESObjectCELL::Get3D
void TESObjectCELL_CullNonMarkerNodeMarkers(TESObjectCELL* cell, bool cull);                    // TESObjectCELL::CullNonMarkerNodeMarkers
uint32_t SetCullMarkersFunctor_operator_call(SetCullMarkersFunctor* func, NiPointerTESObjectREFR* ref); // SetCullMarkersFunctor::operator()

namespace {

void SetCullCellMarkers(TESObjectCELL* arCell, bool abCull) // src: PC_PDB_2019 0x140101000
{
    NiNode* node = TESObjectCELL_Get3D(arCell);
    int index;
    uint32_t status = 1;
    if (node != nullptr && 1 < node->m_usSize)
    {
        NiAVObject* object = node->m_kChildren[1];
        if (object != nullptr)
            object->vtable->SetAppCulled(object, abCull);
    }
    TESObjectCELL_CullNonMarkerNodeMarkers(arCell, abCull);

    SetCullMarkersFunctor func;
    func.bCull = abCull;

    BSAutoLock<BSSpinLock> lock(arCell->kSpinLock);

    index = static_cast<int>(arCell->ReferencesA.base.size) - 1;
    if (index >= 0)
    {
        do
        {
            if (status != 1)
                break;
            NiPointerTESObjectREFR* refs = reinterpret_cast<NiPointerTESObjectREFR*>(arCell->ReferencesA.allocator.data);
            status = SetCullMarkersFunctor_operator_call(&func, &refs[static_cast<uint32_t>(index)]);
        } while (--index >= 0);
    }
}

} // namespace
}   // namespace ns_SetCullCellMarkers

// @f4 0x1401020f0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_TESActorBase {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

class TESActorBase;

// src: PC_PDB_2019 (BSTTuple: a pair)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<TESActorBase*, unsigned short> ActorBaseCount;

// The lambda in TES.cpp that finds and removes the entry of one actor base.
class lambda_d9d19665ba17dbab31edb7d264b681f2
{
public:
    BSContainer::ForEachResult operator()(const ActorBaseCount& arEntry, bool& rbRemove) const
    {
        const bool bFound = arEntry.first == pActorBase;
        rbRemove = bFound;
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    TESActorBase* pActorBase;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1401020f0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ActorBaseCount>::ConditionalRemove<lambda_d9d19665ba17dbab31edb7d264b681f2>(
    const lambda_d9d19665ba17dbab31edb7d264b681f2& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_TESActorBase

// @f4 0x140103da0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_CollectReferences {
// TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_CollectReferences: under the owner's spin lock, hands the owner's items to TES_FilterRefsByRadius_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences with the visitor, last item
// first, stopping when it returns anything but 1 (continue); returns the last result. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock) and BSTArray header; the owner and visitor are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Visitor;

uint32_t TES_FilterRefsByRadius_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences(Visitor& visitor, void* item);

struct TESObjectCELL
{
    uint32_t TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_CollectReferences(Visitor& visitor);

    uint8_t unknown000[0x70];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unknown084[0x3c];
    BSSpinLock lock;
};

uint32_t TESObjectCELL::TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_CollectReferences(Visitor& aFunc)
{
    AutoLock guard(lock);
    uint32_t result = 1;
    for (int32_t i = base.size - 1; i >= 0 && result == 1; --i)
    {
        void* item = static_cast<void**>(allocator.data)[i];
        result = TES_FilterRefsByRadius_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_CollectReferences

// @f4 0x140103e40  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_FindClosestReference {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int TES_FilterRefsByRadius_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESObjectCELL {
    char field_00[0x70];
    ItemArray ReferencesA;
    char field_88[0x38];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL::ForEachReference(void* aFunc)
{
    SpinLockGuard guard(&lock);
    int result = 1;
    for (int64_t index = static_cast<int>(ReferencesA.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(ReferencesA.allocator.data)[index];
        result = TES_FilterRefsByRadius_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_FindClosestReference

// @f4 0x140103f80  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int TES_FilterRefsByRadius_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESObjectCELL {
    char field_00[0x70];
    ItemArray ReferencesA;
    char field_88[0x38];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL::ForEachReference(void* aFunc)
{
    SpinLockGuard guard(&lock);
    int result = 1;
    for (int64_t index = static_cast<int>(ReferencesA.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(ReferencesA.allocator.data)[index];
        result = TES_FilterRefsByRadius_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference

// @f4 0x140104020  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_CollectReferences {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int TES_FilterRefsByRadius_operator_call_FilterReferencesOfBaseObject_CollectReferences(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESObjectCELL {
    char field_00[0x70];
    ItemArray ReferencesA;
    char field_88[0x38];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL::ForEachReference(void* aFunc)
{
    SpinLockGuard guard(&lock);
    int result = 1;
    for (int64_t index = static_cast<int>(ReferencesA.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(ReferencesA.allocator.data)[index];
        result = TES_FilterRefsByRadius_operator_call_FilterReferencesOfBaseObject_CollectReferences(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_CollectReferences

// @f4 0x140104160  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_GatherQueuedRefFunctor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// A BSTArray<TESObjectREFR*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(TESObjectREFR* apRef)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESObjectREFR*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            TESObjectREFR** slot = static_cast<TESObjectREFR**>(data) + index;
            if (slot) {
                *slot = apRef;
            }
        }
    }
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// Collects the references whose model is queued.  src: PC_PDB_2019 (anonymous namespace)::GatherQueuedRefFunctor
struct GatherQueuedRefFunctor {
    Unknown_Result operator()(TESObjectREFR* apRef)
    {
        if (apRef->eModelState == 1) {
            kRefs.Add(apRef);
        }
        return kContinue;
    }

    Unknown_Array kRefs;
};

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0)
class TESFileArray;
class ExtraDataList;
class INTERIOR_DATA;
class TESObjectLAND;
class NavMeshArray;
class TESObjectCELL {
public:
    // Visits every reference of the cell, last first.  src: PC_PDB_2019 0x140104160 (TESObjectCELL::ForEachReference)
    Unknown_Result ForEachReference(GatherQueuedRefFunctor& aFunc);

    void* vtable;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    void* unk20;
    void* strFullName_StringData_pData;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* WaterSet_pTerminator;
    void* unkb0;
    void* WaterSet_pTable;
    BSSpinLock kSpinLock;
};

Unknown_Result TESObjectCELL::ForEachReference(GatherQueuedRefFunctor& aFunc)
{
    BSAutoLock<BSSpinLock> kLock(kSpinLock);
    Unknown_Result eResult = kContinue;
    for (int32_t i = ReferencesA.size - 1; i >= 0 && eResult == kContinue; --i) {
        eResult = aFunc(static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i]);
    }
    return eResult;
}
}   // namespace ns_TESObjectCELL_ForEachReference_GatherQueuedRefFunctor

// @f4 0x140104310  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_SetCullMarkersMultiBoundFunctor {
class Actor {
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void SetFlag(bool a_flag);   // +0x168
};

class TESBoundObject;
class TESObjectREFR {
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk_8B();
    virtual Actor* AsActor();   // +0x460

    uint8_t unk08[0xe0 - 8];
    TESBoundObject* baseObject;                       // +0xe0
};

template <class T>
class NiPointer {
public:
    T* object;
};

struct SetCullMarkersMultiBoundFunctor {
    void* pBoundMarker;
    bool bCull;
};

struct TESObjectCELL {
    uint32_t ForEachReference(const SetCullMarkersMultiBoundFunctor& a_functor);

    uint8_t unk00[0x70];
    NiPointer<TESObjectREFR>* refs;   // +0x70
    uint64_t capacity;                // +0x78
    uint32_t count;                   // +0x80
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;                  // +0xc0
};

// TESObjectCELL::ForEachReference<(anonymous namespace)::SetCullMarkersMultiBoundFunctor> in the 2019 build's
// symbols (the functor's type has internal linkage, so this keeps its placeholder name). For every reference whose
// base is the functor's multibound (last first, under the cell lock): sets its cull-marker flag.
uint32_t TESObjectCELL::ForEachReference(const SetCullMarkersMultiBoundFunctor& aFunc)
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (int64_t i = static_cast<int32_t>(count - 1); i >= 0; --i) {
        NiPointer<TESObjectREFR>& ref = refs[i];
        if (ref.object && ref.object->AsActor() && ref.object->baseObject == aFunc.pBoundMarker) {
            ref.object->AsActor()->SetFlag(aFunc.bCull);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_SetCullMarkersMultiBoundFunctor

// @f4 0x1401043f0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_563a471e {

template <class T>
class NiPointer {
public:
    T* object;
};

namespace TESObjectREFR_Events {
    void SendInitScript(const NiPointer<TESObjectREFR>& a_ref);
}

struct TESObjectCELL {
    uint8_t unk00[0x70];
    NiPointer<TESObjectREFR>* ReferencesA_pBuffer;   // +0x70
    uint64_t capacity;                // +0x78
    uint32_t ReferencesA_iSize;                   // +0x80
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;                  // +0xc0
    uint32_t ForEachReference();
};

// TESObjectCELL::ForEachReference<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give it
// here). Sends the init-script event to every reference in the cell, last first, under the cell's lock.
uint32_t TESObjectCELL::ForEachReference()
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (int64_t i = static_cast<int32_t>(ReferencesA_iSize - 1); i >= 0; --i) {
        if (ReferencesA_pBuffer[i].object) {
            TESObjectREFR_Events::SendInitScript(ReferencesA_pBuffer[i]);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_563a471e

// @f4 0x1401076a0  shared/fileio/TES.cpp:10561
namespace ns_FilterReferencesOfBaseObject_CollectReferences_operator_call {


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}


// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, data.pObjectReference at 0xe0)
class TESFileArray;
class TESObjectREFR {
public:
    void* vtable;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* pSinksA_pBuffer;
    void* unk70;
    void* unk78;
    void* pPendingRegistersA_pBuffer;
    void* unk88;
    void* unk90;
    void* pPendingUnregistersA_pBuffer;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESForm* pObjectReference;
};

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown_RefPtr {
public:
    Unknown_RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    Unknown_RefPtr(const Unknown_RefPtr& arPointer) : m_pObject(arPointer.m_pObject)
    {
        TESObjectREFR* pObject = arPointer.m_pObject;
        if (pObject) {
            pObject->kRefObject.IncRefCount();
        }
        m_pObject = pObject;
    }
    ~Unknown_RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    TESObjectREFR* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

    TESObjectREFR* m_pObject;
};

// A BSScrapArray<NiPointer<TESObjectREFR> >.
class Unknown_RefArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_RefPtr& arItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown_RefPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_RefPtr*>(pBuffer) + index) Unknown_RefPtr(arItem);
        }
    }
};

// Collects every reference it is given.  src: PC_PDB_2019 (anonymous namespace)::CollectReferences
struct Unknown_Collect {
    BSContainer::ForEachResult operator()(const Unknown_RefPtr& aspRef) const
    {
        rReferences.Add(aspRef);
        return BSContainer::kContinue;
    }

    Unknown_RefArray& rReferences;
};

// Passes on the references whose base object is the one it looks for.
// src: PC_PDB_2019 (anonymous namespace)::FilterReferencesOfBaseObject<CollectReferences>
struct Unknown_Filter {
    // operator()  src: PC_PDB_2019 0x1401076a0
    BSContainer::ForEachResult FilterReferencesOfBaseObject_CollectReferences_operator_call(TESObjectREFR* apRef) const;

    const TESForm* pBaseObject;
    const Unknown_Collect& rFunctor;
};

BSContainer::ForEachResult Unknown_Filter::FilterReferencesOfBaseObject_CollectReferences_operator_call(TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Unknown_RefPtr spRef(apRef);
    if (spRef && spRef->pObjectReference == pBaseObject) {
        result = rFunctor(spRef);
    }
    return result;
}
}   // namespace ns_FilterReferencesOfBaseObject_CollectReferences_operator_call

// @f4 0x140109740  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_BSShaderData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(void* queue);
extern void BSResource_Streamer_ScheduleRequest_BSShaderData(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x4000];
    uint8_t padTable[0x80000];
    uint8_t kQueue[0x60400];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140109740
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_BSShaderData(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3fff);
                uint32_t slot = 0x4000;
                uint32_t probes = 0x4000;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3fff;
                    --probes;
                } while (slot == 0x4000);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_BSShaderData

// @f4 0x14010a0a0  bsmain/Setting.h:1137
namespace ns_SettingT_INIPrefSettingCollection_InitCollection {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// Collection of settings read from a file.
template <class T>
class SettingCollection
{
public:
    SettingCollection() :
        handle(0)
    {
        fileName[0] = 0;
    }
    virtual ~SettingCollection();

    char fileName[0x104];  // 008
    void* handle;          // 110
};

// Singly linked list node holding a setting.
template <class T>
struct SettingListNode
{
    T* item;                    // 00
    SettingListNode<T>* next;   // 08
};

// Setting collection that keeps its settings in a linked list.
template <class T>
class SettingCollectionList : public SettingCollection<T>
{
public:
    SettingCollectionList()
    {
        settings.item = 0;
        settings.next = 0;
    }
    virtual ~SettingCollectionList();

    SettingListNode<T> settings;  // 118
};

// Collection of INI preference settings.
class INIPrefSettingCollection : public SettingCollectionList<Setting>
{
public:
    INIPrefSettingCollection() {}
    virtual ~INIPrefSettingCollection();

    static void* operator new(size_t size)
    {
        return GetMemoryManager().Allocate(size, 0, false);
    }
    static void operator delete(void* memory);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;

// Creates the INI preference setting collection singleton if it does not exist yet.
void SettingT_INIPrefSettingCollection_InitCollection()
{
    if (!SettingT_INIPrefSettingCollection_pCollection) {
        SettingT_INIPrefSettingCollection_pCollection = new INIPrefSettingCollection();
    }
}
}   // namespace ns_SettingT_INIPrefSettingCollection_InitCollection

// @f4 0x14010a8d0  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource


namespace BSMaterialDB {
struct DBTraits {
    typedef BSShaderData* DataType;
    struct ArgsType {
        bool IsEffectMaterial;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BSMaterialDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[131232];
    EntryBucketQueue<EntryType, 32> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x14010a8d0
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BSMaterialDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB

// @f4 0x14010c740  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_BSShaderData {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x20200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x20000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x20200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x14010c740
template <>
void BSResource::Streamer<BSResource::TargetHandle, 8192>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 8192>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 8192>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_BSShaderData

// @f4 0x1429a7ea0  shared/fileio/TES.cpp:277
namespace ns_init_bAddBipedWhenKeyframed {
// src: PC_PDB_2019 0x1429a7ea0: bAddBipedWhenKeyframed. One definition, two functions: its dynamic initializer 0x1429a7ea0 and its atexit
// destructor 0x142b55770.
SettingT<INISettingCollection> bAddBipedWhenKeyframed("bAddBipedWhenKeyframed:HAVOK", false);
}   // namespace ns_init_bAddBipedWhenKeyframed

// @f4 0x1429a7f00  shared/fileio/TES.cpp:358
namespace ns_init_bAllowClearOldestBufferedExterior {
// src: PC_PDB_2019 0x1429a7f00: bAllowClearOldestBufferedExterior. One definition, two functions: its dynamic initializer 0x1429a7f00 and its atexit
// destructor 0x142b557b0.
SettingT<INISettingCollection> bAllowClearOldestBufferedExterior("bAllowClearOldestBufferedExterior:General", true);
}   // namespace ns_init_bAllowClearOldestBufferedExterior

// @f4 0x1429a7f60  shared/fileio/TES.cpp:295
namespace ns_init_bCheckPurgedTextureList {
// src: PC_PDB_2019 0x1429a7f60: bCheckPurgedTextureList. One definition, two functions: its dynamic initializer 0x1429a7f60 and its atexit
// destructor 0x142b557f0.
SettingT<INISettingCollection> bCheckPurgedTextureList("bCheckPurgedTextureList:General", false);
}   // namespace ns_init_bCheckPurgedTextureList

// @f4 0x1429a7fc0  shared/fileio/TES.cpp:354
namespace ns_init_bCommitTexturesOnMenuLoad {
// src: PC_PDB_2019 0x1429a7fc0: bCommitTexturesOnMenuLoad. One definition, two functions: its dynamic initializer 0x1429a7fc0 and its atexit
// destructor 0x142b55830.
SettingT<INISettingCollection> bCommitTexturesOnMenuLoad("bCommitTexturesOnMenuLoad:General", false);
}   // namespace ns_init_bCommitTexturesOnMenuLoad

// @f4 0x1429a8020  shared/fileio/TES.cpp:270
namespace ns_init_bMinimizeCachedExteriors {
// src: PC_PDB_2019 0x1429a8020: bMinimizeCachedExteriors. One definition, two functions: its dynamic initializer 0x1429a8020 and its atexit
// destructor 0x142b55870.
SettingT<INISettingCollection> bMinimizeCachedExteriors("bMinimizeCachedExteriors:General", false);
}   // namespace ns_init_bMinimizeCachedExteriors

// @f4 0x1429a8080  shared/fileio/TES.cpp:359
namespace ns_init_bOnlyQueueCellsWhenRefsLoaded {
// src: PC_PDB_2019 0x1429a8080: bOnlyQueueCellsWhenRefsLoaded. One definition, two functions: its dynamic initializer 0x1429a8080 and its atexit
// destructor 0x142b558b0.
SettingT<INISettingCollection> bOnlyQueueCellsWhenRefsLoaded("bOnlyQueueCellsWhenRefsLoaded:General", false);
}   // namespace ns_init_bOnlyQueueCellsWhenRefsLoaded

// @f4 0x1429a80e0  shared/fileio/TES.cpp:248
namespace ns_init_bPreemptivelyUnloadCells {
// src: PC_PDB_2019 0x1429a80e0: bPreemptivelyUnloadCells. One definition, two functions: its dynamic initializer 0x1429a80e0 and its atexit
// destructor 0x142b558f0.
SettingT<INISettingCollection> bPreemptivelyUnloadCells("bPreemptivelyUnloadCells:General", false);
}   // namespace ns_init_bPreemptivelyUnloadCells

// @f4 0x1429a8140  shared/fileio/TES.cpp:296
// src: PC_PDB_2019 0x1429a8140: bQueueWarnings. One definition, two functions: its dynamic initializer 0x1429a8140 and its atexit
// destructor 0x142b55930.
SettingT<INISettingCollection> bQueueWarnings("bQueueWarnings:General", false);

// @f4 0x1429a81a0  shared/fileio/TES.cpp:271
namespace ns_init_bShowLoadingAreaMessage {
// src: PC_PDB_2019 0x1429a81a0: bShowLoadingAreaMessage. One definition, two functions: its dynamic initializer 0x1429a81a0 and its atexit
// destructor 0x142b55970.
SettingT<INISettingCollection> bShowLoadingAreaMessage("bShowLoadingAreaMessage:General", false);
}   // namespace ns_init_bShowLoadingAreaMessage

// @f4 0x1429a8200  shared/fileio/TES.cpp:328
namespace ns_init_bTrackFileLoading {
// src: PC_PDB_2019 0x1429a8200: bTrackFileLoading. One definition, two functions: its dynamic initializer 0x1429a8200 and its atexit
// destructor 0x142b559b0.
SettingT<INISettingCollection> bTrackFileLoading("bTrackFileLoading:Archive", false);
}   // namespace ns_init_bTrackFileLoading

// @f4 0x1429a8260  shared/fileio/TES.cpp:355
namespace ns_init_bUseMenuLoadCellPreload {
// src: PC_PDB_2019 0x1429a8260: bUseMenuLoadCellPreload. One definition, two functions: its dynamic initializer 0x1429a8260 and its atexit
// destructor 0x142b559f0.
SettingT<INISettingCollection> bUseMenuLoadCellPreload("bUseMenuLoadCellPreload:General", true);
}   // namespace ns_init_bUseMenuLoadCellPreload

// @f4 0x1429a82c0  shared/fileio/TES.cpp:353
namespace ns_init_bUseMenuLoadThreadPrefs {
// src: PC_PDB_2019 0x1429a82c0: bUseMenuLoadThreadPrefs. One definition, two functions: its dynamic initializer 0x1429a82c0 and its atexit
// destructor 0x142b55a30.
SettingT<INISettingCollection> bUseMenuLoadThreadPrefs("bUseMenuLoadThreadPrefs:General", true);
}   // namespace ns_init_bUseMenuLoadThreadPrefs

// @f4 0x1429a8320  shared/fileio/TES.cpp:298
namespace ns_init_bUseMultiThreadedTrees {
// src: PC_PDB_2019 0x1429a8320: bUseMultiThreadedTrees. One definition, two functions: its dynamic initializer 0x1429a8320 and its atexit
// destructor 0x142b55a70.
SettingT<INISettingCollection> bUseMultiThreadedTrees("bUseMultiThreadedTrees:BackgroundLoad", true);
}   // namespace ns_init_bUseMultiThreadedTrees

// @f4 0x1429a8380  shared/fileio/TES.cpp:330
namespace ns_init_bWriteTACOutputToFile {
// src: PC_PDB_2019 0x1429a8380: bWriteTACOutputToFile. One definition, two functions: its dynamic initializer 0x1429a8380 and its atexit
// destructor 0x142b55ab0.
SettingT<INISettingCollection> bWriteTACOutputToFile("bWriteTACOutputToFile:Debug", false);
}   // namespace ns_init_bWriteTACOutputToFile

// @f4 0x1429a8470  shared/fileio/TES.cpp:301
namespace ns_init_fCharacterControllerMultipleStepSpeed {
// src: PC_PDB_2019 0x1429a8470: fCharacterControllerMultipleStepSpeed. One definition, two functions: its dynamic initializer 0x1429a8470 and its atexit
// destructor 0x142b55b30.
SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed("fCharacterControllerMultipleStepSpeed", 25.0f);
}   // namespace ns_init_fCharacterControllerMultipleStepSpeed

// @f4 0x1429a84e0  shared/fileio/TES.cpp:284
// src: PC_PDB_2019 0x1429a84e0: fDebrisMaxVelocity. One definition, two functions: its dynamic initializer 0x1429a84e0 and its atexit
// destructor 0x142b55b70.
SettingT<GameSettingCollection> fDebrisMaxVelocity("fDebrisMaxVelocity", 25.0f);

// @f4 0x1429a8550  shared/fileio/TES.cpp:283
namespace ns_init_fDebrisMinExtent {
// src: PC_PDB_2019 0x1429a8550: fDebrisMinExtent. One definition, two functions: its dynamic initializer 0x1429a8550 and its atexit
// destructor 0x142b55bb0.
SettingT<GameSettingCollection> fDebrisMinExtent("fDebrisMinExtent", 2.0f);
}   // namespace ns_init_fDebrisMinExtent

// @f4 0x1429a85c0  shared/fileio/TES.cpp:285
namespace ns_init_fDistanceMultiplier {
// src: PC_PDB_2019 0x1429a85c0: fDistanceMultiplier. One definition, two functions: its dynamic initializer 0x1429a85c0 and its atexit
// destructor 0x142b55bf0.
SettingT<INISettingCollection> fDistanceMultiplier("fDistanceMultiplier:LOD", 1.0f);
}   // namespace ns_init_fDistanceMultiplier

// @f4 0x1429a8630  shared/fileio/TES.cpp:288
namespace ns_init_fFadeInThreshold {
// src: PC_PDB_2019 0x1429a8630: fFadeInThreshold. One definition, two functions: its dynamic initializer 0x1429a8630 and its atexit
// destructor 0x142b55c30.
SettingT<INISettingCollection> fFadeInThreshold("fFadeInThreshold:LOD", 0.7f);
}   // namespace ns_init_fFadeInThreshold

// @f4 0x1429a86a0  shared/fileio/TES.cpp:289
namespace ns_init_fFadeInTime {
// src: PC_PDB_2019 0x1429a86a0: fFadeInTime. One definition, two functions: its dynamic initializer 0x1429a86a0 and its atexit
// destructor 0x142b55c70.
SettingT<INISettingCollection> fFadeInTime("fFadeInTime:LOD", 1.2f);
}   // namespace ns_init_fFadeInTime

// @f4 0x1429a8710  shared/fileio/TES.cpp:287
namespace ns_init_fFadeOutThreshold {
// src: PC_PDB_2019 0x1429a8710: fFadeOutThreshold. One definition, two functions: its dynamic initializer 0x1429a8710 and its atexit
// destructor 0x142b55cb0.
SettingT<INISettingCollection> fFadeOutThreshold("fFadeOutThreshold:LOD", 0.3f);
}   // namespace ns_init_fFadeOutThreshold

// @f4 0x1429a8780  shared/fileio/TES.cpp:290
namespace ns_init_fFadeOutTime {
// src: PC_PDB_2019 0x1429a8780: fFadeOutTime. One definition, two functions: its dynamic initializer 0x1429a8780 and its atexit
// destructor 0x142b55cf0.
SettingT<INISettingCollection> fFadeOutTime("fFadeOutTime:LOD", 2.0f);
}   // namespace ns_init_fFadeOutTime

// @f4 0x1429a87f0  shared/fileio/TES.cpp:292
namespace ns_init_fFadeToBlackFadeSeconds {
// src: PC_PDB_2019 0x1429a87f0: fFadeToBlackFadeSeconds. One definition, two functions: its dynamic initializer 0x1429a87f0 and its atexit
// destructor 0x142b55d30.
SettingT<INISettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds:Interface", 1.0f);
}   // namespace ns_init_fFadeToBlackFadeSeconds

// @f4 0x1429a88d0  shared/fileio/TES.cpp:276
// src: PC_PDB_2019 0x1429a88d0: fHavokMoveLimitMass. One definition, two functions: its dynamic initializer 0x1429a88d0 and its atexit
// destructor 0x142b55db0.
SettingT<INISettingCollection> fHavokMoveLimitMass("fMoveLimitMass:HAVOK", 95.0f);

// @f4 0x1429a8940  shared/fileio/TES.cpp:340
namespace ns_init_fLODFadeOutMultActors {
// src: PC_PDB_2019 0x1429a8940: fLODFadeOutMultActors. One definition, two functions: its dynamic initializer 0x1429a8940 and its atexit
// destructor 0x142b55df0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultActors("fLODFadeOutMultActors:LOD", 6.0f);
}   // namespace ns_init_fLODFadeOutMultActors

// @f4 0x1429a89b0  shared/fileio/TES.cpp:341
namespace ns_init_fLODFadeOutMultItems {
// src: PC_PDB_2019 0x1429a89b0: fLODFadeOutMultItems. One definition, two functions: its dynamic initializer 0x1429a89b0 and its atexit
// destructor 0x142b55e30.
SettingT<INIPrefSettingCollection> fLODFadeOutMultItems("fLODFadeOutMultItems:LOD", 2.5f);
}   // namespace ns_init_fLODFadeOutMultItems

// @f4 0x1429a8a20  shared/fileio/TES.cpp:342
namespace ns_init_fLODFadeOutMultObjects {
// src: PC_PDB_2019 0x1429a8a20: fLODFadeOutMultObjects. One definition, two functions: its dynamic initializer 0x1429a8a20 and its atexit
// destructor 0x142b55e70.
SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects("fLODFadeOutMultObjects:LOD", 4.5f);
}   // namespace ns_init_fLODFadeOutMultObjects

// @f4 0x1429a8a90  shared/fileio/TES.cpp:343
namespace ns_init_fLODFadeOutMultSkyCell {
// src: PC_PDB_2019 0x1429a8a90: fLODFadeOutMultSkyCell. One definition, two functions: its dynamic initializer 0x1429a8a90 and its atexit
// destructor 0x142b55eb0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultSkyCell("fLODFadeOutMultSkyCell:LOD", 1.0f);
}   // namespace ns_init_fLODFadeOutMultSkyCell

// @f4 0x1429a8b40  shared/fileio/TES.cpp:278
namespace ns_init_fMaxPickTime {
// src: PC_PDB_2019 0x1429a8b40: fMaxPickTime. One definition, two functions: its dynamic initializer 0x1429a8b40 and its atexit
// destructor 0x142b55ef0.
SettingT<INISettingCollection> fMaxPickTime("fMaxPickTime:HAVOK", 0.003f);
}   // namespace ns_init_fMaxPickTime

// @f4 0x1429a8bb0  shared/fileio/TES.cpp:280
namespace ns_init_fMaxPickTimeDebug {
// src: PC_PDB_2019 0x1429a8bb0: fMaxPickTimeDebug. One definition, two functions: its dynamic initializer 0x1429a8bb0 and its atexit
// destructor 0x142b55f30.
SettingT<INISettingCollection> fMaxPickTimeDebug("fMaxPickTimeDebug:HAVOK", 0.06f);
}   // namespace ns_init_fMaxPickTimeDebug

// @f4 0x1429a8c20  shared/fileio/TES.cpp:281
namespace ns_init_fMaxPickTimeDebugVATS {
// src: PC_PDB_2019 0x1429a8c20: fMaxPickTimeDebugVATS. One definition, two functions: its dynamic initializer 0x1429a8c20 and its atexit
// destructor 0x142b55f70.
SettingT<INISettingCollection> fMaxPickTimeDebugVATS("fMaxPickTimeDebugVATS:HAVOK", 0.6f);
}   // namespace ns_init_fMaxPickTimeDebugVATS

// @f4 0x1429a8c90  shared/fileio/TES.cpp:279
// src: PC_PDB_2019 0x1429a8c90: fMaxPickTimeVATS. One definition, two functions: its dynamic initializer 0x1429a8c90 and its atexit
// destructor 0x142b55fb0.
SettingT<INISettingCollection> fMaxPickTimeVATS("fMaxPickTimeVATS:HAVOK", 0.03f);

// @f4 0x1429a8d00  shared/fileio/TES.cpp:293
namespace ns_init_fMinSecondsForLoadFadeIn {
// src: PC_PDB_2019 0x1429a8d00: fMinSecondsForLoadFadeIn. One definition, two functions: its dynamic initializer 0x1429a8d00 and its atexit
// destructor 0x142b55ff0.
SettingT<INISettingCollection> fMinSecondsForLoadFadeIn("fMinSecondsForLoadFadeIn:Interface", 1.5f);
}   // namespace ns_init_fMinSecondsForLoadFadeIn

// @f4 0x1429a8db0  shared/fileio/TES.cpp:282
namespace ns_init_iEntityBatchRemoveRate {
// src: PC_PDB_2019 0x1429a8db0: iEntityBatchRemoveRate. One definition, two functions: its dynamic initializer 0x1429a8db0 and its atexit
// destructor 0x142b56030.
SettingT<INISettingCollection> iEntityBatchRemoveRate("iEntityBatchRemoveRate:HAVOK", 100);
}   // namespace ns_init_iEntityBatchRemoveRate

// @f4 0x1429a8e90  shared/fileio/TES.cpp:249
namespace ns_init_iInteriorBufferSize {
// src: PC_PDB_2019 0x1429a8e90: iInteriorBufferSize. One definition, two functions: its dynamic initializer 0x1429a8e90 and its atexit
// destructor 0x142b560b0.
SettingT<INISettingCollection> iInteriorBufferSize("uInterior Cell Buffer:General", 3u);
}   // namespace ns_init_iInteriorBufferSize

// @f4 0x1429a8ef0  shared/fileio/TES.cpp:415
namespace ns_init_iLargeIntRefCount {
// src: PC_PDB_2019 0x1429a8ef0: iLargeIntRefCount. One definition, two functions: its dynamic initializer 0x1429a8ef0 and its atexit
// destructor 0x142b560f0.
SettingT<INISettingCollection> iLargeIntRefCount("iLargeIntRefCount:General", 1000);
}   // namespace ns_init_iLargeIntRefCount

// @f4 0x1429a8f50  shared/fileio/TES.cpp:260
namespace ns_init_iNumHWThreads {
// src: PC_PDB_2019 0x1429a8f50: iNumHWThreads. One definition, two functions: its dynamic initializer 0x1429a8f50 and its atexit
// destructor 0x142b56130.
SettingT<INISettingCollection> iNumHWThreads("iNumHWThreads:General", 4);
}   // namespace ns_init_iNumHWThreads

// @f4 0x1429a8fb0  shared/fileio/TES.cpp:274
namespace ns_init_sBumpFadeColor {
// src: PC_PDB_2019 0x1429a8fb0: sBumpFadeColor. One definition, two functions: its dynamic initializer 0x1429a8fb0 and its atexit
// destructor 0x142b56180.
SettingT<INISettingCollection> sBumpFadeColor("sBumpFadeColor:Weather", "255,255,255,255");
}   // namespace ns_init_sBumpFadeColor

// @f4 0x1429a9010  shared/fileio/TES.cpp:272
namespace ns_init_sEnvReduceColor {
// src: PC_PDB_2019 0x1429a9010: sEnvReduceColor. One definition, two functions: its dynamic initializer 0x1429a9010 and its atexit
// destructor 0x142b561c0.
SettingT<INISettingCollection> sEnvReduceColor("sEnvReduceColor:Weather", "255,255,255,255");
}   // namespace ns_init_sEnvReduceColor

// @f4 0x1429a9070  shared/fileio/TES.cpp:308
// src: PC_PDB_2019 0x1429a9070: sFailureMessage. One definition, two functions: its dynamic initializer 0x1429a9070 and its atexit
// destructor 0x142b56200.
SettingT<INISettingCollection> sFailureMessage("sFailureMessage:LANGUAGE", "Something is broken");

// @f4 0x1429a90d0  shared/fileio/TES.cpp:306
namespace ns_init_sLanguage {
// src: PC_PDB_2019 0x1429a90d0: sLanguage. One definition, two functions: its dynamic initializer 0x1429a90d0 and its atexit
// destructor 0x142b56240.
SettingT<INISettingCollection> sLanguage("sLanguage:General", "en");
}   // namespace ns_init_sLanguage

// @f4 0x1429a9130  shared/fileio/TES.cpp:273
namespace ns_init_sLerpCloseColor {
// src: PC_PDB_2019 0x1429a9130: sLerpCloseColor. One definition, two functions: its dynamic initializer 0x1429a9130 and its atexit
// destructor 0x142b56280.
SettingT<INISettingCollection> sLerpCloseColor("sLerpCloseColor:Weather", "255,255,255,255");
}   // namespace ns_init_sLerpCloseColor

// @f4 0x1429a9190  shared/fileio/TES.cpp:312
namespace ns_init_sSysUtil_AutoSaveWarning {
// src: PC_PDB_2019 0x1429a9190: sSysUtil_AutoSaveWarning. One definition, two functions: its dynamic initializer 0x1429a9190 and its atexit
// destructor 0x142b562c0.
SettingT<INISettingCollection> sSysUtil_AutoSaveWarning("sSysUtil_AutoSaveWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_AutoSaveWarning

// @f4 0x1429a91f0  shared/fileio/TES.cpp:323
namespace ns_init_sSysUtil_AwardsConfiguring {
// src: PC_PDB_2019 0x1429a91f0: sSysUtil_AwardsConfiguring. One definition, two functions: its dynamic initializer 0x1429a91f0 and its atexit
// destructor 0x142b56300.
SettingT<INISettingCollection> sSysUtil_AwardsConfiguring("sSysUtil_AwardsConfiguring:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_AwardsConfiguring

// @f4 0x1429a9250  shared/fileio/TES.cpp:321
namespace ns_init_sSysUtil_AwardsInstalling {
// src: PC_PDB_2019 0x1429a9250: sSysUtil_AwardsInstalling. One definition, two functions: its dynamic initializer 0x1429a9250 and its atexit
// destructor 0x142b56340.
SettingT<INISettingCollection> sSysUtil_AwardsInstalling("sSysUtil_AwardsInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_AwardsInstalling

// @f4 0x1429a92b0  shared/fileio/TES.cpp:320
namespace ns_init_sSysUtil_AwardsLoading {
// src: PC_PDB_2019 0x1429a92b0: sSysUtil_AwardsLoading. One definition, two functions: its dynamic initializer 0x1429a92b0 and its atexit
// destructor 0x142b56380.
SettingT<INISettingCollection> sSysUtil_AwardsLoading("sSysUtil_AwardsLoading:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_AwardsLoading

// @f4 0x1429a9310  shared/fileio/TES.cpp:322
namespace ns_init_sSysUtil_AwardsReinstalling {
// src: PC_PDB_2019 0x1429a9310: sSysUtil_AwardsReinstalling. One definition, two functions: its dynamic initializer 0x1429a9310 and its atexit
// destructor 0x142b563c0.
SettingT<INISettingCollection> sSysUtil_AwardsReinstalling("sSysUtil_AwardsReinstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_AwardsReinstalling

// @f4 0x1429a9370  shared/fileio/TES.cpp:324
// src: PC_PDB_2019 0x1429a9370: sSysUtil_AwardsUpdating. One definition, two functions: its dynamic initializer 0x1429a9370 and its atexit
// destructor 0x142b56400.
SettingT<INISettingCollection> sSysUtil_AwardsUpdating("sSysUtil_AwardsUpdating:LANGUAGE", "No Default string.  Must be loaded from INIFile");

// @f4 0x1429a93d0  shared/fileio/TES.cpp:319
namespace ns_init_sSysUtil_DirtyDisc {
// src: PC_PDB_2019 0x1429a93d0: sSysUtil_DirtyDisc. One definition, two functions: its dynamic initializer 0x1429a93d0 and its atexit
// destructor 0x142b56440.
SettingT<INISettingCollection> sSysUtil_DirtyDisc("sSysUtil_DirtyDisc:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_DirtyDisc

// @f4 0x1429a9430  shared/fileio/TES.cpp:318
namespace ns_init_sSysUtil_DiscEject {
// src: PC_PDB_2019 0x1429a9430: sSysUtil_DiscEject. One definition, two functions: its dynamic initializer 0x1429a9430 and its atexit
// destructor 0x142b56480.
SettingT<INISettingCollection> sSysUtil_DiscEject("sSysUtil_DiscEject:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_DiscEject

// @f4 0x1429a9490  shared/fileio/TES.cpp:326
namespace ns_init_sSysUtil_GameContentInstalling {
// src: PC_PDB_2019 0x1429a9490: sSysUtil_GameContentInstalling. One definition, two functions: its dynamic initializer 0x1429a9490 and its atexit
// destructor 0x142b564c0.
SettingT<INISettingCollection> sSysUtil_GameContentInstalling("sSysUtil_GameContentInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_GameContentInstalling

// @f4 0x1429a94f0  shared/fileio/TES.cpp:314
namespace ns_init_sSysUtil_GameDataCorrupt {
// src: PC_PDB_2019 0x1429a94f0: sSysUtil_GameDataCorrupt. One definition, two functions: its dynamic initializer 0x1429a94f0 and its atexit
// destructor 0x142b56500.
SettingT<INISettingCollection> sSysUtil_GameDataCorrupt("sSysUtil_GameDataCorrupt:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_GameDataCorrupt

// @f4 0x1429a9550  shared/fileio/TES.cpp:313
namespace ns_init_sSysUtil_GameDataInsufficientSpace {
// src: PC_PDB_2019 0x1429a9550: sSysUtil_GameDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a9550 and its atexit
// destructor 0x142b56540.
SettingT<INISettingCollection> sSysUtil_GameDataInsufficientSpace("sSysUtil_GameDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_GameDataInsufficientSpace

// @f4 0x1429a95b0  shared/fileio/TES.cpp:325
namespace ns_init_sSysUtil_NPDRMInstalling {
// src: PC_PDB_2019 0x1429a95b0: sSysUtil_NPDRMInstalling. One definition, two functions: its dynamic initializer 0x1429a95b0 and its atexit
// destructor 0x142b56580.
SettingT<INISettingCollection> sSysUtil_NPDRMInstalling("sSysUtil_NPDRMInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_NPDRMInstalling

// @f4 0x1429a9610  shared/fileio/TES.cpp:311
namespace ns_init_sSysUtil_Retry {
// src: PC_PDB_2019 0x1429a9610: sSysUtil_Retry. One definition, two functions: its dynamic initializer 0x1429a9610 and its atexit
// destructor 0x142b565c0.
SettingT<INISettingCollection> sSysUtil_Retry("sSysUtil_Retry:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_Retry

// @f4 0x1429a9670  shared/fileio/TES.cpp:315
// src: PC_PDB_2019 0x1429a9670: sSysUtil_SaveDataCreateNew. One definition, two functions: its dynamic initializer 0x1429a9670 and its atexit
// destructor 0x142b56600.
SettingT<INISettingCollection> sSysUtil_SaveDataCreateNew("sSysUtil_SaveDataCreateNew:LANGUAGE", "No Default string.  Must be loaded from INIFile");

// @f4 0x1429a96d0  shared/fileio/TES.cpp:316
namespace ns_init_sSysUtil_SaveDataInsufficientSpace {
// src: PC_PDB_2019 0x1429a96d0: sSysUtil_SaveDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a96d0 and its atexit
// destructor 0x142b56640.
SettingT<INISettingCollection> sSysUtil_SaveDataInsufficientSpace("sSysUtil_SaveDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_SaveDataInsufficientSpace

// @f4 0x1429a9730  shared/fileio/TES.cpp:317
namespace ns_init_sSysUtil_SaveDataOwnershipWarning {
// src: PC_PDB_2019 0x1429a9730: sSysUtil_SaveDataOwnershipWarning. One definition, two functions: its dynamic initializer 0x1429a9730 and its atexit
// destructor 0x142b56680.
SettingT<INISettingCollection> sSysUtil_SaveDataOwnershipWarning("sSysUtil_SaveDataOwnershipWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_init_sSysUtil_SaveDataOwnershipWarning

// @f4 0x1429a9790  shared/fileio/TES.cpp:333
namespace ns_init_uiCellFrameCaptureMinTime {
// src: PC_PDB_2019 0x1429a9790: uiCellFrameCaptureMinTime. One definition, two functions: its dynamic initializer 0x1429a9790 and its atexit
// destructor 0x142b567b0.
SettingT<INISettingCollection> uiCellFrameCaptureMinTime("uiCellFrameCaptureMinTime:General", 25000u);
}   // namespace ns_init_uiCellFrameCaptureMinTime

// @f4 0x1429a97f0  shared/fileio/TES.cpp:334
namespace ns_init_uiWaitCellReadyTime {
// src: PC_PDB_2019 0x1429a97f0: uiWaitCellReadyTime. One definition, two functions: its dynamic initializer 0x1429a97f0 and its atexit
// destructor 0x142b567f0.
SettingT<INISettingCollection> uiWaitCellReadyTime("uiWaitCellReadyTime:General", 5000u);
}   // namespace ns_init_uiWaitCellReadyTime

// @f4 0x142b55770
namespace ns_atexit_bAddBipedWhenKeyframed {
// src: PC_PDB_2019 0x1429a7ea0: bAddBipedWhenKeyframed. One definition, two functions: its dynamic initializer 0x1429a7ea0 and its atexit
// destructor 0x142b55770.
SettingT<INISettingCollection> bAddBipedWhenKeyframed("bAddBipedWhenKeyframed:HAVOK", false);
}   // namespace ns_atexit_bAddBipedWhenKeyframed

// @f4 0x142b557b0
namespace ns_atexit_bAllowClearOldestBufferedExterior {
// src: PC_PDB_2019 0x1429a7f00: bAllowClearOldestBufferedExterior. One definition, two functions: its dynamic initializer 0x1429a7f00 and its atexit
// destructor 0x142b557b0.
SettingT<INISettingCollection> bAllowClearOldestBufferedExterior("bAllowClearOldestBufferedExterior:General", true);
}   // namespace ns_atexit_bAllowClearOldestBufferedExterior

// @f4 0x142b557f0
namespace ns_atexit_bCheckPurgedTextureList {
// src: PC_PDB_2019 0x1429a7f60: bCheckPurgedTextureList. One definition, two functions: its dynamic initializer 0x1429a7f60 and its atexit
// destructor 0x142b557f0.
SettingT<INISettingCollection> bCheckPurgedTextureList("bCheckPurgedTextureList:General", false);
}   // namespace ns_atexit_bCheckPurgedTextureList

// @f4 0x142b55830
// src: PC_PDB_2019 0x1429a7fc0: bCommitTexturesOnMenuLoad. One definition, two functions: its dynamic initializer 0x1429a7fc0 and its atexit
// destructor 0x142b55830.
SettingT<INISettingCollection> bCommitTexturesOnMenuLoad("bCommitTexturesOnMenuLoad:General", false);

// @f4 0x142b55870
namespace ns_atexit_bMinimizeCachedExteriors {
// src: PC_PDB_2019 0x1429a8020: bMinimizeCachedExteriors. One definition, two functions: its dynamic initializer 0x1429a8020 and its atexit
// destructor 0x142b55870.
SettingT<INISettingCollection> bMinimizeCachedExteriors("bMinimizeCachedExteriors:General", false);
}   // namespace ns_atexit_bMinimizeCachedExteriors

// @f4 0x142b558b0
namespace ns_atexit_bOnlyQueueCellsWhenRefsLoaded {
// src: PC_PDB_2019 0x1429a8080: bOnlyQueueCellsWhenRefsLoaded. One definition, two functions: its dynamic initializer 0x1429a8080 and its atexit
// destructor 0x142b558b0.
SettingT<INISettingCollection> bOnlyQueueCellsWhenRefsLoaded("bOnlyQueueCellsWhenRefsLoaded:General", false);
}   // namespace ns_atexit_bOnlyQueueCellsWhenRefsLoaded

// @f4 0x142b558f0
namespace ns_atexit_bPreemptivelyUnloadCells {
// src: PC_PDB_2019 0x1429a80e0: bPreemptivelyUnloadCells. One definition, two functions: its dynamic initializer 0x1429a80e0 and its atexit
// destructor 0x142b558f0.
SettingT<INISettingCollection> bPreemptivelyUnloadCells("bPreemptivelyUnloadCells:General", false);
}   // namespace ns_atexit_bPreemptivelyUnloadCells

// @f4 0x142b55930
namespace ns_atexit_bQueueWarnings {
// src: PC_PDB_2019 0x1429a8140: bQueueWarnings. One definition, two functions: its dynamic initializer 0x1429a8140 and its atexit
// destructor 0x142b55930.
SettingT<INISettingCollection> bQueueWarnings("bQueueWarnings:General", false);
}   // namespace ns_atexit_bQueueWarnings

// @f4 0x142b55970
namespace ns_atexit_bShowLoadingAreaMessage {
// src: PC_PDB_2019 0x1429a81a0: bShowLoadingAreaMessage. One definition, two functions: its dynamic initializer 0x1429a81a0 and its atexit
// destructor 0x142b55970.
SettingT<INISettingCollection> bShowLoadingAreaMessage("bShowLoadingAreaMessage:General", false);
}   // namespace ns_atexit_bShowLoadingAreaMessage

// @f4 0x142b559b0
namespace ns_atexit_bTrackFileLoading {
// src: PC_PDB_2019 0x1429a8200: bTrackFileLoading. One definition, two functions: its dynamic initializer 0x1429a8200 and its atexit
// destructor 0x142b559b0.
SettingT<INISettingCollection> bTrackFileLoading("bTrackFileLoading:Archive", false);
}   // namespace ns_atexit_bTrackFileLoading

// @f4 0x142b559f0
namespace ns_atexit_bUseMenuLoadCellPreload {
// src: PC_PDB_2019 0x1429a8260: bUseMenuLoadCellPreload. One definition, two functions: its dynamic initializer 0x1429a8260 and its atexit
// destructor 0x142b559f0.
SettingT<INISettingCollection> bUseMenuLoadCellPreload("bUseMenuLoadCellPreload:General", true);
}   // namespace ns_atexit_bUseMenuLoadCellPreload

// @f4 0x142b55a30
// src: PC_PDB_2019 0x1429a82c0: bUseMenuLoadThreadPrefs. One definition, two functions: its dynamic initializer 0x1429a82c0 and its atexit
// destructor 0x142b55a30.
SettingT<INISettingCollection> bUseMenuLoadThreadPrefs("bUseMenuLoadThreadPrefs:General", true);

// @f4 0x142b55a70
namespace ns_atexit_bUseMultiThreadedTrees {
// src: PC_PDB_2019 0x1429a8320: bUseMultiThreadedTrees. One definition, two functions: its dynamic initializer 0x1429a8320 and its atexit
// destructor 0x142b55a70.
SettingT<INISettingCollection> bUseMultiThreadedTrees("bUseMultiThreadedTrees:BackgroundLoad", true);
}   // namespace ns_atexit_bUseMultiThreadedTrees

// @f4 0x142b55ab0
namespace ns_atexit_bWriteTACOutputToFile {
// src: PC_PDB_2019 0x1429a8380: bWriteTACOutputToFile. One definition, two functions: its dynamic initializer 0x1429a8380 and its atexit
// destructor 0x142b55ab0.
SettingT<INISettingCollection> bWriteTACOutputToFile("bWriteTACOutputToFile:Debug", false);
}   // namespace ns_atexit_bWriteTACOutputToFile

// @f4 0x142b55b30
namespace ns_atexit_fCharacterControllerMultipleStepSpeed {
// src: PC_PDB_2019 0x1429a8470: fCharacterControllerMultipleStepSpeed. One definition, two functions: its dynamic initializer 0x1429a8470 and its atexit
// destructor 0x142b55b30.
SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed("fCharacterControllerMultipleStepSpeed", 25.0f);
}   // namespace ns_atexit_fCharacterControllerMultipleStepSpeed

// @f4 0x142b55b70
namespace ns_atexit_fDebrisMaxVelocity {
// src: PC_PDB_2019 0x1429a84e0: fDebrisMaxVelocity. One definition, two functions: its dynamic initializer 0x1429a84e0 and its atexit
// destructor 0x142b55b70.
SettingT<GameSettingCollection> fDebrisMaxVelocity("fDebrisMaxVelocity", 25.0f);
}   // namespace ns_atexit_fDebrisMaxVelocity

// @f4 0x142b55bb0
namespace ns_atexit_fDebrisMinExtent {
// src: PC_PDB_2019 0x1429a8550: fDebrisMinExtent. One definition, two functions: its dynamic initializer 0x1429a8550 and its atexit
// destructor 0x142b55bb0.
SettingT<GameSettingCollection> fDebrisMinExtent("fDebrisMinExtent", 2.0f);
}   // namespace ns_atexit_fDebrisMinExtent

// @f4 0x142b55bf0
namespace ns_atexit_fDistanceMultiplier {
// src: PC_PDB_2019 0x1429a85c0: fDistanceMultiplier. One definition, two functions: its dynamic initializer 0x1429a85c0 and its atexit
// destructor 0x142b55bf0.
SettingT<INISettingCollection> fDistanceMultiplier("fDistanceMultiplier:LOD", 1.0f);
}   // namespace ns_atexit_fDistanceMultiplier

// @f4 0x142b55c30
namespace ns_atexit_fFadeInThreshold {
// src: PC_PDB_2019 0x1429a8630: fFadeInThreshold. One definition, two functions: its dynamic initializer 0x1429a8630 and its atexit
// destructor 0x142b55c30.
SettingT<INISettingCollection> fFadeInThreshold("fFadeInThreshold:LOD", 0.7f);
}   // namespace ns_atexit_fFadeInThreshold

// @f4 0x142b55c70
// src: PC_PDB_2019 0x1429a86a0: fFadeInTime. One definition, two functions: its dynamic initializer 0x1429a86a0 and its atexit
// destructor 0x142b55c70.
SettingT<INISettingCollection> fFadeInTime("fFadeInTime:LOD", 1.2f);

// @f4 0x142b55cb0
namespace ns_atexit_fFadeOutThreshold {
// src: PC_PDB_2019 0x1429a8710: fFadeOutThreshold. One definition, two functions: its dynamic initializer 0x1429a8710 and its atexit
// destructor 0x142b55cb0.
SettingT<INISettingCollection> fFadeOutThreshold("fFadeOutThreshold:LOD", 0.3f);
}   // namespace ns_atexit_fFadeOutThreshold

// @f4 0x142b55cf0
namespace ns_atexit_fFadeOutTime {
// src: PC_PDB_2019 0x1429a8780: fFadeOutTime. One definition, two functions: its dynamic initializer 0x1429a8780 and its atexit
// destructor 0x142b55cf0.
SettingT<INISettingCollection> fFadeOutTime("fFadeOutTime:LOD", 2.0f);
}   // namespace ns_atexit_fFadeOutTime

// @f4 0x142b55d30
namespace ns_atexit_fFadeToBlackFadeSeconds {
// src: PC_PDB_2019 0x1429a87f0: fFadeToBlackFadeSeconds. One definition, two functions: its dynamic initializer 0x1429a87f0 and its atexit
// destructor 0x142b55d30.
SettingT<INISettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds:Interface", 1.0f);
}   // namespace ns_atexit_fFadeToBlackFadeSeconds

// @f4 0x142b55db0
namespace ns_atexit_fHavokMoveLimitMass {
// src: PC_PDB_2019 0x1429a88d0: fHavokMoveLimitMass. One definition, two functions: its dynamic initializer 0x1429a88d0 and its atexit
// destructor 0x142b55db0.
SettingT<INISettingCollection> fHavokMoveLimitMass("fMoveLimitMass:HAVOK", 95.0f);
}   // namespace ns_atexit_fHavokMoveLimitMass

// @f4 0x142b55df0
namespace ns_atexit_fLODFadeOutMultActors {
// src: PC_PDB_2019 0x1429a8940: fLODFadeOutMultActors. One definition, two functions: its dynamic initializer 0x1429a8940 and its atexit
// destructor 0x142b55df0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultActors("fLODFadeOutMultActors:LOD", 6.0f);
}   // namespace ns_atexit_fLODFadeOutMultActors

// @f4 0x142b55e30
namespace ns_atexit_fLODFadeOutMultItems {
// src: PC_PDB_2019 0x1429a89b0: fLODFadeOutMultItems. One definition, two functions: its dynamic initializer 0x1429a89b0 and its atexit
// destructor 0x142b55e30.
SettingT<INIPrefSettingCollection> fLODFadeOutMultItems("fLODFadeOutMultItems:LOD", 2.5f);
}   // namespace ns_atexit_fLODFadeOutMultItems

// @f4 0x142b55e70
namespace ns_atexit_fLODFadeOutMultObjects {
// src: PC_PDB_2019 0x1429a8a20: fLODFadeOutMultObjects. One definition, two functions: its dynamic initializer 0x1429a8a20 and its atexit
// destructor 0x142b55e70.
SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects("fLODFadeOutMultObjects:LOD", 4.5f);
}   // namespace ns_atexit_fLODFadeOutMultObjects

// @f4 0x142b55eb0
// src: PC_PDB_2019 0x1429a8a90: fLODFadeOutMultSkyCell. One definition, two functions: its dynamic initializer 0x1429a8a90 and its atexit
// destructor 0x142b55eb0.
SettingT<INIPrefSettingCollection> fLODFadeOutMultSkyCell("fLODFadeOutMultSkyCell:LOD", 1.0f);

// @f4 0x142b55ef0
namespace ns_atexit_fMaxPickTime {
// src: PC_PDB_2019 0x1429a8b40: fMaxPickTime. One definition, two functions: its dynamic initializer 0x1429a8b40 and its atexit
// destructor 0x142b55ef0.
SettingT<INISettingCollection> fMaxPickTime("fMaxPickTime:HAVOK", 0.003f);
}   // namespace ns_atexit_fMaxPickTime

// @f4 0x142b55f30
namespace ns_atexit_fMaxPickTimeDebug {
// src: PC_PDB_2019 0x1429a8bb0: fMaxPickTimeDebug. One definition, two functions: its dynamic initializer 0x1429a8bb0 and its atexit
// destructor 0x142b55f30.
SettingT<INISettingCollection> fMaxPickTimeDebug("fMaxPickTimeDebug:HAVOK", 0.06f);
}   // namespace ns_atexit_fMaxPickTimeDebug

// @f4 0x142b55f70
namespace ns_atexit_fMaxPickTimeDebugVATS {
// src: PC_PDB_2019 0x1429a8c20: fMaxPickTimeDebugVATS. One definition, two functions: its dynamic initializer 0x1429a8c20 and its atexit
// destructor 0x142b55f70.
SettingT<INISettingCollection> fMaxPickTimeDebugVATS("fMaxPickTimeDebugVATS:HAVOK", 0.6f);
}   // namespace ns_atexit_fMaxPickTimeDebugVATS

// @f4 0x142b55fb0
namespace ns_atexit_fMaxPickTimeVATS {
// src: PC_PDB_2019 0x1429a8c90: fMaxPickTimeVATS. One definition, two functions: its dynamic initializer 0x1429a8c90 and its atexit
// destructor 0x142b55fb0.
SettingT<INISettingCollection> fMaxPickTimeVATS("fMaxPickTimeVATS:HAVOK", 0.03f);
}   // namespace ns_atexit_fMaxPickTimeVATS

// @f4 0x142b55ff0
namespace ns_atexit_fMinSecondsForLoadFadeIn {
// src: PC_PDB_2019 0x1429a8d00: fMinSecondsForLoadFadeIn. One definition, two functions: its dynamic initializer 0x1429a8d00 and its atexit
// destructor 0x142b55ff0.
SettingT<INISettingCollection> fMinSecondsForLoadFadeIn("fMinSecondsForLoadFadeIn:Interface", 1.5f);
}   // namespace ns_atexit_fMinSecondsForLoadFadeIn

// @f4 0x142b56030
namespace ns_atexit_iEntityBatchRemoveRate {
// src: PC_PDB_2019 0x1429a8db0: iEntityBatchRemoveRate. One definition, two functions: its dynamic initializer 0x1429a8db0 and its atexit
// destructor 0x142b56030.
SettingT<INISettingCollection> iEntityBatchRemoveRate("iEntityBatchRemoveRate:HAVOK", 100);
}   // namespace ns_atexit_iEntityBatchRemoveRate

// @f4 0x142b560b0
namespace ns_atexit_iInteriorBufferSize {
// src: PC_PDB_2019 0x1429a8e90: iInteriorBufferSize. One definition, two functions: its dynamic initializer 0x1429a8e90 and its atexit
// destructor 0x142b560b0.
SettingT<INISettingCollection> iInteriorBufferSize("uInterior Cell Buffer:General", 3u);
}   // namespace ns_atexit_iInteriorBufferSize

// @f4 0x142b560f0
// src: PC_PDB_2019 0x1429a8ef0: iLargeIntRefCount. One definition, two functions: its dynamic initializer 0x1429a8ef0 and its atexit
// destructor 0x142b560f0.
SettingT<INISettingCollection> iLargeIntRefCount("iLargeIntRefCount:General", 1000);

// @f4 0x142b56130
namespace ns_atexit_iNumHWThreads {
// src: PC_PDB_2019 0x1429a8f50: iNumHWThreads. One definition, two functions: its dynamic initializer 0x1429a8f50 and its atexit
// destructor 0x142b56130.
SettingT<INISettingCollection> iNumHWThreads("iNumHWThreads:General", 4);
}   // namespace ns_atexit_iNumHWThreads

// @f4 0x142b56180
namespace ns_atexit_sBumpFadeColor {
// src: PC_PDB_2019 0x1429a8fb0: sBumpFadeColor. One definition, two functions: its dynamic initializer 0x1429a8fb0 and its atexit
// destructor 0x142b56180.
SettingT<INISettingCollection> sBumpFadeColor("sBumpFadeColor:Weather", "255,255,255,255");
}   // namespace ns_atexit_sBumpFadeColor

// @f4 0x142b561c0
namespace ns_atexit_sEnvReduceColor {
// src: PC_PDB_2019 0x1429a9010: sEnvReduceColor. One definition, two functions: its dynamic initializer 0x1429a9010 and its atexit
// destructor 0x142b561c0.
SettingT<INISettingCollection> sEnvReduceColor("sEnvReduceColor:Weather", "255,255,255,255");
}   // namespace ns_atexit_sEnvReduceColor

// @f4 0x142b56200
namespace ns_atexit_sFailureMessage {
// src: PC_PDB_2019 0x1429a9070: sFailureMessage. One definition, two functions: its dynamic initializer 0x1429a9070 and its atexit
// destructor 0x142b56200.
SettingT<INISettingCollection> sFailureMessage("sFailureMessage:LANGUAGE", "Something is broken");
}   // namespace ns_atexit_sFailureMessage

// @f4 0x142b56240
namespace ns_atexit_sLanguage {
// src: PC_PDB_2019 0x1429a90d0: sLanguage. One definition, two functions: its dynamic initializer 0x1429a90d0 and its atexit
// destructor 0x142b56240.
SettingT<INISettingCollection> sLanguage("sLanguage:General", "en");
}   // namespace ns_atexit_sLanguage

// @f4 0x142b56280
namespace ns_atexit_sLerpCloseColor {
// src: PC_PDB_2019 0x1429a9130: sLerpCloseColor. One definition, two functions: its dynamic initializer 0x1429a9130 and its atexit
// destructor 0x142b56280.
SettingT<INISettingCollection> sLerpCloseColor("sLerpCloseColor:Weather", "255,255,255,255");
}   // namespace ns_atexit_sLerpCloseColor

// @f4 0x142b562c0
namespace ns_atexit_sSysUtil_AutoSaveWarning {
// src: PC_PDB_2019 0x1429a9190: sSysUtil_AutoSaveWarning. One definition, two functions: its dynamic initializer 0x1429a9190 and its atexit
// destructor 0x142b562c0.
SettingT<INISettingCollection> sSysUtil_AutoSaveWarning("sSysUtil_AutoSaveWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_AutoSaveWarning

// @f4 0x142b56300
// src: PC_PDB_2019 0x1429a91f0: sSysUtil_AwardsConfiguring. One definition, two functions: its dynamic initializer 0x1429a91f0 and its atexit
// destructor 0x142b56300.
SettingT<INISettingCollection> sSysUtil_AwardsConfiguring("sSysUtil_AwardsConfiguring:LANGUAGE", "No Default string.  Must be loaded from INIFile");

// @f4 0x142b56340
namespace ns_atexit_sSysUtil_AwardsInstalling {
// src: PC_PDB_2019 0x1429a9250: sSysUtil_AwardsInstalling. One definition, two functions: its dynamic initializer 0x1429a9250 and its atexit
// destructor 0x142b56340.
SettingT<INISettingCollection> sSysUtil_AwardsInstalling("sSysUtil_AwardsInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_AwardsInstalling

// @f4 0x142b56380
namespace ns_atexit_sSysUtil_AwardsLoading {
// src: PC_PDB_2019 0x1429a92b0: sSysUtil_AwardsLoading. One definition, two functions: its dynamic initializer 0x1429a92b0 and its atexit
// destructor 0x142b56380.
SettingT<INISettingCollection> sSysUtil_AwardsLoading("sSysUtil_AwardsLoading:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_AwardsLoading

// @f4 0x142b563c0
namespace ns_atexit_sSysUtil_AwardsReinstalling {
// src: PC_PDB_2019 0x1429a9310: sSysUtil_AwardsReinstalling. One definition, two functions: its dynamic initializer 0x1429a9310 and its atexit
// destructor 0x142b563c0.
SettingT<INISettingCollection> sSysUtil_AwardsReinstalling("sSysUtil_AwardsReinstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_AwardsReinstalling

// @f4 0x142b56400
namespace ns_atexit_sSysUtil_AwardsUpdating {
// src: PC_PDB_2019 0x1429a9370: sSysUtil_AwardsUpdating. One definition, two functions: its dynamic initializer 0x1429a9370 and its atexit
// destructor 0x142b56400.
SettingT<INISettingCollection> sSysUtil_AwardsUpdating("sSysUtil_AwardsUpdating:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_AwardsUpdating

// @f4 0x142b56440
namespace ns_atexit_sSysUtil_DirtyDisc {
// src: PC_PDB_2019 0x1429a93d0: sSysUtil_DirtyDisc. One definition, two functions: its dynamic initializer 0x1429a93d0 and its atexit
// destructor 0x142b56440.
SettingT<INISettingCollection> sSysUtil_DirtyDisc("sSysUtil_DirtyDisc:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_DirtyDisc

// @f4 0x142b56480
namespace ns_atexit_sSysUtil_DiscEject {
// src: PC_PDB_2019 0x1429a9430: sSysUtil_DiscEject. One definition, two functions: its dynamic initializer 0x1429a9430 and its atexit
// destructor 0x142b56480.
SettingT<INISettingCollection> sSysUtil_DiscEject("sSysUtil_DiscEject:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_DiscEject

// @f4 0x142b564c0
namespace ns_atexit_sSysUtil_GameContentInstalling {
// src: PC_PDB_2019 0x1429a9490: sSysUtil_GameContentInstalling. One definition, two functions: its dynamic initializer 0x1429a9490 and its atexit
// destructor 0x142b564c0.
SettingT<INISettingCollection> sSysUtil_GameContentInstalling("sSysUtil_GameContentInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_GameContentInstalling

// @f4 0x142b56500
// src: PC_PDB_2019 0x1429a94f0: sSysUtil_GameDataCorrupt. One definition, two functions: its dynamic initializer 0x1429a94f0 and its atexit
// destructor 0x142b56500.
SettingT<INISettingCollection> sSysUtil_GameDataCorrupt("sSysUtil_GameDataCorrupt:LANGUAGE", "No Default string.  Must be loaded from INIFile");

// @f4 0x142b56540
namespace ns_atexit_sSysUtil_GameDataInsufficientSpace {
// src: PC_PDB_2019 0x1429a9550: sSysUtil_GameDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a9550 and its atexit
// destructor 0x142b56540.
SettingT<INISettingCollection> sSysUtil_GameDataInsufficientSpace("sSysUtil_GameDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_GameDataInsufficientSpace

// @f4 0x142b56580
namespace ns_atexit_sSysUtil_NPDRMInstalling {
// src: PC_PDB_2019 0x1429a95b0: sSysUtil_NPDRMInstalling. One definition, two functions: its dynamic initializer 0x1429a95b0 and its atexit
// destructor 0x142b56580.
SettingT<INISettingCollection> sSysUtil_NPDRMInstalling("sSysUtil_NPDRMInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_NPDRMInstalling

// @f4 0x142b565c0
namespace ns_atexit_sSysUtil_Retry {
// src: PC_PDB_2019 0x1429a9610: sSysUtil_Retry. One definition, two functions: its dynamic initializer 0x1429a9610 and its atexit
// destructor 0x142b565c0.
SettingT<INISettingCollection> sSysUtil_Retry("sSysUtil_Retry:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_Retry

// @f4 0x142b56600
namespace ns_atexit_sSysUtil_SaveDataCreateNew {
// src: PC_PDB_2019 0x1429a9670: sSysUtil_SaveDataCreateNew. One definition, two functions: its dynamic initializer 0x1429a9670 and its atexit
// destructor 0x142b56600.
SettingT<INISettingCollection> sSysUtil_SaveDataCreateNew("sSysUtil_SaveDataCreateNew:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_SaveDataCreateNew

// @f4 0x142b56640
namespace ns_atexit_sSysUtil_SaveDataInsufficientSpace {
// src: PC_PDB_2019 0x1429a96d0: sSysUtil_SaveDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a96d0 and its atexit
// destructor 0x142b56640.
SettingT<INISettingCollection> sSysUtil_SaveDataInsufficientSpace("sSysUtil_SaveDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_SaveDataInsufficientSpace

// @f4 0x142b56680
namespace ns_atexit_sSysUtil_SaveDataOwnershipWarning {
// src: PC_PDB_2019 0x1429a9730: sSysUtil_SaveDataOwnershipWarning. One definition, two functions: its dynamic initializer 0x1429a9730 and its atexit
// destructor 0x142b56680.
SettingT<INISettingCollection> sSysUtil_SaveDataOwnershipWarning("sSysUtil_SaveDataOwnershipWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace ns_atexit_sSysUtil_SaveDataOwnershipWarning

// @f4 0x142b567b0
namespace ns_atexit_uiCellFrameCaptureMinTime {
// src: PC_PDB_2019 0x1429a9790: uiCellFrameCaptureMinTime. One definition, two functions: its dynamic initializer 0x1429a9790 and its atexit
// destructor 0x142b567b0.
SettingT<INISettingCollection> uiCellFrameCaptureMinTime("uiCellFrameCaptureMinTime:General", 25000u);
}   // namespace ns_atexit_uiCellFrameCaptureMinTime

// @f4 0x142b567f0
// src: PC_PDB_2019 0x1429a97f0: uiWaitCellReadyTime. One definition, two functions: its dynamic initializer 0x1429a97f0 and its atexit
// destructor 0x142b567f0.
SettingT<INISettingCollection> uiWaitCellReadyTime("uiWaitCellReadyTime:General", 5000u);
