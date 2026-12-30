// Functions of game/ai/combat/CombatBehaviorRangedMovement in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "AITimer.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include <math.h>
#include <float.h>
#include <new.h>
#include "NiPointer.h"
#include "TESForm.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MagicTarget.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/HandleManager.h"
#include "Actor.h"
#include "shared/CombatBehaviorTree.h"
#include "shared/CombatInventory.h"
#include "shared/CombatViewController.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPathingLocation.h"
#include "types/CombatDelegateBase.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/CombatUnreachableTarget.h"
#include "types/UnreachableLocation.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatPathDestination.h"
#include "ActorState.h"
#include "types/ActionInput.h"
#include "IMovementState.h"
#include "types/CombatBehaviorTreeNode.h"
#include "enums/COMBAT_STANCE.h"

// @f4 0x14118b300  game/ai/combat/CombatBehaviorRangedMovement.cpp:185
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextRangedMovement_CheckOutOfRange {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: PDB 1.10.155 (class template BSUntypedPointerHandle: the member, the static hNull, and the default and value constructors, as their game copies 0x14000a0e0 and 0x140002aa0 have them)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int aiVal) : iBits(aiVal) {}

    static const BSUntypedPointerHandle<iIndexBits, iAgeBits> hNull;

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle over BSUntypedPointerHandle: the default, copy, untyped and value constructors, as their game copies 0x14001ea20, 0x14001ea00, 0x14001ea10 and 0x14071f120 have them)
template <class TObject, class TUntypedHandle>
class BSPointerHandle : public TUntypedHandle
{
public:
    BSPointerHandle() : TUntypedHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : TUntypedHandle(ahThat) {}
    BSPointerHandle(const TUntypedHandle& ahThat) : TUntypedHandle(ahThat) {}
    BSPointerHandle(unsigned int aiVal) : TUntypedHandle(aiVal) {}
};


extern const NiPoint3 NiPoint3_INFINITY_POINT3;  // the compared point (its three floats are the compared globals)


// src: PDB 1.10.155 (the handle manager entry: the handle bits and the counted object pointer)
struct HandleEntry
{
    uint32_t uiBits;             // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

// The handle table (src: PDB 1.10.155), read through its placeholder at its use
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface template: GetSmartPointer and its parameters)
template <class TObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        uint32_t uiHandle = aHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;   // 21 index bits
            uint32_t uiAge = uiHandle & 0x3e00000;    // 5 age bits
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<TObject*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};


// src: PDB 1.10.155 (class template CombatHandlePtrProxy: the constructor with its parameters and the members)
// A cached pointer, or the handle to look it up by when there is no cached pointer.
template <class TObject>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(TObject* apObject, BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle<21, 5>::hNull : ahObject) {}

    TObject* pObject;                                       // +00
    BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > hObject;  // +08
};

// src: PDB 1.10.155 (class template CombatHandlePtr: the constructor from the proxy with its parameter and the members)
// Holds the object of a CombatHandlePtrProxy alive while it is used.
template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<TObject>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<TObject> spObject;  // +00
    TObject* pObject;             // +08
};

template <> class BSTSmallArrayHeapAllocator<256>
{
public:
    // align(8): measured need; the function differs on both unit flag sets without it
    __declspec(align(8)) unsigned char ExtendedBuffer[0x108];   // capacity, then the heap pointer or 256 local bytes
};

template <class TObject, int iCount>
class BSTSmallArray : public BSTArray<TObject, BSTSmallArrayHeapAllocator<sizeof(TObject) * iCount> > {};

template <class TMapKey, class TMapValue>
struct BSTScatterTableDefaultKVStorage;

template <class TMapKey, class TMapValue, template <class, class> class TStorage>
struct BSTScatterTableEntry;

template <class TMapKey> struct BSTScatterTableDefaultHashPolicy {};
template <class TEntry> struct BSTScatterTableHeapAllocator {};

template <class TMapKey, class TMapValue, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int uiCount>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<TMapKey, TMapValue, TStorage> entry_type;
    typedef THashPolicy hash_policy_type;
    typedef TAllocator allocator_type;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::hash_policy_type
{
public:
    typedef typename TTraits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::allocator_type
{
public:
    typename TTraits::entry_type* pTable;
};

template <class TMapKey, class TMapValue>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<TMapKey>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class TMapKey, class TMapValue, class TTable>
struct BSTHashMapTraits
{
    typedef TTable table_type;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::table_type
{
};

template <class TMapKey, class TMapValue, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TMapKey, TMapValue, TTable<TMapKey, TMapValue> > >
{
};

// src: PDB 1.10.155 (class CombatEventSource: the members at their offsets up to the counted base size)
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;
class CombatState;
class CombatBehaviorController;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

// src: PDB 1.10.155 (class CombatController at its offsets, with GetAttacker and GetTarget)
class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;
// src: PDB 1.10.155 (class CombatBehaviorController: the members at their offsets)
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};


template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

template <class TFlags>
class CombatFlagsT
{
public:
    CombatFlagsT(TFlags aFlags) : Flags(aFlags) {}

    TFlags Flags;
};

// src: PDB 1.10.155 (class CombatBehaviorThread: the members at their offsets)
class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        size_t uiStackPosition;         // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// src: PDB 1.10.155 (class CombatRange: the two-float constructor, CheckDistanceSquared and the members)
class CombatRange
{
public:
    CombatRange(float afMinRange, float afMaxRange) { fMinRange = afMinRange; fMaxRange = afMaxRange; }
    bool CheckDistanceSquared(float afDistanceSquared) const { return afDistanceSquared >= fMinRange * fMinRange && afDistanceSquared <= fMaxRange * fMaxRange; }

    float fMinRange;  // +00
    float fMaxRange;  // +04
};

// src: PDB 1.10.155 (class CombatAIFormulas: CalcActiveOptimalRanges)
class CombatAIFormulas
{
public:
    static void CalcActiveOptimalRanges(Actor* apAttacker, const NiPoint3& arLocation, CombatRange& arRange);
};

// src: PDB 1.10.155 (class CombatUtilities: CalculateDistanceSquared)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatThreat;
enum ACTOR_LOS_LOCATION : int;

// src: PDB 1.10.155 (class CombatState: CheckTargetRecentlySeen and the members at their offsets)
class CombatState
{
public:
    bool CheckTargetRecentlySeen() const;

    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    ACTOR_LOS_LOCATION eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
};

class CombatTrackTargetAimController;
class CombatBehaviorContextRangedMovement : public CombatBehaviorContext<CombatBehaviorContextRangedMovement>
{
public:
    bool CheckOutOfRange();

    NiPointer<CombatTrackTargetAimController> spAimController;
};

// src: PC_PDB_2019 0x14118b300
bool CombatBehaviorContextRangedMovement::CheckOutOfRange()
{
    bool bOutOfRange = true;  // the out-of-range result flag, carried through the branch to the return (the PDB lists no such local)
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    CombatState* pCombatState = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState;  // the combat state reached through the current thread, used again after the two handle fetches (the PDB lists no such local)
    NiPoint3 targetLocation = pCombatState->bTarget360LOS ? sptarget.pObject->data.Location
                              : pCombatState->CheckTargetRecentlySeen() ? pCombatState->TargetLastSeenLocation
                                                                        : NiPoint3_INFINITY_POINT3;
    if (targetLocation != NiPoint3_INFINITY_POINT3)
    {
        CombatRange optimalRange(0.0f, 0.0f);
        CombatAIFormulas::CalcActiveOptimalRanges(spattacker.pObject, targetLocation, optimalRange);
        bOutOfRange = !optimalRange.CheckDistanceSquared(CombatUtilities::CalculateDistanceSquared(spattacker.pObject, targetLocation));
    }
    return bOutOfRange;
}
}   // namespace ns_CombatBehaviorContextRangedMovement_CheckOutOfRange
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14118cd50  game/ai/combat/CombatBehaviorRangedMovement.cpp:568
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
#pragma push_macro("NI_MAX")
#pragma push_macro("NI_MIN")
namespace ns_CombatBehaviorMaintainOptimalRange_CreatePath {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS

extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinBackwardDistance;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinForwardDistance;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLocationWidthMult;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetMaxRotateMult;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMin;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMax;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralRotateMult;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAimAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeFullSpeedRadius;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeCheckPathTime;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDistanceMin;
extern const NiPoint3 NiPoint3_ZERO;
extern float CombatPath_DEFAULT_RADIUS;
extern float real_38d1b717;
extern float AITimer_fTimer;
extern const float TWOPI_CombatBehaviorRangedMovement;  // TWOPI
extern SettingT<GameSettingCollection> iCombatMaintainOptimalRangeLocationCount;

class CombatPath;
class CombatPathController;
class CombatState;
class CombatController;
class CombatInventory;
class HandleManager;

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: stand-in body of the handle look-up (called out of line here; the same text as the const-handle form matched
    // at 0x14000ac90 for another type)
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject).iBits;
    }

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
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

    NiPointer<T> spObject;
    T* pObject;
};

class BaseFormStandin
{
public:
    virtual ~BaseFormStandin();
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};


class CombatState
{
public:
    bool CheckTargetRecentlySeen() const;
    bool GetTargetLastSuspectedLocation(NiPoint3& aLocation) const;
};

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
    float fMinRange;
    float fMaxRange;
};

class CombatAIFormulas
{
public:
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& aLocation, CombatRange& aRange);
};

class ActorStance
{
public:
    ActorStance() : ucStance(false), ucStanceModifier(false), bMirrored(false) {}
    bool ucStance;
    bool ucStanceModifier;
    bool bMirrored;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aValue) : value(aValue) {}
    T value;
};

class CombatInventory
{
public:
    uint64_t pCombatController;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t PrimaryItemArray_pBuffer;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t SecondaryItemArray_pBuffer;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t pEquipSlotArray;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t ItemDataMap_Map_pTerminator;
    uint64_t unk108;
    uint64_t ItemDataMap_Map_pTable;
    uint64_t DefaultEquipmentArray_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t DesiredEquipment_ItemArray_pBuffer;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t CurrentEquipment_ItemArray_pBuffer;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t EquippedItemArray_pBuffer;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    float fMaxRange;
    uint32_t fOptimalMinRange;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint32_t fOptimalRangeMult;
    float fDetectionRange;
};

class CombatController
{
public:
    bool CheckStraightPath(NiPoint3& aLocation, float afSpeed, float afRadius, CombatFlagsT<int> aFlags) const;
    bool CheckAim(const ActorStance& aStance, const NiPoint3& aLocation, const NiPoint3& aTargetLocation) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, GetAttackerHandle()); }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetHandle() const { return hTarget; }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, GetTargetHandle()); }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pCurrentCombatStyle;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    Actor* pCachedAttacker;
    Actor* pCachedTarget;
};

class CombatBehaviorController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t ResourceMap_pTerminator;
    uint64_t unk020;
    uint64_t ResourceMap_pTable;
    uint64_t ThreadArray_pBuffer;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t CurrentThreadStack_pBuffer;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t ContextPtr_pThread;
    uint64_t unk130;
    uint64_t pCurrentNode;
    uint64_t pPreviousNode;
    uint64_t unk148;
    uint64_t unk150;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPositionMap
{
public:
    void CalculateUnreservedArc(Actor* apActor, const NiPoint3& aLocation, float afDistance, float& afLeftAngle, float& afRightAngle) const;

};


// The combat position map singleton (CombatPositionMap::pinstanceS).
extern CombatPositionMap* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;


class CombatPath : public NiRefObject
{
public:
    enum SPEED {};
    enum DIRECTION {};
    virtual ~CombatPath();
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();

    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed, DIRECTION aeDirection);
    void AddPathController(CombatPathController* apController);
};

template <class T>
class CombatObjectHandle : public BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >
{
public:
    CombatObjectHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject) : BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(ahObject) {}
    CombatObjectHandle(const CombatObjectHandle& arOther) : BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(arOther) {}
};

class CombatPathController : public NiRefObject
{
public:
    CombatPathController() {}
    virtual ~CombatPathController();

    NiPointer<CombatPath> pPath;

    // Q14: the engine's heap operators for its path controllers (allocation through the memory manager)
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMemory) { MemoryManager::Instance().Deallocate(pvMemory, false); }
};

class CombatApproachTargetPathController : public CombatPathController
{
public:
    CombatApproachTargetPathController(CombatObjectHandle<Actor> ahTarget, float afRange, float afFullSpeedRadius) : hTarget(ahTarget)
    {
        fPathingDistance = FLT_MAX;
        eSpeed = 5;
        fInnerRadius = afRange;
        fOuterRadius = afFullSpeedRadius + afRange;
        UpdateTimer_fStartTime = -FLT_MAX;
        UpdateTimer_fTargetTime = -FLT_MAX;
        Flags_Flags = 2;
    }
    CombatObjectHandle<Actor> hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    unsigned int eSpeed;
    float UpdateTimer_fStartTime;
    float UpdateTimer_fTargetTime;
    unsigned int Flags_Flags;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateStraightPath(Actor* apActor, const NiPoint3& aLocation, float afSpeed, CombatFlagsT<__int64> aFlags);
};

namespace BSRandom
{
unsigned int UnsignedInt();
}

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    uint32_t QAllocSize() const { return uiAllocSize; }
    void Deallocate();
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const
    {
        return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal;
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <uint32_t SizeValue>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    uint32_t QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[SizeValue + 8];
    } ExtendedBuffer;
};

template <class ElementType, class ArrayAllocator = BSTArrayHeapAllocator>
class BSTArray : public ArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    ElementType& operator[](uint32_t aiIndex) { return static_cast<ElementType*>(ArrayAllocator::QBuffer())[aiIndex]; }
    const ElementType& operator[](uint32_t aiIndex) const { return ArrayAllocator::QBuffer()[aiIndex]; }
    uint32_t GetSize() const { return size; }

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        ElementType* pItems = static_cast<ElementType*>(ArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            pItems[i].~ElementType();
        }
    }

    void Clear(bool abFreeMemory)
    {
        if (ArrayAllocator::QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory) {
                ArrayAllocator::Deallocate();
            }
            size = 0;
        }
    }

    template <class ItemArgument>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, ItemArgument aArg)
    {
        ElementType* pItems = static_cast<ElementType*>(ArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (&pItems[i]) ElementType(aArg);
        }
    }

    template <class FirstArgument, class SecondArgument>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, FirstArgument aFirst, SecondArgument aSecond)
    {
        ElementType* pItems = static_cast<ElementType*>(ArrayAllocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            new (&pItems[i]) ElementType(aFirst, aSecond);
        }
    }

    uint32_t AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<ArrayAllocator>(this), ArrayAllocator::QAllocSize(), sizeof(ElementType));
    }

    uint32_t Add(const ElementType& aItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) {
            ConstructItems<const ElementType&>(uiIndex, 1, aItem);
        }
        return uiIndex;
    }

    template <class FirstArgument, class SecondArgument>
    uint32_t Add(FirstArgument aFirst, SecondArgument aSecond)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) {
            ConstructItems<FirstArgument, SecondArgument>(uiIndex, 1, aFirst, aSecond);
        }
        return uiIndex;
    }

    bool InsertUninitialized(uint32_t aiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<ArrayAllocator>(this), ArrayAllocator::QBuffer(),
            ArrayAllocator::QAllocSize(), aiIndex, sizeof(ElementType));
    }

    bool Insert(uint32_t aiIndex, const ElementType& aValue)
    {
        const bool bInserted = InsertUninitialized(aiIndex);
        if (bInserted) {
            ConstructItems<const ElementType&>(aiIndex, 1, aValue);
        }
        return bInserted;
    }
};

template <class ElementType, uint32_t CountValue>
class BSTSmallArray : public BSTArray<ElementType, BSTSmallArrayHeapAllocator<sizeof(ElementType) * CountValue> >
{
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(ElementType) * CountValue> ArrayAllocatorType;

};

template <class TupleFirstType, class TupleSecondType>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TupleFirstType& arFirst, const TupleSecondType& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    TupleFirstType First;
    TupleSecondType Second;
};

namespace TupleUtils
{
template <class TupleFirstType, class TupleSecondType>
struct SecondObjectSortingFunctor
{
};
}

template <class ElementType, class SortingFunctorType, class ArrayAllocatorType>
uint32_t ArrayPartitionRecursive(BSTArray<ElementType, ArrayAllocatorType>& aArray, const SortingFunctorType& aFunctor, uint32_t auiBegin, uint32_t auiEnd);
template <class ElementType, class SortingFunctorType, class ArrayAllocatorType>
void ArrayQuickSortRecursive(BSTArray<ElementType, ArrayAllocatorType>& aArray, const SortingFunctorType& aFunctor, uint32_t auiBegin, uint32_t auiEnd);

class CombatBehaviorMaintainOptimalRange
{
protected:
    bool CreatePath();

public:
    NiPointer<CombatPath> spPath;
    AITimer CheckPathTimer;
    NiPoint3 TargetLocation;
};


// src: PC_PDB_2019 (CombatBehaviorRangedMovement.obj): this file's own angle constants, set at startup
extern const float DEG_TO_RAD_CombatBehaviorRangedMovement;                             // DEG_TO_RAD
static const float DEG_1_CombatBehaviorRangedMovement = DEG_TO_RAD_CombatBehaviorRangedMovement;             // DEG_1
static const float DEG_90_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement * 90.0f;     // DEG_90
static const float DEG_180_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement * 180.0f;    // DEG_180
static const float DEG_360_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement * 360.0f;    // DEG_360

#define NI_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define NI_MAX(a, b) (((a) > (b)) ? (a) : (b))
inline float GetAngleDelta(float afAngle1, float afAngle2, float& arSign)
{
    float fDelta = afAngle2 - afAngle1;
    arSign = 0.0f;
    if (fDelta != 0.0f)
    {
        arSign = 1.0f;
        if (fDelta < 0.0f)
        {
            if (fDelta > -3.1415927f)
            {
                fDelta = -fDelta;
                arSign = -1.0f;
            }
            else
            {
                fDelta += TWOPI_CombatBehaviorRangedMovement;
            }
        }
        else if (fDelta > 3.1415927f)
        {
            arSign = -1.0f;
            fDelta = TWOPI_CombatBehaviorRangedMovement - fDelta;
        }
    }
    return fabsf(fDelta);
}
inline float Smaller(float a, float b) { return a < b ? a : b; }

// src: PC_PDB_2019 0x14118cd50
bool CombatBehaviorMaintainOptimalRange::CreatePath()
{
    bool bResult = false;
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    CombatController* pCombatController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    if (pCombatController->pCombatState->CheckTargetRecentlySeen()
        && pCombatController->pCombatState->GetTargetLastSuspectedLocation(TargetLocation))
    {
        __declspec(align(16)) NiPoint3A kTargetA;
        kTargetA = TargetLocation;
        __declspec(align(16)) NiPoint3A kDiff;
        kDiff = spattacker->data.Location - kTargetA;
        NiPoint3 targetVec = kDiff;
        float fDistanceToTarget = targetVec.UnitizeGetLength();
        CombatRange optimalRange;
        CombatAIFormulas::CalcOptimalRanges(spattacker, TargetLocation, optimalRange);
        bool bBeyondMax = fDistanceToTarget > optimalRange.fMaxRange;
        float fRange = optimalRange.fMaxRange;
        if (!bBeyondMax)
            fRange = optimalRange.fMinRange;
        const float fForward = fCombatMaintainOptimalRangeMinForwardDistance.uValue.f;
        if (bBeyondMax)
            fDistanceToTarget = NI_MIN(fRange, fDistanceToTarget - fForward);
        else
            fDistanceToTarget = NI_MAX(fRange, fCombatMaintainOptimalRangeMinBackwardDistance.uValue.f + fDistanceToTarget);
        float fSettingLimit = Smaller(pCombatController->pCombatInventory->fMaxRange, pCombatController->pCombatInventory->fDetectionRange);
        if (fDistanceToTarget < fSettingLimit)
        {
            float fWidthRatio = spattacker->GetWidth() / fDistanceToTarget;
            float funreservedLeftAngle = DEG_90_CombatBehaviorRangedMovement;
            float funreservedRightAngle = DEG_90_CombatBehaviorRangedMovement;
            BSTSingletonSDMBase_pinstanceS_CombatPositionMap->CalculateUnreservedArc(spattacker, TargetLocation, fDistanceToTarget, funreservedLeftAngle, funreservedRightAngle);
            float fAngle;
            if (targetVec.x == 0.0f && targetVec.y == 0.0f)
            {
                fAngle = fmodf(spattacker->GetAimHeading() - DEG_180_CombatBehaviorRangedMovement, DEG_360_CombatBehaviorRangedMovement);
                if (fAngle < 0.0f)
                    fAngle += DEG_360_CombatBehaviorRangedMovement;
            }
            else
            {
                fAngle = targetVec.GetZAngleFromVector();
            }
            float fSign;
            float fAngleDiff = GetAngleDelta(sptarget->GetAimHeading(), fAngle, fSign);
            bool bNegative = fSign < 0.0f;
            if (fAngleDiff < fCombatMaintainOptimalRangeSwitchDirectionAimAngle.uValue.f * DEG_1_CombatBehaviorRangedMovement)
            {
                float fFirstAngle = bNegative ? funreservedRightAngle : funreservedLeftAngle;
                float fSecondAngle = bNegative ? funreservedLeftAngle : funreservedRightAngle;
                bool bSwitchSide = false;
                if (fFirstAngle < fCombatMaintainOptimalRangeSwitchDirectionAngle.uValue.f * DEG_1_CombatBehaviorRangedMovement && fSecondAngle > fFirstAngle + fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle.uValue.f * DEG_1_CombatBehaviorRangedMovement)
                    bSwitchSide = true;
                else if (fSecondAngle > fCombatMaintainOptimalRangeSwitchDirectionAngle.uValue.f * DEG_1_CombatBehaviorRangedMovement)
                    bSwitchSide = BSRandom::UnsignedInt() < 0x7fffffffu;
                if (bSwitchSide)
                {
                    fAngleDiff = -fAngleDiff;
                    fSign = -fSign;
                    bNegative = !bNegative;
                }
            }
            float fArcLimit = fCombatMaintainOptimalRangeOffsetAngle.uValue.f * DEG_1_CombatBehaviorRangedMovement;
            float fOffsetLimit = fCombatMaintainOptimalRangeOffsetMaxRotateMult.uValue.f * fArcLimit;
            float fAngleOffset = 0.0f;
            if (bBeyondMax && fAngleDiff < fCombatMaintainOptimalRangeLateralAimAngleMin.uValue.f * DEG_1_CombatBehaviorRangedMovement)
            {
                float fOffsetAngle = fCombatMaintainOptimalRangeLateralRotateMult.uValue.f * fWidthRatio;
                float fRemainingAngle = fCombatMaintainOptimalRangeLateralAimAngleMin.uValue.f * DEG_1_CombatBehaviorRangedMovement - fAngleDiff;
                if (fOffsetAngle >= fRemainingAngle)
                    fOffsetAngle = fRemainingAngle;
                float fSideAngle = bNegative ? funreservedRightAngle : funreservedLeftAngle;
                if (fOffsetAngle >= fSideAngle)
                    fOffsetAngle = fSideAngle;
                fAngleOffset = fOffsetAngle;
                bool bRightGreater = funreservedRightAngle > funreservedLeftAngle;
                if (bRightGreater == bNegative)
                {
                    if (!bRightGreater)
                    {
                        if (funreservedRightAngle < fArcLimit)
                        {
                            float fTestAngle = fAngleOffset * 2.0f + funreservedRightAngle;
                            if (funreservedLeftAngle > fTestAngle)
                            {
                                float fValue = fArcLimit - funreservedRightAngle;
                                if (fValue >= fOffsetLimit)
                                    fValue = fOffsetLimit;
                                float fHalfDifference = (funreservedLeftAngle - funreservedRightAngle) * 0.5f;
                                if (fValue >= fHalfDifference)
                                    fValue = fHalfDifference;
                                if (fAngleOffset <= fValue)
                                    fAngleOffset = fValue;
                            }
                        }
                    }
                    else if (funreservedLeftAngle < fArcLimit)
                    {
                        float fTestAngle = fAngleOffset * 2.0f + funreservedLeftAngle;
                        if (funreservedRightAngle > fTestAngle)
                        {
                            float fValue = fArcLimit - funreservedLeftAngle;
                            if (fValue >= fOffsetLimit)
                                fValue = fOffsetLimit;
                            float fHalfDifference = (funreservedRightAngle - funreservedLeftAngle) * 0.5f;
                            if (fValue >= fHalfDifference)
                                fValue = fHalfDifference;
                            if (fAngleOffset <= fValue)
                                fAngleOffset = fValue;
                        }
                    }
                }
                fAngleOffset *= fSign;
            }
            else
            {
                if (funreservedRightAngle + funreservedLeftAngle < fArcLimit * 2.0f)
                {
                    bool bRightGreater = funreservedRightAngle > funreservedLeftAngle;
                    const float fSpread = fabsf(funreservedRightAngle - funreservedLeftAngle);
                    fAngleOffset = NI_MIN(fSpread * 0.5f, fOffsetLimit);
                    if (bBeyondMax && fAngleDiff < fCombatMaintainOptimalRangeLateralAimAngleMax.uValue.f * DEG_1_CombatBehaviorRangedMovement)
                    {
                        float fSideAngle = bNegative ? funreservedRightAngle : funreservedLeftAngle;
                        float fRemainingAngle = fCombatMaintainOptimalRangeLateralAimAngleMax.uValue.f * DEG_1_CombatBehaviorRangedMovement - fAngleDiff;
                        fSideAngle = NI_MIN(fSideAngle, fRemainingAngle);
                        if (bRightGreater == bNegative)
                        {
                            fAngleOffset = NI_MAX(fAngleOffset, (fSideAngle + fAngleOffset) * 0.5f);
                        }
                        else
                        {
                            fAngleOffset = NI_MAX((fSideAngle - fAngleOffset) * 0.5f, 0.0f);
                        }
                        fAngleOffset *= fSign;
                    }
                    else
                    {
                        fAngleOffset *= bRightGreater ? -1.0f : 1.0f;
                    }
                }
                else
                {
                    if (funreservedLeftAngle < fArcLimit)
                    {
                        fAngleOffset = fArcLimit - funreservedLeftAngle;
                        if (fAngleOffset >= fOffsetLimit)
                            fAngleOffset = fOffsetLimit;
                        fAngleOffset = -fAngleOffset;
                    }
                    else if (funreservedRightAngle < fArcLimit)
                    {
                        fAngleOffset = fArcLimit - funreservedRightAngle;
                        if (fAngleOffset >= fOffsetLimit)
                            fAngleOffset = fOffsetLimit;
                    }
                }
                if (bNegative)
                {
                    fAngleOffset = NI_MIN(fAngleOffset, fAngleDiff - fCombatMaintainOptimalRangeLateralAimAngleMin.uValue.f * DEG_1_CombatBehaviorRangedMovement);
                }
                else
                {
                    fAngleOffset = NI_MAX(fAngleOffset, fCombatMaintainOptimalRangeLateralAimAngleMin.uValue.f * DEG_1_CombatBehaviorRangedMovement - fAngleDiff);
                }
            }
            fAngle += fAngleOffset;
            BSTSmallArray<NiPoint3, 8> locationArray;
            float fStepSign = -1.0f;
            for (unsigned int uiIndex = 1; uiIndex < (unsigned int)(iCombatMaintainOptimalRangeLocationCount.uValue.i + 1); ++uiIndex)
            {
                float fLocationAngle = (float)(uiIndex / 2) * fStepSign * fWidthRatio * fCombatMaintainOptimalRangeLocationWidthMult.uValue.f + fAngle;
                fStepSign *= -1.0f;
                NiPoint3 kLocation(NiPoint3_ZERO);
                kLocation.x = sinf(fLocationAngle);
                kLocation.y = cosf(fLocationAngle);
                kLocation *= fDistanceToTarget;
                kLocation += TargetLocation;
                locationArray.Add(kLocation);
            }
            float fMinRadius = fCombatMaintainOptimalRangeDistanceMin.uValue.f;
            float fRadius = spattacker->GetRadius() * 2.0f;
            fRadius = NI_MAX(fRadius, fMinRadius);
            float fSpeed = CombatPath::CalculateSpeed(spattacker, (CombatPath::SPEED)2, (CombatPath::DIRECTION)(bBeyondMax ? 0 : 1));
            ActorStance stance;
            BSTSmallArray<BSTTuple<NiPoint3, float>, 5> secondaryLocationArray;
            NiPoint3 chosenLocation(NiPoint3_ZERO);
            NiPoint3 newLocation;
            for (uint32_t uiIndex = 0; uiIndex < locationArray.size; ++uiIndex)
            {
                newLocation = locationArray[uiIndex];
                if (!pCombatController->CheckStraightPath(newLocation, fSpeed, fRadius, 3))
                    continue;
                NiPoint3& kLocation = locationArray[uiIndex];
                float fDeltaX = kLocation.x - newLocation.x;
                float fDeltaY = kLocation.y - newLocation.y;
                float fDistanceSquared = fDeltaX * fDeltaX + fDeltaY * fDeltaY;
                if (fDistanceSquared > real_38d1b717)
                {
                    secondaryLocationArray.Add(newLocation, fDistanceSquared);
                }
                else if (pCombatController->CheckAim(stance, newLocation, TargetLocation))
                {
                    chosenLocation = newLocation;
                    bResult = true;
                    break;
                }
            }
            if (!bResult && secondaryLocationArray.size != 0)
            {
                if (secondaryLocationArray.size > 1)
                {
                    uint32_t uiLastIndex = secondaryLocationArray.size - 1;
                    if (uiLastIndex != 0)
                    {
                        TupleUtils::SecondObjectSortingFunctor<NiPoint3, float> kSortingFunctor;
                        uint32_t uiPartition = ArrayPartitionRecursive(secondaryLocationArray, kSortingFunctor, 0, uiLastIndex);
                        if (uiPartition != 0)
                            ArrayQuickSortRecursive(secondaryLocationArray, kSortingFunctor, 0, uiPartition - 1);
                        if (uiPartition < secondaryLocationArray.size - 1)
                            ArrayQuickSortRecursive(secondaryLocationArray, kSortingFunctor, uiPartition + 1, uiLastIndex);
                    }
                }
                for (uint32_t uiIndex = 0; uiIndex < secondaryLocationArray.size; ++uiIndex)
                {
                    if (pCombatController->CheckAim(stance, secondaryLocationArray[uiIndex].First, TargetLocation))
                    {
                        chosenLocation = secondaryLocationArray[uiIndex].First;
                        bResult = true;
                        break;
                    }
                }
            }
            if (bResult)
            {
                spPath = CombatPathUtilities::CreateStraightPath(spattacker, chosenLocation, CombatPath_DEFAULT_RADIUS, 2);
                spPath->AddPathController(bBeyondMax ? new CombatApproachTargetPathController(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTargetHandle(), fRange, fCombatMaintainOptimalRangeFullSpeedRadius.uValue.f) : nullptr);
                spPath->Start();
                float fCheckPathInterval = fCombatMaintainOptimalRangeCheckPathTime.uValue.f;
                CheckPathTimer.fStartTime = AITimer_fTimer;
                CheckPathTimer.fTargetTime = fCheckPathInterval;
            }
        }
    }
    return bResult;
}
}   // namespace ns_CombatBehaviorMaintainOptimalRange_CreatePath
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
#pragma pop_macro("NI_MAX")
#pragma pop_macro("NI_MIN")

// @f4 0x14118db80  game/ai/combat/CombatBehaviorRangedMovement.cpp:790
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorAcquireOptimalRange_Enter {
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESForm* GetSpace() const;
};

class Actor : public TESObjectREFR
{
public:
    float GetRadius() const;
};

class HandleManager;

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: the handle manager's lookup, defined in this unit as in the game's header
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// The empty handle (BSUntypedPointerHandle<21,5>::hNull).
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// Q14: the actor handle with a copy constructor (the PDB declares one), so a handle passed by value is a temporary in memory
template <>
class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
    BSPointerHandle(const BSUntypedPointerHandle<21, 5>& arHandle) { iBits = arHandle.iBits; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// An actor known by its cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    // Q14: the handle taken by value
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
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

    NiPointer<T> spObject;
    T* pObject;
};

// Q14: the upper bound tested first
template <class T>
T Clamp(T aValue, T aLow, T aHigh)
{
    if (aValue > aHigh)
        return aHigh;
    if (aValue < aLow)
        return aLow;
    return aValue;
}

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}
    // Q14: inline accessor (the class has 25 methods in the PDB, 4 of them kept out of line). Read through it, the
    // value is taken before the other constructor arguments, which is the order the game loads them in.
    float QMaxRange() const { return fMaxRange; }
    // src: PC_PDB_2019 0x141193f30
    float ClampDistance(float afDistance) const { return Clamp(afDistance, fMinRange, fMaxRange); }
    float fMinRange;
    float fMaxRange;
};

class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;
    uint64_t UnreachableTargetArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCombatController;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t bTargetLOS;
    bool bUnk27;
};

class CombatInventory
{
public:
    uint64_t pCombatController;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t PrimaryItemArray_pBuffer;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t SecondaryItemArray_pBuffer;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t pEquipSlotArray;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t ItemDataMap_Map_pTerminator;
    uint64_t unk108;
    uint64_t ItemDataMap_Map_pTable;
    uint64_t DefaultEquipmentArray_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t DesiredEquipment_ItemArray_pBuffer;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t CurrentEquipment_ItemArray_pBuffer;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t EquippedItemArray_pBuffer;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    float fMaximumRange;
    float fUnk1B4;
    float fUnk1B8;
    float fPathRadius;
};

class CombatObject : public NiRefObject
{
};

class CombatAimController : public CombatObject
{
public:
    void ClearAim();
    uint64_t pCombatController;
    NiPoint3 AimLocation;
    uint32_t hTarget;
    int ePriority;
    int eCurrentPriority;
    unsigned int uiOwnerID;
    unsigned int Flags;
};

class CombatAimSource
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void CheckExactAim();
    virtual void GetTargetLocation();
    virtual void Update();
    virtual void ClearCombatController();
    virtual CombatAimController* CreateAimController();
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pCombatGroup;
    CombatState* pState;
    CombatInventory* pInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pCurrentCombatStyle;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    CombatAimSource* pAimSource;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    Actor* pCachedAttacker;
    Actor* pCachedTarget;
};

// CombatController::CheckMovement (PC_PDB_2019 0x1408a10f0, params arWorldLoc, afRadius). The PDB types the location
// as a world location; this caller hands it the address of its point local, so it is declared on the point here.
bool CombatController_CheckMovement_NiPoint3(const CombatController* apController, const NiPoint3& arWorldLoc, float afRadius);

class CombatBehaviorController
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t ResourceMap_pTerminator;
    uint64_t unk20;
    uint64_t ResourceMap_pTable;
    uint64_t ThreadArray_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t CurrentThreadStack_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pDefaultThread;
    CombatController* pCombatController;
};

struct CombatBehaviorFrameRef
{
    uint64_t uiIndex : 32;
    uint64_t uiUnk04 : 32;
};

class CombatBehaviorStack
{
public:
    struct Frame
    {
        void* pNode;
        unsigned int uiDataOffset;
        unsigned int uiUnk0C;
    };
    Frame* QFrames()
    {
        return uiUsingInternalBuffer ? reinterpret_cast<Frame*>(&Buffer) : Buffer.pExternal;
    }
    Frame& GetFrame(unsigned int auiIndex) { return QFrames()[auiIndex]; }
    char* pData;
    uint64_t unk08;
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        Frame* pExternal;
    } Buffer;
};

extern unsigned int MaintainOptimalRangeRestrictionTimer_uiOffset;

// Q14: the y and z floats of NiPoint3::ZERO, which the game references separately
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

struct ObjectPtr
{
    CombatBehaviorStack* pStack;
    unsigned int uiIndex;
    unsigned int uiUnk0C;
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();
    template <class T>
    T* GetCurrentContext()
    {
        ObjectPtr frame = CurrentFrame;
        return reinterpret_cast<T*>(frame.pStack->pData + frame.pStack->GetFrame(frame.uiIndex).uiDataOffset + MaintainOptimalRangeRestrictionTimer_uiOffset);
    }
    uint64_t Stack_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    ObjectPtr CurrentFrame;
    uint64_t pCurrentNode;
    uint64_t pPreviousNode;
    uint64_t unk148;
    uint64_t unk150;
    CombatBehaviorController* pBehaviorController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The current AI time.
extern float AITimer_fTimer;

extern const float fCombatAcquireOptimalRangeMinMovementDistance_uValue_str;

// The default path speed.
extern const float fCombatAcquireOptimalRangeFindPartnerDistance_uValue_str;

// The approach tolerance.
extern const float fCombatMaintainOptimalRangeFullSpeedRadius_uValue_str;

// The path check interval.
extern const float fCombatAcquireOptimalRangeInitialUpdateTime_uValue_str;

class CombatBehaviorContextRangedMovement
{
public:
    AITimer Timer;
};

class BGSWorldLocation
{
public:
    BGSWorldLocation(const NiPoint3& arPoint, TESForm* apSpace) : Point(arPoint), pSpace(apSpace) {}
    NiPoint3 Point;
    TESForm* pSpace;
};


class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    CombatPathDestinationLocation(const NiPoint3& arPoint, TESForm* apSpace, float afRadius) : Destination(arPoint, apSpace), fRadius(afRadius) {}
    BGSWorldLocation Destination;
    float fRadius;
};

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        kDefault = 0
    };
    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType) {}
    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    long uiRefCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell_pPtr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t Goal_Location_pNavMesh;
    uint64_t Goal_Location_pNavMeshes;
    uint64_t Goal_Location_spCell_pPtr;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint16_t SearchParameters_uiRetryCount;
    uint16_t usFlags;
};

class CombatPathingRequest : public BSPathingRequest
{
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPathController : public CombatObject
{
public:
    NiPointer<CombatObject> spPath;
};

class CombatApproachTargetPathController : public CombatPathController
{
public:
    virtual ~CombatApproachTargetPathController();
    // Q14: the outer radius is the inner radius plus a tolerance, added in the constructor (after the base is built)
    CombatApproachTargetPathController(ActorHandle ahTarget, float afRadius, float afTolerance)
        : hTarget(ahTarget), fInnerRadius(afRadius), fOuterRadius(afTolerance + afRadius), fPathingDistance(3.402823466e+38f), eSpeed(5)
    {
        UpdateTimer.fStartTime = -3.402823466e+38f;
        UpdateTimer.fTargetTime = -3.402823466e+38f;
        Flags.Flags = 2;
    }
    ActorHandle hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    int eSpeed;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

class CombatPath : public CombatObject
{
public:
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
    void AddAvoidNode(const BSPathingAvoidNode& arNode);
    void AddPathController(CombatPathController* apController);
};

NiPointer<CombatPath>& NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath>* apThis, CombatPath* apPath);

class CombatNavmeshSearch;

class CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicy() : pSearch(0) {}
    CombatNavmeshSearch* pSearch;
};

extern char BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode;

struct CombatHashMapStandIn
{
    CombatHashMapStandIn() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode), pEntries(0) {}
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    void* pSentinel;
    uint64_t unk20;
    void* pEntries;
};

struct CombatPathingZeroBlock
{
    CombatPathingZeroBlock() : pUnk00(0), pUnk08(0) {}
    void* pUnk00;
    void* pUnk08;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyFindAttackLocation(CombatAimController* apAimController, const CombatRange& arOptimalRange, const CombatRange& arMaximumRange)
        : spAimController(apAimController), OptimalRange(arOptimalRange), MaximumRange(arMaximumRange),
          Location1(NiPoint3::ZERO.x, NiPoint3_ZERO_y, NiPoint3_ZERO_z), Location2(NiPoint3::ZERO.x, NiPoint3_ZERO_y, NiPoint3_ZERO_z)
 {}
    CombatPathingGoalPolicyFindAttackLocation(const CombatPathingGoalPolicyFindAttackLocation& arOther);
    ~CombatPathingGoalPolicyFindAttackLocation();

    uint64_t Goal_pNavMesh;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NiPointer<CombatAimController> spAimController;
    CombatRange OptimalRange;
    CombatRange MaximumRange;
    CombatPathingZeroBlock Zero;
    NiPoint3 Location1;
    NiPoint3 Location2;
    CombatHashMapStandIn Map;
};

class CombatPathingRequestBase;

class CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicy() : pSearch(0) {}
    CombatNavmeshSearch* pSearch;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard()
        : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->uiRefCount))
            apPtr->DeleteThis(1);
    }
    T* pPtr;
};

template <class TGoal, class TSearch>
class CombatPathingRequestGeneric;

template <class TRequest>
class CombatPathRequest
{
public:
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

template <class TGoal, class TSearch>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<TGoal, TSearch> >
{
public:
    CombatPathRequestGeneric(const TGoal& arGoalData, const TSearch& arSearchData) : GoalData(arGoalData), SearchData(arSearchData) {}
    TGoal GoalData;
    TSearch SearchData;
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
    // @f4-second-body 0x14110d990
    CombatPathT(Actor* apActor, const TRequest& arRequest, const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
        : TBase(apActor, aFlags), Request(arRequest), Destination(arDestination)
    {
    }
    TRequest Request;
    TDestination Destination;
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

bool CombatPathUtilities_CheckUseSharedPath(Actor* apActor, CombatFlagsT<__int64> aFlags);

class CombatPathUtilities
{
public:
    template <class TGoal, class TSearch, class TDestination>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGoal& arGoalData, const TSearch& arSearchData,
        const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
    {
        return CreateCombatPath(apActor, CombatPathRequestGeneric<TGoal, TSearch>(arGoalData, arSearchData), arDestination, aFlags);
    }

protected:
    static bool CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aFlags);

    // @f4-second-body 0x14110b080
    template <class TRequest, class TDestination>
    static CombatPath* CreateCombatPath(Actor* apActor, const TRequest& arRequest, const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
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

class CombatAIFormulas
{
public:
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& arLocation, CombatRange& arRange);
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

template <class Context, class Action>
class CombatBehaviorContextChild : public Action
{
public:
    static Context* GetContext() { return CombatBehaviorController_pCurrentThread->GetCurrentContext<Context>(); }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

// Q14: the timer started through an inline helper (the interval is read first)
static void StartTimer(AITimer& arTimer, float afInterval)
{
    arTimer.fStartTime = AITimer_fTimer;
    arTimer.fTargetTime = afInterval;
}

static CombatController* GetCombatController()
{
    return CombatBehaviorController_pCurrentThread->pBehaviorController->pCombatController;
}

class CombatBehaviorAcquireOptimalRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;
    AITimer CheckPathTimer;
};

// src: PC_PDB_2019 0x14118db80
void CombatBehaviorAcquireOptimalRange::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());
    CombatHandlePtr<Actor> sptarget(GetCombatController()->GetTarget());
    NiPoint3 targetLocation(NiPoint3::ZERO);
    CombatController* pcombatController = GetCombatController();
    CombatBehaviorContextRangedMovement* pcontext = GetContext();
    if (AITimer_fTimer - pcontext->Timer.fStartTime >= pcontext->Timer.fTargetTime && pcombatController->pAimSource
        && pcombatController->pState->GetTargetLastSuspectedLocation(targetLocation))
    {
        CombatRange optimalRange;
        CombatAIFormulas::CalcOptimalRanges(spattacker, targetLocation, optimalRange);
        float fDistance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker, targetLocation));
        float fOptimalMin = optimalRange.fMinRange;
        if (fDistance > fOptimalMin)
            fOptimalMin = 0.0f;
        optimalRange.fMinRange = fOptimalMin;
        float fMinimumRange = 0.0f;
        if (fDistance <= fOptimalMin)
        {
            fMinimumRange = fCombatAcquireOptimalRangeMinMovementDistance_uValue_str + fDistance;
            if (fMinimumRange >= fOptimalMin)
                fMinimumRange = fOptimalMin;
        }
        CombatRange maximumRange(fMinimumRange, CombatRange(optimalRange.fMaxRange, pcombatController->pInventory->fMaximumRange).ClampDistance(fDistance - fCombatAcquireOptimalRangeMinMovementDistance_uValue_str));
        if (CombatController_CheckMovement_NiPoint3(pcombatController, targetLocation, maximumRange.fMaxRange))
        {
            NiPointer<CombatAimController> spAimController(pcombatController->pAimSource->CreateAimController());
            spAimController->Flags |= 2;
            spAimController->ClearAim();
            CombatPathingGoalPolicyFindAttackLocation findAttackLocationGoal(spAimController, optimalRange, maximumRange);
            CombatPathDestinationLocation findAttackLocationDestination(targetLocation, sptarget->GetSpace(),
                pcombatController->pInventory->fPathRadius);
            CombatFlagsT<__int64> iFlags = { GetCombatController()->pState->bUnk27 ? 2 : (static_cast<__int64>(static_cast<unsigned int>(fCombatAcquireOptimalRangeFindPartnerDistance_uValue_str)) << 48) | 0x300008002i64 };
            NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities::CreateGenericPath(spattacker, findAttackLocationGoal,
                CombatPathingSearchPolicyStandard(), findAttackLocationDestination, iFlags));
            float fAvoidRadius = fDistance - 32.0f;
            if (fAvoidRadius >= 192.0f)
                fAvoidRadius = 192.0f;
            float fTargetRadius = sptarget->GetRadius();
            if (fAvoidRadius <= fTargetRadius)
                fAvoidRadius = fTargetRadius;
            spPath->AddAvoidNode(BSPathingAvoidNode(targetLocation, fAvoidRadius, 3.402823466e+38f, BSPathingAvoidNode::kDefault));
            spPath->AddPathController(fDistance > optimalRange.fMinRange ? new CombatApproachTargetPathController(GetCombatController()->hTarget, optimalRange.QMaxRange(), fCombatMaintainOptimalRangeFullSpeedRadius_uValue_str) : 0);
            spPath->GetPathingRequest()->usFlags |= 0x10;
            spPath->Start();
            StartTimer(CheckPathTimer, fCombatAcquireOptimalRangeInitialUpdateTime_uValue_str);
        }
    }
    if (!spPath)
    {
        CombatBehaviorThread* pthread = CombatBehaviorController_pCurrentThread;
        pthread->SetFailed(true);
        pthread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorAcquireOptimalRange_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")

// @f4 0x14118e490  game/ai/combat/CombatBehaviorRangedMovement.cpp:889
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorAdjustRange_Enter {
// src: PC_PDB_2019 0x14118e490
// CombatBehaviorAdjustRange::Enter
// Unit: Game/AI/Combat/CombatBehaviorRangedMovement.cpp (CombatBehaviorRangedMovement.obj)
//
// Entering the "adjust range" step: once the context's timer has run out, and the attacker is free to
// move and facing its target, the step measures how far the attacker stands from the optimal range
// band, picks whether to close in or back off (possibly turned a little to the side), and tries a
// shuffle animation or a straight path to a point along that line, both ways round. With no path the
// step fails.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class Actor;


template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: the handle manager's lookup, defined in this unit as in the game's header
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// The empty handle (BSUntypedPointerHandle<21,5>::hNull).
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// Q14: the actor handle with a copy constructor (the PDB declares one), so a handle passed by value is a temporary in memory
template <>
class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
    BSPointerHandle(const BSUntypedPointerHandle<21, 5>& arHandle) { iBits = arHandle.iBits; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;



// The actor as far as this step reads it: the reference, the magic target and the actor state at 0x128.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// An actor known by its cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    // Q14: the handle taken by value
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject)
    {
    }
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// Q14: an actor held for the length of the step (the resolved smart pointer and the pointer to use).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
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

    NiPointer<T> spObject;
    T* pObject;
};

// Actor::IsMovementAnimationDriven, Actor::IsPointInAimCone, Actor::GetRadius, Actor::IsStartingAction and
// Actor::GetMobilityCrippled (not declared by the shared headers).
bool Actor_IsMovementAnimationDriven(Actor* apActor);
bool Actor_IsPointInAimCone(Actor* apActor, const NiPoint3& arPoint, float afAngle);
float Actor_GetRadius(Actor* apActor);
bool Actor_IsStartingAction(Actor* apActor);
unsigned char Actor_GetMobilityCrippled(Actor* apActor);

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;
};

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
    // Q14: inline accessor, as in CombatBehaviorAcquireOptimalRange::Enter of the same file (0x14118db80): read
    // through it, the maximum is taken before the other arguments, which is the order the game loads them in.
    float QMaxRange() const { return fMaxRange; }
    float fMinRange;
    float fMaxRange;
};

class CombatState
{
public:
    uint64_t UnreachableTargetArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCombatController;
    uint8_t bTargetDetected;
    bool bUnk21;
    uint8_t bTargetKnown;
    uint8_t bTargetSuspected;
    uint16_t unk24;
    uint8_t bTargetLOS;
    bool bUnk27;
};

class CombatObject : public NiRefObject
{
};


// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    enum SPEED
    {
        SPEED_NONE = 0,
        SPEED_WALK = 1,
        SPEED_JOG = 2
    };

    enum DIRECTION
    {
        DIRECTION_NONE = 0,
        DIRECTION_BACK = 1
    };

    virtual unsigned int GetClassType() const;
    virtual void SaveGame(void*) const;
    virtual void LoadGame(void*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();

    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed, DIRECTION aeDirection);
};

// NiPointer<CombatPath>::operator=(CombatPath*), the game's out-of-line copy.
NiPointer<CombatPath>& NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath>* apThis, CombatPath* apPath);

class CombatPathUtilities
{
public:
    static CombatPath* CreateStraightPath(Actor* apActor, const NiPoint3& arLocation,
                                          float afRadius, CombatFlagsT<__int64> aFlags);
    static CombatPath* CreateAnimatedPath(Actor* apActor, const NiPoint3& arLocation,
                                          CombatFlagsT<__int64> aFlags);
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget); }

    bool CheckAim(const NiPoint3& arLocation) const;
    bool CheckLocation(const NiPoint3& arLocation, float afTime, CombatFlagsT<int> aFlags) const;
    bool CheckStraightPath(NiPoint3& arLocation, float afSpeed, float afRadius,
                           CombatFlagsT<int> aFlags) const;
    bool ChooseBestMovementDirection(const NiPoint3& arFirst, const NiPoint3& arSecond,
                                     float afScale) const;

    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    uint64_t pCombatInventory;                       // +0x050
    uint64_t pCombatBlackboard;                      // +0x058
    uint64_t pBehaviorController;                    // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    uint64_t pCurrentCombatStyle;                    // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    Actor* pCachedAttacker;                         // +0x178
    Actor* pCachedTarget;                            // +0x180
};

// CombatController::SetStance-like request taken when the attacker steps out of cover range.
void CombatController_ChangeStance(CombatController* apController, int aiStance);

class CombatAIFormulas
{
public:
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& arLocation, CombatRange& arRange);
    static float Interpolate(float afX, float afX1, float afX2, float afX3, float afY1, float afY2, float afY3);
};

class BSUtilities
{
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned int auiAxis);
};

namespace BSRandom
{
    unsigned int UnsignedInt();
    float Float(float afMin, float afMax);
    float Float0To1();
}


// src: PC_PDB_2019 BGSActionData  (shared/misc/bgsactiondata.h)
class BGSActionData : public ActionInput
{
public:
    virtual ~BGSActionData() throw() {}

    BSFixedString strAnimEvent;                      // +0x028
    BSFixedString strTargetAnimEvent;                // +0x030
    uint64_t unk38;
    uint64_t pSequence;
    uint64_t pAnimObjIdle;
    uint64_t unk50;
    uint64_t unk58;
};

namespace AnimationSystemUtils
{
    class UtilsClipData
    {
    public:
        ~UtilsClipData() throw();

        uint64_t UnreachableTargetArray_pBuffer;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
    };
}

// Q14: the scrap array's destructor, as the engine's BSTArray template writes it
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray() throw()
    {
        T* pBuffer = static_cast<T*>(QBuffer());
        if (pBuffer)
        {
            const uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pBuffer[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_SHUFFLE = 29
    };

    float GetLength();

    BGSActionData ActionData;                                        // +0x000
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipDataArray;  // +0x060
    uint64_t unk80;                                                  // +0x080
};

// src: PC_PDB_2019 CombatMovementAnimation  (game/ai/combat/combatanimation.h)
class CombatMovementAnimation : public CombatAnimation
{
public:
    CombatMovementAnimation(Actor* apActor, CombatAnimation::ANIM aeAnim, const NiPoint3& arVector);

    bool FindAnimation(float afMinDistance, float afMaxDistance, float afMinAngle, float afMaxAngle);
    bool Execute();

    uint64_t unk88;                                  // +0x088
    uint32_t MovementVector_z;                                  // +0x090
    NiPoint3 Location;                               // +0x094
    float fMovementDirection;                                     // +0x0a0
    float fDistance;                                 // +0x0a4
};


template <class T1, class T2>
struct BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class CombatSmallArray
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    const T& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
    unsigned int uiSize;
};

class CombatBehaviorController;

// The offset of the ranged-movement context inside its stack frame.
extern unsigned int MaintainOptimalRangeRestrictionTimer_uiOffset;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
        unsigned int unk0C;
    };

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                                                      // +0x000
    CombatSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    unsigned int Flags;                                                             // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
};

// Q14: the combat controller of the current behaviour thread.
static CombatController* GetCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

template <class Context, class Action>
class CombatBehaviorContextChild : public Action
{
public:
    // Q14: the context frame pointer copied out of the thread, then the context found in the frame's stack buffer
    static Context* GetContext()
    {
        const CombatBehaviorThread::ObjectPtr contextPtr = CombatBehaviorController_pCurrentThread->ContextPtr;
        return reinterpret_cast<Context*>(contextPtr.pThread->Stack.pBuffer +
                                          contextPtr.pThread->StackFrameArray[contextPtr.uiStackIndex].Second +
                                          MaintainOptimalRangeRestrictionTimer_uiOffset);
    }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorContextRangedMovement  (game/ai/combat/combatbehaviorrangedmovement.h)
class CombatBehaviorContextRangedMovement
{
public:
    AITimer Timer;
};

// src: PC_PDB_2019 CombatBehaviorAdjustRange  (game/ai/combat/combatbehaviorrangedmovement.h)
class CombatBehaviorAdjustRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                    // +0x000
};

// The current AI time.
extern float AITimer_fTimer;

// DEG_1, DEG_60 and DEG_180.
extern const float DEG_1_CombatBehaviorRangedMovement;
extern const float DEG_60_CombatBehaviorRangedMovement;
extern const float DEG_180_CombatBehaviorRangedMovement;

// The default straight path radius.
extern const float CombatPath_DEFAULT_RADIUS;

// The step's game settings (Setting objects; the value is read with Setting::Float, kept copy 0x140008840).
extern Setting fCombatAdjustRangeDistanceMultMin;
extern Setting fCombatAdjustRangeDistanceMultMax;
extern Setting fCombatAdjustRangeBufferDistance;
extern Setting fCombatAdjustRangeDirectionChanceMin;
extern Setting fCombatAdjustRangeDirectionChanceMid;
extern Setting fCombatAdjustRangeDirectionChanceMax;
extern Setting fCombatAdjustRangeAngleMin;
extern Setting fCombatAdjustRangeAngleMax;
extern Setting fCombatAdjustRangeAngleChanceMin;
extern Setting fCombatAdjustRangeAngleChanceMax;
extern Setting fCombatAdjustRangeAngleTargetAimCone;
extern Setting fCombatAdjustRangeCrouchChance;
extern Setting fCombatAdjustRangeCrouchDistanceMax;
extern Setting fCombatAdjustRangeShuffleChance;
extern Setting fCombatAdjustRangeShuffleDistanceOffset;
extern Setting fCombatAdjustRangeShuffleDistanceMult;

// Q14: named file-scope 0.5f constant orders the scheduler tie between loading -0.0f and targetVec.x after Interpolate.
const float fHalf = 0.5f;

// src: PC_PDB_2019 0x14118e490
void CombatBehaviorAdjustRange::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());
    CombatHandlePtr<Actor> sptarget(GetCombatController()->GetTarget());
    // Q14: the target's location is named here, where the sibling Enter (0x14118db80) declares its targetLocation
    const NiPoint3& rtargetLocation = sptarget->data.Location;
    CombatController* pcombatController = GetCombatController();
    CombatBehaviorContextRangedMovement* pcontext = GetContext();

    if (AITimer_fTimer - pcontext->Timer.fStartTime >= pcontext->Timer.fTargetTime &&
        !Actor_IsMovementAnimationDriven(spattacker) &&
        Actor_IsPointInAimCone(spattacker, rtargetLocation, DEG_60_CombatBehaviorRangedMovement))
    {
        CombatState* pcombatState = pcombatController->pCombatState;
        if (!pcombatState->bUnk21)
        {
            const NiPoint3& rattackerLocation = spattacker->data.Location;

            NiPoint3 targetVec = rattackerLocation - rtargetLocation;
            const float fdistance = targetVec.UnitizeGetLength();
            const bool bflag = pcombatState->bUnk27;

            CombatRange optimalRange;
            CombatAIFormulas::CalcOptimalRanges(spattacker, rtargetLocation, optimalRange);
            const float fradius = Actor_GetRadius(spattacker);

            const float fscale = CombatAIFormulas::Interpolate(
                fdistance, optimalRange.fMinRange,
                (optimalRange.fMinRange + optimalRange.QMaxRange()) * fHalf,
                optimalRange.QMaxRange(), fCombatAdjustRangeDirectionChanceMin.Float(), fCombatAdjustRangeDirectionChanceMid.Float(), fCombatAdjustRangeDirectionChanceMax.Float());

            bool bcloseIn = pcombatController->ChooseBestMovementDirection(-targetVec, targetVec, fscale);

            if (bcloseIn || spattacker->CanStrafe())
            {
                const float fchance =
                    Actor_IsPointInAimCone(sptarget, rattackerLocation, fCombatAdjustRangeAngleTargetAimCone.Float() * DEG_1_CombatBehaviorRangedMovement)
                        ? fCombatAdjustRangeAngleChanceMax.Float()
                        : fCombatAdjustRangeAngleChanceMin.Float();
                if (BSRandom::Float0To1() <= fchance)
                {
                    const float fsign = BSRandom::UnsignedInt() < 0x7fffffff ? DEG_1_CombatBehaviorRangedMovement : -DEG_1_CombatBehaviorRangedMovement;
                    BSUtilities::RotateVector(targetVec, BSRandom::Float(fCombatAdjustRangeAngleMin.Float(), fCombatAdjustRangeAngleMax.Float()) * fsign, 2);
                }
            }

            for (unsigned int i = 0; i < 2 && spPath == 0; ++i)
            {
                float frangeDelta = bcloseIn ? fdistance - optimalRange.fMinRange
                                             : optimalRange.QMaxRange() - fdistance;
                frangeDelta -= fCombatAdjustRangeBufferDistance.Float();

                const float fminMove = fCombatAdjustRangeDistanceMultMin.Float();
                if (frangeDelta > fminMove * fradius)
                {
                    float fmove = BSRandom::Float(fminMove, fCombatAdjustRangeDistanceMultMax.Float()) * fradius;
                    if (fmove >= frangeDelta)
                        fmove = frangeDelta;

                    NiPoint3 newLocation = bcloseIn ? rattackerLocation - targetVec * fmove
                                                    : targetVec * fmove + rattackerLocation;

                    const float fspeed = CombatPath::CalculateSpeed(
                        spattacker, CombatPath::SPEED_JOG,
                        bcloseIn ? CombatPath::DIRECTION_NONE : CombatPath::DIRECTION_BACK);

                    const int iflags = bflag ? 0x2b : 0x23;

                    if (pcombatController->CheckStraightPath(newLocation, fspeed, fradius * 2.0f, iflags))
                    {
                        if (pcombatController->eCurrentStance == COMBAT_STANCE_CROUCH && BSRandom::Float0To1() <= fCombatAdjustRangeCrouchChance.Float())
                        {
                            const float fdx = rattackerLocation.x - newLocation.x;
                            const float fdy = rattackerLocation.y - newLocation.y;
                            const float fdz = rattackerLocation.z - newLocation.z;
                            if (!(fdx * fdx + fdy * fdy + fdz * fdz >= fCombatAdjustRangeCrouchDistanceMax.Float() * fCombatAdjustRangeCrouchDistanceMax.Float()) &&
                                (!bflag || pcombatController->CheckAim(newLocation)))
                            {
                                CombatController_ChangeStance(pcombatController, COMBAT_STANCE_CROUCH);
                            }
                        }

                        if (BSRandom::Float0To1() <= fCombatAdjustRangeShuffleChance.Float() && !Actor_IsStartingAction(spattacker) &&
                            !Actor_GetMobilityCrippled(spattacker))
                        {
                            CombatMovementAnimation shuffleAnim(spattacker, CombatAnimation::ANIM_SHUFFLE,
                                                                newLocation - rattackerLocation);

                            const float fanimDistance = shuffleAnim.fDistance;
                            float fminDistance = fanimDistance * fCombatAdjustRangeShuffleDistanceMult.Float();
                            const float fmaxShort = fanimDistance - fCombatAdjustRangeShuffleDistanceOffset.Float();
                            if (fminDistance >= fmaxShort)
                                fminDistance = fmaxShort;
                            if (!(fminDistance > 0.0f))
                                fminDistance = 0.0f;

                            if (shuffleAnim.FindAnimation(fminDistance, fanimDistance, 0.0f, DEG_180_CombatBehaviorRangedMovement) &&
                                pcombatController->CheckLocation(shuffleAnim.Location, shuffleAnim.GetLength(), iflags))
                            {
                                NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, shuffleAnim.Execute()
                                                           ? CombatPathUtilities::CreateAnimatedPath(
                                                                 spattacker, shuffleAnim.Location,
                                                                 0)
                                                           : 0);
                            }
                        }

                        if (spPath == 0)
                        {
                            NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities::CreateStraightPath(
                                                       spattacker, newLocation, CombatPath_DEFAULT_RADIUS,
                                                       2));
                            spPath->Start();
                        }
                    }
                }

                bcloseIn = !bcloseIn;
            }
        }
    }

    if (spPath == 0)
    {
        CombatBehaviorThread* pthread = CombatBehaviorController_pCurrentThread;
        pthread->SetFailed(true);
        pthread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorAdjustRange_Enter
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
