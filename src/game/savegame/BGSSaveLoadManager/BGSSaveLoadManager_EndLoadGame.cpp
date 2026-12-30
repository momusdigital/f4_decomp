#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "types/BGSLocation.h"
#include "types/BSCullingProcess.h"
#include "types/ExtraDataList.h"
#include "types/BGSGrassManager.h"
#include "shared/BSTArrayIteratorBase.h"
#include "types/DynamicNavmesh.h"
#include "types/NavMeshObstacleManager.h"
#include "types/CombatManager.h"
#include "types/ShadowSceneNode.h"
#include "types/BSInputEnableManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/CombatObjectBase.h"
#include "BSTEventSource.h"
#include "types/VATS.h"

class TESWorldSpace;
class TESQuest;

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

struct Block40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Block200 {
    Block40 unk000;
    Block40 unk040;
    Block40 unk080;
    Block40 unk0c0;
    Block40 unk100;
    Block40 unk140;
    Block40 unk180;
    Block40 unk1c0;
};

struct Block1000 {
    Block200 unk000;
    Block200 unk200;
    Block200 unk400;
    Block200 unk600;
    Block200 unk800;
    Block200 unka00;
    Block200 unkc00;
    Block200 unke00;
};

class PlayerCharacter : public Actor {
};


class bhkWorld;

class TESObjectCELL {
public:
    static void PerformQueuedChildAttaches();
    static void SkipVisibleDistantFadeForLoadedCells();
    bhkWorld* GetHavokWorld();

    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    bool IsAttached() const { return cCellState == 8; }

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t cCellFlags;          // 0x40
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t cCellState;          // 0x44
    uint8_t bAutoWaterLoaded;
    uint8_t bCellDetached;
    uint8_t unk47;
    ExtraDataList* pExtraList;   // 0x48
};

struct GridCell {
    TESObjectCELL* pCell;
};

class GridCellArray {
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachCell(F& arFunctor) {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (uint32_t x = 0; x < uiLength && eResult == BSContainer::Continue; ++x) {
            for (uint32_t y = 0; y < uiLength && eResult == BSContainer::Continue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->IsAttached())
                    eResult = arFunctor(pCell);
            }
        }
        return eResult;
    }
    void UpdateDistantLandBlending();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiLength;           // 0x10
};

class TES {
public:
    void ResumeMasterFileLoads();
    void UpdateFadeNodesForAttachedCells();
    TESObjectCELL* GetSkyCell() const;
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abForce, TESObjectCELL* apCell);
    void HideLoadingMenu(BGSLocation* apLocation, bool abUnk, float afUnk, bool abUnk2);
    void RemoveCellFromInteriorBuffer(TESObjectCELL* apCell);

    template <class F>
    BSContainer::ForEachResult ForEachCell(F& arFunctor) {
        if (pInteriorCell)
            return arFunctor(pInteriorCell);
        BSContainer::ForEachResult eResult = pGridCells->ForEachCell(arFunctor);
        if (eResult == BSContainer::Continue) {
            TESObjectCELL* pSky = GetSkyCell();
            if (pSky && pSky->IsAttached())
                eResult = arFunctor(pSky);
        }
        return eResult;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t pGridDistantA;
    GridCellArray* pGridCells;       // 0x18
    uint64_t pObjRoot;
    uint64_t pLODLandRoot;
    uint64_t pObjLODWaterRoot;
    uint64_t pObjLight;
    uint64_t pObjFog;
    uint64_t unk48;
    uint64_t unk50;
    TESObjectCELL* pInteriorCell;    // 0x58
};

namespace JobListManager { void Reset(); }
namespace SendHUDMessage { void ShowHUD(); }
namespace DeferredDeleter { void DeleteAll(); }
namespace TESObjectREFR_Events { void SendLoadGame(); }
namespace nsPipboyMenu { void ResetPipboyState(bool abUnk); }

class TESQuest {
public:
    static void PostLoadGame();
    void CalcKeepInstance();
};

class Main {
public:
    static void ForceUpdateTextures();
};

class ModelLoader {
public:
    void ClearUnusedModels(bool abUnk);
};




class BGSTerrainManager {
public:
    enum UPDATE_TYPE {
        UPDATE_LOAD = 2
    };
    void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abUnk);
};

class TESWorldSpace {
public:
    BGSTerrainManager* GetTerrainManager(bool abUnk);
};

struct CameraHolder {
    Block40 unk000;
    Block40 unk040;
    Block40 unk080;
    Block40 unk0c0;
    Block40 unk100;
    NiAVObject* pCameraRoot;     // 0x140
};

enum IO_TASK_PRIORITY {
    IO_PRIORITY_LOADGAME = 5
};

class IOManager {
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

class ProcessLists {
public:
    void RebuildActorsCloseToPlayer();
    void FixupCollisionForLandedFlyingActors();
};

struct LoadFlagsHolder {
    Block40 unk000;
    Block40 unk040;
    Block40 unk080;
    Block40 unk0c0;
    Block40 unk100;
    Block40 unk140;
    Block40 unk180;
    Block40 unk1c0;
    Block40 unk200;
    Block40 unk240;
    Block40 unk280;
    Block40 unk2c0;
    Block40 unk300;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t uiFlags;            // 0x360
};

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct WriteAccessScope {
    explicit WriteAccessScope(hknpThreadSafetyCheck* apCheck) : pCheck(apCheck) { pCheck->acquireWriteAccess(); }
    ~WriteAccessScope() { pCheck->releaseWriteAccess(); }
    hknpThreadSafetyCheck* pCheck;
};

class hknpBodyManager {
public:
    const hkArray<hknpBodyId, hkContainerHeapAllocator>& getActiveBodies();

    Block200 unk000;
    Block200 unk200;
    Block200 unk400;
    Block40 unk600;
    Block40 unk640;
};

class hknpWorld {
public:
    void commitAddBodies();

    uint64_t unk00;
    uint64_t unk08;
    hknpBodyManager m_bodyManager;               // 0x10
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class hknpBSWorld : public hknpWorld {
};

struct hknpEventHandlerInput {
    hknpWorld* m_world;
    uint64_t m_solverData;
    uint64_t m_commandWriter;
    uint64_t m_simulationThreadContext;
    uint64_t unk20;
};

struct hkCommand {
    enum PrimaryType {
        TYPE_PHYSICS_EVENTS = 3
    };
    hkCommand(PrimaryType aType, hkUint16 aSubType, int aiSizeInBytes) {
        m_sizeInBytes = hkUint16(aiSizeInBytes);
        m_filterBits = 0;
        m_primaryType = hkUint8(aType);
        m_secondaryType = aSubType;
    }
    hkUint16 m_sizeInBytes;      // 0x0
    hkUint8 m_filterBits;        // 0x2
    hkUint8 m_primaryType;       // 0x3
    hkUint16 m_secondaryType;    // 0x4
};

struct hknpEvent : public hkCommand {
    enum Type {
        BODY_ACTIVATION = 0xb
    };
    hknpEvent(Type aType, int aiSizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, hkUint16(aType), aiSizeInBytes) {}
};

struct hknpBodyActivationEvent : public hknpEvent {
    hknpBodyActivationEvent(hknpBodyId aId, bool abActivated) : hknpEvent(BODY_ACTIVATION, sizeof(hknpBodyActivationEvent)) {
        m_bodyId = aId;
        m_activated = abActivated;
    }
    hknpBodyId m_bodyId;     // 0x8
    hkBool m_activated;      // 0xc
};

namespace FOIslandActivationListener {
    void onBodyActivationEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
}

class bhkWorld {
public:
    virtual ~bhkWorld();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void Unk18(); virtual void Unk20(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
    virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Update(bool abUnk);

    static void SetDeltaTime(float afDelta, bool abUnk, bool abUnk2);

    hknpBSWorld* GetWorld() const { return pWorld; }

    uint64_t unk08;
    uint64_t spTaskQueue_m_pntr;
    uint64_t StepListenerA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spBehaviorInterface_m_pntr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpBSWorld* pWorld;     // 0x60
};

struct ExteriorCellSingleton {
    bhkWorld* pHavokWorld;
};

void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // the thread's Havok locking-disabled flag
extern __declspec(thread) void* CombatObjectSaveLoadManager_pInstance;

struct WorldWriteLocker {
    WorldWriteLocker(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(1) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            hknpBSWorld_markForWrite(pWorld);
        } else {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~WorldWriteLocker() {
        if (pWorld) {
            if (!iMode)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
    hknpBSWorld* pWorld;
    int iMode;
};


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        T* p = static_cast<T*>(QBuffer());
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    struct iterator : public BSTArrayIteratorBase {
        T* pCur;
        explicit iterator(T* ap) : pCur(ap) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(QBuffer())); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(QBuffer()) + size); }
};

class bhkCharProxyListener {
public:
    virtual ~bhkCharProxyListener();
    uint64_t unk08;
};

class bhkCharacterController : public NiRefObject {
public:
    void ClearPreviousStepCachedData();
};

class bhkCharProxyController : public bhkCharProxyListener, public bhkCharacterController {
public:
    void ClearOverlappingTriggers();
    static void GetProxies(BSScrapArray<NiPointer<bhkCharProxyController> >& arProxies);
};



class BSPathManager;
extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
extern char atexit_BSPathManager_QInstance_instance[];
void BSPathManager_ctor(BSPathManager* apThis);
void atexit_atonexit(void* apFunc);

class BSPathManager {
public:
    BSPathManager();
    ~BSPathManager();
    void Resume();

    static BSPathManager* QInstance()
    {
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0) {
            BSPathManager_QInstance_local_static_guard |= 1;
            BSPathManager_ctor(&BSPathManager_QInstance_instance);
            atexit_atonexit(atexit_BSPathManager_QInstance_instance);
        }
        return &BSPathManager_QInstance_instance;
    }

    uint64_t pImpl;
};



class NiObjectGarbage {
public:
    static void ClearAll(bool abUnk);
};

class TrapListenerBase {
public:
    virtual ~TrapListenerBase();
    uint64_t unk08;
};

class TrapListenerUpdater {
public:
    virtual void Update(float afDelta);
    uint64_t pZones;
};

class TESTrapListener : public TrapListenerBase, public TrapListenerUpdater {
public:
    static TESTrapListener* GetListener(TESObjectREFR* apRef);
    bool bUnk20;     // 0x20
};

class BGSStoryTeller {
public:
    void MakeSureStartUpQuestsRunning();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t ImmediateEventsA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t StoryEventQueueA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t QueuedStartQuestsA_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QuestsA;    // 0x58
};

class GameVM {
public:
    void EndSaveLoad();
};


namespace BGSWaterCollisionManager {
    class BGSWaterUpdateI {
    public:
        static void UpdateCameraInWater();
    };
}

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {};

struct BSTSetEntry {
    BGSLocation* value;
    BSTSetEntry* next;
};

extern BSTSetEntry BSTScatterTableKernel_deadbeef_BGSLocation_BSTSetKeyValuePolicy;   // the scatter tables' end-of-chain sentinel

template <class Traits>
class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
public:
    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    BSTSetEntry* pSentinel;
    uint64_t unk18;
    BSTSetEntry* pEntries;
};

struct BSTScatterTableHead {
    uint64_t unk00;
};

typedef BSTScatterTableTraits<BGSLocation*, BGSLocation*, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSLocation*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSLocation*, BGSLocation*, BSTSetKeyValuePolicy> >, 8> LocationSetTraits;

class LocationSet : public BSTScatterTableHead, public BSTScatterTableBase<LocationSetTraits> {
public:
    LocationSet() {
        uiCapacity = 0;
        uiFree = 0;
        uiGood = 0;
        pSentinel = &BSTScatterTableKernel_deadbeef_BGSLocation_BSTSetKeyValuePolicy;
        pEntries = 0;
    }

    static bool IsEmpty(const BSTSetEntry* apCur, const BSTSetEntry* apBound) {
        return apCur < apBound && apCur->next == 0;
    }

    struct iterator {
        BSTSetEntry* pCur;
        BSTSetEntry* pBound;
        iterator() : pCur(0), pBound(0) {}
        iterator(BSTSetEntry* apFirst, BSTSetEntry* apLast) : pCur(apFirst), pBound(apLast) {}
        void SkipEmpty() {
            while (IsEmpty(pCur, pBound)) {
                ++pCur;
            }
        }
        BGSLocation* operator*() const { return pCur->value; }
        iterator& operator++() {
            do {
                ++pCur;
            } while (IsEmpty(pCur, pBound));
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() {
        iterator it;
        if (pEntries) {
            it.pCur = pEntries;
            it.pBound = pEntries + uiCapacity;
            it.SkipEmpty();
        }
        return it;
    }

    iterator end() {
        iterator it;
        if (pEntries) {
            it.pCur = pEntries + uiCapacity;
            it.pBound = it.pCur;
        }
        if (!pEntries) {
            it.pCur = 0;
        }
        return it;
    }
};


typedef BSTScatterTableTraits<uint64_t, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint64_t>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> >, 8> CombatObjectMapTraits;

class CombatObjectMap : public BSTScatterTableHead, public BSTScatterTableBase<CombatObjectMapTraits> {
};

class CombatObjectSharedSaveLoadManager {
public:
    ~CombatObjectSharedSaveLoadManager() { CombatObjectSaveLoadManager_pInstance = 0; }

    uint64_t unk00;
    CombatObjectMap ObjectMap;   // 0x8
};

class BGSDismembermentManager {
public:
    void ProcessQueuedPostDismemberments();
    void ProcessQueuedDismemberments();
    bool HasQueuedDismemberments() const {
        const BGSDismembermentManager* pThis = this;
        return pThis->uiProcessedCount != pThis->uiQueuedCount;
    }

    Block1000 unk0000;
    Block1000 unk1000;
    Block1000 unk2000;
    Block1000 unk3000;
    Block1000 unk4000;
    Block1000 unk5000;
    Block1000 unk6000;
    Block1000 unk7000;
    Block200 unk8000;
    Block40 unk8200;
    Block40 unk8240;
    Block40 unk8280;
    volatile uint64_t uiQueuedCount;      // 0x82c0
    uint64_t unk82c8;
    uint64_t unk82d0;
    uint64_t unk82d8;
    uint64_t unk82e0;
    uint64_t unk82e8;
    uint64_t unk82f0;
    uint64_t unk82f8;
    uint64_t StateRing_ProcessCursor;
    uint64_t unk8308;
    uint64_t unk8310;
    uint64_t unk8318;
    uint64_t unk8320;
    uint64_t unk8328;
    uint64_t unk8330;
    uint64_t unk8338;
    volatile uint64_t uiProcessedCount;   // 0x8340
};

namespace BSGraphics {
    class Renderer {
    public:
        void UpdatePendingBufferStatus();
    };
    extern Renderer gRenderer;
}

void BSGraphics_Renderer_Lock(BSGraphics::Renderer* apRenderer);
void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* apRenderer);


struct EndLoadGameEvent {
};

class SaveLoadMessageTypeEvent {
public:
    SaveLoadMessageTypeEvent(int aiType, bool abUnk) : iType(aiType), bUnk04(abUnk) {}
    int iType;
    bool bUnk04;
};

template <>
class BSTEventSource<EndLoadGameEvent> {
public:
    void Notify(const EndLoadGameEvent& arEvent);
    uint64_t unk00;
};

template <>
class BSTEventSource<SaveLoadMessageTypeEvent> {
public:
    void Notify(const SaveLoadMessageTypeEvent& arEvent);
    uint64_t unk00;
};

class BSTGlobalEvent {
public:
    template <class T>
    class EventSource {
    public:
        EventSource(void* apGlobalEvent);
        virtual ~EventSource();
        uint64_t unk08;
        BSTEventSource<T> Source;    // 0x10
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t EventSources;       // 0x10
};

extern TES* tes;
extern NiPointer<PlayerCharacter> pPlayer;

extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern BGSGrassManager* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern CameraHolder* Main_spWorldRoot;
extern IOManager* pIOManager_2;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern LoadFlagsHolder* pSaveLoadGame;
extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern DynamicNavmesh* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern ShadowSceneNode* BSShaderManager_St;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern CombatObjectSharedSaveLoadManager* BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager;
extern bool TaskQueueInterface_bActive;
extern BGSDismembermentManager* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<EndLoadGameEvent>* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent[];
extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent[];

void PlayerCharacter_OnLoadGameCompleted(PlayerCharacter* apPlayer);
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* apRef);
BGSLocation* TESObjectREFR_GetCurrentLocation(const TESObjectREFR* apRef);
void LoadGameCleanUp();
BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>* TES_QTransitionCellA();

struct CollectLocationsFunctor;
BSContainer::ForEachResult BGSSaveLoadManager_lambda_79152dff_operator_call(const CollectLocationsFunctor* apFunctor, TESObjectCELL* apCell);

struct CollectLocationsFunctor {
    LocationSet* pLocations;
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return BGSSaveLoadManager_lambda_79152dff_operator_call(this, apCell); }
};

struct ReferenceVisitor {
};

BSContainer::ForEachResult TESObjectCELL_ForEachReference_lambda_50a8b7ee(TESObjectCELL* apCell, const ReferenceVisitor& arVisitor);

struct VisitCellReferences {
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return TESObjectCELL_ForEachReference_lambda_50a8b7ee(apCell, kVisitor); }
    ReferenceVisitor kVisitor;
};

inline BSTGlobalEvent::EventSource<EndLoadGameEvent>* GetEndLoadGameEventSource() {
    if (!BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent)
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent) BSTGlobalEvent::EventSource<EndLoadGameEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSources);
    return BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;
}

inline BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* GetSaveLoadMessageTypeEventSource() {
    if (!BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent)
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent) BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSources);
    return BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
}

class BGSSaveLoadManager {
protected:
    void EndLoadGame();
};

// src: PC_PDB_2019 0x140cf2330
void BGSSaveLoadManager::EndLoadGame()
{
    PlayerCharacter_OnLoadGameCompleted(pPlayer);
    JobListManager::Reset();
    SendHUDMessage::ShowHUD();
    TESQuest::PostLoadGame();
    tes->ResumeMasterFileLoads();
    BSTSingletonSDMBase_pinstanceS_ModelLoader->ClearUnusedModels(true);
    BSTSingletonSDMBase_pinstanceS_BGSGrassManager->ProcessAttachQueue();
    TESObjectCELL::PerformQueuedChildAttaches();
    tes->UpdateFadeNodesForAttachedCells();
    Main::ForceUpdateTextures();
    tes->pGridCells->UpdateDistantLandBlending();
    BSTSingletonSDMBase_pinstanceS_VATS->ClearCommandList();

    LocationSet loadlocations;
    TES* pTES = tes;
    TESObjectCELL* pInterior = pTES->pInteriorCell;
    CollectLocationsFunctor collect = { &loadlocations };
    if (pInterior) {
        collect(pInterior);
    } else if (pTES->pGridCells->ForEachCell(collect) == BSContainer::Continue) {
        TESObjectCELL* pSky = pTES->GetSkyCell();
        if (pSky && pSky->IsAttached())
            collect(pSky);
    }
    for (BGSLocation* pLocation : loadlocations) {
        pLocation->HandleLocationLoad();
    }

    TESWorldSpace* pWorldSpace = TESObjectREFR_GetWorldSpace(pPlayer);
    if (pWorldSpace) {
        TESObjectCELL::SkipVisibleDistantFadeForLoadedCells();
        pWorldSpace->GetTerrainManager(false)->Update(Main_spWorldRoot->pCameraRoot->m_kWorld.m_Translate, BGSTerrainManager::UPDATE_LOAD, false);
        tes->UpdateCurrentGridCell(pPlayer->data.Location, true, 0);
    }
    pIOManager_2->LoadQueuedPriority(IO_PRIORITY_LOADGAME);
    tes->HideLoadingMenu(TESObjectREFR_GetCurrentLocation(pPlayer), false, -1.0f, false);
    BSTSingletonSDMBase_pinstanceS_ProcessLists->RebuildActorsCloseToPlayer();
    pSaveLoadGame->uiFlags &= ~0x40u;

    bhkWorld* pHavokWorld;
    TESObjectCELL* pParentCell = pPlayer->pParentCell;
    if (pParentCell && pParentCell->IsInterior())
        pHavokWorld = pParentCell->GetHavokWorld();
    else
        pHavokWorld = BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pHavokWorld;

    if (pHavokWorld) {
        if (pHavokWorld->GetWorld()) {
            WorldWriteLocker lock(pHavokWorld->GetWorld());
            VisitCellReferences visit;
            // the same cell walk with the reference visitor
            tes->ForEachCell(visit);

            {
                BSScrapArray<NiPointer<bhkCharProxyController> > proxyA;
                bhkCharProxyController::GetProxies(proxyA);
                for (NiPointer<bhkCharProxyController> spProxy : proxyA) {
                    if (spProxy) {
                        spProxy->ClearOverlappingTriggers();
                        spProxy->ClearPreviousStepCachedData();
                    }
                }
            }

            pHavokWorld->GetWorld()->commitAddBodies();
        }

        bhkWorld::SetDeltaTime(1.0f / 30.0f, false, false);
        pHavokWorld->Update(false);

        hknpWorld* pWorld = pHavokWorld->GetWorld();
        hknpEventHandlerInput eventInput;
        eventInput.m_world = pWorld;
        const hkArray<hknpBodyId, hkContainerHeapAllocator>* pActiveBodies;
        {
            WriteAccessScope access(&pWorld->m_threadSafetyCheck);
            pActiveBodies = &pWorld->m_bodyManager.getActiveBodies();
        }
        const hkArray<hknpBodyId, hkContainerHeapAllocator>& activeBodies = *pActiveBodies;
        for (const hknpBodyId& bodyId : activeBodies) {
            hknpBodyActivationEvent activationEvent(bodyId, true);
            FOIslandActivationListener::onBodyActivationEvent(eventInput, activationEvent);
        }
    }

    BSTSingletonSDMBase_pinstanceS_DynamicNavmesh->ForceUpdate();
    BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->ForceUpdateAllObstacles();
    BSPathManager::QInstance()->Resume();
    BSTSingletonSDMBase_pinstanceS_CombatManager->EndLoadGame();
    DeferredDeleter::DeleteAll();
    BSShaderManager_St->ProcessQueuedLights(0);
    NiObjectGarbage::ClearAll(false);
    BSTSingletonSDMBase_pinstanceS_ProcessLists->FixupCollisionForLandedFlyingActors();

    TESTrapListener* pTrapListener = TESTrapListener::GetListener(pPlayer);
    if (pTrapListener) {
        pTrapListener->bUnk20 = true;
        pTrapListener->Update(0.0f);
    }

    BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->MakeSureStartUpQuestsRunning();
    BSTSingletonSDMBase_pinstanceS_GameVM->EndSaveLoad();
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EndSaveLoad();
    LoadGameCleanUp();
    TESObjectREFR_Events::SendLoadGame();

    BGSStoryTeller* pStoryTeller = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
    for (uint32_t i = 0; i < pStoryTeller->QuestsA.size; ++i) {
        static_cast<TESQuest**>(pStoryTeller->QuestsA.data)[i]->CalcKeepInstance();
    }

    BGSWaterCollisionManager::BGSWaterUpdateI::UpdateCameraInWater();

    if (BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager) {
        BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager->~CombatObjectSharedSaveLoadManager();
        BSTSingletonSDMBase_pinstanceS_CombatObjectSharedSaveLoadManager = 0;
    }

    BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>* pPreloaded = TES_QTransitionCellA();
    for (uint32_t i = 0; i < pPreloaded->size; ++i) {
        TESObjectCELL* pCell = static_cast<TESObjectCELL**>(pPreloaded->data)[i];
        if (pCell && !pCell->pExtraList->GetTransCellCount()) {
            tes->RemoveCellFromInteriorBuffer(static_cast<TESObjectCELL**>(pPreloaded->data)[i]);
            --i;
        }
    }

    TaskQueueInterface_bActive = true;
    nsPipboyMenu::ResetPipboyState(false);
    while (BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager->HasQueuedDismemberments()) {
        BSGraphics_Renderer_Lock(&BSGraphics::gRenderer);
        BSGraphics::gRenderer.UpdatePendingBufferStatus();
        BSGraphics_Renderer_Unlock(&BSGraphics::gRenderer);
        BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager->ProcessQueuedPostDismemberments();
        BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager->ProcessQueuedDismemberments();
    }

    GetEndLoadGameEventSource()->Source.Notify(EndLoadGameEvent());
    GetSaveLoadMessageTypeEventSource()->Source.Notify(SaveLoadMessageTypeEvent(4, true));
}