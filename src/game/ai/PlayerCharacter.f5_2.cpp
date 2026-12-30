// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include <new>
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSingletonImplicit.h"
#include "BSTSingletonSDM.h"
#include "AITimeStamp.h"
#include "OBJ_REFR.h"
#include <float.h>
#include <intrin.h>
#include <windows.h>
#include "NiPointer.h"
#include "Actor.h"
#include "NiPoint2.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include <math.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new.h>
#include "NiRefObject.h"
#include "NiPoint4.h"
#include <DirectXMath.h>
#include "NiTransform.h"
#include <xmmintrin.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/ProcessLists.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "IMovementInterface.h"
#include "IMovementState.h"
#include "ActorState.h"
#include "shared/BGSEquipIndex.h"
#include "shared/TESCamera.h"
#include "types/BGSGrassManager.h"
#include "types/BGSLocation.h"
#include "types/BGSStoryTeller.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSKeyword.h"
#include "types/TESObjectCELL.h"
#include "types/BSInputEnableManager.h"
#include "types/BGSAction.h"
#include "types/BGSCameraPathManager.h"
#include "types/BGSCameraPath.h"
#include "types/BipedAnim.h"
#include "types/VATS.h"
#include "types/TaskQueueInterface.h"
#include "types/BSLight.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/PTYPE.h"

// @f4 0x140e9ac60  game/ai/PlayerCharacter.cpp:1449
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("VSLOT")
namespace ns_PlayerCharacter_HandlePositionPlayerRequest {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

#define VSLOT(n) virtual void VirtualSlot##n();

class Actor;
class ActorPackage;
class AIProcess;
class BGSKeyword;
class BGSSaveLoadManager;
class BSAnimationGraphManager;
class DoorTeleportData;
class ExtraDataList;
class IOManager;
class Pathing;
class PathingLockData;
class PlayerCharacter;
class ProcessLists;
class TES;
class TESObjectCELL;
class TESPackage;
class TESWaterSystem;
class TESWorldSpace;
struct BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace BSJobs { class JobList; }
template <class T> class BSTEventSource;
template <class T, class Manager> class BSPointerHandleManagerInterface;

enum DifficultyLevel
{
    DifficultyLevelUnknown6 = 6
};

enum PACK_MAX_SPEED
{
    PACK_MAX_SPEED_UNKNOWN = 0
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_UNKNOWN5 = 5
};

enum MEM_CONTEXT
{
    MC_HAVOK = 50
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;
extern uint32_t iFlyMountedFastTravelPreferredSpeed_uValue_str;
extern float real_7f7fffff;
extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& rhs)
    {
        this->iBits = rhs.iBits;
        return *this;
    }
    BSPointerHandle& operator=(const Handle& rhs)
    {
        this->iBits = rhs.iBits;
        return *this;
    }
    bool operator!=(const Handle& rhs) const
    {
        return this->iBits != rhs.iBits;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        Policy<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    template <class T>
    void VisitActiveGraph(const T& arFunctorC) const;
};

namespace BShkbUtils
{
    struct GraphInspectionConfiguration
    {
        GraphInspectionConfiguration() :
            fOffsetTime(0.0f),
            bCheckClips(false),
            bCheckStateMachines(false),
            bUpdateBehavior(false),
            bRecurseAllBlenderChildren(false),
            bCheckModifiers(false),
            bInitiallyInactive(false),
            bCheckAllMSGChildren(false),
            bActivateWhileRecursing(false),
            bRestoring(false)
        {}

        float fOffsetTime;
        bool bCheckClips;
        bool bCheckStateMachines;
        bool bUpdateBehavior;
        bool bRecurseAllBlenderChildren;
        bool bCheckModifiers;
        bool bInitiallyInactive;
        bool bCheckAllMSGChildren;
        bool bActivateWhileRecursing;
        bool bRestoring;
    };
}

namespace
{
    inline float FloatTrim(float afVal)
    {
        return static_cast<float>(static_cast<int>(afVal));
    }

    inline float FloatFloor(float afVal)
    {
        float fTrim = FloatTrim(afVal);
        if (afVal - fTrim < 0.0f)
            return fTrim - 1.0f;
        return fTrim;
    }

    inline int FloatToIntFloor(float afVal)
    {
        return static_cast<int>(FloatFloor(afVal));
    }

    inline int WorldToCellCoord(float afVal)
    {
        return FloatToIntFloor(afVal) >> 12;
    }

    inline float CellToWorldCoord(short asCoord)
    {
        return static_cast<float>(static_cast<int>(asCoord) << 12);
    }

    inline void BSSleep(unsigned long auiMilliseconds)
    {
        Sleep(auiMilliseconds);
    }

    template <class T>
    inline T* GetFormAsTypeChecked(TESForm* apForm)
    {
        return (apForm && apForm->cFormType == T::eFormType) ? static_cast<T*>(apForm) : 0;
    }

    struct ResetGraphJigglerModifiersFunctor
    {
        ResetGraphJigglerModifiersFunctor() : JigglerInspectionConfig()
        {
            JigglerInspectionConfig.bCheckModifiers = true;
        }

        BShkbUtils::GraphInspectionConfiguration JigglerInspectionConfig;
    };

    void ClearAllWaterEffects();
}

namespace AnimationSystemUtils
{
    template <class T>
    struct VisithkbGraphFunctor
    {
        VisithkbGraphFunctor(T& arFunctor) : rFunctor(arFunctor) {}

        T& rFunctor;
    };
}

extern uint32_t S64_PlayerCharacter;
extern ResetGraphJigglerModifiersFunctor resetJigglerFunc;
extern AnimationSystemUtils::VisithkbGraphFunctor<ResetGraphJigglerModifiersFunctor> visithkbJigglerFunctor;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
protected:
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arGraphManager) const;
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arGraphManager) const
    {
        return GetAnimationGraphManagerImpl(arGraphManager);
    }

    template <class T>
    void VisitActiveGraph(T& arFunctor)
    {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (GetAnimationGraphManager(spmanager))
            spmanager->VisitActiveGraph(arFunctor);
    }
};

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);

    BSSpinLock mLock;
    uint8_t NotifyAnimationGraphImpl[0x50];
};

struct PositionPlayerEvent
{
    enum EVENT_TYPE
    {
        PRE_POSITION_PLAYER = 0,
        POSITION_PLAYER_PRE_UPDATE_PACKAGES = 1,
        POSITION_PLAYER_POST_UPDATE_PACKAGES = 2,
        POST_POSITION_PLAYER = 3,
        FINISH_POSITION_PLAYER = 4
    };

    PositionPlayerEvent(EVENT_TYPE aeType, bool abNoLoadScreen)
        : eType(aeType)
        , bNoLoadScreen(abNoLoadScreen)
    {
    }

    EVENT_TYPE eType;
    bool bNoLoadScreen;
};

class BGSKeyword : public TESForm
{
public:
    static const unsigned char eFormType = 4;
};

class bhkWorld;
class hknpBSWorld;

class TESObjectCELL : public TESForm
{
public:
    BGSLocation* GetLocation();
    int GetDataX() const;
    int GetDataY() const;
    bhkWorld* GetbhkWorld() const;
    static void PerformQueuedChildAttaches();

    bool GetInterior() const { return (cCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return GetInterior() ? 0 : pWorldSpace; }

    uint8_t unknown020[0x20];
    unsigned short cCellFlags;
    uint8_t unknown042[0x86];
    TESWorldSpace* pWorldSpace;
};

class BGSTerrainManager
{
public:
    enum UPDATE_TYPE
    {
        NONE = 0,
        PARTIAL = 1,
        FULL = 2,
        CELL_GRID_SHIFT = 3
    };

    void Update(const NiPoint3& arPos, const UPDATE_TYPE& aeUpdateType, bool abForce);
};

class TESWorldSpace : public TESForm
{
public:
    bool IsCoordValidForFixedWorld(const NiPoint3& arCoord) const;
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& arCoord) const;
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arCoord) const;
    BGSTerrainManager* GetTerrainManager(bool abCreateIfNull);
    short QFixedCenterX() const { return sFixedCenterX; }
    short QFixedCenterY() const { return sFixedCenterY; }

    uint8_t unknown020[0x6e];
    short sFixedCenterX;
    short sFixedCenterY;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;

    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;
    bool IsFurniture() const;
    BGSLocation* GetCurrentLocation() const;
    TESWorldSpace* GetWorldSpace() const;
    void ReenableInputForPlayer();

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    void SetLocationOnReferenceSimple(const NiPoint3A& arLocation) { data.Location = arLocation; }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint8_t unknown0f0[0x10];
    ExtraDataList* spExtraList;
    uint8_t unknown108[0x8];
};

class DoorTeleportData
{
public:
    TESWorldSpace* GetTeleportWorldSpace();
    const NiPoint3& GetTeleportPosition();
    TESObjectCELL* GetTeleportCell();
};

class ActorPackage
{
public:
    void ResetFlagsFromBasePackage();
    void SetUseMaxSpeed() { iModifiedPackageFlag |= 0x2000; }

    uint8_t unknown000[0x24];
    unsigned int iModifiedPackageFlag;
};

class TESPackage
{
public:
    void SetMaxSpeed(PACK_MAX_SPEED aeSpeed); // TESPackage::SetMaxSpeed (src: PC_PDB_2019 0x140718fd0)
    void SetUseMaxSpeed() { uiPackFlags |= 0x2000; }
    void SetFlyProceduralFastTravelLand() { usPackFlags2 |= 0x4000; }

    uint8_t unknown000[0x20];
    unsigned int uiPackFlags;
    uint8_t unknown024[0x6];
    unsigned short usPackFlags2;
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
    TESPackage* GetPackageThatIsRunning(); // AIProcess::GetPackageThatIsRunning (src: PC_PDB_2019 0x140e2a710)
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahFurniture);
    bool CalculateFurnitureEntryPointandAnimation(Actor& arActor, bool abInstant);
    unsigned int GetFurnitureIndex() const;
    void ClearQueueofGreetings();
};

class Actor : public TESObjectREFR
{
public:
    VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150)
    VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160)
    VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170)
    VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179) VSLOT(180)
    VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190)
    VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199) VSLOT(200)
    VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204)
    virtual bool PutActorInChairBedQuick(TESObjectREFR* apFurniture, unsigned int auiIndex);
    VSLOT(206) VSLOT(207) VSLOT(208) VSLOT(209) VSLOT(210) VSLOT(211) VSLOT(212) VSLOT(213) VSLOT(214) VSLOT(215)
    VSLOT(216) VSLOT(217) VSLOT(218) VSLOT(219) VSLOT(220) VSLOT(221) VSLOT(222) VSLOT(223) VSLOT(224) VSLOT(225)
    VSLOT(226) VSLOT(227) VSLOT(228) VSLOT(229) VSLOT(230) VSLOT(231) VSLOT(232) VSLOT(233) VSLOT(234) VSLOT(235)
    VSLOT(236) VSLOT(237) VSLOT(238) VSLOT(239) VSLOT(240) VSLOT(241) VSLOT(242) VSLOT(243) VSLOT(244) VSLOT(245)
    VSLOT(246) VSLOT(247) VSLOT(248)
    virtual void InitiateGetUpPackage();

    bool IsOnMount() const;
    bool GetMount(NiPointer<Actor>& arspMount) const;
    bool ReserveFurniture(TESObjectREFR* apFurniture);
    void InitiateLandingPackage(TESObjectREFR* apDest, bool abFirst, bool abSecond, bool abThird, const bool abFourth);
    void StopInteractingQuick(bool abFirst, bool abSecond, bool abThird);
    void ClearAttackStates();

    bool IsInFlyMoveState() const { return (uiActorState & 0x1c000) == 0x8000; }
    AIProcess* GetCurrentAIProcess() const { return pCurrentProcess; }

    uint8_t unknown110[0x20];
    unsigned int uiActorState;
    uint8_t unknown134[0x300 - 0x134];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x490 - 0x308];
};

struct PLAYER_TARGET_LOC
{
    friend class PlayerCharacter;
private:
    void Reset()
    {
        pWorld = 0;
        pInterior = 0;
        pTransitionTel = 0;
        Location = NiPoint3::ZERO;
        Angle = NiPoint3::ZERO;
        pWalkThroughDoor = 0;
        pfnArrivalFunc = 0;
        iArrivalFuncData = 0;
        hFurnitureRef = BSUntypedPointerHandle_21_5_hNull;
        hFastTravelMarker = BSUntypedPointerHandle_21_5_hNull;
        fFastTravelDist = 0.0f;
        bResetWeather = false;
        bAllowAutoSave = true;
        bSkyTransition = false;
        bIsValid = false;
        bPreventLoadMenu = false;
    }
public:
    PLAYER_TARGET_LOC() :
        pWorld(0),
        pInterior(0),
        pTransitionTel(0),
        Location(NiPoint3::ZERO),
        Angle(NiPoint3::ZERO),
        pWalkThroughDoor(0),
        pfnArrivalFunc(0),
        iArrivalFuncData(0),
        hFurnitureRef(),
        hFastTravelMarker(),
        fFastTravelDist(0.0f),
        bResetWeather(false),
        bAllowAutoSave(true),
        bPreventLoadMenu(false),
        bSkyTransition(false),
        bIsValid(false)
    {
        hFurnitureRef = BSUntypedPointerHandle_21_5_hNull;
        hFastTravelMarker = BSUntypedPointerHandle_21_5_hNull;
    }

    bool QIsValid() const { return bIsValid; }

    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    void (*pfnArrivalFunc)(int64_t);
    int64_t iArrivalFuncData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingLockData : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingLockData();
};

class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abRespectMinUse);
    virtual ~PathingLockData();

    uint8_t EventSuccessfullyProcessed[0x38];
};

class BSPathing
{
public:
    enum DOOR_LOCK_DISPOSITION
    {
        DOOR_LOCK_DISPOSITION_UNKNOWN0 = 0
    };
};

class Pathing : public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    float ComputeTeleportDoorPathLength(const BSPathingLocation& arFromLocation, const BSPathingLocation& arToLocation, float afMaxLength, BSPathingLockData* apLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition);
};

class Sky
{
public:
    void Update(float afDelta);
    void StartSkyBlend();
    void ForceNextRoom() { uiFlags |= 0x100; }

    uint8_t unknown000[0x394];
    unsigned int uiFlags;
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abFlag);
    bool AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiX, int aiY);
    void ShowLoadingMenu(BGSLocation* apLocation, bool abFirst, bool abSecond);
    void HideLoadingMenu(BGSLocation* apLocation, bool abFirst, float afFade, bool abSecond);
    void ClearAllCells(bool abFirst, bool abSecond);
    void PreloadWorld(TESWorldSpace* apWorldSpace, int aiX, int aiY, bool abFlag);
    void PreloadInterior(TESObjectCELL* apCell);
    void UpdateFadeNodesForAttachedCells();
    void UpdateCellAnimations(BSJobs::JobList* apJobs);
    Sky* GetSky() const { return pSky; }

    uint8_t unknown000[0x98];
    Sky* pSky;
};

class ProcessLists : public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void StopCombatandAlarmonActor(Actor* apActor, bool abFlag);
    void ChangeProcessLevelTempList();
    bool InitPackageLocationsStillWaitingP() const;
    void ProcessInitPackageLocationsQueue();
    void RebuildActorsCloseToPlayer();
    void SkipHighListFadeIn();
};


class BGSSaveLoadManager
{
public:
    enum QUEUED_TASK
    {
        QUEUED_TASK_UNKNOWN1 = 1
    };

    void Autosave();
    void QueueSaveLoadTask(QUEUED_TASK aeTask);
};

class TaskQueueInterface
{
public:
    void FlushQueues();
};

class Main
{
public:
    static void DoBeforeNewOrLoad();
    static void ForceDegradeAllTextures();
    static void ForceUpdateTextures();
};

class VertibirdMenu
{
public:
    static void OnBeginFastTravel();
};

class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
    void LoadAllQueuedPriorities() { LoadQueuedPriority(IO_TASK_PRIORITY_UNKNOWN5); }
};

class TESWaterSystem : public BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SetUnderwaterVariables(bool abFirst, float afValue);
};


class MemoryLevelManager
{
public:
    void FreeReleasedObjects() const;
};

class TESTrapListener
{
public:
    static TESTrapListener* GetListener(TESObjectREFR* apRef);
    void ForceUpdateAll() { bForceUpdateAll = true; }

    uint8_t unknown000[0x20];
    bool bForceUpdateAll;
};

class ExtraDataList
{
public:
    void RemoveTrespassPackage();
};

struct GlobalFlagsObject
{
    uint8_t unknown000[0x360];
    unsigned int uiFlags;
};

class UI : public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

namespace InterfaceStrings
{
    const BSFixedString& QMessageBoxMenu();
    const BSFixedString& QFaderMenu();
}

struct RefHandleEntry
{
    unsigned bits;
    BSHandleRefObject* object;
};
extern RefHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

// src: PC_PDB_2019 0x14000ab60
// proven body, kept copy 0x14000ab60
template<> bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TESObjectREFR>& result)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned generation = handle.iBits & 0x3e00000;
        RefHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        result = static_cast<TESObjectREFR*>(entry.object);
        if (!(entry.bits & 0x4000000) || (entry.bits & 0x3e00000) != generation ||
            (result->m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result != 0;
}

template <class Manager>
class BSPointerHandleSmartPointer;

template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    using NiPointer<TESObjectREFR>::operator=;
};

class PlayerCharacter : public Actor
{
public:
    bool HandlePositionPlayerRequest();
    void GoToInteriorPrison();
    void GoToOutsidePrisonMarker();
    bool GetCanTravelToDestByFlyingMount(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahDest) const;
    DifficultyLevel GetDifficultyLevel() const;
    void FastTravel(TESObjectREFR* apDest, PLAYER_TARGET_LOC& arTargetLoc);
    void InitiateWalkThroughDoor(TESObjectREFR* apDoor);
    void CheckForQuestTargetUpdate(TESObjectREFR* apRef);
    void SetSleeping(bool abSleeping) { bIsSleeping = abSleeping; }
    void SetIdleChatter(bool abIdleChatter) { bIdleChatter = abIdleChatter; }
protected:
    void PositionPlayer(const NiPoint3& arPosition, const NiPoint3& arRotation, TESObjectCELL* apCell, bool abInstant);
    void PositionPlayerExterior(const NiPoint3& arPosition, const NiPoint3& arRotation, TESWorldSpace* apWorldSpace, bool abInstant);
public:
    uint8_t unknown490[0x578 - 0x490];
    BSTEventSource<PositionPlayerEvent> PositionPlayerEventSource;
    uint8_t unknown5d0[0x8e8 - 0x5d0];
    PLAYER_TARGET_LOC kQueuedTargetLoc;
    PLAYER_TARGET_LOC QueuedFlightLoc;
    uint8_t unknown9a8[0xa1c - 0x9a8];
    AITimeStamp UsingTeleportDoorTimeStamp;
    uint8_t unknowna20[0xa30 - 0xa20];
    unsigned int iJailSentence;
    uint8_t unknowna34[0xb6c - 0xa34];
    unsigned int uiSleepSeconds;
    uint8_t unknownb70[0xc70 - 0xb70];
    NiPointer<NiAVObject> spTargeted3D;
    uint8_t unknownc78[0xdfc - 0xc78];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    bool bStaminaTutorialShown : 1;
    bool bGoToJailQueued : 1;
    bool bDoorAutosaveQueued : 1;
    bool bSprintToggled : 1;
    bool bUseHighSpeedLoading : 1;
    bool bSceneActionActive : 1;
    bool bSayingHello : 1;
    bool bDisabledRadio : 1;
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
    bool bIdleChatter : 1;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern bool bAllowFlyMountedLiveFastTravel_uValue_str;
extern TESForm* FastTravelFlightLandingLinkedRefKeyword_DO_pForm;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern TES* tes_2;
extern NiPointer<PlayerCharacter> pPlayer_2;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern BGSSaveLoadManager* pSaveLoadManager;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern bool Main_bGameSystemsShouldUpdate;
extern bool TES_bLoadingMenuDisabled;
extern bool bSaveOnTravel_uValue_str;
extern IOManager* pIOManager_2;
extern BGSGrassManager* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern GlobalFlagsObject* pSaveLoadGame;
extern bool BSFadeNode_bFadeEnabled;
extern uint32_t BSFadeNode_iFadeEnableCounter;
extern bool BSFadeNode_bDrawFadingEnabled;

inline UI& GetUIInstance() { return *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
inline ProcessLists& GetProcessListsInstance() { return *BSTSingletonSDMBase_pinstanceS_ProcessLists; }
inline Pathing& GetPathingInstance() { return *BSTSingletonSDMBase_pinstanceS_Pathing; }
inline BGSStoryTeller& GetStoryTellerInstance() { return *BSTSingletonSDMBase_pinstanceS_BGSStoryTeller; }
inline BGSGrassManager& GetGrassManagerInstance() { return *BSTSingletonSDMBase_pinstanceS_BGSGrassManager; }
inline TESWaterSystem& GetWaterSystemInstance() { return *BSTSingletonSDMBase_pinstanceS_TESWaterSystem; }

class hknpWorld
{
public:
    void commitAddBodies();
};

class hknpBSWorld : public hknpWorld
{
public:
    void markForWrite() const; // hknpBSWorld::markForWrite (src: PC_PDB_2019 0x141d6d890)
    void unmarkForWrite() const; // hknpBSWorld::unmarkForWrite (src: PC_PDB_2019 0x141d6d8b0)
    void hknpBSWorld_markForRead() const; // hknpBSWorld::markForRead (src: PC_PDB_2019 0x141d6d8d0)
    void unmarkForRead() const; // hknpBSWorld::unmarkForRead (src: PC_PDB_2019 0x141d6d8f0)
};

class bhkWorld
{
public:
    hknpBSWorld* AccessNPWorld() { return pWorld; }

    uint8_t unknown000[0x60];
    hknpBSWorld* pWorld;
};

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        Read = 0,
        Write = 1,
        Empty = 2
    };

    bhkAutoWorldMark(const hknpBSWorld* apWorld, MarkType aeMark)
        : pWorld(apWorld)
        , eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            MarkWorld();
        }
        else
        {
            pWorld = 0;
            eMark = Empty;
        }
    }

    ~bhkAutoWorldMark()
    {
        UnmarkWorld();
    }

    void MarkWorld() const
    {
        if (pWorld)
        {
            if (eMark == Read)
                pWorld->hknpBSWorld_markForRead();
            else
                pWorld->markForWrite();
        }
    }

    void UnmarkWorld() const
    {
        if (pWorld)
        {
            if (eMark == Read)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
            pWorld = 0;
            eMark = Empty;
        }
    }

    mutable const hknpBSWorld* pWorld;
    mutable MarkType eMark;
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aMemContext, bool abOverridable, const char* apFile, int aiLine)
    {
        Enter(aMemContext, abOverridable, apFile, aiLine);
    }

    ~AutoMemContext()
    {
        Leave();
    }

    void Enter(MEM_CONTEXT aMemContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = static_cast<uint32_t>(aMemContext);
    }

    void Leave()
    {
        etMemContextS = static_cast<uint32_t>(iOldMemContext);
    }

    MEM_CONTEXT iOldMemContext;
};

// The function-local statics resetJigglerFunc / visithkbJigglerFunctor (guard bits 1 and 2) are not in the shared
// symbol map, so their inlined initialisation is spelled out on the game's addresses (guard S64_PlayerCharacter,
// objects resetJigglerFunc / visithkbJigglerFunctor).
// src: PC_PDB_2019 0x140e9ac60
bool PlayerCharacter::HandlePositionPlayerRequest()
{
    bool bResult = false;

    if (GetUIInstance().GetMenuOpen(InterfaceStrings::QMessageBoxMenu()))
        return false;

    if (GetParentCell() && (((unsigned char)(GetParentCell()->iFormFlags >> 4)) & 1) != 0 && kQueuedTargetLoc.QIsValid() && kQueuedTargetLoc.hFastTravelMarker != BSUntypedPointerHandle_21_5_hNull)
    {
        kQueuedTargetLoc.Reset();
        return false;
    }

    if (bGoToJailQueued)
    {
        if (!IsOnMount())
        {
            if (iJailSentence > 0)
                GoToInteriorPrison();
            else
                GoToOutsidePrisonMarker();
            bGoToJailQueued = false;
            GetProcessListsInstance().StopCombatandAlarmonActor(this, false);
        }
    }

    if (kQueuedTargetLoc.QIsValid() && QueuedFlightLoc.QIsValid())
        QueuedFlightLoc.Reset();

    if (kQueuedTargetLoc.QIsValid() || QueuedFlightLoc.QIsValid())
    {
        ClearAllWaterEffects();
        PLAYER_TARGET_LOC* pTargetLoc = kQueuedTargetLoc.QIsValid() ? &kQueuedTargetLoc : &QueuedFlightLoc;
        if (bAllowFlyMountedLiveFastTravel_uValue_str && GetCanTravelToDestByFlyingMount(pTargetLoc->hFastTravelMarker))
        {
            NiPointer<Actor> spmount;
            if (GetMount(spmount))
            {
                if (spmount->IsInFlyMoveState())
                {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptravelDestination(pTargetLoc->hFastTravelMarker);
                    if (sptravelDestination != 0)
                    {
                        BGSKeyword* pKeyword = GetFormAsTypeChecked<BGSKeyword>(FastTravelFlightLandingLinkedRefKeyword_DO_pForm);
                        TESObjectREFR* pLinkedRef = sptravelDestination->GetLinkedRef(pKeyword);
                        if (!pLinkedRef)
                            pLinkedRef = sptravelDestination->GetLinkedRef(0);
                        if (pLinkedRef)
                            sptravelDestination = pLinkedRef;
                        bool bIsFurniture = sptravelDestination->IsFurniture();
                        if (!bIsFurniture || spmount->ReserveFurniture(sptravelDestination))
                        {
                            spmount->InitiateLandingPackage(sptravelDestination, false, !bIsFurniture, false, false);
                            AIProcess* pProcess = spmount->GetCurrentAIProcess();
                            if (pProcess)
                            {
                                ActorPackage* pActorPackage = pProcess->GetActorPackageThatIsRunning();
                                pActorPackage->SetUseMaxSpeed();
                                TESPackage* pPackage = pProcess->GetPackageThatIsRunning();
                                pPackage->SetUseMaxSpeed();
                                pPackage->SetFlyProceduralFastTravelLand();
                                pPackage->SetMaxSpeed((PACK_MAX_SPEED)iFlyMountedFastTravelPreferredSpeed_uValue_str);
                                pActorPackage->ResetFlagsFromBasePackage();
                                VertibirdMenu::OnBeginFastTravel();
                            }
                        }
                    }
                    QueuedFlightLoc.Reset();
                }
                else if (!QueuedFlightLoc.QIsValid())
                {
                    spmount->InitiateGetUpPackage();
                    QueuedFlightLoc = kQueuedTargetLoc;
                }
                kQueuedTargetLoc.Reset();
            }
        }
    }

    bool bShouldFreeReleasedObjects = false;
    if (kQueuedTargetLoc.QIsValid())
    {
        TaskQueueInterface_pInstance->FlushQueues();
        PLAYER_TARGET_LOC localTargetLoc = kQueuedTargetLoc;
        kQueuedTargetLoc.Reset();
        UsingTeleportDoorTimeStamp.fTimeStamp = -FLT_MAX;
        ReenableInputForPlayer();
        Main::DoBeforeNewOrLoad();
        Main_bGameSystemsShouldUpdate = true;
        if (!pPlayer_2->IsOnMount())
            pPlayer_2->StopInteractingQuick(true, true, true);

        bool bFaderMenuClosed = true;
        bool bInteriorPathTaken = false;
        bool bIsInterior = (GetParentCell() && (((unsigned char)(GetParentCell()->iFormFlags >> 4)) & 1) != 0) || (localTargetLoc.pInterior && (((unsigned char)(localTargetLoc.pInterior->iFormFlags >> 4)) & 1) != 0);

        BGSLocation* pLocation = 0;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfastTravel(localTargetLoc.hFastTravelMarker);
        if (bIsInterior || (localTargetLoc.bPreventLoadMenu && localTargetLoc.pInterior))
        {
            TES_bLoadingMenuDisabled = true;
            bInteriorPathTaken = true;
        }
        else
        {
            bShouldFreeReleasedObjects = true;
            if (localTargetLoc.bPreventLoadMenu)
            {
                localTargetLoc.bPreventLoadMenu = false;
                bFaderMenuClosed = !GetUIInstance().GetMenuOpen(InterfaceStrings::QFaderMenu());
            }
        }

        bool bDestLoaded = false;
        if (spfastTravel)
        {
            if (localTargetLoc.bAllowAutoSave && bSaveOnTravel_uValue_str && GetDifficultyLevel() != DifficultyLevelUnknown6)
                pSaveLoadManager->Autosave();
            pLocation = spfastTravel->GetCurrentLocation();
            float fBestPathLength = real_7f7fffff;
            TESObjectREFR* pCandidate = spfastTravel->GetLinkedRef(0);
            TESObjectREFR* pDest = spfastTravel->GetLinkedRef(0);
            while (pDest)
            {
                float fPathLength = 0.0f;
                {
                    PathingLockData playerLockData(hPlayer_2, true);
                    fPathLength = GetPathingInstance().ComputeTeleportDoorPathLength(GetPathingInstance().MakePathingLocation(this), GetPathingInstance().MakePathingLocation(pDest), 0.0f, &playerLockData, BSPathing::DOOR_LOCK_DISPOSITION_UNKNOWN0);
                    if (fPathLength < fBestPathLength)
                    {
                        pCandidate = pDest;
                        fBestPathLength = fPathLength;
                    }
                }
                pDest = pDest->GetLinkedRef(0);
            }
            if (pCandidate)
            {
                SetLocationOnReferenceSimple(spfastTravel->data.Location);
                spfastTravel = pCandidate;
                if (!pLocation)
                    pLocation = pCandidate->GetCurrentLocation();
            }
            else
            {
                PathingLockData playerLockData(hPlayer_2, true);
                fBestPathLength = GetPathingInstance().ComputeTeleportDoorPathLength(GetPathingInstance().MakePathingLocation(this), GetPathingInstance().MakePathingLocation(spfastTravel), 0.0f, &playerLockData, BSPathing::DOOR_LOCK_DISPOSITION_UNKNOWN0);
            }
            localTargetLoc.fFastTravelDist = fBestPathLength;
            TESObjectCELL* pDestCell = spfastTravel->GetParentCell();
            if (pDestCell)
            {
                if (pDestCell->GetInterior())
                    bDestLoaded = tes_2->IsCellLoaded(pDestCell, false);
                else
                    bDestLoaded = tes_2->AllCellsInGridLoaded(pDestCell->GetWorldSpace(), pDestCell->GetDataX(), pDestCell->GetDataY());
            }
        }
        else if (localTargetLoc.pWorld)
        {
            if (!localTargetLoc.pWorld->IsCoordValidForFixedWorld(localTargetLoc.Location))
            {
                localTargetLoc.Location.x = CellToWorldCoord(localTargetLoc.pWorld->QFixedCenterX());
                localTargetLoc.Location.y = CellToWorldCoord(localTargetLoc.pWorld->QFixedCenterY());
            }
            pLocation = localTargetLoc.pWorld->GetLocationForWorldCoord(localTargetLoc.Location);
            TESObjectCELL* pCell = localTargetLoc.pWorld->GetCellFromWorldCoord(localTargetLoc.Location);
            if (pCell)
                bDestLoaded = tes_2->AllCellsInGridLoaded(pCell->GetWorldSpace(), pCell->GetDataX(), pCell->GetDataY());
        }
        else if (localTargetLoc.pInterior)
        {
            pLocation = localTargetLoc.pInterior->GetLocation();
            bDestLoaded = true;
        }

        tes_2->ShowLoadingMenu(pLocation, bDestLoaded, false);
        if (bShouldFreeReleasedObjects && !bDestLoaded && !(GetParentCell() && (((unsigned char)(GetParentCell()->iFormFlags >> 4)) & 1) != 0))
            tes_2->ClearAllCells(true, false);
        GetStoryTellerInstance().RunStartUpQuests();
        PositionPlayerEventSource.Notify(PositionPlayerEvent(PositionPlayerEvent::PRE_POSITION_PLAYER, bIsInterior));
        bPositioning = true;
        if (localTargetLoc.bSkyTransition)
        {
            tes_2->GetSky()->Update(0.0f);
            tes_2->GetSky()->StartSkyBlend();
        }
        BSFadeNode_bFadeEnabled = false;
        BSFadeNode_iFadeEnableCounter = 0;
        BSFadeNode_bDrawFadingEnabled = true;
        spTargeted3D = 0;
        if (spfastTravel && pPlayer_2->Get3D())
        {
            Main::ForceDegradeAllTextures();
            pPlayer_2->FastTravel(spfastTravel, localTargetLoc);
            bResult = true;
        }
        else
        {
            if (spfastTravel)
            {
                localTargetLoc.pWorld = spfastTravel->GetWorldSpace();
                localTargetLoc.Location = spfastTravel->data.Location;
                localTargetLoc.Angle = spfastTravel->data.Angle;
                localTargetLoc.bResetWeather = true;
            }
            if (localTargetLoc.pWorld || localTargetLoc.pInterior)
            {
                if (localTargetLoc.pWorld)
                {
                    if (GetParentCell() && !GetParentCell()->GetInterior())
                        Main::ForceDegradeAllTextures();
                    PositionPlayerExterior(localTargetLoc.Location, localTargetLoc.Angle, localTargetLoc.pWorld, localTargetLoc.bResetWeather);
                    pLocation = localTargetLoc.pWorld->GetLocationForWorldCoord(localTargetLoc.Location);
                }
                else
                {
                    PositionPlayer(localTargetLoc.Location, localTargetLoc.Angle, localTargetLoc.pInterior, localTargetLoc.bResetWeather);
                    pLocation = localTargetLoc.pInterior->GetLocation();
                }
                if (localTargetLoc.pfnArrivalFunc)
                    localTargetLoc.pfnArrivalFunc(localTargetLoc.iArrivalFuncData);
                bResult = true;
            }
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfurniture(localTargetLoc.hFurnitureRef);
            if (spfurniture)
            {
                if (spfurniture->IsFurniture())
                {
                    pCurrentProcess->SetFurniture(*this, localTargetLoc.hFurnitureRef);
                    if (pCurrentProcess->CalculateFurnitureEntryPointandAnimation(*this, false))
                        PutActorInChairBedQuick(spfurniture, pCurrentProcess->GetFurnitureIndex());
                }
            }
        }

        pCurrentProcess->ClearQueueofGreetings();
        GetProcessListsInstance().ChangeProcessLevelTempList();
        GetStoryTellerInstance().FindQuestsForAllEventsInQueue();
        while (GetProcessListsInstance().InitPackageLocationsStillWaitingP())
        {
            GetProcessListsInstance().ProcessInitPackageLocationsQueue();
            BSSleep(10);
        }
        bPositioning = false;
        PositionPlayerEventSource.Notify(PositionPlayerEvent(PositionPlayerEvent::POST_POSITION_PLAYER, bIsInterior));
        if (!localTargetLoc.bPreventLoadMenu)
            pIOManager_2->LoadAllQueuedPriorities();
        if (GetParentCell())
        {
            bhkWorld* pHavokWorld = GetParentCell()->GetbhkWorld();
            if (pHavokWorld)
            {
                hknpBSWorld* pWorld = pHavokWorld->AccessNPWorld();
                if (pWorld)
                {
                    AutoMemContext tempMemContext50(MC_HAVOK, true, __FILE__, __LINE__);
                    bhkAutoWorldMark writeMark(pWorld, bhkAutoWorldMark::Write);
                    pWorld->commitAddBodies();
                }
            }
        }
        if ((S64_PlayerCharacter & 1) == 0) { S64_PlayerCharacter |= 1; ::new (&resetJigglerFunc) ResetGraphJigglerModifiersFunctor; }
        if ((S64_PlayerCharacter & 2) == 0) { S64_PlayerCharacter |= 2; ::new (&visithkbJigglerFunctor) AnimationSystemUtils::VisithkbGraphFunctor<ResetGraphJigglerModifiersFunctor>(resetJigglerFunc); }
        VisitActiveGraph(visithkbJigglerFunctor);
        if (localTargetLoc.pTransitionTel)
        {
            TESWorldSpace* pTeleportWorldSpace = localTargetLoc.pTransitionTel->GetTeleportWorldSpace();
            if (pTeleportWorldSpace)
            {
                tes_2->PreloadWorld(pTeleportWorldSpace, WorldToCellCoord(localTargetLoc.pTransitionTel->GetTeleportPosition().x), WorldToCellCoord(localTargetLoc.pTransitionTel->GetTeleportPosition().y), false);
                if (pTeleportWorldSpace->GetTerrainManager(false))
                    pTeleportWorldSpace->GetTerrainManager(false)->Update(localTargetLoc.pTransitionTel->GetTeleportPosition(), BGSTerrainManager::FULL, true);
            }
            else
            {
                tes_2->PreloadInterior(localTargetLoc.pTransitionTel->GetTeleportCell());
            }
        }
        GetStoryTellerInstance().UpdateRunningQuests(0);
        GetGrassManagerInstance().ProcessAttachQueue();
        TESObjectCELL::PerformQueuedChildAttaches();
        tes_2->UpdateFadeNodesForAttachedCells();
        if (!bIsInterior)
            Main::ForceUpdateTextures();
        PositionPlayerEventSource.Notify(PositionPlayerEvent(PositionPlayerEvent::FINISH_POSITION_PLAYER, bIsInterior));
        if (!(GetParentCell() && (((unsigned char)(GetParentCell()->iFormFlags >> 4)) & 1) != 0))
            GetProcessListsInstance().SkipHighListFadeIn();
        if (bDoorAutosaveQueued && !localTargetLoc.bSkyTransition)
        {
            TESTrapListener* pListener = TESTrapListener::GetListener(this);
            if (pListener)
                pListener->ForceUpdateAll();
            tes_2->UpdateCellAnimations(0);
            pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_TASK_UNKNOWN1);
            bDoorAutosaveQueued = false;
        }
        if (bInteriorPathTaken)
            TES_bLoadingMenuDisabled = false;
        if (!localTargetLoc.bPreventLoadMenu)
            tes_2->HideLoadingMenu(pLocation, !bFaderMenuClosed, -1.0f, false);
        if (localTargetLoc.pWalkThroughDoor)
            InitiateWalkThroughDoor(localTargetLoc.pWalkThroughDoor);
        if (!localTargetLoc.bSkyTransition)
            tes_2->GetSky()->ForceNextRoom();
        tes_2->GetSky()->Update(0.0f);
        spExtraList->RemoveTrespassPackage();
    }

    if (bResult)
    {
        if (((unsigned char)(pSaveLoadGame->uiFlags >> 1) & 1) == 0)
        {
            SetSleeping(false);
            uiSleepSeconds = 0;
            GetProcessListsInstance().RebuildActorsCloseToPlayer();
        }
        SetIdleChatter(false);
        GetWaterSystemInstance().SetUnderwaterVariables(false, real_7f7fffff);
        if (bShouldFreeReleasedObjects)
            BSTSingletonImplicit<MemoryLevelManager>::QInstance().FreeReleasedObjects();
        ClearAttackStates();
        pPlayer_2->CheckForQuestTargetUpdate(pPlayer_2);
    }
    return bResult;
}
}   // namespace ns_PlayerCharacter_HandlePositionPlayerRequest
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("VSLOT")

// @f4 0x140e9c730  game/ai/PlayerCharacter.cpp:2663
namespace ns_PlayerCharacter_CanFastTravel {
class TESWorldSpace;


template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *, unsigned) const;
};
class MagicTarget {
public:
  virtual ~MagicTarget();
  bool IsTakingHealthDamageFromActiveEffect();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x50 - 0x30];
  IKeywordFormBase keywords;
  ActorValueOwner actorValues;
  char worldState[0xb8 - 0x60];
  TESObjectCELL *parentCell;
  char cellState[0x110 - 0xc0];
  ObjectHandle GetHandle();
};
class Actor : public TESObjectREFR, public MagicTarget {
public:
  char actorState[0x43c - 0x118];
  unsigned uiFlags;
  bool IsRestrained() const { return ((uiFlags >> 3) & 1) != 0; }
};
class RefrInteraction {
public:
  virtual ~RefrInteraction();
  virtual void QueuedSync();
  virtual void GetTargetActorHandle();
  virtual int GetType() const;
  long refCount;
};
struct InteractionPtr {
  RefrInteraction *pObject;
  InteractionPtr() : pObject(0) {}
  ~InteractionPtr() {
    RefrInteraction *p = pObject;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
template <class Char, int N, class Policy> class BSStringT {
public:
  bool Set(const Char *, unsigned __int64 = 0);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(ObjectHandle) const;
};
class PipboyMapData {
public:
  ObjectHandle GetTravelLocationRefr(unsigned) const;
};
class PipboyDataManager {
public:
  char otherData[0x7f0];
  PipboyMapData map;
};
class PlayerCharacter : public Actor {
public:
  char playerState[0xdfe - 0x440];
  unsigned char travelFlags;
  bool GetCanTravelToDestByFlyingMount(ObjectHandle) const;
  bool CanFastTravel(unsigned auiMarkerID, BSString &arFailureMessage);
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern PlayerCharacter *pPlayer_2;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern ActorValueInfo *FastTravelSkipEncumberanceTest_DO_pForm;
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern BGSKeyword *PassengerMountCanFastTravel_DO_pForm;
extern PipboyDataManager *BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern bool Actor_IsPassengerOnMount(Actor const *self);
extern bool ProcessLists_AreHostileActorsNear(ProcessLists *self, void *apHostileActorArray);
extern bool ProcessLists_IsActorTargetingREFinPackage(ProcessLists *self,
                          class TESObjectREFR const *apActor, int apType,
                          bool bOnlyHigh);

extern bool BSInputEnableManager_OtherEventEnabled(BSInputEnableManager const *self,
                          unsigned int auiOtherEventFlags);
extern bool Actor_IsOverEncumbered(Actor const *self);
extern bool Actor_IsJumping(Actor *self);
extern bool Actor_IsKnockedOut(Actor const *self);
extern bool TESObjectREFR_GetInteraction(TESObjectREFR const *self, void *arspOut);
extern bool RefrInteraction_GetTargetAsActor(RefrInteraction const *self, void *arspActor);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern bool TESObjectCELL_CantTravelFrom(TESObjectCELL *self);
extern bool TESWorldSpace_CantTravelFrom(TESWorldSpace const *self);
extern bool Actor_IsOnMount(Actor const *self);
extern const char *sNoFastTravelHostileActorsNear_uValue_str;
extern const char *sNoFastTravelAlarm_uValue_str;
extern const char *sFastTravelNoTravelHealthDamage_uValue_str;
extern const char *sNoFastTravelScriptBlock_uValue_str;
extern const char *sNoFastTravelOverencumbered_uValue_str;
extern const char *sNoFastTravelInAir_uValue_str;
extern const char *sNoFastTravelDefault_uValue_str;
extern const char *sNoFastTravelCell_uValue_str;
extern const char *sNoFastTravelVertibirdExterior_uValue_str;
inline bool IsInScene(BGSSynchronizedAnimationManager *mgr,
                      TESObjectREFR &ref) {
  return mgr->IsReferenceInSynchronizedScene(ref.GetHandle());
}
// src: PC_PDB_2019 0x140e9c730
bool PlayerCharacter::CanFastTravel(unsigned auiMarkerID,
                                    BSString &arFailureMessage) {
  bool allowed = true;
  bool passenger = Actor_IsPassengerOnMount(this);
  if (!passenger && ProcessLists_AreHostileActorsNear(BSTSingletonSDMBase_pinstanceS_ProcessLists, 0)) {
    arFailureMessage.Set(sNoFastTravelHostileActorsNear_uValue_str);
    allowed = false;
  } else if (ProcessLists_IsActorTargetingREFinPackage(BSTSingletonSDMBase_pinstanceS_ProcessLists, pPlayer_2, PTYPE_ALARM, false)) {
    arFailureMessage.Set(sNoFastTravelAlarm_uValue_str);
    allowed = false;
  } else if (IsTakingHealthDamageFromActiveEffect()) {
    arFailureMessage.Set(sFastTravelNoTravelHealthDamage_uValue_str);
    allowed = false;
  } else if (!BSInputEnableManager_OtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 4)) {
    arFailureMessage.Set(sNoFastTravelScriptBlock_uValue_str);
    allowed = false;
  } else if ((!FastTravelSkipEncumberanceTest_DO_pForm ||
              actorValues.GetActorValue(*FastTravelSkipEncumberanceTest_DO_pForm) == 0.f) &&
             Actor_IsOverEncumbered(pPlayer_2)) {
    arFailureMessage.Set(sNoFastTravelOverencumbered_uValue_str);
    allowed = false;
  } else if (!passenger && Actor_IsJumping(this)) {
    arFailureMessage.Set(sNoFastTravelInAir_uValue_str);
    allowed = false;
  } else if (Actor_IsKnockedOut(this) || IsRestrained() ||
             IsInScene(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, *this) || (travelFlags & 2)) {
    arFailureMessage.Set(sNoFastTravelDefault_uValue_str);
    allowed = false;
  } else {
    if (passenger) {
      InteractionPtr spint;
      if (TESObjectREFR_GetInteraction(this, &spint) && spint.pObject->GetType() == 1) {
        NiPointer<Actor> spmount;
        if (RefrInteraction_GetTargetAsActor(spint.pObject, &spmount) &&
            !spmount->keywords.HasKeyword(PassengerMountCanFastTravel_DO_pForm, 0)) {
          arFailureMessage.Set(sNoFastTravelDefault_uValue_str);
          allowed = false;
        }
      }
    }
    if (allowed) {
      TESObjectCELL *cell = parentCell;
      TESWorldSpace *world = TESObjectREFR_GetWorldSpace(this);
      if ((cell && TESObjectCELL_CantTravelFrom(cell)) || (world && TESWorldSpace_CantTravelFrom(world))) {
        arFailureMessage.Set(sNoFastTravelCell_uValue_str);
        allowed = false;
      } else if (auiMarkerID != ~0u && Actor_IsOnMount(this) &&
                 !GetCanTravelToDestByFlyingMount(
                     BSTSingletonSDMBase_pinstanceS_PipboyDataManager->map.GetTravelLocationRefr(auiMarkerID))) {
        arFailureMessage.Set(sNoFastTravelVertibirdExterior_uValue_str);
        allowed = false;
      }
    }
  }
  return allowed;
}
}   // namespace ns_PlayerCharacter_CanFastTravel

// @f4 0x140ea3060  game/ai/PlayerCharacter.cpp:11703
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_TryDialogueCamera {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

struct Handle : RefHandle {
    Handle(const RefHandle& other) { iBits = other.iBits; }
};
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;
struct RefPointer : NiPointer<TESObjectREFR> {
    explicit RefPointer(const RefHandle& h) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, *this); }
};
// The movement interface dispatches sprinting through slot 31.
struct ActorMovementView : TESObjectREFR, MagicTarget {
    ActorState state;
};
struct MovementVirtuals {
    void* beforeSprint[31];
    bool (*IsSprinting)(const IMovementState*);
};
inline bool IsSprinting(const Actor* actor) {
    const IMovementState* state = &reinterpret_cast<const ActorMovementView*>(actor)->state;
    return (*reinterpret_cast<const MovementVirtuals* const*>(state))->IsSprinting(state);
}
struct ReferenceVirtuals {
    void* before3D[140];
    void* (*Get3D)(TESObjectREFR*);
    void* other;
    bool (*InCameraMode)(TESObjectREFR*);
};
inline const ReferenceVirtuals* Virtuals(TESObjectREFR* ref) {
    return *reinterpret_cast<const ReferenceVirtuals* const*>(ref);
}

class BGSScene;
class PlayerCharacter : public Actor {
  public:
    char playerState[0xa60 - sizeof(Actor)];
    unsigned uiDialogueCameraLastSceneID;
    char cameraState[0xd8c - 0xa64];
    float dialogueCameraTimer;
    char cameraControls[0xdf4 - 0xd90];
    bool inDialogue;
    char playerModes[12];
    unsigned char otherFlags : 6;
    bool forceResume : 1;
    bool TryDialogueCamera(bool abForceResume, bool abPlayerIsSpeaker);
};
class MenuTopicManager {
  public:
    char menuState[0x14];
    RefHandle hSpeaker;
    char dialogueState[0x4c - 0x18];
    bool bMenuOpen;
    char cameraState[9];
    bool b3rdPersonCameraReady;
};
class ViewCasterBase {
  public:
    RefHandle QActivatePickRef() const;
};
class PlayerCamera {
  public:
    char cameraData[0x28];
    struct CameraState {
        char stateData[0x20];
        unsigned id;
    }* currentState;
};
class PlayerControls {
  public:
    char controlState[0x44];
    NiPoint2 movement, look;
    static float Length(const NiPoint2& point) { return sqrtf(point.SqrLength()); }
    char povState[0x88 - 0x54];
    bool togglePOV;
};
// All four calls pass just the template scene and test a boolean result.
extern bool BGSScene_QPlayerDialogueScene(BGSScene*);
class TESQuest {
  public:
    RefHandle GetAliasedRef(unsigned) const;
};
class BGSScene {
  public:
    char formHeader[0x14];
    unsigned iFormID;
    char sceneState[0x28 - 0x18];
    unsigned m_uFlags;
    char sceneData[0xa8 - 0x2c];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned uiFlags;
    bool HasFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
    __forceinline bool IsTemplateDialogue(BGSScene* source) const {
        if (source)
            return BGSScene_QPlayerDialogueScene(source);
        return ((uiFlags >> 5) & 1) != 0;
    }
    __forceinline bool AllowsCamera(BGSScene* source) const {
        return IsTemplateDialogue(source) ? static_cast<unsigned char>(~(uiFlags >> 11)) & 1 : (uiFlags >> 11) & 1;
    }
    RefHandle GetLastSpeaker();
};
struct CameraBlockState {
    char state[0x40];
    int count;
};
extern bool bDialogueCameraEnable_uValue_str, bDialogueUseFrustrumCheckNotPick_uValue_str, ThirdPersonState_bSkipDialogueCamera;
extern float fDialogueCameraResumeTime_uValue_str;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern PlayerCharacter* pPlayer_2;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr, *pLastActivatedRef;
extern CameraBlockState* BSTSingletonSDMBase_pinstanceS_VATS;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern BGSCameraPathManager* pCameraPathManager;
class ActionInput {
  public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };
    virtual ~ActionInput();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;

  protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);
};
class TESIdleForm;
class ActionOutput {
  public:
    BSFixedString event, targetEvent;
    unsigned result;
    TESIdleForm* eventInfo;
    TESIdleForm* targetInfo;
    unsigned flags;
    ActionOutput() : result(0), eventInfo(0), targetInfo(0), flags(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
  public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data)
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
  public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data)
        : BGSActionData(priority, source, action, target, data) {}
};

extern bool MenuTopicManager_GetSpeakerAsActor(MenuTopicManager* self, Actor*& arpActor);
extern bool Actor_Request360LOS(Actor* self, Actor* apTarget, int aePriority);
extern bool PlayerCamera_QCameraEquals(PlayerCamera const* self, unsigned int auiState);
extern bool Actor_IsOnMovingObject(Actor const* self, bool aCheckMinimumSpeed);
extern BGSScene* PlayerCharacter_QSceneAllowsDialogueCamera(PlayerCharacter* self);
extern bool BGSScene_QAllowDialogueCamera(BGSScene const* self);
extern unsigned int BGSScene_GetActorCount(BGSScene const* self);
typedef BSTArray<unsigned, BSTArrayHeapAllocator> SceneAliases;
extern const SceneAliases& BGSScene_GetActors(BGSScene const* self);
extern void PlayerCamera_SetDialogueCameraAllow1stP(PlayerCamera* self, bool abAllow1stP);
extern bool PlayerCamera_GetDialogueCameraAllow1stP(PlayerCamera* self);
extern BGSCameraPath* BGSCameraPathManager_GetCameraPathToPlay(BGSCameraPathManager* self, TESObjectREFR* apActionRef,
                                    TESObjectREFR* apTargetRef, float& afMaxTime);
extern void TaskQueueInterface_QueueShow1stPerson(TaskQueueInterface* self, bool abShow1stPerson);
extern bool Actor_IsRunning(Actor const* self);
extern void Actor_StopSneaking(Actor* self);
extern void Actor_StopSprinting(Actor* self);
extern void PlayerControls_ClearTogglePOV(PlayerControls* self);
extern void WorkshopMenu_CloseWorkshop(bool aAllowReentry);
extern void AIProcess_SetDialogHeadTrackTarget(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);
extern BGSAction* AnimationSystemUtils_GetDefaultObjectForActionEnterDialogueCameraState();
extern bool BGSAnimationSystemUtils_RunActionOnActor_bool(Actor& arActor, TESActionData& arActionData, bool abAllowActiveButReleasedRoots);
namespace PlayerInDialogueChanged {
struct Event {
    bool inDialogue;
};
} // namespace PlayerInDialogueChanged
typedef BSTEventSource<PlayerInDialogueChanged::Event> DialogueEvents;
extern DialogueEvents& PlayerInDialogueChanged_QEventSource();
extern void BSTEventSource_PlayerInDialogueChanged_Event_Notify(DialogueEvents* self, const PlayerInDialogueChanged::Event& arEvent);
extern void PlayerCamera_StartDialogueMode(PlayerCamera* self, bool abIsResume);

// src: PC_PDB_2019 0x140ea3060
bool PlayerCharacter::TryDialogueCamera(bool abForceResume, bool abPlayerIsSpeaker) {
    if (!bDialogueCameraEnable_uValue_str)
        return false;
    bool result = false;
    bool allow = true;
    RefHandle speakerHandle = BSTSingletonSDMBase_pinstanceS_MenuTopicManager ? Handle(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker) : Handle(BSUntypedPointerHandle_21_5_hNull);
    RefPointer spspeaker(speakerHandle);
    TESObjectREFR* speaker = spspeaker;
    if (speaker && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen) {
        if (bDialogueUseFrustrumCheckNotPick_uValue_str && Virtuals(speaker)->Get3D(speaker))
            Virtuals(speaker)->Get3D(speaker);
        {
            RefPointer sppickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
            Actor* pact = 0;
            MenuTopicManager_GetSpeakerAsActor(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, pact);
            if (pact) {
                if (bDialogueUseFrustrumCheckNotPick_uValue_str && (pact->nVisFlags & 1) && Actor_Request360LOS(pPlayer_2, pact, DETECTION_PRIORITY_NORMAL))
                    allow = true;
                else
                    allow = false;
            }
        }
    }

    if (allow && (bDialogueCameraEnable_uValue_str || abForceResume) && BSTSingletonSDMBase_pinstanceS_PlayerCamera && !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12) &&
        !IsSprinting(this) && !ThirdPersonState_bSkipDialogueCamera && !Actor_IsOnMovingObject(this, false)) {

        bool thirdPerson = BSTSingletonSDMBase_pinstanceS_PlayerCamera->currentState ? BSTSingletonSDMBase_pinstanceS_PlayerCamera->currentState->id >= 8 : false;
        BGSScene* scene = PlayerCharacter_QSceneAllowsDialogueCamera(this);
        if (scene && !scene->HasFlag(9)) {
            BGSScene* source = scene->pTemplateScene;
            if (!scene->IsTemplateDialogue(source) ||
                (scene->AllowsCamera(source) && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->b3rdPersonCameraReady)) {
                RefPointer spprevSceneSpeaker(scene->GetLastSpeaker());
                MenuTopicManager* topics = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
                if (!spprevSceneSpeaker ||
                    (spprevSceneSpeaker == TESObjectREFR_pPlayerRefr && scene->IsTemplateDialogue(scene->pTemplateScene) &&
                     topics->hSpeaker.iBits))
                    spprevSceneSpeaker = RefPointer(Handle(topics->hSpeaker));

                TESObjectREFR* cameraSpeaker = pLastActivatedRef;
                bool useCamera = false;
                if (abPlayerIsSpeaker || (spprevSceneSpeaker && spprevSceneSpeaker == cameraSpeaker)) {
                    useCamera = true;
                    if (!scene->IsTemplateDialogue(scene->pTemplateScene) && spprevSceneSpeaker &&
                        spprevSceneSpeaker != cameraSpeaker)
                        useCamera = false;
                }
                if (BSTSingletonSDMBase_pinstanceS_VATS->count)
                    useCamera = false;
                if (cameraSpeaker && BGSScene_QAllowDialogueCamera(scene) && !useCamera && scene->GetLastSpeaker().iBits) {
                    unsigned count = BGSScene_GetActorCount(scene);
                    const SceneAliases& aliases = BGSScene_GetActors(scene);
                    TESQuest* quest = scene->pParentQuest;
                    for (unsigned i = 0; i < count && !useCamera; ++i) {
                        RefPointer spref(quest->GetAliasedRef(static_cast<const unsigned*>(aliases.data)[i]));
                        if (spref && spref == pLastActivatedRef)
                            useCamera = true;
                    }
                }

                if (useCamera && spprevSceneSpeaker) {
                    pLastActivatedRef = 0;
                    bool sameScene = uiDialogueCameraLastSceneID == scene->iFormID;
                    if (!sameScene) {
                        forceResume = abForceResume;
                        if (!thirdPerson)
                            PlayerCamera_SetDialogueCameraAllow1stP(BSTSingletonSDMBase_pinstanceS_PlayerCamera, true);
                    }
                    if ((thirdPerson || PlayerCamera_GetDialogueCameraAllow1stP(BSTSingletonSDMBase_pinstanceS_PlayerCamera)) && (!sameScene || forceResume)) {
                        if (sameScene && !abForceResume &&
                            (PlayerControls::Length(BSTSingletonSDMBase_pinstanceS_PlayerControls->movement) > 0.0f ||
                             PlayerControls::Length(BSTSingletonSDMBase_pinstanceS_PlayerControls->look) > 0.0f)) {
                            dialogueCameraTimer = fDialogueCameraResumeTime_uValue_str;
                        } else if ((!sameScene || abForceResume || dialogueCameraTimer == -1.0f) &&
                                   this != spprevSceneSpeaker) {
                            float fmaxTime = 0.f;
                            if (BGSCameraPathManager_GetCameraPathToPlay(pCameraPathManager, this, spprevSceneSpeaker, fmaxTime)) {
                                if (!thirdPerson || !Virtuals(this)->InCameraMode(this))
                                    TaskQueueInterface_QueueShow1stPerson(TaskQueueInterface_pInstance, false);

                                bool running = Actor_IsRunning(this);
                                *reinterpret_cast<unsigned*>(m_uFlags) |= 0x400000;
                                Actor_StopSneaking(this);
                                Actor_StopSprinting(this);
                                inDialogue = true;
                                BSTSingletonSDMBase_pinstanceS_PlayerControls->togglePOV = false;
                                PlayerControls_ClearTogglePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls);
                                WorkshopMenu_CloseWorkshop(false);
                                if (spspeaker)
                                    AIProcess_SetDialogHeadTrackTarget(pPlayer_2->pCurrentProcess, pPlayer_2, spspeaker);

                                if (running) {
                                    TESActionData actionData(ActionInput::Normal, this, AnimationSystemUtils_GetDefaultObjectForActionEnterDialogueCameraState(), 0, 0.f);
                                    BGSAnimationSystemUtils_RunActionOnActor_bool(*this, actionData, false);
                                }

                                PlayerInDialogueChanged::Event event = {true};
                                BSTEventSource_PlayerInDialogueChanged_Event_Notify(&PlayerInDialogueChanged_QEventSource(), event);
                                PlayerCamera_StartDialogueMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, forceResume);
                                uiDialogueCameraLastSceneID = scene->iFormID;
                                result = true;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_TryDialogueCamera
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140ea5ab0  game/ai/PlayerCharacter.cpp:6684
namespace ns_PlayerCharacter_UpdateAnimation {
// Stand-in declarations of the classes this function touches; fields the shared headers do not have yet
// are named at their offsets.
class Actor;
struct BSTSmartPointerIntrusiveRefCount;

// The engine's reference-counting pointer.
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

// What one animation graph update needs to know.
struct BSAnimationUpdateData {
    BSAnimationUpdateData(float afDeltaTime,
                          const NiPoint3* apOptionalEyePosition = NULL,
                          IPostAnimationChannelUpdateFunctor* apUpdateFunctor = NULL,
                          unsigned short ausMinUpdateBones = 0,
                          bool abForceUpdate = false,
                          bool abCanInterpolate = true,
                          bool abVisible = true,
                          bool abEnableFootIK = true)
        : fDeltaTime(afDeltaTime)
        , pOptionalEyePosition(apOptionalEyePosition)
        , pUpdateFunctor(apUpdateFunctor)
        , usMinUpdateBones(ausMinUpdateBones)
        , bForceUpdate(abForceUpdate)
        , bCanInterpolate(abCanInterpolate)
        , bVisible(abVisible)
        , bEnableFootIK(abEnableFootIK)
    {
    }

    float fDeltaTime;
    const NiPoint3* pOptionalEyePosition;
    IPostAnimationChannelUpdateFunctor* pUpdateFunctor;
    unsigned short usMinUpdateBones;
    bool bForceUpdate;
    bool bCanInterpolate;
    bool bVisible;
    bool bEnableFootIK;
};

// The animation graph variables of one holder.
class IAnimationGraphManagerHolder {
public:
    virtual void unkvf000() = 0;
    virtual void unkvf008() = 0;
    virtual void unkvf010() = 0;
    virtual void unkvf018() = 0;
    virtual void unkvf020() = 0;
    virtual void unkvf028() = 0;
    virtual void unkvf030() = 0;
    virtual void unkvf038() = 0;
    virtual void unkvf040() = 0;
    virtual void unkvf048() = 0;
    virtual void unkvf050() = 0;
    virtual void unkvf058() = 0;
    virtual void unkvf060() = 0;
    virtual void unkvf068() = 0;
    virtual void unkvf070() = 0;
    virtual void unkvf078() = 0;
    virtual void unkvf080() = 0;
    virtual void unkvf088() = 0;
    virtual void unkvf090() = 0;
    virtual bool GetGraphVariableImpl(const BSFixedString& arName, float& arValue) const = 0;

    bool GetGraphVariable(const BSFixedString& arName, float& arValue) const
    {
        return GetGraphVariableImpl(arName, arValue);
    }

    bool SetGraphVariable(const BSFixedString& arName, float afValue);
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& arData);
};

// The form and handle part of a reference, with the primary virtual table.
class TESObjectREFRBase {
public:
    virtual void unkvf000() = 0;
    virtual void unkvf008() = 0;
    virtual void unkvf010() = 0;
    virtual void unkvf018() = 0;
    virtual void unkvf020() = 0;
    virtual void unkvf028() = 0;
    virtual void unkvf030() = 0;
    virtual void unkvf038() = 0;
    virtual void unkvf040() = 0;
    virtual void unkvf048() = 0;
    virtual void unkvf050() = 0;
    virtual void unkvf058() = 0;
    virtual void unkvf060() = 0;
    virtual void unkvf068() = 0;
    virtual void unkvf070() = 0;
    virtual void unkvf078() = 0;
    virtual void unkvf080() = 0;
    virtual void unkvf088() = 0;
    virtual void unkvf090() = 0;
    virtual void unkvf098() = 0;
    virtual void unkvf0A0() = 0;
    virtual void unkvf0A8() = 0;
    virtual void unkvf0B0() = 0;
    virtual void unkvf0B8() = 0;
    virtual void unkvf0C0() = 0;
    virtual void unkvf0C8() = 0;
    virtual void unkvf0D0() = 0;
    virtual void unkvf0D8() = 0;
    virtual void unkvf0E0() = 0;
    virtual void unkvf0E8() = 0;
    virtual void unkvf0F0() = 0;
    virtual void unkvf0F8() = 0;
    virtual void unkvf100() = 0;
    virtual void unkvf108() = 0;
    virtual void unkvf110() = 0;
    virtual void unkvf118() = 0;
    virtual void unkvf120() = 0;
    virtual void unkvf128() = 0;
    virtual void unkvf130() = 0;
    virtual void unkvf138() = 0;
    virtual void unkvf140() = 0;
    virtual void unkvf148() = 0;
    virtual void unkvf150() = 0;
    virtual void unkvf158() = 0;
    virtual void unkvf160() = 0;
    virtual void unkvf168() = 0;
    virtual void unkvf170() = 0;
    virtual void unkvf178() = 0;
    virtual void unkvf180() = 0;
    virtual void unkvf188() = 0;
    virtual void unkvf190() = 0;
    virtual void unkvf198() = 0;
    virtual void unkvf1A0() = 0;
    virtual void unkvf1A8() = 0;
    virtual void unkvf1B0() = 0;
    virtual void unkvf1B8() = 0;
    virtual void unkvf1C0() = 0;
    virtual void unkvf1C8() = 0;
    virtual void unkvf1D0() = 0;
    virtual void unkvf1D8() = 0;
    virtual void unkvf1E0() = 0;
    virtual void unkvf1E8() = 0;
    virtual void unkvf1F0() = 0;
    virtual void unkvf1F8() = 0;
    virtual void unkvf200() = 0;
    virtual void unkvf208() = 0;
    virtual void unkvf210() = 0;
    virtual void unkvf218() = 0;
    virtual void unkvf220() = 0;
    virtual void unkvf228() = 0;
    virtual void unkvf230() = 0;
    virtual void unkvf238() = 0;
    virtual void unkvf240() = 0;
    virtual void unkvf248() = 0;
    virtual void unkvf250() = 0;
    virtual void unkvf258() = 0;
    virtual void unkvf260() = 0;
    virtual void unkvf268() = 0;
    virtual void unkvf270() = 0;
    virtual void unkvf278() = 0;
    virtual void unkvf280() = 0;
    virtual void unkvf288() = 0;
    virtual void unkvf290() = 0;
    virtual void unkvf298() = 0;
    virtual void unkvf2A0() = 0;
    virtual void unkvf2A8() = 0;
    virtual void unkvf2B0() = 0;
    virtual void unkvf2B8() = 0;
    virtual void unkvf2C0() = 0;
    virtual void unkvf2C8() = 0;
    virtual void unkvf2D0() = 0;
    virtual void unkvf2D8() = 0;
    virtual void unkvf2E0() = 0;
    virtual void unkvf2E8() = 0;
    virtual void unkvf2F0() = 0;
    virtual void unkvf2F8() = 0;
    virtual void unkvf300() = 0;
    virtual void unkvf308() = 0;
    virtual void unkvf310() = 0;
    virtual void unkvf318() = 0;
    virtual void unkvf320() = 0;
    virtual void unkvf328() = 0;
    virtual void unkvf330() = 0;
    virtual void unkvf338() = 0;
    virtual void unkvf340() = 0;
    virtual void unkvf348() = 0;
    virtual void unkvf350() = 0;
    virtual void unkvf358() = 0;
    virtual void unkvf360() = 0;
    virtual void unkvf368() = 0;
    virtual void unkvf370() = 0;
    virtual void unkvf378() = 0;
    virtual void unkvf380() = 0;
    virtual void unkvf388() = 0;
    virtual void unkvf390() = 0;
    virtual void unkvf398() = 0;
    virtual void unkvf3A0() = 0;
    virtual void unkvf3A8() = 0;
    virtual void unkvf3B0() = 0;
    virtual void unkvf3B8() = 0;
    virtual void unkvf3C0() = 0;
    virtual void unkvf3C8() = 0;
    virtual void unkvf3D0() = 0;
    virtual void unkvf3D8() = 0;
    virtual void unkvf3E0() = 0;
    virtual void unkvf3E8() = 0;
    virtual void unkvf3F0() = 0;
    virtual void unkvf3F8() = 0;
    virtual void unkvf400() = 0;
    virtual void unkvf408() = 0;
    virtual void unkvf410() = 0;
    virtual void unkvf418() = 0;
    virtual void unkvf420() = 0;
    virtual void unkvf428() = 0;
    virtual void unkvf430() = 0;
    virtual void unkvf438() = 0;
    virtual void unkvf440() = 0;
    virtual void unkvf448() = 0;
    virtual void unkvf450() = 0;
    virtual void unkvf458() = 0;
    virtual void unkvf460() = 0;
    virtual void unkvf468() = 0;
    virtual void unkvf470() = 0;
    virtual void unkvf478() = 0;
    virtual void unkvf480() = 0;
    virtual void unkvf488() = 0;
    virtual void unkvf490() = 0;
    virtual void unkvf498() = 0;
    virtual void unkvf4A0() = 0;
    virtual void unkvf4A8() = 0;
    virtual void unkvf4B0() = 0;
    virtual void unkvf4B8() = 0;
    virtual void unkvf4C0() = 0;
    virtual void unkvf4C8() = 0;
    virtual void unkvf4D0() = 0;
    virtual void unkvf4D8() = 0;
    virtual void unkvf4E0() = 0;
    virtual void unkvf4E8() = 0;
    virtual void unkvf4F0() = 0;
    virtual void unkvf4F8() = 0;
    virtual void unkvf500() = 0;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(
        bool abFirstPerson) const = 0;

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
public:
    const BSAnimationUpdateData& SetupAnimationUpdateDataForReference(BSAnimationUpdateData& arData);

protected:
    bool UpdateWeaponAnimations(
        const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped,
        const BSAnimationUpdateData& arData);

public:
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};




class MagicTarget {
public:
    virtual void unkvf000() = 0;

    uint64_t pPostUpdateDispelList;
    uint64_t unk010;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t pSinksA_pBuffer;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
};

// The gun states an actor's weapon can be in.
enum GUN_STATE {
    kGunStateFireSighted = 6,
    kGunStateReloadSighted = 8
};

class CombatFormulas {
public:
    static float CalculateAimCrippleWobble(const Actor& arActor);
    static float CalculateAimModelWobble(Actor& arActor);
};

class PlayerCharacter : public Actor {
public:
    virtual void UpdateAnimation(float afDelta);

    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t pSinksA_pBuffer;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t CrimeGoldMap_pTerminator;
    uint64_t unk658;
    uint64_t CrimeGoldMap_pTable;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t StolenItemValueMap_pTerminator;
    uint64_t unk688;
    uint64_t StolenItemValueMap_pTable;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t FactionOwnerFriendsMap_pTerminator;
    uint64_t unk6E8;
    uint64_t FactionOwnerFriendsMap_pTable;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t CurrentMapMarkers_pBuffer;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t VelocityArray_pBuffer;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t RunesCast_pBuffer;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t pAnimationImageSpaceModifierA_pBuffer;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t PlayerLights_pBuffer;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t listQuestLog_m_item;
    uint64_t listQuestLog_m_pkNext;
    uint64_t listObjectives_pBuffer;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t QuestTargets_pTerminator;
    uint64_t unk810;
    uint64_t QuestTargets_pTable;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t CurrentSayOnceInfosMap_pTerminator;
    uint64_t unk840;
    uint64_t CurrentSayOnceInfosMap_pTable;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t CurrentSpeechRepeatMap_pTerminator;
    uint64_t unk870;
    uint64_t CurrentSpeechRepeatMap_pTable;
    uint64_t unk880;
    uint64_t DroppedRefList_m_pkNext;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;
    uint64_t unk8A8;
    uint64_t pCachedWorldspace;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t kQueuedTargetLoc_pWorld;
    uint64_t kQueuedTargetLoc_pInterior;
    uint64_t kQueuedTargetLoc_pTransitionTel;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t kQueuedTargetLoc_pWalkThroughDoor;
    uint64_t kQueuedTargetLoc_pfnArrivalFunc;
    uint64_t kQueuedTargetLoc_iArrivalFuncData;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t QueuedFlightLoc_pWorld;
    uint64_t QueuedFlightLoc_pInterior;
    uint64_t QueuedFlightLoc_pTransitionTel;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t QueuedFlightLoc_pWalkThroughDoor;
    uint64_t QueuedFlightLoc_pfnArrivalFunc;
    uint64_t QueuedFlightLoc_iArrivalFuncData;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t pFlightMountPathingSolution;
    uint64_t pFlightMountPreloadCell;
    uint64_t unk9D0;
    uint64_t RumorTopicInfoList_pBuffer;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t pClosestConversation;
    uint64_t pAIConversationRunning;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t spIronsightsDOFInstance_m_pObject;
    uint64_t pCurrentPrisonFaction;
    uint64_t unkA30;
    uint64_t spAutoAimDebugSphere_m_pObject;
    uint64_t pCurrHolotape;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t GrabSpringA_pBuffer;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t sp1stPersonBipedAnim_pPtr;
    uint64_t sp1stPerson3D_m_pObject;
    uint64_t p1stPersonTorso;
    uint64_t p1stPersonEye;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t pPlayerMarkerPath;
    uint64_t unkBD0;
    uint64_t pDefaultClass;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t pPendingPoison;
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint64_t unkC18;
    uint64_t pLastKnownGoodLocation;
    uint64_t sp1stPersonLight_m_pObject;
    uint64_t sp3rdPersonLight_m_pObject;
    uint64_t spPipboyLight_m_pObject;
    uint64_t spNiPipboyLight_m_pObject;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t spTargeted3D_m_pObject;
    uint64_t pCombatGroup;
    uint64_t ActorsToDisplayOnTheHUDArray_pBuffer;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t LastOneHandItemArray_pBuffer;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t pCurrentLocation;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t pResistArrestCrime;
    uint64_t pTintingData;
    uint64_t pComplexion;
    uint64_t pCharGenRace;
    uint64_t pCurrentAlchemyEffect;
    uint64_t pCurrentTemperingInventoryItem;
    uint64_t pCommandTarget;
    uint64_t pWalkThroughDoor;
    uint64_t unkD38;
    uint64_t pStimpakTarget;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t pAllowDialogueCameraScene;
    uint64_t unkD78;
    uint64_t pWeaponAmmoRef;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t pLastUsedPowerArmorMarkerPath;
    uint64_t pLastUsedThrownWeapon;
    uint64_t unkDA8;
    uint64_t LockedTerminalsA_pBuffer;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t BoneMapping1stTo3rdA_pBuffer;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint32_t CharGenHUDMode;
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    bool bStaminaTutorialShown : 1;
    bool bGoToJailQueued : 1;
    bool bDoorAutosaveQueued : 1;
    bool bSprintToggled : 1;
    bool bUseHighSpeedLoading : 1;
    bool bSceneActionActive : 1;
    bool bSayingHello : 1;
    bool bDisabledRadio : 1;
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
    bool bIdleChatter : 1;
    bool bSwitchingPerspectives : 1;
    bool bOnElevator : 1;
    bool bSayCommandResponse : 1;
    bool bInLooksMenu : 1;
    bool bPlayingTimeFrozen : 1;
    bool bEverModded : 1;
};

extern PlayerCharacter* pPlayer_2;
extern BSFixedString FixedStrings_strAimWobble;
extern BSFixedString FixedStrings_strAimWobbleSpeedMult;
extern BSFixedString FixedStrings_strAimCrippleWobble;
extern float fAimStabilityHoldBreathSpeed_uValue_str;
extern __declspec(thread) uint32_t etMemContextS;
// The per-thread allocation context, restored when the scope ends.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext)
        : uiPreviousContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 0x140ea5ab0
void PlayerCharacter::UpdateAnimation(float afDelta)
{
    PlayerCharacter* pPlayer = pPlayer_2;
    pPlayer->SetGraphVariable(FixedStrings_strAimCrippleWobble, CombatFormulas::CalculateAimCrippleWobble(*pPlayer));

    if (nGunState == kGunStateFireSighted || nGunState == kGunStateReloadSighted) {
        pPlayer_2->SetGraphVariable(
            FixedStrings_strAimWobble,
            bUsingScopeWithOverlay ? CombatFormulas::CalculateAimModelWobble(*pPlayer_2) : 0.0f);

        float fcurrentWobbleSpeed = 1.0f;
        pPlayer_2->GetGraphVariable(FixedStrings_strAimWobbleSpeedMult, fcurrentWobbleSpeed);
        if (bSteadyingWeapon) {
            float fFadedOut = fcurrentWobbleSpeed - fAimStabilityHoldBreathSpeed_uValue_str * afDelta;
            fcurrentWobbleSpeed = fFadedOut < 0.0f ? 0.0f : fFadedOut;
        } else {
            float fFadedIn = fcurrentWobbleSpeed + fAimStabilityHoldBreathSpeed_uValue_str * afDelta;
            fcurrentWobbleSpeed = fFadedIn > 1.0f ? 1.0f : fFadedIn;
        }
        pPlayer_2->SetGraphVariable(FixedStrings_strAimWobbleSpeedMult, fcurrentWobbleSpeed);
    }

    MemoryContextScope contextScope(0x73);
    BSAnimationUpdateData updateData(afDelta);
    if (UpdateAnimationGraphManager(SetupAnimationUpdateDataForReference(updateData))) {
        updateData.pUpdateFunctor = NULL;
        UpdateWeaponAnimations(GetBiped(true), updateData);
        UpdateWeaponAnimations(GetBiped(false), updateData);
    }
}
}   // namespace ns_PlayerCharacter_UpdateAnimation

// @f4 0x140eaf6b0  game/ai/PlayerCharacter.cpp:9916
#pragma push_macro("VF1")
#pragma push_macro("VF10")
#pragma push_macro("VF100")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_PlayerCharacter_UpdateMouseSprings {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> Base;
    hknpBodyId() {}
    explicit hknpBodyId(unsigned v) : Base(v) {}
    static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
};
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
        m_queryBodyInfo.m_shapeKey = ~0u;
        m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
        m_hitBodyInfo.m_shapeKey = ~0u;
        m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }
};
struct hknpRayCastQueryResult : hknpCollisionResult {};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult &) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult *getHits() const = 0;
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    void addHit(const hknpCollisionResult &);
    bool hasHit() const { return m_hits.getSize() != 0; }
    int getNumHits() const { return m_hits.getSize(); }
    const hknpCollisionResult *getHits() const { return m_hits.begin(); }
    hkInplaceArray<hknpCollisionResult, 10> m_hits;

    __forceinline hknpAllHitsCollector() { reset(); }
    ~hknpAllHitsCollector() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

struct ReadAccess {
    hknpThreadSafetyCheck *check;
    __forceinline ReadAccess(hknpThreadSafetyCheck *c) : check(c) { check->acquireReadAccess(); }
    __forceinline ~ReadAccess() { check->releaseReadAccess(); }
};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    unsigned m_collisionFilterInfo;
    char pad48[0x90 - 0x48];
    const hkTransformf &getTransform() const { return m_transform; }
};
class hknpWorld : public hkReferencedObject {
public:
    char pad010[0x10];
    hknpBody *m_bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody &getBody(hknpBodyId id) const {
        ReadAccess access(&m_threadSafetyCheck);
        return m_bodies[(int)id.value()];
    }
    __forceinline const hkTransformf &getTransform(hknpBodyId id) const {
        ReadAccess access(&m_threadSafetyCheck);
        return getBody(id).getTransform();
    }
};
class hknpBSWorld : public hknpWorld {};

class bhkPickData;
class bhkWorld {
public:
    char pad00[0x60];
    hknpBSWorld *spWorldNP;
    bool PickObject(bhkPickData &arPickData);
};

class hknpBSMouseSpringAction : public hkReferencedObject {
public:
    char pad10[0x8];
    hknpBodyId m_bodyId;
    const hkVector4f &getWorldPosition() const;
    const hkVector4f &getLocalPosition() const;
    void setWorldPosition(const hkVector4f &worldPosition);
    void setGoalRotation(const hkRotationf &arUserRotation, const hkTransformf &arUserWorldTransf);
    int applyActionForPhysicsUpdate(hknpWorld *apWorld, float aDeltaTime);
};

extern void hknpBSWorld_markForRead(const hknpBSWorld *self);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *self);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *self);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

struct bhkWorldReadLock {
    hknpBSWorld *world;
    int mode;
    __forceinline bhkWorldReadLock(bhkWorld *apWorld) : world(apWorld->spWorldNP), mode(0) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world)
                hknpBSWorld_markForRead(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    __forceinline bhkWorldReadLock(hknpBSWorld *apWorld) : mode(0) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = apWorld;
            hknpBSWorld_markForRead(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    __forceinline ~bhkWorldReadLock() {
        if (world) {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
};
struct NiPoint4 {
    __m128 v;
};
class NiMatrix3 {
public:
    NiPoint4 entry[3];
    void FromEulerAnglesZYX(float fZAngle, float fYAngle, float fXAngle);
};
class NiTransform {
public:
    NiMatrix3 rotate;
    union {
        struct {
            NiPoint3 translate;
            float scale;
        };
        __m128 translateAndScale;
    };
};

class NiAVObject : public NiRefObject {
public:
    char pad10[0x60];
    NiTransform world;
};
class NiNode : public NiAVObject {};


template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T *p) : m_pObject(p) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
};

class CFilter {
public:
    unsigned uiFilter;
    CFilter() {}
    CFilter(unsigned auiFilter) : uiFilter(auiFilter) {}
    unsigned short GetGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned short GetLayerAndFlags() const { return static_cast<unsigned short>(uiFilter); }
};

class bhkCollisionQueryCollector;
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arDir, float afLength);
    NiAVObject *GetNiAVObject(const hknpCollisionResult &arResult) const;
    float GetHitFraction(const hknpCollisionResult &arResult) const;
    void SetAllHitsCollector(hknpCollisionQueryCollector *apCollector) {
        pnpCollector = apCollector;
        eCollectorType = 0;
    }
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
};
class bhkCharacterController {
public:
    char pad000[0x388];
    int eCurrentState;
    bhkNPCollisionObject *GetSupportBody() const;
};

#define VF1(n) virtual void vf##n();
#define VF10(n) VF1(n##0) VF1(n##1) VF1(n##2) VF1(n##3) VF1(n##4) VF1(n##5) VF1(n##6) VF1(n##7) VF1(n##8) VF1(n##9)
#define VF100(n) VF10(n##0) VF10(n##1) VF10(n##2) VF10(n##3) VF10(n##4) VF10(n##5) VF10(n##6) VF10(n##7) VF10(n##8) VF10(n##9)
class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x18];
};
class bhkWorld;
class TESObjectCELL {
public:
    bhkWorld *GetbhkWorld() const;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    VF100(1) VF100(2) VF10(30) VF10(31) VF10(32)
    char pad30[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    TESObjectCELL *GetParentCell() const { return pParentCell; }
    static TESObjectREFR *FindReferenceFor3D(NiAVObject *apAVObjectIn);
};
class Actor : public TESObjectREFR {
public:
    virtual void GetEyeVector(NiPoint3 &arOrigin, NiPoint3 &arDirection, bool abIncludeCameraOffset) const;
    CFilter GetCollisionFilter() const;
    bhkCharacterController *GetCharController() const;
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

class TESCameraState {
public:
    char pad00[0x20];
    unsigned id;
};
class TESCamera {
public:
    char pad00[0x28];
    TESCameraState *currentState;
    bool GetCameraRoot(NiPointer<NiNode> &aspRoot);
};
class PlayerCamera : public TESCamera {
public:
    bool IsInFreeCameraMode() const { return currentState && currentState->id >= 8; }
};

template <class T> class GrabArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T &operator[](unsigned auiIndex) { return static_cast<T *>(data)[auiIndex]; }
};

class PlayerCharacter : public Actor {
public:
    char pad0c0[0xb38 - 0xc0];
    GrabArray<hkRefPtr<hknpBSMouseSpringAction> > GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    char padb68[0xce8 - 0xb68];
    int eGrabType;
    char padcec[0xdfe - 0xcec];
    unsigned char ucFlagsdfe;

    void UpdateMouseSprings();
    void DestroyMouseSprings();
};

extern PlayerCharacter *pPlayer_2;
static inline PlayerCharacter *GetPlayerSingleton() { return pPlayer_2; }
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern SettingT<GameSettingCollection> fZKeyMaxContactDistance;
extern SettingT<GameSettingCollection> fZKeyMaxContactMassRatio;
extern float fHk2BSScaleSC_PlayerCharacter;
extern float fBS2HkScaleSC_PlayerCharacter;
extern int bhkWorld_uiNumPhysicsStepsS;
extern float bhkWorld_fPhysicsUpdateTimeS;
extern const __m128 vBS2HkScaleSC_PlayerCharacter;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMIdentityR3;

static __forceinline void ToHavok(hkTransformf &arOut, const NiTransform &arIn) {
    arOut.getRotation().getColumn(0).m_quad = _mm_and_ps(arIn.rotate.entry[0].v, DirectX_g_XMMask3);
    arOut.getRotation().getColumn(1).m_quad = _mm_and_ps(arIn.rotate.entry[1].v, DirectX_g_XMMask3);
    arOut.getRotation().getColumn(2).m_quad = _mm_and_ps(arIn.rotate.entry[2].v, DirectX_g_XMMask3);
    _mm_store_si128(reinterpret_cast<__m128i *>(&arOut.getTranslation().m_quad),
                    _mm_or_si128(_mm_castps_si128(_mm_mul_ps(arIn.translateAndScale, vBS2HkScaleSC_PlayerCharacter)), _mm_castps_si128(DirectX_g_XMIdentityR3)));
}

static __forceinline void ToHavok(hkRotationf &arOut, const NiMatrix3 &arIn) {
    arOut.getColumn(0).m_quad = _mm_and_ps(arIn.entry[0].v, DirectX_g_XMMask3);
    arOut.getColumn(1).m_quad = _mm_and_ps(arIn.entry[1].v, DirectX_g_XMMask3);
    arOut.getColumn(2).m_quad = _mm_and_ps(arIn.entry[2].v, DirectX_g_XMMask3);
}

// src: PC_PDB_2019 0x140eaf6b0
void PlayerCharacter::UpdateMouseSprings() {
    NiPointer<TESObjectREFR> spgrab;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hGrabbedObject, spgrab);
    if (spgrab && GrabSpringA[0].val() && GrabSpringA[0]->m_bodyId.isValid()) {
        bhkWorld *pWorld = GetPlayerSingleton()->GetParentCell()->GetbhkWorld();
        hknpBSWorld *pnpWorld = pWorld->spWorldNP;
        hkTransformf firstGrabBodyTransform;
        CFilter bodyFilter;
        {
            bhkWorldReadLock lock(pWorld);
            firstGrabBodyTransform = pnpWorld->getTransform(GrabSpringA[0]->m_bodyId);
            bodyFilter.uiFilter = pnpWorld->getBody(GrabSpringA[0]->m_bodyId).m_collisionFilterInfo;
        }
        bhkCharacterController *pController = GetCharController();
        if (pController && pController->eCurrentState == 1 && pController->GetSupportBody() &&
            pController->GetSupportBody()->GetBodyId() == GrabSpringA[0]->m_bodyId) {
            DestroyMouseSprings();
            return;
        }
        float fDistance = fGrabDistance;
        NiPoint3 origin;
        NiPoint3 dir;
        GetEyeVector(origin, dir, eGrabType == 1);
        NiPointer<NiNode> spcameraRoot;
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraRoot(spcameraRoot);
        if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsInFreeCameraMode() && !(ucFlagsdfe & 0x10) && spcameraRoot)
            origin = spcameraRoot->world.translate;
        {
            bhkWorldReadLock lock(pnpWorld);
            bhkPickData pd(CFilter((pPlayer_2->GetCollisionFilter().GetGroup() << 16) | bodyFilter.GetLayerAndFlags()), origin, dir, fDistance);
            hknpAllHitsCollector collector;
            pd.SetAllHitsCollector(&collector);
            if (pWorld->PickObject(pd)) {
                float fFraction = 1.0f;
                for (int i = 0; fFraction == 1.0f && i < collector.getNumHits(); ++i) {
                    const hknpCollisionResult &hit = collector.getHits()[i];
                    NiAVObject *pAVObject = pd.GetNiAVObject(hit);
                    if (pAVObject) {
                        NiPointer<TESObjectREFR> spRef(TESObjectREFR::FindReferenceFor3D(pAVObject));
                        if (spRef) {
                            if (spRef != spgrab && spRef != pPlayer_2)
                                fFraction = pd.GetHitFraction(hit);
                        }
                    }
                }
                float fNewDistance = fFraction * fDistance;
                fDistance = fNewDistance < 0.0f ? 0.0f : fNewDistance;
                if (eGrabType == 2)
                    fGrabDistance = fDistance;
            }
        }
        const hkVector4f &worldPosition = GrabSpringA[0]->getWorldPosition();
        hkVector4f connectionPoint;
        connectionPoint.setTransformedPos(firstGrabBodyTransform, GrabSpringA[0]->getLocalPosition());
        connectionPoint.sub(worldPosition);
        float fLength = connectionPoint.length<3>().getReal() * fHk2BSScaleSC_PlayerCharacter;
        if (eGrabType != 2 && fLength > 96.0f) {
            DestroyMouseSprings();
        } else if (fLength > fZKeyMaxContactDistance.uValue.f && fZKeyMaxContactMassRatio.uValue.f < 1.0f) {
            DestroyMouseSprings();
        } else {
            NiPoint3 worldPos = origin + dir * fDistance;
            if (eGrabType == 2)
                worldPos += dir * 30.0f;
            hkVector4f worldPosHK;
            worldPosHK(3) = 0.0f;
            worldPosHK(0) = worldPos.x * fBS2HkScaleSC_PlayerCharacter;
            worldPosHK(1) = worldPos.y * fBS2HkScaleSC_PlayerCharacter;
            worldPosHK(2) = worldPos.z * fBS2HkScaleSC_PlayerCharacter;
            for (unsigned i = 0; i < GrabSpringA.size; ++i)
                GrabSpringA[i]->setWorldPosition(worldPosHK);
            if (spcameraRoot) {
                hkTransformf cameraTransfHK;
                ToHavok(cameraTransfHK, spcameraRoot->world);
                NiMatrix3 grabUserRotation;
                grabUserRotation.FromEulerAnglesZYX(GrabUserRotation.z, GrabUserRotation.x, GrabUserRotation.y);
                hkRotationf grabUserRotationHK;
                ToHavok(grabUserRotationHK, grabUserRotation);
                for (unsigned i = 0; i < GrabSpringA.size; ++i)
                    GrabSpringA[i]->setGoalRotation(grabUserRotationHK, cameraTransfHK);
            }
            if (bhkWorld_uiNumPhysicsStepsS == 0) {
                hknpBSWorld *pnpUpdateWorld = pWorld->spWorldNP;
                for (unsigned i = 0; i < GrabSpringA.size; ++i)
                    GrabSpringA[i]->applyActionForPhysicsUpdate(pnpUpdateWorld, bhkWorld_fPhysicsUpdateTimeS);
            }
        }
    } else {
        DestroyMouseSprings();
    }
}
}   // namespace ns_PlayerCharacter_UpdateMouseSprings
#pragma pop_macro("VF1")
#pragma pop_macro("VF10")
#pragma pop_macro("VF100")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140eb9410  game/ai/PlayerCharacter.cpp:16045
namespace ns_PlayerCharacter_ShowPipboyLight {
class NiAVObject;
class NiNode;
class NiLight;
class TESObjectLIGH;
class TESDataHandler;
class BGSAddonNode;
class BGSDefaultObjectManager;
class ShadowSceneNode;
class PipboyLightEvent;

template<class TPointee> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TPointee* pObject) : m_pObject(0) { *this = pObject; }
    NiPointer(const NiPointer& other) : m_pObject(0) { *this = other; }
    ~NiPointer() { TPointee* pObject = m_pObject; if (pObject) pObject->DecRefCount(); }
    NiPointer& operator=(TPointee* pObject)
    {
        TPointee* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject) pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject)
        {
            TPointee* pOld = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject) m_pObject->IncRefCount();
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    operator bool() const { return m_pObject != 0; }
    operator TPointee*() const { return m_pObject; }
    TPointee* operator->() const { return m_pObject; }
    TPointee* m_pObject;
};

struct AddonListNode
{
    uint8_t OptionalValue_AlignedBuffer[8];
    AddonListNode* unknown008;
};

class NiObject : public NiRefObject
{
public:
    virtual AddonListNode* unknownVirtual010();
    virtual void unknownVirtual018();
    virtual NiNode* IsNode();
};

class NiAVObject : public NiObject
{
public:
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void SetAppCulled(bool abCulled);
    uint8_t unknown010[0x18];
    NiNode* m_pkParent;
    uint8_t unknown030[0x114];
    uint32_t unknown144;
};

class NiNode : public NiAVObject
{
public:
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void DetachChild(NiAVObject* pChild);
};

class NiLight : public NiAVObject
{
};


class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    bool WornHasKeyword(BGSKeyword* pKeyword) const;
};

class Actor : public TESObjectREFR
{
};

class TESObjectLIGH : public TESForm
{
public:
    NiLight* GenDynamic(TESObjectREFR* pRef, NiAVObject* pObject, bool ab1, bool ab2, bool ab3, NiPointer<BSLight>* pLight, float f1, bool ab4);
    uint8_t unknown020[0x130];
    uint32_t data_color;
    uint32_t data_flags;
};

class BGSAddonNode
{
public:
    uint8_t OptionalValue_AlignedBuffer[0xb8];
    TESObjectLIGH* pLight;
};

class TESDataHandler
{
public:
    BGSAddonNode* GetAddonNode(unsigned int uiIndex);
};

class BGSDefaultObjectManager
{
public:
    uint8_t OptionalValue_AlignedBuffer[0xbc8];
    TESForm* unknown0bc8;
};

template<class TEvent> class BSTEventSource
{
public:
    void Notify(const TEvent& event);
    uint8_t OptionalValue_AlignedBuffer[0x58];
};

class PipboyLightEvent
{
public:
    bool OptionalValue_AlignedBuffer;
    bool OptionalValue_hasValue;
};

class BSTGlobalEvent
{
public:
    class KillSDMEventSource
    {
    };

    template<class TEvent> class EventSource
    {
    public:
        EventSource(KillSDMEventSource* pSource);
        uint8_t OptionalValue_AlignedBuffer[0x10];
        BSTEventSource<TEvent> unknown010;
    };

    uint8_t OptionalValue_AlignedBuffer[0x10];
    KillSDMEventSource unknown010;
};

class ShadowSceneNode
{
public:
    void RemoveLight(const NiPointer<BSLight>& spLight);
};

namespace PowerArmor
{
    BGSKeyword* GetPipboyLightOverrideKeyword();
    TESObjectLIGH* GetPipboyLightOverride();
    bool QActorInPowerArmor(const Actor& actor);
}

int BSVisit_TraverseScenegraphNodes_lambda_72a26a41(NiAVObject* pObject, const void* pLambda); // BSVisit::TraverseScenegraphNodes (src: PDB 1.10.155)
int BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997(NiAVObject* pObject, const void* pLambda); // BSVisit::TraverseScenegraphAVObjects (src: PDB 1.10.155)
void EnableLightEffects(NiNode* pNode, bool abShow, bool abSkip); // EnableLightEffects (src: f4decomp symbol map)

extern bool bStartPipboyLight;
extern bool bPipboyEffectColorOnLight_uValue_str;
extern float fPipboyEffectColorG_uValue_str;
extern float fPipboyEffectColorB_uValue_str;
extern float real_437f0000;
extern float fPipboyEffectColorR_uValue_str;
extern float real_3f400000;
extern float real_3f63d70a;
extern float real_3f4ccccd;
extern float fPipboyEffectColorSaturationOnLight_uValue_str;
extern float fPipboyLightShadowDepthBias_uValue_str;
extern ShadowSceneNode* BSShaderManager_St;
extern BSTGlobalEvent::EventSource<PipboyLightEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
extern BSTGlobalEvent::EventSource<PipboyLightEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern AddonListNode BSValueNode_ms_RTTI;

class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    void ShowPipboyLight(bool abShow, bool abSkipEffects);
protected:
    void ShowHidePipboyFX(bool abShow);
public:
    uint8_t unknown008[0xb70];
    NiPointer<NiNode> sp1stPerson3D;
    uint8_t unknown0b80[0xb8];
    NiPointer<BSLight> spPipboyLight;
    NiPointer<NiLight> spNiPipboyLight;
    uint8_t unknown0c48[0x1c8];
};

// src: PC_PDB_2019 0x140eb9410
void PlayerCharacter::ShowPipboyLight(bool abShow, bool abSkipEffects)
{
    TESObjectLIGH* plightObj = 0;
    bool bDefaultLight; // Q14: marks the default light object, kept for the bytes (the PDB lists no such local)
    NiPointer<NiNode> spNode;
    bDefaultLight = false;
    NiAVObject* pObject3D = Get3D(false); // Q14: the player's third-person object, kept for the bytes (the PDB lists no such local)
    {
        TESObjectLIGH** ppLight = &plightObj;
        TESObjectLIGH* pFound = 0;
        NiPointer<NiNode> spFoundNode;
        auto traverseLambda = [&](NiAVObject* pObject2) -> int {
            if (pObject2)
            {
                AddonListNode* pNode = pObject2->unknownVirtual010();
                while (pNode && pNode != &BSValueNode_ms_RTTI)
                    pNode = pNode->unknown008;
                if (pNode)
                {
                    BGSAddonNode* pAddon = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetAddonNode(pObject2->unknown144);
                    if (pAddon)
                        pFound = pAddon->pLight;
                    if (pFound && ((pFound->data_flags >> 5) & 1))
                        spFoundNode = (NiNode*)pObject2;
                }
            }
            return pFound ? 1 : 0;
        };
        BSVisit_TraverseScenegraphNodes_lambda_72a26a41(pObject3D, &traverseLambda);
        if (pFound && spFoundNode)
            *ppLight = pFound;
        spNode = spFoundNode;
    }
    if (abShow)
    {
        if (!spPipboyLight)
        {
            if (!spNode && !pObject3D)
            {
                bStartPipboyLight = true;
            }
            else
            {
                if (!plightObj)
                {
                    if (WornHasKeyword(PowerArmor::GetPipboyLightOverrideKeyword()))
                    {
                        plightObj = PowerArmor::GetPipboyLightOverride();
                    }
                    else
                    {
                        TESForm* pForm = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().unknown0bc8;
                        if (pForm && pForm->cFormType == 0x22) // kFormTypeLIGH
                            plightObj = (TESObjectLIGH*)pForm;
                        else
                            plightObj = 0;
                        bDefaultLight = true;
                    }
                }
                if (plightObj)
                {
                    if (bPipboyEffectColorOnLight_uValue_str && bDefaultLight)
                    {
                        float fScale = real_437f0000;
                        float fBlue = fPipboyEffectColorG_uValue_str * fScale;
                        float fGreen = fPipboyEffectColorB_uValue_str * fScale;
                        float fRed = fPipboyEffectColorR_uValue_str * fScale;
                        float fLength = fBlue * fBlue * real_3f63d70a;
                        fLength += fRed * fRed * real_3f400000;
                        fLength += fGreen * fGreen * real_3f4ccccd;
                        fLength = sqrtf(fLength);
                        fRed = (fRed - fLength) * fPipboyEffectColorSaturationOnLight_uValue_str + fLength;
                        fBlue = (fBlue - fLength) * fPipboyEffectColorSaturationOnLight_uValue_str + fLength;
                        fGreen = (fGreen - fLength) * fPipboyEffectColorSaturationOnLight_uValue_str + fLength;
                        if (fRed > fScale)
                            fRed = fScale;
                        else if (fRed < 0.0f)
                            fRed = 0.0f;
                        if (fBlue > fScale)
                            fBlue = fScale;
                        else if (fBlue < 0.0f)
                            fBlue = 0.0f;
                        if (fGreen > fScale)
                            fGreen = fScale;
                        else if (fGreen < 0.0f)
                            fGreen = 0.0f;
                        plightObj->data_color = (uint32_t)(((unsigned char)(int)fRed | ((unsigned short)(unsigned char)(int)fBlue << 8)) | ((uint32_t)(unsigned char)(int)fGreen << 16));
                    }
                    spNiPipboyLight = plightObj->GenDynamic(0, spNode ? spNode : pObject3D, true, true, false, &spPipboyLight, fPipboyLightShadowDepthBias_uValue_str, false);
                    if (spPipboyLight && !Is3rdPersonVisible())
                    {
                        if (spNiPipboyLight && spNiPipboyLight->m_pkParent)
                            spNiPipboyLight->m_pkParent->DetachChild(spNiPipboyLight);
                    }
                }
                goto effects;
                }
            }
        }
    else if (spPipboyLight)
    {
        if (BSShaderManager_St)
            BSShaderManager_St->RemoveLight(spPipboyLight);
        if (spNiPipboyLight && spNiPipboyLight->m_pkParent)
            spNiPipboyLight->m_pkParent->DetachChild(spNiPipboyLight);
        spPipboyLight = 0;
        spNiPipboyLight = 0;
        goto effects;
    }
    goto notify;
effects:
    if (!abSkipEffects)
    {
        if (spNode)
        {
            auto traverseLambda2 = [&](NiAVObject* pObject) { pObject->SetAppCulled(!abShow); };
            BSVisit_TraverseScenegraphAVObjects_lambda_06eeb997(spNode.m_pObject, &traverseLambda2);
            if (!PowerArmor::QActorInPowerArmor(*this))
                ShowHidePipboyFX(false);
        }
        else if (!WornHasKeyword(PowerArmor::GetPipboyLightOverrideKeyword()))
        {
            ShowHidePipboyFX(abShow);
        }
        else
        {
            NiAVObject* pObject = Get3D(false);
            if (pObject)
                EnableLightEffects(pObject->IsNode(), abShow, false);
            if (sp1stPerson3D)
                EnableLightEffects(sp1stPerson3D, abShow, false);
        }
    }
notify:
    ;
    PipboyLightEvent event;
    event.OptionalValue_AlignedBuffer = spPipboyLight ? true : false;
    event.OptionalValue_hasValue = true;
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent) BSTGlobalEvent::EventSource<PipboyLightEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unknown010);
    BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent->unknown010.Notify(event);
}
}   // namespace ns_PlayerCharacter_ShowPipboyLight

// @f4 0x140ebe600  game/ai/PlayerCharacter.cpp:3014
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UpdateActor3DPosition {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

inline __m128 LoadEntry(const NiPoint4& kEntry)
{
    return _mm_load_ps(kEntry.m_pt);
}

inline void StoreEntry(NiPoint4& kEntry, __m128 kValue)
{
    _mm_store_ps(kEntry.m_pt, kValue);
}

struct NiSimd
{
    __m128 m;
};

inline __m128 Mul(NiSimd a, NiSimd b)
{
    return _mm_mul_ps(a.m, b.m);
}

inline void AddMul(__m128& r, NiSimd a, NiSimd b)
{
    r = _mm_add_ps(r, _mm_mul_ps(a.m, b.m));
}

class NiMatrix3
{
public:
    NiMatrix3() {}

    float GetEntry(unsigned int uiRow, unsigned int uiCol) const { return m_pEntry[uiCol].m_pt[uiRow]; }

    void SetRows(const DirectX::XMMATRIX& kMatrix)
    {
        StoreEntry(m_pEntry[0], kMatrix.r[0]);
        StoreEntry(m_pEntry[1], kMatrix.r[1]);
        StoreEntry(m_pEntry[2], kMatrix.r[2]);
    }

    void MakeXRotation(float fAngle)
    {
        SetRows(DirectX::XMMatrixRotationX(-fAngle));
    }

    void MakeYRotation(float fAngle)
    {
        SetRows(DirectX::XMMatrixRotationY(-fAngle));
    }

    void MakeZRotation(float fAngle)
    {
        SetRows(DirectX::XMMatrixRotationZ(-fAngle));
    }

    // Q14: each row names its x, y and z splats as NiSimd values, so the x product is evaluated first; the split
    // only decides the operand order of the row products.
    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        NiMatrix3 result;
        struct { __m128 r0, r1, r2; } kRows;
        const NiSimd kEntry0 = { LoadEntry(m_pEntry[0]) };
        const NiSimd kEntry2 = { LoadEntry(m_pEntry[2]) };
        const NiSimd kEntry1 = { LoadEntry(m_pEntry[1]) };
        const __m128 aEntry0 = LoadEntry(mat.m_pEntry[0]);
        const __m128 aEntry1 = LoadEntry(mat.m_pEntry[1]);
        const __m128 aEntry2 = LoadEntry(mat.m_pEntry[2]);
        const NiSimd kX0 = { DirectX::XMVectorSplatX(aEntry0) };
        const NiSimd kY0 = { DirectX::XMVectorSplatY(aEntry0) };
        const NiSimd kZ0 = { DirectX::XMVectorSplatZ(aEntry0) };
        kRows.r0 = _mm_add_ps(_mm_add_ps(Mul(kX0, kEntry0), Mul(kY0, kEntry1)), Mul(kZ0, kEntry2));
        const NiSimd kX1 = { DirectX::XMVectorSplatX(aEntry1) };
        const NiSimd kY1 = { DirectX::XMVectorSplatY(aEntry1) };
        const NiSimd kZ1 = { DirectX::XMVectorSplatZ(aEntry1) };
        kRows.r1 = _mm_add_ps(_mm_add_ps(Mul(kX1, kEntry0), Mul(kY1, kEntry1)), Mul(kZ1, kEntry2));
        const NiSimd kX2 = { DirectX::XMVectorSplatX(aEntry2) };
        const NiSimd kY2 = { DirectX::XMVectorSplatY(aEntry2) };
        const NiSimd kZ2 = { DirectX::XMVectorSplatZ(aEntry2) };
        kRows.r2 = _mm_add_ps(_mm_add_ps(Mul(kX2, kEntry0), Mul(kY2, kEntry1)), Mul(kZ2, kEntry2));
        StoreEntry(result.m_pEntry[0], kRows.r0);
        StoreEntry(result.m_pEntry[1], kRows.r1);
        StoreEntry(result.m_pEntry[2], kRows.r2);
        return result;
    }

    NiMatrix3& operator*=(const NiMatrix3& mat)
    {
        *this = *this * mat;
        return *this;
    }

    void MultiplyTranspose(const NiPoint3& kPt, NiPoint3& kResult) const
    {
        float fX = GetEntry(0, 0) * kPt.x + GetEntry(1, 0) * kPt.y + GetEntry(2, 0) * kPt.z;
        float fY = GetEntry(0, 1) * kPt.x + GetEntry(1, 1) * kPt.y + GetEntry(2, 1) * kPt.z;
        float fZ = GetEntry(0, 2) * kPt.x + GetEntry(1, 2) * kPt.y + GetEntry(2, 2) * kPt.z;
        kResult.x = fX;
        kResult.y = fY;
        kResult.z = fZ;
    }

    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        for (unsigned int i = 0; i < 3; i++)
            m_pEntry[i] = arOther.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();

    const NiPoint3& GetWorldTranslate() const { return m_WorldTransform.m_Translate; }
    const NiMatrix3& GetWorldRotate() const { return m_WorldTransform.m_Rotate; }

    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    NiTransform m_LocalTransform;
    NiTransform m_WorldTransform;
};

class NiNode : public NiAVObject
{
};

class NiLight : public NiAVObject
{
};

class bhkCharacterController
{
public:
    float GetPitchAngle() const { return fPitchAngle; }
    float GetRollAngle() const { return fRollAngle; }

    uint8_t unk000[0x334];
    float fPitchAngle;
    float fRollAngle;
};

class BGSBodyPart : public BSFixedString
{
};

class BGSBodyPartDefs
{
public:
    enum LIMB_ENUM
    {
        LIMB_EYE = 0x12
    };
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM eLimb) const;
};

class ActorPrimary
{
public:
    virtual ~ActorPrimary();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Actor : public ActorPrimary, public BSHandleRefObject
{
public:
    virtual ~Actor();

    float GetLooking() const;
    BGSBodyPartData* GetBodyPartData() const;
    bool IsOnMount() const;
    bool GetMount(NiPointer<Actor>& spMount) const;
    bhkCharacterController* GetCharController() const;

    uint8_t unk030[0xd0 - 0x30];
    NiPoint3 Location;
    uint8_t unk0dc[0x490 - 0xdc];
};

class PlayerCamera
{
public:
    bool IsCameraDrivingLooking() const;
    void Get1stPersonCameraPosition(NiPoint3& kPosition);
    void Get1stPersonGeometryOffset(NiPoint3& kOffset) const;
};


class hkbBlendCurveUtils
{
public:
    static float evaluateBlendCurve(int iMode, float fValue);
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* pRoot, const BSFixedString& kName, bool bSearch, bool bRecursive);
};

class TESObjectLIGH
{
public:
    static NiNode* GetLightAttachNode(NiAVObject* pObject);
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;
extern float fSecondsToBlendOut1stPersonRotationOffset_uValue_str;
extern bool bBlendInFirstPersonRotation;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
    virtual void unknown008(); virtual void unknown010(); virtual void unknown018(); virtual void unknown020();
    virtual void unknown028(); virtual void unknown030(); virtual void unknown038(); virtual void unknown040();
    virtual void unknown048(); virtual void unknown050(); virtual void unknown058(); virtual void unknown060();
    virtual void unknown068(); virtual void unknown070(); virtual void unknown078(); virtual void unknown080();
    virtual void unknown088(); virtual void unknown090(); virtual void unknown098(); virtual void unknown0a0();
    virtual void unknown0a8(); virtual void unknown0b0(); virtual void unknown0b8(); virtual void unknown0c0();
    virtual void unknown0c8(); virtual void unknown0d0(); virtual void unknown0d8(); virtual void unknown0e0();
    virtual void unknown0e8(); virtual void unknown0f0(); virtual void unknown0f8(); virtual void unknown100();
    virtual void unknown108(); virtual void unknown110(); virtual void unknown118(); virtual void unknown120();
    virtual void unknown128(); virtual void unknown130(); virtual void unknown138(); virtual void unknown140();
    virtual void unknown148(); virtual void unknown150(); virtual void unknown158(); virtual void unknown160();
    virtual void unknown168(); virtual void unknown170(); virtual void unknown178(); virtual void unknown180();
    virtual void unknown188(); virtual void unknown190(); virtual void unknown198(); virtual void unknown1a0();
    virtual void unknown1a8(); virtual void unknown1b0(); virtual void unknown1b8(); virtual void unknown1c0();
    virtual void unknown1c8(); virtual void unknown1d0(); virtual void unknown1d8(); virtual void unknown1e0();
    virtual void unknown1e8(); virtual void unknown1f0(); virtual void unknown1f8(); virtual void unknown200();
    virtual void unknown208(); virtual void unknown210(); virtual void unknown218(); virtual void unknown220();
    virtual void unknown228(); virtual void unknown230(); virtual void unknown238(); virtual void unknown240();
    virtual void unknown248(); virtual void unknown250(); virtual void unknown258(); virtual void unknown260();
    virtual void unknown268(); virtual void unknown270(); virtual void unknown278(); virtual void unknown280();
    virtual void unknown288(); virtual void unknown290(); virtual void unknown298(); virtual void unknown2a0();
    virtual void unknown2a8(); virtual void unknown2b0(); virtual void unknown2b8(); virtual void unknown2c0();
    virtual void unknown2c8(); virtual void unknown2d0(); virtual void unknown2d8(); virtual void unknown2e0();
    virtual void unknown2e8(); virtual void unknown2f0(); virtual void unknown2f8(); virtual void unknown300();
    virtual void unknown308(); virtual void unknown310(); virtual void unknown318(); virtual void unknown320();
    virtual void unknown328(); virtual void unknown330(); virtual void unknown338(); virtual void unknown340();
    virtual void unknown348(); virtual void unknown350(); virtual void unknown358(); virtual void unknown360();
    virtual void unknown368(); virtual void unknown370(); virtual void unknown378(); virtual void unknown380();
    virtual void unknown388(); virtual void unknown390(); virtual void unknown398(); virtual void unknown3a0();
    virtual void unknown3a8(); virtual void unknown3b0(); virtual void unknown3b8(); virtual void unknown3c0();
    virtual void unknown3c8(); virtual void unknown3d0(); virtual void unknown3d8(); virtual void unknown3e0();
    virtual void unknown3e8(); virtual void unknown3f0(); virtual void unknown3f8(); virtual void unknown400();
    virtual void unknown408(); virtual void unknown410(); virtual void unknown418(); virtual void unknown420();
    virtual void unknown428(); virtual void unknown430(); virtual void unknown438(); virtual void unknown440();
    virtual void unknown448(); virtual void unknown450();
    virtual NiAVObject* Get3D(bool bFirstPerson) const;
    virtual void unknown460();
    virtual void unknown468();
    virtual bool Is3rdPersonVisible() const;
    virtual void unknown478(); virtual void unknown480(); virtual void unknown488(); virtual void unknown490();
    virtual void unknown498(); virtual void unknown4a0(); virtual void unknown4a8(); virtual void unknown4b0();
    virtual void unknown4b8(); virtual void unknown4c0(); virtual void unknown4c8(); virtual void unknown4d0();
    virtual void unknown4d8(); virtual void unknown4e0(); virtual void unknown4e8(); virtual void unknown4f0();
    virtual void unknown4f8(); virtual void unknown500(); virtual void unknown508(); virtual void unknown510();
    virtual void unknown518(); virtual void unknown520(); virtual void unknown528(); virtual void unknown530();
    virtual void unknown538(); virtual void unknown540(); virtual void unknown548(); virtual void unknown550();
    virtual void unknown558(); virtual void unknown560(); virtual void unknown568(); virtual void unknown570();
    virtual void unknown578(); virtual void unknown580(); virtual void unknown588(); virtual void unknown590();
    virtual void unknown598(); virtual void unknown5a0(); virtual void unknown5a8(); virtual void unknown5b0();
    virtual void unknown5b8(); virtual void unknown5c0(); virtual void unknown5c8(); virtual void unknown5d0();
    virtual void unknown5d8(); virtual void unknown5e0(); virtual void unknown5e8(); virtual void unknown5f0();
    virtual void unknown5f8(); virtual void unknown600(); virtual void unknown608(); virtual void unknown610();
    virtual void unknown618(); virtual void unknown620(); virtual void unknown628(); virtual void unknown630();
    virtual float GetHeading() const;

    bool IsBlendingOutFirstPersonOffset() const { return bBlendOutFirstPersonOffset; }

protected:
    virtual void UpdateActor3DPosition();

public:
    uint8_t unk490[0xc40 - 0x490];
    NiPointer<NiLight> spNiPipboyLight;
    uint8_t unkc48[0xd54 - 0xc48];
    float fTimeBlendingOutFirstPersonOffset;
    uint8_t unkd58[0xe01 - 0xd58];
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
};

// src: PC_PDB_2019 0x140ebe600
void PlayerCharacter::UpdateActor3DPosition()
{
    NiAVObject* p3D = Get3D(true);
    NiMatrix3 rot;
    rot.MakeZRotation(GetHeading());

    if (p3D)
    {
        float fBlend = 1.0f;
        float fLooking = GetLooking();
        if (IsBlendingOutFirstPersonOffset())
        {
            float fDelta = appTimer_fDelta;
            fTimeBlendingOutFirstPersonOffset += BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult() * fDelta;
            if (fTimeBlendingOutFirstPersonOffset >= fSecondsToBlendOut1stPersonRotationOffset_uValue_str)
            {
                bBlendOutFirstPersonOffset = false;
                bBlendInFirstPersonRotation = false;
            }
            else
            {
                fBlend = 1.0f - hkbBlendCurveUtils::evaluateBlendCurve(0, fTimeBlendingOutFirstPersonOffset / fSecondsToBlendOut1stPersonRotationOffset_uValue_str);
                if (bBlendInFirstPersonRotation)
                    fBlend = 1.0f - fBlend;
            }
            fLooking *= fBlend;
        }

        NiMatrix3 firstPersonRot;
        if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsCameraDrivingLooking() && !IsBlendingOutFirstPersonOffset())
        {
            p3D->m_LocalTransform.m_Rotate = rot;
        }
        else
        {
            firstPersonRot.MakeXRotation(fLooking);
            firstPersonRot = rot * firstPersonRot;
            p3D->m_LocalTransform.m_Rotate = firstPersonRot;
        }

        NiAVObject* pAttach = p3D;
        BGSBodyPartData* pBodyPartData = GetBodyPartData();
        if (pBodyPartData)
        {
            BGSBodyPart* pBodyPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_EYE);
            if (pBodyPart)
            {
                NiAVObject* pNamed = BSUtilities::GetObjectByName(p3D, *pBodyPart, true, true);
                if (pNamed)
                    pAttach = pNamed;
            }
        }

        NiPoint3 kTranslate = NiPoint3::ZERO;
        if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsCameraDrivingLooking() || IsBlendingOutFirstPersonOffset())
        {
            NiPoint3 camPivotPos = NiPoint3::ZERO;
            BSTSingletonSDMBase_pinstanceS_PlayerCamera->Get1stPersonCameraPosition(camPivotPos);
            NiPoint3 geometryOffset = NiPoint3::ZERO;
            BSTSingletonSDMBase_pinstanceS_PlayerCamera->Get1stPersonGeometryOffset(geometryOffset);

            const NiTransform& kAttach = pAttach->m_WorldTransform;
            camPivotPos += geometryOffset;
            camPivotPos -= kAttach.m_Translate;
            kAttach.m_Rotate.MultiplyTranspose(camPivotPos, camPivotPos);
            NiPoint3 kPlanar(camPivotPos.x, camPivotPos.y, 0.0f);
            camPivotPos -= kPlanar;
            NiPoint3 kOffset = camPivotPos - firstPersonRot * camPivotPos;
            // Q14: the two sums are written per component, the second one from z to x; the order only decides which
            // xmm registers the components get.
            NiPoint3 kRotatedPlanar = firstPersonRot * kPlanar;
            kOffset.x += kRotatedPlanar.x;
            kOffset.y += kRotatedPlanar.y;
            kOffset.z += kRotatedPlanar.z;
            kOffset.z += geometryOffset.z;
            kOffset.y += geometryOffset.y;
            kOffset.x += geometryOffset.x;
            if (IsBlendingOutFirstPersonOffset())
                kTranslate += fBlend * kOffset;
            else
                kTranslate += kOffset;
        }
        p3D->m_LocalTransform.m_Translate = kTranslate;
    }

    NiAVObject* pShown = Get3D(false);
    if (pShown)
        pShown->m_LocalTransform.m_Translate = Location;

    NiPointer<Actor> spmount;
    bhkCharacterController* pController = 0;
    if (IsOnMount())
    {
        if (GetMount(spmount))
            pController = spmount->GetCharController();
    }
    else
    {
        pController = GetCharController();
    }

    if (pController)
    {
        NiMatrix3 rotMod;
        if (pController->GetPitchAngle() != 0.0f)
        {
            rotMod.MakeXRotation(pController->GetPitchAngle());
            rot = rot * rotMod;
        }
        if (pController->GetRollAngle() != 0.0f)
        {
            rotMod.MakeYRotation(pController->GetRollAngle());
            rot = rot * rotMod;
        }
    }

    if (pShown)
        pShown->m_LocalTransform.m_Rotate = rot;

    if (spNiPipboyLight && !Is3rdPersonVisible())
    {
        NiNode* pAttachNode = TESObjectLIGH::GetLightAttachNode(p3D);
        spNiPipboyLight->m_WorldTransform.m_Translate = Location + pAttachNode->GetWorldTranslate();
        spNiPipboyLight->m_WorldTransform.m_Rotate = pAttachNode->GetWorldRotate();
    }
}
}   // namespace ns_PlayerCharacter_UpdateActor3DPosition
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x140ec7e60  game/ai/PlayerCharacter.cpp:17044
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PerkUtilities_CalculateGrenadeTrajectory {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern const NiPoint3 NiPoint3_UNIT_X;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;

class NiNode : public NiRefObject {
public:
    char pad[0x70 - 0x10];
    NiTransform m_world;
};
template <class T> class NiPointer {
public:
    T *ptr;
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
};
class BSBezierCurve;
class BGSProjectile {
public:
    bool Flag17() const { return (flags >> 17) & 1; }
    char pad[0xc0];
    unsigned flags;
    float gravity, speed;
    char pad2[0x18];
    float range;
};
// The primary table dispatches these calls. The last slot returns a point
// through the buffer passed immediately after the actor.
struct ActorViewSlots {
    void *beforeVisibility[0x8e];
    bool (*Is3rdPersonVisible)(const Actor *);
    void *beforeHeading[0xc7 - 0x8f];
    float (*GetHeading)(const Actor *);
    void *beforeLocation[0x113 - 0xc8];
    NiPoint3 *(*CalculateLOSLocation)(const Actor *, NiPoint3 *, int);
};

static inline const ActorViewSlots *ViewSlots(const Actor *actor) {
    return *reinterpret_cast<const ActorViewSlots *const *>(actor);
}
extern Actor *pPlayer_2;
extern TESCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BGSProjectile *PerkUtilities_pGrenadeProjectile;
extern BGSEquipIndex PerkUtilities_GrenadeEquipIndex;
extern float DEG_90_PlayerCharacter, CombatUtilities_fWorldGravity;
extern SettingT<GameSettingCollection> fPerkGrenadeTrajectoryAimDistance, fPerkGrenadeTrajectoryStartOffsetX, fPerkGrenadeTrajectoryStartOffsetY, fPerkGrenadeTrajectoryStartOffsetZ, fPerkGrenadeTrajectoryStartTangentStartLength,
    fPerkGrenadeTrajectoryStartTangentEndLength, fPerkGrenadeTrajectorySplineSegmentLength, iPerkGrenadeTrajectoryStartSegmentCount;

enum SPLINE_TYPE { Hermite = 1 };
class BSSpline {
public:
    explicit BSSpline(SPLINE_TYPE type);
    template <class T> void Interpolate(const T &, const T &, const T &, const T &, float, T &, T &) const;
    struct PointArray : BSTArrayHeapAllocator, BSTArrayBase {
        ~PointArray() {
            if (data) {
                Deallocate();
                size = 0;
            }
        }
    } ControlPoints;
    unsigned eSplineType;
    float fBasisMatrix[16];
};

extern float Actor_GetLooking(Actor const *self);
extern NiPoint3 &CombatUtilities_CalculateHeadingVector_2(float afHeadingAngle, float afLookingAngle, NiPoint3 &arHeadingVector);
extern bool Actor_GetCurrentFireLocation(Actor const *self, BGSEquipIndex aEquipIndex, NiPoint3 &arFireLocation);
extern bool TESCamera_GetCameraRoot(TESCamera *self, NiPointer<NiNode> &aspRoot);
extern bool CombatUtilities_CalculateProjectileLOS(Actor *apActor, BGSProjectile *apProjectile, float afProjectileSpeed,
                          NiPoint3 const &arStartLocation, NiPoint3 const &arTargetedPoint, NiPoint3 *apHitLocation,
                          TESObjectREFR **apRefHit, float *apDistanceFraction);
extern void BSUtilities_RotateVector(NiPoint3 &arVector, float afAngle, unsigned auiAxis);
extern void CombatUtilities_GetAimAnglesFromVector(NiPoint3 const &arVector, float &arfHorizontalAngle, float &arfVerticalAngle);
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);

struct Sample {
    NiPoint3 position;
    float parameter;
};
class BSBezierCurve {
public:
    void AddSamplePoint(const NiPoint3 &arPoint);
    char pad[0x18];
    struct SampleArray : BSTArrayHeapAllocator, BSTArrayBase {} samples;
    float LastParameter() const {
        return static_cast<const Sample *>(samples.data)[samples.size - 1].parameter;
    }
};

namespace PerkUtilities {
// src: PC_PDB_2019 0x140ec7e60
bool CalculateGrenadeTrajectory(NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, NiMatrix3 &arOrientation,
                                BSBezierCurve &arTrajectory) {
    bool result = false;
    if (PerkUtilities_pGrenadeProjectile) {
        NiPoint3 aimVec;
        Actor *player = pPlayer_2;
        float pitch = Actor_GetLooking(player);
        CombatUtilities_CalculateHeadingVector_2(ViewSlots(player)->GetHeading(player), pitch, aimVec);
        NiPoint3 fireLocation;
        if (!Actor_GetCurrentFireLocation(pPlayer_2, PerkUtilities_GrenadeEquipIndex, fireLocation)) {
            NiPoint3 location;
            fireLocation = *ViewSlots(pPlayer_2)->CalculateLOSLocation(pPlayer_2, &location, 2);
        }
        NiPointer<NiNode> spcameraRoot;
        spcameraRoot.ptr = 0;
        if (!ViewSlots(pPlayer_2)->Is3rdPersonVisible(pPlayer_2) &&
            TESCamera_GetCameraRoot(BSTSingletonSDMBase_pinstanceS_PlayerCamera, spcameraRoot)) {
            NiPoint3 cameraOffset(spcameraRoot.ptr->m_world.m_Translate.x - pPlayer_2->data.Location.x,
                                  spcameraRoot.ptr->m_world.m_Translate.y - pPlayer_2->data.Location.y, 0.0f);
            fireLocation += cameraOffset;
        }
        BGSProjectile *projectile = PerkUtilities_pGrenadeProjectile;
        float speed = projectile->speed;
        float speedSq = speed * speed;
        float gravity = projectile->Flag17() ? 1.0f : projectile->gravity;
        gravity *= CombatUtilities_fWorldGravity;
        if (!CombatUtilities_CalculateProjectileLOS(pPlayer_2, projectile, speed, fireLocation,
                           aimVec * fPerkGrenadeTrajectoryAimDistance.Float() + fireLocation, &arEndLocation, 0, 0)) {
            float dx = arEndLocation.x - fireLocation.x;
            float dy = arEndLocation.y - fireLocation.y;
            float dz = arEndLocation.z - fireLocation.z;
            float distance = sqrtf(dy * dy + dx * dx);
            if (distance > 0.0f) {
                if (!ViewSlots(pPlayer_2)->Is3rdPersonVisible(pPlayer_2)) {
                    float looking = -Actor_GetLooking(pPlayer_2);
                    BSSpline spline(Hermite);
                    NiPoint3 aimVec2DStart = NiPoint3_UNIT_X;
                    NiPoint3 aimVec2DEnd = NiPoint3_UNIT_X;
                    NiPoint3 startOffset(fPerkGrenadeTrajectoryStartOffsetX.Float(), fPerkGrenadeTrajectoryStartOffsetY.Float(), fPerkGrenadeTrajectoryStartOffsetZ.Float());
                    BSUtilities_RotateVector(aimVec2DStart, DEG_90_PlayerCharacter + looking, 1);
                    BSUtilities_RotateVector(aimVec2DEnd, looking, 1);
                    BSUtilities_RotateVector(startOffset, looking, 1);
                    for (unsigned i = 0; i < iPerkGrenadeTrajectoryStartSegmentCount.uValue.u; ++i) {

                        NiPoint3 point, tangent;
                        spline.Interpolate(startOffset, NiPoint3::ZERO, aimVec2DStart * fPerkGrenadeTrajectoryStartTangentStartLength.Float(),
                                           aimVec2DEnd * fPerkGrenadeTrajectoryStartTangentEndLength.Float(),
                                           float(i) / float(iPerkGrenadeTrajectoryStartSegmentCount.uValue.u), point, tangent);
                        arTrajectory.AddSamplePoint(point);
                    }
                }
                arStartLocation = fireLocation;
                arTrajectory.AddSamplePoint(NiPoint3::ZERO);
                NiPoint3 trajectoryAngle = NiPoint3::ZERO;
                NiPoint3 scaled = aimVec * distance;
                float scale = 1.0f / sqrtf(aimVec.y * aimVec.y + aimVec.x * aimVec.x);
                NiPoint3 trajectoryAimVec = scaled * scale;
                CombatUtilities_GetAimAnglesFromVector(trajectoryAimVec, trajectoryAngle.z, trajectoryAngle.x);
                float cosine = cosf(-trajectoryAngle.x);
                float tangent = sinf(-trajectoryAngle.x) / cosine;
                float limit = speed * PerkUtilities_pGrenadeProjectile->range;
                float n = distance / fPerkGrenadeTrajectorySplineSegmentLength.Float();
                int whole = (int)n;
                float f = (float)whole;
                if (f - n < 0.0f)
                    f += 1.0f;
                unsigned count = (int)f;
                float step = distance / float(count);
                float firstParameter = arTrajectory.LastParameter();
                float traveled = 0.0f;
                for (unsigned i = 1; i <= count && traveled < limit; ++i) {
                    float x = float(i) * step;
                    float z =
                        i == count ? dz : x * tangent - (x * gravity * x) / (cosine * speedSq * cosine * 2.0f);
                    arTrajectory.AddSamplePoint(NiPoint3(x, 0.0f, z));
                    traveled = arTrajectory.LastParameter() - firstParameter;
                }
                float sine, cosine2;
                DirectX_XMScalarSinCos(&sine, &cosine2, -(trajectoryAngle.z - DEG_90_PlayerCharacter));
                __m128 right = _mm_unpacklo_ps(_mm_set_ss(cosine2), _mm_set_ss(sine));
                __m128 rot[4];
                rot[0] = right;
                rot[1] = _mm_mul_ps(_mm_shuffle_ps(right, right, 0xe1), DirectX_g_XMNegateX);
                rot[2] = DirectX_g_XMIdentityR2;
                _mm_store_ps(arOrientation.m_pEntry[0].m_pt, rot[0]);
                _mm_store_ps(arOrientation.m_pEntry[1].m_pt, rot[1]);
                _mm_store_ps(arOrientation.m_pEntry[2].m_pt, rot[2]);
                result = true;
            }
        }
    }
    return result;
}
} // namespace PerkUtilities
}   // namespace ns_PerkUtilities_CalculateGrenadeTrajectory
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
