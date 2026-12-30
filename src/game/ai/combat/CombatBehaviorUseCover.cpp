// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"
#include <type_traits>
#include "BSFixedString.h"
#include <new>
#include <atomic>
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/BehaviorThread.h"
#include "shared/ChildLink.h"
#include "shared/Collector.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatPathDestination.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathDestinationPoint.h"
#include "shared/CombatPathDestinationRef.h"
#include "shared/CombatPathPolicyPointer.h"
#include "shared/CombatPathRefCounted.h"
#include "shared/CombatPathRefOffset.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathRequestRotatePath.h"
#include "shared/CombatPathRequestStandard.h"
#include "shared/CombatPathRequestStraightPath.h"
#include "shared/CombatPathSmartPointer.h"
#include "shared/CombatPathT.h"
#include "shared/CombatPathingGoalPolicyAvoidThreat.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "shared/CombatPathingGoalPolicyFindFlankCover.h"
#include "shared/CombatPathingGoalPolicyFindValidLocation.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/EntryManager.h"
#include "shared/EventObjectHandle.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/FlagValue.h"
#include "shared/HandleOwner.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/Member18_Object.h"
#include "shared/ObjectRegistration.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/Point3.h"
#include "shared/PointerPair.h"
#include "shared/PopStackObject.h"
#include "shared/RefCounted.h"
#include "shared/Registrant.h"
#include "shared/ThreadStateOwner.h"
#include "shared/CombatObjectBase.h"
#include "Actor.h"
#include "shared/Form.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatTarget.h"
#include "shared/BSPathingRequest.h"
#include "shared/SmartPtr.h"
#include "shared/HandleManager.h"
#include "AITimeStamp.h"
#include "NiPointer.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathingGoalPolicySearch.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/IBSTCreator.h"
#include "fields/CombatBehaviorFindCover.h"
#include "shared/ActorStance.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatController.h"
#include "types/CombatBehaviorController.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/BGSEquipIndex.h"
#include "types/CombatActorHitEvent.h"
#include "types/CombatBehavior.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/AStarNode.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "types/CombatBehaviorAccessors.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "types/CombatConnectedCoverLocation.h"
#include "types/CombatPathingRequestBuilder.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "types/CombatBehaviorThread.h"

// @f4 0x1411b9b50  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorUseCover_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorUseCover_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_3763db3e_ctor

// @f4 0x1411b9b70  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool CombatBehaviorUseCover_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x1411b9bb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorUseCover_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorUseCover_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_3917b636_ctor

// @f4 0x1411b9bc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorUseCover_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorUseCover_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_3917b636_operator_call

// @f4 0x1411b9c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorUseCover_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorUseCover_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_4b841932_operator_call

// @f4 0x1411b9c60  game/ai/combat/CombatBehaviorUseCover.cpp:228
namespace ns_CombatBehaviorContextCover_ctor {
// Stand-in for the static blackboard base; its constructor is CombatStaticBlackboard_ctor_CombatBehaviorContextCover.
struct CombatStaticBlackboard_ctor_CombatBehaviorContextCover_
{
    CombatStaticBlackboard_ctor_CombatBehaviorContextCover_() throw();
};

struct AITimer
{
    AITimer() throw() : fStart(-3.402823466e+38f), fDuration(-3.402823466e+38f) {}
    float fStart;
    float fDuration;
};

struct AITimeStamp
{
    AITimeStamp() throw() : fTime(-3.402823466e+38f) {}
    float fTime;
};


// src: PC_PDB_2019 0x1411b9c60
struct CombatBehaviorContextCover : CombatStaticBlackboard_ctor_CombatBehaviorContextCover_
{
    CombatBehaviorContextCover() throw();

    SmartPtr spCoverLocation;                 // 0x00
    SmartPtr spSuppressiveFireBehavior;       // 0x08
    AITimer UpdateTimer;                      // 0x10
    AITimeStamp fEnteredCoverTimeStamp;       // 0x18
    AITimeStamp fAttackedFromCoverTimeStamp;  // 0x1c
    uint8_t ucAttackFromCoverFailedCount;               // 0x20
    bool bAttackLocationThreatened;                     // 0x21
    bool bAttackLocationInvalid;                        // 0x22
};

CombatBehaviorContextCover::CombatBehaviorContextCover() throw()
    : ucAttackFromCoverFailedCount(0), bAttackLocationThreatened(false), bAttackLocationInvalid(false)
{
}
}   // namespace ns_CombatBehaviorContextCover_ctor

// @f4 0x1411ba900  game/ai/combat/CombatBehaviorUseCover.cpp:376
namespace ns_CombatBehaviorContextCover_LeaveCoverLocation {
extern void CombatCoverLocation_UnreserveCoverLocation(void* object);
extern float real_ff7fffff;

class CombatCoverLocation
{
public:
    virtual void unk00();
    virtual void DeleteThis();

    int32_t m_uiRefCount;
};

struct CombatBehaviorContextCover
{
    CombatCoverLocation* spCoverLocation;
    uint64_t spSuppressiveFireBehavior;
    uint64_t UpdateTimer;
    uint32_t fEnteredCoverTimeStamp;
    void LeaveCoverLocation();
};

void CombatBehaviorContextCover::LeaveCoverLocation()
{
    CombatCoverLocation* object = spCoverLocation;
    if (object)
    {
        CombatCoverLocation_UnreserveCoverLocation(object);
        object = spCoverLocation;
        if (object)
        {
            spCoverLocation = 0;
            if (_InterlockedDecrement((long*)&object->m_uiRefCount) == 0)
                object->DeleteThis();
        }
    }
    float defaultValue = real_ff7fffff;
    uint32_t bits = *(uint32_t*)&defaultValue;
    fEnteredCoverTimeStamp = bits;
}
}   // namespace ns_CombatBehaviorContextCover_LeaveCoverLocation

// @f4 0x1411ba960  game/ai/combat/CombatBehaviorUseCover.cpp:390
namespace ns_CombatBehaviorContextCover_EnteredCoverLocation {
struct CombatCoverLocation
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatBehaviorContextCover
{
    CombatCoverLocation* spCoverLocation;
    uint8_t DeleteThis[0x10];
    uint32_t fEnteredCoverTimeStamp;
    uint32_t fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    void EnteredCoverLocation(CombatCoverLocation* source);
};

extern float real_ff7fffff;
extern float AITimer_fTimer;

void CombatBehaviorContextCover::EnteredCoverLocation(CombatCoverLocation* apCoverLocation)
{
    CombatCoverLocation* previous = spCoverLocation;
    if (previous != apCoverLocation)
    {
        if (apCoverLocation != NULL)
            _InterlockedIncrement(&apCoverLocation->m_uiRefCount);
        spCoverLocation = apCoverLocation;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->m_uiRefCount) == 0)
                previous->DeleteThis();
        }
    }
    float value = real_ff7fffff;
    fAttackedFromCoverTimeStamp = *(uint32_t*)&value;
    value = AITimer_fTimer;
    fEnteredCoverTimeStamp = *(uint32_t*)&value;
    ucAttackFromCoverFailedCount = 0;
}
}   // namespace ns_CombatBehaviorContextCover_EnteredCoverLocation

// @f4 0x1411ba9d0  game/ai/combat/CombatBehaviorUseCover.cpp:403
namespace ns_CombatBehaviorContextCover_ChangeCoverStance {
class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the handle value is moved through eax
    // instead of ecx.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (ACTOR_STANCE)
// src: reasoned name (the enumerators: only the values 2, 3 and 5 are used here)
enum ACTOR_STANCE
{
    ACTOR_STANCE_2 = 2,
    ACTOR_STANCE_3 = 3,
    ACTOR_STANCE_5 = 5
};


// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140db8e40
    ActorStance GetFullStance() const;
    // src: PC_PDB_2019 0x140db8e20
    void SetStance(ACTOR_STANCE aeStance);
    // src: PC_PDB_2019 0x140e04190
    bool EnterCover(ACTOR_STANCE aeStance, bool abMirrored, const NiPoint3& arOffset, float afTime);
};

// src: PC_PDB_2019 (NiPointer<T>)
// Q14: this stand-in has no destructor; the looked-up reference is dropped by hand at the end of the function.
// With a releasing destructor the proxy owns the release and the function comes out 8 bytes shorter.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t ResourceMap_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t ResourceMap_pTable;                     // 28
    uint64_t ThreadArray_pBuffer;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t CurrentThreadStack_pBuffer;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t pDefaultThread;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t ContextPtr_pThread;                    // 128
    uint64_t unk130;                    // 130
    uint64_t pCurrentNode;                    // 138
    uint64_t pPreviousNode;                    // 140
    uint64_t unk148;                    // 148
    uint32_t uiFlags;                   // 150  state flags
    uint32_t uiThreadID;                    // 154
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: reasoned name (the zero point)
extern const NiPoint3 NiPoint3_ZERO;


// src: PC_PDB_2019 (AITimeStamp; 4 bytes)
class AITimeStamp
{
public:
    // A new time stamp lies before every time (-FLT_MAX), as in the CombatBehaviorContextCover constructor.
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;                // 00
};

// src: PC_PDB_2019 (CombatCoverLocation)
// src: reasoned layout (the cover point at 80 and its height at b0, with the point and height used in the current
// stance at 8c and b4, as CombatCoverLocation::Initialize sets them)
class CombatCoverLocation
{
public:
    virtual ~CombatCoverLocation();

    // src: reasoned name (sets the point used in the current stance; a height above -FLT_MAX replaces the cover's
    // own height, as in CombatCoverLocation::Initialize)
    void SetStanceLocation(const NiPoint3& arLocation, float afHeight)
    {
        // Q14: the point is copied member by member; as one assignment the height store is placed between the
        // point stores.
        kStanceLocation.x = arLocation.x;
        kStanceLocation.y = arLocation.y;
        kStanceLocation.z = arLocation.z;
        fStanceHeight = afHeight > -FLT_MAX ? afHeight : fHeight;
    }

    uint32_t uiRefCount;                // 08
    uint32_t unkc;                      // 0c
    uint64_t CoverEdge_hEdge_pNavMeshInfo;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t CoverEdgeSegment_fOffsetArray;                     // 70
    uint64_t CoverEdgeSegment_fLOSOffsetArray;                     // 78
    NiPoint3 kLocation;                 // 80
    NiPoint3 kStanceLocation;           // 8c
    uint32_t ThreatLocation_x;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    float fHeight;                      // b0
    float fStanceHeight;                // b4
};

// src: PC_PDB_2019 (CombatBehaviorContextCover; 0x28 bytes)
class CombatBehaviorContextCover
{
public:
    // src: PC_PDB_2019 0x1411bbdc0
    void StopAttackFromCover();
    void ChangeCoverStance(ACTOR_STANCE aeNewStance, bool abDirection);

    NiPointer<CombatCoverLocation> spCoverLocation;                 // 00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 08
    AITimer UpdateTimer;                                               // 10
    AITimeStamp fEnteredCoverTimeStamp;                                // 18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // 1c
    uint8_t ucAttackFromCoverFailedCount;                              // 20
    bool bAttackLocationThreatened;                                    // 21
    bool bAttackLocationInvalid;                                       // 22
};

// src: PC_PDB_2019 0x1411ba9d0
void CombatBehaviorContextCover::ChangeCoverStance(ACTOR_STANCE aeNewStance, bool abDirection)
{
    // Look up the attacker of the combat controller this behavior runs for.
    CombatHandlePtrProxy<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    // Q14: the reference the lookup added is kept in a plain pointer and dropped by hand at the end; held by an
    // owning holder with a destructor, the saved registers of the actor, the holder and the new stance rotate.
    Actor* pLookedUp = spattacker.spObject.m_pObject;
    // Q14: the calls go through a local copy of the attacker; through the proxy the pointer is read again from the
    // proxy after every call.
    Actor* pAttacker = spattacker.GetPointer();
    ActorStance stance = pAttacker->GetFullStance();
    // Only the stance changes when neither stance is stance 5 and the side stays the same; otherwise the actor
    // enters the cover again in the new stance.
    if (stance.ucStance != ACTOR_STANCE_5 && aeNewStance != ACTOR_STANCE_5 && abDirection == stance.bMirrored)
        pAttacker->SetStance(aeNewStance);
    else
        pAttacker->EnterCover(aeNewStance, abDirection, NiPoint3_ZERO, -FLT_MAX);
    StopAttackFromCover();
    if (stance.ucStance != aeNewStance) {
        // A new stance starts the attack from cover over.
        bAttackLocationThreatened = false;
        fAttackedFromCoverTimeStamp = AITimeStamp();
        // Stances 2 and 3 use the cover point itself and the cover's own height.
        if (aeNewStance == ACTOR_STANCE_2 || aeNewStance == ACTOR_STANCE_3) {
            CombatCoverLocation* pCoverLocation = spCoverLocation;
            // Q14: the height goes through the select of SetStanceLocation; copied straight from fHeight it is
            // moved through an integer register and the function is 4 bytes shorter.
            pCoverLocation->SetStanceLocation(pCoverLocation->kLocation, -FLT_MAX);
        }
    }
    // Drop the reference the lookup added.
    if (pLookedUp)
        pLookedUp->DecRefCount();
}
}   // namespace ns_CombatBehaviorContextCover_ChangeCoverStance

// @f4 0x1411bab60  game/ai/combat/CombatBehaviorUseCover.cpp:430
namespace ns_CombatBehaviorContextCover_CalcChangeStanceChance {
struct CombatCoverLocation;            // src: PDB 1.10.155
struct CombatSuppressiveFireBehavior;  // src: PDB 1.10.155

template <typename T>
struct NiPointer  // src: PDB 1.10.155
{
  T* m_pObject;
};


struct AITimeStamp  // src: PDB 1.10.155
{
  float fTimeStamp;
};

// src: PDB 1.10.155
struct CombatBehaviorContextCover
{
  NiPointer<CombatCoverLocation> spCoverLocation;                     // 0x00
  NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 0x08
  AITimer UpdateTimer;                                                // 0x10
  AITimeStamp fEnteredCoverTimeStamp;                                 // 0x18
  AITimeStamp fAttackedFromCoverTimeStamp;                            // 0x1c
  unsigned char ucAttackFromCoverFailedCount;                         // 0x20
  bool bAttackLocationThreatened;                                     // 0x21
  bool bAttackLocationInvalid;                                        // 0x22

  float CalcChangeStanceChance();  // src: PDB 1.10.155
};

extern "C" float CombatAIFormulas_CalcCoverChangeStanceChance();  // CombatAIFormulas::CalcCoverChangeStanceChance  // src: PDB 1.10.155
extern "C" float CombatAIFormulas_Approach(float afValue, float afDesiredValue, float afPercent);  // CombatAIFormulas::Approach  // src: PDB 1.10.155

extern "C" const float real_3f800000;
extern "C" float fCombatCoverChangeStanceThreatenedInvalidBonus_uValue_str;

// CombatBehaviorContextCover::CalcChangeStanceChance  // src: PDB 1.10.155
float CombatBehaviorContextCover::CalcChangeStanceChance()
{
  float chance = 0.0f;
  if (spCoverLocation.m_pObject != nullptr && ucAttackFromCoverFailedCount <= 0)
  {
    chance = CombatAIFormulas_CalcCoverChangeStanceChance();
    if (chance > 0.0f && (bAttackLocationThreatened || bAttackLocationInvalid))
      chance = CombatAIFormulas_Approach(chance, real_3f800000, fCombatCoverChangeStanceThreatenedInvalidBonus_uValue_str);
  }
  return chance;
}
}   // namespace ns_CombatBehaviorContextCover_CalcChangeStanceChance

// @f4 0x1411bb150  game/ai/combat/CombatBehaviorUseCover.cpp:542
namespace ns_CombatBehaviorContextCover_CalcChangeCoverChance {
float Lerp(float a, float b, float t);
extern float fCombatCoverChangeCoverInvalidAttackFailedBonus_uValue_str;

class CombatAIFormulas
{
public:
    static float CalcCoverChangeCoverChance();
};

class CombatCoverLocation;
class CombatBehaviorContextCover
{
public:
    float CalcChangeCoverChance() const;

    CombatCoverLocation* pCoverLocation;
    char pad8[0x20 - 8];
    uint8_t uiCoverAttempts;
    uint8_t pad21;
    bool bCoverExposed;
};

// src: PC_PDB_2019 0x1411bb150
float CombatBehaviorContextCover::CalcChangeCoverChance() const
{
    float fResult = 0.0f;
    if (pCoverLocation)
    {
        float fChance = CombatAIFormulas::CalcCoverChangeCoverChance();
        if (fChance > fResult && (bCoverExposed || uiCoverAttempts > 0))
            fResult = Lerp(fChance, 1.0f, fCombatCoverChangeCoverInvalidAttackFailedBonus_uValue_str);
        else
            fResult = fChance;
    }
    return fResult;
}
}   // namespace ns_CombatBehaviorContextCover_CalcChangeCoverChance

// @f4 0x1411bb8b0  game/ai/combat/CombatBehaviorUseCover.cpp:663
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextCover_UpdateCoverLocationData {
#define NIPOINT3_SPECIAL_MEMBERS
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};

class ActorStance {
public:
    unsigned char stance, weapon, direction;
    enum Stance { Standing, Cover = 4 }; Stance GetStance() const { return static_cast<Stance>(stance); } static bool IsCover(int value) { return value >= Cover; }
};
struct EmptyPredicate {};
struct HasItemClosure {
  EmptyPredicate *pPredicate;
};
struct ForEachEquippedShim {
  HasItemClosure *pFunctor;
};
class AIProcess {
public:
  int ForEachEquippedItem(unsigned char, ForEachEquippedShim &);
  __forceinline int ForEachEquippedItem(unsigned char type, HasItemClosure functor) {
    ForEachEquippedShim shim = {&functor};
    return ForEachEquippedItem(type, shim);
  }
};

enum ACTOR_STANCE_LOCATION { STANCE_LOCATION_AIM };
class Actor {
public:
  char objectData[0x20];
  NiRefObject handle;
  char referenceData[0xa0];
  NiPoint3 position;
  char actorState[0x224];
  AIProcess *pCurrentProcess;
  ActorStance GetFullStance() const;
  NiPoint3 &GetActorRotation(NiPoint3 &) const;
  bool GetStanceLocation(ACTOR_STANCE_LOCATION, const ActorStance &, const NiPoint3 &, const NiPoint3 &, NiPoint3 &) const;
  bool IsPointInAimCone(const NiPoint3 &, float) const;
};


struct CombatState {
  char targetState[0x22];
  bool bTargetKnown;
};
struct CombatController {
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &, Actor *&);

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef() : held(0) {}
  ActorRef(const ActorSource &source, Actor *&value, Actor *&result) {
    value = 0;
    held = 0;
    Resolve(source, value, result);
  }
  void Set(const ActorSource &source, Actor *&value, Actor *&result) {
    value = 0;
    Resolve(source, value, result);
  }
  void Resolve(const ActorSource &source, Actor *&value, Actor *&result) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      value = held;
      result = value;
      actor = value;
    } else {
      result = source.direct;
      actor = source.direct;
    }
  }
};

class CombatCoverEdge {
public:
  char edgeData[88];
};
struct CombatCoverLocation {
  char referenceState[16];
  CombatCoverEdge CoverEdge;
  char CoverEdgeSegment[24];
  NiPoint3 CoverLocation, AttackLocation;
};
extern NiPoint3 NiPoint3_ZERO;
extern float DEG_1_CombatBehaviorUseCover;
extern const float fCombatCoverAttackLocationInvalidAngleOffset_uValue_str, fCombatCoverAttackLocationThreatenedAimAngle_uValue_str;
class CombatCoverUtilities {
public:
  static bool CheckCoverAngle(const CombatCoverEdge &, const NiPoint3 &, const NiPoint3 &, bool, unsigned, float);
};
class CombatSuppressiveFireBehavior;
class CombatBehaviorContextCover {
public:
  CombatCoverLocation *spCoverLocation;
  CombatSuppressiveFireBehavior* spSuppressiveFireBehavior;
  float UpdateTimer[2], fEnteredCoverTimeStamp, fAttackedFromCoverTimeStamp;
  unsigned char ucAttackFromCoverFailedCount;
  bool bAttackLocationThreatened, bAttackLocationInvalid;
  bool UpdateCoverLocationData();
};

// src: PC_PDB_2019 0x1411bb8b0
bool CombatBehaviorContextCover::UpdateCoverLocationData() {
  bAttackLocationThreatened = bAttackLocationInvalid = false;
  if (spCoverLocation) {
    CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    Actor *heldAttacker;
    Actor *attacker;
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)), heldAttacker, attacker);
    // Q14: sptarget is default-constructed before the controller is read again (the held = 0 store
    // comes first in the game); heldX/X are the register copies that the releases below use.
    ActorRef sptarget;
    controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    Actor *heldTarget;
    Actor *target;
    sptarget.Set(ActorSource(controller->spCachedTarget, ActorHandle(controller->hTarget)), heldTarget, target);
    ActorStance stance = attacker->GetFullStance();
    if (!CombatCoverUtilities::CheckCoverAngle(spCoverLocation->CoverEdge, spCoverLocation->AttackLocation, target->position, stance.GetStance() >= ActorStance::Cover, stance.direction == 0, DEG_1_CombatBehaviorUseCover * fCombatCoverAttackLocationInvalidAngleOffset_uValue_str))
        bAttackLocationInvalid = true;
    EmptyPredicate predicate = {};
    HasItemClosure closure = {&predicate};
    if (!target->pCurrentProcess->ForEachEquippedItem(43, closure)) {
        ActorStance attackStance = {stance.stance, 1, stance.direction};
        NiPoint3 attackLocation(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
        NiPoint3 actorRotation(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
        if (!attacker->GetStanceLocation(STANCE_LOCATION_AIM, attackStance, attacker->position, attacker->GetActorRotation(actorRotation), attackLocation)) {
            attackLocation.x = spCoverLocation->AttackLocation.x;
            attackLocation.y = spCoverLocation->AttackLocation.y;
            attackLocation.z = spCoverLocation->AttackLocation.z;
        }
        if (target->IsPointInAimCone(attackLocation, DEG_1_CombatBehaviorUseCover * fCombatCoverAttackLocationThreatenedAimAngle_uValue_str))
            bAttackLocationThreatened = true;
    }
    if (heldTarget) {
        heldTarget->handle.release();
        heldAttacker = spattacker.held;
    }
    if (heldAttacker)
        heldAttacker->handle.release();
  }
  return true;
}
}   // namespace ns_CombatBehaviorContextCover_UpdateCoverLocationData
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1411bbbb0  game/ai/combat/CombatBehaviorUseCover.cpp:699
namespace ns_CombatBehaviorContextCover_CheckAtCoverLocation {
// Same code as 0x14042bb70 (matched). Original name unknown.

bool CombatBehaviorContextCover_CheckAtCoverLocation(void *const *block)
{
    return block[0] != 0;
}
}   // namespace ns_CombatBehaviorContextCover_CheckAtCoverLocation

// @f4 0x1411bbbc0  game/ai/combat/CombatBehaviorUseCover.cpp:706
namespace ns_CombatBehaviorContextCover_CheckShouldFail {
struct CombatState
{
    uint64_t unk00, unk08, unk10, unk18;
    uint8_t bTargetDetected;
    bool bTargetLost;                     // 0x21
};
class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    CombatState* coverState;       // 0x48
};
struct CombatBehaviorController
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t pDefaultThread;
    CombatController* pCombatController;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorController* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;      // the combat behavior thread that runs now

class CombatBehaviorContextCover
{
public:
    bool CheckShouldFail() const;

    uint64_t unk00, unk08, unk10, unk18;
    uint8_t coverPhase;                 // 0x20
};

// Condition of the "Check Should Fail" node of the cover behavior.
bool CombatBehaviorContextCover::CheckShouldFail() const
{
    return coverPhase > 1 || (coverPhase != 0 && CombatBehaviorController_pCurrentThread->behavior->pCombatController->coverState->bTargetLost);
}
}   // namespace ns_CombatBehaviorContextCover_CheckShouldFail

// @f4 0x1411bbc10  game/ai/combat/CombatBehaviorUseCover.cpp:715
namespace ns_CombatBehaviorContextCover_StartAttackFromCover {
class Actor;

template <uint32_t IDBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<Actor> ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;


enum ACTOR_STANCE { ACTOR_STANCE_2 = 2, ACTOR_STANCE_3 = 3 };

class Actor {
public:
    void SetStance(ACTOR_STANCE aeStance);
    uint32_t GetStance() const { return uiFlags134 & 0x3800; }

    uint64_t pad00[4];
    BSHandleRefObject kRefObject;   // 0x20
    uint8_t pad30[0x104];
    uint32_t uiFlags134;            // 0x134
};

template <class T>
class NiPointer {
public:
    NiPointer() {}

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arOut);
};
namespace CombatCoverActorUtilities { bool StartAttackFromCover(Actor* apActor); }

struct CachedActorRef {
    Actor* pCached;
    ActorHandle hActor;

    CachedActorRef(Actor* apCached, const ActorHandle& arHandle)
        : pCached(apCached), hActor(arHandle) {}
};

struct ScopedActorPtr {
    NiPointer<Actor> spActor;
    Actor* pActor;

    ScopedActorPtr(const CachedActorRef& arRef) {
        spActor.m_pObject = 0;
        Actor* pRes = arRef.pCached;
        if (arRef.hActor.uiHandle != 0) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arRef.hActor, spActor);
            pRes = spActor.m_pObject;
        }
        pActor = pRes;
    }

    Actor* const& GetPtr() const { return pActor; }
    Actor* operator->() const { return GetPtr(); }
};

struct CombatTargetLocation {
    uint8_t pad00[0x20];
    float fZ;   // 0x20
};

class CombatController {
public:
    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CachedActorRef GetAttacker() const {
        ActorHandle hLocal = GetAttackerHandle();
        Actor* pCached = pCachedAttacker;
        return CachedActorRef(pCached, pCached ? BSUntypedPointerHandle_21_5_hNull : hLocal);
    }

    uint64_t pad00[13];
    ActorHandle hAttacker;              // 0x68
    uint32_t pad6C;
    uint64_t pad70[8];
    CombatTargetLocation* pTargetLocation;  // 0xb0
    uint64_t padB8[24];
    Actor* pCachedAttacker;             // 0x178
};

class CombatBehaviorController {
public:
    uint64_t pad00[13];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread {
public:
    CombatController* GetCombatController() const { return pController->pCombatController; }

    uint64_t pad00[43];
    CombatBehaviorController* pController;  // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatCoverEdge {
    uint8_t GetCoverHeight(float afOffset) const;
    uint8_t pad00[0x44];
    float fEdgeZ;   // 0x44
};

class CombatCoverLocation {
public:
    float GetCoverWorldHeight() const;
    uint8_t pad00[0x10];
    CombatCoverEdge kEdge;      // 0x10
    uint8_t pad58[0x30];
    float fZ;                   // 0x88
    uint8_t pad8C[0x1c];
    uint32_t eType;             // 0xa8
    uint32_t padAC;
    float fOffset;              // 0xb0
};

class CombatSuppressiveFireBehavior {
public:
    void StartedSuppression();
};

template <class T>
class NiPointerPlain {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};


class CombatBehaviorContextCover {
public:
    bool StartAttackFromCover();

    NiPointerPlain<CombatCoverLocation> spCoverLocation;
    NiPointerPlain<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

// src: PC_PDB_2019 0x1411bbc10
bool CombatBehaviorContextCover::StartAttackFromCover()
{
    ScopedActorPtr spattacker(CombatBehaviorController_pCurrentThread->GetCombatController()->GetAttacker());
    Actor* pAttacker = spattacker.pActor;
    Actor* pOwned = spattacker.spActor.m_pObject;
    CombatTargetLocation* pTarget = CombatBehaviorController_pCurrentThread->GetCombatController()->pTargetLocation;

    if (pAttacker->GetStance() == 0x1000 && pTarget) {
        CombatCoverLocation* pLoc = spCoverLocation;
        float fBase = pLoc->kEdge.fEdgeZ * 0.0f + pLoc->fZ;
        uint8_t ucHeight = pLoc->kEdge.GetCoverHeight(pLoc->fOffset);
        if (ucHeight + fBase > pTarget->fZ) {
            pAttacker->SetStance(ACTOR_STANCE_3);
            goto start;
        }
    }
    if (pAttacker->GetStance() == 0x1800 && spCoverLocation->eType == 2 && pTarget &&
        !(spCoverLocation->GetCoverWorldHeight() >= pTarget->fZ)) {
        pAttacker->SetStance(ACTOR_STANCE_2);
    }
start:
    bool bStarted = CombatCoverActorUtilities::StartAttackFromCover(pAttacker);
    if (bStarted && spSuppressiveFireBehavior) {
        spSuppressiveFireBehavior->StartedSuppression();
    }
    if (pOwned) {
        pOwned->kRefObject.DecRefCount();
    }
    return bStarted;
}
}   // namespace ns_CombatBehaviorContextCover_StartAttackFromCover

// @f4 0x1411bbdc0  game/ai/combat/CombatBehaviorUseCover.cpp:736
namespace ns_CombatBehaviorContextCover_StopAttackFromCover {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorController
{
    char cData[0x68];
    CombatController* pCombatController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorController* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatCoverActorUtilities::StopAttackFromCover)
namespace CombatCoverActorUtilities
{
    void StopAttackFromCover(Actor* apActor) throw();
}

// src: PC_PDB_2019 (CombatBehaviorContextCover)
class CombatBehaviorContextCover
{
public:
    void StopAttackFromCover();
};

// Ends the attacker's attack from cover.
// src: PC_PDB_2019 0x1411bbdc0
void CombatBehaviorContextCover::StopAttackFromCover()
{
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pCombatController->GetAttacker());
    if (spattacker)
        CombatCoverActorUtilities::StopAttackFromCover(spattacker);
}
}   // namespace ns_CombatBehaviorContextCover_StopAttackFromCover

// @f4 0x1411bbe90  game/ai/combat/CombatBehaviorUseCover.cpp:746
namespace ns_CombatBehaviorContextCover_SetAttackFromCoverResult {
extern "C" float AITimer_fTimer; // Current AI time.

class AITimeStamp {
public:
    explicit AITimeStamp(float value) : time(value) {}

private:
    float time;
};


template <class T> class NiPointer {
public:
    T* get() const { return object; }
    T* operator->() const { return object; }

    void Reset()
    {
        if (T* previous = object) {
            object = 0;
            previous->DecRefCount();
        }
    }

private:
    T* object;
};

class CombatCoverEdgeSegment {
public:
    bool AllowsAttackOverCover() const { return (static_cast<uint32_t>(flags) >> 2 & 1) != 0; }

private:
    uint32_t type;
    uint16_t coverRange;
    int16_t flags;
    char remainingSegmentData[0x20 - 8];
};

class CombatCoverLocation : public NiRefObject {
public:
    bool AllowsAttackFromCover() const { return (flags >> 10 & 1) != 0; }
    bool AllowsAttackOverCover() const { return segment.AllowsAttackOverCover(); }

private:
    char coverEdge[0x58];
    CombatCoverEdgeSegment segment;
    char locationData[0xac - 0x88];
    uint32_t flags;
};

class CombatSuppressiveFireBehavior : public NiRefObject {
public:
    void ClearSuppressor();
};

class CombatBehaviorContextCover {
public:
    void SetAttackFromCoverResult(bool success);

private:
    NiPointer<CombatCoverLocation> coverLocation;
    NiPointer<CombatSuppressiveFireBehavior> suppressiveFireBehavior;
    AITimeStamp lastStanceChangeTime;
    AITimeStamp lastPositionChangeTime;
    AITimeStamp enteredCoverTime;
    AITimeStamp lastAttackFromCoverTime;
    uint8_t consecutiveAttackFailures;
};

// src: PC_PDB_2019 0x1411bbe90
void CombatBehaviorContextCover::SetAttackFromCoverResult(bool abResult)
{
    consecutiveAttackFailures = abResult ? 0 : consecutiveAttackFailures + 1;
    lastAttackFromCoverTime = AITimeStamp(AITimer_fTimer);

    if (suppressiveFireBehavior.get() &&
        (!coverLocation.get() || !coverLocation->AllowsAttackFromCover() || coverLocation->AllowsAttackOverCover())) {
        suppressiveFireBehavior->ClearSuppressor();
        suppressiveFireBehavior.Reset();
    }
}
}   // namespace ns_CombatBehaviorContextCover_SetAttackFromCoverResult

// @f4 0x1411bc670  game/ai/combat/CombatBehaviorUseCover.cpp:863
namespace ns_CombatBehaviorContextCover_StopSuppressiveFireBehavior {
extern "C" void CombatSuppressiveFireBehavior_ClearSuppressor(void* self);

struct CombatSuppressiveFireBehavior {
    void* vtable;
    volatile long refCount;
};

struct CombatBehaviorContextCover {
    uint64_t spCoverLocation;
    CombatSuppressiveFireBehavior* spSuppressiveFireBehavior;
};

extern "C" void CombatBehaviorContextCover_StopSuppressiveFireBehavior(CombatBehaviorContextCover* self)
{
    CombatSuppressiveFireBehavior* p = self->spSuppressiveFireBehavior;
    if (p != nullptr) {
        CombatSuppressiveFireBehavior_ClearSuppressor(p);
        CombatSuppressiveFireBehavior* q = self->spSuppressiveFireBehavior;
        if (q != nullptr) {
            self->spSuppressiveFireBehavior = nullptr;
            if (_InterlockedDecrement(&q->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                typedef void (*DtorFn)(CombatSuppressiveFireBehavior*);
                DtorFn fn = reinterpret_cast<DtorFn>(vtbl[1]);
                fn(q);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorContextCover_StopSuppressiveFireBehavior

// @f4 0x1411bc6c0  game/ai/combat/CombatBehaviorUseCover.cpp:889
namespace ns_CombatBehaviorContextCover_SaveGame {
extern "C" void CombatStaticBlackboard_SaveGame_CombatBehaviorContextCover(void* self);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* value);
extern "C" void CombatObjectT_Save_CombatSharedObject(void* self, void* value);
extern "C" void AITimeStamp_SaveGame(void* self, void* arg);
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

class CombatCoverLocation;
class CombatSuppressiveFireBehavior;
struct CombatBehaviorContextCover {
    CombatCoverLocation* spCoverLocation;
    CombatSuppressiveFireBehavior* spSuppressiveFireBehavior;
    uint32_t UpdateTimer_fStartTime;
    uint32_t UpdateTimer_fTargetTime;
    uint32_t fEnteredCoverTimeStamp;
    uint32_t fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    uint8_t bAttackLocationThreatened;
    uint8_t bAttackLocationInvalid;
};

struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorContextCover_SaveGame(CombatBehaviorContextCover* src, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextCover(src);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, src->spCoverLocation);
    CombatObjectT_Save_CombatSharedObject(apSaveGameBuffer, src->spSuppressiveFireBehavior);
    AITimeStamp_SaveGame(&src->fEnteredCoverTimeStamp, apSaveGameBuffer);
    AITimeStamp_SaveGame(&src->fAttackedFromCoverTimeStamp, apSaveGameBuffer);
    AITimer_SaveGame(&src->UpdateTimer_fStartTime, apSaveGameBuffer);

    uint32_t idx = apSaveGameBuffer->iBufferPosition + 1;
    uint8_t b0 = src->ucAttackFromCoverFailedCount;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = b0;
    apSaveGameBuffer->iBufferPosition = idx;

    uint8_t b1 = src->bAttackLocationThreatened;
    idx += 1;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = b1;
    apSaveGameBuffer->iBufferPosition = idx;

    uint8_t b2 = src->bAttackLocationInvalid;
    idx += 1;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = b2;
    apSaveGameBuffer->iBufferPosition = idx;
}
}   // namespace ns_CombatBehaviorContextCover_SaveGame

// @f4 0x1411bc7b0  game/ai/combat/CombatBehaviorUseCover.cpp:907
namespace ns_CombatBehaviorContextCover_LoadGame {


class BGSSaveGameBuffer;



// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)

// src: PC_PDB_2019 (CombatCoverLocation)
class CombatCoverLocation : public CombatObject {
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior)
class CombatSuppressiveFireBehavior : public CombatSharedObject {
};






// The blackboard members of a context.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatBehaviorStaticBlackboard)
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// src: PC_PDB_2019 (CombatBehaviorContext)
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// The context of the cover behaviors.  src: PC_PDB_2019 CombatBehaviorContextCover
class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

// Reads the blackboard, the cover location, the suppressive fire behavior, the timers and the flags from a save game.
// src: PC_PDB_2019 0x1411bc7b0
void CombatBehaviorContextCover::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextCover>::LoadGame(apLoadGameBuffer);
    spCoverLocation = static_cast<CombatCoverLocation*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spSuppressiveFireBehavior = static_cast<CombatSuppressiveFireBehavior*>(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    fEnteredCoverTimeStamp.LoadGame(apLoadGameBuffer);
    fAttackedFromCoverTimeStamp.LoadGame(apLoadGameBuffer);
    UpdateTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&ucAttackFromCoverFailedCount, sizeof(ucAttackFromCoverFailedCount), sizeof(ucAttackFromCoverFailedCount));
    apLoadGameBuffer->LoadDataEndian(&bAttackLocationThreatened, sizeof(bAttackLocationThreatened), sizeof(bAttackLocationThreatened));
    apLoadGameBuffer->LoadDataEndian(&bAttackLocationInvalid, sizeof(bAttackLocationInvalid), sizeof(bAttackLocationInvalid));
}
}   // namespace ns_CombatBehaviorContextCover_LoadGame

// @f4 0x1411bd3b0  game/ai/combat/CombatBehaviorUseCover.cpp:1059
namespace ns_CombatBehaviorFindCover_Exit {

class CombatPath : public NiRefObject
{
public:
    void Fail();
};

class CombatCoverSearch : public NiRefObject {};
class CombatCoverSearchResult : public NiRefObject {};
class CombatCoverLocation : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }
};
class CombatSuppressiveFireBehavior : public NiRefObject {};

extern const float real_ff7fffff;
extern float AITimer_fTimer;


class AITimeStamp
{
public:
    AITimeStamp() : fTime(real_ff7fffff) {}
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }

    float fTime;
};

class CombatBehaviorContextCover
{
public:
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer UpdateTimer;
    AITimeStamp fEnteredCoverTimeStamp;
    AITimeStamp fAttackedFromCoverTimeStamp;
    uint8_t ucAttackFromCoverFailedCount;
    bool bAttackLocationThreatened;
    bool bAttackLocationInvalid;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorTreeNode;


struct StackFrameArray
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;
    uint32_t pad04;
    Frame* pHeap;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            CombatBehaviorThread* pT = pThread;
            uint64_t ullFrame = uiFrame;
            return (T*)(pT->Stack.pBuffer + pT->StackFrameArray.GetData()[static_cast<uint32_t>(ullFrame)].second);
        }

        CombatBehaviorThread* pThread;
        uint64_t uiFrame;
    };

    CombatBehaviorStack Stack;
    StackFrameArray StackFrameArray;
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;
    char pad138[0x148 - 0x138];
    int eState;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class Context>
class CombatBehaviorContextAction
{
};

class CombatBehaviorFindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Exit();

    NiPointer<CombatPath> spPath;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CheckCoverLocationTimer;
    float fSearchRadius;
};

// src: PC_PDB_2019 0x1411bd3b0
void CombatBehaviorFindCover::Exit()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->eState == ::CombatBehaviorThread::ASCENDING)
    {
        CombatCoverLocation* pCover = spCoverLocation;
        CombatBehaviorContextCover* context = thread->ContextPtr.Get<CombatBehaviorContextCover>();
        context->spCoverLocation = pCover;
        context->fAttackedFromCoverTimeStamp = AITimeStamp();
        context->fEnteredCoverTimeStamp = AITimeStamp::Now();
        context->ucAttackFromCoverFailedCount = 0;
    }
    else if (spPath)
    {
        spPath->Fail();
    }
}
}   // namespace ns_CombatBehaviorFindCover_Exit

// @f4 0x1411bd490  game/ai/combat/CombatBehaviorUseCover.cpp:1108
namespace ns_CombatBehaviorFindCover_SaveGame {
uint64_t CombatObjectT_Save_CombatObject(uint64_t, uint64_t);
uint64_t CombatObjectT_Save_CombatSharedObject(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorFindCover_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value131);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value321);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value441);
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value561);
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    CombatObjectT_Save_CombatSharedObject(apSaveGameBuffer, value681);
    AITimer_SaveGame(self + 0x28, apSaveGameBuffer);
    const float value921 = *reinterpret_cast<const float*>(self + 0x30);
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint32_t value1031 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x10);
    if (!((value971 + 4) <= value1031)) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, (value971 + 4));
    }
    const uint32_t value1181 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint64_t value1211 = *reinterpret_cast<const uint64_t*>(apSaveGameBuffer + 0x8);
    *reinterpret_cast<float*>(static_cast<uint64_t>(value1181) + value1211) = value921;
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer + 0x14) = (value971 + 4);
    return value1211;
}
}   // namespace ns_CombatBehaviorFindCover_SaveGame

// @f4 0x1411bd530  game/ai/combat/CombatBehaviorUseCover.cpp:1123
namespace ns_CombatBehaviorFindCover_LoadGame {
// src: PC_PDB_2019 0x1411bd530 (declaration types; members are read and written at byte offsets)

uint8_t* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint8_t*);
uint8_t* CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(uint8_t*);
void BGSLoadGameBuffer_LoadDataEndian(uint8_t*, uint8_t*, uint32_t, uint32_t);
void AITimer_LoadGame(uint8_t*, uint8_t*);

void CombatBehaviorFindCover_LoadGame(uint8_t* self, uint8_t* apLoadGameBuffer)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* combatObjectSaveLoadManager;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint8_t* combatObjectSaveLoadManager2;
    uint64_t t4;
    int32_t interlockedDecrement2;
    uint8_t* combatObjectSaveLoadManager3;
    uint64_t t7;
    int32_t interlockedDecrement3;
    uint8_t* combatObjectSaveLoadManager4;
    uint64_t t10;
    int32_t interlockedDecrement4;
    uint8_t* combatObjectSharedSaveLoadManager;
    uint64_t t13;
    int32_t interlockedDecrement5;
    combatObjectSaveLoadManager = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)combatObjectSaveLoadManager)) {
        if (((uint64_t)combatObjectSaveLoadManager != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager + 0x8));
            v0 = combatObjectSaveLoadManager;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    combatObjectSaveLoadManager2 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t4 = *(uint64_t *)&((fields::CombatBehaviorFindCover *)self)->spCoverSearch_m_pObject;
    if ((t4 != (uint64_t)combatObjectSaveLoadManager2)) {
        if (((uint64_t)combatObjectSaveLoadManager2 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager2 + 0x8));
            v1 = combatObjectSaveLoadManager2;
        } else {
            v1 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorFindCover *)self)->spCoverSearch_m_pObject = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    combatObjectSaveLoadManager3 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t7 = *(uint64_t *)&((fields::CombatBehaviorFindCover *)self)->spCoverSearchResult_m_pObject;
    if ((t7 != (uint64_t)combatObjectSaveLoadManager3)) {
        if (((uint64_t)combatObjectSaveLoadManager3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager3 + 0x8));
            v2 = combatObjectSaveLoadManager3;
        } else {
            v2 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorFindCover *)self)->spCoverSearchResult_m_pObject = (uint64_t)v2;
        if ((t7 != (uint64_t)0)) {
            interlockedDecrement3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((interlockedDecrement3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    combatObjectSaveLoadManager4 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t10 = *(uint64_t *)&((fields::CombatBehaviorFindCover *)self)->spCoverLocation_m_pObject;
    if ((t10 != (uint64_t)combatObjectSaveLoadManager4)) {
        if (((uint64_t)combatObjectSaveLoadManager4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager4 + 0x8));
            v3 = combatObjectSaveLoadManager4;
        } else {
            v3 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorFindCover *)self)->spCoverLocation_m_pObject = (uint64_t)v3;
        if ((t10 != (uint64_t)0)) {
            interlockedDecrement4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((interlockedDecrement4 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
    combatObjectSharedSaveLoadManager = CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(apLoadGameBuffer);
    t13 = *(uint64_t *)&((fields::CombatBehaviorFindCover *)self)->spSuppressiveFireBehavior_m_pObject;
    if ((t13 != (uint64_t)combatObjectSharedSaveLoadManager)) {
        if (((uint64_t)combatObjectSharedSaveLoadManager != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSharedSaveLoadManager + 0x8));
            v4 = combatObjectSharedSaveLoadManager;
        } else {
            v4 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorFindCover *)self)->spSuppressiveFireBehavior_m_pObject = (uint64_t)v4;
        if ((t13 != (uint64_t)0)) {
            interlockedDecrement5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
            if ((interlockedDecrement5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t13) + 0x8))();
            }
        }
    }
    AITimer_LoadGame((self + 0x28), apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (self + 0x30), 4, 4);
}
}   // namespace ns_CombatBehaviorFindCover_LoadGame

// @f4 0x1411be890  game/ai/combat/CombatBehaviorUseCover.cpp:1350
namespace ns_CombatBehaviorCoverFlank_Update {
class AITimer
{
public:
    AITimer() {}
    explicit AITimer(float afDuration)
    {
        Start(afDuration);
    }

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }

    static float AITimer_fTimer;

    float fStartTime;
    float fDuration;
};

template <class T>
class CombatBlackboardKey
{
public:
    uint32_t index;
};

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

struct CombatCoverSearch
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t SearchData_hActor_iBits;
    uint32_t searchState;
    uint32_t resultState;
};

struct CombatGroup
{
    uint64_t unk00;
    uint64_t TargetArray_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MemberArray_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t spDetectionListener;
    uint64_t ClusterArray_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t CombatStrengthTimer;
    uint64_t UpdateTimer;
    uint64_t CombatMusicUpdateTimer;
    uint64_t StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
};

struct CombatController
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Map_pTerminator;
    uint64_t unk20;
    uint64_t Map_pTable;
    uint64_t unk30;
    uint64_t unk38;
    CombatGroup* pGroupData;
};

struct CombatBehaviorController
{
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

struct CombatBehaviorThread
{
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    CombatBehaviorController* pData;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern float fCombatCoverFlankRestrictionTime_uValue_str;
extern CombatBlackboardKey<AITimer> CoverFlankRestrictionTimerKey;

namespace CombatBehaviorTreeUtils
{
    inline CombatController* GetCombatController()
    {
        return CombatBehaviorController_pCurrentThread->pData->pCombatController;
    }

    inline CombatBlackboard* GetCombatBlackboard()
    {
        return GetCombatController()->pGroupData->pCombatBlackboard;
    }
}

class CombatBehaviorFindCover
{
public:
    void Update();

    CombatCoverSearch* pCoverSearch;
};

class CombatBehaviorCoverFlank : public CombatBehaviorFindCover
{
public:
    void Update();
};

// src: PC_PDB_2019 0x1411be890
void CombatBehaviorCoverFlank::Update()
{
    CombatBehaviorFindCover::Update();
    if (pCoverSearch->searchState == 2 && pCoverSearch->resultState != 2)
    {
        CombatBlackboard* blackboard = CombatBehaviorTreeUtils::GetCombatBlackboard();
        blackboard->Set(CoverFlankRestrictionTimerKey, AITimer(fCombatCoverFlankRestrictionTime_uValue_str));
    }
}
}   // namespace ns_CombatBehaviorCoverFlank_Update

// @f4 0x1411bf190  game/ai/combat/CombatBehaviorUseCover.cpp:1453
namespace ns_CombatBehaviorCoverRush_SaveGame {
struct CombatBehaviorCoverRush;

struct CombatBehaviorCoverRush
{
	unsigned __int64 spPath;
	unsigned __int64 spSuppressiveFireBehavior;
	Member10_Object k10;
    void SaveGame(unsigned __int64 auiArg1);
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatObjectT_Save_CombatSharedObject(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatBehaviorCoverRush::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
	CombatObjectT_Save_CombatSharedObject(apSaveGameBuffer, spSuppressiveFireBehavior);
	AITimer_SaveGame(&k10, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorCoverRush_SaveGame

// @f4 0x1411bf1e0  game/ai/combat/CombatBehaviorUseCover.cpp:1464
namespace ns_CombatBehaviorCoverRush_LoadGame {
class BGSLoadFormBuffer;
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* src) throw();
extern NiRefObject* CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(void* src) throw();
extern void AITimer_LoadGame(void* dst, void* src) throw();

struct CombatBehaviorCoverRush {
    NiRefObject* spPath;
    NiRefObject* spSuppressiveFireBehavior;
    char f10[1];
    void LoadGame(BGSLoadFormBuffer* src);
};

void CombatBehaviorCoverRush::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    NiRefObject* n = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    NiRefObject* old = spPath;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spPath = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(apLoadGameBuffer);
    old = spSuppressiveFireBehavior;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spSuppressiveFireBehavior = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    AITimer_LoadGame(f10, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorCoverRush_LoadGame

// @f4 0x1411bf280  game/ai/combat/CombatBehaviorUseCover.cpp:1441
namespace ns_CombatBehaviorCoverRush_StartPath {
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

extern "C" const float real_ff7fffff;

struct CombatController;
extern "C" void CombatController_ClearStance(CombatController* pController);

class CombatCoverLocation : public NiRefObject {
public:
    void UnreserveCoverLocation();
};


struct AITimeStamp {
    float fTimeStamp;

    AITimeStamp(float fTime) : fTimeStamp(fTime) {}
};

struct CombatBehaviorContextUseCover {
    NiPointer<CombatCoverLocation> spCoverLocation;
    uint64_t pad08;
    uint64_t pad10;
    AITimeStamp kCoverTimeStamp;

    void ClearCover() {
        if (spCoverLocation) {
            spCoverLocation->UnreserveCoverLocation();
            spCoverLocation = 0;
        }
        kCoverTimeStamp = AITimeStamp(real_ff7fffff);
    }
};

struct CombatBehaviorStackEntry {
    uint64_t unk00;
    uint32_t uiOffset;
    uint32_t pad0C;
};

struct CombatBehaviorStack {
    char* pData;
    uint64_t pad08;
    uint32_t uiAllocSize;
    uint32_t pad14;
    union {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry aLocal[1];
    };

    CombatBehaviorStackEntry* GetEntries() {
        return (uiAllocSize & 0x80000000) ? aLocal : pEntries;
    }
};

struct CombatBehaviorController {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatController* pCombatController;
};

struct CombatBehaviorThread {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatBehaviorStack* pStack;
    uint32_t uiContextIndex;
        unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    CombatBehaviorController* pHolder;

    template <class T>
    T* GetContext() {
        unsigned int index = uiContextIndex; return reinterpret_cast<T*>(pStack->pData + pStack->GetEntries()[index].uiOffset);
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void Start();
};

struct CombatBehaviorCoverRush {
    CombatPath* pPath;
    void StartPath();
};

// src: PC_PDB_2019 0x1411bf280
void CombatBehaviorCoverRush::StartPath() {
    CombatBehaviorController_pCurrentThread->GetContext<CombatBehaviorContextUseCover>()->ClearCover();

    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pHolder->pCombatController);

    pPath->Start();
}
}   // namespace ns_CombatBehaviorCoverRush_StartPath

// @f4 0x1411bf9b0  game/ai/combat/CombatBehaviorUseCover.cpp:1553
namespace ns_CombatBehaviorCoverPairedRush_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorCoverPairedRush;
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorCoverPairedRush_SaveGame(void* apArg1, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorCoverPairedRush_SaveGame

// @f4 0x1411bf9f0  game/ai/combat/CombatBehaviorUseCover.cpp:1563
namespace ns_CombatBehaviorCoverPairedRush_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void AITimer_LoadGame(AITimer* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatBehaviorCoverPairedRush_LoadGame.
struct CombatBehaviorCoverPairedRush
{
	NiPointer<NiRefObject> m_pointer;  // 00
	AITimer               CheckPathTimer;   // 08

	void CombatBehaviorCoverPairedRush_LoadGame(BGSLoadFormBuffer* a_source);
};

void CombatBehaviorCoverPairedRush::CombatBehaviorCoverPairedRush_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimer_LoadGame(&CheckPathTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorCoverPairedRush_LoadGame

// @f4 0x1411bfa50  game/ai/combat/CombatBehaviorUseCover.cpp:1541
namespace ns_CombatBehaviorCoverPairedRush_StartPath {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

extern "C" const float real_ff7fffff;

struct CombatController;
extern "C" void CombatController_ClearStance(CombatController* pController);

class CombatCoverLocation : public NiRefObject {
public:
    void UnreserveCoverLocation();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer& operator=(T* pOther) {
        if (m_pObject != pOther) {
            if (pOther) {
                pOther->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = pOther;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const {
        return m_pObject;
    }

    T* operator->() const {
        return m_pObject;
    }
};

struct AITimeStamp {
    float fTimeStamp;

    AITimeStamp(float fTime) : fTimeStamp(fTime) {}
};

struct CombatBehaviorContextUseCover {
    NiPointer<CombatCoverLocation> spCoverLocation;
    uint64_t pad08;
    uint64_t pad10;
    AITimeStamp kCoverTimeStamp;

    void ClearCover() {
        if (spCoverLocation) {
            spCoverLocation->UnreserveCoverLocation();
            spCoverLocation = 0;
        }
        kCoverTimeStamp = AITimeStamp(real_ff7fffff);
    }
};

struct CombatBehaviorStackEntry {
    uint64_t unk00;
    uint32_t uiOffset;
    uint32_t pad0C;
};

struct CombatBehaviorStack {
    char* pData;
    uint64_t pad08;
    uint32_t uiAllocSize;
    uint32_t pad14;
    union {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry aLocal[1];
    };

    CombatBehaviorStackEntry* GetEntries() {
        return (uiAllocSize & 0x80000000) ? aLocal : pEntries;
    }
};

struct CombatBehaviorController {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatController* pCombatController;
};

struct CombatBehaviorThread {
        unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    CombatBehaviorStack* pStack;
    uint32_t uiContextIndex;
        unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    unsigned int : 32;
    CombatBehaviorController* pHolder;

    template <class T>
    T* GetContext() {
        unsigned int index = uiContextIndex; return reinterpret_cast<T*>(pStack->pData + pStack->GetEntries()[index].uiOffset);
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void Start();
};

struct CombatBehaviorCoverRush {
    CombatPath* pPath;
    void CombatBehaviorCoverPairedRush_StartPath();
};

// src: PC_PDB_2019 0x1411bfa50
void CombatBehaviorCoverRush::CombatBehaviorCoverPairedRush_StartPath() {
    CombatBehaviorController_pCurrentThread->GetContext<CombatBehaviorContextUseCover>()->ClearCover();

    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pHolder->pCombatController);

    pPath->Start();
}

}   // namespace ns_CombatBehaviorCoverPairedRush_StartPath

// @f4 0x1411c08d0  game/ai/combat/CombatBehaviorUseCover.cpp:1764
namespace ns_CombatBehaviorChangeCoverPosition_Exit {


template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? cLocal : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};


// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};


class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath : public NiRefObject {
public:
    void Fail();
};

class CombatCoverLocation : public NiRefObject {
};

class CombatSuppressiveFireBehavior;

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;


class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}

    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }

    float fTime;
};

class CombatBehaviorContextCover {
public:
    NiPointer<CombatCoverLocation> spCoverLocation;                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // +0x08
    AITimer UpdateTimer;                                                  // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                   // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                              // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                           // +0x20
    bool bAttackLocationThreatened;                                       // +0x21
    bool bAttackLocationInvalid;                                          // +0x22
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext() { return reinterpret_cast<T*>(CombatBehaviorController_pCurrentThread->CurrentContext.Get()); }
};

class CombatBehaviorChangeCoverPosition : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
    void Exit();

    NiPointer<CombatPath> spPath;                      // +0x00
    NiPointer<CombatCoverLocation> spCoverLocation;    // +0x08
    unsigned int uiConnectedCoverDirection;            // +0x10
    AITimer CheckCoverLocationTimer;                   // +0x14
};

// src: PC_PDB_2019 0x1411c08d0
void CombatBehaviorChangeCoverPosition::Exit()
{
    if (CombatBehaviorController_pCurrentThread->uiResult == 0) {
        CombatCoverLocation* pCoverLocation = spCoverLocation;
        CombatBehaviorContextCover* pContext = GetContext();
        pContext->spCoverLocation = pCoverLocation;
        pContext->fAttackedFromCoverTimeStamp = AITimeStamp(-FLT_MAX);
        pContext->fEnteredCoverTimeStamp = AITimeStamp::Now();
        pContext->ucAttackFromCoverFailedCount = 0;
    } else if (spPath) {
        spPath->Fail();
        if (!GetContext()->spCoverLocation) {
            CombatBehaviorController_pCurrentThread->pController->pCombatController->ClearStance();
        }
    }
}
}   // namespace ns_CombatBehaviorChangeCoverPosition_Exit

// @f4 0x1411c09f0  game/ai/combat/CombatBehaviorUseCover.cpp:1781
namespace ns_CombatBehaviorChangeCoverPosition_SaveGame {
// Byte buffer: the used byte count and the capacity are both counted in bytes.
// Fields not touched by this routine are left as an opaque header.
struct BGSSaveFormBuffer {
    uint64_t header;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

// Source record: two 64-bit values, a 32-bit tag, and a sub-object at offset 0x14.
struct CombatBehaviorChangeCoverPosition {
    uint64_t spPath;
    uint64_t spCoverLocation;
    uint32_t uiConnectedCoverDirection;
    uint32_t subObject[2];
    void SaveGame(BGSSaveFormBuffer* out);
};

void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* out, uint64_t value);
void AITimer_SaveGame(void* subObject, BGSSaveFormBuffer* out);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* out, uint32_t requiredSize);

void CombatBehaviorChangeCoverPosition::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverLocation);
    AITimer_SaveGame(subObject, apSaveGameBuffer);

    uint32_t value = uiConnectedCoverDirection;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    *(uint32_t*)((uint8_t*)apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorChangeCoverPosition_SaveGame

// @f4 0x1411c0a70  game/ai/combat/CombatBehaviorUseCover.cpp:1793
namespace ns_CombatBehaviorChangeCoverPosition_LoadGame {
class BGSLoadFormBuffer;
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* src) throw();
extern void AITimer_LoadGame(void* dst, void* src) throw();
extern void BGSLoadGameBuffer_LoadDataEndian(void* src, void* dst, int a, int b) throw();

struct CombatBehaviorChangeCoverPosition {
    NiRefObject* spPath;
    NiRefObject* spCoverLocation;
    uint32_t uiConnectedCoverDirection;
    char f14[4];
    void CombatBehaviorChangeCoverPosition_LoadGame(BGSLoadFormBuffer* src);
};

void CombatBehaviorChangeCoverPosition::CombatBehaviorChangeCoverPosition_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    NiRefObject* n = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    NiRefObject* old = spPath;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spPath = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    old = spCoverLocation;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spCoverLocation = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    AITimer_LoadGame(f14, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiConnectedCoverDirection, 4, 4);
}
}   // namespace ns_CombatBehaviorChangeCoverPosition_LoadGame

// @f4 0x1411c1290  game/ai/combat/CombatBehaviorUseCover.cpp:1912
namespace ns_CombatBehaviorAttackFromCover_ProcessEvent_CombatSuppressiveFireRequest {
// src: PC_PDB_2019 0x1411c1290
// CombatBehaviorAttackFromCover::ProcessEvent -- handle a suppressive fire request.

extern float fCombatCoverSuppressiveFireAttackTime_uValue_str;
extern float AITimer_fTimer;

class CombatController;
class CombatSuppressiveFireBehavior;
class CombatBehaviorContextCover;

struct CombatFlagsT {
    uint32_t value;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class A>
class BSTArray {
public:
    template <class U, class V>
    uint32_t Add(U value, V controller);
};

class CombatSuppressiveFireRequest {
public:
    BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> SuppressorArray;
    char gap0[0x18 - sizeof(BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator>)];
    Actor* pActor;
    char gap1[0x40 - 0x20];
    CombatSuppressiveFireBehavior* spBehavior;
    char gap2[4];
    CombatFlagsT Flags;
};

class CombatSuppressiveFireBehavior {
public:
    void StartedSuppression();
};

class CombatBehaviorContextCover {
public:
    bool StartSuppressiveFireBehavior(CombatSuppressiveFireRequest& arRequest);
    float CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest& arRequest) const;
};

struct SuppressorEntry {
    float fScore;
    uint32_t uiPad;
    uint32_t uiOffset;
    uint32_t uiPad2;
};

struct SuppressorArray {
    void* pBase;
    uint32_t uiCount;
    uint32_t uiPad;
    uint32_t uiFlags;
    uint32_t uiPad2;
    SuppressorEntry* pEntries;
};

struct SuppressionOwner {
    char gap[0x68];
    CombatController* pController;
};

struct SuppressionState {
    char gap0[0x128];
    SuppressorArray* pArray;
    uint32_t uiIndex;
    char gap1[0x24];
    SuppressionOwner* pOwner;
};

extern __declspec(thread) SuppressionState* CombatBehaviorController_pCurrentThread;

class CombatBehaviorAttackFromCover {
public:
    void ProcessEvent(CombatSuppressiveFireRequest& arRequest);
private:
    char gap0[0xc];
    float fAttackTime;
    float fWaitTime;
};

void CombatBehaviorAttackFromCover::ProcessEvent(CombatSuppressiveFireRequest& arRequest)
{
    const bool suppress = ((arRequest.Flags.value >> 29) & 1) != 0;
    if (suppress) {
        SuppressionState* state = CombatBehaviorController_pCurrentThread;
        SuppressorArray* array = state->pArray;
        uint32_t index = state->uiIndex;
        SuppressorEntry* entries = (array->uiFlags & 0x80000000) ? (SuppressorEntry*)((char*)array + 0x18) : array->pEntries;
        CombatBehaviorContextCover* target = (CombatBehaviorContextCover*)((char*)array->pBase + entries[index].uiOffset);
        if (target->StartSuppressiveFireBehavior(arRequest)) {
            arRequest.spBehavior->StartedSuppression();
            const float wait = fCombatCoverSuppressiveFireAttackTime_uValue_str;
            fAttackTime = AITimer_fTimer;
            fWaitTime = wait;
        }
    } else {
        SuppressionState* state = CombatBehaviorController_pCurrentThread;
        SuppressorArray* array = state->pArray;
        uint32_t index = state->uiIndex;
        SuppressorEntry* entries = (array->uiFlags & 0x80000000) ? (SuppressorEntry*)((char*)array + 0x18) : array->pEntries;
        CombatBehaviorContextCover* target = (CombatBehaviorContextCover*)((char*)array->pBase + entries[index].uiOffset);
        const float score = target->CalculateSuppressiveFireScore(arRequest);
        if (score > 0.0f)
            arRequest.SuppressorArray.Add(score, CombatBehaviorController_pCurrentThread->pOwner->pController);
    }
}
}   // namespace ns_CombatBehaviorAttackFromCover_ProcessEvent_CombatSuppressiveFireRequest

// @f4 0x1411c15d0  game/ai/combat/CombatBehaviorUseCover.cpp:1963
namespace ns_CombatBehaviorAttackFromCover_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorAttackFromCover;
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorAttackFromCover_SaveGame(void* self, void* apSaveGameBuffer)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    AITimer_SaveGame(p + 4, apSaveGameBuffer);
    AITimer_SaveGame(p + 0xc, apSaveGameBuffer);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(p + 0x18));
}
}   // namespace ns_CombatBehaviorAttackFromCover_SaveGame

// @f4 0x1411c1620  game/ai/combat/CombatBehaviorUseCover.cpp:1974
namespace ns_CombatBehaviorAttackFromCover_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void AITimer_LoadGame(AITimer* a_pair, void* a_source);

// Two float pairs at +4 and +0xc and a reference-counted pointer at +0x18, all set from one source by CombatBehaviorAttackFromCover_LoadGame.
struct CombatBehaviorAttackFromCover
{
	int                    unk00;      // 00
	AITimer              m_first;    // 04
	AITimer              m_second;   // 0C
	NiPointer<NiRefObject> m_pointer;  // 18

	void CombatBehaviorAttackFromCover_LoadGame(BGSLoadFormBuffer* a_source);
};

void CombatBehaviorAttackFromCover::CombatBehaviorAttackFromCover_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	AITimer_LoadGame(&m_first, apLoadGameBuffer);
	AITimer_LoadGame(&m_second, apLoadGameBuffer);
	NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_CombatBehaviorAttackFromCover_LoadGame

// @f4 0x1411c1690  game/ai/combat/CombatBehaviorUseCover.cpp:2015
namespace ns_CombatBehaviorBlindFireFromCover_Enter {
// src: PC_PDB_2019 0x1411c1690
// void CombatBehaviorBlindFireFromCover::Enter() (Game/AI/Combat/CombatBehaviorUseCover.cpp): clears one of the
// thread's current combat attacker's state bits and starts the behavior's two timers from their globals.


// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20
    char unk30[0x43c - 0x30];
    uint32_t uiBoolBits;           // 43C
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
struct CombatController
{
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x68];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorController
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorController* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current behavior-tree run

extern float AITimer_fTimer;   // starting value of the first timer
extern float fCombatCoverBlindFireMaxWaitTime_uValue_str;   // starting value of the second timer

// src: PC_PDB_2019 (CombatBehaviorAttackFromCover / CombatBehaviorBlindFireFromCover; 32 bytes)
class CombatBehaviorBlindFireFromCover
{
public:
    enum
    {
        kActorBoolBitBlindFire = 0x100000   // reasoned: the attacker state bit this behavior clears
    };

    void Enter() throw();

    uint32_t uiState;     // 00
    float fTimer;         // 04
    float fDuration;      // 08
};

void CombatBehaviorBlindFireFromCover::Enter() throw()
{
    ActorReferenceLock spattacker(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->GetAttacker());
    spattacker.pActor->uiBoolBits &= ~kActorBoolBitBlindFire;
    float duration = fCombatCoverBlindFireMaxWaitTime_uValue_str;
    fTimer = AITimer_fTimer;
    fDuration = duration;
}
}   // namespace ns_CombatBehaviorBlindFireFromCover_Enter

// @f4 0x1411c1f20  game/ai/combat/CombatBehaviorUseCover.cpp:2130
namespace ns_CombatBehaviorWaitBehindCover_ProcessEvent {
extern float AITimer_fTimer;
extern const float fCombatCoverSuppressiveFireSuppressorWaitTimeMin_uValue_str;
extern const float fCombatCoverSuppressiveFireSuppressorWaitTimeMax_uValue_str;

class Actor;
class CombatController;
class CombatAimController;
class CombatPath;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray {
public:
    template <class A, class B>
    unsigned int Add(A a, B b);

    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
    uint32_t pad14;
};

struct AITimer {
    float fStartTime;
    float fTimer;

    void Start(float afDuration) {
        fStartTime = AITimer_fTimer;
        fTimer = afDuration;
    }
};

template <class T>
struct CombatFlagsT {
    T iFlags;

    bool IsFlagSet(T aiFlag) const { return (static_cast<uint32_t>(iFlags) >> aiFlag) & 1; }
};

class CombatSuppressiveFireBehavior {
public:
    uint8_t unk00[0x30];
    CombatFlagsT<int> Flags; // +0x30
};

class CombatSuppressiveFireRequest {
public:
    BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> SuppressorArray; // +0x00
    Actor* pActor;                                     // +0x18
    NiPoint3 ActorLocation;                            // +0x20
    NiPoint3 ThreatLocation;                           // +0x2c
    float fActorThreatAngle;                           // +0x38
    NiPointer<CombatSuppressiveFireBehavior> spBehavior; // +0x40
    int eType;                                         // +0x48
    CombatFlagsT<int> Flags;                           // +0x4c
};

class CombatBehaviorContextCover {
public:
    bool StartSuppressiveFireBehavior(CombatSuppressiveFireRequest& arRequest);
    float CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest& arRequest) const;
};

struct CombatBehaviorStackFrame {
    uint64_t unk00;
    uint32_t uiContextOffset; // +0x08
    uint32_t pad0c;
};

struct CombatBehaviorStack {
    char* pBuffer;                   // +0x00
    uint64_t unk08;
    uint32_t uiCapacity;             // +0x10, high bit = local storage
    uint32_t pad14;
    union {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame Local[1];
    };                               // +0x18

    CombatBehaviorStackFrame* GetFrames() {
        return (uiCapacity & 0x80000000) ? Local : pHeap;
    }
};

class CombatBehaviorController {
public:
    uint8_t unk00[0x68];
    CombatController* pCombatController; // +0x68
};

class CombatBehaviorThread {
public:
    uint8_t unk00[0x128];
    CombatBehaviorStack* pStack;          // +0x128
    uint32_t uiFrame;                     // +0x130
    uint8_t unk134[0x158 - 0x134];
    CombatBehaviorController* pController; // +0x158
};

// behavior thread running on this thread
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatBehaviorContextAction {
public:
    T* GetContext() {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        uint32_t uiFrame = pThread->uiFrame;
        CombatBehaviorStack* pStack = pThread->pStack;
        return reinterpret_cast<T*>(pStack->pBuffer + pStack->GetFrames()[uiFrame].uiContextOffset);
    }
};

template <class T, class E>
class CombatBehaviorEventSink {
};

class CombatBehaviorWaitBehindCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>
    , public CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest> {
public:
    void ProcessEvent(CombatSuppressiveFireRequest& arRequest);

    NiPointer<CombatAimController> spAimController; // +0x08
    NiPointer<CombatPath> spPath;                   // +0x10
    AITimer WaitTimer;                              // +0x18
};

// src: PC_PDB_2019 0x1411c1f20
void CombatBehaviorWaitBehindCover::ProcessEvent(CombatSuppressiveFireRequest& arRequest) {
    if (arRequest.Flags.IsFlagSet(29)) {
        if (GetContext()->StartSuppressiveFireBehavior(arRequest)) {
            float fDuration;
            CombatSuppressiveFireBehavior* pBehavior = arRequest.spBehavior;
            if (pBehavior->Flags.IsFlagSet(0)) {
                if (pBehavior->Flags.IsFlagSet(2)) {
                    fDuration = fCombatCoverSuppressiveFireSuppressorWaitTimeMin_uValue_str;
                } else {
                    fDuration = 0.0f;
                }
            } else {
                fDuration = fCombatCoverSuppressiveFireSuppressorWaitTimeMax_uValue_str;
            }
            WaitTimer.Start(fDuration);
        }
    } else {
        float fScore = GetContext()->CalculateSuppressiveFireScore(arRequest);
        if (fScore > 0.0f) {
            arRequest.SuppressorArray.Add(fScore, CombatBehaviorController_pCurrentThread->pController->pCombatController);
        }
    }
}
}   // namespace ns_CombatBehaviorWaitBehindCover_ProcessEvent

// @f4 0x1411c2060  game/ai/combat/CombatBehaviorUseCover.cpp:2152
namespace ns_CombatBehaviorWaitBehindCover_SaveGame {
struct CombatBehaviorWaitBehindCover;

struct CombatBehaviorWaitBehindCover
{
	char pad00[0x8];
	unsigned __int64 spAimController;
	unsigned __int64 spPath;
	Member18_Object k18;
    void SaveGame(unsigned __int64 auiArg1);
};

void AITimer_SaveGame(void*);
void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);

void CombatBehaviorWaitBehindCover::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	AITimer_SaveGame(&k18);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
}
}   // namespace ns_CombatBehaviorWaitBehindCover_SaveGame

// @f4 0x1411c20b0  game/ai/combat/CombatBehaviorUseCover.cpp:2163
namespace ns_CombatBehaviorWaitBehindCover_LoadGame {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};


void AITimer_LoadGame(void* self) throw();
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadFormBuffer* s) throw();

class CombatBehaviorWaitBehindCover
{
public:
    char pad00[8];
    NiRefObject* spAimController;       // 0x08
    NiRefObject* spPath;        // 0x10
    char pad18[8];

    void CombatBehaviorWaitBehindCover_LoadGame(BGSLoadFormBuffer* src);
};

void CombatBehaviorWaitBehindCover::CombatBehaviorWaitBehindCover_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    AITimer_LoadGame(pad18);
    NiRefObject* n = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    NiRefObject* old = spPath;
    if (old != n)
    {
        if (n)
            _InterlockedIncrement(&n->refCount);
        spPath = n;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    n = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    old = spAimController;
    if (old != n)
    {
        if (n)
            _InterlockedIncrement(&n->refCount);
        spAimController = n;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorWaitBehindCover_LoadGame

// @f4 0x1411c29c0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorUseCover_lambda_c899123f_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorUseCover_lambda_c899123f_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_c899123f_operator_call

// @f4 0x1411c2a30  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorUseCover_lambda_0d7a2012_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorUseCover_lambda_0d7a2012_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_0d7a2012_operator_call

// @f4 0x1411c2aa0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorUseCover_lambda_5e06a287_operator_call {
struct Condition;
struct Subject;

typedef bool (*ConditionFunction)(Condition* condition, Subject* subject);

extern ConditionFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct Subject {
    uint8_t unk00[0x2];
    uint8_t type;
};

struct Condition {
    uint8_t unk00[0x2];
    uint8_t type;
    uint8_t flags;
};

// Evaluates an enabled condition for the subject; true when it passes (or is not enabled).
uint32_t CombatBehaviorUseCover_lambda_5e06a287_operator_call(Subject** subject, Condition* arShape)
{
    if (arShape->flags & 0x80) {
        Subject* target = *subject;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][target->type](arShape, target);
        if (result != (arShape->flags & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_5e06a287_operator_call

// @f4 0x1411c2b10  game/ai/AIProcess.h:1380
namespace ns_CombatBehaviorUseCover_lambda_e689cc45_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t CombatBehaviorUseCover_lambda_e689cc45_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_e689cc45_operator_call

// @f4 0x1411c2b40  game/ai/AIProcess.h:1395
namespace ns_CombatBehaviorUseCover_lambda_89ff3d09_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t CombatBehaviorUseCover_lambda_89ff3d09_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_89ff3d09_operator_call

// @f4 0x1411c3560  game/ai/combat/CombatBehaviorUseCover.cpp:195
namespace ns_CombatBehaviorMoveInCover_Initialize {
struct BehaviorTree;
struct MemoryManager;
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct CoverContext;
typedef bool (*BehaviorCallback)(const CoverContext*);
struct GameSetting;
struct PredicateNode : TreeNode { BehaviorCallback predicate; };
struct ConditionNode : PredicateNode { bool inverted; };
struct SettingExpression { float (*evaluate)(GameSetting*); GameSetting* setting; };
struct SettingNode : TreeNode { SettingExpression expression; };
template<class Value> struct ComputedValueNode : TreeNode { TreeNode* child; Value (*evaluate)(const CoverContext*); };

struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}

extern const char CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_CombatBehaviorContextCover;
bool CombatBehaviorContextCover_CheckAtCoverLocation(const CoverContext*);
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_vftable;
float GetGameSettingValue_float(GameSetting*);
extern const char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFindCover;
extern GameSetting fCombatCoverChangeCoverDistance;
float CombatBehaviorContextCover_CalcChangeCoverChance(const CoverContext*);
extern const char CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_vftable;
float CombatBehaviorContextCover_CalcChangePositionChance(const CoverContext*);
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_vftable;
float CombatBehaviorContextCover_CalcChangeStanceChance(const CoverContext*);
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
float CombatBehaviorContextCover_CalcCoverAdvanceChance(const CoverContext*);
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_vftable;
float CombatBehaviorContextCover_CalcCoverFlankChance(const CoverContext*);
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_vftable;
float CombatBehaviorContextCover_CalcCoverPairedRushChance(const CoverContext*);
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_RandomChanceChildSelector;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;
extern const char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextCover_bool;
bool CombatBehaviorContextCover_ShouldMoveInCover(const CoverContext*);
extern const char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextCover;
bool CombatBehaviorContextCover_UpdateCoverLocationData(const CoverContext*);
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;

void CombatBehaviorMoveInCover_Initialize(BehaviorTree* tree) {
    TreeNode* forceSuccessNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_vftable;
        forceSuccessNode = storage;
    } else {
        forceSuccessNode = 0;
    }
    ConditionNode* conditionNode;
    if (ConditionNode* storage = AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_CombatBehaviorContextCover;
        storage->predicate = CombatBehaviorContextCover_CheckAtCoverLocation;
        storage->inverted = true;
        conditionNode = storage;
    } else {
        conditionNode = 0;
    }
    char forceSuccessName[260];
    FormatTextBuffer(forceSuccessName, sizeof(forceSuccessName), "ConditionalNode - %s", "Force Success");
    FixedString temporaryName;
    BSFixedString_operator_assign_2(&conditionNode->name, BSFixedString_ctor_char(&temporaryName, forceSuccessName));
    BSFixedString_dtor(&temporaryName);
    CombatBehaviorTreeNode_AddChild(conditionNode, forceSuccessNode);
    TreeBranch forceSuccessBranch;
    CombatBehaviorTree_AddNode(&forceSuccessBranch, "Force Success", forceSuccessNode);
    TreeNode* changeDirectionNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_vftable;
        changeDirectionNode = storage;
    } else {
        changeDirectionNode = 0;
    }
    SettingExpression coverDistance = {GetGameSettingValue_float, &fCombatCoverChangeCoverDistance};
    SettingNode* findCoverNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->expression = coverDistance;
        storage->dispatch = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFindCover;
        findCoverNode = storage;
    } else {
        findCoverNode = 0;
    }
    ComputedValueNode<float>* changeCoverNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = findCoverNode;
        storage->evaluate = CombatBehaviorContextCover_CalcChangeCoverChance;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;
        changeCoverNode = storage;
    } else {
        changeCoverNode = 0;
    }
    FixedString temporaryName2;
    BSFixedString_operator_assign_2(&findCoverNode->name, BSFixedString_ctor_char(&temporaryName2, "Change Cover"));
    BSFixedString_dtor(&temporaryName2);
    char changeCoverName[260];
    FormatTextBuffer(changeCoverName, sizeof(changeCoverName), "ValueNode - %s", "Change Cover");
    TreeBranch changeCoverBranch;
    CombatBehaviorTree_AddNode(&changeCoverBranch, changeCoverName, changeCoverNode);
    TreeNode* changeCoverPositionNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_vftable;
        changeCoverPositionNode = storage;
    } else {
        changeCoverPositionNode = 0;
    }
    ComputedValueNode<float>* changeCoverPositionNode2;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = changeCoverPositionNode;
        storage->evaluate = CombatBehaviorContextCover_CalcChangePositionChance;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;
        changeCoverPositionNode2 = storage;
    } else {
        changeCoverPositionNode2 = 0;
    }
    FixedString temporaryName3;
    BSFixedString_operator_assign_2(&changeCoverPositionNode->name, BSFixedString_ctor_char(&temporaryName3, "Change Cover Position"));
    BSFixedString_dtor(&temporaryName3);
    char changeCoverPositionName[260];
    FormatTextBuffer(changeCoverPositionName, sizeof(changeCoverPositionName), "ValueNode - %s", "Change Cover Position");
    TreeBranch changeCoverPositionBranch;
    CombatBehaviorTree_AddNode(&changeCoverPositionBranch, changeCoverPositionName, changeCoverPositionNode2);
    TreeNode* changeCoverStanceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_vftable;
        changeCoverStanceNode = storage;
    } else {
        changeCoverStanceNode = 0;
    }
    ComputedValueNode<float>* changeCoverStanceNode2;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = changeCoverStanceNode;
        storage->evaluate = CombatBehaviorContextCover_CalcChangeStanceChance;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;
        changeCoverStanceNode2 = storage;
    } else {
        changeCoverStanceNode2 = 0;
    }
    FixedString temporaryName4;
    BSFixedString_operator_assign_2(&changeCoverStanceNode->name, BSFixedString_ctor_char(&temporaryName4, "Change Cover Stance"));
    BSFixedString_dtor(&temporaryName4);
    char changeCoverStanceName[260];
    FormatTextBuffer(changeCoverStanceName, sizeof(changeCoverStanceName), "ValueNode - %s", "Change Cover Stance");
    TreeBranch changeCoverStanceBranch;
    CombatBehaviorTree_AddNode(&changeCoverStanceBranch, changeCoverStanceName, changeCoverStanceNode2);
    TreeNode* rushFromCoverNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_vftable;
        rushFromCoverNode = storage;
    } else {
        rushFromCoverNode = 0;
    }
    ConditionNode* conditionNode2;
    if (ConditionNode* storage = AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_CombatBehaviorContextCover;
        storage->predicate = CombatBehaviorContextCover_CheckAtCoverLocation;
        storage->inverted = true;
        conditionNode2 = storage;
    } else {
        conditionNode2 = 0;
    }
    char rushFromCoverName[260];
    FormatTextBuffer(rushFromCoverName, sizeof(rushFromCoverName), "ConditionalNode - %s", "Rush From Cover");
    FixedString temporaryName5;
    BSFixedString_operator_assign_2(&conditionNode2->name, BSFixedString_ctor_char(&temporaryName5, rushFromCoverName));
    BSFixedString_dtor(&temporaryName5);
    CombatBehaviorTreeNode_AddChild(conditionNode2, rushFromCoverNode);
    TreeBranch rushFromCoverBranch;
    CombatBehaviorTree_AddNode(&rushFromCoverBranch, "Rush From Cover", rushFromCoverNode);
    TreeNode* advanceCoverNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_vftable;
        advanceCoverNode = storage;
    } else {
        advanceCoverNode = 0;
    }
    TreeNode* fallbackSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        fallbackSelectorNode = storage;
    } else {
        fallbackSelectorNode = 0;
    }
    ComputedValueNode<float>* advanceRushSelectorNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = fallbackSelectorNode;
        storage->evaluate = CombatBehaviorContextCover_CalcCoverAdvanceChance;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;
        advanceRushSelectorNode = storage;
    } else {
        advanceRushSelectorNode = 0;
    }
    FixedString temporaryName6;
    BSFixedString_operator_assign_2(&fallbackSelectorNode->name, BSFixedString_ctor_char(&temporaryName6, "Advance/Rush Selector"));
    BSFixedString_dtor(&temporaryName6);
    char advanceRushSelectorName[260];
    FormatTextBuffer(advanceRushSelectorName, sizeof(advanceRushSelectorName), "ValueNode - %s", "Advance/Rush Selector");
    TreeBranch advanceRushSelectorBranch;
    CombatBehaviorTree_AddNode(&advanceRushSelectorBranch, advanceRushSelectorName, advanceRushSelectorNode);
    TreeNode* coverFlankNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_vftable;
        coverFlankNode = storage;
    } else {
        coverFlankNode = 0;
    }
    ComputedValueNode<float>* flankCoverNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = coverFlankNode;
        storage->evaluate = CombatBehaviorContextCover_CalcCoverFlankChance;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;
        flankCoverNode = storage;
    } else {
        flankCoverNode = 0;
    }
    FixedString temporaryName7;
    BSFixedString_operator_assign_2(&coverFlankNode->name, BSFixedString_ctor_char(&temporaryName7, "Flank Cover"));
    BSFixedString_dtor(&temporaryName7);
    char flankCoverName[260];
    FormatTextBuffer(flankCoverName, sizeof(flankCoverName), "ValueNode - %s", "Flank Cover");
    TreeBranch flankCoverBranch;
    CombatBehaviorTree_AddNode(&flankCoverBranch, flankCoverName, flankCoverNode);
    TreeNode* coverPairedRushNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_vftable;
        coverPairedRushNode = storage;
    } else {
        coverPairedRushNode = 0;
    }
    ComputedValueNode<float>* pairedRushNode;
    if (ComputedValueNode<float>* storage = AllocateNode<ComputedValueNode<float>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = coverPairedRushNode;
        storage->evaluate = CombatBehaviorContextCover_CalcCoverPairedRushChance;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;
        pairedRushNode = storage;
    } else {
        pairedRushNode = 0;
    }
    FixedString temporaryName8;
    BSFixedString_operator_assign_2(&coverPairedRushNode->name, BSFixedString_ctor_char(&temporaryName8, "Paired Rush"));
    BSFixedString_dtor(&temporaryName8);
    char pairedRushName[260];
    FormatTextBuffer(pairedRushName, sizeof(pairedRushName), "ValueNode - %s", "Paired Rush");
    TreeBranch pairedRushBranch;
    CombatBehaviorTree_AddNode(&pairedRushBranch, pairedRushName, pairedRushNode);
    TreeNode* moveInCoverChanceSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_RandomChanceChildSelector;
        moveInCoverChanceSelectorNode = storage;
    } else {
        moveInCoverChanceSelectorNode = 0;
    }
    TreeNode* moveInCoverSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        moveInCoverSelectorNode = storage;
    } else {
        moveInCoverSelectorNode = 0;
    }
    TreeNode* changeDirectionNode2;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_vftable;
        changeDirectionNode2 = storage;
    } else {
        changeDirectionNode2 = 0;
    }
    TreeNode* ignoreChangeDirectionFailureNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_vftable;
        ignoreChangeDirectionFailureNode = storage;
    } else {
        ignoreChangeDirectionFailureNode = 0;
    }
    TreeNode* childSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;
        childSelectorNode = storage;
    } else {
        childSelectorNode = 0;
    }
    ComputedValueNode<bool>* checkShouldMoveInCoverNode;
    if (ComputedValueNode<bool>* storage = AllocateNode<ComputedValueNode<bool>>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = childSelectorNode;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextCover_bool;
        storage->evaluate = CombatBehaviorContextCover_ShouldMoveInCover;
        checkShouldMoveInCoverNode = storage;
    } else {
        checkShouldMoveInCoverNode = 0;
    }
    FixedString temporaryName9;
    BSFixedString_operator_assign_2(&childSelectorNode->name, BSFixedString_ctor_char(&temporaryName9, "Check Should Move In Cover"));
    BSFixedString_dtor(&temporaryName9);
    char checkShouldMoveInCoverName[260];
    FormatTextBuffer(checkShouldMoveInCoverName, sizeof(checkShouldMoveInCoverName), "ValueNode - %s", "Check Should Move In Cover");
    TreeBranch checkShouldMoveInCoverBranch;
    CombatBehaviorTree_AddNode(&checkShouldMoveInCoverBranch, checkShouldMoveInCoverName, checkShouldMoveInCoverNode);
    PredicateNode* updateCoverLocationDataNode;
    if (PredicateNode* storage = AllocateNode<PredicateNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextCover;
        storage->predicate = CombatBehaviorContextCover_UpdateCoverLocationData;
        updateCoverLocationDataNode = storage;
    } else {
        updateCoverLocationDataNode = 0;
    }
    TreeNode* moveInCoverSequenceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        moveInCoverSequenceNode = storage;
    } else {
        moveInCoverSequenceNode = 0;
    }
    TreeBranch changeDirectionBranch;
    TreeBranch* changeDirectionBranchResult = CombatBehaviorTree_AddNode(&changeDirectionBranch, "Change Direction", changeDirectionNode);
    TreeBranch advanceCoverBranch;
    TreeBranch* advanceCoverBranchResult = CombatBehaviorTree_AddNode(&advanceCoverBranch, "Advance Cover", advanceCoverNode);
    TreeBranch* advanceCoverBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(advanceCoverBranchResult, &rushFromCoverBranch);
    TreeBranch* advanceRushSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(&advanceRushSelectorBranch, advanceCoverBranchTree);
    TreeBranch* pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(&pairedRushBranch, &flankCoverBranch);
    pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(pairedRushBranchTree, advanceRushSelectorBranchTree);
    pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(pairedRushBranchTree, &changeCoverStanceBranch);
    pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(pairedRushBranchTree, &changeCoverPositionBranch);
    pairedRushBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(pairedRushBranchTree, &changeCoverBranch);
    TreeBranch moveInCoverChanceSelectorBranch;
    TreeBranch* moveInCoverChanceSelectorBranchResult = CombatBehaviorTree_AddNode(&moveInCoverChanceSelectorBranch, "Move In Cover Chance Selector", moveInCoverChanceSelectorNode);
    TreeBranch* moveInCoverChanceSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(moveInCoverChanceSelectorBranchResult, pairedRushBranchTree);
    moveInCoverChanceSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(moveInCoverChanceSelectorBranchTree, changeDirectionBranchResult);
    moveInCoverChanceSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(moveInCoverChanceSelectorBranchTree, &forceSuccessBranch);
    TreeBranch moveInCoverSelectorBranch;
    TreeBranch* moveInCoverSelectorBranchResult = CombatBehaviorTree_AddNode(&moveInCoverSelectorBranch, "Move In Cover Selector", moveInCoverSelectorNode);
    TreeBranch* moveInCoverSelectorBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(moveInCoverSelectorBranchResult, moveInCoverChanceSelectorBranchTree);
    TreeBranch changeDirectionBranch2;
    TreeBranch* changeDirectionBranch2Result = CombatBehaviorTree_AddNode(&changeDirectionBranch2, "Change Direction", changeDirectionNode2);
    TreeBranch ignoreChangeDirectionFailureBranch;
    TreeBranch* ignoreChangeDirectionFailureBranchResult = CombatBehaviorTree_AddNode(&ignoreChangeDirectionFailureBranch, "Ignore Change Direction Failure", ignoreChangeDirectionFailureNode);
    TreeBranch* ignoreChangeDirectionFailureBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(ignoreChangeDirectionFailureBranchResult, changeDirectionBranch2Result);
    ignoreChangeDirectionFailureBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(ignoreChangeDirectionFailureBranchTree, moveInCoverSelectorBranchTree);
    TreeBranch* checkShouldMoveInCoverBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(&checkShouldMoveInCoverBranch, ignoreChangeDirectionFailureBranchTree);
    TreeBranch updateCoverLocationDataBranch;
    TreeBranch* updateCoverLocationDataBranchResult = CombatBehaviorTree_AddNode(&updateCoverLocationDataBranch, "Update Cover Location Data", updateCoverLocationDataNode);
    TreeBranch* updateCoverLocationDataBranchTree = CombatBehaviorTree_TreeBuilder_operator_comma(updateCoverLocationDataBranchResult, checkShouldMoveInCoverBranchTree);
    TreeBranch moveInCoverSequenceBranch;
    TreeBranch* moveInCoverSequenceBranchResult = CombatBehaviorTree_AddNode(&moveInCoverSequenceBranch, "Move In Cover Sequence", moveInCoverSequenceNode);
    TreeBranch* moveInCoverSequenceBranchTree = CombatBehaviorTree_TreeBuilder_operator_index(moveInCoverSequenceBranchResult, updateCoverLocationDataBranchTree);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(moveInCoverSequenceBranchTree);
    CombatBehaviorTree_CreateTree(tree, root);
    moveInCoverSequenceBranch.Release();
    updateCoverLocationDataBranch.Release();
    checkShouldMoveInCoverBranch.Release();
    ignoreChangeDirectionFailureBranch.Release();
    changeDirectionBranch2.Release();
    moveInCoverSelectorBranch.Release();
    moveInCoverChanceSelectorBranch.Release();
    pairedRushBranch.Release();
    flankCoverBranch.Release();
    advanceRushSelectorBranch.Release();
    advanceCoverBranch.Release();
    rushFromCoverBranch.Release();
    changeCoverStanceBranch.Release();
    changeCoverPositionBranch.Release();
    changeCoverBranch.Release();
    changeDirectionBranch.Release();
    forceSuccessBranch.Release();
}
}   // namespace ns_CombatBehaviorMoveInCover_Initialize

// @f4 0x1411c4630  game/ai/combat/CombatBehaviorUseCover.cpp:640
namespace ns_CombatBehaviorUseCover_lambda_06d5158c_operator_call {
// The weapon, equipped-item and lambda types have no shared header yet; minimal local layouts follow.

class TESObjectWEAP
{
public:
    struct InstanceData
    {
        uint8_t pad000[0x110];
        union { uint32_t flags; struct { uint32_t uiLowFlags : 3; uint32_t bFlag08 : 1; } bits; };  // +0x110
    };

    float GetShotsPerSecond(const InstanceData* apInstanceData) const;

    uint8_t pad000[0x198];
    InstanceData weaponData;  // +0x198
};

struct EquippedWeaponData
{
    uint8_t pad00[0x18];
    uint32_t ammoCount;  // +0x18
};

class BGSEquipSlot;
struct EquippedItem
{
    TESObjectWEAP* pObject;                      // +0x00
    TESObjectWEAP::InstanceData* pInstanceData;  // +0x08
    BGSEquipSlot* pEquipSlot;                            // +0x10
    uint32_t equipIndex;                         // +0x18
    EquippedWeaponData* pData;                   // +0x20
};

extern SettingT<GameSettingCollection> iCombatCoverBlindFireMinClipCount;
extern SettingT<GameSettingCollection> fCombatCoverBlindFireMinRateOfFire;

class lambda_06d5158cdce3d907b2f71d3ced7576c3
{
public:
    int operator()(const EquippedItem& arEquippedWeapon) const;

    bool* pbCanBlindFire;
};

// src: PC_PDB_2019 0x1411c4630
int lambda_06d5158cdce3d907b2f71d3ced7576c3::operator()(const EquippedItem& arEquippedWeapon) const
{
    float fMinRate;
    *pbCanBlindFire = arEquippedWeapon.pData->ammoCount > (uint32_t)iCombatCoverBlindFireMinClipCount.uValue.i
        && !(arEquippedWeapon.pInstanceData ? (bool)arEquippedWeapon.pInstanceData->bits.bFlag08 : (bool)arEquippedWeapon.pObject->weaponData.bits.bFlag08)
        && (fMinRate = fCombatCoverBlindFireMinRateOfFire.uValue.f,
            arEquippedWeapon.pObject->GetShotsPerSecond(arEquippedWeapon.pInstanceData) > fMinRate);
    return *pbCanBlindFire == false;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_06d5158c_operator_call

// @f4 0x1411c4730  game/ai/combat/CombatBehaviorUseCover.cpp:1252
namespace ns_CombatPathingGoalPolicyFindFlankCover_CheckAngle {
// Direction of the vector (x, y) as an angle in [0, 2*pi).  src: reasoned name
extern "C" float NiPoint3_GetZAngleFromVector(float* direction);

// Shortest angular difference between two angles, in radians.  src: reasoned name
extern "C" float GetAngleDelta_BGSProcedureActivate(float angleA, float angleB);

// The two limits multiplied into the comparison threshold.  src: reasoned name
extern "C" const float fCombatCoverFlankTargetAimAngle_uValue_str;
extern "C" const float DEG_1_CombatBehaviorUseCover;


// The placed object the test runs against.  src: reasoned name
struct CombatCoverSearch {
    char pad4c[0x4c];
    float x;  // +0x4c
    float y;  // +0x50
    float z;  // +0x54
};

// The holder: the tested object and a reference angle.  src: reasoned name
struct CombatPathingGoalPolicyFindFlankCover {
    char pad08[0x08];
    CombatCoverSearch* spCoverSearch;  // +0x08
    float fThreatHeading;          // +0x10
    bool CheckAngle(const NiPoint3& point) const;
};

// True when the point lies outside the tested object's angular limit.
bool CombatPathingGoalPolicyFindFlankCover::CheckAngle(const NiPoint3& arLocation) const
{
    CombatCoverSearch* object = spCoverSearch;

    NiPoint3 vec(arLocation.x - object->x,
                     arLocation.y - object->y,
                     arLocation.z - object->z);

    float direction = NiPoint3_GetZAngleFromVector(&vec.x);
    float difference = GetAngleDelta_BGSProcedureActivate(direction, fThreatHeading);
    float magnitude = difference < 0.0f ? -difference : difference;

    return magnitude > DEG_1_CombatBehaviorUseCover * fCombatCoverFlankTargetAimAngle_uValue_str;
}
}   // namespace ns_CombatPathingGoalPolicyFindFlankCover_CheckAngle

// @f4 0x1411c47b0  game/ai/combat/CombatBehaviorUseCover.cpp:1264
namespace ns_CombatPathingGoalPolicyFindFlankCover_IsGoal {
extern uint64_t CombatPathingGoalPolicyFindCover_IsGoal(uint64_t, uint64_t);
extern uint64_t CombatPathingGoalPolicyFindFlankCover_CheckAngle(uint64_t, uint64_t);

uint64_t CombatPathingGoalPolicyFindFlankCover_IsGoal(uint64_t self,int64_t arNode)
{
  char checkAngle;
  uint64_t goal;

  if (*(char *)(arNode + 0x26) != '\x01') {
    checkAngle = (char)(CombatPathingGoalPolicyFindFlankCover_CheckAngle((uint64_t)(self), (uint64_t)(arNode + 0x10)));
    if (checkAngle == '\0') {
      return CombatPathingGoalPolicy::NONE;
    }
  }
  goal = CombatPathingGoalPolicyFindCover_IsGoal((uint64_t)(self), (uint64_t)(arNode));
  return goal;
}
}   // namespace ns_CombatPathingGoalPolicyFindFlankCover_IsGoal

// @f4 0x1411c4800  game/ai/combat/CombatBehaviorUseCover.cpp:1274
namespace ns_CombatPathingGoalPolicyFindFlankCover_SaveGame {
uint64_t CombatPathingGoalPolicyFindCover_SaveGame();
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatPathingGoalPolicyFindFlankCover_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    CombatPathingGoalPolicyFindCover_SaveGame();
    const float value261 = *reinterpret_cast<const float*>(self + 0x10);
    const uint32_t value311 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint32_t value371 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x10);
    if (!((value311 + 4) <= value371)) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, (value311 + 4));
    }
    const uint32_t value521 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(apSaveGameBuffer + 0x8);
    *reinterpret_cast<float*>(static_cast<uint64_t>(value521) + value551) = value261;
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer + 0x14) = (value311 + 4);
    return value551;
}
}   // namespace ns_CombatPathingGoalPolicyFindFlankCover_SaveGame

// @f4 0x1411c4860  game/ai/combat/CombatBehaviorUseCover.cpp:1283
namespace ns_CombatPathingGoalPolicyFindFlankCover_LoadGame {
struct CombatPathingGoalPolicyFindFlankCover;

struct CombatPathingGoalPolicyFindFlankCover
{
	char pad00[0x10];
	Member10_Object k10;
    void LoadGame(unsigned __int64 auiArg1);
};

void CombatPathingGoalPolicyFindCover_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatPathingGoalPolicyFindFlankCover::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	CombatPathingGoalPolicyFindCover_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k10, 4, 4);
}
}   // namespace ns_CombatPathingGoalPolicyFindFlankCover_LoadGame

// @f4 0x1411c48c0  game/ai/combat/CombatBehaviorUseCover.cpp:1316
namespace ns_CombatBehaviorUseCover_lambda_8843e561_operator_call {
struct PositionedObject
{
    std::aligned_storage<0xd0, 8>::type referenceState;
    Point3 position;
};

struct OriginReference
{
    void* owner;
    const PositionedObject* origin;
};

extern float fCombatCoverFlankTargetAimCone_uValue_str;
extern float DEG_1_CombatBehaviorUseCover;

bool Actor_IsPointInAimCone(const PositionedObject* origin, const Point3* point, float range);

struct RangeCountVisitor
{
    const OriginReference* reference;
    uint32_t* count;
    unsigned int CombatBehaviorUseCover_lambda_8843e561_operator_call(const PositionedObject& candidate) const;
};

unsigned int RangeCountVisitor::CombatBehaviorUseCover_lambda_8843e561_operator_call(const PositionedObject& apMember) const
{
    const OriginReference* context = reference;
    const float distanceScale = DEG_1_CombatBehaviorUseCover;
    const PositionedObject* origin = context->origin;
    const Point3& position = apMember.position;
    if (Actor_IsPointInAimCone(origin, &position, distanceScale * fCombatCoverFlankTargetAimCone_uValue_str))
    {
        ++*count;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_8843e561_operator_call

// @f4 0x1411c4920  game/ai/combat/CombatBehaviorUseCover.cpp:2089
namespace ns_CombatBehaviorUseCover_lambda_64589acd_operator_call {
// Evaluates the value for the given key.  src: traced callee
extern "C" float Actor_GetAmmoClipPercentage(void* pObject, int iKey);

// The comparison threshold.  src: data in the executable (0.75f)
extern "C" const float fCombatCoverWaitReloadClipPercentage_uValue_str;

// The key object.  src: reasoned name
struct Key {
    uint8_t m_pad00[0x18];
    int32_t m_iField18;   // +0x18
};

// The inner object providing the evaluation target.  src: reasoned name
struct Inner {
    void* m_pad00;
    void* m_pField08;   // +0x08
};

// The outer object.  src: reasoned name
struct Self {
    Inner* m_pField00;   // +0x00
};

// Reports whether the evaluated value reaches the threshold.
// src: reasoned name
//
// Keeping the threshold in a local holds it in xmm6 across the call, and the
// int return makes cl zero eax before the `setbe`.
int CombatBehaviorUseCover_lambda_64589acd_operator_call(Self* self, Key* arEquippedWeapon)
{
    float fThreshold = fCombatCoverWaitReloadClipPercentage_uValue_str;
    void* pTarget = self->m_pField00->m_pField08;

    float fValue = Actor_GetAmmoClipPercentage(pTarget, arEquippedWeapon->m_iField18);

    return !(fValue < fThreshold);
}
}   // namespace ns_CombatBehaviorUseCover_lambda_64589acd_operator_call

// @f4 0x1411c4970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorUseCover_lambda_8ffdb72e_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorUseCover_lambda_8ffdb72e_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_8ffdb72e_operator_call

// @f4 0x1411c49f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorUseCover_lambda_16c30d48_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorUseCover_lambda_16c30d48_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_16c30d48_operator_call

// @f4 0x1411c4a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorUseCover_lambda_efde1f3b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorUseCover_lambda_efde1f3b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_efde1f3b_operator_call

// @f4 0x1411c4aa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorUseCover_lambda_efde1f3b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool CombatBehaviorUseCover_lambda_efde1f3b_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_efde1f3b_helper_func_cdecl

// @f4 0x1411c4af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorUseCover_lambda_c47b23b5_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorUseCover_lambda_c47b23b5_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_c47b23b5_operator_call

// @f4 0x1411c4b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorUseCover_lambda_c47b23b5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorUseCover_lambda_c47b23b5_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_c47b23b5_helper_func_cdecl

// @f4 0x1411c4be0  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorUseCover_lambda_75ca4eea_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t CombatBehaviorUseCover_lambda_75ca4eea_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_75ca4eea_operator_call

// @f4 0x1411c4c20  game/ai/AIProcess.h:1453
namespace ns_CombatBehaviorUseCover_lambda_bdea5f77_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatBehaviorUseCover_lambda_bdea5f77_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_bdea5f77_operator_call

// @f4 0x1411c4cc0  game/ai/AIProcess.h:1453
namespace ns_CombatBehaviorUseCover_lambda_580d7e7f_operator_call {
// The threshold the measured value is compared against.  src: data in the executable
extern "C" float fCombatCoverWaitReloadClipPercentage_uValue_str;

// Measures the value for the given id.  src: traced callee
extern "C" float Actor_GetAmmoClipPercentage(void* pObject, uint32_t uId);

// The innermost object holding the measured field.  src: reasoned name
struct MeasureTarget {
    uint8_t m_pad00[8];
    void* m_pField08;   // +0x08
};

// The middle object.  src: reasoned name
struct MeasureOwner {
    MeasureTarget* m_pField00;   // +0x00
};

// The object passed to the function.  src: reasoned name
struct MeasureSelf {
    MeasureOwner* m_pField00;   // +0x00
};

// The argument record.  src: reasoned name
struct MeasureArg {
    uint8_t m_pad00[0x18];
    uint32_t m_uField18;   // +0x18
};

// Returns 1 when the measured value reaches the threshold, 0 otherwise.
// src: reasoned name
int CombatBehaviorUseCover_lambda_580d7e7f_operator_call(MeasureSelf* self, MeasureArg* arEquippedItem)
{
    float fThreshold = fCombatCoverWaitReloadClipPercentage_uValue_str;
    float fValue = Actor_GetAmmoClipPercentage(self->m_pField00->m_pField00->m_pField08,
                                 arEquippedItem->m_uField18);
    return !(fValue < fThreshold);
}
}   // namespace ns_CombatBehaviorUseCover_lambda_580d7e7f_operator_call

// @f4 0x1411c4d20  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorUseCover_lambda_e0849816_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t CombatBehaviorUseCover_lambda_e0849816_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatBehaviorUseCover_lambda_e0849816_operator_call

// @f4 0x1411c4e20  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorUseCover_lambda_1639204b_operator_call {
struct ActorHolder { void* pad; Actor* pActor; };
struct ItemData { uint8_t pad[0x1a]; uint8_t type; };
struct ItemRef { ItemData* pItem; uint8_t pad[0x10]; BGSEquipIndex equipIndex; };
struct Lambda {
    const uint8_t* pType;
    ActorHolder*** ppHolder;
};
extern float fCombatCoverWaitReloadClipPercentage_uValue_str;
int CombatBehaviorUseCover_lambda_1639204b_operator_call(const Lambda* self, const ItemRef* arEquippedItem)
{
    ItemData* item = arEquippedItem->pItem;
    if (item->type == *self->pType) {
        float limit = fCombatCoverWaitReloadClipPercentage_uValue_str;
        Actor* actor = (**self->ppHolder)->pActor;
        float pct = actor->GetAmmoClipPercentage(arEquippedItem->equipIndex);
        return !(limit > pct);
    }
    return true;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_1639204b_operator_call

// @f4 0x1411c4e90  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorUseCover_lambda_e359574c_operator_call {
struct NiRefObject {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            unk08();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    LocalReference* pointer;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, LocalReference** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411c4e90
int CombatBehaviorUseCover_lambda_e359574c_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_e359574c_operator_call

// @f4 0x1411c4f60  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorUseCover_lambda_4259d04d_operator_call {
struct LocalReference;
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            unk08();
    }

    long m_uiRefCount;
};

struct ReferenceCopy {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    ReferenceCopy* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,LocalReference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, ReferenceCopy* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((LocalReference*)(reference), PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411c4f60
int CombatBehaviorUseCover_lambda_4259d04d_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (LocalReference**)((Reference**)&sppartner.pointer));

    ReferenceCopy* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorUseCover_lambda_4259d04d_operator_call

// @f4 0x1411c5190  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextCover {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1411c5190
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Expression.Function)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextCover

// @f4 0x1411c51f0  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextCover {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1411c51f0
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Function)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextCover

// @f4 0x1411c5470  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorUseCover {
class CombatBehaviorTreeNode;
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatCoverLocation;
class CombatBehaviorContextCover
{
public:
    CombatCoverLocation* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};

class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;        // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiSize;         // 0x0C
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = CombatBehaviorController_pCurrentThread;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    Expr kExpression;   // 0x00
};

template <class E>
class CombatBehaviorExpression;

template <class Expr, class Op>
class CombatBehaviorExpression<CombatBehaviorUnaryExpression<Expr, Op> >
{
public:
    template <class T>
    operator T() const;

    CombatBehaviorUnaryExpression<Expr, Op> kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> CoverMemberFunc;

// Negates the cover context member function result.
// src: PC_PDB_2019 0x1411c5470
template <>
template <>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<CoverMemberFunc, OpNot> >::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextCover>()->*kExpression.kExpression.pFunc)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorUseCover

// @f4 0x1411c5570  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorContextCover {
class CombatBehaviorThread;

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatCoverLocation;
class CombatBehaviorContextCover
{
public:
    CombatCoverLocation* pVtable;   // 0x00
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One frame of the behaviour thread: the node and the offset of its context on the byte stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiStackOffset;                // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
    const CombatBehaviorStackFrame* GetData() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const CombatBehaviorStackFrame*>(local) : static_cast<const CombatBehaviorStackFrame*>(heap);
    }
};


class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint32_t uiStackIndex;           // 0x08

        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiStackIndex].uiStackOffset);
        }
    };

    // The context object of the current thread's context frame.
    template <class T>
    static T* GetCurrentContext()
    {
        CombatBehaviorThread* pCurrent = CombatBehaviorController_pCurrentThread;
        ObjectPtr kContext = pCurrent->ContextPtr;
        return kContext.Get<T>();
    }

    CombatBehaviorStack Stack;                       // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;                        // 0x120
    ObjectPtr ContextPtr;                            // 0x128
};

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    bool operator()() const { return (CombatBehaviorThread::GetCurrentContext<Context>()->*pFunc)(); }

    Func pFunc;   // 0x00
};

struct OpNot
{
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
public:
    template <class T>
    operator T() const;

    Expr kExpression;   // 0x00
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> CoverMemberFunc;

// Negates the search context member function's result.
// src: PC_PDB_2019 0x1411c5570
template <>
template <>
CombatBehaviorUnaryExpression<CoverMemberFunc, OpNot>::operator bool() const
{
    return !(CombatBehaviorThread::GetCurrentContext<CombatBehaviorContextCover>()->*kExpression.pFunc)();
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorContextCover

// @f4 0x1411c55d0  game/ai/combat/CombatBehaviorExpression.h:69
namespace ns_CombatBehaviorExpression_operator_cast_float_CombatBehaviorMemberFunc {
struct ValueField
{
    float value;
    uint8_t unknown004[4];
};

struct Value
{
    uint64_t unknown000;
    ValueField value008;
};

Value* CombatBehaviorExpression_operator_cast_float(Value* object, Value* output, const float* arValue1)
{
    Value result;
    result.unknown000 = object->unknown000;
    result.value008.value = *arValue1;
    output->unknown000 = result.unknown000;
    output->value008 = result.value008;
    return output;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_float_CombatBehaviorMemberFunc

// @f4 0x1411c5600  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextCover {
BSFixedString* BSFixedString_ctor_char(BSFixedString* str, const char* text);              // BSFixedString(const char*)
BSFixedString* BSFixedString_operator_assign_2(BSFixedString* str, const BSFixedString* other);    // BSFixedString::operator=
void BSFixedString_dtor(BSFixedString* str);                                           // ~BSFixedString
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);            // sprintf_s

struct CombatBehaviorConditionalNode {
    void* vtable;        // 00
    BSFixedString name;  // 08
};

CombatBehaviorConditionalNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover(void* parent, bool attach);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorConditionalNode* node, void* condition);

class CombatBehaviorTreeBuilder {
public:
    CombatBehaviorTreeBuilder* AddConditionalNode(const char* name, void* parent, void* condition);
};

void CombatBehaviorTree_AddNode(CombatBehaviorTreeBuilder* builder, const char* name, void* condition);

// src: STRING "ConditionalNode - %s" (creates a named conditional node and registers it with the builder)
CombatBehaviorTreeBuilder* CombatBehaviorTreeBuilder::AddConditionalNode(const char* apName, void* arCondition,
                                                                                         void* apNode)
{
    CombatBehaviorConditionalNode* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover(arCondition, true);
    char pname[260];
    BSsprintf_char_uint64(pname, sizeof(pname), "ConditionalNode - %s", apName);
    BSFixedString nodeName;
    BSFixedString_operator_assign_2(&node->name, BSFixedString_ctor_char(&nodeName, pname));
    BSFixedString_dtor(&nodeName);
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(this, apName, apNode);
    return this;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextCover

// @f4 0x1411c58c0  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextCover {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextCover_bool(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorContextCover(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextCover_bool(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextCover

// @f4 0x1411c58e0  game/ai/combat/CombatBehaviorTree.h:75
namespace ns_CombatBehaviorTree_AddValueNodeF_CombatBehaviorMemberFunc {
void CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorContextCover(void* apThis);

void* CombatBehaviorTree_AddValueNodeF_CombatBehaviorMemberFunc(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorContextCover(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeF_CombatBehaviorMemberFunc

// @f4 0x1411c5900  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextCover_bool {
struct Allocator {
    uint32_t state;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextCover_bool;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextCover_bool(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextCover_bool;
        memory->field_28 = apNode;
        memory->field_30 = *arValue;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_2(&apNode->field_08, BSFixedString_ctor_char(&string, apName));
    BSFixedString_dtor(&string);
    char pname[0x104];
    BSsprintf_char_uint64(pname, 0x104, "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextCover_bool

// @f4 0x1411c59f0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorContextCover {
struct Allocator {
    uint32_t state;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorContextCover(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;
        memory->field_28 = apNode;
        memory->field_30 = *arValue;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_2(&apNode->field_08, BSFixedString_ctor_char(&string, apName));
    BSFixedString_dtor(&string);
    char pname[0x104];
    BSsprintf_char_uint64(pname, 0x104, "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorContextCover

// @f4 0x1411c5ae0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_RandomChoiceChildSelector {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* CombatBehaviorStack_Allocate_RandomChoiceChildSelector(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    CombatBehaviorStack_CheckBuffer(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace ns_CombatBehaviorStack_Allocate_RandomChoiceChildSelector

// @f4 0x1411c5b30  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A selector that falls back to another child when one fails.  src: RTTI (name); layout src: reasoned
// Picks which child of a node runs next.  src: modding community (Buffout 4 PDB)
class RandomChanceChildSelector {
};

template <class Selector>
class CombatBehaviorFallbackSelector : public Selector {
public:
    CombatBehaviorFallbackSelector() : count(0), child(0xFFFFFFFF) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint8_t unset[4];  // src: reasoned (not set by the constructor)
    uint32_t count;
    uint32_t child;
};

// Makes room for a CombatBehaviorFallbackSelector<RandomChanceChildSelector> on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFallbackSelector<RandomChanceChildSelector>) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorFallbackSelector<RandomChanceChildSelector>;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411c5b90  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAttackFromCover {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_CombatActorHitEvent(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorAttackFromCover(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest((static_cast<uint64_t>(value3) + value7) + 0x1);
    CombatBehaviorEventSink_ctor_CombatActorHitEvent((static_cast<uint64_t>(value3) + value7) + 0x2);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAttackFromCover

// @f4 0x1411c5c10  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBlindFireFromCover {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_CombatActorHitEvent(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorBlindFireFromCover(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest((static_cast<uint64_t>(value3) + value7) + 0x1);
    CombatBehaviorEventSink_ctor_CombatActorHitEvent((static_cast<uint64_t>(value3) + value7) + 0x2);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBlindFireFromCover

// @f4 0x1411c5c90  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverDirection {
// CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverDirection: appends a new 8-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX) {}

    float unknown00;
    float unknown04;
};

struct CombatBehaviorStack;

struct RecordHandle
{
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverDirection();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

RecordHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverDirection()
{
    uint32_t newSize = uiSize + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, uiSize };
    uiSize = newSize;
    new (pBuffer + handle.offset) Record;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverDirection

// @f4 0x1411c5cf0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverPosition {
// src: reasoned (a 32-byte record placed in the buffer)
struct Record
{
    Record() : unk00(NULL), unk08(NULL), minA(-FLT_MAX), minB(-FLT_MAX) {}

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    uint32_t unk10;
    float    minA;  // 0x14
    float    minB;  // 0x18
    uint32_t unk1C;
};

struct CombatBehaviorStack;

// src: reasoned (a buffer and an offset into it)
struct BufferHandle
{
    BufferHandle(CombatBehaviorStack* b, uint32_t o) : buffer(b), offset(o) {}

    CombatBehaviorStack* buffer; // 0x00
    uint32_t          offset; // 0x08
};

// src: reasoned (a growable byte buffer)
struct CombatBehaviorStack
{
    BufferHandle CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverPosition();
    void                   CombatBehaviorStack_CheckBuffer(uint32_t size); // grows the buffer

    uint8_t* pBuffer;     // 0x00
    uint32_t uiBufferSize; // 0x08
    uint32_t uiSize;     // 0x0C
};

// Appends a new record to the buffer and returns its handle.
BufferHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverPosition()
{
    uint32_t newSize = uiSize + 0x20;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = uiSize;
    BufferHandle handle(this, offset);
    uiSize = newSize;
    new (pBuffer + offset) Record();
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverPosition

// @f4 0x1411c5d50  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverStance {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverStance(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    CombatBehaviorStack_CheckBuffer(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeCoverStance

// @f4 0x1411c5da0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextCover {
extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatStaticBlackboard_ctor_CombatBehaviorContextCover(void* self);

struct Cls {
    void* data;
    uint8_t unk08[4];
    uint32_t offset;
};

struct Node {
    void* unk00;
    void* unk08;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    uint16_t unk20;
    uint8_t unk22;
};

extern "C" void* CombatBehaviorStack_Allocate_CombatBehaviorContextCover(Cls* self, void* out)
{
    void* arr = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
    uint32_t size = (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arr) + 0x18) + 3) & 0xfffffffc;
    size = (size + 0x28) & 0xfffffffc;
    size += self->offset;
    CombatBehaviorStack_CheckBuffer(self, size);
    uint32_t old = self->offset;
    self->offset = size;
    *reinterpret_cast<Cls**>(out) = self;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(out) + 8) = old;
    Node* node = reinterpret_cast<Node*>(
        reinterpret_cast<uint8_t*>(self->data) + old);
    if (node != nullptr) {
        CombatStaticBlackboard_ctor_CombatBehaviorContextCover(node);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        node->unk10 = -3.402823466e38f;
        node->unk14 = -3.402823466e38f;
        node->unk00 = nullptr;
        node->unk18 = -3.402823466e38f;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        node->unk08 = nullptr;
        node->unk1c = -3.402823466e38f;
        node->unk20 = 0;
        node->unk22 = 0;
    }
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextCover

// @f4 0x1411c5e30  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCoverAdvance {
// A 0x38-byte record kept inside a growable byte buffer.
struct Record
{
    Record()
        : unk00(0), unk08(0), unk10(0), unk18(0), unk28(-3.402823466e+38f), unk2C(-3.402823466e+38f), unk30(-1.0f)
    {
        void** slot = &unk20;
        *slot = 0;
    }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    float unk28;
    float unk2C;
    float unk30;
};

struct CombatBehaviorStack;

// A record's position: the buffer and the byte offset into it.
struct RecordHandle
{
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t size);
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorCoverAdvance();
};

// Appends a default-constructed record and returns where it lives.
RecordHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorCoverAdvance()
{
    uint32_t newSize = uiSize + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle;
    handle.buffer = this;
    handle.offset = uiSize;
    uiSize = newSize;
    new (pBuffer + handle.offset) Record();
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCoverAdvance

// @f4 0x1411c5eb0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCoverFlank {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that flanks from cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCoverFlank {
public:
    CombatBehaviorCoverFlank() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorCoverFlank::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorCoverFlank_Enter();
    void Enter() { CombatBehaviorCoverFlank_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
};

// Makes room for a CombatBehaviorCoverFlank on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCoverFlank>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCoverFlank) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCoverFlank;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCoverFlank

// @f4 0x1411c5f30  game/ai/combat/CombatBehaviorStack.inl:74
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    RangeStreamRef AppendEntry();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}

// @f4 0x1411c5f90  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCoverRush {
// CombatBehaviorStack_Allocate_CombatBehaviorCoverRush: appends a new 24-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two null pointers and two floats at the lowest finite value) and returns a handle of the buffer and the record's
// offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(0), unknown08(0), unknown10(-FLT_MAX), unknown14(-FLT_MAX) {}

    void* unknown00;
    void* unknown08;
    float unknown10;
    float unknown14;
};

struct CombatBehaviorStack;

struct RecordHandle
{
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorCoverRush();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

RecordHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorCoverRush()
{
    uint32_t newSize = uiSize + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, uiSize };
    uiSize = newSize;
    new (pBuffer + handle.offset) Record;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCoverRush

// @f4 0x1411c5ff0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindCover {
// The 0x38-byte record appended to the stack's data block: five pointer slots,
// two running minima and a weight.
struct Data {
    void* p[5];
    float minA;
    float minB;
    float weight;
    char pad[4];
    Data() throw()
    {
        minA = -3.402823466e+38f;
        minB = -3.402823466e+38f;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        weight = -1.0f;
        p[4] = 0;
    }
};

struct CombatBehaviorStack;
struct Ref { CombatBehaviorStack* stack; unsigned int offset; };

struct CombatBehaviorStack {
    char* pBuffer;
    char pad[4];
    unsigned int uiSize;
    void CombatBehaviorStack_CheckBuffer(unsigned int newSize);
    Ref CombatBehaviorStack_Allocate_CombatBehaviorFindCover();
};

Ref CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorFindCover()
{
    unsigned int newSize = uiSize + sizeof(Data);
    CombatBehaviorStack_CheckBuffer(newSize);
    Ref r;
    unsigned int off = uiSize;
    r.stack = this;
    r.offset = off;
    uiSize = newSize;
    new (pBuffer + off) Data;
    return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindCover

// @f4 0x1411c6070  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindCover_SettingT {
struct CombatBehaviorStack;

struct BlockRef {
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t size);

struct RangeEntry {
    RangeEntry() {
        minimum = -3.402823466e+38F;
        unk00 = 0;
        unk08 = 0;
        unk10 = 0;
        unk18 = 0;
        maximum = -3.402823466e+38F;
        unk20 = 0;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float minimum;
    float maximum;
    float value;
    uint32_t unk34;
};

struct FloatSource {
    float (*function)(void* argument);
    void* argument;
};

struct CombatBehaviorStack {
    BlockRef CombatBehaviorStack_Allocate_CombatBehaviorFindCover_CombatBehaviorFunc1(const FloatSource* source);

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// Appends a range entry initialised from source and returns a reference to it.
BlockRef CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorFindCover_CombatBehaviorFunc1(const FloatSource* arData1) {
    uint32_t newUsed = uiSize + sizeof(RangeEntry);
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    BlockRef ref;
    uint32_t offset = uiSize;
    uiSize = newUsed;
    ref.buffer = this;
    ref.offset = offset;
    void* slot = pBuffer + offset;
    if (slot) {
        float initial = arData1->function(arData1->argument);
        RangeEntry* entry = new (slot) RangeEntry();
        entry->value = initial;
    }
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindCover_SettingT

// @f4 0x1411c6100  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorIgnoreFailure {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* CombatBehaviorStack_Allocate_CombatBehaviorIgnoreFailure(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    CombatBehaviorStack_CheckBuffer(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorIgnoreFailure

// @f4 0x1411c6150  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLoop {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that runs its children again and again.  src: RTTI (name); layout src: reasoned
class CombatBehaviorLoop {
public:
    CombatBehaviorLoop() : current(0) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t current;
};

// Makes room for a CombatBehaviorLoop on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLoop>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorLoop) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorLoop;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLoop

// @f4 0x1411c61a0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitBehindCover {
// One 0x20-byte slot of the byte arena.  src: reasoned name
struct Element {
    char flag0;         // +0x00
    char flag1;         // +0x01
    char pad02[6];
    void* field08;      // +0x08
    void* field10;      // +0x10
    float value18;      // +0x18
    float limit1c;      // +0x1c
};

// A growable byte arena; used is a byte offset into data.  src: reasoned name
struct ByteArray {
    void* data;         // +0x00
    uint32_t capacity;  // +0x08
    uint32_t used;      // +0x0c
};

// A cursor into the arena: the array and the slot's byte offset.  src: reasoned name
struct Iterator {
    ByteArray* array;   // +0x00
    uint32_t offset;    // +0x08
    char pad0c[4];
};

extern "C" void CombatBehaviorStack_CheckBuffer(ByteArray* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover(void* member);
extern "C" float AITimer_fTimer;

// Appends one zeroed element to the arena and returns a cursor to it.
// src: reasoned name
Iterator& CombatBehaviorStack_Allocate_CombatBehaviorWaitBehindCover(ByteArray* self, Iterator* out)
{
    uint32_t offset = self->used;
    uint32_t newUsed = offset + 0x20;

    CombatBehaviorStack_CheckBuffer(self, newUsed);

    uint32_t old = self->used;
    self->used = newUsed;
    out->array = self;
    out->offset = old;

    Element* element = (Element*)((char*)self->data + old);
    if (element != NULL) {
        CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover(&element->flag1);
        element->field08 = NULL;
        element->field10 = NULL;
        element->value18 = AITimer_fTimer;
        element->limit1c = -3.402823466e38f;
    }

    return *out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitBehindCover

// @f4 0x1411c6210  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitBehindCover_SettingT {
// Appends a 32-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and initialises it from the getter's current value (the getter's function applied to its object):
// part at +1 set up by CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover, no pointers, the value at +0x1c and the default from AITimer_fTimer at +0x18.
// Real names unknown.

extern const float AITimer_fTimer;

struct Getter
{
    float operator()() const { return function(object); }

    float (*function)(void* object);   // 00
    void* object;                      // 08
};

struct Flags
{
    void CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover();
};

struct Record
{
    void Init(const Getter& getter)
    {
        float current = getter();
        flags.CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover();
        first = 0;
        second = 0;
        weight = AITimer_fTimer;
        value = current;
    }

    uint8_t unk00;          // 00
    Flags flags;   // 01
    char unk02[0x08 - 0x02];
    void* first;            // 08
    void* second;           // 10
    float weight;           // 18
    float value;            // 1c
};

struct ByteBuffer;

struct RecordRef
{
    ByteBuffer* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer
{
    RecordRef Append(const Getter& getter);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef ByteBuffer::Append(const Getter& arData1)
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = size;
    size = newSize;
    RecordRef ref;
    ref.buffer = this;
    ref.offset = offset;
    Record* record = (Record*)(data + offset);
    if (record)
        record->Init(arData1);
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitBehindCover_SettingT

// @f4 0x1411c6310  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_4259d04d {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_4259d04d(HandleList &list, const ProximityVisitor<0x78> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_4259d04d

// @f4 0x1411c6520  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_e359574c {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_e359574c(HandleList &list, const ProximityVisitor<0x40> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_e359574c

// @f4 0x1411c6930  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover* vtbl;
};

struct CombatGroup
{
	uint8_t pad00[0x30];
	uint32_t MemberArray_iSize; // 0x30
};



bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
CombatPath* CombatPathT_ctor_CombatBehaviorUseCover(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover flags);
CombatPath* CombatPathT_ctor_CombatBehaviorUseCover_5(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover flags);
CombatPath* CombatPathT_ctor_CombatBehaviorUseCover_3(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover flags);
CombatPath* CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover aParameters)
{
	CombatPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_CombatBehaviorUseCover(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_CombatBehaviorUseCover_5(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_CombatBehaviorUseCover_3(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	made->vtbl->Setup(made, aParameters);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c6b10  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_OpLessThan {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

// Template names from RTTI (vtable of the conditional node).
class CombatBehaviorContextCover
{
};
struct OpLessThan;

template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function;
};

template <class Left, class Right, class Op>
class CombatBehaviorBinaryExpression
{
public:
    Left left;
    Right right;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate) : expression(expression), negate(negate) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan> > CoverExpression;

// Creates the conditional node for a cover-context "member function < value" expression.
CombatBehaviorTreeConditionalNode<CoverExpression>* CombatBehaviorTree_CreateConditionalNode_OpLessThan(const CoverExpression& arCondition, bool abFail)
{
    return new CombatBehaviorTreeConditionalNode<CoverExpression>(arCondition, abFail);
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_OpLessThan

// @f4 0x1411c6bb0  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_CombatBehaviorContextCover;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover(const uint64_t* arCondition, bool abFail)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_CombatBehaviorContextCover;
        node->value = *arCondition;
        node->flag = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_CombatBehaviorContextCover

// @f4 0x1411c6c40  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorContextCover {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorUnaryExpression_CombatBehaviorContextCover;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorContextCover(const uint64_t* arCondition, bool abFail)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorUnaryExpression_CombatBehaviorContextCover;
        node->value = *arCondition;
        node->flag = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorContextCover

// @f4 0x1411c6cd0  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextCover {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextCover;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextCover

// @f4 0x1411c6e40  game/ai/combat/CombatPathUtilities.h:59
namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorUseCover {
struct CombatPath;
struct FlankCoverRequest;
struct PathingSearchPolicy;

CombatPath* CombatPathUtilities_CreateGenericPath_CombatBehaviorUseCover_2(CombatPathBuilder* builder, const CombatTarget& target,
                          const FlankCoverRequest& request, const CombatPathDestinationNone& destination,
                          const PathingSearchPolicy& policy);

CombatPath* CombatPathUtilities_CreateGenericPath_CombatBehaviorUseCover(CombatPathBuilder* apActor, const CombatTarget& arGoalPolicy,
                       const FlankCoverRequest& arSearchPolicy, const PathingSearchPolicy& aParameters)
{
    CombatPathDestinationNone destination;
    return CombatPathUtilities_CreateGenericPath_CombatBehaviorUseCover_2(apActor, arGoalPolicy, arSearchPolicy, destination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorUseCover

// @f4 0x1411c6e60  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorUseCover_2 {
struct CombatPathingGoalPolicyFindFlankCover;
struct CombatCoverSearch;
struct CombatPathingSearchPolicyStandard;
struct NiRefObject;
struct CombatPathingRequest;

class CombatNavmeshSearch;
struct CombatPathingGoalPolicyFindFlankCover
{
    CombatNavmeshSearch* pSearch; // +0x0
    CombatCoverSearch* spCoverSearch_m_pObject; // +0x8
    float fThreatHeading; // +0x10
};

struct CombatCoverSearch
{
    uint8_t pad0[0x8];
    int m_uiRefCount; // +0x8
};

class CombatPathingRequest;
struct CombatPathingSearchPolicyStandard
{
    CombatNavmeshSearch* pSearch; // +0x0
    CombatPathingRequest* pRequest; // +0x8
    void* m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* vf1();
    int m_uiRefCount; // +0x8
};

struct CombatPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct StackObj20
{
    CombatPathingRequest* m0; // +0x0
    void* m8; // +0x8
    NiRefObject* m10; // +0x10
    float m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};


void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover(float, void*, void*, void*);

void* CombatPathUtilities_CreateGenericPath_CombatBehaviorUseCover_2(void* apActor, CombatPathingGoalPolicyFindFlankCover* arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy, void* arDestination, void* aParameters)
{
    StackObj20 tmp;
    void* value = arGoalPolicy->pSearch;
    tmp.m0 = 0;
    tmp.m8 = value;
    void* value3 = arGoalPolicy->spCoverSearch_m_pObject;
    if (arGoalPolicy->spCoverSearch_m_pObject != 0)
    {
        void* value2 = arGoalPolicy->spCoverSearch_m_pObject;
        _InterlockedIncrement((long*)&arGoalPolicy->spCoverSearch_m_pObject->m_uiRefCount);
        value3 = value2;
    }
    float value4 = arGoalPolicy->fThreatHeading;
    tmp.m10 = (NiRefObject*)value3;
    void* value5 = arSearchPolicy->pSearch;
    tmp.m18 = value4;
    tmp.m20 = value5;
    tmp.m28 = arSearchPolicy->pRequest;
    tmp.m30 = arSearchPolicy->m10;
    void* result = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindFlankCover(value4, &tmp, arDestination, aParameters);
    if (tmp.m10 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m10->m_uiRefCount) == 0)
        {
            tmp.m10->vf1();
        }
    }
    if (tmp.m0 != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.m0->uiRefCount) == 0)
        {
            tmp.m0->vf0(1);
        }
    }
    return result;
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorUseCover_2

// @f4 0x1411c6f20  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_RandomChoiceChildSelector {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class RandomChoiceChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_RandomChoiceChildSelector

// @f4 0x1411c6f90  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class RandomChanceChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorFallbackSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411c7000  game/ai/combat/CombatBehaviorTree.inl:100
// src: RTTI vtable ??_7?$CombatBehaviorTreeNodeObject@VCombatBehaviorAttackFromCover@@@@6B@
// The node is allocated from the combat behavior tree node memory manager, then constructed
// in place with the attack-from-cover vtable.

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void* CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_vftable;

void MemoryManager_UpdateInitState(void* manager, int* guard);
void* MemoryManager_Allocate(void* manager, unsigned long size, unsigned long align, unsigned long alignment);
void* CombatBehaviorTreeNode_ctor(void* node);
}

struct AttackFromCoverNode {
    void* vtable;
    unsigned char rest[0x20];
};

// Creates a combat behavior tree node for attacking from cover.
AttackFromCoverNode* CreateAttackFromCoverNode()  // src: RTTI vtable of CombatBehaviorTreeNodeObject<CombatBehaviorAttackFromCover>
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    AttackFromCoverNode* node = (AttackFromCoverNode*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(AttackFromCoverNode), 0, 0);
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_vftable;
        return node;
    }
    return 0;
}

// @f4 0x1411c7070  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBlindFireFromCover {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBlindFireFromCover;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlindFireFromCover>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBlindFireFromCover

// @f4 0x1411c70e0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChangeCoverDirection {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorChangeCoverDirection;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverDirection>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChangeCoverDirection

// @f4 0x1411c7150  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChangeCoverPosition {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorChangeCoverPosition;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverPosition>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChangeCoverPosition

// @f4 0x1411c71c0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChangeCoverStance {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorChangeCoverStance;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChangeCoverStance

// @f4 0x1411c7230  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCoverAdvance {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCoverAdvance;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCoverAdvance

// @f4 0x1411c72a0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCoverFlank {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCoverFlank;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCoverFlank

// @f4 0x1411c7310  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCoverPairedRush {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCoverPairedRush;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverPairedRush>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCoverPairedRush

// @f4 0x1411c7380  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCoverRush {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCoverRush;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCoverRush>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCoverRush

// @f4 0x1411c73f0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindCover {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFindCover;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindCover

// @f4 0x1411c7460  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindCover_SettingT {
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFindCover[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
    void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool aligned);
    void CombatBehaviorTreeNode_ctor(void* p);
}

struct NewObj {
    const void* vtbl;
    uint64_t pad08[4];
    uint64_t a;
    uint64_t b;
};


struct Src {
    uint64_t a;
    uint64_t b;

    // src: reasoned name
    void* CreateClone();
};


// Allocates a 0x38-byte object, runs base ctor, sets vtable, and copies pair fields.
void* Src::CreateClone()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NewObj* obj = (NewObj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (obj) {
        CombatBehaviorTreeNode_ctor(obj);
        obj->vtbl = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFindCover;
        obj->a = a;
        obj->b = b;
        return obj;
    }
    return NULL;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindCover_SettingT

// @f4 0x1411c74f0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorIgnoreFailure {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorIgnoreFailure;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorIgnoreFailure

// @f4 0x1411c7560  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLoop {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorLoop;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLoop

// @f4 0x1411c75d0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitBehindCover {
struct MemoryManager;
struct CombatBehaviorTreeNode
{
    const void* dispatch;
    void* configuration;
    CombatBehaviorTreeNode* parent;
    const char* name;
    uint32_t flags;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
CombatBehaviorTreeNode* CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorWaitBehindCover()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatBehaviorTreeNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_vftable;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitBehindCover

// @f4 0x1411c7640  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitBehindCover_SettingT {
struct MemoryManager;
struct GameSetting;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorWaitBehindCover[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct WaitDurationExpression
{
    float (*evaluate)(GameSetting* setting);
    GameSetting* setting;
};

struct WaitBehindCoverNode
{
    const void** dispatch;
    const char* name;
    void* parent;
    void* children;
    uint32_t childCount;
    WaitDurationExpression duration;
};

void CombatBehaviorTreeNode_ctor(WaitBehindCoverNode* node);

WaitBehindCoverNode* CombatBehaviorTree_CreateObject_CombatBehaviorWaitBehindCover_SettingT(const WaitDurationExpression& arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    WaitBehindCoverNode* node = static_cast<WaitBehindCoverNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(WaitBehindCoverNode), 0, false));

    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorWaitBehindCover;
        node->duration = arData1;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitBehindCover_SettingT

// @f4 0x1411c76f0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAttackFromCover {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[0x4];
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorAttackFromCover_dtor(uint8_t* data);

void CombatBehaviorStack::Deallocate()
{
    CombatBehaviorAttackFromCover_dtor(pBuffer + (uiSize - 0x20));
    uiSize += -0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAttackFromCover

// @f4 0x1411c7720  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorBlindFireFromCover {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[0x4];
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorAttackFromCover_dtor(uint8_t* data);

void CombatBehaviorStack::Deallocate()
{
    CombatBehaviorAttackFromCover_dtor(pBuffer + (uiSize - 0x20));
    uiSize += -0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorBlindFireFromCover

// @f4 0x1411c7760  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorChangeCoverPosition {
struct CombatBehaviorStack;
struct Object2;
struct NiRefObject;
struct Object4;

struct CombatBehaviorStack
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x4];
    int uiSize; // +0xc
    void Deallocate();
};

struct Object2
{
    Object4* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack::Deallocate()
{
    Object2* sub = (Object2*)((uint8_t*)pBuffer + ((unsigned __int64)(unsigned int)(uiSize - 0x20)));
    if (sub->m8 != 0)
    {
        NiRefObject* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    uiSize += -0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorChangeCoverPosition

// @f4 0x1411c77d0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextCover {
struct CombatBehaviorStack
{
    uint64_t pBuffer;
    uint8_t unknown008[4];
    uint32_t uiSize;
    void Deallocate();
};

struct AllocationInfo
{
    uint8_t unknown000[0x18];
    uint32_t blockSize;
};

const AllocationInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();

void CombatBehaviorContextCover_dtor(uint64_t destination);

void CombatBehaviorStack::Deallocate()
{
    const AllocationInfo* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
    uint32_t block = (info->blockSize + 3) & 0xfffffffc;
    block += 0x28;
    uint64_t destination = pBuffer + (uiSize - block);
    CombatBehaviorContextCover_dtor(destination);
    uint32_t shrink = (block + 3) & 0xfffffffc;
    uiSize -= shrink;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextCover

// @f4 0x1411c7810  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCoverAdvance {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[0x4];
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorFindCover_dtor(uint8_t* data);

void CombatBehaviorStack::Deallocate()
{
    CombatBehaviorFindCover_dtor(pBuffer + (uiSize - 0x38));
    uiSize += -0x38;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCoverAdvance

// @f4 0x1411c7840  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCoverFlank {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[0x4];
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorFindCover_dtor(uint8_t* data);

void CombatBehaviorStack::Deallocate()
{
    CombatBehaviorFindCover_dtor(pBuffer + (uiSize - 0x38));
    uiSize += -0x38;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCoverFlank

// @f4 0x1411c7870  game/ai/combat/CombatBehaviorStack.inl:138
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_CombatBehaviorCoverPairedRush(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}

// @f4 0x1411c78a0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCoverRush {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct NiRefObject
{
    virtual void v0();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

struct Elem
{
    NiRefObject* a;
    NiRefObject* b;
    uint64_t extra;
};

struct CombatBehaviorStack
{
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void CombatBehaviorStack_Deallocate_CombatBehaviorCoverRush();
};

static inline void Release(NiRefObject* o)
{
    if (o && AtomicDecrement((long*)&o->m_uiRefCount) == 0)
        o->Destroy();
}

void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatBehaviorCoverRush()
{
    Elem* e = (Elem*)(pBuffer + (uiSize - 0x18));
    Release(e->b);
    Release(e->a);
    uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCoverRush

// @f4 0x1411c7900  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindCover {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[0x4];
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorFindCover_dtor(uint8_t* data);

void CombatBehaviorStack::Deallocate()
{
    CombatBehaviorFindCover_dtor(pBuffer + (uiSize - 0x38));
    uiSize += -0x38;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindCover

// @f4 0x1411c7950  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorWaitBehindCover {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[0x4];
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorWaitBehindCover_dtor(uint8_t* data);

void CombatBehaviorStack::Deallocate()
{
    CombatBehaviorWaitBehindCover_dtor(pBuffer + (uiSize - 0x20));
    uiSize += -0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorWaitBehindCover

// @f4 0x1411c7980  game/ai/combat/CombatBehaviorTree.inl:160
namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextCover {
// Base node of a behavior tree: only its vtable pointer is used here.
struct CombatBehaviorTreeNode
{
    void* vtable;          // +0x00
    char  baseFields[0x20]; // +0x08
};

// Expression that wraps a member-function pointer to evaluate.
struct CombatBehaviorExpression
{
    void* Function; // +0x00
};

// Node that evaluates one expression.
struct CombatBehaviorEvaluateFunctionNode : CombatBehaviorTreeNode
{
    void* Value; // +0x28
};

// src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* apInitState, unsigned int* apInitFence);
void* MemoryManager_Allocate(void* apAllocator, unsigned int auiSize, unsigned int auiAlignment, bool abUnused);
void CombatBehaviorTreeNode_ctor(void* apNode);

extern const unsigned char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextCover[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PDB 1.10.155 - CombatBehaviorTree::EvaluateFunction<...>
void* CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextCover(CombatBehaviorExpression* arFunction)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorEvaluateFunctionNode* node =
        (CombatBehaviorEvaluateFunctionNode*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
    if (node != nullptr)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = (void*)CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextCover;
        node->Value = arFunction->Function;
        return node;
    }
    return nullptr;
}
}   // namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextCover

// @f4 0x1411c7a00  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_0b0249b5 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_0b0249b5(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_0b0249b5

// @f4 0x1411c7a50  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_6a6468d3 {
struct Elem
{
    uint64_t pad0;
    uint16_t id;
    uint8_t pad[14];
};

struct Array
{
    Elem* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

int Find_lambda_6a6468d3(Array* arArray, const uint16_t* arValue, uint32_t aiStartIndex)
{
    int found = -1;
    uint32_t i = aiStartIndex;
    for (; i < arArray->size && found == -1; ++i)
    {
        if (arArray->data[i].id == *arValue)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_lambda_6a6468d3

// @f4 0x1411c7aa0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_df75f718 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_df75f718(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_df75f718

// @f4 0x1411c7af0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_ef8a19bd {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_ef8a19bd(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_ef8a19bd

// @f4 0x1411c7b40  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_0d7a2012 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_0d7a2012b669a1efeae486b1d1347a0b_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest0d7a2012b669a1efeae486b1d1347a0b {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_0d7a2012b669a1efeae486b1d1347a0b_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_0d7a2012(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_0d7a2012<ShapeTest0d7a2012b669a1efeae486b1d1347a0b>(ShapeTest0d7a2012b669a1efeae486b1d1347a0b& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_0d7a2012

// @f4 0x1411c7c10  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1639204b {
struct Form
{
    char pad00[0x1a];
    uint8_t type;                     // 0x1a
};

struct Entry
{
    Form* form;             // 0x00
    char pad08[0x10];
    uint32_t id;                      // 0x18
    char pad1c[0x28 - 0x1c];
};

struct Node
{
    char pad00[8];
    void* target;                     // 0x08
};

struct Holder2
{
    Node* node;
};

struct Query
{
    const uint8_t* type;              // 0x00
    Holder2** source;       // 0x08
};

struct EntryArray
{
    Entry* data;            // 0x00
    char pad08[8];
    uint32_t size;                    // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1639204b(Query* query);
};

extern float fCombatCoverWaitReloadClipPercentage_uValue_str;
float Actor_GetAmmoClipPercentage(void* target, uint32_t id);

int EntryArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1639204b(Query* functor)
{
    Entry* it = begin();
    Entry* last = end();
    int result = 1;
    while (it != last)
    {
        if (it->form->type == *functor->type)
        {
            float limit = fCombatCoverWaitReloadClipPercentage_uValue_str;
            void* target = (*functor->source)->node->target;
            float value = Actor_GetAmmoClipPercentage(target, it->id);
            result = !(limit > value);
        }
        else
        {
            result = 1;
        }
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1639204b

// @f4 0x1411c7cd0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4a5b42d6 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4a5b42d6: hands each item of an array whose object has the filter's type to CombatBehaviorUseCover_lambda_06d5158c_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t CombatBehaviorUseCover_lambda_06d5158c_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? CombatBehaviorUseCover_lambda_06d5158c_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4a5b42d6(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4a5b42d6(TypeFilter& functor)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_4a5b42d6

// @f4 0x1411c7d70  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_5e06a287 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_5e06a2874019c318780fa75d56356dd9_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest5e06a2874019c318780fa75d56356dd9 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_5e06a2874019c318780fa75d56356dd9_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_5e06a287(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_5e06a287<ShapeTest5e06a2874019c318780fa75d56356dd9>(ShapeTest5e06a2874019c318780fa75d56356dd9& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5e06a287

// @f4 0x1411c7ee0  game/ai/combat/CombatGroup.h:614
namespace ns_CombatGroup_ForEachActiveMemberT_lambda_8843e561 {
struct CombatGroup
{
    uint8_t pad0[0x20];
    void* MemberArray_pBuffer;
    uint8_t pad28[0x8];
    unsigned int MemberArray_iSize;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
    uint8_t pad8[0x18];
    unsigned char m20;
    uint8_t pad21[0xaf];
    unsigned char md0;
};

struct Actor
{
    void** m0;
    int* SourceFiles_pArray;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* vf1();
    int m_uiRefCount;
};

struct StackObj20
{
    void* m0;
    void* volatile m8;
};

extern float fCombatCoverFlankTargetAimCone_uValue_str;
extern float DEG_1_CombatBehaviorUseCover;
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
unsigned char Actor_IsPointInAimCone(void*, void*, float);
unsigned char Actor_IsInActiveCombat(void*);

static inline Object2* GetSmartPointer(int handle)
{
    StackObj20 tmp;
    tmp.m0 = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &tmp.m0);
    Object2* spmember = (Object2*)tmp.m0;
    tmp.m8 = spmember;
    return spmember;
}

int CombatGroup_ForEachActiveMemberT_lambda_8843e561(CombatGroup* arFunctor, Actor* apIgnoreMember, void* apArg1)
{
    unsigned int i = 0;
    if (arFunctor->MemberArray_iSize > i)
    {
        do
        {
            Object2* spmember = GetSmartPointer(*(int*)((uint8_t*)arFunctor->MemberArray_pBuffer + (((unsigned __int64)i) * 3) * 8));
            if (spmember != 0)
            {
                unsigned char result2 = Actor_IsInActiveCombat(spmember);
                if (result2 != 0)
                {
                    unsigned char result3 = spmember->vf192(0);
                    if (result3 == 0 && spmember != apArg1)
                    {
                        void* hoist0 = apIgnoreMember->m0[1];
                        unsigned char result4 = Actor_IsPointInAimCone(hoist0, &spmember->md0, DEG_1_CombatBehaviorUseCover * fCombatCoverFlankTargetAimCone_uValue_str);
                        if (result4 != 0)
                        {
                            ++apIgnoreMember->SourceFiles_pArray[0];
                        }
                    }
                }
                NiRefObject* sub = (NiRefObject*)&spmember->m20;
                long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
                if (((result5 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
            }
            ++i;
        } while (i < arFunctor->MemberArray_iSize);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_ForEachActiveMemberT_lambda_8843e561

// @f4 0x1411c7ff0  game/ai/AIProcess.h:1457
namespace ns_AIProcess_ForEachAimModel_lambda_e09ee06f {
void AIProcess_ForEachEquippedItem_lambda_8f78da28(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem_lambda_8f78da28 with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachAimModel_lambda_e09ee06f(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem_lambda_8f78da28(owner, 0x2b, &pointer);
}
}   // namespace ns_AIProcess_ForEachAimModel_lambda_e09ee06f

// @f4 0x1411c8020  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_559abf46 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct LocalAIProcess;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(LocalAIProcess* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(LocalAIProcess* thisPtr);

BSContainer::ForEachResult __fastcall CombatBehaviorUseCover_lambda_06d5158c_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_559abf46(
	LocalAIProcess* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = CombatBehaviorUseCover_lambda_06d5158c_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_559abf46

// @f4 0x1411c8110  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_580d7e7f {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1639204b(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_580d7e7f(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1639204b(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_580d7e7f

// @f4 0x1411c82c0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_06d5158c {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_559abf46(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_06d5158c(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_559abf46(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_06d5158c

// @f4 0x1411c82e0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_64589acd {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1639204b(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1639204b(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_64589acd

// @f4 0x1411c8380  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_cdddbe4e {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_8f78da28(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_cdddbe4e(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_8f78da28(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_cdddbe4e

// @f4 0x1411c83c0  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char str_CombatPathBuilderStandard[];
extern uint32_t CombatPathBuilderStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderStandard_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId()
{
    if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}

__forceinline uint32_t GetOpenBuilderTypeId()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId(CombatPath* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId();
    return GetOpenBuilderTypeId();
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c8470  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindFlankCover {
extern unsigned int CombatPathBuilderOpen_GetClassType_local_static_guard;
extern unsigned int CombatPathBuilderOpen_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1))
    {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = crc;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c8510  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindFlankCover {
class CombatNavmeshSearch
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFindFlankCover": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFindFlankCoverType(CombatNavmeshSearch* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicyFindFlankCover", nullptr, nullptr);
        CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType = typeID;
    }
    sink->WriteTypeID(CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c87c0  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextCover {
// Static blackboard member array; the member size sits at offset 0x18.
struct CombatBlackboardMemberArray  // src: PDB 1.10.155
{
    char pad[0x18];
    unsigned int uiMemberSize;
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase> > >::QInstance  // src: PDB 1.10.155
extern CombatBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();

// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextCover>()  // src: PDB 1.10.155
__int64 CombatBehaviorStack_GetObjectSize_CombatBehaviorContextCover()
{
    CombatBlackboardMemberArray* members = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
    return ((members->uiMemberSize + 3u) & 0xFFFFFFFCu) + 40u;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextCover

// @f4 0x1411c87e0  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextCover {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();

unsigned int CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextCover()
{
	Result0* combatBehaviorContextCover = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
	return ((combatBehaviorContextCover->u18 + 3) & 0xfffffffc) + 0x28;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextCover

// @f4 0x1411c8c10  bscore/bstarrayalg.inl:471
namespace ns_Shuffle_CombatConnectedCoverLocation_BSTSmallArrayHeapAllocator_256 {
namespace BSRandom {
    uint32_t UnsignedInt(uint32_t auiMax);
}

namespace BSTArrayInternal {
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiItemSize);
}


template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        void* heap;
        char local[N];
    };

    void* GetData() { return isLocal ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    void Swap(uint32_t auiFirst, uint32_t auiSecond)
    {
        T temp;
        BSTArrayInternal::SwapElements(&(*this)[auiFirst], &(*this)[auiSecond], &temp, sizeof(T));
    }
};

template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray);

// Shuffles the array in place: from the last element down, each one is swapped with a random element at or below it.
// src: PC_PDB_2019 0x1411c8c10
template <>
void Shuffle<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256> >(BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256> >& arArray)
{
    uint32_t uiSize = arArray.GetSize();
    if (uiSize > 1) {
        for (uint32_t i = uiSize - 1; i > 0; --i) {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            arArray.Swap(i, j);
        }
    }
}
}   // namespace ns_Shuffle_CombatConnectedCoverLocation_BSTSmallArrayHeapAllocator_256

// @f4 0x1411c8ca0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_32;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_16;

uint32_t CombatPathT_GetClassType_CombatBehaviorUseCover();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatBehaviorUseCover();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_32;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_16;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411c8d60  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_31;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_16;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_31;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_16;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411c8e20  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_15;
extern char AutoRegisterCombatObject_vftable_9;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_15;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_9;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411c8ee0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_11;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_11;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c8fa0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatChangePositionPathController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatChangePositionPathController;
extern char AutoRegisterCombatObject_CombatChangePositionPathController_vftable;
extern unsigned int CombatChangePositionPathController_GetClassType_uiclassType;
extern unsigned int CombatChangePositionPathController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatChangePositionPathController_ctor(Registrant* object)
{
    if ((CombatChangePositionPathController_GetClassType_local_static_guard & 1) == 0) {
        CombatChangePositionPathController_GetClassType_local_static_guard |= 1;
        CombatChangePositionPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatChangePositionPathController");
    }
    unsigned int handle;
    unsigned int id = CombatChangePositionPathController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatChangePositionPathController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatChangePositionPathController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatChangePositionPathController_ctor

// @f4 0x1411c9090  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatFindCoverPathSpeedController_ctor {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const char AutoRegisterFactory_vftable_CombatFindCoverPathSpeedController;
extern const char AutoRegisterCombatObject_CombatFindCoverPathSpeedController_vftable;
extern uint32_t CombatFindCoverPathSpeedController_GetClassType_uiclassType;
extern uint32_t CombatFindCoverPathSpeedController_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

CombatFactoryRegistration* AutoRegisterCombatObject_CombatFindCoverPathSpeedController_ctor(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(CombatFindCoverPathSpeedController_GetClassType_local_static_guard & 1))
    {
        CombatFindCoverPathSpeedController_GetClassType_local_static_guard |= 1;
        key = CombatObjectBase_GenerateClassType("CombatFindCoverPathSpeedController");
        CombatFindCoverPathSpeedController_GetClassType_uiclassType = key;
    }
    else
    {
        key = CombatFindCoverPathSpeedController_GetClassType_uiclassType;
    }

    uint32_t keyEntry = key;
    uint32_t hash;
    CombatFactoryRegistration* creator = registration;
    registration->vtable = &AutoRegisterFactory_vftable_CombatFindCoverPathSpeedController;
    FactoryTable* table = &BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    const uint32_t creatorHash = hash;
    FactoryKeyPolicy policy;
    if (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
    {
        do
        {
            BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
        } while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
    }
    registration->vtable = &AutoRegisterCombatObject_CombatFindCoverPathSpeedController_vftable;
    return registration;
}
}   // namespace ns_AutoRegisterCombatObject_CombatFindCoverPathSpeedController_ctor

// @f4 0x1411c9180  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindFlankCover {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindFlankCover(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindFlankCover(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindFlankCover(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_81;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_82;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindFlankCover_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_83;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_84;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_85;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindFlankCover(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindFlankCover(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindFlankCover(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindFlankCover(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_81;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_82;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindFlankCover_CombatPath;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_83;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_84;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_85;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c9210
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindFlankCover {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_61;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_62;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_63;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_64;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindFlankCover(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_61;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_62;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_63;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_64;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c9290  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411c92e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411c9330  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c9380  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone

// @f4 0x1411c93d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindFlankCover;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c9420  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatChangePositionPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatChangePositionPathController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatChangePositionPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatChangePositionPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatChangePositionPathController

// @f4 0x1411c9470  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatFindCoverPathSpeedController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatFindCoverPathSpeedController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatFindCoverPathSpeedController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatFindCoverPathSpeedController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatFindCoverPathSpeedController

// @f4 0x1411c94c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411c9510  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
// Template arguments of the factory (names from the RTTI of its vtable).
class CombatPath;
class CombatObjectBase;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
template <class T> class CombatSharedPathT;
template <class G, class S> class CombatPathRequestGeneric;
template <class P, class R, class D> class CombatPathT;

// Creates a Derived object as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator {
};

// The creator registry for one key type.  src: RTTI
template <class Key, class Base, uint32_t N>
class BSTCreateFactoryManager {
public:
    static BSTCreateFactoryManager* GetSingleton();

    uint64_t unk00;
    uint8_t factories;  // 0x08: the key -> factory map
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 0x200> CombatObjectFactoryManager;

CombatObjectFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* map, const uint32_t& key, const void* const& factory);

template <>
inline CombatObjectFactoryManager* CombatObjectFactoryManager::GetSingleton()
{
    return BSTSingletonImplicit_QInstance_CombatObjectBase();
}

// A creator that adds itself to the factory manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(const uint32_t& key);
    virtual ~AutoRegisterFactory();
};

template <class Creator, class Manager>
AutoRegisterFactory<Creator, Manager>::AutoRegisterFactory(const uint32_t& key)
{
    const void* factory = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&Manager::GetSingleton()->factories, key, factory);
}

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> CombatPathFindFlankCover;

// src: RTTI (vtable of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<...FindFlankCover...>, CombatObjectBase>, ...>)
template AutoRegisterFactory<BSTDerivedCreator<CombatPathFindFlankCover, CombatObjectBase>, CombatObjectFactoryManager>::AutoRegisterFactory(
    const uint32_t& key);
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411c9560  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411c95b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatPath;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone

// @f4 0x1411c9600  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFindFlankCover;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c9650  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatChangePositionPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatChangePositionPathController;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatChangePositionPathController

// @f4 0x1411c96a0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatFindCoverPathSpeedController {
// Forward declarations for callees // src: PDB 1.10.155
struct BSTFactoryManager { // src: PDB 1.10.155
    char pad_0[8];
    void* Factories; // offset 8
};

extern "C" BSTFactoryManager* __fastcall BSTSingletonImplicit_QInstance_CombatObjectBase(void); // QInstance // src: PDB 1.10.155
extern "C" void __fastcall BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, unsigned int* identifier, void** creator); // SetAtImpl // src: PDB 1.10.155

extern const unsigned char AutoRegisterFactory_vftable_CombatFindCoverPathSpeedController[]; // vftable

// AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>,
//                     BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> constructor // src: PDB 1.10.155
struct LocalAutoRegisterFactory {
    const void* __vftable;
};

LocalAutoRegisterFactory* __fastcall AutoRegisterFactory_ctor_CombatFindCoverPathSpeedController(
    LocalAutoRegisterFactory* pThis,
    unsigned int* aIdentifier) // src: PDB 1.10.155
{
    pThis->__vftable = AutoRegisterFactory_vftable_CombatFindCoverPathSpeedController;
    LocalAutoRegisterFactory* thisa = pThis;
    BSTFactoryManager* pManager = BSTSingletonImplicit_QInstance_CombatObjectBase();
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(&pManager->Factories, aIdentifier, (void**)&thisa);
    return pThis;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatFindCoverPathSpeedController

// @f4 0x1411c96f0  bspathfinding/BSPathfind.h:553
template <class T0, class T1>
class CombatPathingRequestGeneric;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x1411c97b0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindFlankCover {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindFlankCover;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindFlankCover(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindFlankCover;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411c9870  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CombatConnectedCoverLocation {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_CombatConnectedCoverLocation(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_CombatConnectedCoverLocation

// @f4 0x1411c9920  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_CombatConnectedCoverLocation_16_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_CombatConnectedCoverLocation_16_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_CombatConnectedCoverLocation_16_ctor

// @f4 0x1411c9980
namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextCover(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextCover_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextCover(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_ctor

// @f4 0x1411c99a0  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatActorHitEvent {
// src: PC_PDB_2019 0x1411c99a0 (CombatBehaviorEventSink<CombatBehaviorAttackFromCover,CombatActorHitEvent const>
// constructor, Game/AI/Combat/CombatBehaviorUseCover.cpp)

class CombatDelegateBase;

class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    template <class Behavior, class Event>
    friend class CombatBehaviorEventSink;
};

struct CombatGroup
{
    char pad00[0x68];
    CombatEventSource* pEventSource;  // 68
};

class CombatBehaviorThread
{
public:
    char pad000[0x158];
    CombatGroup* pCombatGroup;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the running combat behavior thread

class CombatPtr
{
public:
    CombatPtr* CombatPtr_ctor_CombatBehaviorThread(CombatBehaviorThread* thread, void* object);

    void* pThread;
    void* pObject;
};

class CombatDelegateBase
{
public:
    CombatPtr Ptr;  // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, Event&);  // 10
};

extern unsigned int CombatEventT_CombatActorHitEvent_uiEventID;  // CombatActorHitEvent's combat event ID


template <class Behavior, class Event>
class CombatBehaviorEventSink
{
public:
    CombatBehaviorEventSink();

    static void EvalBehaviorFunction(const CombatPtr& arPtr, const Event& arEvent);
};


class CombatBehaviorCover
{
};

class CombatBehaviorAttackFromCover : public CombatBehavior, public CombatBehaviorCover,
                                      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>
{
};

template <class Behavior, class Event>
CombatBehaviorEventSink<Behavior, Event>::CombatBehaviorEventSink()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatDelegate<Event> delegate;
    delegate.Ptr.CombatPtr_ctor_CombatBehaviorThread(thread, static_cast<Behavior*>(this));
    delegate.pFunction = &EvalBehaviorFunction;
    thread->pCombatGroup->pEventSource->Register(CombatEventT_CombatActorHitEvent_uiEventID, delegate);
}

template CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>::CombatBehaviorEventSink();
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatActorHitEvent

// @f4 0x1411c9a20  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatSuppressiveFireRequest_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttackFromCover();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, context, object ? object - 1 : 0);
    delegate.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttackFromCover;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatSuppressiveFireRequest_uiEventID, &delegate);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest

// @f4 0x1411c9aa0  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatSuppressiveFireRequest_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitBehindCover();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, context, object ? object - 1 : 0);
    delegate.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitBehindCover;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatSuppressiveFireRequest_uiEventID, &delegate);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover

// @f4 0x1411c9bd0
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextCover {
void CombatStaticBlackboard_ctor_CombatBehaviorContextCover(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextCover(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextCover(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextCover

// @f4 0x1411c9bf0  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_OpLessThan {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_OpLessThan[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_OpLessThan(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_OpLessThan;
	apThis->u28 = arCondition->u0;
	apThis->u30 = arCondition->u8;
	apThis->u38 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_OpLessThan

// @f4 0x1411c9c40  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMemberFunc_CombatBehaviorContextCover {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_CombatBehaviorContextCover[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMemberFunc_CombatBehaviorContextCover(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_CombatBehaviorContextCover;
	apThis->u28 = arCondition->u0;
	apThis->u30 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMemberFunc_CombatBehaviorContextCover

// @f4 0x1411c9c90  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorUnaryExpression_CombatBehaviorContextCover {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorUnaryExpression_CombatBehaviorContextCover[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorUnaryExpression_CombatBehaviorContextCover(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorUnaryExpression_CombatBehaviorContextCover;
	apThis->u28 = arCondition->u0;
	apThis->u30 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorUnaryExpression_CombatBehaviorContextCover

// @f4 0x1411c9ce0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_ctor

// @f4 0x1411c9d10  game/ai/combat/CombatBehaviorTreeNode.h:194
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextCover {
class CombatBehaviorContextCover {};

struct CoverConditionNode;
typedef bool (CombatBehaviorContextCover::*CoverPredicate)();

struct CoverConditionNode
{
    const void* vtable;
    CoverConditionNode* parent;
    CoverConditionNode* sibling;
    void* behavior;
    uint64_t nodeState;
    CoverPredicate predicate;

    CoverConditionNode* CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextCover(const CoverPredicate& condition);
};

extern const void* const CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextCover[];
void CombatBehaviorTreeNode_ctor(CoverConditionNode* node);

CoverConditionNode* CoverConditionNode::CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextCover(const CoverPredicate& arFunc)
{
    CombatBehaviorTreeNode_ctor(this);
    vtable = CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextCover;
    predicate = arFunc;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextCover

// @f4 0x1411c9d50  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFindCover {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatBehaviorTreeNode_ctor(Object* apThis, Source* apOther);
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFindCover[];

Object* CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFindCover(Object* apThis, Source* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis, arData1);
	apThis->pVtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFindCover;
	apThis->u28 = arData1->u0;
	apThis->u30 = arData1->u8;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFindCover

// @f4 0x1411c9d90  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorWaitBehindCover {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatBehaviorTreeNode_ctor(Object* apThis, Source* apOther);
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorWaitBehindCover[];

Object* CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorWaitBehindCover(Object* apThis, Source* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis, arData1);
	apThis->pVtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorWaitBehindCover;
	apThis->u28 = arData1->u0;
	apThis->u30 = arData1->u8;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorWaitBehindCover

// @f4 0x1411c9dd0
namespace ns_CombatBehaviorTreeNodeObject_ctor_RandomChoiceChildSelector {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_vftable_RandomChoiceChildSelector[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_RandomChoiceChildSelector();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_RandomChoiceChildSelector()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_vftable_RandomChoiceChildSelector;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_RandomChoiceChildSelector

// @f4 0x1411c9e00
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_RandomChanceChildSelector[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFallbackSelector_RandomChanceChildSelector();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFallbackSelector_RandomChanceChildSelector()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_RandomChanceChildSelector;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411c9e30
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_ctor

// @f4 0x1411c9e60
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlindFireFromCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorBlindFireFromCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorBlindFireFromCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorBlindFireFromCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorBlindFireFromCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlindFireFromCover_ctor

// @f4 0x1411c9e90
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_ctor

// @f4 0x1411c9ec0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_ctor

// @f4 0x1411c9ef0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_ctor

// @f4 0x1411c9f20
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_ctor

// @f4 0x1411c9f50
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_ctor

// @f4 0x1411c9f80
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_ctor

// @f4 0x1411c9fb0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_ctor

// @f4 0x1411c9fe0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorFindCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorFindCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorFindCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorFindCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindCover_ctor

// @f4 0x1411ca010
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_ctor

// @f4 0x1411ca040
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLoop_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorLoop_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorLoop_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorLoop_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorLoop_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLoop_ctor

// @f4 0x1411ca070
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitBehindCover_ctor

// @f4 0x1411ca0a0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_RandomChoiceChildSelector {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_RandomChoiceChildSelector[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_RandomChoiceChildSelector();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_RandomChoiceChildSelector()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_RandomChoiceChildSelector;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_RandomChoiceChildSelector

// @f4 0x1411ca0d0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFallbackSelector_RandomChanceChildSelector[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFallbackSelector_RandomChanceChildSelector();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFallbackSelector_RandomChanceChildSelector()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFallbackSelector_RandomChanceChildSelector;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411ca100
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_ctor

// @f4 0x1411ca130
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorBlindFireFromCover[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorBlindFireFromCover;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_ctor

// @f4 0x1411ca160
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverDirection_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorChangeCoverDirection[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverDirection_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverDirection_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorChangeCoverDirection;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverDirection_ctor

// @f4 0x1411ca190
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverPosition_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorChangeCoverPosition[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverPosition_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverPosition_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorChangeCoverPosition;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverPosition_ctor

// @f4 0x1411ca1c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_ctor

// @f4 0x1411ca1f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_ctor

// @f4 0x1411ca220
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_ctor

// @f4 0x1411ca250
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_ctor {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
};

class CombatBehaviorCoverPairedRush;

// src: RTTI (vtable ??_7?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorCoverPairedRush@@@@6B@)
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeNodeObjectBase();
    virtual ~CombatBehaviorTreeNodeObjectBase();
};

template <>
CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::CombatBehaviorTreeNodeObjectBase()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_ctor

// @f4 0x1411ca280
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_ctor

// @f4 0x1411ca2b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_ctor {
// The base combat-behavior tree node constructor is resolved through its
// address placeholder (it initializes the node's fields).
namespace CombatBehaviorTreeNode_ctor {
class CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode();
    virtual void Update() {}
};
}  // namespace CombatBehaviorTreeNode_ctor

class CombatBehaviorFindCover {};

// Node wrapper whose vtable identifies the combat behavior it drives.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode_ctor::CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeObjectBase();
};

template <class T>
CombatBehaviorTreeNodeObjectBase<T>::CombatBehaviorTreeNodeObjectBase()
{
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>;
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_ctor

// @f4 0x1411ca2e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_ctor

// @f4 0x1411ca310
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_ctor

// @f4 0x1411ca340
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_ctor

// @f4 0x1411ca370  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextCover_bool {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextCover_bool[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBA_NXZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc8& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextCover_bool;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextCover_bool

// @f4 0x1411ca3c0  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_float_CombatBehaviorContextCover {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBAMXZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc8& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorContextCover;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_float_CombatBehaviorContextCover

// @f4 0x1411ca420  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
struct FlankSearch;
struct Navmesh;
struct SearchPath;
struct CombatPathingRequest;

struct PathContextDispatch
{
    void* precedingMethods[8];
    bool (*prepare)(CombatPathingRequest*, FlankSearch*);
};

struct CombatPathingRequest
{
    const PathContextDispatch* dispatch;
};

struct PathContextPointer
{
    CombatPathingRequest* context;
};

struct SearchState
{
    uint32_t status;
    FlankSearch* owner;
    SearchPath* path;
    void Begin(FlankSearch* search);
};

struct TunnelPolicy
{
    FlankSearch* owner;
    CombatPathingRequest* context;
    uint32_t flags;
    bool allowUnreachable;
    float clearance;
    bool hasTunnel;
    void Begin(FlankSearch* search);

    TunnelPolicy() : owner(0), context(0), flags(0x10000), allowUnreachable(false),
        clearance(0.0f), hasTunnel(false) {}
};

struct FlankSearch
{
    const void* dispatch;
    uint8_t navmeshState[0x168];
    CombatPathingRequest* context;
    uint8_t pathState[0x50];
    SearchState search;
    void* goal;
    TunnelPolicy policy;

    CombatPathingRequest* Context() const { return context; }
    FlankSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(Navmesh* navmesh, const PathContextPointer& pathContext);
};

extern const char CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel;
void CombatNavmeshSearch_ctor(FlankSearch*, Navmesh*, const PathContextPointer&);
void CombatCoverSearch_SetRequest(SearchPath*, CombatPathingRequest*);
void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(TunnelPolicy*, FlankSearch*);
float CombatTunnelPathController_CalculateTunnelCost(CombatPathingRequest*);

inline void SearchState::Begin(FlankSearch* search)
{
    owner = search;
    CombatCoverSearch_SetRequest(path, owner->context);
}

inline void TunnelPolicy::Begin(FlankSearch* search)
{
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(this, search);
    FlankSearch* attached = owner;
    CombatPathingRequest* current = attached->context;
    float distance = CombatTunnelPathController_CalculateTunnelCost(current);
    hasTunnel = false;
    clearance = distance;
}
FlankSearch* FlankSearch::CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(Navmesh* apBuilder, const PathContextPointer& arspRequest)
{
    CombatNavmeshSearch_ctor(this, apBuilder, arspRequest);
    search.owner = 0;
    search.path = 0;
    TunnelPolicy& tunnel = policy;
    tunnel.TunnelPolicy::TunnelPolicy();

    CombatPathingRequest* current = context;
    dispatch = &CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel;
    if (!current->dispatch->prepare(current, this))
        search.status = 2;

    search.Begin(this);
    tunnel.Begin(this);
    return this;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411ca4e0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
// CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard: CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,
// CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT  // src: PDB 1.10.155

extern const unsigned char CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard[]; // src: PDB 1.10.155 (vftable)

extern "C" void CombatNavmeshSearch_ctor(void* apThis, void* apBuilder, const void* arspRequest); // CombatNavmeshSearch ctor
extern "C" void CombatCoverSearch_SetRequest(void* apCoverSearch, void* apRequest); // CombatCoverSearch::SetRequest
extern "C" void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(void* apPolicy, void* apSearch); // CombatPathingSearchPolicyStandard::Setup

typedef bool (*SetupSearchFn)(void* apRequest, void* apSearch);

struct RequestVtable
{
    char pad[0x40];
    SetupSearchFn SetupSearch;
};

struct CombatPathingRequest
{
    const RequestVtable* vtable; // +0
};

// CombatPathingSearchPolicyStandard  // src: PDB 1.10.155
class CombatNavmeshSearch;
struct CombatPathingSearchPolicyStandard
{
    CombatNavmeshSearch* pSearch;              // +0x00
    CombatPathingRequest* pRequest;             // +0x08
    bool bBackwardSearch;       // +0x10
    bool bLargeActor;           // +0x11
    bool bCanWalk;              // +0x12
    bool bCanSwim;              // +0x13
    bool bCanFloat;             // +0x14
};

// CombatNavmeshSearchT<FindFlankCover, Standard>  // src: PDB 1.10.155
struct CombatNavmeshSearchT
{
    const void* vftable;            // +0x000
    char pad0[0x168 - 0x08];
    void* pBuilder;                 // +0x168
    void* volatile spRequestPtr;    // +0x170
    char pad1[0x1c8 - 0x178];
    int eState;                     // +0x1c8
    void* volatile goalSearch;      // +0x1d0
    void* coverSearchObject;        // +0x1d8
    char pad2[0x1e8 - 0x1e0];
    CombatPathingSearchPolicyStandard standardPolicy; // +0x1e8
};

CombatNavmeshSearchT* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT* this_, void* apBuilder, const void* arspRequest)
{
    CombatNavmeshSearch_ctor(this_, apBuilder, arspRequest);

    this_->goalSearch = nullptr;
    this_->coverSearchObject = nullptr;
    CombatPathingSearchPolicyStandard* policy = &this_->standardPolicy;
    policy->pSearch = nullptr;
    policy->pRequest = nullptr;
    policy->bBackwardSearch = false;
    policy->bLargeActor = false;
    policy->bCanWalk = true;
    policy->bCanSwim = false;
    policy->bCanFloat = false;

    CombatPathingRequest* pPtr = (CombatPathingRequest*)this_->spRequestPtr;
    this_->vftable = CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard;
    if (!pPtr->vtable->SetupSearch(pPtr, this_))
        this_->eState = 2;

    void* m_pObject = this_->coverSearchObject;
    CombatCoverSearch_SetRequest(m_pObject, (this_->goalSearch = this_, this_->spRequestPtr));
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(policy, this_);
    return this_;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411ca580  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindFlankCover {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindFlankCover[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindFlankCover();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindFlankCover()
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(this);
    vftable = CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindFlankCover;
    return this;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411ca5b0  game/ai/combat/CombatPathBuilder.h:175
namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindFlankCover {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatPathBuilderT_vftable_CombatPathingGoalPolicyFindFlankCover[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindFlankCover();
};
// Base class constructor.
void CombatPathBuilderOpen_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindFlankCover()
{
    CombatPathBuilderOpen_ctor(this);
    vftable = CombatPathBuilderT_vftable_CombatPathingGoalPolicyFindFlankCover;
    return this;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411ca6f0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorUseCover {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorUseCover

// @f4 0x1411ca790  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_2 {
struct Object
{
	void** pVtable;
	char pad08[0xc8];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	unsigned __int64 ue0;
	char pade8[0x8];
	unsigned __int64 uf0;
	unsigned __int64 uf8;
	unsigned int u100;
	unsigned char u104;
};
void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(Object* apThis);
extern void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover[];

Object* CombatPathT_ctor_CombatBehaviorUseCover_2(Object* apThis)
{
	CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(apThis);
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	apThis->ue0 = 0;
	apThis->uf0 = 0;
	apThis->uf8 = 0;
	apThis->u104 = 0;
	apThis->u100 = 0x10000;
	apThis->pVtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
	return apThis;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_2

// @f4 0x1411ca7f0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_3 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_3

// @f4 0x1411ca890  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_4 {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	char padb0[0x8];
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned int uc8;
	unsigned char ucc;
};
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(Object* apThis);
extern void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover[];

Object* CombatPathT_ctor_CombatBehaviorUseCover_4(Object* apThis)
{
	CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(apThis);
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->ua8 = 0;
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	apThis->ucc = 0;
	apThis->uc8 = 0x10000;
	apThis->pVtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
	return apThis;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_4

// @f4 0x1411ca8f0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_5 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_5

// @f4 0x1411ca990  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_6 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	char pad90[0x8];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned int ua8;
	unsigned char uac;
};
void CombatCoveredPath_ctor(Object* apThis);
extern void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover[];

Object* CombatPathT_ctor_CombatBehaviorUseCover_6(Object* apThis)
{
	CombatCoveredPath_ctor(apThis);
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	apThis->uac = 0;
	apThis->ua8 = 0x10000;
	apThis->pVtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
	return apThis;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorUseCover_6

// @f4 0x1411ca9f0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411caaf0  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorUseCover {
extern "C" void CombatPathingRequest_ctor(void* self);
extern "C" uint8_t CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindFlankCover[];

class CombatNavmeshSearch;
struct CombatPathingGoalPolicyFindFlankCover {
    CombatNavmeshSearch* pSearch;
    RefCounted* spCoverSearch;
    uint32_t fThreatHeading;
    uint32_t unk14;
};

class CombatPathingRequest;
struct CombatPathingSearchPolicyStandard {
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    void* ptr10;
};

struct Cls {
    uint8_t unk00[0x168];
    void* field_168;
    RefCounted* field_170;
    uint32_t field_178;
    uint32_t unk17c;
    void* field_180;
    void* field_188;
    void* field_190;
};

extern "C" Cls* CombatPathingRequestGeneric_ctor_CombatBehaviorUseCover(Cls* self, CombatPathingGoalPolicyFindFlankCover* arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy)
{
    CombatPathingRequest_ctor(self);
    *reinterpret_cast<void**>(self) = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindFlankCover;
    self->field_168 = arGoalPolicy->pSearch;
    self->field_170 = arGoalPolicy->spCoverSearch;
    RefCounted* p = arGoalPolicy->spCoverSearch;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->field_170 = p;
    self->field_178 = arGoalPolicy->fThreatHeading;
    self->field_180 = arSearchPolicy->pSearch;
    self->field_188 = arSearchPolicy->pRequest;
    self->field_190 = arSearchPolicy->ptr10;
    return self;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorUseCover

// @f4 0x1411cab80  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorUseCover_2 {
extern char CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindFlankCover;      // ??_7?$CombatPathingRequestGeneric@...@@6B@
extern void CombatPathingRequest_ctor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;                 // +0x00
    char pad1[0x160];           // Q4 debt
    uint64_t f168;              // +0x168 zeroed
    uint64_t f170;              // +0x170 zeroed
    char pad2[8];               // Q4 debt (+0x178 untouched)
    uint64_t f180;              // +0x180 zeroed
    uint64_t f188;              // +0x188 zeroed
    volatile uint32_t f190;              // +0x190 = 0x10000
    volatile uint8_t f194;               // +0x194 zeroed

    Cls* CombatPathingRequestGeneric_ctor_CombatBehaviorUseCover_2();
};

Cls* Cls::CombatPathingRequestGeneric_ctor_CombatBehaviorUseCover_2()
{
    CombatPathingRequest_ctor(this);
    vtbl = &CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindFlankCover;
    f168 = 0;
    f170 = 0;
    f180 = 0;
    f188 = 0;
    f194 = 0;
    f190 = 0x10000;
    return this;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorUseCover_2

// @f4 0x1411cabd0  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextCover {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x28 is described by a layout.
struct LayoutData40 {
    char unk00[0x28];
    char block[1];  // 28
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* CombatStaticBlackboard_ctor_CombatBehaviorContextCover(LayoutData40* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextCover

// @f4 0x1411cac50
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextCover {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextCover(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextCover

// @f4 0x1411cac90
namespace ns_CombatBehaviorAttackFromCover_ctor {
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_CombatActorHitEvent(uint64_t);

uint64_t CombatBehaviorAttackFromCover_ctor(uint64_t self)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest((self + 1));
    CombatBehaviorEventSink_ctor_CombatActorHitEvent(self + 0x2);
    *reinterpret_cast<uint32_t*>(self + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>(self + 0x18) = 0;
    return self;
}
}   // namespace ns_CombatBehaviorAttackFromCover_ctor

// @f4 0x1411cace0
namespace ns_CombatBehaviorBlindFireFromCover_ctor {
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_CombatActorHitEvent(uint64_t);

uint64_t CombatBehaviorBlindFireFromCover_ctor(uint64_t self)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest((self + 1));
    CombatBehaviorEventSink_ctor_CombatActorHitEvent(self + 0x2);
    *reinterpret_cast<uint32_t*>(self + 0x4) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>(self + 0x18) = 0;
    return self;
}
}   // namespace ns_CombatBehaviorBlindFireFromCover_ctor

// @f4 0x1411cae50  game/ai/combat/CombatBehaviorUseCover.cpp:189
namespace ns_CombatBehaviorMoveInCover_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorMoveInCover {
    const void* const* vtable;
};

// vtable of CombatBehaviorMoveInCover (src: RTTI)
extern const void* const CombatBehaviorMoveInCover_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "MoveInCover": constructor of CombatBehaviorMoveInCover
CombatBehaviorMoveInCover* ConstructCombatBehaviorMoveInCover(CombatBehaviorMoveInCover* tree)
{
    CombatBehaviorTree_ctor(tree, "MoveInCover");
    tree->vtable = CombatBehaviorMoveInCover_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorMoveInCover_ctor

// @f4 0x1411cae80  game/ai/combat/CombatBehaviorUseCover.cpp:154
namespace ns_CombatBehaviorTreeUseCover_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUseCover {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeUseCover (src: RTTI)
extern const void* const CombatBehaviorTreeUseCover_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "UseCover": constructor of CombatBehaviorTreeUseCover
CombatBehaviorTreeUseCover* ConstructCombatBehaviorTreeUseCover(CombatBehaviorTreeUseCover* tree)
{
    CombatBehaviorTree_ctor(tree, "UseCover");
    tree->vtable = CombatBehaviorTreeUseCover_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeUseCover_ctor

// @f4 0x1411caeb0  game/ai/combat/CombatBehaviorUseCover.h:242
namespace ns_CombatBehaviorWaitBehindCover_ctor {
void CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover(void* field);

extern float AITimer_fTimer;

class CombatAimController;
class CombatPath;
struct CombatBehaviorWaitBehindCover
{
    uint8_t  unk00[1];
    CombatAimController*    spAimController;
    CombatPath*    spPath;
    float    WaitTimer_fStartTime;
    float    WaitTimer_fTargetTime;
};

CombatBehaviorWaitBehindCover* CombatBehaviorWaitBehindCover_ctor(CombatBehaviorWaitBehindCover* self, float afTime)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover((uint8_t*)self + 1);
    self->spAimController = 0;
    self->spPath = 0;
    self->WaitTimer_fStartTime = AITimer_fTimer;
    self->WaitTimer_fTargetTime = afTime;
    return self;
}
}   // namespace ns_CombatBehaviorWaitBehindCover_ctor

// @f4 0x1411cb190  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CombatConnectedCoverLocation {
// BSTArray_dtor_CombatConnectedCoverLocation: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_dtor_CombatConnectedCoverLocation();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray::BSTArray_dtor_CombatConnectedCoverLocation()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_CombatConnectedCoverLocation

// @f4 0x1411cb250
namespace ns_BSTSmallArray_CombatConnectedCoverLocation_16_dtor {
// BSTSmallArray_CombatConnectedCoverLocation_16_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_CombatConnectedCoverLocation_16_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray::BSTSmallArray_CombatConnectedCoverLocation_16_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_CombatConnectedCoverLocation_16_dtor

// @f4 0x1411cb2b0
namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(void* object);

void CombatBehaviorContext_CombatBehaviorContextCover_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_dtor

// @f4 0x1411cb370  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatSuppressiveFireRequest_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest

// @f4 0x1411cb3d0  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorWaitBehindCover {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorWaitBehindCover(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatSuppressiveFireRequest_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorWaitBehindCover

// @f4 0x1411cb430
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextCover {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextCover(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextCover

// @f4 0x1411cb700
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411cb730
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411cb760
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindFlankCover {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void CombatNavmeshSearch_dtor(void* apThis);

void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindFlankCover(char* apThis)
{
	NiRefObject* pObject = *reinterpret_cast<NiRefObject**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
	CombatNavmeshSearch_dtor(apThis);
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cb790
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindFlankCover {
struct Object {
    char pad00[0x80];
    char member[8];  // 80

    void CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindFlankCover();
};
// Destructor of the member at +0x80.
void CombatRayCastPath_dtor(void* member);
// Base class destructor.
void CombatPathBuilder_dtor(Object* object);

// Destructor: destroy the member at +0x80, then the base.
void Object::CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindFlankCover()
{
    CombatRayCastPath_dtor(member);
    CombatPathBuilder_dtor(this);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cb7d0
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover releases the one at +0x10 first.
struct PointerPaircb7d0
{
	NiPointer<CombatPathingRequest> m_first;   // 00
	void*                       unk08;     // 08
	NiPointer<NiRefObject>      m_second;  // 10

	void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover();
};

void PointerPaircb7d0::CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cb820  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover releases the one at +0x10 first.
// src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;

// A combat path (shared covered path, flank-cover request): the shared-path base part (torn down by CombatSharedPathT_CombatCoveredPath_dtor)
// up to +0xd0, then two reference-counted pointers of the request.
struct CombatPathFlankCovercb820
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;         // 98-CF
	NiPointer<CombatPathingRequest> m_request;  // D0
	uint64_t                    unkD8;      // D8
	NiPointer<NiRefObject>      m_goal;     // E0

	void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatCoveredPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xe0 and +0xd0, then the base part's teardown.
void CombatPathFlankCovercb820::CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_CombatCoveredPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cb890  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover releases the one at +0x10 first.
// src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;

// A combat path (shared path, flank-cover request): the shared-path base part (torn down by CombatSharedPathT_CombatPath_dtor_CombatPath)
// up to +0x98, then two reference-counted pointers of the request.
struct CombatPathFlankCoverSharedcb890
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<CombatPathingRequest> m_request;  // 98
	uint64_t                    unkA0;      // A0
	NiPointer<NiRefObject>      m_goal;     // A8

	void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
	void CombatPath_Fail();
	void CombatSharedPathT_CombatPath_dtor_CombatPath();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xa8 and +0x98, then the base part's teardown.
void CombatPathFlankCoverSharedcb890::CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover()
{
	m_vtable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatSharedPathT_CombatPath_dtor_CombatPath();
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cb900  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover releases the one at +0x10 first.
// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;

// A combat path (covered path, flank-cover request): the CombatCoveredPath base part up to +0x78, then two
// reference-counted pointers of the request.
struct CombatPathFlankCoverCoveredcb900
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;                              // 58-77
	NiPointer<CombatPathingRequest> m_request;  // 78
	uint64_t                    unk80;      // 80
	NiPointer<NiRefObject>      m_goal;     // 88

	void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
	void CombatPath_Fail();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x88 and +0x78, then the base part's destructor.
void CombatPathFlankCoverCoveredcb900::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover()
{
	m_vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cb970  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// Two reference-counted pointers at +0 and +0x10; CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover releases the one at +0x10 first.
// src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover, the vtable this teardown installs).
extern const void* CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;

// A combat path (plain path, flank-cover request): the path base part (torn down by CombatPath_dtor)
// up to +0x40, then two reference-counted pointers of the request.
struct CombatPathFlankCoverPlaincb970
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;                       // 18-3F
	NiPointer<CombatPathingRequest> m_request;  // 40
	uint64_t                    unk48;      // 48
	NiPointer<NiRefObject>      m_goal;     // 50

	void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone();
	void CombatPath_Fail();
	void CombatPath_dtor();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x50 and +0x40, then the base part's teardown.
void CombatPathFlankCoverPlaincb970::CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone()
{
	m_vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
	if (m_state - 1 <= 3) {
		CombatPath_Fail();
	}
	m_goal.Release();
	m_request.Release();
	CombatPath_dtor();
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cb9e0
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x170];
	NiRefObject* p170;
};
void CombatPathingRequest_dtor(Object* apThis);

void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover(Object* apThis)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cba10  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextCover {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextCover(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextCover

// @f4 0x1411cba70
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextCover {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextCover();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextCover()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextCover

// @f4 0x1411cbba0
namespace ns_CombatBehaviorChangeCoverPosition_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; CombatBehaviorChangeCoverPosition_dtor releases both, the second first.
struct CombatBehaviorChangeCoverPosition
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorChangeCoverPosition_dtor();
};

void CombatBehaviorChangeCoverPosition::CombatBehaviorChangeCoverPosition_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorChangeCoverPosition_dtor

// @f4 0x1411cbbf0
namespace ns_CombatBehaviorContextCover_dtor {
struct NiRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct FieldHandler
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Apply(void* field);
    char pad08[0x8];
    uint32_t offset;
};

struct HandlerList
{
    FieldHandler** data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

HandlerList* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct CombatBehaviorContextCover
{
    NiRefObject* spCoverLocation;
    NiRefObject* spSuppressiveFireBehavior;
};

void CombatBehaviorContextCover_dtor(CombatBehaviorContextCover* self)
{
    NiRefObject* b = self->spSuppressiveFireBehavior;
    if (b && AtomicDecrement(&b->refCount) == 0) b->DeleteThis();
    NiRefObject* a = self->spCoverLocation;
    if (a && AtomicDecrement(&a->refCount) == 0) a->DeleteThis();
    HandlerList* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
    if (handlers->size)
    {
        for (uint32_t i = 0; i < handlers->size; ++i)
        {
            FieldHandler* handler = handlers->data[i];
            handler->Apply((char*)self + handler->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContextCover_dtor

// @f4 0x1411cbcb0
namespace ns_CombatBehaviorCoverRush_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; CombatBehaviorCoverRush_dtor releases both, the second first.
struct CombatBehaviorCoverRush
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorCoverRush_dtor();
};

void CombatBehaviorCoverRush::CombatBehaviorCoverRush_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorCoverRush_dtor

// @f4 0x1411cbd00
namespace ns_CombatBehaviorFindCover_dtor {
// src: PDB 1.10.155
struct NiRefObject
{
  virtual void dtr_NiRefObject(); // vtable slot 0
  virtual void DeleteThis();     // vtable slot 1
  volatile long m_uiRefCount;    // offset 8
};

// src: PDB 1.10.155
struct CombatBehaviorFindCover
{
  NiRefObject* spPath;                     // 0x00
  NiRefObject* spCoverSearch;              // 0x08
  NiRefObject* spCoverSearchResult;        // 0x10
  NiRefObject* spCoverLocation;            // 0x18
  NiRefObject* spSuppressiveFireBehavior;  // 0x20

  // CombatBehaviorFindCover::~CombatBehaviorFindCover  // src: PDB 1.10.155
  void CombatBehaviorFindCover_dtor();
};

void CombatBehaviorFindCover::CombatBehaviorFindCover_dtor()
{
  NiRefObject* object;
  long remaining;

  object = spSuppressiveFireBehavior;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spCoverLocation;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spCoverSearchResult;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spCoverSearch;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spPath;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }
}
}   // namespace ns_CombatBehaviorFindCover_dtor

// @f4 0x1411cbda0
namespace ns_CombatBehaviorWaitBehindCover_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; CombatPtr_ctor_CombatBehaviorThread builds it.
struct OffsetHandle
{
	OffsetHandle* CombatPtr_ctor_CombatBehaviorThread(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* CombatEventSource_Unregister(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatSuppressiveFireRequest_uiEventID;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x10 and +8, then posts event CombatEventT_CombatSuppressiveFireRequest_uiEventID with a handle to itself to the thread's
// queue and returns what the queue returns.
struct CombatBehaviorWaitBehindCover : EmptyTag, EventTag
{
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void* CombatBehaviorWaitBehindCover_dtor();
};

void* CombatBehaviorWaitBehindCover::CombatBehaviorWaitBehindCover_dtor()
{
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = CombatBehaviorController_pCurrentThread;
	EventTag* tag = this;
	CombatBehaviorWaitBehindCover* source = static_cast<CombatBehaviorWaitBehindCover*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->CombatEventSource_Unregister(CombatEventT_CombatSuppressiveFireRequest_uiEventID, *handle.CombatPtr_ctor_CombatBehaviorThread(heap, source));
}
}   // namespace ns_CombatBehaviorWaitBehindCover_dtor

// @f4 0x1411cbe40
namespace ns_CombatChangePositionPathController_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct CombatPathController
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatChangePositionPathController
{
    uint8_t unknown000[0x10];
    CombatPathController* spNextController;
};

void CombatObjectBase_dtor(CombatChangePositionPathController* object);

void CombatChangePositionPathController_dtor(CombatChangePositionPathController* object)
{
    CombatPathController* refCounted = object->spNextController;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->m_uiRefCount) == 0)
        refCounted->DeleteThis();
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatChangePositionPathController_dtor

// @f4 0x1411cbe70
namespace ns_CombatFindCoverPathSpeedController_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct CombatPathController
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatFindCoverPathSpeedController
{
    uint8_t unknown000[0x10];
    CombatPathController* spNextController;
};

void CombatObjectBase_dtor(CombatFindCoverPathSpeedController* object);

void CombatFindCoverPathSpeedController_dtor(CombatFindCoverPathSpeedController* object)
{
    CombatPathController* refCounted = object->spNextController;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->m_uiRefCount) == 0)
        refCounted->DeleteThis();
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatFindCoverPathSpeedController_dtor

// @f4 0x1411cbec0
namespace ns_CombatPathingGoalPolicyFindFlankCover_operator_assign {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A word, a reference-counted pointer and a dword; CombatPathingGoalPolicyFindFlankCover_operator_assign copies another one into it (the copy assignment).
struct PointerRecordcbec0
{
	void*                  m_key;      // 00
	NiPointer<NiRefObject> m_object;   // 08
	unsigned int           m_value;    // 10

	PointerRecordcbec0& CombatPathingGoalPolicyFindFlankCover_operator_assign(const PointerRecordcbec0& a_other);
};

PointerRecordcbec0& PointerRecordcbec0::CombatPathingGoalPolicyFindFlankCover_operator_assign(const PointerRecordcbec0& a_other)
{
	m_key = a_other.m_key;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_other.m_value;
	return *this;
}
}   // namespace ns_CombatPathingGoalPolicyFindFlankCover_operator_assign

// @f4 0x1411cbfb0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411cc000
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411cc050
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411cc0a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorUseCover {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorUseCover(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorUseCover(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411cc0f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatChangePositionPathController {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatChangePositionPathController(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatChangePositionPathController(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatChangePositionPathController

// @f4 0x1411cc140
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatFindCoverPathSpeedController {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatFindCoverPathSpeedController(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatFindCoverPathSpeedController(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatFindCoverPathSpeedController

// @f4 0x1411cc190
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover {
extern "C" {
    extern void* IPathBuilderFactoryBase_vftable[];
    extern void* IBSTCreator_BSPathingRequest_vftable[];
    extern void* IBSTCreator_CombatObjectBase_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor(uint32_t flags);
};

void* Creators::ScalarDtor(uint32_t flags) {
    v5 = IBSTCreator_CombatObjectBase_vftable;
    v4 = IBSTCreator_CombatObjectBase_vftable;
    v3 = IBSTCreator_CombatObjectBase_vftable;
    v2 = IBSTCreator_CombatObjectBase_vftable;
    v1 = IPathBuilderFactoryBase_vftable;
    v0 = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cc210
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable2 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable1 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable0 = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cc270
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411cc2c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411cc310
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411cc360
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorUseCover {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411cc3b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cc400
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatChangePositionPathController {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatChangePositionPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatChangePositionPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatChangePositionPathController

// @f4 0x1411cc450
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatFindCoverPathSpeedController {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class CombatObjectBase;

// Factory interface that creates objects of a base type.  src: RTTI
template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Base* Create() = 0;
};

// Registered creator of the cover-path speed controller (AutoRegisterCreator, RTTI).
class CoverPathSpeedControllerCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatObjectBase* Create();

    CoverPathSpeedControllerCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatFindCoverPathSpeedController(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
CoverPathSpeedControllerCreator* CoverPathSpeedControllerCreator::AutoRegisterCreator_scalar_deleting_dtor_CombatFindCoverPathSpeedController(uint32_t flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatFindCoverPathSpeedController

// @f4 0x1411cc4a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorUseCove {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorUseCove(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorUseCove(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorUseCove

// @f4 0x1411cc4f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorUseCove_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorUseCove_2(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorUseCove_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorUseCove_2

// @f4 0x1411cc540
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411cc590
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorUseCover {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorUseCover(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorUseCover(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411cc5e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatBehaviorUseCover {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatBehaviorUseCover(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatBehaviorUseCover(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatBehaviorUseCover

// @f4 0x1411cc630
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatChangePositionPathController {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatChangePositionPathController(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatChangePositionPathController(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatChangePositionPathController

// @f4 0x1411cc680
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatFindCoverPathSpeedController {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatFindCoverPathSpeedController(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatFindCoverPathSpeedController(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatFindCoverPathSpeedController

// @f4 0x1411cc6d0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cc720
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cc770
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411cc7c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411cc810
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411cc860
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorUseCover {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411cc8b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cc900
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatChangePositionPathController {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatChangePositionPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatChangePositionPathController

// @f4 0x1411cc950
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatFindCoverPathSpeedController {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatFindCoverPathSpeedController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatFindCoverPathSpeedController

// @f4 0x1411cc9a0
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_OpLessThan {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

struct OpLessThan;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBAMXZ@@MUOpLessThan@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_OpLessThan

// @f4 0x1411cca00
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorMemberFunc {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorMemberFunc

// @f4 0x1411cca60
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc

// @f4 0x1411ccac0
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextCover

// @f4 0x1411ccb20
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorContextCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EAA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorContextCover

// @f4 0x1411ccb80
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindCover;

class GameSettingCollection;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class SettingT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorFindCover@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFindCover

// @f4 0x1411ccbe0
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorWaitBehindCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorWaitBehindCover;

class GameSettingCollection;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class SettingT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorWaitBehindCover@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorWaitBehindCover

// @f4 0x1411ccc40
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_RandomChoiceChildSelector {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void CombatBehaviorTreeNode_dtor(void* node);
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI RandomChoiceChildSelector; REASONED deleting destructor for its behavior tree node.
void* DeleteRandomChoiceChildSelectorNode(void* node, unsigned int flags) {
    CombatBehaviorTreeNode_dtor(node);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, node, false);
    }
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_RandomChoiceChildSelector

// @f4 0x1411ccca0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFallbackSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFallbackSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFallbackSelector

// @f4 0x1411ccd00
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAttackFromCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAttackFromCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAttackFromCover

// @f4 0x1411ccd60
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorBlindFireFromCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorBlindFireFromCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorBlindFireFromCover

// @f4 0x1411ccdc0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChangeCoverDirection {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChangeCoverDirection(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChangeCoverDirection

// @f4 0x1411cce20
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChangeCoverPosition {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChangeCoverPosition(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChangeCoverPosition

// @f4 0x1411cce80
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChangeCoverStance {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChangeCoverStance(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChangeCoverStance

// @f4 0x1411ccee0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverAdvance {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverAdvance(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverAdvance

// @f4 0x1411ccf40
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverFlank {
struct MemoryManager;
class CombatBehaviorTreeNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverFlank(CombatBehaviorTreeNode* node, uint32_t destructionFlags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverFlank

// @f4 0x1411ccfa0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverPairedRush {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverPairedRush(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverPairedRush

// @f4 0x1411cd000
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverRush {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverRush(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCoverRush

// @f4 0x1411cd060
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindCover {
class CombatBehaviorFindCoverNode;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatBehaviorFindCoverNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatBehaviorFindCoverNode* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindCover(CombatBehaviorFindCoverNode* node, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindCover

// @f4 0x1411cd0c0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorIgnoreFailure {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorIgnoreFailure(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorIgnoreFailure

// @f4 0x1411cd120
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLoop_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorLoop_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLoop_scalar_deleting_dtor

// @f4 0x1411cd180
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorWaitBehindCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorWaitBehindCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorWaitBehindCover

// @f4 0x1411cd1e0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_RandomChoiceChildSelector {
struct EffectController;
struct MemoryManager;

extern "C" {
    extern int32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;

    void CombatBehaviorTreeNode_dtor(EffectController*);
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

EffectController* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_RandomChoiceChildSelector(EffectController* controller, unsigned flags)
{
    CombatBehaviorTreeNode_dtor(controller);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, controller, false);
    }
    return controller;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_RandomChoiceChildSelector

// @f4 0x1411cd240
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFallbackSelector_RandomChanceChildSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411cd2a0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAttackFromCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAttackFromCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAttackFromCover

// @f4 0x1411cd300
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBlindFireFromCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBlindFireFromCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBlindFireFromCover

// @f4 0x1411cd360
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeCoverDirection {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeCoverDirection(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeCoverDirection

// @f4 0x1411cd3c0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeCoverPosition {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeCoverPosition(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeCoverPosition

// @f4 0x1411cd420
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeCoverStance {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeCoverStance(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeCoverStance

// @f4 0x1411cd480
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverAdvance {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverAdvance(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverAdvance

// @f4 0x1411cd4e0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverFlank {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverFlank(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverFlank

// @f4 0x1411cd540
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverPairedRush {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverPairedRush(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverPairedRush

// @f4 0x1411cd5a0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverRush {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class CombatBehaviorCoverRushNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorCoverRushNode* object);

// Behavior tree node object for CombatBehaviorCoverRush.
class CombatBehaviorCoverRushNode
{
public:
    CombatBehaviorCoverRushNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverRush(uint32_t flags);
};

// Deleting destructor: runs the destructor and frees the object when asked to.
CombatBehaviorCoverRushNode* CombatBehaviorCoverRushNode::CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverRush(uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCoverRush

// @f4 0x1411cd600
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindCover

// @f4 0x1411cd660
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorIgnoreFailure {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorIgnoreFailure(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorIgnoreFailure

// @f4 0x1411cd6c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_scalar_deleting_dtor {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::`scalar deleting destructor'
// src: PDB 1.10.155

extern void CombatBehaviorTreeNode_dtor(void* obj);
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned int* state);
extern void MemoryManager_Deallocate(unsigned char* buffer, void* obj, bool release);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_scalar_deleting_dtor(void* thisPtr, int flags)
{
    CombatBehaviorTreeNode_dtor(thisPtr);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_scalar_deleting_dtor

// @f4 0x1411cd720
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWaitBehindCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWaitBehindCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWaitBehindCover

// @f4 0x1411cd780
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextCover_bool {
struct MemoryManager;
struct ProcedureState;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(ProcedureState* state);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ProcedureState* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextCover(ProcedureState* state, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(state);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, state, false);
    }
    return state;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextCover_bool

// @f4 0x1411cd7e0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_float_CombatBehaviorContextCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextCover;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCover@@P81@EBAMXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_float_CombatBehaviorContextCover

// @f4 0x1411cd840
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1d8];
	NiRefObject* p1d8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->p1d8)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411cd8c0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
// Reference-counted object: the standard interface header { vfptr, refCount }.
struct RefObject {
    void** vfptr;   // 0x00
    int refCount;   // 0x08
};

// Owner of the reference-counted object at 0x1d8.
struct RefHolder {
    char pad0[0x1d8];
    RefObject* object;   // 0x1d8
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

typedef volatile long VolatileLong;

void CombatNavmeshSearch_dtor(void* self);
void MemoryManager_UpdateInitState(void* lock, int* state);
void MemoryManager_Deallocate(void* heap, void* block, unsigned int alignment);

// Releases the held object and the holder's own resources.
// src: reasoned name
void* RefHolder_DeleteThis(RefHolder* self, unsigned int flags)
{
    RefObject* object = self->object;
    if (object != 0 && _InterlockedDecrement((VolatileLong*)&object->refCount) == 0)
        ((void(__fastcall*)(RefObject*))object->vfptr[1])(object);
    CombatNavmeshSearch_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411cd940
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x1d8];
	NiRefObject* p1d8;
};
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->p1d8)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cd9c0
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct CombatRayCastPath
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	CombatRayCastPath k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(Object* apThis);

Object* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover(Object* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cda30
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411cda90
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411cdaf0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cdb50
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cdbb0
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x170];
	NiRefObject* p170;
};
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cdc30
namespace ns_CombatBehaviorAttackFromCover_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorAttackFromCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAttackFromCover_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorAttackFromCover_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorAttackFromCover_scalar_deleting_dtor

// @f4 0x1411cdc90
namespace ns_CombatBehaviorBlindFireFromCover_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

struct CombatBehaviorBlindFireFromCover
{
    void* vtable;
};

void CombatBehaviorAttackFromCover_dtor(CombatBehaviorBlindFireFromCover* entry);

// Runs the entry's destructor and releases its memory when the delete flag is set.
CombatBehaviorBlindFireFromCover* CombatBehaviorBlindFireFromCover_scalar_deleting_dtor(CombatBehaviorBlindFireFromCover* entry, unsigned int flags)
{
    CombatBehaviorAttackFromCover_dtor(entry);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
    }
    return entry;
}
}   // namespace ns_CombatBehaviorBlindFireFromCover_scalar_deleting_dtor

// @f4 0x1411cdcf0
namespace ns_CombatBehaviorChangeCoverPosition_scalar_deleting_dtor {
struct CombatBehaviorChangeCoverPosition;
struct CombatCoverLocation;
struct CombatPath;

struct CombatBehaviorChangeCoverPosition
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatCoverLocation* spCoverLocation_m_pObject; // +0x8
};

struct CombatCoverLocation
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorChangeCoverPosition_scalar_deleting_dtor(CombatBehaviorChangeCoverPosition* apArg1, int apArg2)
{
    if (apArg1->spCoverLocation_m_pObject != 0)
    {
        CombatCoverLocation* value = apArg1->spCoverLocation_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spCoverLocation_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorChangeCoverPosition_scalar_deleting_dtor

// @f4 0x1411cdd80
namespace ns_CombatBehaviorContextCover_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextCover_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextCover_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorContextCover_scalar_deleting_dtor

// @f4 0x1411cdde0
namespace ns_CombatBehaviorCoverAdvance_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorFindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorCoverAdvance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorFindCover_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorCoverAdvance_scalar_deleting_dtor

// @f4 0x1411cde40
namespace ns_CombatBehaviorCoverFlank_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorFindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorCoverFlank_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorFindCover_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorCoverFlank_scalar_deleting_dtor

// @f4 0x1411cdea0
namespace ns_CombatBehaviorCoverPairedRush_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CombatPath {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct CombatBehaviorCoverPairedRush {
    CombatPath* spPath;
};

// Releases the held object, then frees the holder when the low flag bit is set.
CombatBehaviorCoverPairedRush* CombatBehaviorCoverPairedRush_scalar_deleting_dtor(CombatBehaviorCoverPairedRush* holder, uint32_t flags)
{
    CombatPath* object = holder->spPath;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_CombatBehaviorCoverPairedRush_scalar_deleting_dtor

// @f4 0x1411cdf10
namespace ns_CombatBehaviorCoverRush_scalar_deleting_dtor {
struct CombatBehaviorCoverRush;
struct CombatSuppressiveFireBehavior;
struct CombatPath;

struct CombatBehaviorCoverRush
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatSuppressiveFireBehavior* spSuppressiveFireBehavior_m_pObject; // +0x8
};

struct CombatSuppressiveFireBehavior
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorCoverRush_scalar_deleting_dtor(CombatBehaviorCoverRush* apArg1, int apArg2)
{
    if (apArg1->spSuppressiveFireBehavior_m_pObject != 0)
    {
        CombatSuppressiveFireBehavior* value = apArg1->spSuppressiveFireBehavior_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spSuppressiveFireBehavior_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorCoverRush_scalar_deleting_dtor

// @f4 0x1411cdfa0
namespace ns_CombatBehaviorFindCover_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorFindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFindCover_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorFindCover_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorFindCover_scalar_deleting_dtor

// @f4 0x1411ce000
namespace ns_CombatBehaviorWaitBehindCover_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorWaitBehindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorWaitBehindCover_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorWaitBehindCover_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorWaitBehindCover_scalar_deleting_dtor

// @f4 0x1411ce060
namespace ns_CombatChangePositionPathController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatChangePositionPathController@@); the reference it holds at +0x10
struct CombatChangePositionPathControllerDtorView {
    void* vtable;
    void* unk08;
    NiRefObject* member;  // 10
};

// src: RTTI (slot 0 of CombatChangePositionPathController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x10 (an NiPointer), runs CombatFormObject's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatChangePositionPathControllerDtorView* object, unsigned int flags)
{
    NiRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatChangePositionPathController_scalar_deleting_dtor

// @f4 0x1411ce0d0
namespace ns_CombatFindCoverPathSpeedController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatFindCoverPathSpeedController@@); the reference it holds at +0x10
struct CombatFindCoverPathSpeedControllerDtorView {
    void* vtable;
    void* unk08;
    NiRefObject* member;  // 10
};

// src: RTTI (slot 0 of CombatFindCoverPathSpeedController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x10 (an NiPointer), runs CombatFormObject's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatFindCoverPathSpeedControllerDtorView* object, unsigned int flags)
{
    NiRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatFindCoverPathSpeedController_scalar_deleting_dtor

// @f4 0x1411ce140  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_Abort {
extern "C" void CombatBehaviorContext_CombatBehaviorContextCover_Fail(void* self);

// The per-thread manager slot at .tls offset 0x8f0.
// src: reasoned name
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

// The thread's state object.
// src: reasoned name
struct ThreadState {
    char pad0[0x148];
    uint32_t mode;    // +0x148
    char pad14c[4];
    uint32_t flags;   // +0x150
    char pad154[0xc];
    ThreadState* sub;  // +0x160
};

// Clears the pending mode when the state allows it.
// src: reasoned name
void ClearPendingMode(void* self)
{
    ThreadState* state = static_cast<ThreadState*>(CombatBehaviorController_pCurrentThread);
    if (state->mode == 2) {
        uint32_t flags = state->flags;
        bool pending = ((flags >> 3) & 1) != 0;
        if (pending && (state->sub == NULL || state->sub->mode != 2)) {
            uint32_t cleared = flags & ~8u;
            state->mode = 0;
            state->flags = cleared;
        }
    }
    CombatBehaviorContext_CombatBehaviorContextCover_Fail(self);
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_Abort

// @f4 0x1411ce1b0  game/ai/combat/CombatBehaviorTreeNode.inl:287
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextCover_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Abort(BehaviorThread* thread)
{
    CombatBehaviorContext_CombatBehaviorContextCover_Abort(thread->stack + thread->frameOffset);
}

// @f4 0x1411ce1c0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_RandomChoiceChildSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class RandomChoiceChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_RandomChoiceChildSelector

// @f4 0x1411ce1f0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class RandomChanceChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411ce220  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAttackFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Abort

// @f4 0x1411ce250  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlindFireFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_Abort

// @f4 0x1411ce280  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorChangeCoverDirection {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorChangeCoverDirection;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorChangeCoverDirection

// @f4 0x1411ce2b0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverPosition_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorChangeCoverPosition;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverPosition_Abort

// @f4 0x1411ce2e0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorChangeCoverStance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_Abort

// @f4 0x1411ce310  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCoverAdvance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Abort

// @f4 0x1411ce340  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCoverFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Abort

// @f4 0x1411ce370  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCoverPairedRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Abort

// @f4 0x1411ce3a0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCoverRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Abort

// @f4 0x1411ce3d0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Abort

// @f4 0x1411ce400  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorIgnoreFailure;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Abort

// @f4 0x1411ce430  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorLoop;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_Abort

// @f4 0x1411ce460  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorWaitBehindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Abort

// @f4 0x1411ce490  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyFindFlankCover {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyFindFlankCover(Obj* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->m_refs); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cec30  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
// src: PC_PDB_2019 0x1411cec30 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.


// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};


// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};


// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};


template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (members)
template <class T>
class CombatPathingSearchPolicyTunnel : public T
{
public:
    float fTunnelCost;  // 18
    bool bTunneled;     // 1C
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1411cec30
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411ced30  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
// src: PC_PDB_2019 0x1411ced30 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.


// src: PDB 1.10.155 (members, the copy constructor, operator unsigned __int64)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    operator unsigned __int64() const
    {
        const unsigned int uiKey = (pNavMesh->QNavmeshID() << 16) | usTriangle;
        return uiKey;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;  // 08
};

// src: PDB 1.10.155 (member, the copy constructor)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation)
        : BSFastNavmeshTriHandle(arLocation), Location(arLocation.Location)
    {
    }

    NiPoint3 Location;  // 10
};


// src: PDB 1.10.155 (member, the constructor, operator char)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (members, FLAGS, the constructor)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;              // 20
    unsigned short usUserData;    // 24
    unsigned char ucGoalIndex;    // 26
    CombatFlagsT<char> Flags;     // 27
};

// src: PDB 1.10.155 (member, operator T*, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (CheckPreferredLocation)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};


// src: PDB 1.10.155 (members, CheckLocationPreferred; its body follows the game's own copy of it)
class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, ActorAttributes.fRadius);
    }

    uint8_t unknown000[0xC0];
    BSPathingActorAttributes ActorAttributes;          // C0
    uint8_t unknown0E0[0x78];
    NiPointer<CombatPathingSearchArea> spSearchArea;   // 158
    uint8_t unknown160[0x8];
};


template <class T, unsigned int Capacity>
class BSTSmallArray;

// src: PDB 1.10.155 (members, the destructor in slot 0, GetNodeConnections and IsGoalNode in slots 1 and 2,
// AddStartNode, AddNode; AddStartNode's body follows the game's own copy of it)
template <class NodeT, class EdgeT, unsigned int ConnectionCount>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<NodeT, EdgeT>* apNode,
                                    BSTSmallArray<AStarNode<NodeT, EdgeT>*, ConnectionCount>& arConnections) = 0;
    virtual bool IsGoalNode(const AStarNode<NodeT, EdgeT>* apNode) = 0;

    AStarNode<NodeT, EdgeT>* AddStartNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NodeT, EdgeT>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    AStarNode<NodeT, EdgeT>* AddNode(unsigned __int64 auiKey, const NodeT& arNode, float afCost, float afHeuristic);

    uint8_t unknown008[0x118];
    AStarNode<NodeT, EdgeT>* pStartAStarNode;  // 120
    uint8_t unknown128[0x40];
};

typedef AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> CombatAStarSearch;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

// src: PDB 1.10.155 (members, AddStartNode in slot 3, CreateSearchNode; CreateSearchNode's body follows the game's own
// copy of it)
class CombatNavmeshSearch : public CombatAStarSearch
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(
            arLocation, afDistance, ausUserData, aucGoalIndex,
            aFlags | (spRequest->CheckLocationPreferred(arLocation.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    uint8_t unknown168[0x8];
    NiPointer<CombatPathingRequest> spRequest;  // 170
    uint8_t unknown178[0x58];
};

class CombatCoverSearch;

// src: PDB 1.10.155 (member)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
};

// src: PDB 1.10.155 (member)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingRequest* pRequest;  // 08
    bool bBackwardSearch;            // 10
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PDB 1.10.155 (AddStartNode)
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    virtual CombatAStarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1411ced30
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411cee30  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411cee90  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411cf170  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf180  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf190  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf1a0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
void CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover(void *adjusted, void *original);

void CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void *object) {
  CombatPathRequest_Build_CombatPathingGoalPolicyFindFlankCover(static_cast<char *>(object) + 0x40, object);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf1b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CombatConnectedCoverLocation {
// BSTArray_Clear_CombatConnectedCoverLocation: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

struct SmallArray {
    void BSTArray_Clear_CombatConnectedCoverLocation(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray::BSTArray_Clear_CombatConnectedCoverLocation(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatConnectedCoverLocation

// @f4 0x1411cf1f0  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is CombatPathingRequest_ctor.
class CombatPathingRequest
{
public:
    CombatPathingRequest() throw();
    virtual ~CombatPathingRequest();
    virtual void Unk08();
    virtual void CopyTo(CombatPathingRequest* other);

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    uint32_t uiRefCount;              // 0x08
    char pad010[0x168 - 0x10];
};

// src: RTTI (class names)
class CombatNavmeshSearch;
class CombatCoverSearch;
class CombatPathingGoalPolicyFindFlankCover
{
public:
    CombatPathingGoalPolicyFindFlankCover() : a(0), b(0), c(0), d(0) {}

    CombatNavmeshSearch* a;                        // 0x168
    CombatCoverSearch* b;                        // 0x170
    char pad178[8];
    void* c;                        // 0x180
    void* d;                        // 0x188
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : flags(0x10000), flag(0) {}

    uint32_t flags;                 // 0x190
    uint8_t flag;                   // 0x194
};

// src: RTTI (vtable ??_7?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@6B@)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    CombatPathingRequestGeneric() {}
    virtual ~CombatPathingRequestGeneric();

    static void* operator new(size_t size) { return Allocate(size); }

    GoalPolicy goalPolicy;          // 0x168
    SearchPolicy searchPolicy;      // 0x190
};

template <class T>
class SmartPointer
{
public:
    SmartPointer& operator=(T* const& object)
    {
        T* old = pointer;
        if (object != old)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> FlankRequest;

// src: PC_PDB_2019 0x1411cf1f0
template <class Request>
class CombatPathRequest
{
public:
    Request* CloneRequest();

    SmartPointer<CombatPathingRequest> spRequest;
};

template <class Request>
Request* CombatPathRequest<Request>::CloneRequest()
{
    Request* clone = new Request();
    spRequest.pointer->CopyTo(clone);
    spRequest = clone;
    return (Request*)spRequest.pointer;
}

template FlankRequest* CombatPathRequest<FlankRequest>::CloneRequest();
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf2f0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatBehaviorUseCover {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover(void*);

void CombatPathT_CloneRequest_CombatBehaviorUseCover(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorUseCover

// @f4 0x1411cf300  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf310  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf320  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFindFlankCover(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf330  game/ai/combat/combatpathingrequestgeneric.inl:14
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindFlankCover {
extern "C" void CombatPathingRequest_CopyTo(void* self, void* other);

struct Cls {
    uint8_t unk00[0x168];
    void* unk168;
    void* unk170;
    uint32_t unk178;
    uint8_t unk17c[4];
    void* unk180;
    void* unk188;
    void* unk190;
};

struct RefCounted {
    volatile long refCount;
};

extern "C" void CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindFlankCover(Cls* self, Cls* apRequest)
{
    CombatPathingRequest_CopyTo(self, apRequest);
    void* rax = self->unk168;
    apRequest->unk168 = rax;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* rcx = apRequest->unk170;
    rax = self->unk170;
    if (rcx != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rax) + 8)->refCount);
        }
        apRequest->unk170 = rax;
        if (rcx != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rcx) + 8)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
            }
        }
    }
    apRequest->unk178 = self->unk178;
    apRequest->unk180 = self->unk180;
    apRequest->unk188 = self->unk188;
    apRequest->unk190 = self->unk190;
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf470  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
// src: RTTI. BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<
// CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>,
// CombatObjectBase>, virtual slot 1: creates the flank-cover path object (shared-path base, request fields cleared,
// flags 0/1).

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

class CombatObjectBase;
class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk08[0x98 - 0x08];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), unk20(0), unk28(0), flagA(0), flagB(1), done(false) {}

    void* target;          // +00
    void* targetObject;    // +08
    struct Cover { Cover() : p(0) {} void* p; } cover;   // +10
    char unk18[0x20 - 0x18];
    void* unk20;           // +20
    void* unk28;           // +28
    uint16_t flagA;        // +30
    uint16_t flagB;        // +32
    bool done;             // +34
};


class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return (Base*)new Derived;
}

template class BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,
                                             CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,
                                                                      CombatPathingSearchPolicyStandard>,
                                             CombatPathDestinationNone>,
                                 CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411cf510  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// Creates a CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<FindFlankCover,
// Standard>, DestinationNone> through its BSTDerivedCreator virtual slot 1.
// src: RTTI (BSTDerivedCreator for CoveredPath/FindFlankCover), virtual slot 1 (Create)

extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;   // src: RTTI (CombatPathT FindFlankCover vtable)

extern "C" void MemoryManager_UpdateInitState(void* allocator, void* state);
extern "C" void* MemoryManager_Allocate(void* allocator, size_t bytes, uint32_t a3, uint32_t a4);
extern "C" void CombatCoveredPath_ctor(void* object);

struct CombatPathFlankCover {
    void* vtable;              // 0x00
    uint8_t reserved[0x70];    // 0x08
    uint64_t pathNodes;        // 0x78
    uint64_t pathPoints;       // 0x80
    uint64_t coveredData;      // 0x88
    uint64_t unused;           // 0x90
    uint64_t goalData;         // 0x98
    uint64_t searchData;       // 0xa0
    volatile uint32_t pathFlags;        // 0xa8
    uint8_t state;             // 0xac
};

void* CreateFindFlankCoverPath()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* allocated = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, 0);
    if (allocated) {
        CombatCoveredPath_ctor(allocated);
        CombatPathFlankCover* path = (CombatPathFlankCover*)allocated;
        path->pathNodes = 0;
        path->pathPoints = 0;
        path->coveredData = 0;
        path->goalData = 0;
        path->searchData = 0;
        path->state = 0;
        path->pathFlags = 0x10000;
        path->vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
        return path;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf5b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime;
    float fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};
template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatCoverSearch;
class CombatPathingGoalPolicyFindFlankCover {
public:
    CombatPathingGoalPolicyFindFlankCover() : pRequest(0), pCover(0) {}
    CombatPathingRequest* pRequest;
    CombatCoverSearch* pCover;
    unsigned char flankState[8];
};
class CombatNavmeshSearch;
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatNavmeshSearch* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

class CombatPathDestinationNone {};

typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> FlankCoverPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1411cf5b0
CombatObjectBase* BSTDerivedCreator<FlankCoverPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(FlankCoverPath), 0, false);
    return new (storage) FlankCoverPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone

// @f4 0x1411cf6f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatChangePositionPathController {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController : public CombatObject {
    NiPointer<NiRefObject> path;
};

class CombatChangePositionPathController : public CombatPathController {
    unsigned flags;
public:
    CombatChangePositionPathController() : flags(0) {}
    virtual ~CombatChangePositionPathController();
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1411cf6f0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_Create_CombatChangePositionPathController

// @f4 0x1411cf760  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatFindCoverPathSpeedController {
// vftables (src: RTTI): NiRefObject and CombatFindCoverPathSpeedController.
extern const void* const NiRefObject_vftable[];
extern const void* const CombatFindCoverPathSpeedController_vftable[];
// NiRefObject::ms_uiObjects, the live object count.
extern long NiRefObject_ms_uiObjects;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatFindCoverPathSpeedController.
struct MagicCasterScript {
    MagicCasterScript()
    {
        refCount = 0;
        vftable = NiRefObject_vftable;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        target = NULL;
        vftable = CombatFindCoverPathSpeedController_vftable;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* target;                // 10
};

struct Creator {
    MagicCasterScript* BSTDerivedCreator_Create_CombatFindCoverPathSpeedController();
};

// src: RTTI - BSTDerivedCreator<CombatFindCoverPathSpeedController, ...>, virtual function slot 1: a new controller.
MagicCasterScript* Creator::BSTDerivedCreator_Create_CombatFindCoverPathSpeedController()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MagicCasterScript), 0, false);
    return memory ? new (memory) MagicCasterScript : NULL;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatFindCoverPathSpeedController

// @f4 0x1411cf7d0  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFindFlankCover {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorUseCover_2(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411cf7d0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& arspSolution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorUseCover_2(this, arspSolution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411cf7f0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindFlankCover {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindFlankCover;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindFlankCover
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindFlankCover* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindFlankCover* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindFlankCover(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindFlankCover* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x200, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x208, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFindFlankCover;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d0010  game/ai/combat/CombatPath.h:478
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover {
struct MemoryManager;
struct RequestSource;
struct RequestDestination;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct CombatPathingRequest
{
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

CombatPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorUseCover(void* storage, const RequestSource* source, const RequestDestination* destination);

struct RequestBuilder
{
    CombatPathingRequest* current;
    uint8_t sourceState[0x18];
    uint64_t destinationState;

    CombatPathingRequest* CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover();
};

CombatPathingRequest* RequestBuilder::CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x198, 0, false);
    CombatPathingRequest* request = storage
        ? CombatPathingRequestGeneric_ctor_CombatBehaviorUseCover(storage, reinterpret_cast<const RequestSource*>(sourceState),
                        reinterpret_cast<const RequestDestination*>(&destinationState))
        : nullptr;

    CombatPathingRequest* previous = current;
    if (request != previous)
    {
        if (request)
            _InterlockedIncrement(&request->uiRefCount);
        current = request;
        if (previous && !_InterlockedDecrement(&previous->uiRefCount))
            delete previous;
    }
    return current;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover
