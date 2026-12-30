// src: PC_PDB_2019 0x140848730
// CombatBehaviorSideswipe::Enter
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// Entering the sideswipe behaviour: the attacker and its target are taken from the combat actor
// context (the cached pointer when it has one, otherwise resolved from the actor handle into a
// smart pointer held for the length of the step).  Standing close enough to the target postpones
// the next sideswipe.  A target location search, its result and the charging search data are
// created from the charge distance the attacker needs, the path of the sideswipe is built from the
// charge goal and search policies towards the target, started at charge speed with the target as an
// avoid node, the actor's aim is pinned for the length of the behaviour and the charging movement
// context is pointed at the target.
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <type_traits>
#include "shared/BGSSaveGameBuffer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSFastNavmeshTriLocation.h"

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    __forceinline void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    __forceinline unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    // The last reference of a holder is let go in two steps: the count is dropped, and the object
    // the holder still names is deleted.
    __forceinline bool DropRef()
    {
        return _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0;
    }

    unsigned int m_uiRefCount;
};

// The handled objects keep the free-list bits of their handle in the low bits of the count.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int GetRefCount() const { return m_uiRefCount & 0x3ff; }

    __forceinline unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if ((uiCount & 0x3ff) == 0)
            DeleteThis();
        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    __forceinline NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    __forceinline ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    __forceinline NiPointer& operator=(T* apObject)
    {
        T* const pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The member pointer a pathing policy keeps: its release drops the count and deletes the object
// the policy still names.
template <class T>
class NiPointerRef
{
public:
    __forceinline NiPointerRef(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    __forceinline ~NiPointerRef()
    {
        if (m_pObject != 0 && m_pObject->DropRef())
            m_pObject->DeleteThis();
    }

    T* m_pObject;
};


template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;
class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // The handle manager touches the handle and the smart pointer it is given and nothing else.
    __declspec(noalias) static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspOut);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);

    // An object that is not reference counted any more cannot be handled: it gets the null handle.
    __forceinline static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject)
    {
        if (apObject != 0 && apObject->GetRefCount() == 0)
            return BSUntypedPointerHandle_21_5_hNull;

        return CreateHandle(apObject);
    }

    // The same, for an object a behaviour step holds: the handle manager is given the pointer the
    // holder names when it is called.
    __forceinline static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandleOf(
        T* volatile& arpObject)
    {
        T* const pObject = arpObject;
        if (pObject != 0 && pObject->GetRefCount() == 0)
            return BSUntypedPointerHandle_21_5_hNull;

        return CreateHandle(arpObject);
    }
};

// src: modding community form layout
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char ucFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 OBJ_REFR  (shared/tesforms/world/tesobjectrefr.h): the reference's angle sits at
// +0x0c0 and its location at +0x0d0.
class Actor : public TESObjectREFR
{
public:
    std::aligned_storage<0xa0, 8>::type ActorData;           // +0x030
    NiPoint3 Location;                                       // +0x0d0
};

// src: PC_PDB_2019 MemoryManager  (bsmain/memorymanager.h)
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    __forceinline static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apuiInitState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;

__forceinline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Instance_cbuffer;
}


// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatTargetLocation;

// src: PC_PDB_2019 CombatTargetLocationSearch  (game/ai/combat/combattargetmap.h)
class CombatTargetLocationSearch : public CombatObject
{
public:
    CombatTargetLocationSearch(Actor* apActor, Actor* apTarget, float afDistance);

    std::aligned_storage<0x58, 8>::type SearchData;          // +0x010
    unsigned int eState;                                     // +0x068
    unsigned int uiGoalLocationIndex;                        // +0x06c
    std::aligned_storage<0x8, 8>::type ResultLock;           // +0x070
};

// src: PC_PDB_2019 CombatTargetLocationSearchResult  (game/ai/combat/combattargetmap.h)
class CombatTargetLocationSearchResult : public CombatObject
{
public:
    CombatTargetLocationSearchResult(CombatTargetLocationSearch* apSearch);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;       // +0x010
    NiPointer<CombatTargetLocation> spTargetLocation;                   // +0x018
};

// src: PC_PDB_2019 CombatChargingSearchData  (game/ai/combat/combatbehaviorchargingmovement.cpp)
class CombatChargingSearchData : public CombatObject
{
public:
    CombatChargingSearchData(float afChargeDistance, float afRange, bool abConsiderDirectPath,
                             bool abIsSideChosen, bool abSidePreference);

    std::aligned_storage<0x40, 8>::type LocationData;        // +0x010
    float fChargeDistance;                                   // +0x050
    float fRange;                                            // +0x054
    unsigned int uiDirection;                                // +0x058
    bool bConsiderDirectPath;                                // +0x05c
    bool bIsSideChosen;                                      // +0x05d
    bool bSidePreference;                                    // +0x05e
};

class CombatAimController : public CombatObject
{
};

struct CommandOptions
{
    CommandOptions() { uiOptions[0] = 0; }

    unsigned int uiOptions[1];
};

// src: PC_PDB_2019 CombatDisableAimController  (game/ai/combat/combataimcontroller.h)
class CombatDisableAimController : public CombatAimController
{
public:
    CombatDisableAimController(void* apContext, unsigned int auiPriority, CommandOptions aOptions);

    std::aligned_storage<0x30, 8>::type ControllerData;      // +0x010
};


// src: PC_PDB_2019 BSPathingRequest  (bspathing/bspathingrequest.h)
class BSPathingRequest
{
public:
    std::aligned_storage<0x90, 8>::type RequestData;         // +0x000
    float fSpeedMult;                                        // +0x090
    std::aligned_storage<0x44, 4>::type RequestData094;      // +0x094
    unsigned int uiFlags;                                    // +0x0d8
};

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

    NiPoint3 Point1;                                         // +0x000
    NiPoint3 Point2;                                         // +0x00c
    float fRadius;                                           // +0x018
    float fCost;                                             // +0x01c
    AVOID_NODE_TYPE eType;                                   // +0x020
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    enum SPEED
    {
        kSpeedCharge = 5
    };

    virtual void Start();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual BSPathingRequest* GetRequest() const;

    static float GetNormalizedSpeed(SPEED aeSpeed);

    void AddAvoidNode(const BSPathingAvoidNode& arNode);

    unsigned int uiRequestID;                                // +0x010
    unsigned int eState;                                     // +0x014
    unsigned int eSearchState;                               // +0x018
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) { Flags[0] = aFlags; }

    T Flags[1];
};

class CombatNavmeshSearch;
class CombatPathingRequest;


// src: PC_PDB_2019 CombatPathingGoalPolicy  (game/ai/combat/combatpathingpolicy.h)
class CombatPathingGoalPolicy
{
public:
    __forceinline CombatPathingGoalPolicy() : pSearch(0) { }

    CombatNavmeshSearch* pSearch;                            // +0x000
};

// src: PC_PDB_2019 CombatPathingGoalPolicyLocation  (game/ai/combat/combatpathingpolicy.h)
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy
{
public:
    BSFastNavmeshTriLocation Goal;                           // +0x008
};

// src: PC_PDB_2019 CombatPathingGoalPolicyStandard  (game/ai/combat/combatpathingpolicy.h)
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation
{
};

// src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation  (game/ai/combat/combattargetmap.h)
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard
{
public:
    __forceinline CombatPathingGoalPolicyFindTargetLocation(CombatTargetLocationSearch* apSearch)
        : spTargetLocationSearch(apSearch)
    {
    }

    NiPointerRef<CombatTargetLocationSearch> spTargetLocationSearch;    // +0x028
};

// src: PC_PDB_2019 CombatPathingGoalPolicyCharge
// (game/ai/combat/combatbehaviorchargingmovement.cpp)
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    __forceinline CombatPathingGoalPolicyCharge(CombatTargetLocationSearch* apSearch,
                                                CombatChargingSearchData* apSearchData)
        : CombatPathingGoalPolicyFindTargetLocation(apSearch), spSearchData(apSearchData)
    {
    }

    NiPointerRef<CombatChargingSearchData> spSearchData;                // +0x030
};

// src: PC_PDB_2019 CombatPathingSearchPolicy  (game/ai/combat/combatpathingpolicy.h)
class CombatPathingSearchPolicy
{
public:
    __forceinline CombatPathingSearchPolicy() : pSearch(0) { }

    CombatNavmeshSearch* pSearch;                            // +0x000
};

// src: PC_PDB_2019 CombatPathingSearchPolicyStandard  (game/ai/combat/combatpathingpolicy.h)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    __forceinline CombatPathingSearchPolicyStandard()
        : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false),
          bCanFloat(false)
    {
    }

    CombatPathingRequest* pRequest;                          // +0x008
    bool bBackwardSearch;                                    // +0x010
    bool bLargeActor;                                        // +0x011
    bool bCanWalk;                                           // +0x012
    bool bCanSwim;                                           // +0x013
    bool bCanFloat;                                          // +0x014
};

// The scatter table of the node map the charge search policy keeps: its entries point at the shared
// empty-table sentinel until the first node is added.
struct BSTScatterTableDefaultKVStorage;
struct BSTScatterTableDefaultHashPolicyTag;

template <class K, class V>
struct BSTTuple
{
    K First;
    V Second;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
};

template <class E>
struct BSTScatterTableHeapAllocator
{
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
};

extern void* BSTScatterTableKernel_deadbeef_BSTTuple_uchar;

template <class TRAITS>
struct BSTScatterTableBase
{
    __forceinline BSTScatterTableBase()
        : pEntries(&BSTScatterTableKernel_deadbeef_BSTTuple_uchar), uiCapacity(0), uiFreeCount(0), uiFreeIndex(0), uiPad020(0)
    {
    }

    unsigned int uiPad000;                                   // +0x000
    unsigned int uiCapacity;                                 // +0x004
    unsigned int uiFreeCount;                                // +0x008
    unsigned int uiFreeIndex;                                // +0x00c
    void** pEntries;                                         // +0x010
    void* pPad018;                                           // +0x018
    unsigned long long uiPad020;                             // +0x020

protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableTraits<unsigned int, BSTTuple<unsigned char, bool>,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<
                                  BSTScatterTableEntry<unsigned int, BSTTuple<unsigned char, bool>,
                                                       BSTScatterTableDefaultKVStorage> >,
                              8>
    NodeMapTraits;

// The kernel the table's buckets are reached through sits before the table itself.
struct BSTScatterTableKernel
{
    void* pKernel;                                           // +0x000
};

template <class K, class V>
struct BSTHashMap : public BSTScatterTableKernel, public BSTScatterTableBase<NodeMapTraits>
{
};

// src: PC_PDB_2019 CombatPathingSearchPolicyCharge
// (game/ai/combat/combatbehaviorchargingmovement.cpp)
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard
{
public:
    __forceinline CombatPathingSearchPolicyCharge(CombatTargetLocationSearch* apSearch,
                                                  CombatChargingSearchData* apSearchData)
        : spTargetLocationSearch(apSearch), spSearchData(apSearchData)
    {
    }

    NiPointerRef<CombatTargetLocationSearch> spTargetLocationSearch;    // +0x018
    NiPointerRef<CombatChargingSearchData> spSearchData;                // +0x020
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool> > NodeMap;   // +0x028
};

class CombatPathDestination
{
};

class CombatPathDestinationLocation
{
};

// src: PC_PDB_2019 CombatPathDestinationRef  (game/ai/combat/combatpath.h)
class CombatPathDestinationRef
{
public:
    void* pVtbl;                                             // +0x000
    std::aligned_storage<0x20, 8>::type DestinationData;     // +0x008
    unsigned int hRef;                                       // +0x028
    float UpdateRefTimer;                                    // +0x02c
    unsigned int uiPad030;                                   // +0x030
};

// src: PC_PDB_2019 CombatPathDestinationActor  (game/ai/combat/combatpath.h)
class CombatPathDestinationActor : public CombatPathDestinationRef
{
public:
    CombatPathDestinationActor(Actor* apActor, float afHeight);

    float fHeight;                                           // +0x038
};

// src: PC_PDB_2019 CombatPathUtilities  (game/ai/combat/combatpathutilities.h)
class CombatPathUtilities
{
public:
    static BSPathingAvoidNode CreateActorAvoidNode(const Actor& arActor, float afRadius);

    template <class TGOAL, class TSEARCH, class TDESTINATION>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGOAL& arGoalPolicy,
                                         const TSEARCH& arSearchPolicy,
                                         const TDESTINATION& arDestination,
                                         CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    std::aligned_storage<0x1b0, 8>::type InventoryData;      // +0x000
    float fMaxRange;                                         // +0x1b0
    float fOptimalMinRange;                                  // +0x1b4
};

class CombatState;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    std::aligned_storage<0x48, 8>::type ContextData;         // +0x000
    CombatState* pCombatState;                               // +0x048
    CombatInventory* pCombatInventory;                       // +0x050
    std::aligned_storage<0x10, 8>::type ContextData058;      // +0x058
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type ContextData070;     // +0x070
    Actor* spCachedAttacker;                                  // +0x178
    Actor* spCachedTarget;                                    // +0x180
};

class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type BehaviorData;        // +0x000
    CombatController* pCombatController;                       // +0x068
};

// One context on the behaviour thread's context stack: where the context's data sits in the
// thread's context buffer.
class CombatBehaviorContextEntry
{
public:
    unsigned long long uiContextType;                        // +0x000
    unsigned int uiContextOffset;                            // +0x008
    unsigned int uiContextSize;                              // +0x00c
};

class CombatBehaviorContextStack
{
public:
    char* pBuffer;                                           // +0x000
    unsigned long long uiBufferSize;                         // +0x008
    unsigned int uiCapacityAndLocal;                         // +0x010 (bit 31: entries are local)
    unsigned int uiEntryCount;                               // +0x014
    CombatBehaviorContextEntry* pEntries;                    // +0x018 (the local entries, when
                                                             //         bit 31 of the capacity is set)
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    std::aligned_storage<0x128, 8>::type ThreadData;         // +0x000
    CombatBehaviorContextStack* pContextStack;               // +0x128
    unsigned long long uiContextIndex;                       // +0x130
    std::aligned_storage<0x20, 8>::type ThreadData138;       // +0x138
    CombatBehaviorController* pContextData;                 // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The distance a sideswipe needs the target to be within, the time a sideswipe is postponed by,
// the allowance of consecutive path failures, the current AI time and the radius of the target's
// avoid node.
extern const float fCombatChargingSideswipeRechargeRadius_uValue_str;
extern const float fCombatChargingSideswipeRechargeTime_uValue_str;
extern const unsigned int uiCombatChargingRepathThresholdGoDirect_uValue_str;
extern const float AITimer_fTimer;
extern const float real_ff7fffff;

// CombatAIFormulas::CalcChargeDistance
float CombatAIFormulas_CalcChargeDistance(Actor* apActor, Actor* apTarget);

class CombatTrackTargetAimController;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;
class CombatBehaviorAction;

template <class TContext>
class CombatBehaviorContext
{
};

template <class TSink, class TEvent>
class CombatBehaviorEventSink
{
};

class AITimeStamp
{
public:
    float fTime;
};

// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement :
    public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x000
    NiPointer<CombatTargetLocation> spTargetLocation;               // +0x008
};

class CombatProblematicTargets
{
public:
    unsigned long long Targets000;
    unsigned long long Targets008;
    unsigned long long Targets010;
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorContextChargingMovement :
    public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<Actor> spPriorityTarget;                              // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// An actor named by the context: its cached pointer, and the handle to resolve when there is none.
struct CombatActorRef
{
    __forceinline CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the context's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetActorContext()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pCombatController;
    }

    __forceinline static void GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetActorContext()->hAttacker;
        const CombatActorRef kRef(GetActorContext()->spCachedAttacker, hContext);
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arAttacker.pActor = arAttacker.spActor.m_pObject;
        }
        else
        {
            arAttacker.pActor = kRef.pActor;
        }
    }

    __forceinline static void GetTarget(CombatActorPtr& arTarget)
    {
        const ActorHandle hContext = GetActorContext()->hTarget;
        const CombatActorRef kRef(GetActorContext()->spCachedTarget, hContext);
        arTarget.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            arTarget.pActor = arTarget.spActor.m_pObject;
        }
        else
        {
            arTarget.pActor = kRef.pActor;
        }
    }

    // The context of the behaviour node the thread is running, in the thread's context buffer.
    __forceinline static CombatBehaviorContextChargingMovement* GetCurrentContext()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorContextStack* const pStack = pThread->pContextStack;
        const unsigned long long uiContext = pThread->uiContextIndex;
        const CombatBehaviorContextEntry* const pEntries =
            (pStack->uiCapacityAndLocal & 0x80000000) != 0
                ? reinterpret_cast<const CombatBehaviorContextEntry*>(&pStack->pEntries)
                : pStack->pEntries;
        return reinterpret_cast<CombatBehaviorContextChargingMovement*>(
            pStack->pBuffer + pEntries[static_cast<unsigned int>(uiContext)].uiContextOffset);
    }
};

template <class TContext, class TAction>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;
};

template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorSideswipe  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorSideswipe :
    public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
    public CombatBehaviorEventSink<CombatBehaviorSideswipe, const CombatNonSupportContactEvent>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                               // +0x008
    NiPointer<CombatDisableAimController> spAimController;                      // +0x010
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;               // +0x018
    NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;   // +0x020
    NiPointer<CombatChargingSearchData> spSearchData;                           // +0x028
    unsigned int uiConsecutiveSideswipePathFailures;                            // +0x030
};

// src: PC_PDB_2019 0x140848730
void CombatBehaviorSideswipe::Enter()
{
    CombatActorPtr spattacker;
    CombatBehaviorAccessors::GetAttacker(spattacker);

    CombatActorPtr sptarget;
    CombatBehaviorAccessors::GetTarget(sptarget);

    Actor* const pAttacker = spattacker.pActor;
    if (pAttacker != 0)
    {
        Actor* const pTarget = sptarget.pActor;
        if (pTarget != 0)
        {
            const float fToTargetX = pAttacker->Location.x - pTarget->Location.x;
            const float fToTargetY = pAttacker->Location.y - pTarget->Location.y;
            const float fToTargetZ = pAttacker->Location.z - pTarget->Location.z;
            if (fToTargetY * fToTargetY + fToTargetX * fToTargetX + fToTargetZ * fToTargetZ <
                fCombatChargingSideswipeRechargeRadius_uValue_str * fCombatChargingSideswipeRechargeRadius_uValue_str)
            {
                if ((reinterpret_cast<uintptr_t>(pTarget) & 1) != 0)
                    GetContext()->AllowSideswipe.fTime = AITimer_fTimer + fCombatChargingSideswipeRechargeTime_uValue_str;
                else
                    GetContext()->AllowSideswipe.fTime = AITimer_fTimer + fCombatChargingSideswipeRechargeTime_uValue_str;
            }
        }
    }

    const float fRange = CombatBehaviorAccessors::GetActorContext()->pCombatInventory->fOptimalMinRange;
    const float fChargeDistance = CombatAIFormulas_CalcChargeDistance(spattacker.pActor, sptarget.pActor) + fRange;

    void* const pSearchStorage =
        MemoryManager::GetSingleton().Allocate(sizeof(CombatTargetLocationSearch), 0, false);
    spTargetLocationSearch = pSearchStorage != 0
        ? new (pSearchStorage) CombatTargetLocationSearch(spattacker.pActor, sptarget.pActor, fRange)
        : 0;

    void* const pResultStorage =
        MemoryManager::GetSingleton().Allocate(sizeof(CombatTargetLocationSearchResult), 0, false);
    spTargetLocationSearchResult = pResultStorage != 0
        ? new (pResultStorage) CombatTargetLocationSearchResult(spTargetLocationSearch.m_pObject)
        : 0;

    bool bIsSideChosen = false;
    bool bSidePreference = false;
    const CombatChargingSearchData* const pLastSearchData = spSearchData.m_pObject;
    if (pLastSearchData != 0)
    {
        bIsSideChosen = pLastSearchData->bIsSideChosen;
        bSidePreference = pLastSearchData->bSidePreference;
    }

    void* const pSearchDataStorage =
        MemoryManager::GetSingleton().Allocate(sizeof(CombatChargingSearchData), 0, false);
    spSearchData = pSearchDataStorage != 0
        ? new (pSearchDataStorage) CombatChargingSearchData(
              fChargeDistance, fRange, uiConsecutiveSideswipePathFailures > uiCombatChargingRepathThresholdGoDirect_uValue_str,
              bIsSideChosen, bSidePreference)
        : 0;

    CombatPathDestinationActor destination(sptarget.pActor, fRange);
    CombatPathingGoalPolicyCharge goalPolicy(spTargetLocationSearch.m_pObject,
                                             spSearchData.m_pObject);
    CombatPathingSearchPolicyCharge searchPolicy(spTargetLocationSearch.m_pObject,
                                                 spSearchData.m_pObject);

    spPath = CombatPathUtilities::CreateGenericPath(spattacker.pActor, goalPolicy, searchPolicy,
                                                   destination, CombatFlagsT<__int64>(0xd0005));

    spPath->GetRequest()->fSpeedMult = CombatPath::GetNormalizedSpeed(CombatPath::kSpeedCharge);
    BSPathingRequest* const pRequest = spPath->GetRequest();
    Actor* const pAvoidActor = sptarget.pActor;
    const float fAvoidNodeCost = real_ff7fffff;
    pRequest->uiFlags |= 0x800;
    CombatPath* const pPath = spPath.m_pObject;
    pPath->AddAvoidNode(
        CombatPathUtilities::CreateActorAvoidNode(*pAvoidActor, fAvoidNodeCost));
    spPath->Start();

    void* const pAimStorage =
        MemoryManager::GetSingleton().Allocate(sizeof(CombatDisableAimController), 0, false);
    spAimController = pAimStorage != 0
        ? new (pAimStorage) CombatDisableAimController(
              CombatBehaviorAccessors::GetActorContext(), 6, CommandOptions())
        : 0;

    CombatBehaviorContextChargingMovement* const pContext =
        CombatBehaviorAccessors::GetCurrentContext();
    pContext->hMoveTarget =
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandleOf(sptarget.pActor);
}
