#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "BSTSingletonImplicit.h"
#include "BSUntypedPointerHandle_21_5.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include <intrin.h>
#include "SEX.h"
#include "types/BGSAction.h"

class Actor;
class AIProcess;
class NiAVObject;
class TESIdleForm;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;
class TESRace;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

extern unsigned int BSUntypedPointerHandle_21_5_hNull; // Null handle
// the game passes and returns handles through memory, so the class has a user copy constructor
template <class T, class Base> class BSPointerHandle : public Base
{
  public:
    BSPointerHandle();
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
    bool operator!() const { return this->iBits == BSUntypedPointerHandle_21_5_hNull; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T, class Base> inline BSPointerHandle<T, Base>::BSPointerHandle()
{
    this->iBits = BSUntypedPointerHandle_21_5_hNull;
}

template <class T> class NiPointer
{
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(get()); }
    static void Release(T* object)
    {
        if (object)
            object->DecRefCount();
    }
    static void Acquire(T* object)
    {
        if (object)
            object->IncRefCount();
    }
    bool operator!() const { return get() == 0; }
    T& operator*() const { return *get(); }
    NiPointer& operator=(T* apObject)
    {
        if (get() != apObject)
        {
            T* pOld = get();
            Acquire(apObject);
            m_pObject = apObject;
            Release(pOld);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& aRhs) { return *this = aRhs.get(); }
    operator T*() const { return get(); }
    T* operator->() const { return get(); }
    T* get() const { return m_pObject; }
    T* m_pObject;
};

template <class Handle> class BSPointerHandleManager
{
  public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut);

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
  public:
    __forceinline ~BSScrapArray()
    {
        T* pItem = static_cast<T*>(QBuffer());
        if (pItem)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++pItem)
                pItem->~T();
            Deallocate();
            size = 0;
        }
    }
    class Iterator
    {
      public:
        explicit Iterator(T* data) : current(data) {}
        T& operator*() const { return *current; }
        Iterator operator+(uint32_t index) const { return Iterator(current + index); }

      private:
        T* current;
    };
    Iterator begin() { return Iterator(QData()); }
    T& operator[](uint32_t auiIndex) { return *(begin() + auiIndex); }
    uint32_t GetSize() const { return size; }
    T* QData() { return static_cast<T*>(QBuffer()); }
};

namespace InteractionUtils
{
struct EntryPoint
{
    NiPoint3 Location;
    char pad0c[0x14];
    float fHeading;
    char pad24[0xc];
};
struct MarkerData
{
    BSScrapArray<EntryPoint>& GetEntryPoints() { return EntryPointsA; }
    EntryPoint& GetEntryPoint(unsigned int index) { return GetEntryPoints()[index]; }
    unsigned int GetEntryPointCount() { return GetEntryPoints().GetSize(); }
    const NiPoint3& GetEntryPointLocation(unsigned int index) { return GetEntryPoint(index).Location; }
    float GetEntryPointHeading(unsigned int index) { return GetEntryPoint(index).fHeading; }
    unsigned int uiMarkerIndex;
    BSScrapArray<EntryPoint> EntryPointsA;
};
bool GetAllAvailableEntryPoints(TESObjectREFR& arInteractingObject, const TESRace& arInteractingRace,
                                SEX aInteractingSex, bool abForPlayer, bool abCollideWithPlayer,
                                TESObjectREFR& arInteractionObject, BSScrapArray<MarkerData>& arMarkerDataA);
}

struct AnimationGraphHolder
{
    void** pVTable;
    bool GetGraphVariableBool(const BSFixedString& arVariable, bool& arbOut)
    {
        return reinterpret_cast<bool (*)(AnimationGraphHolder*, const BSFixedString&, bool&)>(pVTable[21])(
            this, arVariable, arbOut);
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
  public:
    const NiPoint3& GetPosition() const { return Location; }
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    ObjectRefHandle GetHandle();
    ActorHandle GetMarkerUser(unsigned int aiMarkerIndex, bool abIgnoreReservations) const;
    float GetDistanceSqFromPoint(const NiPoint3& aPt) const;
    TESWorldSpace* GetWorldspace();
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    // TESForm ends at slot 73. DrawWeaponMagicHands dispatches through slot 201.
#define VSLOT(n) virtual void unresolved_vfunc_##n();
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85)
    VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89) VSLOT(90) VSLOT(91)
    VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97)
    VSLOT(98) VSLOT(99) VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103)
    VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115)
    VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119) VSLOT(120) VSLOT(121)
    VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127)
    VSLOT(128) VSLOT(129) VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133)
    VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;          // slot 140
    VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144)
    virtual TESRace* GetRace();                 // slot 145: name by use (its result is the race argument)
    VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150) VSLOT(151)
    VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157)
    VSLOT(158) VSLOT(159) VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163)
    VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175)
    VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179) VSLOT(180) VSLOT(181)
    VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187)
    VSLOT(188) VSLOT(189) VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193)
    VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199)
    VSLOT(200)
    virtual void DrawWeaponMagicHands(bool abDraw);                                     // slot 201
    virtual void SetPosition(const NiPoint3& arPosition, bool abUpdateCharController); // slot 202
#undef VSLOT

    char pad30[0x18];
    AnimationGraphHolder AnimGraphHolder; // 0x48: the IAnimationGraphManagerHolder base
    char pad50[0x68];
    TESObjectCELL* pParentCell; // 0xb8
    NiPoint3A Angle;            // 0xc0: data.Angle
    NiPoint3A Location;         // 0xd0: data.Location
    char pade0[0x48];
};

#include "ActorState.h"
static inline unsigned int GetSitSleepState(const ActorState& state)
{
    return reinterpret_cast<unsigned int (*)(const ActorState*)>(
        (*reinterpret_cast<void* const* const*>(&state))[36])(&state);
}
class Actor : public TESObjectREFR
{
  public:
    const ActorState& GetActorState() const { return State; }
    bool IsKnockedOut() const;
    bool IsKnockedDown() const;
    SEX GetAnimationSex() const;
    bool SetPathfindingGoal(const NiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace,
                            float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes);
    void SetHeading(float afAngle);
    void StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d);
    bool QAnimationBlocked() const { return (m_uFlags >> 31) & 1; }

    ActorState State; // 0x128: the ActorState base
    char pad138[0x198];
    unsigned int m_uFlags; // 0x2d0
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess; // 0x300
};

class PlayerCharacter : public Actor
{
  public:
    static PlayerCharacter* GetSingleton();
    void SetAIControlledPackage(bool abTF);
};
class PlayerCamera
{
  public:
    static PlayerCamera* GetSingleton();
    void StopTempForced3rdPerson();
    void SetSittingRotationPitch(float afRotation, float afPitch);
};
struct PlayerControlState
{
  public:
    static PlayerControlState* GetSingleton();
    char pad00[0x251];
    bool bForcedThirdPerson;
};
struct DialogueState
{
  public:
    static DialogueState* GetSingleton();
    char pad00[0x40];
    unsigned int uiMode;
};
class BGSSynchronizedAnimationManager
{
  public:
    static BGSSynchronizedAnimationManager* GetSingleton();
    bool IsReferenceInSynchronizedScene(ObjectRefHandle ahRef) const;
};
class Pathing
{
  public:
    static Pathing* GetSingleton();
    bool GetPathingCell(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace,
                        BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>& aspRetCell);
    bool FindClosestPointOnNavmesh(
        const BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>& aspCell,
        const NiPoint3& arLocation, NiPoint3& arRetPt);
};
class BSPathingCell
{
  public:
    virtual ~BSPathingCell();
    volatile long uiRefCount;
};
// the shared smart-pointer specialization is data only: this adds the null start and the release
struct PathingCellPointer : BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>
{
    PathingCellPointer() { pPtr = 0; }
    ~PathingCellPointer()
    {
        BSPathingCell* pCell = pPtr;
        if (pCell && _InterlockedDecrement(&pCell->uiRefCount) == 0)
            delete pCell;
    }
};
class TESBoundObject : public TESForm
{
  public:
    // The reference query dispatches through slot 51.
    TESObjectREFR* GetReference()
    {
        return reinterpret_cast<TESObjectREFR* (*)(TESBoundObject*)>((*reinterpret_cast<void***>(this))[51])(
            this);
    }
};
class TESPackage
{
  public:
    TESWorldSpace* GetLocationWorld(Actor* apActor);
};
extern TESObjectCELL* TESPackage_GetLocationCell(TESPackage* self, Actor* apActor); // TESPackage::GetLocationCell
extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* self);                     // AIProcess::GetPackageThatIsRunning
extern BGSAction* AnimationSystemUtils_GetDefaultObjectForActionPerkSandman(); // AnimationSystemUtils::GetDefaultObjectForActionPerkSandman

extern PlayerCharacter* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
inline PlayerCharacter* PlayerCharacter::GetSingleton()
{
    return pPlayer_2;
}
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
inline PlayerCamera* PlayerCamera::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_PlayerCamera;
}
extern PlayerControlState* BSTSingletonSDMBase_pinstanceS_PlayerControls;
inline PlayerControlState* PlayerControlState::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_PlayerControls;
}
extern DialogueState* BSTSingletonSDMBase_pinstanceS_VATS;
inline DialogueState* DialogueState::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_VATS;
}
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
inline BGSSynchronizedAnimationManager* BGSSynchronizedAnimationManager::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
}
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
inline Pathing* Pathing::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_Pathing;
}

extern BSFixedString FixedStrings_strIsInMT; // the graph variable read into isInMT
extern unsigned int Main_iSceneIsComplex;
extern float fAIIdleWaitTimeComplexScene_uValue_str;
extern float fAIIdleWaitTime_uValue_str;

class ActionInput
{
  public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_NORMAL = 2
    };
    struct Data
    {
        union {
            float fData;
            unsigned int uiData;
        };
        Data(float afData) : fData(afData) {}
    };

  protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction,
                TESObjectREFR* apTargetRef, Data aData);

  public:
    virtual ~ActionInput();
    virtual void* GetActorState() const;
    virtual void* GetActionQueue() const;
    virtual void* GetAnimationSequencer() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
};
class ActionOutput
{
  public:
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    unsigned int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};
class BGSActionData : public ActionInput, public ActionOutput
{
  public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apActor, BGSAction* apAction,
                  TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apActor, apAction, apTargetRef, aData), uiFlags(0)
    {
    }
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    unsigned int uiFlags;
};
class TESActionData : public BGSActionData
{
  public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apActor, BGSAction* apAction,
                  TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apActor, apAction, apTargetRef, aData)
    {
    }
    virtual void* GetActorState() const;
    virtual void* GetActionQueue() const;
    virtual void* GetAnimationSequencer() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
};
namespace BGSAnimationSystemUtils
{
bool RunActionOnActorGetFile(Actor& arActor, TESActionData& arActionData,
                             BSFixedString& arDynamicAnimationFilename, bool abAllowActiveButReleasedRoots);
bool RunActionOnActor(Actor& arActor, TESActionData& arActionData, bool abAllowActiveButReleasedRoots);
}
class BGSDefaultObjectManager
{
  public:
    char pad00[0x20];
    BGSAction* pDefaultObjects[394];
};
struct MiddleHighProcessData
{
    char pad00[0xdc];
    NiPoint3 FurniturePathPoint;
    char pade8[0x2bc];
    ObjectRefHandle hCurrentFurniture;
    char pad3a8[0x70];
    float fFurnitureAngle;
};
struct HighProcessData
{
    char pad00[0x3e4];
    float fIdleTimer;
    char pad3e8[0x28];
    TESIdleForm* pIdleToPlay;
    TESIdleForm* pTalkIdle;
    BSFixedString LoadingDynamicIdleFilename;
    ObjectRefHandle hIdleTarget;
    char pad42c[0x145];
    bool bPickNewIdle;
    bool bSkipVoiceEndIdleStop;
};

class MiddleLowProcessData;
class AIProcess
{
  public:
    HighProcessData* GetHighProcess() const { return pHigh; }
    MiddleHighProcessData* GetMiddleHighProcess() const { return pMiddleHigh; }
    bool CanPickIdle() const { return GetHighProcess() && GetHighProcess()->bPickNewIdle; }
    void SetPickNewIdle(bool pick) { GetHighProcess()->bPickNewIdle = pick; }
    void SetIdleTimer(float seconds)
    {
        if (GetHighProcess())
            GetHighProcess()->fIdleTimer = seconds;
    }
    void ClearIdle()
    {
        GetHighProcess()->pIdleToPlay = 0;
        GetHighProcess()->hIdleTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
    }
    const NiPoint3& GetFurniturePathPoint() const { return GetMiddleHighProcess()->FurniturePathPoint; }
    float GetFurnitureAngle() const { return GetMiddleHighProcess()->fFurnitureAngle; }
    void ProcessSandman(Actor* apActor);
    bool SetTargetForPackage(Actor* apActor);
    ObjectRefHandle GetCurrentFurniture() const; // AIProcess::GetOccupiedFurniture
    bool GetCurrentActionComplete() const;
    void SetCurrentActionComplete(bool abValue);
    void AddToProcedureIndexRunning(Actor* apActor, int ainumb);
    void SetTargetActivated(bool abFlag);
    void SetRunOncePackage(TESPackage* apPack, Actor* apActor);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    char pad18[0x90];
    TESBoundObject* pItemBeingUsed;
    char padb0[0xc];
    ObjectRefHandle hTarget;
};

static const unsigned char FORM_TYPE_ACHR = 0x41;
#include <float.h>
extern const float real_43960000; // 300.0f as a constant object: the game compares against it in memory

// a smart pointer resolved from a handle at construction (the handle is evaluated before the pointer is
// nulled)
class ActorUserPointer : public NiPointer<Actor>
{
  public:
    explicit ActorUserPointer(const ActorHandle& ahActor) { BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ahActor, *this); }
};

// The fourth lane does not contribute to the distance.
static inline float SqrLength(const __m128& arPoint)
{
    __m128 v = _mm_mul_ps(arPoint, arPoint);
    __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    v = _mm_add_ss(v, t);
    return _mm_cvtss_f32(v);
}

static inline void ReleasePlayerFromSandman()
{
    PlayerCharacter::GetSingleton()->SetAIControlledPackage(false);
    PlayerCamera::GetSingleton()->StopTempForced3rdPerson();
    PlayerControlState::GetSingleton()->bForcedThirdPerson = false;
}

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 0x140e36910
void AIProcess::ProcessSandman(Actor* apActor)
{
    if (!GetHighProcess())
        return;
    if (apActor->GetActorState().nWeaponState != 0)
    {
        apActor->DrawWeaponMagicHands(false);
    }
    else
    {
        TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(this);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hTarget, sptarget);
        if (!sptarget)
        {
            SetTargetForPackage(apActor);
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hTarget, sptarget);
        }
        if (sptarget && !sptarget->IsDisabled() && !sptarget->IsDeleted())
        {
            Actor* pTargetActor =
                sptarget->cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(sptarget.get()) : 0;
            if ((!GetCurrentFurniture() || apActor->GetDistanceSqFromPoint(GetFurniturePathPoint()) <= 1600.0f) &&
                GetCurrentActionComplete())
            {
                if (CanPickIdle())
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    SetTargetActivated(true);
                    if (apActor == TESObjectREFR_pPlayerRefr)
                        ReleasePlayerFromSandman();
                    GetMiddleHighProcess()->FurniturePathPoint = NiPoint3::ZERO;
                    GetMiddleHighProcess()->fFurnitureAngle = 0.0f;
                }
            }
            else if (!GetCurrentFurniture())
            {
                if (GetHighProcess() && !(apActor == PlayerCharacter::GetSingleton() &&
                                          DialogueState::GetSingleton()->uiMode == 1))
                {
                    BGSSynchronizedAnimationManager* pManager =
                        BGSSynchronizedAnimationManager::GetSingleton();
                    if (!pManager->IsReferenceInSynchronizedScene(apActor->GetHandle()))
                    {
                        switch (GetSitSleepState(apActor->GetActorState()))
                        {
                        case 0:
                        case 3:
                        case 7:
                            if (apActor->GetActorState().nLifeState != 6 && !apActor->QAnimationBlocked() &&
                                !apActor->IsKnockedOut() && !apActor->IsKnockedDown())
                            {
                                const ObjectRefHandle hNull;
                                NiPointer<TESObjectREFR> spIdleTarget;
                                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hNull, spIdleTarget);
                                {
                                    NiPointer<TESObjectREFR> spPackageTarget;
                                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hTarget, spPackageTarget);
                                    spIdleTarget = spPackageTarget;
                                }
                                TESObjectREFR* pIdleTarget =
                                    pItemBeingUsed ? pItemBeingUsed->GetReference() : spIdleTarget.get();
                                if (GetHighProcess()->bPickNewIdle)
                                {
                                    BGSDefaultObjectManager& rDefaults =
                                        BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
                                    TESActionData actionData(ActionInput::ACTIONPRIORITY_NORMAL, apActor,
                                                             rDefaults.pDefaultObjects[53], pIdleTarget,
                                                             0.0f);
                                    if (BGSAnimationSystemUtils::RunActionOnActorGetFile(
                                            *apActor, actionData,
                                            GetHighProcess()->LoadingDynamicIdleFilename, false) &&
                                        (actionData.pSequence || actionData.pAnimObjIdle))
                                    {
                                        GetHighProcess()->bSkipVoiceEndIdleStop = false;
                                        SetPickNewIdle(false);
                                        float fTimer = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
                                        SetIdleTimer(fTimer);
                                        ClearIdle();
                                    }
                                    else
                                    {
                                        SetPickNewIdle(true);
                                    }
                                }
                            }
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
            else if (GetFurniturePathPoint() == NiPoint3::ZERO)
            {
                NiPointer<TESObjectREFR> spfurniture;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(GetMiddleHighProcess()->hCurrentFurniture, spfurniture);
                if (spfurniture && spfurniture->Get3D())
                {
                    BSScrapArray<InteractionUtils::MarkerData> markersA;
                    TESRace* pRace = apActor->GetRace();
                    if (pRace)
                    {
                        InteractionUtils::GetAllAvailableEntryPoints(
                            *apActor, *pRace, apActor->GetAnimationSex(), apActor == TESObjectREFR_pPlayerRefr, false,
                            *spfurniture, markersA);
                        for (unsigned int i = 0; i < markersA.GetSize(); ++i)
                        {
                            ActorUserPointer spuser(
                                spfurniture->GetMarkerUser(markersA[i].uiMarkerIndex, true));
                            if (spuser == pTargetActor)
                            {
                                for (unsigned int j = 0; j < markersA[i].GetEntryPointCount(); ++j)
                                {
                                    NiPoint3 vnavMeshPoint = NiPoint3::ZERO;
                                    PathingCellPointer spcell;
                                    TESObjectCELL* pCell = apActor->GetParentCell();
                                    InteractionUtils::EntryPoint* pEntryPoints =
                                        markersA[i].GetEntryPoints().QData();
                                    Pathing* pPathing = Pathing::GetSingleton();
                                    if (pPathing->GetPathingCell(pEntryPoints[j].Location, pCell,
                                                                 apActor->GetWorldspace(), spcell) &&
                                        Pathing::GetSingleton()->FindClosestPointOnNavmesh(
                                            spcell, markersA[i].GetEntryPointLocation(j), vnavMeshPoint))
                                    {
                                        NiPoint3 vToNavMesh =
                                            markersA[i].GetEntryPointLocation(j) - vnavMeshPoint;
                                        __m128 vToActor;
                                        vToActor.m128_f32[0] =
                                            markersA[i].GetEntryPointLocation(j).x - apActor->GetPosition().x;
                                        vToActor.m128_f32[1] =
                                            markersA[i].GetEntryPointLocation(j).y - apActor->GetPosition().y;
                                        vToActor.m128_f32[2] =
                                            markersA[i].GetEntryPointLocation(j).z - apActor->GetPosition().z;
                                        float fDistSq = SqrLength(vToActor);
                                        if (vToNavMesh.SqrXYLength() < real_43960000 && fDistSq < FLT_MAX)
                                        {
                                            GetMiddleHighProcess()->FurniturePathPoint =
                                                markersA[i].GetEntryPointLocation(j);
                                            GetMiddleHighProcess()->fFurnitureAngle =
                                                markersA[i].GetEntryPointHeading(j);
                                        }
                                    }
                                }
                                break;
                            }
                        }
                    }
                }
                if (GetFurniturePathPoint() == NiPoint3::ZERO)
                {
                    SetCurrentActionComplete(true);
                    AddToProcedureIndexRunning(apActor, 1);
                    if (apActor == TESObjectREFR_pPlayerRefr)
                        ReleasePlayerFromSandman();
                }
            }
            else if (apActor != PlayerCharacter::GetSingleton())
            {
                TESWorldSpace* pWorldSpace = pPackage->GetLocationWorld(apActor);
                apActor->SetPathfindingGoal(pMiddleHigh->FurniturePathPoint, TESPackage_GetLocationCell(pPackage, apActor),
                                            pWorldSpace, 40.0f, 0);
            }
            else
            {
                bool isInMT = false;
                apActor->AnimGraphHolder.GetGraphVariableBool(FixedStrings_strIsInMT, isInMT);
                if (isInMT)
                {
                    apActor->SetPosition(GetFurniturePathPoint(), true);
                    apActor->SetHeading(GetFurnitureAngle());
                    PlayerCamera::GetSingleton()->SetSittingRotationPitch(GetFurnitureAngle(), 1.0f);
                    TESActionData actionData(ActionInput::ACTIONPRIORITY_NORMAL, apActor, AnimationSystemUtils_GetDefaultObjectForActionPerkSandman(),
                                             pTargetActor, 0.0f);
                    if (GetHighProcess())
                        SetPickNewIdle(false);
                    BGSAnimationSystemUtils::RunActionOnActor(*apActor, actionData, false);
                    SetCurrentActionComplete(true);
                }
            }
        }
        else
        {
            PlayerCharacter::GetSingleton()->StopInteractingQuick(true, true, true);
            AddToProcedureIndexRunning(apActor, 1);
            apActor->pCurrentProcess->SetRunOncePackage(0, PlayerCharacter::GetSingleton());
            PlayerCharacter::GetSingleton()->SetAIControlledPackage(false);
            if (apActor == TESObjectREFR_pPlayerRefr)
            {
                PlayerCamera::GetSingleton()->StopTempForced3rdPerson();
                PlayerControlState::GetSingleton()->bForcedThirdPerson = false;
            }
        }
    }
}
