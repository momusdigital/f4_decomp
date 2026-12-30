// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "AITimeStamp.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include <float.h>
#include "AIProcess.h"
#include "BSHandleRefObject.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatState.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x14114f0c0  game/ai/combat/CombatBehaviorFlight.cpp:251
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorHover_Enter {
// src: PC_PDB_2019 0x14114f0c0
// CombatBehaviorHover::Enter
// Unit: Game/AI/Combat/CombatBehaviorFlight.cpp (CombatBehaviorFlight.obj)
//
// Entering the hover behaviour: take the combat attacker and the combat target (each the
// controller's cached pointer when it has one, otherwise resolved from its actor handle into a
// smart pointer held for the length of the step).  While the attacker is in a worldspace and the
// flight guard allows it, collect the qualifying hover spots around the target's anticipated
// location, shuffle them, and turn the first few the attacker can aim from into the goals of a
// hover path.  With at least one goal the path is built and started and the behaviour takes a
// fresh track-target aim controller; with none the behaviour thread fails and ascends.
#define BSTARRAY_SPECIAL_MEMBERS



// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }

    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& arPoint) const
    {
        return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z);
    }

    // src: PC_PDB_2019 0x141b8f7d0
    float GetUnclampedZAngleFromVector() const;

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h)
// The sixteen byte aligned point.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() { }
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) { }
    ~NiPoint3A() { }
};

// The invalid point every pathing goal starts out aimed at, and the one a face target that only
// names an angle carries.
extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

// The compiler's own float constants (read out of the image): FLT_MAX and the goal radius.
extern const float real_7f7fffff;
extern const float real_41200000;

class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f290
    TESWorldSpace* GetWorldspace();

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* volatile pParentCell;         // +0x0b8
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d86550
    float GetFlightRadius() const;
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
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


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : iFlags(aFlags) { }

    bool GetBit(unsigned int auiBit) const
    {
        return ((static_cast<unsigned int>(iFlags) >> auiBit) & 1) != 0;
    }
    bool IsBitClear(unsigned int auiBit) const { return !GetBit(auiBit); }

    T iFlags;
};

// The game time the AI timers run on.
extern const float AITimer_fTimer;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    bool IsTimeElapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    float fStartTime;
    float fTargetTime;
};


// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    BSPathingLocation();                                        // 0x142488da0
    BSPathingLocation(const BSPathingLocation& arLocation);     // 0x142488de0
    ~BSPathingLocation();                                       // 0x1424891c0
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);   // 0x1424891f0

    NiPoint3 Location;                   // +0x00
    unsigned int unk00c;
    const BSNavmeshInfo* pNavMesh;       // +0x10
    const void* pNavMeshes;              // +0x18
    uint64_t spCell;                     // +0x20
    unsigned short usTriangle;           // +0x28
    unsigned char uiFlags;               // +0x2a
    union
    {
        unsigned char uiClientData;      // +0x2b  (every READ)
        volatile unsigned char uiClientDataW;    // the write-only twin (every STORE)
    };
};

// src: PC_PDB_2019 BSPathingFaceTarget  (bspathfinding/bspathingfacetarget.h)
struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_TYPE_NONE = 0,
        FACE_TARGET_TYPE_ANGLE = 1
    };

    BSPathingFaceTarget(FACE_TARGET_TYPE aeType, const NiPoint3& arPoint, float afAngle,
                        float afAngleToleranceCCW, float afAngleToleranceCW)
        : eType(aeType), Point(arPoint), fAngle(afAngle),
          fAngleToleranceCCW(afAngleToleranceCCW), fAngleToleranceCW(afAngleToleranceCW)
    {
    }

    FACE_TARGET_TYPE eType;              // +0x00
    NiPoint3 Point;                      // +0x04
    float fAngle;                        // +0x10
    float fAngleToleranceCCW;            // +0x14
    float fAngleToleranceCW;             // +0x18
};

// src: PC_PDB_2019 BSPathingGoal  (bspathfinding/bspathinggoal.h)
class BSPathingGoal
{
public:
    BSPathingGoal();

    // The goal keeps the client data of the location it already has.
    __forceinline void SetLocation(const BSPathingLocation& arLocation)
    {
        const unsigned char uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    void SetFaceTarget(const BSPathingFaceTarget& arFaceTarget);         // 0x1425035e0

    NiPoint3 TargetPoint;                // +0x00
    float fTargetAngleTolerance;         // +0x0c
    BSPathingLocation Location;          // +0x10
    float fZDelta;                       // +0x40
    float fGoalRadius;                   // +0x44
    float fNormalizedSpeedAtGoal;        // +0x48
};

inline BSPathingGoal::BSPathingGoal()
    : TargetPoint(NiPoint3_ZERO), fTargetAngleTolerance(real_7f7fffff),
      fZDelta(3.402823466e+38f), fGoalRadius(3.402823466e+38f), fNormalizedSpeedAtGoal(0.0f)
{
    Location.uiClientDataW = 0;
}

// src: PC_PDB_2019 Pathing  (bspathfinding/pathing.h)
class Pathing
{
public:
    // src: PC_PDB_2019 0x140768690
    BSPathingLocation MakePathingLocation(const NiPoint3& arPoint, TESObjectCELL* apCell);

    static Pathing* GetSingleton();
};

// Pathing::pinstanceS, the pathing singleton.  src: PC_PDB_2019 0x1458cd038
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

__forceinline Pathing* Pathing::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_Pathing;
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiLimit);        // 0x141b12c80
    float Float(float afMin, float afMax);                 // 0x141b12e50
}

namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, unsigned int auiItemSize);
}

class ScrapHeap;

// src: PC_PDB_2019 BSScrapArrayAllocator  (bscore/bsscraparray.h)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) { }

    void Deallocate();                              // 0x141b114b0

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// The engine's dynamic array: the allocator it was built on, then the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { }

    __forceinline ~BSTArray()
    {
        if (this->pBuffer)
        {
            DestroyItems();
            this->Deallocate();
            this->size = 0;
        }
    }

    __forceinline void DestroyItems()
    {
        const unsigned int uiCount = this->size;
        if (uiCount != 0)
        {
            size_t uiLeft = uiCount;
            T* pItem = static_cast<T*>(this->pBuffer);
            do
            {
                pItem->~T();
                ++pItem;
            } while (--uiLeft);
        }
    }

    __forceinline unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                                      this->uiAllocSize, sizeof(T));
        if (uiIndex == 0xffffffff)
            return 0xffffffff;

        T* const pItem = static_cast<T*>(this->pBuffer) + uiIndex;
        if (pItem != 0)
            new (static_cast<void*>(pItem)) T(arItem);

        return uiIndex;
    }

    // Fisher-Yates over the array's own block: the item the random index names is swapped with
    // the one at the running byte offset from the back.
    __forceinline void Shuffle()
    {
        const unsigned int uiCount = this->size;
        if (uiCount > 1)
        {
            unsigned int i = uiCount - 1;
            if (i != 0)
            {
                size_t nOffset = static_cast<size_t>(i) * sizeof(T);
                do
                {
                    const unsigned int uiIndex = BSRandom::UnsignedInt(i + 1);
                    T kTemp;
                    BSTArrayInternal::SwapElements(
                        reinterpret_cast<char*>(this->pBuffer) + nOffset,
                        static_cast<T*>(this->pBuffer) + uiIndex, &kTemp, sizeof(T));
                    nOffset -= sizeof(T);
                    --i;
                } while (i != 0);
            }
        }
    }

    unsigned int QSize() const { return this->size; }

    T* QItems() const { return static_cast<T*>(this->pBuffer); }
};

// src: PC_PDB_2019 BSScrapArray<T>  (bscore/bsscraparray.h)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The goal array's teardown: the only non-trivial element destructor this unit instantiates.
// Walking the element's BSPathingLocation member directly puts the member's offset on the
// pointer before the loop, where the game has it.
template <>
__forceinline void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::DestroyItems()
{
    const unsigned int uiCount = this->size;
    if (uiCount != 0)
    {
        BSPathingLocation* pLocation = &static_cast<BSPathingGoal*>(this->pBuffer)->Location;
        size_t uiLeft = uiCount;
        do
        {
            pLocation->~BSPathingLocation();
            pLocation = reinterpret_cast<BSPathingLocation*>(
                reinterpret_cast<char*>(pLocation) + sizeof(BSPathingGoal));
        } while (--uiLeft);
    }
}

// src: PC_PDB_2019 MemoryManager  (bsmain/memorymanager.h)
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apuiInitState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;

inline MemoryManager& MemoryManager::GetSingleton()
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

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                       // +0x038
};

class CombatController;

// src: PC_PDB_2019 CombatAimControllerBase  (game/ai/combat/combataimcontroller.h)
class CombatAimControllerBase : public CombatObject
{
public:
    virtual void Reset();
    virtual void Clear();
    virtual void Begin();
    virtual void End();
    virtual void Setup();
};

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY
    {
        PRIORITY_DEFAULT = 0,
        PRIORITY_LOW = 1,
        PRIORITY_HIGH = 2
    };

    virtual void UpdateTarget();
    virtual void UpdateAim();                                   // +0x068

    CombatController* pCombatController;                        // +0x10
    NiPoint3 AimLocation;                                       // +0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // +0x24
    PRIORITY ePriority;                                         // +0x28
    PRIORITY eCurrentPriority;                                  // +0x2c
    unsigned int uiOwnerID;                                     // +0x30
    CombatFlagsT<int> Flags;                                    // +0x34
    AITimer UpdateTimer;                                        // +0x38
};

// src: PC_PDB_2019 CombatTrackTargetAimController  (game/ai/combat/combataimcontroller.h)
class CombatTrackTargetAimController : public CombatAimController
{
public:
    // src: PC_PDB_2019 0x140ff0e40
    CombatTrackTargetAimController(CombatController* apCombatController,
                                   CombatAimController::PRIORITY aePriority,
                                   float afMaxDistance, bool abTrackLastSeen);

    float fMaxDistance;                                         // +0x40
    bool bTrackLastSeen;                                        // +0x44
};

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    std::aligned_storage<0x1b0, 8>::type InventoryData;         // +0x000
    float fMaxRange;                                            // +0x1b0
    float fOptimalMinRange;                                     // +0x1b4
    float fOptimalMaxRange;                                     // +0x1b8
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    // src: PC_PDB_2019 0x1408a0420
    bool CheckAim(const NiPoint3& arLocation) const;

    std::aligned_storage<0x50, 8>::type ControllerData;         // +0x000
    CombatInventory* pCombatInventory;                          // +0x050
    std::aligned_storage<0x10, 8>::type BlackboardData;         // +0x058
    ActorHandle hAttacker;                                      // +0x068
    ActorHandle hTarget;                                        // +0x06c
    std::aligned_storage<0x108, 8>::type TargetData;            // +0x070
    NiPointer<Actor> spCachedAttacker;                          // +0x178
    NiPointer<Actor> spCachedTarget;                            // +0x180
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);                              // 0x1410c7fd0
    void Ascend();                                              // 0x1410c7be0

    std::aligned_storage<0x158, 8>::type ThreadData;            // +0x000
    CombatBehaviorController* pController;                      // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;         // +0x000
    CombatController* pCombatController;                        // +0x068
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer the step hands on.
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 TESWorldSpace  (shared/tesforms/world/tesworldspace.h)
class TESWorldSpace
{
public:
    // src: PC_PDB_2019 0x1404976f0
    void FindQualifyingFlightMaxHeightLocationsFromPoint(
        const NiPoint3& arPoint, float afRadius, float afMinDistance, float afMaxDistance,
        float afMaxHeight, BSScrapArray<NiPoint3>& arLocations) const;
};

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b2710
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime,
                                             NiPoint3& arLocation);
};

class CombatPathUtilities
{
public:
    // src: PC_PDB_2019 0x1411f88b0
    static CombatPath* CreateHoverPath(Actor* apActor,
                                       const BSScrapArray<BSPathingGoal>& arDestinations,
                                       CombatFlagsT<__int64> aParameters);
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker() { return GetCombatController()->spCachedAttacker.m_pObject; }
    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }
    static Actor* GetCachedTarget() { return GetCombatController()->spCachedTarget.m_pObject; }

    __forceinline static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hContext);
        Actor* pAttacker = kRef.pActor;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            pAttacker = arAttacker.spActor.m_pObject;
            arAttacker.pActor = pAttacker;
        }
        else
        {
            arAttacker.pActor = pAttacker;
        }
        return pAttacker;
    }

    __forceinline static Actor* GetTarget(CombatActorPtr& arTarget)
    {
        arTarget.spActor.m_pObject = 0;
        const ActorHandle hContext = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hContext);
        Actor* pTarget = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            pTarget = arTarget.spActor.m_pObject;
            arTarget.pActor = pTarget;
        }
        else
        {
            arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatBehavior : public CombatBehaviorAccessors
{
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

// src: PC_PDB_2019 CombatBehaviorTrackedFlightAction<T>  (game/ai/combat/combatbehaviorflight.h)
template <class TAction>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction
{
public:
    static unsigned int uiActiveCount;
};

// The flight guard every flight behaviour reads before it builds a path, the anticipation time of
// the target's location, the hover distance pad, the two hover height bounds and the number of
// hover spots a single step may try.
extern unsigned int CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;
extern const float fCombatAnticipateTime_uValue_str;
extern const float fCombatHoverOptimalRangeBufferDistance_uValue_str;
extern const float fCombatHoverHeightMin_uValue_str;
extern const float fCombatHoverHeightMax_uValue_str;
extern unsigned int iCombatHoverLocationCheckCount_uValue_str;

// src: PC_PDB_2019 CombatBehaviorHover  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorHover : public CombatBehaviorTrackedFlightAction<CombatBehaviorHover>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                   // +0x00
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x08
    AITimer HoverTimer;                                             // +0x10
    AITimer StrafeTimer;                                            // +0x18
};

// src: PC_PDB_2019 0x14114f0c0
void CombatBehaviorHover::Enter()
{
    CombatActorPtr spattacker;
    Actor* const attacker = CombatBehaviorAccessors::GetAttacker(spattacker);
    CombatActorPtr sptarget;
    Actor* const target = CombatBehaviorAccessors::GetTarget(sptarget);

    TESWorldSpace* const pWorldSpace = attacker->GetWorldspace();
    BSScrapArray<BSPathingGoal> destinationArray;

    if (pWorldSpace != 0 && CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount <= 1)
    {
        CombatController* const pCombatController = CombatBehaviorAccessors::GetCombatController();
        const CombatInventory* const pInventory = pCombatController->pCombatInventory;
        const float fMinDistance = pInventory->fOptimalMinRange - fCombatHoverOptimalRangeBufferDistance_uValue_str;
        const float fMaxDistance = fCombatHoverOptimalRangeBufferDistance_uValue_str + pInventory->fOptimalMaxRange;

        NiPoint3 targetLocation;
        CombatUtilities::CalculateAnticipatedLocation(target, fCombatAnticipateTime_uValue_str, targetLocation);

        BSScrapArray<NiPoint3> hoverLocationArray;
        const float fMaxHeight = fCombatHoverHeightMax_uValue_str + targetLocation.z;
        pWorldSpace->FindQualifyingFlightMaxHeightLocationsFromPoint(
            targetLocation, attacker->GetFlightRadius(), fMinDistance, fMaxDistance, fMaxHeight,
            hoverLocationArray);

        hoverLocationArray.Shuffle();

        for (unsigned int i = 0; i < hoverLocationArray.QSize() && i < iCombatHoverLocationCheckCount_uValue_str; ++i)
        {
            NiPoint3 hoverLocation = hoverLocationArray.QItems()[i];
            const float fRandomHeight = BSRandom::Float(fCombatHoverHeightMin_uValue_str + targetLocation.z,
                                                        fCombatHoverHeightMax_uValue_str + targetLocation.z);
            if (hoverLocation.z <= fRandomHeight)
                hoverLocation.z = fRandomHeight;

            if (pCombatController->CheckAim(hoverLocation))
            {
                BSPathingGoal goal;
                goal.SetLocation(
                    Pathing::GetSingleton()->MakePathingLocation(hoverLocation,
                                                                 target->pParentCell));
                goal.fGoalRadius = real_41200000;
                const NiPoint3 hoverVector(targetLocation.x - hoverLocation.x,
                                           targetLocation.y - hoverLocation.y,
                                           targetLocation.z - hoverLocation.z);
                goal.SetFaceTarget(BSPathingFaceTarget(
                    BSPathingFaceTarget::FACE_TARGET_TYPE_ANGLE, NiPoint3_INFINITY_POINT3,
                    hoverVector.GetUnclampedZAngleFromVector(), 0.0f, 0.0f));
                destinationArray.Add(goal);
            }
        }
    }

    if (destinationArray.QSize() != 0)
    {
        spPath = CombatPathUtilities::CreateHoverPath(attacker, destinationArray, 5);
        spPath->Start();

        void* const pStorage = MemoryManager::GetSingleton().Allocate(
            sizeof(CombatTrackTargetAimController), 0, false);

        CombatTrackTargetAimController* pAimController;
        if (pStorage != 0)
        {
            CombatController* const pAimCombatController =
                CombatBehaviorAccessors::GetCombatController();
            pAimController = new (pStorage) CombatTrackTargetAimController(
                pAimCombatController, CombatAimController::PRIORITY_HIGH, real_7f7fffff, true);
        }
        else
        {
            pAimController = 0;
        }

        spAimController = pAimController;

        CombatTrackTargetAimController* const pAim = spAimController.m_pObject;
        if (pAim->UpdateTimer.IsTimeElapsed() && pAim->Flags.IsBitClear(1))
            pAim->UpdateAim();
    }
    else
    {
        CombatBehaviorAccessors::Fail();
    }
}
}   // namespace ns_CombatBehaviorHover_Enter
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14114f7a0  game/ai/combat/CombatBehaviorFlight.cpp:315
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorHover_Update {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct CombatPathFlag {
    __int64 iFlags;
    CombatPathFlag(__int64 f) : iFlags(f) {}
};
template <class T> class CombatFlagsT {
  public:
    T flags;
    template <class F> CombatFlagsT(const F &f) : flags(f.iFlags) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor *>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern float AITimer_fTimer;
static inline void StartTimer(AITimer &timer, float duration) {
    timer.fStartTime = AITimer_fTimer;
    timer.fTargetTime = duration;
}
static inline float Elapsed(const AITimer &timer) { return AITimer_fTimer - timer.fStartTime; }
static inline float Elapsed(const AITimeStamp &stamp) { return AITimer_fTimer - stamp.fTimeStamp; }
class CombatController {
  public:
    char behaviorState[0x48];
    struct State {
        char targetState[0x48];
        AITimeStamp fTargetLastSeenTimeStamp;
        AITimeStamp LastSeen() const { return fTargetLastSeenTimeStamp; }
    };
    State *pCombatState;
    struct Style {
        char combatParameters[0x1b4];
        float minHoverRange, maxHoverRange;
    };
    Style *pCombatStyle;
    char steering[0x10];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};

class CombatBehaviorController {
  public:
    char state[0x68];
    CombatController *pCombatController;
};
class CombatBehaviorThread {
  public:
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// Each lookup reads a separate copy of the controller handle.
struct ActorHandleCopy : ActorHandle {
    ActorHandleCopy(const ActorHandle &h) { iBits = h.iBits; }
    ActorHandleCopy(const ActorHandleCopy &h) { iBits = h.iBits; }
};
struct ActorSource {
    Actor *direct;
    ActorHandleCopy handle;
    ActorSource(Actor *a, const ActorHandle &h) : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
            actor = held;
        } else
            actor = source.direct;
    }
};

extern NiPoint3 NiPoint3_ZERO;
extern float fCombatAnticipateTime_uValue_str, fCombatHoverOptimalRangeBufferDistance_uValue_str, fCombatHoverHeightMax_uValue_str, fCombatHoverHeightMin_uValue_str;
extern unsigned iCombatHoverLocationCheckCount_uValue_str;
class TESWorldSpace;
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *);
extern float Actor_GetFlightRadius(const Actor *);
extern void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
extern float BSRandom_Float(float, float);
extern bool CombatController_CheckAim(const CombatController *, const NiPoint3 &);

extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
// The temporary location releases its cell immediately after assignment.
extern void BSPathingLocation_dtor(BSPathingLocation *);
class Pathing;
// The member returns the caller's location buffer, which goes straight to assignment.
extern BSPathingLocation &Pathing_MakePathingLocation_Actor(Pathing *, BSPathingLocation *, const Actor *);
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    ~BSScrapArray() {
        T *p = static_cast<T *>(data);
        if (p) {
            unsigned n = size;
            for (unsigned i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
// The last argument receives the flight positions that the shuffle consumes.
extern void TESWorldSpace_FindQualifyingFlightMaxHeightLocationsFromPoint(const TESWorldSpace *, const NiPoint3 &, float, float, float, float,
                          BSScrapArray<NiPoint3> &);
class CombatPath : public NiRefObject {
  public:
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer *) const;
    virtual void LoadGame(class BGSLoadGameBuffer *);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    unsigned hActor, eState;
    bool Failed() const { return eState == 6; }
    bool Active() const { return eState >= 1 && eState <= 4; }
};

class PathingRequest {
  public:
    virtual ~PathingRequest();
    void *pathingData;
    BSPathingLocation start;
    char requestState[0x140 - 0x40];
    void SetStart(const BSPathingLocation &loc) {
        unsigned char saved = start.uiClientData;
        BSPathingLocation_operator_assign(&start, loc);
        start.uiClientData = saved;
    }
};
class TESIdleForm;
class PathingRequestFly : public PathingRequest {
    unsigned hRef;
    const TESIdleForm* pIdle;
    float fIdleTargetSpeed, fHeightOffsetMin, fHeightOffsetMax;
    bool bUseHeightOffset;

  public:
    PathingRequestFly();
};
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *);
extern float CombatAIFormulas_CalcHoverTime(Actor *);
extern float CombatAIFormulas_CalcHoverStrafeTime(Actor *);
extern bool Actor_RequestStopHover(Actor *);
// The shuffle call receives the address of the local point array.
extern void Shuffle_NiPoint3_BSScrapArrayAllocator(BSScrapArray<NiPoint3> *);
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(const TESObjectREFR *, const NiPoint3 &);
extern bool PathBuilderFlight_ValidateVector(const PathingRequestFly &, const NiPoint3 &, const NiPoint3 &, float);
extern CombatPath *CombatPathUtilities_CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
// The path factory result goes straight to this folded pointer assignment.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *, CombatPath *);
extern float fCombatHoverLOSLostTimeLimit_uValue_str, fCombatHoverStrafeMinHoverTime_uValue_str, fCombatHoverStrafeDistanceMin_uValue_str;
static inline bool Started(const AITimer &t) { return t.fTargetTime > -FLT_MAX; }
static inline bool Expired(const AITimer &t) { return Elapsed(t) >= t.fTargetTime; }

class CombatBehaviorHover {
  public:
    NiPointer<CombatPath> spPath;
    NiPointer<class CombatTrackTargetAimController> spAimController;
    AITimer HoverTimer, StrafeTimer;
    void Update();
};
// src: PC_PDB_2019 0x14114f7a0
void CombatBehaviorHover::Update() {
    CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandleCopy(controller->hAttacker)));
    Actor *attacker = spattacker.actor;
    if (spPath) {
        spPath->Update();
        if (spPath->Failed()) {
            CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
            CombatBehaviorThread_SetFailed(thread, true);
            CombatBehaviorThread_Ascend(thread);
        } else if (!spPath->Active()) {
            if (!Started(HoverTimer))
                StartTimer(HoverTimer, CombatAIFormulas_CalcHoverTime(attacker));
            StartTimer(StrafeTimer, CombatAIFormulas_CalcHoverStrafeTime(attacker));
            spPath = 0;
        }
        return;
    }
    if (!Started(HoverTimer)) {
        if (attacker->nFlyState != 3)
            CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        return;
    }
    if (Expired(HoverTimer)) {
        Actor_RequestStopHover(attacker);
        HoverTimer.fStartTime = -FLT_MAX;
        HoverTimer.fTargetTime = -FLT_MAX;
        return;
    }
    if (Elapsed(HoverTimer) >= fCombatHoverLOSLostTimeLimit_uValue_str &&
        Elapsed(CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->LastSeen()) >= fCombatHoverLOSLostTimeLimit_uValue_str) {
        HoverTimer.fTargetTime = -1.0f;
        return;
    }
    if (Elapsed(StrafeTimer) < StrafeTimer.fTargetTime)
        return;
    TESWorldSpace *world = TESObjectREFR_GetWorldSpace(attacker);
    if (world && HoverTimer.fTargetTime + HoverTimer.fStartTime - AITimer_fTimer > fCombatHoverStrafeMinHoverTime_uValue_str) {
        controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandleCopy(controller->hTarget)));
        NiPoint3 targetLocation = NiPoint3_ZERO;
        CombatUtilities_CalculateAnticipatedLocation(sptarget.actor, fCombatAnticipateTime_uValue_str, targetLocation);
        controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        float minimum = controller->pCombatStyle->minHoverRange - fCombatHoverOptimalRangeBufferDistance_uValue_str;
        float maximum = controller->pCombatStyle->maxHoverRange + fCombatHoverOptimalRangeBufferDistance_uValue_str;
        BSScrapArray<NiPoint3> strafeLocationArray;
        TESWorldSpace_FindQualifyingFlightMaxHeightLocationsFromPoint(world, targetLocation, Actor_GetFlightRadius(attacker), minimum, maximum,
                      targetLocation.z + fCombatHoverHeightMax_uValue_str, strafeLocationArray);
        Shuffle_NiPoint3_BSScrapArrayAllocator(&strafeLocationArray);
        // Both local vectors back aligned SIMD loads and stores.
        __declspec(align(16)) NiPoint3A target(targetLocation);
        __declspec(align(16)) NiPoint3A direction;
        _mm_store_ps(&direction.x, _mm_sub_ps(_mm_load_ps(&attacker->data.Location.x), _mm_load_ps(&target.x)));
        unsigned tested = 0;
        for (unsigned i = 0; i < strafeLocationArray.size && tested < iCombatHoverLocationCheckCount_uValue_str; ++i) {
            NiPoint3 strafeLocation = strafeLocationArray[i];
            float altitude = BSRandom_Float(targetLocation.z + fCombatHoverHeightMin_uValue_str, targetLocation.z + fCombatHoverHeightMax_uValue_str);
            if (strafeLocation.z <= altitude)
                strafeLocation.z = altitude;
            NiPoint3 delta = strafeLocation - targetLocation;
            float dot = direction.x * delta.x + direction.y * delta.y + direction.z * delta.z;
            if (dot < 0.0f)
                continue;
            const float minimumDistance = fCombatHoverStrafeDistanceMin_uValue_str;
            if (CombatUtilities_CalculateDistanceSquared_NiPoint3(attacker, strafeLocation) > minimumDistance * minimumDistance) {
                ++tested;
                PathingRequestFly request;
                BSPathingLocation start;
                request.SetStart(Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &start, attacker));
                BSPathingLocation_dtor(&start);
                if (PathBuilderFlight_ValidateVector(request, attacker->data.Location, strafeLocation, Actor_GetFlightRadius(attacker)) &&
                    CombatController_CheckAim(controller, strafeLocation)) {
                    NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities_CreateStraightPath(attacker, strafeLocation, -1.0f, CombatPathFlag(5)));
                    spPath->Start();
                    break;
                }
            }
        }
    }
    StartTimer(StrafeTimer, spPath ? -FLT_MAX : CombatAIFormulas_CalcHoverStrafeTime(spattacker.actor));
}
}   // namespace ns_CombatBehaviorHover_Update
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1411519f0  game/ai/combat/CombatBehaviorFlight.cpp:729
namespace ns_CombatBehaviorPerchAttack_Update {
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
template <class T, class Handle> static __forceinline bool ResolveHandle(const Handle &handle, NiPointer<T> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out);
}
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out);
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

class CombatController {
public:
    char behaviorState[0x48];
    CombatState *pCombatState;
    char steering[0x18];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
    char state[0x68];
    CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
    void SetFailed(bool);
    void Ascend();
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
class CombatPath : public NiRefObject {
public:
    virtual void PathOperation02();
    virtual void PathOperation03();
    virtual void PathOperation04();
    virtual void Update();
    unsigned hActor;
    int eState;
    bool failed() const { return eState == 6; }
    bool running() const { return eState >= 1 && eState <= 4; }
};

struct CombatDisableActionController : NiRefObject {};
struct CombatTimer : AITimer {
    bool active() const { return -FLT_MAX < fTargetTime; }
    bool elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float t) {
        fStartTime = AITimer_fTimer;
        fTargetTime = t;
    }
    void Reset() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
class CombatAIFormulas {
public:
    static float CalcPerchAttackTime(Actor *apActor);
};
class CombatBehaviorPerchAttack {
protected:
    bool CheckTargetAngle(TESObjectREFR *apPerch, Actor *apTarget) const;

public:
    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    CombatTimer WaitTimer, CheckTargetTimer;
    void Update();
};
// The direct actor calls use the actor as receiver. The shared class lacks these members.
extern bool Actor_HasRequestedFlight(Actor *self);       // HasRequestedFlight
extern bool Actor_EnterFurniture(Actor *self);       // EnterFurniture
extern bool Actor_IsMidAction(Actor *self);       // IsMidAction
extern bool Actor_CanFly(Actor const *self); // CanFly
extern void Actor_RequestFlight(Actor *self);       // RequestFlight
extern void Actor_ClearFurniture(Actor *self);       // ClearFurniture

// The shared process class omits this getter. The caller supplies the result buffer after the receiver.
extern const ReferenceHandle *AIProcess_GetCurrentFurniture(const AIProcess *, ReferenceHandle *);
// src: PC_PDB_2019 0x1411519f0
void CombatBehaviorPerchAttack::Update() {
    CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(ActorSource(state->spCachedAttacker, state->hAttacker));
    if (!WaitTimer.active()) {
        if (spPath.ptr) {
            spPath.ptr->Update();
            if (spPath.ptr->failed()) {
                CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
                thread->SetFailed(true);
                thread->Ascend();
            } else if (!spPath.ptr->running())
                spPath = 0;
        } else {
            unsigned flyState = spattacker.actor->nFlyState;
            if (flyState == 5) {
                if (!Actor_HasRequestedFlight(spattacker.actor)) {
                    Actor_EnterFurniture(spattacker.actor);
                    spDisableActionController = 0;
                    WaitTimer.Start(CombatAIFormulas::CalcPerchAttackTime(spattacker.actor));
                }
            } else if (flyState == 2)
                CombatBehaviorController_pCurrentThread->Ascend();
        }
    }
    if (CheckTargetTimer.active() && CheckTargetTimer.elapsed()) {
        if (spPath.ptr || WaitTimer.active()) {
            state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
            ActorRef sptarget(ActorSource(state->spCachedTarget, state->hTarget));
            ReferenceHandle handle;
            AIProcess *process = spattacker.actor->pCurrentProcess;
            const ReferenceHandle *occupied = AIProcess_GetCurrentFurniture(process, &handle);
            NiPointer<TESObjectREFR> spperch;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*occupied, spperch);
            if (spperch.ptr && !CheckTargetAngle(spperch.ptr, sptarget.actor)) {
                if (WaitTimer.active())
                    WaitTimer.fTargetTime = -1.0f;
                else
                    CombatBehaviorController_pCurrentThread->Ascend();
            }
        }
        CheckTargetTimer.Start(1.0f);
    }
    if (WaitTimer.active() && WaitTimer.elapsed() && !Actor_IsMidAction(spattacker.actor) &&
        Actor_CanFly(spattacker.actor)) {
        spPath = 0;
        Actor_RequestFlight(spattacker.actor);
        Actor_ClearFurniture(spattacker.actor);
        WaitTimer.Reset();
        CheckTargetTimer.Reset();
    }
}
}   // namespace ns_CombatBehaviorPerchAttack_Update
