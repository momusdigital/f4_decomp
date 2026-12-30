#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>
#include <limits.h>
#include "types/GridCellArray.h"

class NiNode;
class TESObjectCELL;
class NiDirectionalLight : public NiRefObject { };
class NiFogProperty;
class NiTexture : public NiRefObject { };
class QueuedFile : public NiRefObject { };
class ImageSpaceModifierInstance : public NiRefObject { };
class TESActorBase;
class TESWorldSpace;
class TESRegion;
class NavMeshInfoMap;
class GridDistantArray;
class bhkNPCollisionObject;
class bhkNPCollisionObjectBase;
namespace bhkWorldNS {
struct ObjectRecData;
}
// The callback slots hold TESObjectREFR::TransChangeCallback and TESObjectREFR::FilteredAddObject.
extern void TESObjectREFR_TransChangeCallback(bhkNPCollisionObjectBase*, unsigned);
extern void TESObjectREFR_FilteredAddObject(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&);
namespace BSResource {
namespace Archive2 {
    class StreamOpenedEvent;
}
}
struct PositionPlayerEvent;
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p = 0)
    {
        if (p)
            p->IncRefCount();
        m_pObject = p;
    }
    NiPointer(const NiPointer& rhs)
        : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    NiPointer& operator=(T* p)
    {
        T* old = m_pObject;
        if (old != p) {
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
class Sun {
public:
    char skyObject[0x38];
    NiDirectionalLight* spLight;
};
class Sky {
public:
    char skyState[0x80];
    Sun* pSun;
    NiFogProperty* GetFog() const;
};
class LoadedAreaBound : public NiRefObject {
public:
    char bounds[0x40];
    LoadedAreaBound();
    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }
};
class IOManager {
public:
    char ioState[0x1480];
    IOManager();
    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};
class ModelLoader {
public:
    ModelLoader();
};
class TESDataHandler {
public:
    TESDataHandler();
    bool BuildFileList(const char*);
};
class BGSSaveLoadGame {
public:
    static void Create();
};
class ExteriorCellLoader {
public:
    static void Initialize();
};
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<GameSettingCollection> fDebrisMaxVelocity;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<INISettingCollection> fMaxPickTime;
extern SettingT<INISettingCollection> fMaxPickTimeVATS;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<GameSettingCollection> fPhysicsDamage1Mass;
extern SettingT<INISettingCollection> fFadeInThreshold;
extern SettingT<INISettingCollection> fFadeOutThreshold;
extern SettingT<INISettingCollection> fFadeInTime;
extern SettingT<INISettingCollection> fFadeOutTime;
extern SettingT<INISettingCollection> fDistanceMultiplier;
extern IOManager* pIOManager_2;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern char BSTSingletonSDMOpStaticBuffer_ModelLoader_QBuffer_cBuffer[], BSTSingletonSDMOpStaticBuffer_TESDataHandler_QBuffer_cBuffer[];
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
public:
    unsigned previous;
    MemoryContext(unsigned context)
        : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~MemoryContext() { etMemContextS = previous; }
};
template <class A, class B> struct BSTTuple {
    A first;
    B second;
};
class ActiveModifierList : public BSSimpleList<NiPointer<ImageSpaceModifierInstance>> {
public:
    ActiveModifierList() { m_pkNext = 0; }
};
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~TES();
    struct ParticleObjectCache;
    TES(const char* apPathname, NiNode* apRoot, NiNode* apLODLandRoot, Sky* apSky,
        NiNode* apLODWaterRoot);
    static void InitFadeOutMultipliers();
    static void RangedNodeVisibilityChangedCB(NiNode*, bool);
    void InitGridCellArray(bool);
    void InitExteriorBuffer();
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
    ActiveModifierList listActiveImageSpaceModifiers;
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
    BSTArray<BSTTuple<TESActorBase*, unsigned short>, BSTArrayHeapAllocator> DeadCount;
    NiPointer<QueuedFile> spPreloadedAddonNodes;
    NiPointer<NiTexture> BloodDecalPreload1;
    NiPointer<QueuedFile> spPreloadedForms;
    NiPointer<QueuedFile> spPreloadedDefaultModels;
    TES::ParticleObjectCache* pParticleCacheHead;
    unsigned int iPlaceableWaterCount;
    NavMeshInfoMap* pNavMeshInfoMap;
    NiPointer<LoadedAreaBound> spLoadedAreaBound;
};
extern void BSResource_RegisterArchiveStreamOpenedEventSink(BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*);
extern unsigned NiObjectNET_ms_eCopyType;
static unsigned preloadCells;  // preloadCells
extern void (*bhkWorld_pRecFunctionA)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&);
extern void (*bhkNPCollisionObjectBase_pTransChangeFunc)(bhkNPCollisionObjectBase*, unsigned);
extern void (*BSRangeNode_pVisibilityChangedCB)(NiNode*, bool);
extern bool bhkWorld_bAddBipedWhenKeyframed;
extern float bhkWorld_fDebrisMaxVelocity, bhkWorld_fDebrisMinExtent, bhkWorld_fMaxPickTime, bhkWorld_fMaxPickTimeVATS;
extern float bhkCharacterController_fMoveLimitMass, bhkCharacterController_fMultipleStepSpeedSquared, bhkCharacterController_fMinHurtfulMass;
extern const float real_bf800000;

extern float BSFadeNode_pfFadeOutMultiplierA_6, BSFadeNode_pfFadeOutMultiplierA_7, BSFadeNode_fFadeInAlphaThreshold, BSFadeNode_fFadeOutAlphaThreshold, BSFadeNode_fFadeInTime, BSFadeNode_fFadeOutTime,
    BSFadeNode_fDistanceMultiplier;
inline void* operator new[](size_t size) throw()
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x1400f4700
TES::TES(
    const char* apPathname, NiNode* apRoot, NiNode* apLODLandRoot, Sky* apSky, NiNode* apLODWaterRoot)
    : pGridDistantA()
    , pGridCellA()
    , pObjRoot()
    , pLODLandRoot()
    , pObjLODWaterRoot()
    , pObjLight()
    , pObjFog()
    , iCurrentGridX()
    , iCurrentGridY()
    , iCurrentQueuedX()
    , iCurrentQueuedY()
    , pInteriorCell()
    , pInteriorBuffer()
    , pExteriorBuffer()
    , iTempInteriorBufferSize()
    , iTempExteriorBufferSize()
    , iSaveGridX()
    , iSaveGridY()
    , pfnTACCallbackFunc()
    , pTACCallbackData()
    , pTACRegionFilter()
    , pSky()
    , listActiveImageSpaceModifiers()
    , iTotalToLoad()
    , iLoaded()
    , CellCaptureStartTime()
    , bDisablePercentageUpdate()
    , bShowLANDborders()
    , bFadeWhenLoading()
    , bForceUpdateMultiBoundExterior()
    , bCollisionBoxes()
    , bRunningCellTests()
    , bRunningCellTests2()
    , bRunningGraphicsTests()
    , bRunningCellListGraphicsTests()
    , bRunningSubmergedObjectTest()
    , bAllowUnusedPurge()
    , fCell_delta_x()
    , fCell_delta_y()
    , pWorldSpace()
    , DeadCount()
    , spPreloadedAddonNodes()
    , BloodDecalPreload1()
    , spPreloadedForms()
    , spPreloadedDefaultModels()
    , pParticleCacheHead()
    , iPlaceableWaterCount()
    , pNavMeshInfoMap()
    , spLoadedAreaBound()
{
    MemoryContext worldContext(0x56);
    BSResource_RegisterArchiveStreamOpenedEventSink(this);
    bhkWorld_pRecFunctionA = &TESObjectREFR_FilteredAddObject;
    NiObjectNET_ms_eCopyType = 1;
    bhkWorld_fDebrisMaxVelocity = fDebrisMaxVelocity.uValue.f;
    bhkWorld_fDebrisMinExtent = fDebrisMinExtent.uValue.f;
    bhkWorld_fMaxPickTime = fMaxPickTime.uValue.f;
    bhkWorld_fMaxPickTimeVATS = fMaxPickTimeVATS.uValue.f;
    bhkWorld_bAddBipedWhenKeyframed = bAddBipedWhenKeyframed.uValue.b;
    bhkCharacterController_fMoveLimitMass = fHavokMoveLimitMass.uValue.f;
    bhkCharacterController_fMultipleStepSpeedSquared = fCharacterControllerMultipleStepSpeed.uValue.f
        * fCharacterControllerMultipleStepSpeed.uValue.f;
    bhkCharacterController_fMinHurtfulMass = fPhysicsDamage1Mass.uValue.f;
    InitFadeOutMultipliers();
    BSFadeNode_pfFadeOutMultiplierA_6 = 0.f;
    BSFadeNode_pfFadeOutMultiplierA_7 = real_bf800000;
    bhkNPCollisionObjectBase_pTransChangeFunc = &TESObjectREFR_TransChangeCallback;
    BSFadeNode_fFadeOutAlphaThreshold = fFadeOutThreshold.uValue.f;
    BSFadeNode_fFadeInAlphaThreshold = fFadeInThreshold.uValue.f;
    BSFadeNode_fFadeInTime = fFadeInTime.uValue.f;
    BSFadeNode_fFadeOutTime = fFadeOutTime.uValue.f;
    BSFadeNode_fDistanceMultiplier = fDistanceMultiplier.uValue.f;
    InitGridCellArray(true);
    {
        MemoryContext loaderContext(0xe);
        ExteriorCellLoader::Initialize();
        pIOManager_2 = new IOManager();
        if (!BSTSingletonSDMBase_pinstanceS_ModelLoader)
            BSTSingletonSDMBase_pinstanceS_ModelLoader = new (BSTSingletonSDMOpStaticBuffer_ModelLoader_QBuffer_cBuffer) ModelLoader();
    }
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        BSTSingletonSDMBase_pinstanceS_TESDataHandler = new (BSTSingletonSDMOpStaticBuffer_TESDataHandler_QBuffer_cBuffer) TESDataHandler();
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->BuildFileList(apPathname);
    BGSSaveLoadGame::Create();
    if (iInteriorBufferSize.uValue.i < 1u)
        iInteriorBufferSize.uValue.i = 1;
    if (iInteriorBufferSize.uValue.i) {
        pInteriorBuffer = new TESObjectCELL*[static_cast<unsigned>(iInteriorBufferSize.uValue.i)];
        InitExteriorBuffer();
        for (unsigned i = 0; i < (unsigned)iInteriorBufferSize.uValue.i; ++i)
            pInteriorBuffer[i] = 0;
    }
    iTempInteriorBufferSize = iTempExteriorBufferSize = 0;
    iCurrentGridX = INT_MAX;
    iCurrentGridY = INT_MAX;
    iCurrentQueuedX = INT_MAX;
    iCurrentQueuedY = INT_MAX;
    iSaveGridX = INT_MAX;
    iSaveGridY = INT_MAX;
    pObjRoot = apRoot;
    pLODLandRoot = apLODLandRoot;
    pObjLODWaterRoot = apLODWaterRoot;
    pSky = apSky;
    pObjLight = pSky && pSky->pSun ? NiPointer<NiDirectionalLight>(pSky->pSun->spLight)
                                   : NiPointer<NiDirectionalLight>();
    pObjFog = pSky ? pSky->GetFog() : 0;
    pWorldSpace = 0;
    pParticleCacheHead = 0;
    bFadeWhenLoading = true;
    const unsigned gridCount = uGridsToLoad.uValue.u * uGridsToLoad.uValue.u;
    bShowLANDborders = false;
    bRunningCellTests = bRunningCellTests2 = false;
    bAllowUnusedPurge = true;

    pNavMeshInfoMap = 0;
    preloadCells = preloadCells < gridCount ? gridCount : preloadCells;
    BSRangeNode_pVisibilityChangedCB = &TES::RangedNodeVisibilityChangedCB;
    spLoadedAreaBound = new LoadedAreaBound();
    pTACRegionFilter = 0;
}
