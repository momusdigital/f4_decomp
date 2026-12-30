// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatPathDestination.h"
#include "types/CombatNonSupportContactEvent.h"
#include "shared/CombatBehaviorContextChild.h"
#include "types/CombatBehaviorContextChargingMovement.h"
#include "shared/CombatBehaviorEventSink.h"

// @f4 0x1408499f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:2055
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorWithdraw_Initialize {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1408499f0
// void CombatBehaviorWithdraw::Initialize()
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T*& arpPtr)
    {
        if (_InterlockedDecrement(&arpPtr->uiRefCount) == 0)
            arpPtr->DeleteThis(1);
    }
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) { }

    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }

    ~BSTSmartPointer()
    {
        if (pObject)
            Policy::Release(pObject);
    }

private:
    T* pObject;
};

// src: PC_PDB_2019 BSPathingRequest / CombatPathingRequest
class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int auiFlags);

    long uiRefCount;
    unsigned char unk0c[0x84];
    float fSpeed;
    unsigned char unk94[0x12c];
};

class CombatPathingRequest : public BSPathingRequest
{
};

// src: modding community form layout
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v028();
    virtual void v030();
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
    virtual void v190();
    virtual void v198();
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
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void v2e0();
    virtual void v2e8();
    virtual void v2f0();
    virtual void v2f8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual void v338();
    virtual void v340();
    virtual void v348();
    virtual void v350();
    virtual void v358();
    virtual void v360();
    virtual void v368();
    virtual void v370();
    virtual void v378();
    virtual void v380();
    virtual void v388();
    virtual void v390();
    virtual void v398();
    virtual void v3a0();
    virtual void v3a8();
    virtual void v3b0();
    virtual void v3b8();
    virtual void v3c0();
    virtual void v3c8();
    virtual void v3d0();
    virtual void v3d8();
    virtual void v3e0();
    virtual void v3e8();
    virtual void v3f0();
    virtual void v3f8();
    virtual void v400();
    virtual void v408();
    virtual void v410();
    virtual void v418();
    virtual void v420();
    virtual void v428();
    virtual void v430();
    virtual void v438();
    virtual void v440();
    virtual void v448();
    virtual void v450();
    virtual void v458();
    virtual void v460();
    virtual void v468();
    virtual void v470();
    virtual void v478();
    virtual void v480();
    virtual void v488();
    virtual void v490();
    virtual void v498();
    virtual void v4a0();
    virtual void v4a8();
    virtual void v4b0();
    virtual void v4b8();
    virtual void v4c0();
    virtual void v4c8();
    virtual void v4d0();
    virtual void v4d8();
    virtual void v4e0();
    virtual void v4e8();
    virtual void v4f0();
    virtual void v4f8();
    virtual void v500();
    virtual void v508();
    virtual void v510();
    virtual void v518();
    virtual void v520();
    virtual void v528();
    virtual void v530();
    virtual void v538();
    virtual void v540();
    virtual void v548();
    virtual void v550();
    virtual void v558();
    virtual void v560();
    virtual void v568();
    virtual void v570();
    virtual void v578();
    virtual void v580();
    virtual void v588();
    virtual void v590();
    virtual void v598();
    virtual void v5a0();
    virtual void v5a8();
    virtual void v5b0();
    virtual void v5b8();
    virtual void v5c0();
    virtual void v5c8();
    virtual void v5d0();
    virtual void v5d8();
    virtual void v5e0();
    virtual void v5e8();
    virtual void v5f0();
    virtual void v5f8();
    virtual void v600();
    virtual void v608();
    virtual void v610();
    virtual void v618();
    virtual void v620();
    virtual void v628();
    virtual void v630();

private:
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};


// src: modding community reference hierarchy
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;

    unsigned char unk30[0xa0];
    NiPoint3 Position;
};

// src: PC_PDB_2019 0x140d71530 (Actor::GetHeading)
class Actor : public TESObjectREFR
{
public:
    virtual float GetHeading() const;
};

// src: PC_PDB_2019 0x140023870
class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

class CombatController;

class CombatController
{
    unsigned char unk00[0x68];
public:
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    unsigned char unk70[0x108];
    Actor* pCachedAttacker;
    Actor* pCachedTarget;

};

// src: reasoned names for the controller used by the active behavior thread
class CombatBehaviorController
{
    unsigned char unk00[0x68];

public:
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread
{
    unsigned char unk00[0x158];

public:
    CombatBehaviorController* pBehaviorController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 BSPathingAvoidNode  (bspathfinding/bspathingavoidnode.h)
class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        kDefault = 0
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost,
        AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType)
    {
    }

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

// src: PC_PDB_2019 CombatFlagsT  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags = 0) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatObject / CombatPath  (game/ai/combat/combatpath.h)
class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
public:
    enum SPEED
    {
        kDefaultSpeed = 0
    };

    enum STATE
    {
        kInactive = 0
    };

    virtual void p010();
    virtual void p018();
    virtual void p020();
    virtual void p028();
    virtual void p030();
    virtual void Start();
    virtual void p040();
    virtual void p048();
    virtual void p050();
    virtual void p058();
    virtual void p060();
    virtual void p068();
    virtual void p070();
    virtual void p078();
    virtual void p080();
    virtual CombatPathingRequest* GetPathingRequest() const;
    virtual void p090();
    virtual void p098();
    virtual void p0a0();
    virtual void SetFlags(CombatFlagsT<__int64> aFlags);

    CombatPath(Actor* apActor, CombatFlagsT<__int64> aFlags);

    static float GetNormalizedSpeed(SPEED aeSpeed);

    void AddAvoidNode(const BSPathingAvoidNode& arNode);

private:
    BSPointerHandle<Actor> hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    unsigned char unk20[0x18];
    int Flags;
};

// src: PC_PDB_2019 CombatPathingGoalPolicy  (game/ai/combat/combatpathingpolicy.h)
class CombatNavmeshSearch;

class CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicy() : pSearch(0) { }

    CombatNavmeshSearch* pSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyWithdraw
class CombatPathingGoalPolicyWithdraw : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyWithdraw(const NiPoint3& arStartLocation, float afChargeDistance)
        : StartLocation(arStartLocation), fChargeDistance(afChargeDistance)
    {
    }

    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fChargeDistance;
};

class CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicy() : pSearch(0) { }

    CombatNavmeshSearch* pSearch;
};

// src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard()
        : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
          bCanSwim(false), bCanFloat(false)
    {
    }

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PC_PDB_2019 CombatPathingSearchPolicyWithdraw
class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyWithdraw(float afGoalDirection) : fGoalDirection(afGoalDirection) { }

    float fGoalDirection;
};

template <class TGoal, class TSearch>
class CombatPathingRequestGeneric;

// src: PC_PDB_2019 CombatPathRequest  (game/ai/combat/combatpath.h)
template <class TRequest>
class CombatPathRequest
{
public:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

// src: PC_PDB_2019 CombatPathRequestGeneric
template <class TGoal, class TSearch>
class CombatPathRequestGeneric
    : public CombatPathRequest<CombatPathingRequestGeneric<TGoal, TSearch> >
{
public:
    CombatPathRequestGeneric(const TGoal& arGoalData, const TSearch& arSearchData)
        : GoalData(arGoalData), SearchData(arSearchData)
    {
    }

    TGoal GoalData;
    TSearch SearchData;
};


class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    CombatPathDestinationLocation(const BGSWorldLocation& arDestination, float afRadius)
        : fRadius(afRadius)
    {
        Destination = arDestination;
    }

    BGSWorldLocation Destination;
    float fRadius;
};

class CombatCoveredPath : public CombatPath
{
public:
    CombatCoveredPath(Actor* apActor, CombatFlagsT<__int64> aFlags);
};

template <class TBase>
class CombatSharedPathT : public TBase
{
public:
    CombatSharedPathT(Actor* apActor, CombatFlagsT<__int64> aFlags);
};

template <class TBase, class TRequest, class TDestination>
class CombatPathT : public TBase
{
public:
    // @f4-second-body 0x14085fdb0
    // (the same template body is also instantiated at 0x14085f350, 0x14085f6d0 and 0x14085fa40)
    CombatPathT(Actor* apActor, const TRequest& arRequest, const TDestination& arDestination,
        CombatFlagsT<__int64> aFlags)
        : TBase(apActor, aFlags), Request(arRequest), Destination(arDestination)
    {
    }

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory)
    {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }

    TRequest Request;
    TDestination Destination;
};

bool CombatPathUtilities_CheckUseSharedPath(Actor* apActor, CombatFlagsT<__int64> aFlags);

class CombatBehaviorWithdraw;

// src: PC_PDB_2019 0x1408574b0 (CombatPathUtilities::CreateCombatPath)
class CombatPathUtilities
{
public:
    template <class TGoal, class TSearch, class TDestination>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGoal& arGoalData,
        const TSearch& arSearchData, const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
    {
        return CreateCombatPath(apActor,
            CombatPathRequestGeneric<TGoal, TSearch>(arGoalData, arSearchData),
            arDestination, aFlags);
    }

protected:
    static bool CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aFlags);

    // @f4-second-body 0x1408574b0
    template <class TRequest, class TDestination>
    static CombatPath* CreateCombatPath(Actor* apActor, const TRequest& arRequest,
        const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
    {
        CombatPath* pPath;
        if (CheckUseCoveredPath(apActor, aFlags))
        {
            if (CombatPathUtilities_CheckUseSharedPath(apActor, aFlags))
                pPath = new CombatPathT<CombatSharedPathT<CombatCoveredPath>, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
            else
                pPath = new CombatPathT<CombatCoveredPath, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
        }
        else
        {
            if (CombatPathUtilities_CheckUseSharedPath(apActor, aFlags))
                pPath = new CombatPathT<CombatSharedPathT<CombatPath>, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
            else
                pPath = new CombatPathT<CombatPath, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
        }
        pPath->SetFlags(aFlags);
        return pPath;
    }
};

// src: PC_PDB_2019 MemoryManager

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void* MemoryManager_Allocate(void* apSelf, uint64_t auiSize, uint32_t auiAlignment, bool abAligned);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apuiFence);

class CombatAimControllerBase : public NiRefObject
{
public:
    static void* operator new(size_t uiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, uiSize, 0, false);
    }
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY
    {
        kPriorityDisable = 6
    };

    CombatController* pCombatController;
    NiPoint3 AimLocation;
    BSPointerHandle<TESObjectREFR> hTarget;
    int ePriority;
    int eCurrentPriority;
    unsigned int uiOwnerID;
    int Flags;
    unsigned int UpdateTimer;
};

// src: PC_PDB_2019 0x140ff4bc0
class CombatDisableAimController : public CombatAimController
{
public:
    CombatDisableAimController(CombatController* apCombatController, PRIORITY aePriority,
        CombatFlagsT<int> aFlags = 0);
};

class CombatDisableActionController;



template <class Context>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};


// src: PC_PDB_2019 CombatAIFormulas
class CombatAIFormulas
{
public:
    static float CalcRelentDistance(Actor* aspattacker, Actor* apTarget);
};

float CombatAIFormulas_CalcChargeDistance(Actor* aspattacker, Actor* apTarget);

extern const float CombatPath_DEFAULT_RADIUS;
extern const float real_41200000;

// src: PC_PDB_2019 0x1408499f0
class CombatBehaviorWithdraw
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorWithdraw, const CombatNonSupportContactEvent>
{
public:
    void Initialize();

private:
    CombatPath::SPEED eSpeed;
    CombatPath::SPEED eGoalSpeed;
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatDisableActionController> spDisableActionController;
    bool bRelentMode;
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw,
    CombatPathingSearchPolicyWithdraw> WithdrawPathRequest;

// src: PC_PDB_2019 0x1408499f0
void CombatBehaviorWithdraw::Initialize()
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
        CombatBehaviorController_pCurrentThread->pBehaviorController->pCombatController->pCachedAttacker,
        CombatBehaviorController_pCurrentThread->pBehaviorController->pCombatController->hAttacker));
    CombatHandlePtr<Actor> sptarget(CombatHandlePtrProxy<Actor>(
        CombatBehaviorController_pCurrentThread->pBehaviorController->pCombatController->pCachedTarget,
        CombatBehaviorController_pCurrentThread->pBehaviorController->pCombatController->hTarget));

    float fDistance = CombatAIFormulas_CalcChargeDistance(spattacker, sptarget);
    if (bRelentMode)
    {
        const float fRelentDistance = CombatAIFormulas::CalcRelentDistance(spattacker, sptarget);
        if (!(fDistance > fRelentDistance))
            fDistance = fRelentDistance;
    }

    CombatPathDestinationLocation destination(sptarget->GetWorldLocation(), CombatPath_DEFAULT_RADIUS);

    spPath = CombatPathUtilities::CreateGenericPath(spattacker,
        CombatPathingGoalPolicyWithdraw(NiPoint3::ZERO, fDistance),
        CombatPathingSearchPolicyWithdraw(spattacker->GetHeading()),
        destination, eSpeed | 0x10000i64);

    spPath->AddAvoidNode(BSPathingAvoidNode(sptarget->Position, fDistance, real_41200000,
        BSPathingAvoidNode::kDefault));

    spPath->GetPathingRequest()->fSpeed = CombatPath::GetNormalizedSpeed(eGoalSpeed);
    spPath->Start();

    if (!bRelentMode)
    {
        spAimController = new CombatDisableAimController(
            CombatBehaviorController_pCurrentThread->pBehaviorController->pCombatController,
            CombatAimController::kPriorityDisable, 0);
    }
}
}   // namespace ns_CombatBehaviorWithdraw_Initialize
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
