// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <atomic>
#include <float.h>
#include <cstdint>
#include "shared/AStarNode.h"
#include "shared/ArrayCount.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathDestination.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathDestinationPoint.h"
#include "shared/CombatPathDestinationRef.h"
#include "shared/CombatPathIntrusiveObject.h"
#include "shared/CombatPathIntrusivePointer.h"
#include "shared/CombatPathPolicyPointer.h"
#include "shared/CombatPathRefCounted.h"
#include "shared/CombatPathRefOffset.h"
#include "shared/CombatPathRequestCovered.h"
#include "shared/CombatPathRequestLanding.h"
#include "shared/CombatPathRequestOrbit.h"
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
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/CountedRefHolder.h"
#include "shared/CountedRefObject.h"
#include "shared/DeletableObject.h"
#include "shared/EntryManager.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/Less.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/Member40_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ObjectRegistration.h"
#include "shared/OwnedRef.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/PolymorphicObject.h"
#include "shared/Registrant.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/VtableObject.h"
#include "shared/SourceStruct.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatPathController.h"
#include "shared/BSPathingSolution.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/BSPathingRequest.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathingGoalPolicySearch.h"
#include "shared/CombatPathingGoalPolicyFindAttackLocation.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatSharedPathT.h"
#include "fields/CombatCoveredPath.h"
#include "fields/BSPathingSolution.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatState.h"
#include "types/CombatCoveredPathParameters.h"
#include "types/BSNavmeshTriangle.h"
#include "types/CombatPathingRequestBuilder.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x1408ab200  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatCoveredPath_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatCoveredPath_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatCoveredPath_lambda_3917b636_operator_call

// @f4 0x1408ab250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoveredPath_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatCoveredPath_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatCoveredPath_lambda_4b841932_operator_call

// @f4 0x1408ab2e0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatCoveredPath_lambda_de0a6945_operator_call {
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

uint32_t CombatCoveredPath_lambda_de0a6945_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatCoveredPath_lambda_de0a6945_operator_call

// @f4 0x1408ab350  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatCoveredPath_lambda_2ebd2f63_operator_call {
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

uint32_t CombatCoveredPath_lambda_2ebd2f63_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatCoveredPath_lambda_2ebd2f63_operator_call

// @f4 0x1408ab3c0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatCoveredPath_lambda_ceabc43e_operator_call {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t CombatCoveredPath_lambda_ceabc43e_operator_call(CollisionPairQuery* query, CollisionShapeHeader* arShape)
{
    if (arShape->flags & 0x80) {
        if (Handle(arShape, query->other) != (arShape->flags & 1)) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatCoveredPath_lambda_ceabc43e_operator_call

// @f4 0x1408ab420  game/ai/combat/CombatCoveredPath.cpp:100
namespace ns_CombatCoveredPath_ctor {
extern long NiRefObject_ms_uiObjects;

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

class CombatObject;

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    CombatObject() {}
};

class CombatPathController;
class CombatPath : public CombatObject
{
public:
    CombatPath() : unk10(0), unk30(0)
    {
        unk20[0] = -3.402823466e+38F;
        unk20[1] = -3.402823466e+38F;
        unk20[2] = -3.402823466e+38F;
        unk20[3] = -3.402823466e+38F;
        unk38 = 0;
    }

    uint32_t unk10;
    void* unk18;
    float unk20[4];
    CombatPathController* unk30;
    uint32_t unk38;
};

struct PathLinks
{
    PathLinks() : unk00(0), unk08(0), unk10(0), unk18(0) {}
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};
struct PathPointer
{
    PathPointer() : object(0) {}
    void* object;
};
struct AITimer
{
    AITimer() : unk00(-3.402823466e+38F), unk04(-3.402823466e+38F) {}
    float unk00;
    float unk04;
};
// src: RTTI
class CombatCoveredPath : public CombatPath
{
public:
    CombatCoveredPath();
    void* unk40;
    PathLinks unk48;
    PathPointer unk68;
    AITimer unk70;
};
CombatCoveredPath::CombatCoveredPath()
{
}
}   // namespace ns_CombatCoveredPath_ctor

// @f4 0x1408ab4a0  game/ai/combat/CombatCoveredPath.cpp:107
namespace ns_CombatCoveredPath_ctor_Actor {

struct AITimer
{
    uint32_t mTime;
    uint32_t mLastUpdateTime;
};

class CombatPath;
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatAimController;
class CombatSuppressiveFireBehavior;
struct CombatCoveredPath
{
    void* vftable;
    __declspec(align(64)) uint32_t eInternalState;
    CombatPath* spCoveredPath;
    CombatCoverLocation* spCoverLocation;
    CombatCoverSearchResult* spCoverSearchResult;
    CombatAimController* spAimController;
    CombatSuppressiveFireBehavior* spSuppressiveFireBehavior;
    AITimer CoverTimer;
};

extern unsigned char CombatCoveredPath_vftable[];
void CombatPath_ctor(void*, Actor*, uint64_t);

void* CombatCoveredPath_ctor_Actor(CombatCoveredPath* apThis, Actor* apActor, uint64_t aParameters)
{
    CombatPath_ctor(apThis, apActor, aParameters);
    apThis->vftable = CombatCoveredPath_vftable;
    apThis->eInternalState = 0;
    apThis->spCoveredPath = 0;
    apThis->spCoverLocation = 0;
    apThis->spCoverSearchResult = 0;
    (&apThis->spAimController)[0] = 0;
    apThis->spSuppressiveFireBehavior = 0;
    void* result = apThis;
    apThis->CoverTimer.mTime = 0xff7fffff;
    apThis->CoverTimer.mLastUpdateTime = 0xff7fffff;
    return result;
}
}   // namespace ns_CombatCoveredPath_ctor_Actor

// @f4 0x1408ab4f0  game/ai/combat/CombatCoveredPath.cpp:112
namespace ns_CombatCoveredPath_dtor {
struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long m_uiRefCount;

    void Release()
    {
        long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (remaining == 0) {
            DeleteThis();
        }
    }
};

void CombatCoveredPath_LeaveCoverLocation(void* self);
void CombatPath_dtor(void* self);

struct CombatCoveredPath {
    virtual ~CombatCoveredPath();
    unsigned char baseData[0x40];
    NiRefObject* member48;
    NiRefObject* member50;
    NiRefObject* member58;
    NiRefObject* member60;
    NiRefObject* member68;
};

// src: RTTI (vtable ??_7CombatCoveredPath@@6B@; dtor symbol ??1CombatCoveredPath@@UEAA@XZ)
CombatCoveredPath::~CombatCoveredPath()
{
    CombatCoveredPath_LeaveCoverLocation(this);
    if (member68) member68->Release();
    if (member60) member60->Release();
    if (member58) member58->Release();
    if (member50) member50->Release();
    if (member48) member48->Release();
    CombatPath_dtor(this);
}
}   // namespace ns_CombatCoveredPath_dtor

// @f4 0x1408ab590  game/ai/combat/CombatCoveredPath.cpp:119
void CombatCoveredPath_UpdateCover(__int64);
void CombatCoveredPath_UpdateCoveredPath(__int64);
void CombatCoveredPath_UpdateQueuedPath(__int64);
void CombatPath_Update(__int64);
void CombatPath_SetLastState(__int64, int);

void CombatCoveredPath_Update(__int64 obj)
{
    unsigned int value;
    value = ((fields::CombatCoveredPath *)obj)->eState;
    if (value + -4 > 2) {
        CombatPath_SetLastState(obj, value);
        if ((((unsigned int)((fields::CombatCoveredPath *)obj)->eInternalState - 7) & -3) != 0) {
            if (*(__int64 *)&((fields::CombatCoveredPath *)obj)->spCoveredPath_m_pObject != 0) {
                CombatCoveredPath_UpdateCoveredPath(obj);
                return;
            }
            if (*(__int64 *)&((fields::CombatCoveredPath *)obj)->spCoverLocation_m_pObject == 0) goto done;
            if (((unsigned char)((unsigned int)((fields::CombatCoveredPath *)obj)->Flags_Flags >> 13) & 1) == 0) goto done;
            CombatCoveredPath_UpdateCover(obj);
            return;
        }
        CombatCoveredPath_UpdateQueuedPath(obj);
        return;
    }
    if (value != 4) return;
    done:
    CombatPath_Update(obj);
    return;
    return;
}

// @f4 0x1408ab620  game/ai/combat/CombatCoveredPath.cpp:597
namespace ns_CombatCoveredPath_Queue {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0x40; virtual slot 26 cancels it.
class CombatCoveredPath {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unk08();
    virtual void Unk09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual void GetPathingRequest();
    virtual void GetPathType();
    virtual void GetRequestType();
    virtual void BuildRequest();
    virtual void UpdateDestination();
    virtual void SetupDestination();
    virtual void SetupRequest();
    virtual void StartRequest();
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t eState;         // 14
    char unk18[0x28];
    uint32_t eInternalState;    // 40
};

void CombatPath_SetState(CombatCoveredPath* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void CombatCoveredPath_Queue(CombatCoveredPath* request)
{
    if (request->eState - 5 > 1) {
        request->Cancel();
    }
    CombatPath_SetState(request, 7);
    request->eInternalState = 7;
}
}   // namespace ns_CombatCoveredPath_Queue

// @f4 0x1408ab660  game/ai/combat/CombatCoveredPath.cpp:580
namespace ns_CombatCoveredPath_Start {
struct CombatCoveredPath;
struct Object2;

struct CombatCoveredPath
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf8();
    virtual void vf9();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf13();
    virtual void vf14();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual Object2* GetRequest();
    virtual void GetPathingRequest();
    virtual void GetPathType();
    virtual void GetRequestType();
    virtual void BuildRequest();
    virtual void UpdateDestination();
    virtual void SetupDestination();
    virtual void SetupRequest();
    virtual void StartRequest();
    virtual void* QueueRequest();
    uint8_t pad8[0xc];
    int eState; // +0x14
    uint8_t pad18[0x28];
    int eInternalState; // +0x40
};

struct Object2
{
    uint8_t pad0[0x144];
    unsigned int m144; // +0x144
};

void CombatCoveredPath_BeginPath(CombatCoveredPath*);
void* CombatPath_SetState(CombatCoveredPath*, int);

void CombatCoveredPath_Start(CombatCoveredPath* apThis)
{
    int value3;
    void* result;
    Object2* result2;
    void* result3;
    if (apThis->eInternalState != 8)
    {
        if (((unsigned int)(apThis->eState - 5)) > 1)
        {
            result = apThis->QueueRequest();
        }
        if (apThis->eState == 2)
        {
            result2 = apThis->GetRequest();
            if (!((((uint8_t)(result2->m144 >> 1) & 1)) == 0 || ((*(unsigned char*)&result2->m144) & 1) == 0))
            {
                value3 = 2;
                goto L_55;
            }
        }
        value3 = 1;
        L_55: ;
        result3 = CombatPath_SetState(apThis, value3);
        apThis->eInternalState = 7;
        return;
    }
    CombatCoveredPath_BeginPath(apThis);
}
}   // namespace ns_CombatCoveredPath_Start

// @f4 0x1408ab6e0  game/ai/combat/CombatCoveredPath.cpp:609
namespace ns_CombatCoveredPath_SetSpeed_CombatPath {
// src: reasoned name. The listener told about changes (virtual slots 13 and 14).
class CombatPath {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unk08();
    virtual void Unk09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void SetValue(float value);    // 0D (reasoned name)
    virtual void SetState(uint32_t state);  // 0E (reasoned name)
};

// src: reasoned name. An object with a listener at +0x48.
struct CombatCoveredPath {
    char unk00[0x48];
    CombatPath* spCoveredPath;  // 48
};

void CombatPath_SetSpeed_SPEED(CombatCoveredPath* object, uint32_t state);  // sets the state

// src: reasoned name. Sets the state and tells the listener, when there is one.
void CombatCoveredPath_SetSpeed_CombatPath(CombatCoveredPath* object, uint32_t aeSpeed)
{
    CombatPath_SetSpeed_SPEED(object, aeSpeed);
    if (object->spCoveredPath) {
        object->spCoveredPath->SetState(aeSpeed);
    }
}
}   // namespace ns_CombatCoveredPath_SetSpeed_CombatPath

// @f4 0x1408ab720  game/ai/combat/CombatCoveredPath.cpp:618
namespace ns_CombatCoveredPath_SetSpeed_float {
// src: reasoned name. The listener told about changes (virtual slots 13 and 14).
class CombatPath {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unk08();
    virtual void Unk09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void SetValue(float value);    // 0D (reasoned name)
    virtual void SetState(uint32_t state);  // 0E (reasoned name)
};

// src: reasoned name. An object with a listener at +0x48.
struct CombatCoveredPath {
    char unk00[0x48];
    CombatPath* spCoveredPath;  // 48
};

void CombatPath_SetSpeed_float(CombatCoveredPath* object, float value);  // sets the value

// src: reasoned name. Sets the value and tells the listener, when there is one.
void CombatCoveredPath_SetSpeed_float(CombatCoveredPath* object, float afSpeed)
{
    CombatPath_SetSpeed_float(object, afSpeed);
    if (object->spCoveredPath) {
        object->spCoveredPath->SetValue(afSpeed);
    }
}
}   // namespace ns_CombatCoveredPath_SetSpeed_float

// @f4 0x1408ab760  game/ai/combat/CombatCoveredPath.cpp:628
namespace ns_CombatCoveredPath_SetAccelerationDecelerationMult {
struct CombatPath;

struct PathFollower
{
    struct Dispatch
    {
        void (*operations[15])();
        void (*update)(PathFollower* follower, float elapsed, float movement);
    };

    const Dispatch* dispatch;
};

struct CombatPath
{
    uint8_t pathState[0x48];
    PathFollower* follower;
};

void CombatPath_SetAccelerationDecelerationMult(CombatPath* path, float elapsed, float movement);

void CombatCoveredPath_SetAccelerationDecelerationMult(CombatPath* path, float afAccelerationMult, float afDecelerationMult)
{
    CombatPath_SetAccelerationDecelerationMult(path, afAccelerationMult, afDecelerationMult);
    PathFollower* follower = path->follower;
    if (follower)
        follower->dispatch->update(follower, afAccelerationMult, afDecelerationMult);
}
}   // namespace ns_CombatCoveredPath_SetAccelerationDecelerationMult

// @f4 0x1408ab7b0  game/ai/combat/CombatCoveredPath.cpp:638
namespace ns_CombatCoveredPath_GetPathDestination {
class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 (pointer types and intrusive policy)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};


// src: PC_PDB_2019 (template name); storage and count use the shared array bases.
template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 (class layout)
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& other);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PC_PDB_2019 (class name); location and stride inferred from indexing.
class BSPathingNode
{
public:
    BSPathingLocation Location;

private:
    uint64_t unresolved030, unresolved038, unresolved040;
};

// src: PC_PDB_2019 (class and method names); array layout inferred from its allocator and count.
class BSPathingSolution
{
public:
    BSPathingNode* GetLastNode()
    {
        if (nodes.GetSize() == 0)
            return nullptr;
        return &nodes[nodes.GetSize() - 1];
    }

private:
    uint64_t unresolved000, unresolved008, unresolved010, unresolved018;
    uint64_t unresolved020, unresolved028, unresolved030, unresolved038;
    uint64_t unresolved040, unresolved048, unresolved050, unresolved058;
    uint64_t unresolved060, unresolved068, unresolved070, unresolved078;
    uint64_t unresolved080, unresolved088;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;
};

// src: PC_PDB_2019 (class name); solution field inferred from its node array.
class CombatPathingRequest
{
private:
    uint64_t unresolved000, unresolved008, unresolved010, unresolved018;
    uint64_t unresolved020, unresolved028, unresolved030, unresolved038;
    uint64_t unresolved040, unresolved048, unresolved050, unresolved058;
    uint64_t unresolved060, unresolved068, unresolved070, unresolved078;
    uint64_t unresolved080, unresolved088, unresolved090, unresolved098;
    uint64_t unresolved0A0, unresolved0A8, unresolved0B0, unresolved0B8;
    uint64_t unresolved0C0, unresolved0C8, unresolved0D0, unresolved0D8;
    uint64_t unresolved0E0, unresolved0E8, unresolved0F0, unresolved0F8;
    uint64_t unresolved100, unresolved108, unresolved110, unresolved118;
    uint64_t unresolved120, unresolved128, unresolved130, unresolved138;
    uint64_t unresolved140, unresolved148, unresolved150, unresolved158;
    uint64_t unresolved160, unresolved168;

public:
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 (class and destination member); request accessor inferred from use.
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void UnresolvedVirtual01();
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual void UnresolvedVirtual16();
    virtual const CombatPathingRequest* GetPathingRequest() const;

private:
    uint64_t unresolved008, unresolved010, unresolved018, unresolved020;
    uint64_t unresolved028, unresolved030, unresolved038;
};

// src: PC_PDB_2019 (class layout)
class CombatCoveredPath : public CombatPath
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

private:
    uint32_t eInternalState;
    NiPointer<CombatPath> spCoveredPath;
};

// src: PC_PDB_2019 0x1408ab7b0
bool CombatCoveredPath::GetPathDestination(BSPathingLocation& arDestination) const
{
    const CombatPath& basePath = *this;
    const CombatPath* coveredPath = spCoveredPath;
    bool foundDestination = true;
    if (coveredPath)
    {
        const CombatPathingRequest& request = *coveredPath->GetPathingRequest();
        arDestination = request.spSolution->GetLastNode()->Location;
    }
    else
    {
        foundDestination = basePath.CombatPath::GetPathDestination(arDestination);
    }

    return foundDestination;
}
}   // namespace ns_CombatCoveredPath_GetPathDestination

// @f4 0x1408ab970  game/ai/combat/CombatCoveredPath.cpp:687
// src: reasoned name. An object tested before the general check: flags at +0x38, a kind at +0x40 and two links.
struct GatedObject {
    char unk00[0x38];
    uint32_t flags;  // 38
    char unk3C[4];
    int32_t kind;    // 40
    char unk44[4];
    void* first;     // 48
    void* second;    // 50

    bool IsHeld() const { return (flags >> 13) & 1; }
};

bool CombatPath_CheckFinalPathSegment(GatedObject* object);  // the general check

// src: reasoned name. False while the object is linked (or held through its second link) or of kind 7; else the
// general check.
bool CombatCoveredPath_CheckFinalPathSegment(GatedObject* object)
{
    if (object->first || (object->second && object->IsHeld())) {
        return false;
    }
    if (object->kind != 7) {
        return CombatPath_CheckFinalPathSegment(object);
    }
    return false;
}

// @f4 0x1408abc70  game/ai/combat/CombatCoveredPath.cpp:695
namespace ns_CombatCoveredPath_SaveGame {
struct CombatCoveredPath;


struct CombatCoveredPath
{
	char pad00[0x40];
	Member40_Object k40;
	unsigned __int64 spCoveredPath;
	unsigned __int64 spCoverLocation;
	unsigned __int64 spCoverSearchResult;
	unsigned __int64 spAimController;
	unsigned __int64 spSuppressiveFireBehavior;
	AITimer CoverTimer;
};

void CombatPath_SaveGame();
void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatObjectT_Save_CombatSharedObject(unsigned __int64, unsigned __int64);
unsigned __int64 AITimer_SaveGame(void*, unsigned __int64);
void BGSSaveGameBuffer_SaveDataEndian(unsigned __int64, void*, unsigned int, unsigned int, unsigned int);

void CombatCoveredPath_SaveGame(CombatCoveredPath* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatPath_SaveGame();
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spCoveredPath);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spCoverLocation);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spCoverSearchResult);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spAimController);
	CombatObjectT_Save_CombatSharedObject(apSaveGameBuffer, apThis->spSuppressiveFireBehavior);
	unsigned __int64 saveGame = AITimer_SaveGame(&apThis->CoverTimer, apSaveGameBuffer);
	unsigned __int64 v0 = saveGame;
	BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &apThis->k40, 4, 4, 0);
}
}   // namespace ns_CombatCoveredPath_SaveGame

// @f4 0x1408abd00  game/ai/combat/CombatCoveredPath.cpp:711
namespace ns_CombatCoveredPath_LoadGame {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual void s1();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};
struct vc4 {
    virtual void s0();
    virtual void s1();
};
struct vc5 {
    virtual void s0();
    virtual __int64 s1();
};

extern unsigned char CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatCoveredPath[];
extern unsigned char CombatEventT_CombatSuppressiveFireRequest_uiEventID[];
__int64 BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(__int64, __int64);
__int64 CombatEventSource_Register(__int64, int, __int64);
void CombatPtr_ctor(__int64, __int64);
void BGSLoadGameBuffer_LoadDataEndian(__int64, __int64, int, int);
void AITimer_LoadGame(__int64, __int64);
__int64 CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(__int64);
__int64 CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(__int64);
void CombatPath_LoadGame();

void CombatCoveredPath_LoadGame(__int64 self, __int64 apLoadGameBuffer)
{
    struct { __int64 q[5]; } spactor;

    __int64 combatObjectSaveLoadManager;
    __int64 v1033;
    unsigned int v1034;
    __int64 v1035;

    __int64 combatObjectSaveLoadManager2;
    __int64 v1063;
    __int64 v1064;

    __int64 combatObjectSaveLoadManager3;
    __int64 v1092;
    __int64 v1093;

    __int64 combatObjectSaveLoadManager4;
    __int64 v1121;
    __int64 v1122;

    __int64 combatObjectSharedSaveLoadManager;
    __int64 v1150;
    __int64 v1151;
    __int64 v1165;

    unsigned int v1180;
    __int64 v1181;


    unsigned int v1197;
    __int64 v1198;
    __int64 v1199;
    int v_lh0;
    __int64 v1204;
    __int64 v1213;
    unsigned int v1214;
    __int64 v1215;

    unsigned int v1230;
    __int64 v1231;
    __int64 v1232;
    __int64 v1233;
    __int64 v1246;
    unsigned int interlockedDecrement;
    __int64 v1249;
    __int64 t4;
    int t6;
    __int64 t8;
    int t10;
    __int64 t16;
    int t18;
    __int64 t20;
    int t22;
    __int64 t28;
    int t30;
    __int64 t32;
    int t34;
    __int64 t40;
    int t42;
    __int64 t44;
    int t46;
    __int64 t52;
    int t54;
    __int64 t56;
    int t58;
    unsigned char t72;
    __int64 t79;
    unsigned int t81;


    CombatPath_LoadGame();

    combatObjectSaveLoadManager = (__int64)CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager((__int64)(apLoadGameBuffer));
    v1033 = (__int64)(*(__int64*)((char*)(self) + 72));
    v1034 = (unsigned int)((int)(-1));
    if (v1033 != combatObjectSaveLoadManager) {
        if (combatObjectSaveLoadManager != (__int64)0) {
            t4 = (__int64)((__int64)&*(int*)((char*)(combatObjectSaveLoadManager) + 8));
            t6 = (int)_InterlockedIncrement((long*)(t4));
        }
        *(__int64*)((char*)(self) + 72) = (__int64)(combatObjectSaveLoadManager);
        if (v1033 != (__int64)0) {
            t8 = (__int64)((__int64)&*(int*)((char*)(v1033) + 8));
            t10 = (int)_InterlockedDecrement((long*)(t8));
            if (t10 == (int)0) {
                v1035 = (__int64)(*(__int64*)((char*)(v1033)));
                ((NiRefObject*)(v1033))->s1();
            }
        }
    }

    combatObjectSaveLoadManager2 = (__int64)CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager((__int64)(apLoadGameBuffer));
    v1063 = (__int64)(*(__int64*)((char*)(self) + 80));
    if (v1063 != combatObjectSaveLoadManager2) {
        if (combatObjectSaveLoadManager2 != (__int64)0) {
            t16 = (__int64)((__int64)&*(int*)((char*)(combatObjectSaveLoadManager2) + 8));
            t18 = (int)_InterlockedIncrement((long*)(t16));
        }
        *(__int64*)((char*)(self) + 80) = (__int64)(combatObjectSaveLoadManager2);
        if (v1063 != (__int64)0) {
            t20 = (__int64)((__int64)&*(int*)((char*)(v1063) + 8));
            t22 = (int)_InterlockedDecrement((long*)(t20));
            if (t22 == (int)0) {
                v1064 = (__int64)(*(__int64*)((char*)(v1063)));
                ((vc1*)(v1063))->s1();
            }
        }
    }

    combatObjectSaveLoadManager3 = (__int64)CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager((__int64)(apLoadGameBuffer));
    v1092 = (__int64)(*(__int64*)((char*)(self) + 88));
    if (v1092 != combatObjectSaveLoadManager3) {
        if (combatObjectSaveLoadManager3 != (__int64)0) {
            t28 = (__int64)((__int64)&*(int*)((char*)(combatObjectSaveLoadManager3) + 8));
            t30 = (int)_InterlockedIncrement((long*)(t28));
        }
        *(__int64*)((char*)(self) + 88) = (__int64)(combatObjectSaveLoadManager3);
        if (v1092 != (__int64)0) {
            t32 = (__int64)((__int64)&*(int*)((char*)(v1092) + 8));
            t34 = (int)_InterlockedDecrement((long*)(t32));
            if (t34 == (int)0) {
                v1093 = (__int64)(*(__int64*)((char*)(v1092)));
                ((vc2*)(v1092))->s1();
            }
        }
    }

    combatObjectSaveLoadManager4 = (__int64)CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager((__int64)(apLoadGameBuffer));
    v1121 = (__int64)(*(__int64*)((char*)(self) + 96));
    if (v1121 != combatObjectSaveLoadManager4) {
        if (combatObjectSaveLoadManager4 != (__int64)0) {
            t40 = (__int64)((__int64)&*(int*)((char*)(combatObjectSaveLoadManager4) + 8));
            t42 = (int)_InterlockedIncrement((long*)(t40));
        }
        *(__int64*)((char*)(self) + 96) = (__int64)(combatObjectSaveLoadManager4);
        if (v1121 != (__int64)0) {
            t44 = (__int64)((__int64)&*(int*)((char*)(v1121) + 8));
            t46 = (int)_InterlockedDecrement((long*)(t44));
            if (t46 == (int)0) {
                v1122 = (__int64)(*(__int64*)((char*)(v1121)));
                ((vc3*)(v1121))->s1();
            }
        }
    }

    combatObjectSharedSaveLoadManager = (__int64)CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager((__int64)(apLoadGameBuffer));
    v1150 = (__int64)(*(__int64*)((char*)(self) + 104));
    if (v1150 != combatObjectSharedSaveLoadManager) {
        if (combatObjectSharedSaveLoadManager != (__int64)0) {
            t52 = (__int64)((__int64)&*(int*)((char*)(combatObjectSharedSaveLoadManager) + 8));
            t54 = (int)_InterlockedIncrement((long*)(t52));
        }
        *(__int64*)((char*)(self) + 104) = (__int64)(combatObjectSharedSaveLoadManager);
        if (v1150 != (__int64)0) {
            t56 = (__int64)((__int64)&*(int*)((char*)(v1150) + 8));
            t58 = (int)_InterlockedDecrement((long*)(t56));
            if (t58 == (int)0) {
                v1151 = (__int64)(*(__int64*)((char*)(v1150)));
                ((vc4*)(v1150))->s1();
            }
        }
    }
    v1165 = (__int64)(self + (__int64)112);

    AITimer_LoadGame((__int64)(v1165), (__int64)(apLoadGameBuffer));
    v1180 = (unsigned int)((int)4);
    v1181 = (__int64)(self + (__int64)64);


    BGSLoadGameBuffer_LoadDataEndian((__int64)(apLoadGameBuffer), (__int64)(v1181), (int)((int)(v1180)), (int)((int)(v1180)));
    v1197 = (unsigned int)(*(unsigned int*)((char*)(self) + 16));
    v1198 = (__int64)((__int64)&spactor);
    v1199 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1197);
    *(__int64*)((char*)((__int64)&spactor)) = (__int64)((__int64)0);
    v1204 = (__int64)BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((__int64)(v1199), (__int64)(v1198));
    v1213 = (__int64)(*(__int64*)((char*)((__int64)&spactor)));
    if (v1213 != (__int64)0) {
        if ((__int64)*(__int64*)((char*)(v1213) + 808) != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(self) + 80) != (__int64)0) {
                v1214 = (unsigned int)(*(unsigned int*)((char*)(self) + 56));
                unsigned int v1214b = v1214 >> 13;
                t72 = (unsigned char)((unsigned char)(v1214b) & (unsigned char)1);
                if (t72 != (unsigned char)0) {
                    v1215 = (__int64)((__int64)&spactor + (__int64)16);

                    CombatPtr_ctor((__int64)(v1215), (__int64)(self));
                    v1230 = (unsigned int)((int)(*(int*)CombatEventT_CombatSuppressiveFireRequest_uiEventID));
                    v1231 = (__int64)((__int64)CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatCoveredPath);
                    *(__int64*)((char*)((__int64)&spactor) + 32) = (__int64)(v1231);
                    v1232 = (__int64)(*(__int64*)((char*)(v1213) + 808));
                    v1233 = (__int64)((__int64)&spactor + (__int64)16);
                    v1204 = (__int64)CombatEventSource_Register((__int64)(v1232), (int)((int)(v1230)), (__int64)(v1233));
                }
            }
        }
        v1246 = (__int64)(v1213 + (__int64)32);
        t79 = (__int64)((__int64)&*(int*)((char*)(v1246) + 8));
        interlockedDecrement = (int)_InterlockedDecrement((long*)(t79));
        t81 = (unsigned int)(interlockedDecrement & (unsigned int)1023);
        if (t81 == (unsigned int)0) {
            v1249 = (__int64)(*(__int64*)((char*)(v1246)));
            v1204 = (__int64)((vc5*)(v1246))->s1();
        }
    }
}
}   // namespace ns_CombatCoveredPath_LoadGame

// @f4 0x1408abed0  game/ai/combat/CombatCoveredPath.cpp:279
namespace ns_CombatCoveredPath_UpdateCover {


template <>
class NiPointer<Actor>
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
    }
    NiPointer& operator=(Actor* apObject)
    {
        if (m_pObject != apObject)
        {
            Actor* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator Actor*() const { return m_pObject; }
    Actor* operator->() const { return m_pObject; }
    Actor& operator*() const { return *m_pObject; }

    Actor* m_pObject;
    Actor* m_uiRefCount;
};

struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern float AITimer_fTimer;
extern float fCombatCoveredPathUpdateTime_uValue_str;
extern float fCombatCoveredPathPeekTime_uValue_str;

extern "C" bool CombatCoverActorUtilities_StartAttackFromCover(Actor* actor);

struct AITimer
{
    float fStartTime;
    float fTargetTime;

    void Reset(float fT, float fI) { fStartTime = fT; fTargetTime = fI; }
    void ExtendTo(float fT) { fTargetTime = fT + AITimer_fTimer - fStartTime; }
};

class CombatAimController : public NiRefObject
{
public:
    int unk10;
    int unk14;
    int AimLocation_x;
    int AimLocation_y;
    int AimLocation_z;
    int hTarget_iBits;
    int ePriority;
    int eCurrentPriority;
    int uiOwnerID;
    unsigned int uiFlags;

    bool IsBitSet(unsigned int uiBit) const { return (uiFlags & (1u << uiBit)) != 0; }
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
    int ThreatLocation_x;
    int ThreatLocation_y;
    int ThreatLocation_z;
    unsigned int uiShotsLeft;
    unsigned int uiShotsTotal;
};

class CombatPath
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle() const { return hActor; }

    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0c;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    int eState;
    int eLastState;
    int eSpeed;
    int RetryTimer_fStartTime;
    int RetryTimer_fTargetTime;
    int WaitTimer_fStartTime;
    int WaitTimer_fTargetTime;
    int unk30;
    int unk34;
    int Flags_Flags;
    int unk3c;
};

class CombatCoveredPath : public CombatPath
{
protected:
    void Repath();
    void UpdateCover();

    int eInternalState;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CoverTimer;
};

// src: PC_PDB_2019 0x1408abed0
void CombatCoveredPath::UpdateCover()
{
    float fCurrentTime = CoverTimer.fStartTime;
    float fMaxTime = AITimer_fTimer;
    float fRemaining = fMaxTime - fCurrentTime;
    if (!(fRemaining >= CoverTimer.fTargetTime))
        return;
    CoverTimer.ExtendTo(fCombatCoveredPathUpdateTime_uValue_str);

    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(GetActorHandle(), spactor);

    Actor* pActor = spactor;

    if (pActor != 0)
    {
        CombatAimController* pAim = spAimController;
        if (pAim != 0)
        {
            if (!pAim->IsBitSet(0))
            {
                goto doAttack;
            }
            if (pAim->IsBitSet(14))
            {
            doAttack:
                if (CombatCoverActorUtilities_StartAttackFromCover(pActor))
                {
                    spAimController->uiFlags &= 0xffffbfffu;
                    CoverTimer.Reset(AITimer_fTimer, fCombatCoveredPathPeekTime_uValue_str);
                    goto releaseActor;
                }
            }
        }
    }

    {
        CombatSuppressiveFireBehavior* pBehavior = spSuppressiveFireBehavior;
        if (pBehavior != 0)
        {
            if (!pBehavior->uiShotsLeft ||
                pBehavior->m_uiRefCount < (pBehavior->uiShotsLeft != pBehavior->uiShotsTotal ? 2u : 1u))
            {
                spSuppressiveFireBehavior = 0;
            }
            else
            {
                goto releaseActor;
            }
        }
    }
    Repath();

releaseActor:
    if (spactor.m_pObject)
        spactor.m_pObject->DecRefCount();
}
}   // namespace ns_CombatCoveredPath_UpdateCover

// @f4 0x1408acd60  game/ai/combat/CombatCoveredPath.cpp:484
namespace ns_CombatCoveredPath_StartQueuedPath {
class BGSLoadGameBuffer;
class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatSuppressiveFireBehavior;


// Stand-in for the combat flag word: the accessors the combat code uses on it.
template <class T>
struct CombatFlagsT
{
    T Flags;

    bool IsSet(unsigned int bit) const
    {
        return ((Flags >> bit) & 1) != 0;
    }

    void ClearFlag(T mask)
    {
        Flags &= ~mask;
    }
};

// Stand-in for the path request: only the flag word's offset is known; the rest is left as gaps.
class CombatPathingRequest
{
public:
    enum FLAG_BIT
    {
        FINISHED = 0,
        BUILT = 1,
    };

    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint32_t : 32;
    CombatFlagsT<unsigned int> Flags;
};

// Stand-in for the combat object base: the virtual slots up to the path's own.
class CombatObject
{
public:
    virtual ~CombatObject() = 0;
    virtual void DeleteThis() = 0;
    virtual unsigned int GetObjectType() = 0;
    virtual void SaveGame(BGSSaveGameBuffer* buffer) = 0;
    virtual void LoadGame(BGSLoadGameBuffer* buffer) = 0;

    unsigned int uiRefCount;
};

// Stand-in for the base path: virtual slots in vtable order, members at their offsets.
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9,
        STATE_COUNT = 10
    };

    enum SPEED
    {
        SPEED_NONE = 0,
    };

    enum FLAG
    {
        HAS_CHILD_PATH = 2,
    };

    virtual void Update() = 0;
    virtual void Queue() = 0;
    virtual void Start() = 0;
    virtual void* GetPathDestination(unsigned int index) = 0;
    virtual bool GetPathDestination(BSPathingLocation& location) const = 0;
    virtual bool GetPathDistance(float& distance) const = 0;
    virtual bool CheckFinalPathSegment() const = 0;
    virtual bool CalculatePathLocation(float distance, NiPoint3& location) const = 0;
    virtual void SetSpeed(float speed) = 0;
    virtual void SetSpeed(SPEED speed) = 0;
    virtual void SetAccelerationDecelerationMult(float acceleration, float deceleration) = 0;
    virtual void* GetPathRequest(unsigned int index) = 0;
    virtual CombatPathingRequest* GetRequest() = 0;
    virtual BSPathingRequest* GetPathingRequest() = 0;
    virtual unsigned int GetPathType() = 0;
    virtual unsigned int GetRequestType() = 0;
    virtual void BuildRequest(CombatFlagsT<int64_t> flags) = 0;
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;

protected:
    bool StartQueuedPath();
    void SetState(STATE state);
    bool QFollowing() const { return eState == FOLLOWING; }
    bool QFinished() const { return eState == COMPLETED || eState == FAILED; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// The covered path (the class whose function this is): members at their offsets.
class CombatCoveredPath : public CombatPath
{
protected:
    bool StartQueuedPath();

    STATE eInternalState;
    NiPointer<CombatPath> spCoveredPath;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CoverTimer;
};

// src: PC_PDB_2019 0x1408acd60
bool CombatCoveredPath::StartQueuedPath()
{
    STATE eNextState;

    if (eInternalState == NONE)
    {
        if (!QFinished())
            QueueRequest();

        if (QFollowing())
        {
            CombatPathingRequest* pRequest;
            // Q14: the request is fetched on both arms of this test (the state is NONE here); the two
            // assignments give the request pointer its own register for the flag tests below.
            if (eInternalState == NONE)
                pRequest = GetRequest();
            else
                pRequest = GetRequest();

            if (pRequest->Flags.IsSet(CombatPathingRequest::BUILT) && pRequest->Flags.IsSet(CombatPathingRequest::FINISHED))
                eNextState = FOLLOWING;
            else
                eNextState = BUILDING;
        }
        else
            eNextState = BUILDING;

        SetState(eNextState);
        eInternalState = QUEUED;
        return true;
    }

    if (CombatPath::StartQueuedPath())
    {
        eNextState = FOLLOWING;
        SetState(eNextState);
        eInternalState = eNextState;
        Flags.ClearFlag(HAS_CHILD_PATH);
        return true;
    }

    return false;
}
}   // namespace ns_CombatCoveredPath_StartQueuedPath

// @f4 0x1408ace20  game/ai/combat/CombatCoveredPath.cpp:502
namespace ns_CombatCoveredPath_BeginPath {
// src: modding community (NiRefObject: reference count at 0x08)
struct CombatCoverSearchResult
{
    virtual ~CombatCoverSearchResult();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: reasoned
class CombatPath;
struct CombatCoveredPath
{
    void CombatCoveredPath_BeginPath();
    void CombatPath_SetState(int32_t state); // sets the state
    void CombatCoveredPath_LeaveCoverLocation();
    bool CombatCoveredPath_StartCoveredPath();
    bool CombatCoveredPath_StartQueuedPath();
    void CombatCoveredPath_Repath();

    uint8_t                unk00[0x14];
    int32_t                eState;     // 0x14
    uint8_t                unk18[0x28];
    int32_t                eInternalState; // 0x40
    uint32_t               unk44;
    CombatPath*                  spCoveredPath;    // 0x48
    uint8_t                unk50[8];
    CombatCoverSearchResult* spCoverSearchResult;   // 0x58
};

// Advances the controller's state and drops the pending object.
void CombatCoveredPath::CombatCoveredPath_BeginPath()
{
    if (eState == 7)
    {
        CombatPath_SetState(8);
        eInternalState = 8;
        return;
    }
    CombatCoveredPath_LeaveCoverLocation();
    if (spCoveredPath && CombatCoveredPath_StartCoveredPath())
    {
        CombatPath_SetState(2);
        eInternalState = 2;
    }
    else
    {
        int32_t s = eState;
        if (s == 2)
            s = eInternalState;
        CombatPath_SetState(s);
        if (!CombatCoveredPath_StartQueuedPath())
            CombatCoveredPath_Repath();
    }
    CombatCoverSearchResult* old = spCoverSearchResult;
    if (old)
    {
        spCoverSearchResult = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_CombatCoveredPath_BeginPath

// @f4 0x1408aced0  game/ai/combat/CombatCoveredPath.cpp:528
namespace ns_CombatCoveredPath_Repath {
extern "C" void CombatPath_SetState(void* self, uint32_t mode);
extern "C" void CombatPath_Repath(void* self);

struct CombatCoveredPath {
    void* vtable;
    uint8_t unk08[0xc];
    uint32_t eState;
    uint8_t unk18[0x28];
    uint32_t eInternalState;
};

extern "C" void CombatCoveredPath_Repath(CombatCoveredPath* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(CombatCoveredPath*)>(vtbl[0x16])(self);
    uint32_t edx = self->eState;
    if (edx == 6) {
        return;
    }
    uint32_t edi = self->eInternalState;
    if (edi == 7) {
        return;
    }
    if (edi == 8) {
        edi = 0;
    }
    if (edx == 1) {
        edx = 3;
    }
    CombatPath_SetState(self, edx);
    self->eInternalState = edi;
    CombatPath_Repath(self);
}
}   // namespace ns_CombatCoveredPath_Repath

// @f4 0x1408acf30  game/ai/combat/CombatCoveredPath.cpp:540
namespace ns_CombatCoveredPath_RetryPath {
struct CombatCoveredPath;

struct CombatCoveredPath
{
	char pad00[0x14];
	unsigned int eState;
	char pad18[0x10];
	float WaitTimer_fStartTime;
	float WaitTimer_fTargetTime;
	char pad30[0x10];
	unsigned int eInternalState;
    void RetryPath();
};

extern float AITimer_fTimer;
unsigned char CombatPath_CanRetryPath();
void CombatPath_SetState(CombatCoveredPath*, unsigned int);
unsigned char CombatPath_StartRetryWaitTimer(CombatCoveredPath*);
void CombatCoveredPath_Repath(CombatCoveredPath*);

void CombatCoveredPath::RetryPath()
{
	if (eInternalState != 9)
	{
	unsigned char canRetryPath = CombatPath_CanRetryPath();
	if (!(unsigned char)canRetryPath)
	{
	CombatPath_SetState(this, 6);
	eInternalState = 6;
	return;
	}
	}
	if (eInternalState == 7)
	{
	unsigned char startRetryWaitTimer = CombatPath_StartRetryWaitTimer(this);
	unsigned int v0 = (unsigned char)startRetryWaitTimer ? 9 : 6;
	unsigned int u142;
	u142 = 6;
	if ((v0) != 6)
	{
	u142 = eState;
	}
	CombatPath_SetState(this, u142);
	eInternalState = v0;
	return;
	}
	float f282 = AITimer_fTimer - WaitTimer_fStartTime;
	if ((f282) >= WaitTimer_fTargetTime)
	{
	CombatCoveredPath_Repath(this);
	}
}
}   // namespace ns_CombatCoveredPath_RetryPath

// @f4 0x1408acfe0  game/ai/combat/CombatCoveredPath.cpp:554
namespace ns_CombatCoveredPath_LeaveCoverLocation {
struct Reference;

struct CombatController
{
    void** vtable;
    long refCount;
};

struct LookedUpObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CombatController ref20;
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
    uint64_t unk128;
    uint64_t unk130;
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
    uint64_t unk1A8;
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
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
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
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    CombatController* ref328;
};

struct LookupResult
{
    LookedUpObject* object;
    uint64_t unk08;
};

struct CombatPtr
{
    uint64_t pPointer;
    uint64_t unk08;
};

struct CombatCoveredPath
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t hActor;
    uint32_t eState;
    uint64_t unk18;
    uint64_t RetryTimer;
    uint64_t WaitTimer;
    uint64_t spPathController;
    uint32_t Flags;
    uint32_t unk3c;
    uint64_t unk40;
    uint64_t spCoveredPath;
    CombatController* spCoverLocation;
    uint64_t spCoverSearchResult;
    CombatController* spAimController;
    uint64_t spSuppressiveFireBehavior;
    uint32_t CoverTimer_fStartTime;
    uint32_t CoverTimer_fTargetTime;
    void LeaveCoverLocation();
};

extern int CombatEventT_CombatSuppressiveFireRequest_uiEventID;
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,Reference**);
void CombatController_ClearStance(CombatController* object);
void CombatPtr_ctor(CombatPtr* data, CombatCoveredPath* self);
void CombatEventSource_Unregister(CombatController* object, uint32_t value, CombatPtr* data);

void CombatCoveredPath::LeaveCoverLocation()
{
    uint32_t key = hActor;
    LookupResult spactor;
    spactor.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((const uint32_t*)&key, (Reference**)&spactor);
    LookedUpObject* found = spactor.object;

    if (found != 0)
    {
        if (found->ref328 != 0)
        {
            if (spCoverLocation != 0)
            {
                uint8_t flag = (uint8_t)(Flags >> 13);
                if (flag & 1)
                {
                    CombatController_ClearStance(found->ref328);
                    CombatPtr temp;
                    CombatPtr_ctor(&temp, this);
                    CombatEventSource_Unregister(found->ref328, CombatEventT_CombatSuppressiveFireRequest_uiEventID, &temp);
                    Flags &= 0xffffdfff;
                }
            }
        }
    }

    CoverTimer_fStartTime = 0xff7fffff;
    (&CoverTimer_fTargetTime)[0] = 0xff7fffff;

    CombatController* first = spAimController;
    if (first != 0)
    {
        spAimController = 0;
        long count0 = _InterlockedDecrement(&first->refCount);
        if (count0 == 0)
            ((void (*)(CombatController*))first->vtable[1])(first);
    }

    CombatController* second = spCoverLocation;
    if (second != 0)
    {
        spCoverLocation = 0;
        if (_InterlockedDecrement(&second->refCount) == 0)
            ((void (*)(CombatController*))second->vtable[1])(second);
    }

    if (spactor.object != 0)
    {
        CombatController* third = &spactor.object->ref20;
        if ((_InterlockedDecrement(&third->refCount) & 0x3ff) == 0)
            ((void (*)(CombatController*))third->vtable[1])(third);
    }
}
}   // namespace ns_CombatCoveredPath_LeaveCoverLocation

// @f4 0x1408ad0f0  game/ai/combat/CombatCoveredPath.cpp:355
namespace ns_CombatCoveredPath_ShouldPeek {
struct CombatState {
    uint8_t unk00[0x21];
    bool active;
    uint8_t bTargetKnown;
    bool fleeing;
};
struct CombatController {
    uint8_t unk00[0x48];
    CombatState* pCombatState;
};
struct Actor {
    uint32_t GetLifeState() const { return (flags134 >> 11) & 7; }

    uint8_t unk00[0x134];
    uint32_t flags134;
    uint8_t unk138[0x1f0];
    CombatController* process;
};
struct CombatCoverLocation {
    bool AllowsAny() const { return (Flags >> 10) & 1; }
    bool AllowsTarget() const { return (Flags >> 11) & 1; }

    uint8_t unk00[0xac];
    uint32_t Flags;
};

struct CombatCoveredPath {
    bool CombatCoveredPath_ShouldPeek(Actor* actor);

    uint8_t unk00[0x50];
    CombatCoverLocation* settings;
};

// True when the actor qualifies as a combat target.
bool CombatCoveredPath::CombatCoveredPath_ShouldPeek(Actor* apActor) {
    if (apActor && apActor->process) {
        CombatState* combat = apActor->process->pCombatState;
        if (combat->active && !combat->fleeing) {
            uint32_t state = apActor->GetLifeState();
            if (state - 2 <= 3 || settings->AllowsAny()) {
                if (settings->AllowsTarget()) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_CombatCoveredPath_ShouldPeek

// @f4 0x1408ad580  game/ai/combat/CombatCoveredPath.cpp:573
namespace ns_CombatCoveredPath_SetStates {
struct CombatCoveredPath
{
    uint8_t unk00[0x40];
    uint32_t eInternalState;  // 0x40
    void SetStates(void* source, uint32_t value);
};

void CombatPath_SetState(CombatCoveredPath* record, void* source);

// Fills the record from source, then stores value at 0x40.
void CombatCoveredPath::SetStates(void* aeState, uint32_t aeInternalState)
{
    CombatPath_SetState(this, aeState);
    eInternalState = aeInternalState;
}
}   // namespace ns_CombatCoveredPath_SetStates

// @f4 0x1408ad5d0  game/ai/combat/CombatCoveredPath.cpp:775
namespace ns_CombatCoveredPathParameters_SaveGame {

struct BGSSaveGameBuffer_vtbl;

// Save buffer holding the write cursor used by this serializer.
// src: PDB 1.10.155
struct BGSSaveGameBuffer
{
  BGSSaveGameBuffer_vtbl* __vftable;  // 0x00
  BGSSaveLoadBuffer Buffer;           // 0x08
  unsigned int iBufferSize;           // 0x10
  unsigned int iBufferPosition;       // 0x14

  // Appends one value at the current position, growing the buffer if needed.
  template <typename T>
  void Put(T value)
  {
    unsigned int uiNewPosition = iBufferPosition + sizeof(T);
    if (uiNewPosition > iBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, uiNewPosition);
    *(T*)&Buffer.pBuffer[iBufferPosition] = value;
    iBufferPosition = uiNewPosition;
  }
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apBuffer, unsigned int auiNewPosition);  // BGSSaveGameBuffer::ExpandBuffer

// src: PDB 1.10.155
struct CombatCoveredPathParameters
{
  float fAdvanceDistance;
  float fStopDistance;
  float fActorHeading;
  unsigned int uiCoverKey;

  // Serializes the covered-path parameters into the save buffer.
  void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);  // src: PDB 1.10.155
};

void CombatCoveredPathParameters::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
  apSaveGameBuffer->Put(fAdvanceDistance);
  apSaveGameBuffer->Put(fStopDistance);
  apSaveGameBuffer->Put(fActorHeading);
  apSaveGameBuffer->Put(uiCoverKey);
}
}   // namespace ns_CombatCoveredPathParameters_SaveGame

// @f4 0x1408ad6a0  game/ai/combat/CombatCoveredPath.cpp:785
namespace ns_CombatCoveredPathParameters_LoadGame {
class BGSLoadGameBuffer;
// CombatCoveredPathParameters_LoadGame: writes the four 32-bit components of a value to a byte stream,
// advancing the stream's write position after each component.
void BGSLoadGameBuffer_LoadDataEndian(void* dest, const void* src, uint32_t size, uint32_t count);

void CombatCoveredPathParameters_LoadGame(const uint32_t* src, BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &src[0], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &src[1], 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &src[2], 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &src[3], 4, 4);
}
}   // namespace ns_CombatCoveredPathParameters_LoadGame

// @f4 0x1408ad7b0  game/ai/combat/CombatCoveredPath.cpp:820

uint8_t PathingStreamSaveGame_ctor(uint8_t *, uint8_t *);
void PathingStreamSaveGame_dtor(uint8_t *);
void CombatObjectT_Save_CombatObject(uint8_t *, uint8_t *);

inline void decref_13(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

// src: PC_PDB_2019 0x1408ad7b0
void CombatPathRequestCovered::SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    int *v1;
    uint64_t *home_8;
    int64_t s28 [2];
    int64_t s18 [2];

    PathingStreamSaveGame_ctor((uint8_t *)s28,a1);
    home_8 = *(uint64_t **)self;
    if (home_8 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(home_8 + 1));
    }
    (*(void (**)(int64_t *, uint64_t * *))(s28[0] + 0x60))(s28,&home_8);
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_13(v1, home_8);
    }
    PathingStreamSaveGame_dtor((uint8_t *)s28);
    CombatObjectT_Save_CombatObject(a1,*(uint8_t **)(self + 8));
    ((CombatCoveredPathParameters *)((uint8_t *)(self + 0x18)))->SaveGame((BGSSaveGameBuffer *)(a1));
    PathingStreamSaveGame_ctor((uint8_t *)s18,a1);
    (*(void (**)(int64_t *, uint8_t *))(s18[0] + 0x68))(s18,self + 0x10);
    PathingStreamSaveGame_dtor((uint8_t *)s18);
    return;
}

// @f4 0x1408ad870  game/ai/combat/CombatCoveredPath.cpp:833
namespace ns_CombatPathRequestCovered_LoadGame {
uint64_t CombatPathRequest_CombatPathingRequestCovered_LoadGame(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint64_t);
uint64_t CombatCoveredPathParameters_LoadGame(uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_ctor(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_6b)(uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_dtor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t CombatPathRequestCovered_LoadGame(uint64_t self, uint64_t apLoadGameBuffer, uint64_t arg3, uint64_t arg4)
{
    uint64_t stream;
    CombatPathRequest_CombatPathingRequestCovered_LoadGame(self, apLoadGameBuffer, arg3, arg4);
    const uint64_t callResult241 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x8) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue561 != 0)) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<NiRefObject*>(value291)->DeleteThis();
            }
        }
    }
    CombatCoveredPathParameters_LoadGame(self + 0x18, apLoadGameBuffer);
    PathingStreamLoadGame_ctor(reinterpret_cast<uintptr_t>(&stream), apLoadGameBuffer);
    const uint64_t value931 = stream;
    (*reinterpret_cast<const MemberCallback_6b*>(value931 + 0x70))(reinterpret_cast<uintptr_t>(&stream), self + 0x10);
    const uint64_t callResult1151 = PathingStreamLoadGame_dtor(reinterpret_cast<uintptr_t>(&stream));
    return callResult1151;
}
}   // namespace ns_CombatPathRequestCovered_LoadGame

// @f4 0x1408ad900  game/ai/combat/CombatCoveredPath.cpp:903
namespace ns_CombatPathingRequestCovered_ctor {
struct CombatPathingRequestCovered
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	volatile unsigned __int64 u170;
	volatile unsigned __int64 u178;
	volatile unsigned __int64 u180;
	volatile unsigned int u188;
};
extern void* CombatPathingRequestCovered_vftable[];
void CombatPathingRequest_ctor(CombatPathingRequestCovered* apThis);

CombatPathingRequestCovered* CombatPathingRequestCovered_ctor(CombatPathingRequestCovered* apThis)
{
	CombatPathingRequest_ctor(apThis);
	apThis->pVtable = CombatPathingRequestCovered_vftable;
	apThis->u168 = 0;
	apThis->u170 = 0;
	apThis->u178 = 0;
	apThis->u180 = 0;
	apThis->u188 = 0xffffffff;
	return apThis;
}
}   // namespace ns_CombatPathingRequestCovered_ctor

// @f4 0x1408ada60  game/ai/combat/CombatCoveredPath.cpp:913
namespace ns_CombatPathingRequestCovered_SetupSearch {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct TargetHolder {
    uint64_t unk00;
    NiRefObject* target;
};

struct PackageData;
TargetHolder* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCovered(PackageData* data);

struct CombatPathingRequestCovered {
    bool IsLocked() const { return ((Flags >> 1) & 1) != 0; }

    bool CombatPathingRequestCovered_SetupSearch(PackageData* data);
    bool CombatPathingRequest_SetupSearch(PackageData* data);

    uint8_t unk000[0x144];
    union {
        uint32_t Flags;
        uint8_t flagByte;
    };
    uint8_t unk148[0x20];
    NiRefObject* spCoverSearch;
};

// Starts the package and hands it this owner's target unless locked and pinned.
bool CombatPathingRequestCovered::CombatPathingRequestCovered_SetupSearch(PackageData* apSearch) {
    bool started = CombatPathingRequest_SetupSearch(apSearch);
    if (started) {
        if (!IsLocked() || !(flagByte & 1)) {
            TargetHolder* holder = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCovered(apSearch);
            NiRefObject* old = holder->target;
            NiRefObject* other = spCoverSearch;
            if (old != other) {
                if (other) {
                    _InterlockedIncrement(&other->refCount);
                }
                holder->target = other;
                if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
                    old->DeleteThis();
                }
            }
        }
    }
    return started;
}
}   // namespace ns_CombatPathingRequestCovered_SetupSearch

// @f4 0x1408adaf0  game/ai/combat/CombatCoveredPath.cpp:943
void CombatPathingRequest_FinishedSearch();

void CombatPathingRequestCovered_FinishedSearch(void)
{
    CombatPathingRequest_FinishedSearch();
    return;
}

// @f4 0x1408adb00  game/ai/combat/CombatCoveredPath.cpp:969
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestCovered_FinishedBuilding(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}

// @f4 0x1408adb10  game/ai/combat/CombatCoveredPath.cpp:930
namespace ns_CombatPathingRequestCovered_SetData {
uint64_t BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint32_t CombatPathingRequestCovered_SetData(uint64_t self, uint64_t apCoverSearch, uint64_t arspPath, uint64_t arParameters)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(self + 0x168);
    if (!(value181 == apCoverSearch)) {
        if (!(apCoverSearch == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(apCoverSearch)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x168) = apCoverSearch;
        if (!(value181 == 0)) {
            const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
            if (!(atomicValue571 != 0)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value181);
                reinterpret_cast<NiRefObject*>(value181)->DeleteThis();
            }
        }
    }
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(self + 0x170, arspPath);
    const uint32_t value841 = *reinterpret_cast<const uint32_t*>(arParameters);
    *reinterpret_cast<uint32_t*>(self + 0x178) = value841;
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arParameters + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x17c) = value971;
    const uint32_t value1061 = *reinterpret_cast<const uint32_t*>(arParameters + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x180) = value1061;
    const uint32_t value1151 = *reinterpret_cast<const uint32_t*>(arParameters + 0xc);
    *reinterpret_cast<uint32_t*>(self + 0x184) = value1151;
    return value1151;
}
}   // namespace ns_CombatPathingRequestCovered_SetData

// @f4 0x1408adba0  game/ai/combat/CombatCoveredPath.cpp:985
namespace ns_CombatPathingRequestCovered_CopyTo {
class NiRefObject {
public:
    virtual void Slot0();
    virtual void Release();
    long m_uiRefCount;
};
struct RefPtr { NiRefObject* m_p; };
struct CombatPathingRequest {
    uint8_t m_pad000[0x168];
    RefPtr m_ref;
    uint64_t m_sub;
    uint32_t m_f178; uint32_t m_f17c; uint32_t m_f180; uint32_t m_f184; uint32_t m_f188;
};
extern "C" void CombatPathingRequest_CopyTo(void* source, void* dest);
extern "C" void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void* dest, void* source);

void CopyCombatPathingRequest(CombatPathingRequest* self, CombatPathingRequest* apRequest)
{
    CombatPathingRequest_CopyTo(self, apRequest);

    NiRefObject* previous = apRequest->m_ref.m_p;
    NiRefObject* source = self->m_ref.m_p;
    if (previous != source) {
        if (source != NULL)
            _InterlockedIncrement(&source->m_uiRefCount);
        apRequest->m_ref.m_p = source;
        if (previous != NULL) {
            long left = _InterlockedDecrement(&previous->m_uiRefCount);
            if (left == 0)
                previous->Release();
        }
    }

    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(&apRequest->m_sub, &self->m_sub);

    apRequest->m_f178 = self->m_f178;
    apRequest->m_f17c = self->m_f17c;
    apRequest->m_f180 = self->m_f180;
    apRequest->m_f184 = self->m_f184;
    apRequest->m_f188 = self->m_f188;
}
}   // namespace ns_CombatPathingRequestCovered_CopyTo

// @f4 0x1408adc50  game/ai/combat/CombatCoveredPath.cpp:1000
namespace ns_CombatPathingRequestCovered_SaveGame {
// Stand-in types: only the fields touched by this virtual function are modelled.
struct CoveredPathArray {
    uint8_t* data;      // +0x00
    uint32_t capacity;  // +0x08  (byte capacity)
    uint32_t size;      // +0x0C  (byte length)
};

struct BGSSaveGameBuffer {
    void* vtable;            // +0x00
    CoveredPathArray Buffer;   // +0x08
};

struct DispatchGuard {
    void** vtable;           // +0x00
    uint64_t extra;          // +0x08
};

class CombatCoverSearch;
struct CombatPathingRequestCovered {
    char pad00[0x168];
    CombatCoverSearch* spCoverSearch;         // +0x168
    char field170[8];        // +0x170
    char field178[8];        // +0x178
    char field180[8];        // +0x180
    uint32_t uiPathNode;       // +0x188
};

extern "C" {
    void CombatPathingRequest_SaveGame(CombatPathingRequestCovered* self, BGSSaveGameBuffer* req);
    void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* req, void* lock);
    void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* req, uint32_t newSize);
    void CombatCoveredPathParameters_SaveGame(char* field, BGSSaveGameBuffer* req);
    void PathingStreamSaveGame_ctor(DispatchGuard* guard, BGSSaveGameBuffer* req);
    void PathingStreamSaveGame_dtor(DispatchGuard* guard);
}

typedef void (*DispatchFn)(DispatchGuard*, void*);

void CombatPathingRequestCovered_SaveGame(CombatPathingRequestCovered* self, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPathingRequest_SaveGame(self, apSaveGameBuffer);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, self->spCoverSearch);

    uint32_t newSize = apSaveGameBuffer->Buffer.size + 4;
    uint32_t value = self->uiPathNode;
    if (newSize > apSaveGameBuffer->Buffer.capacity)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);

    *(uint32_t*)(apSaveGameBuffer->Buffer.data + apSaveGameBuffer->Buffer.size) = value;
    apSaveGameBuffer->Buffer.size = newSize;
    CombatCoveredPathParameters_SaveGame(self->field178, apSaveGameBuffer);

    DispatchGuard stream;
    PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
    ((DispatchFn)stream.vtable[13])(&stream, self->field170);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, 0);
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathingRequestCovered_SaveGame

// @f4 0x1408addd0  game/ai/combat/CombatCoveredPath.cpp:90
namespace ns_CombatPathingRequestCovered_GetType {
class CombatPathingRequestCovered;
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingRequestCovered_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingRequestCovered_GetClassType_uiclassType;  // the cached type id

// src: STRING "CombatPathingRequestCovered" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time (the parameter is the unused owner).
uint32_t CombatPathingRequestCovered_GetType(const CombatPathingRequestCovered* owner)
{
    uint32_t id;
    if (!(CombatPathingRequestCovered_GetClassType_local_static_guard & 1)) {
        CombatPathingRequestCovered_GetClassType_local_static_guard |= 1;
        id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingRequestCovered", 0, 0);
        CombatPathingRequestCovered_GetClassType_uiclassType = id;
    }
    return CombatPathingRequestCovered_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestCovered_GetType

// @f4 0x1408ade30  game/ai/combat/CombatCoveredPath.cpp:1045
extern char CombatPathBuilderCovered_vftable;

void CombatPathBuilder_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatPathBuilderCovered_ctor(VtableObject* object)
{
    CombatPathBuilder_ctor(object);
    object->vtable = &CombatPathBuilderCovered_vftable;
    return object;
}

// @f4 0x1408aef80  game/ai/combat/CombatCoveredPath.cpp:1231
class CombatPathBuilderCovered;

int CombatPathBuilderCovered_CreateNavmeshSearch(const CombatPathBuilderCovered*)
{
    return 0;
}

// @f4 0x1408af1e0  game/ai/combat/CombatCoveredPath.cpp:92
namespace ns_CombatCoveredPathDebugData_GetObjectType {
extern uint32_t CombatCoveredPathDebugData_GetClassType_local_static_guard;
extern const char str_CombatCoveredPathDebugData[];
extern uint32_t CombatCoveredPathDebugData_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoveredPathDebugData_GetObjectType()
{
    if ((CombatCoveredPathDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPathDebugData_GetClassType_local_static_guard |= 1;
        CombatCoveredPathDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPathDebugData);
    }
    return CombatCoveredPathDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoveredPathDebugData_GetObjectType

// @f4 0x1408af340  game/ai/combat/CombatCoveredPath.cpp:1060
class IndexSource;

// src: reasoned name. One 0x30-byte entry of the table.
struct TableEntry30 {
    char unk[0x30];
};

// src: reasoned name. The table: its entries at +8.
struct EntryTable30 {
    void* unk00;            // 00
    TableEntry30* entries;  // 08
};

// src: reasoned name. A visitor holding the table (whose first word is also the index source).
struct TableVisitor30 {
    EntryTable30* table;  // 00
};

uint32_t BSTArray_BSPathingLocation_BSScrapArrayAllocator_Add_BGSProcedurePatrol_2(EntryTable30* table);  // the current index
void BSPathingLocation_ClearTriangleData(TableEntry30* entry);      // handles the entry

// src: reasoned name (one instance of a visitor template). Handles the table's current entry; asks for the next.
uint32_t CombatCoveredPath_lambda_5f967448_operator_call(TableVisitor30* visitor)
{
    uint32_t index = BSTArray_BSPathingLocation_BSScrapArrayAllocator_Add_BGSProcedurePatrol_2(visitor->table);
    BSPathingLocation_ClearTriangleData(&visitor->table->entries[index]);
    return 1;
}

// @f4 0x1408af3a0  game/ai/combat/CombatCoveredPath.cpp:1115
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatCoveredPath_lambda_b88b80e0_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0, 0x140003110: the engine's global allocation and release over its memory manager.
inline void* operator new(size_t apSize)
{
    return MemoryManager::Instance().Allocate(apSize, 0, false);
}

inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1408af3a0 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, T1, ...) are ours; untouched ranges
// are gaps named by their offset)

class BSNavmesh;
class CombatController;
class CombatPathingRequest;
class CombatPathingSearchArea;
template <class T0, class T1> class AStarNode;
template <class T0> class CombatFlagsT;

// src: PDB 1.10.155 (the class template, from its instance CombatFlagsT<int>: the constructor with its parameter,
// the member; the size, 0x4)
template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}

    T0 Flags;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (the assignment from a pointer, the destructor); the member at its offset, the size, 0x8
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the class, its members at their offsets, the size, 0x10)
class BSFastNavmeshTriHandle
{
public:
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    uint8_t unknown00a[0x6];
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0x20)
class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
public:
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        Location.x = arOther.Location.x;
        Location.y = arOther.Location.y;
        Location.z = arOther.Location.z;
    }

    NiPoint3 Location;
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0x18)
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
    uint8_t unknown014[0x4];
};

// src: PDB 1.10.155 (base, the constructor and its parameters, the members at their offsets, the size, 0x28)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData), ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }

    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

// src: PDB 1.10.155 (the class template, from its instance AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>:
// members at their offsets, QNodeData, the size, 0x68)
template <class T0, class T1>
class AStarNode
{
public:
    T0& QNodeData() { return NodeData; }
    const T0& QNodeData() const { return NodeData; }

    float fCost;
    float fHeuristic;
    T0 NodeData;
    T1 ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

// a .data global with no name in the shared map, read through its placeholder at its use
extern float real_3f800000;

// src: PDB 1.10.155 (class, CheckPreferredLocation and its parameters)
class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

// src: PDB 1.10.155 (the class, QRadius, the size, 0x20)
class BSPathingActorAttributes
{
public:
    float QRadius() const { return fRadius; }

    float fRadius;
    float fHeight;
    float fFloatHeight;
    uint8_t unknown00c[0x14];
};

// src: PDB 1.10.155 (base, the constructor, members at their offsets, QSearchArea, the size, 0x168; untouched
// ranges are gaps named by their offset)
class BSPathingRequest
{
public:
    BSPathingRequest();

    uint8_t unknown000[0xc0];
    BSPathingActorAttributes ActorAttributes;
    uint8_t unknown0e0[0x60];
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    CombatPathingRequest();

    const NiPointer<CombatPathingSearchArea>& QSearchArea() const { return spSearchArea; }

    uint8_t unknown140[0x4];
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    uint8_t unknown160[0x8];
};

// src: PDB 1.10.155 (class BSTArray over the kit allocator and base: AddUninitialized; the declared Add and the
// member template ConstructItems)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem);

    friend struct lambda_b88b80e0adc4c0d35a57bdfba70d6777;

private:
    template <class TArg>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, TArg aP0);
};

// src: PDB 1.10.155 (class, the destructor, GetOrAddNode and its parameters, QRequest, the member at its offset,
// the size, 0x1d0; untouched ranges are gaps named by their offset)
class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch();

    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* GetOrAddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                              AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCostMult);
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& QRequest() const { return spRequest; }

    uint8_t unknown008[0x168];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint8_t unknown178[0x58];
};

// src: PDB 1.10.155 (the class template, from its instance CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,
// CombatPathingSearchPolicyCovered>: base)
template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch
{
};

class CombatPathingGoalPolicyCovered;

// The lambda of CombatPathBuilderCovered::BuildPathStep, written out as the closure the compiler generates (its
// captures and its call operator), because the checker binds only names it knows.
struct lambda_b88b80e0adc4c0d35a57bdfba70d6777
{
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*& psearchNode;
    CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>& navmeshSearch;
    BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>& segmentNodeArray;
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& segmentLinkArray;

    unsigned int operator()(const BSFastNavmeshTriLocation& arLocation, const BSFastNavmeshEdgeHandle& arEdge) const;
};

// src: PC_PDB_2019 0x1408af3a0
unsigned int lambda_b88b80e0adc4c0d35a57bdfba70d6777::operator()(const BSFastNavmeshTriLocation& arLocation, const BSFastNavmeshEdgeHandle& arEdge) const
{
    CombatPathingRequest* pRequest = navmeshSearch.QRequest().GetPtr();
    int preferred = 0;
    preferred = pRequest->QSearchArea() && pRequest->QSearchArea()->CheckPreferredLocation(arLocation.Location, pRequest->ActorAttributes.QRadius());
    psearchNode = navmeshSearch.GetOrAddNode(CombatNavmeshSearchNode(arLocation, 0.0f, 0, 0, (char)preferred ? 4 : 0), arEdge, psearchNode, real_3f800000);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* addedNode = psearchNode;
    BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>* nodeArray = &segmentNodeArray;
    unsigned int uiIndex = nodeArray->AddUninitialized();
    if (uiIndex != 0xffffffff)
        nodeArray->ConstructItems<const CombatNavmeshSearchNode&>(uiIndex, 1, addedNode->QNodeData());
    return segmentLinkArray.Add(arEdge);
}
}   // namespace ns_CombatCoveredPath_lambda_b88b80e0_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1408af4f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatCoveredPath_lambda_cff169a1_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatCoveredPath_lambda_cff169a1_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatCoveredPath_lambda_cff169a1_operator_call

// @f4 0x1408af570  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatCoveredPath_lambda_824baab8_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatCoveredPath_lambda_824baab8_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatCoveredPath_lambda_824baab8_operator_call

// @f4 0x1408af600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoveredPath_lambda_2b9a5c18_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatCoveredPath_lambda_2b9a5c18_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatCoveredPath_lambda_2b9a5c18_operator_call

// @f4 0x1408af620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoveredPath_lambda_2b9a5c18_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatCoveredPath_lambda_2b9a5c18_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatCoveredPath_lambda_2b9a5c18_helper_func_cdecl

// @f4 0x1408af670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoveredPath_lambda_c06c2dbc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatCoveredPath_lambda_c06c2dbc_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatCoveredPath_lambda_c06c2dbc_operator_call

// @f4 0x1408af6c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoveredPath_lambda_c06c2dbc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatCoveredPath_lambda_c06c2dbc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatCoveredPath_lambda_c06c2dbc_helper_func_cdecl

// @f4 0x1408af750  game/ai/combat/CombatPathBuilder.inl:114
namespace ns_CombatCoveredPath_lambda_154e0a9a_operator_call {
struct BSNavmesh;

// Element block of a BSTArray: only the data pointer is read here.
template <class T>
struct NavmeshArray
{
    T* pBuffer;       // 0x00
    char allocator[0x10];
};



// src: PDB 1.10.155 (Vertices at 0x10, Triangles at 0x28)
struct BSNavmesh
{
    void* pVtbl;                               // 0x00
    unsigned int uiRefCount;                   // 0x08
    unsigned int uiUnused0C;                   // 0x0C
    NavmeshArray<BSNavmeshVertex> Vertices;    // 0x10
    NavmeshArray<BSNavmeshTriangle> Triangles; // 0x28
};

// src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;       // 0x00
    unsigned short usTriangle; // 0x08
};

// src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location; // 0x10
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex; // 0x10
};

// The handles and output slots the ray cast functor works with.  src: reasoned
struct BSNavmeshEdgeSearchContext
{
    const BSFastNavmeshTriLocation* pStartLocation; // 0x00
    bool* pbMatches;                                // 0x08
    const BSFastNavmeshTriLocation* pQueryLocation; // 0x10
    void* pEdgeHandler;                             // 0x18
    int* piEdgeIndex;                               // 0x20
};

extern const float real_3eaaaa9f;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh* pNavMesh, unsigned short usTriangle, int iEdgeIndex,
                   NiPoint3* pVertex0, NiPoint3* pVertex1);
bool BSNavmeshMath_Find2DIntersection_NiPoint3(const NiPoint3* pEdge0, const NiPoint3* pEdge1, const NiPoint3* pQuery,
                   const NiPoint3* pVertices, NiPoint3* pIntersection);
void CombatCoveredPath_lambda_b88b80e0_operator_call(void* pEdgeHandler, const BSFastNavmeshTriLocation* pEdge,
                   const BSFastNavmeshEdgeHandle* pEdgeHandle);

// Matches an edge found by the navmesh ray cast against the searched triangle and hands the
// resulting edge location to the path builder.  src: PC_PDB_2019 0x1408af750
bool CombatCoveredPath_lambda_154e0a9a_operator_call(const BSNavmeshEdgeSearchContext* pSearch, const BSFastNavmeshEdgeHandle* arEdge1,
                   const BSFastNavmeshEdgeHandle* arEdge2)
{
    NiPoint3 edgeVertexArray[2];
    BSNavmesh_GetEdgeVertices_NiPoint3(arEdge1->pNavMesh, arEdge1->usTriangle, arEdge1->iEdgeIndex, edgeVertexArray,
                  &edgeVertexArray[1]);

    NiPoint3 intersection;
    intersection.x = NiPoint3_ZERO;
    intersection.y = NiPoint3_ZERO_y;
    intersection.z = NiPoint3_ZERO_z;

    NiPoint3 center;
    BSNavmesh* pTargetNavMesh = arEdge2->pNavMesh;
    const BSFastNavmeshTriLocation* pStart = pSearch->pStartLocation;
    if (pTargetNavMesh == pStart->pNavMesh && arEdge2->usTriangle == pStart->usTriangle)
    {
        center.x = pStart->Location.x;
        center.y = pStart->Location.y;
        center.z = pStart->Location.z;
        *pSearch->pbMatches = true;
    }
    else
    {
        const BSNavmeshTriangle* pTriangles = pTargetNavMesh->Triangles.pBuffer;
        const BSNavmeshTriangle& triangle = pTriangles[arEdge2->usTriangle];
        const BSNavmeshVertex* pVertices = pTargetNavMesh->Vertices.pBuffer;
        const BSNavmeshVertex* pVertex = &pVertices[triangle.Vertices[0]];
        center.x = pVertex->Location.x;
        center.y = pVertex->Location.y;
        center.z = pVertex->Location.z;
        pVertex = &pVertices[triangle.Vertices[1]];
        center.x += pVertex->Location.x;
        center.y += pVertex->Location.y;
        center.z += pVertex->Location.z;
        pVertex = &pVertices[triangle.Vertices[2]];
        center.x += pVertex->Location.x;
        center.y += pVertex->Location.y;
        center.z += pVertex->Location.z;
        center.x *= real_3eaaaa9f;
        center.y *= real_3eaaaa9f;
        center.z *= real_3eaaaa9f;

        if (BSNavmeshMath_Find2DIntersection_NiPoint3(edgeVertexArray, &edgeVertexArray[1], &pSearch->pQueryLocation->Location,
                          &pSearch->pStartLocation->Location, &intersection))
        {
            center.x -= intersection.x;
            center.y -= intersection.y;
            center.z -= intersection.z;
            center.x *= 0.02f;
            center.y *= 0.02f;
            center.z *= 0.02f;
            center.x += intersection.x;
            center.y += intersection.y;
            center.z += intersection.z;
        }
    }

    BSFastNavmeshTriLocation result;
    result.pNavMesh = arEdge2->pNavMesh;
    result.usTriangle = arEdge2->usTriangle;
    result.Location.x = center.x;
    result.Location.y = center.y;
    result.Location.z = center.z;
    CombatCoveredPath_lambda_b88b80e0_operator_call(pSearch->pEdgeHandler, &result, arEdge1);
    *pSearch->piEdgeIndex = arEdge2->iEdgeIndex;
    return *pSearch->pbMatches == false;
}
}   // namespace ns_CombatCoveredPath_lambda_154e0a9a_operator_call

// @f4 0x1408af9c0  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatCoveredPath_lambda_f74b16a9_operator_call {
struct ReferenceCopy;
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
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
    LocalReference* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,ReferenceCopy**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(ReferenceCopy*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((ReferenceCopy*)(reference), PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1408af9c0
int CombatCoveredPath_lambda_f74b16a9_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (ReferenceCopy**)((Reference**)&sppartner.pointer));

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatCoveredPath_lambda_f74b16a9_operator_call

// @f4 0x1408afa90  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatCoveredPath_lambda_52d3705c_operator_call {
struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct ReferenceCopy {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    ReferenceCopy* pointer;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, ReferenceCopy** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(ReferenceCopy* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, ReferenceCopy* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1408afa90
int CombatCoveredPath_lambda_52d3705c_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.pointer);

    ReferenceCopy* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatCoveredPath_lambda_52d3705c_operator_call

// @f4 0x1408afb90  game/ai/combat/CombatMathUtilities.h:321
namespace ns_CombatMathUtilities_GenericShape_ctor_Cone {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct GenericShape {
    char bytes[0xa0];

    GenericShape* CombatMathUtilities_GenericShape_ctor_Cone(const void* source);
};

// Copies 0x28 bytes from the source into the record (one instance of a block-copy helper) and returns this.
GenericShape* GenericShape::CombatMathUtilities_GenericShape_ctor_Cone(const void* arShape)
{
    memcpy_s(this, 0xa0, arShape, 0x28);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_Cone

// @f4 0x1408afbd0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_Cone {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A point in 3D.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities {

// The base of every combat shape: its type.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint32_t uiType;
};

// src: PC_PDB_2019 CombatMathUtilities::ShapeT<CombatMathUtilities::Cone>
template <class T>
class ShapeT : public Shape {
};

// A line from a start point along a vector.  src: PC_PDB_2019 CombatMathUtilities::LineSegment
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

// A cone around a line segment.  src: PC_PDB_2019 CombatMathUtilities::Cone
class Cone : public ShapeT<Cone> {
public:
    LineSegment Segment;
    float fRadius1;
    float fRadius2;
};

// Room for any one shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class GenericShape {
public:
    static const uint32_t uiMaxShapeSize = 160;

    template <class T>
    GenericShape(const T& aShape)
    {
        memcpy_s(pBuffer, uiMaxShapeSize, &aShape, sizeof(T));
    }

    unsigned char pBuffer[uiMaxShapeSize];
};

}  // namespace CombatMathUtilities

// A BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >.  src: PC_PDB_2019 0x1408afbd0
class Unknown_Array {
public:
    // Adds a shape built from the cone and returns its index, or -1 when the array could not grow.
    uint32_t BSTArray_Add_Cone(CombatMathUtilities::Cone aP0);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        CombatMathUtilities::GenericShape* heap;
        unsigned char local[320];
    };
    BSTArrayBase base;
};

uint32_t Unknown_Array::BSTArray_Add_Cone(CombatMathUtilities::Cone aP0)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(CombatMathUtilities::GenericShape));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        CombatMathUtilities::Cone shape(aP0);
        CombatMathUtilities::GenericShape* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<CombatMathUtilities::GenericShape*>(&local);
        } else {
            pData = heap;
        }
        new (&pData[index]) CombatMathUtilities::GenericShape(shape);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Cone

// @f4 0x1408afce0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_NiPoint3 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;

    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class P0, class P1>
    void Construct(uint32_t aIndex, P0 aP0, P1 aP1) {
        new (&static_cast<T*>(Allocator::pData)[aIndex]) T(aP0, aP1);
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);
};

// src: PC_PDB_2019 0x1408afce0
template <>
template <>
unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::Add<NiPoint3, float>(NiPoint3 aP0, float aP1) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(BSTTuple<NiPoint3, float>));
    if (uiIndex != 0xFFFFFFFFu) {
        Construct(uiIndex, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_BSTTuple_NiPoint3

// @f4 0x1408afd70  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_Sphere {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A point in 3D.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities {

// The base of every combat shape: its type.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint32_t uiType;
};

// src: PC_PDB_2019 CombatMathUtilities::ShapeT<CombatMathUtilities::Sphere>
template <class T>
class ShapeT : public Shape {
};

// A sphere.  src: PC_PDB_2019 CombatMathUtilities::Sphere
class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

// Room for any one shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class GenericShape {
public:
    static const uint32_t uiMaxShapeSize = 160;

    template <class T>
    GenericShape(const T& aShape)
    {
        memcpy_s(pBuffer, uiMaxShapeSize, &aShape, sizeof(T));
    }

    unsigned char pBuffer[uiMaxShapeSize];
};

}  // namespace CombatMathUtilities

// A BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >.  src: PC_PDB_2019 0x1408afd70
class Unknown_Array {
public:
    // Adds a shape built from the sphere and returns its index, or -1 when the array could not grow.
    uint32_t BSTArray_Add_Sphere(CombatMathUtilities::Sphere aP0);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        CombatMathUtilities::GenericShape* heap;
        unsigned char local[320];
    };
    BSTArrayBase base;
};

uint32_t Unknown_Array::BSTArray_Add_Sphere(CombatMathUtilities::Sphere aP0)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(CombatMathUtilities::GenericShape));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        CombatMathUtilities::Sphere shape(aP0);
        CombatMathUtilities::GenericShape* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<CombatMathUtilities::GenericShape*>(&local);
        } else {
            pData = heap;
        }
        new (&pData[index]) CombatMathUtilities::GenericShape(shape);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Sphere

// @f4 0x1408afe50  game/ai/combat/CombatMathUtilities.h:341
namespace ns_CombatMathUtilities_ShapeCollection_AddShape_CombatMathUtilities_Cone {
struct Cone {
    uint32_t tag;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
};

void BSTArray_Add_Cone(void* target, Cone* record);

void CombatMathUtilities_ShapeCollection_AddShape_CombatMathUtilities_Cone(void* target, const Cone* arShape)
{
    Cone copy;
    copy.tag = arShape->tag;
    copy.unk04 = arShape->unk04;
    copy.unk08 = arShape->unk08;
    copy.unk0c = arShape->unk0c;
    copy.unk10 = arShape->unk10;
    copy.unk14 = arShape->unk14;
    copy.unk18 = arShape->unk18;
    copy.unk1c = arShape->unk1c;
    copy.unk20 = arShape->unk20;
    copy.unk24 = arShape->unk24;
    BSTArray_Add_Cone(target, &copy);
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_AddShape_CombatMathUtilities_Cone

// @f4 0x1408afed0  game/ai/combat/CombatMathUtilities.h:343
namespace ns_CombatMathUtilities_ShapeCollection_AddShape_CombatMathUtilities_Sphere {
struct Sphere
{
    uint32_t a;
    float b, c, d, e;

    Sphere(const Sphere& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e) {}
};

struct Flags
{
    uint8_t value;
};

struct Slot
{
    uint16_t id;            // 0x00
    uint8_t pad02;
    uint8_t flags;          // 0x03
    char rest[0x9c];
};

struct ShapeCollection
{
    uint32_t state;         // 0x00
    uint32_t pad04;
    Slot* ShapeArray_ExtendedBuffer_Core_Buffer;   // 0x08  (inline storage starts here when the flag is set)

    uint32_t BSTArray_Add_Sphere(Sphere params);
    void CombatMathUtilities_ShapeCollection_AddShape_CombatMathUtilities_Sphere(const Sphere* params, uint16_t id, Flags flags);

    Slot* GetData()
    {
        return (state & 0x80000000) ? (Slot*)&ShapeArray_ExtendedBuffer_Core_Buffer : ShapeArray_ExtendedBuffer_Core_Buffer;
    }
};

void ShapeCollection::CombatMathUtilities_ShapeCollection_AddShape_CombatMathUtilities_Sphere(const Sphere* arShape, uint16_t ausID, Flags aFlags)
{
    uint32_t index = BSTArray_Add_Sphere(*arShape);
    GetData()[index].id = ausID;
    GetData()[index].flags |= aFlags.value;
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_AddShape_CombatMathUtilities_Sphere

// @f4 0x1408aff70  bscore/BSTArray.inl:219
namespace ns_BSTArray_AppendTo_BSFastNavmeshEdgeHandle {
// src: PC_PDB_2019 0x1408aff70

extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

class BSNavmesh;

// src: PDB 1.10.155 (the navmesh triangle an edge belongs to)
struct __declspec(align(8)) BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155 (the triangle handle plus the edge's index in that triangle)
struct __declspec(align(8)) BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}

    int iEdgeIndex;
};

// The allocator functor BSTArray hands to BSTArrayBase.  src: RTTI (vtable)
struct ScrapArrayFunctor
{
    ScrapArrayFunctor(BSScrapArrayAllocator* apAllocator) : vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(apAllocator) {}

    const unsigned char* vftable;
    BSScrapArrayAllocator* allocator;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount) {
            ScrapArrayFunctor kFunctor(this);
            return SetAllocSize(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&kFunctor), this->capacity, auiCount, sizeof(T));
        }
        return true;
    }

    __forceinline unsigned int Grow()
    {
        ScrapArrayFunctor kFunctor(this);
        unsigned int uiIndex = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&kFunctor), this->capacity, sizeof(T));
        // the functor's destructor puts the base class vtable back
        kFunctor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;
        return uiIndex;
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }

    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::AppendTo<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSFastNavmeshEdgeHandle

// @f4 0x1408b0210  bspathfinding/BSNavmeshRaycast.h:78
namespace ns_BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_lambda_154e0a9a {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// A lambda that decides edge by edge whether the ray may cross (its type has no name in C++).
struct EdgeFilterLambda {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return CombatCoveredPath_lambda_154e0a9a_operator_call(from, to, edgeType);
    }

    // the lambda's operator()  // src: modding community (Buffout 4 PDB)
    bool CombatCoveredPath_lambda_154e0a9a_operator_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    bool Cast(FindMatchingEdgeFunctorUseHandles& matchEdge, EdgeFilterLambda& canTraverse,
                       BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
bool BSNavmeshRaycast::Cast(FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                                     EdgeFilterLambda& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 rayStart = start->location;
        NiPoint3 rayEnd = *end;
        BSFastNavmeshEdgeLocation hcurrentEdge = *start;
        uint32_t steps = 0;
        do {
            hcurrentEdge.edge = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.location);
            if (hcurrentEdge.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            success = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                success = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.edge, &edgeVert0, &edgeVert1);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.edge != -1);

        arOutLocation = hcurrentEdge;
        if (success) {
            arOutLocation.edge = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.location.x = rayEnd.x;
            arOutLocation.location.y = rayEnd.y;
            arOutLocation.location.z = z;
        }
    }
    return success;
}
}   // namespace ns_BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_lambda_154e0a9a

// @f4 0x1408b0690  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_52d3705c {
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

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const unsigned &handle, Actor *&reference);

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
struct ProximityQuery {
  char request[0x40];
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
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distance > query->radius * query->radius;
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
void BSTArray_ConditionalRemove_lambda_52d3705c(HandleList &list, const ProximityVisitor &aFunctor,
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
}   // namespace ns_BSTArray_ConditionalRemove_lambda_52d3705c

// @f4 0x1408b08a0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_f74b16a9 {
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
void BSTArray_ConditionalRemove_lambda_f74b16a9(HandleList &list, const ProximityVisitor<0x78> &aFunctor,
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
}   // namespace ns_BSTArray_ConditionalRemove_lambda_f74b16a9

// @f4 0x1408b0ab0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CombatNavmeshSearchNode_BSScrapArrayAllocator {
// NiPoint3  // src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

// BSFastNavmeshTriHandle  // src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
    {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
    }
};

// BSFastNavmeshTriLocation  // src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other) : BSFastNavmeshTriHandle(other), Location(other.Location)
    {
    }
};

// CombatFlagsT  // src: PDB 1.10.155
struct CombatFlagsT
{
    char Flags;
};

// CombatNavmeshSearchNode  // src: PDB 1.10.155
struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT Flags;

    CombatNavmeshSearchNode() {}

    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& other)
        : BSFastNavmeshTriLocation(other), fDistance(other.fDistance), usUserData(other.usUserData),
          ucGoalIndex(other.ucGoalIndex), Flags(other.Flags)
    {
    }
};

// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct CombatNavmeshSearchNodeArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_ConstructItems_CombatNavmeshSearchNode_BSScrapArrayAllocator(CombatNavmeshSearchNodeArray* array, unsigned int aiStartIndex, int aiCount, const CombatNavmeshSearchNode* aP0)
{
    CombatNavmeshSearchNode* dest = (CombatNavmeshSearchNode*)array->allocator.data + aiStartIndex;
    for (unsigned int i = 0; i < (unsigned int)aiCount; ++i)
    {
        if (dest != nullptr)
            new (dest) CombatNavmeshSearchNode(*aP0);
        ++dest;
    }
}
}   // namespace ns_BSTArray_ConstructItems_CombatNavmeshSearchNode_BSScrapArrayAllocator

// @f4 0x1408b0ca0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_GenericShape_320 {
namespace CombatMathUtilities
{
	// A shape kept as a raw 160-byte buffer.  src: PC_PDB_2019 0x1408b0ca0
	class GenericShape {
	public:
		unsigned char pBuffer[160];
	};
}

// Small-buffer allocator: a capacity word (bit 31 set while the elements live in the inline
// buffer), then either the heap pointer or N bytes of inline storage.  src: PC_PDB_2019 0x1408b0ca0
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
	void* GetBuffer() { return (capacity & 0x80000000u) ? static_cast<void*>(data.local) : data.heap; }

	uint32_t capacity;
	union {
		void* heap;
		char local[N];
	} data;
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b0ca0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0);
};

// Copy-constructs aiCount elements from aP0, starting at aiStartIndex.
// src: PC_PDB_2019 0x1408b0ca0
template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
{
	T* item = static_cast<T*>(this->GetBuffer()) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0);
	}
}

template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::
	ConstructItems<const CombatMathUtilities::GenericShape&>(uint32_t, uint32_t, const CombatMathUtilities::GenericShape&);
}   // namespace ns_BSTArray_ConstructItems_GenericShape_320

// @f4 0x1408b0da0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_Cone {
namespace CombatMathUtilities {
struct Cone { unsigned char data[40]; };
struct GenericShape {
    unsigned char data[160];
    GenericShape(const Cone& cone) { memcpy_s(data, sizeof(data), &cone, sizeof(cone)); }
};
}
template <unsigned N>
struct BSTSmallArrayHeapAllocator {
    unsigned capacity;
    union { void* heap; unsigned char local[N]; };
};
template <class T, class Allocator>
struct BSTArray : Allocator {
    unsigned size;
    template <class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
typedef BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > ShapeArray;
template <> template <>
// src: PC_PDB_2019 0x1408b0da0
void ShapeArray::ConstructItems<CombatMathUtilities::Cone>(unsigned aiStartIndex, unsigned aiCount, CombatMathUtilities::Cone aP0)
{
    using CombatMathUtilities::GenericShape;
    GenericShape* next = static_cast<GenericShape*>(capacity & 0x80000000 ? static_cast<void*>(local) : heap) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) GenericShape(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_Cone

// @f4 0x1408b0e20  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_CombatCoveredPath {
// A 3D point.  src: PC_PDB_2019 0x1408b0e20; copy form: Library L0320 / L0369
class NiPoint3 {
public:
	NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

	float x;
	float y;
	float z;
};

// Two values kept together.  src: PC_PDB_2019 0x1408b0e20
template <class T1, class T2>
struct BSTTuple {
	BSTTuple(const T1& a, const T2& b) : first(a), second(b) {}

	T1 first;
	T2 second;
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b0e20
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
	template <class P0, class P1>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0, P1 aP1);
};

// Constructs aiCount elements from (aP0, aP1), starting at aiStartIndex.
// src: PC_PDB_2019 0x1408b0e20
template <class T, class Allocator>
template <class P0, class P1>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0, P1 aP1)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0, aP1);
	}
}

template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::
	ConstructItems<NiPoint3, float>(uint32_t, uint32_t, NiPoint3, float);
}   // namespace ns_BSTArray_ConstructItems_CombatCoveredPath

// @f4 0x1408b0f30  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_Sphere {
struct Elem
{
    explicit Elem(const void* src) { memcpy_s(data, 0xa0, src, 0x14); }
    char data[0xa0];
};

struct Storage
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union {
        Elem* heap;   // 0x08
        char inlineData[8];
    };
};

void BSTArray_ConstructItems_Sphere(Storage* self, uint32_t aiStartIndex, uint32_t aiCount, const void* aP0)
{
    Elem* base = (self->flags & 0x80000000) ? (Elem*)&self->heap : self->heap;
    Elem* p = base + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++p)
        new (p) Elem(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_Sphere

// @f4 0x1408b0fb0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CombatMathUtilities {
namespace CombatMathUtilities {
class __declspec(align(16)) GenericShape {
public:
    float fData[40];
};
}

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return bLocal ? (void*)LocalBuffer : pHeapBuffer; }
    const void* QBuffer() const { return bLocal ? (const void*)LocalBuffer : pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;
    const_iterator begin() const { if (!size) return 0; return (const T*)this->QBuffer(); }
    const_iterator end() const { if (!size) return 0; return (const T*)this->QBuffer() + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->QBuffer())[auiIndex]; }
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);
    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDestArray) const;
};

typedef CombatMathUtilities::GenericShape Shape;
typedef BSTSmallArrayHeapAllocator<320> ShapeAllocator;

// src: PC_PDB_2019 0x1408b0fb0
template <>
template <>
bool BSTArray<Shape, ShapeAllocator>::CopyTo<Shape, ShapeAllocator>(BSTArray<Shape, ShapeAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.uiCapacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<ShapeAllocator>(&arDestArray), uiCapacity, size, sizeof(Shape)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_CombatMathUtilities

// @f4 0x1408b1480  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered* vtbl;
};

struct CombatGroup
{
	uint8_t pad00[0x30];
	uint32_t MemberArray_iSize; // 0x30
};

struct CombatController
{
	uint8_t pad00[0x40];
	CombatGroup* pCombatGroup; // 0x40
};

struct Actor
{
	uint8_t pad00[0x328];
	CombatController* pCombatController; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
CombatPath* CombatPathT_ctor_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered flags);
CombatPath* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered flags);
CombatPath* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered flags);
CombatPath* CombatPathT_ctor_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone_Actor(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered aParameters)
{
	CombatPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0xF8);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA0);
			made = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0xC0);
			made = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x68);
			made = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone_Actor(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	made->vtbl->Setup(made, aParameters);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered

// @f4 0x1408b1660  game/ai/combat/CombatPathUtilities.inl:31
namespace ns_CombatPathUtilities_CreateCustomPath {
// CombatPathUtilities_CreateCustomPath: a sort entry point: passes the range and the (empty) comparison object on to CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered(void* a_first, void* a_last, Less a_pred);

void CombatPathUtilities_CreateCustomPath(void* apActor, void* arRequest, Less arDestination)
{
    CombatPathUtilities_CreateCombatPath_CombatPathRequestCovered(apActor, arRequest, arDestination);
}
}   // namespace ns_CombatPathUtilities_CreateCustomPath

// @f4 0x1408b1670  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatCoveredPath {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatCoveredPath(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatCoveredPath(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatCoveredPath;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatCoveredPath

// @f4 0x1408b16a0  game/ai/combat/combatdelegate.h:88
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatCoveredPath {
void CombatCoveredPath_ProcessEvent(void*, void*);
void* CombatPtr_GetObjectA(void*, void*);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatCoveredPath(void* arObjectPtr, void* aArgument1)
{
    void* result = CombatPtr_GetObjectA(arObjectPtr, aArgument1);
    CombatCoveredPath_ProcessEvent(result, aArgument1);
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatCoveredPath

// @f4 0x1408b16c0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_267c2677 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* arArray, const uint16_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_267c2677

// @f4 0x1408b1710  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_b53d00f9 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* arArray, const uint16_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_b53d00f9

// @f4 0x1408b1760  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_2ebd2f63 {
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
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_2ebd2f63b1c7271fe17ca25e97e682e0_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest2ebd2f63b1c7271fe17ca25e97e682e0 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_2ebd2f63b1c7271fe17ca25e97e682e0_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_2ebd2f63(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_2ebd2f63<ShapeTest2ebd2f63b1c7271fe17ca25e97e682e0>(ShapeTest2ebd2f63b1c7271fe17ca25e97e682e0& functor)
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
}   // namespace ns_BSTArray_ForEach_lambda_2ebd2f63

// @f4 0x1408b1920  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_ceabc43e {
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
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_ceabc43e3b0a583d6c94361bd08ff505_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTestceabc43e3b0a583d6c94361bd08ff505 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_ceabc43e3b0a583d6c94361bd08ff505_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_ceabc43e(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_ceabc43e<ShapeTestceabc43e3b0a583d6c94361bd08ff505>(ShapeTestceabc43e3b0a583d6c94361bd08ff505& functor)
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
}   // namespace ns_BSTArray_ForEach_lambda_ceabc43e

// @f4 0x1408b19f0  game/ai/combat/CombatPathBuilder.inl:104
namespace ns_CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_lambda_b88b80e0_int {

struct BSFastNavmeshTriLocation {
    BSNavmesh* ptr;
    uint16_t id;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 pos;
};

struct Arg1 {
    void* a;
    NiPoint3* b;
};

struct Arg3 {
    BSFastNavmeshTriLocation* a2;
    bool* result;
    BSFastNavmeshTriLocation* a1;
    void* a4;
    uint32_t* a3;
};

struct Arg4 {
    void* ptr;
    uint16_t id;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t val;
    uint32_t pad14;
    NiPoint3 pos;
};

void BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_lambda_154e0a9a(Arg1*, void*, Arg3*, Arg4*);

bool CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_lambda_b88b80e0_int(BSFastNavmeshTriLocation* arStart, BSFastNavmeshTriLocation* arEnd, uint32_t* ariLastEdge, void* arFunctor)
{
    bool bresult = false;
    if (arStart->id == arEnd->id && arStart->ptr == arEnd->ptr)
    {
        return true;
    }

    Arg3 traverseFunctor;
    traverseFunctor.a2 = arEnd;
    traverseFunctor.result = &bresult;
    traverseFunctor.a1 = arStart;
    traverseFunctor.a4 = arFunctor;
    traverseFunctor.a3 = ariLastEdge;

    Arg4 edgeLocation;
    edgeLocation.ptr = arStart->ptr;
    edgeLocation.id = arStart->id;
    edgeLocation.val = *ariLastEdge;
    edgeLocation.pos.x = arStart->pos.x;
    edgeLocation.pos.y = arStart->pos.y;
    edgeLocation.pos.z = arStart->pos.z;

    Arg1 rayCast;
    rayCast.a = &edgeLocation;
    rayCast.b = &arEnd->pos;

    void* matchingEdgeFunctor;
    BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_lambda_154e0a9a(&rayCast, &matchingEdgeFunctor, &traverseFunctor, &edgeLocation);
    return bresult;
}
}   // namespace ns_CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_lambda_b88b80e0_int

// @f4 0x1408b1ac0  game/ai/combat/CombatPathBuilder.h:187
namespace ns_CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_lambda_b88b80e0_CombatCoveredPath {
class QuerySubject;
class QueryKey;
class QueryResult;

// Looks the key up for the subject; writes the found index (or -1) through index.
QueryResult* CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_lambda_b88b80e0_int(QuerySubject* subject, QueryKey* key, int32_t* index, void* extra);

// src: reasoned name. The same lookup when the caller does not need the index.
QueryResult* CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_lambda_b88b80e0_CombatCoveredPath(QuerySubject* arStart, QueryKey* arEnd, void* arFunctor)
{
    int32_t ilastEdge = -1;
    return CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_lambda_b88b80e0_int(arStart, arEnd, &ilastEdge, arFunctor);
}
}   // namespace ns_CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_lambda_b88b80e0_CombatCoveredPath

// @f4 0x1408b1b20  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCovered {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingGoalPolicyCovered_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingGoalPolicyCovered_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. A combat pathing goal policy (virtual slot 8 takes its type id).
class CombatNavmeshSearch {
public:
    virtual void Unk00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual void SetTypeId(uint32_t id);  // 08 (reasoned name)
};

// src: STRING "CombatPathingGoalPolicyCovered" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCovered(CombatNavmeshSearch* policy)
{
    uint32_t id;
    if (!(CombatPathingGoalPolicyCovered_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyCovered_GetClassType_local_static_guard |= 1;
        id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingGoalPolicyCovered", 0, 0);
        CombatPathingGoalPolicyCovered_GetClassType_uiclassType = id;
    }
    policy->SetTypeId(CombatPathingGoalPolicyCovered_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCovered

// @f4 0x1408b1b90  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatCoverLocation {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatCoverLocation(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatCoverLocation

// @f4 0x1408b1bd0  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatCoverSearch {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatCoverSearch(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatCoverSearch

// @f4 0x1408b1c10  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatCoverSearchDebugData {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatCoverSearchDebugData(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatCoverSearchDebugData

// @f4 0x1408b1c50  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatCoverSearchResult_NiPointer {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatCoverSearchResult_NiPointer(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatCoverSearchResult_NiPointer

// @f4 0x1408b1c90  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatCoveredPath {
CountedRefObject* CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatCoveredPath(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatCoveredPath

// @f4 0x1408b1cd0  bscore/BSTArray.inl:252
namespace ns_BSTArray_PrependTo_BSFastNavmeshEdgeHandle {

// src: reasoned layout (BSFastNavmeshTriHandle, named in the map: the navmesh and a triangle index; copied member by
// member, as the kept CombatNavmeshCoverEdge constructor 0x1410082f0 and this function show)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), usTriangle(arHandle.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arHandle)
    {
        pNavmesh = arHandle.pNavmesh;
        usTriangle = arHandle.usTriangle;
        return *this;
    }

    BSNavmesh* pNavmesh;          // 0x00
    unsigned short usTriangle;    // 0x08
};

// src: reasoned layout (BSFastNavmeshEdgeHandle, 0x18 bytes: a triangle handle and the edge index; the edge is the
// int BSNavmesh::GetEdgeVertices takes)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshTriHandle kTriangle;   // 0x00
    int iEdge;                          // 0x10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        const T* pItem;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }

    bool SetSize(uint32_t auiCount);   // reasoned: SetSize of <BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> (no name in the map)

    // Puts the items in front of arDestArray's items. The result is never set (the game returns false on both paths).
    template <class T2, class Allocator2>
    bool PrependTo(BSTArray<T2, Allocator2>& arDestArray) const
    {
        bool bResult = false;
        const uint32_t uiDestSize = arDestArray.size;
        if (arDestArray.SetSize(uiDestSize + size))
        {
            arDestArray.MoveItems(arDestArray.GetData(), size, 0, uiDestSize, sizeof(T2));
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.GetData()[uiIndex++] = *it;
        }
        return bResult;
    }
};

// src: PC_PDB_2019 0x1408b1cd0
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::PrependTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_PrependTo_BSFastNavmeshEdgeHandle

// @f4 0x1408b1d90  bscore/BSTArray.inl:252
namespace ns_BSTArray_PrependTo_CombatNavmeshSearchNode {
// Gamebryo point; its assignment copies the three coordinates.
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// A 40-byte array element. Assignment copies the named members and leaves the words at +0x0C and +0x1C alone.
struct Entry {
    void* unk00;
    uint16_t unk08;
    uint32_t unk0C;
    NiPoint3 unk10;
    uint32_t unk1C;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
    uint8_t unk27;

    Entry& operator=(const Entry& other) {
        unk00 = other.unk00;
        unk08 = other.unk08;
        unk10 = other.unk10;
        unk20 = other.unk20;
        unk24 = other.unk24;
        unk26 = other.unk26;
        unk27 = other.unk27;
        return *this;
    }
};

// BSTArray of entries; BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetSize resizes it to newSize elements.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetSize(uint32_t newSize);

    Entry* begin() {
        return size == 0 ? 0 : static_cast<Entry*>(data);
    }
    Entry* end() {
        return size == 0 ? 0 : static_cast<Entry*>(data) + size;
    }
};

struct EntryOwner {
    void* unk00;
    EntryArray entries;

    bool BSTArray_PrependTo(EntryArray& out);
};

// Grows out by this object's entries, shifts out's old entries up and copies this object's entries in front.
bool EntryOwner::BSTArray_PrependTo(EntryArray& arDestArray) {
    uint32_t count = arDestArray.size;
    if (arDestArray.BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetSize(entries.size + count)) {
        arDestArray.MoveItems(arDestArray.data, entries.size, 0, count, sizeof(Entry));
        uint32_t index = 0;
        for (Entry& entry : entries) {
            static_cast<Entry*>(arDestArray.data)[index++] = entry;
        }
    }
    return false;
}
}   // namespace ns_BSTArray_PrependTo_CombatNavmeshSearchNode

// @f4 0x1408b1ea0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathRequestCovered {
extern char AutoRegisterFactory_vftable_CombatPathRequestCovered;
extern char AutoRegisterCombatObject_vftable_CombatPathRequestCovered;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathRequestCovered(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPathRequestCovered;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathRequestCovered;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathRequestCovered

// @f4 0x1408b1f60  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatCoveredPathDebugData_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatCoveredPathDebugData;
extern char AutoRegisterCombatObject_CombatCoveredPathDebugData_vftable;
extern unsigned int CombatCoveredPathDebugData_GetClassType_uiclassType;
extern unsigned int CombatCoveredPathDebugData_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatCoveredPathDebugData_ctor(Registrant* object)
{
    if ((CombatCoveredPathDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPathDebugData_GetClassType_local_static_guard |= 1;
        CombatCoveredPathDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPathDebugData");
    }
    unsigned int handle;
    unsigned int id = CombatCoveredPathDebugData_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPathDebugData;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatCoveredPathDebugData_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoveredPathDebugData_ctor

// @f4 0x1408b2050  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathRequestCovered {
struct CoveredPathFactoryRegistration {
    const void* const* dispatch;
};

class CombatFactoryManager;
class CombatFactoryTable;

extern const void* const AutoRegisterFactory_vftable_CombatPathRequestCovered[];
extern const void* const AutoRegisterCreator_vftable_CombatPathRequestCovered[];

CombatFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(CombatFactoryTable* table, const uint32_t* typeId, CoveredPathFactoryRegistration** creator);

// src: RTTI (the two factory dispatch tables) and the covered-path creator registration.
CoveredPathFactoryRegistration* RegisterCoveredPathCreator(CoveredPathFactoryRegistration* creator,
                                                            const uint32_t& arIdentifier)
{
    creator->dispatch = AutoRegisterFactory_vftable_CombatPathRequestCovered;
    CoveredPathFactoryRegistration* registeredCreator = creator;
    CombatFactoryManager* manager = BSTSingletonImplicit_QInstance_CombatObjectBase();
    CombatFactoryTable* table = reinterpret_cast<CombatFactoryTable*>(
        reinterpret_cast<unsigned char*>(manager) + 8);
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(table, &arIdentifier, &registeredCreator);
    creator->dispatch = AutoRegisterCreator_vftable_CombatPathRequestCovered;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathRequestCovered

// @f4 0x1408b20a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPathDebugData {
// Constructor of the auto-registering creator for CombatCoveredPathDebugData: registers the creator with the combat
// object factory manager under its key.  src: RTTI (class and vtable names)

class CombatObjectBase;              // src: RTTI
class CombatCoveredPathDebugData;    // src: RTTI

template <class Base>
class __declspec(novtable) IBSTCreator  // src: RTTI
{
public:
	virtual Base* Create();
};

template <class Derived, class Base>
struct BSTDerivedCreator;  // src: RTTI

template <class Key, class Base, int SIZE>
class BSTCreateFactoryManager  // src: RTTI
{
public:
	struct CreatorMap
	{
		void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(const Key& a_key, IBSTCreator<Base>* const& a_creator);  // insert
	};

	static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();  // the singleton

	uint64_t unk00;  // 00
	CreatorMap creators;  // 08
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 0x200> CombatObjectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory : public IBSTCreator<CombatObjectBase>  // src: RTTI
{
public:
	AutoRegisterFactory(const uint32_t& a_key)
	{
		IBSTCreator<CombatObjectBase>* creator = this;
		Manager::BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(a_key, creator);
	}

	virtual CombatObjectBase* Create();
};

template <class T, class Manager>
class AutoRegisterCreator :
	public AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, Manager>  // src: RTTI
{
public:
	AutoRegisterCreator(const uint32_t& a_key);

	virtual CombatObjectBase* Create();
};

template <>
AutoRegisterCreator<CombatCoveredPathDebugData, CombatObjectFactoryManager>::AutoRegisterCreator(const uint32_t& a_key) :
	AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>, CombatObjectFactoryManager>(a_key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPathDebugData

// @f4 0x1408b20f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestCovered {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestCovered;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestCovered, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestCovered, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestCovered

// @f4 0x1408b2140  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathRequestCovered {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathRequestCovered;
template <class T0, class T1, class T2>
class CombatPathT;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathRequestCovered

// @f4 0x1408b2190  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPathDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPathDebugData;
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
AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPathDebugData

// @f4 0x1408b21e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestCovered {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestCovered;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestCovered

// @f4 0x1408b2230  bspathfinding/BSPathfind.h:553
class CombatPathingRequestCovered;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x1408b22f0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestCovered {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestCovered;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingRequestCovered;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestCovered(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestCovered;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingRequestCovered;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestCovered

// @f4 0x1408b23b0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_NiPoint3_float_ctor {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSScrapArray_BSTTuple_NiPoint3_float_ctor(ScrapArray10* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 0x10);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_NiPoint3_float_ctor

// @f4 0x1408b2420  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_CombatNavmeshSearchNode_ctor {
// A BSTArray of 0x28-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray28 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x28-byte items.
ScrapArray28* BSScrapArray_CombatNavmeshSearchNode_ctor(ScrapArray28* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 0x28);
    return array;
}
}   // namespace ns_BSScrapArray_CombatNavmeshSearchNode_ctor

// @f4 0x1408b2490  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CombatCoverSearchDebugData {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_CombatCoverSearchDebugData(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_CombatCoverSearchDebugData

// @f4 0x1408b24b0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_ctor {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_ctor(ScrapArray10* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_ctor

// @f4 0x1408b2520  bscore/BSTArray.inl:56
namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_ctor {
// A BSTArray of 0x28-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray28 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x28-byte items.
ScrapArray28* BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_ctor(ScrapArray28* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 0x28);
    return array;
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_ctor

// @f4 0x1408b2590  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_GenericShape {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray140* BSTArray_ctor_GenericShape(SmallArray140* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTArray_ctor_GenericShape

// @f4 0x1408b2630  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_CombatMathUtilities_GenericShape_2_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray140* BSTSmallArray_CombatMathUtilities_GenericShape_2_ctor(SmallArray140* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTSmallArray_CombatMathUtilities_GenericShape_2_ctor

// @f4 0x1408b26c0  game/ai/combat/combatdelegate.h:87
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_void_cdecl_CombatSuppressiveFireRequest_ctor_CombatCoveredPath(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    CombatPtr_ctor(self);
    (self)->unk_field_2 = unk_arg2;
    return self;
}

// @f4 0x1408b26f0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual bool VFunc08(CombatNavmeshSearch* apSearch);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class CombatCoverSearch {
public:
    void SetRequest(const CombatPathingRequest* apRequest);
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void VFunc00();

    uint8_t pad08[0x168];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint8_t pad178[0x50];
    uint32_t eState;
    uint32_t pad1CC;
};

class CombatPathingGoalPolicyCovered {
public:
    CombatPathingGoalPolicyCovered() : pSearch(nullptr), pCoverSearch(nullptr) {}

    void Setup(CombatNavmeshSearch* apSearch) {
        CombatCoverSearch* pCover = pCoverSearch;
        pSearch = apSearch;
        pCover->SetRequest(apSearch->spRequest.pPtr);
    }

    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : pSearch(nullptr), pUnk08(nullptr), bUnk14(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pUnk08;
    uint32_t uiFlags;
    bool bUnk14;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0.0f), bInTunnel(false) {
        this->uiFlags = 0x10000;
    }

    void Setup(CombatNavmeshSearch* apSearch) {
        BasePolicy::Setup(apSearch);
        const CombatPathingRequest* pReq = this->pSearch->spRequest.pPtr;
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*pReq);
        bInTunnel = false;
    }

    float fTunnelCost;
    bool bInTunnel;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

// src: PC_PDB_2019 0x1408b26f0
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(
    CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!spRequest.pPtr->VFunc08(this)) {
        eState = 2;
    }
    CombatPathingGoalPolicyCovered::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b27b0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingSearchPolicyCovered {
struct CombatPathBuilder;
struct Object2;
struct CombatPathingRequest;

struct CombatPathBuilder
{
    void* m0; // +0x0
    uint8_t pad8[0x168];
    CombatPathingRequest* m170; // +0x170
    uint8_t pad178[0x50];
    int m1c8; // +0x1c8
    uint8_t pad1cc[0x4];
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
    unsigned char m1e0; // +0x1e0
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    int m24; // +0x24
};

struct CombatPathingRequest
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyCovered[];
void CombatCoverSearch_SetRequest(void*, void*);
void CombatNavmeshSearch_ctor(void*);
void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(Object2*, void*);

void* CombatNavmeshSearchT_ctor_CombatPathingSearchPolicyCovered(CombatPathBuilder* apBuilder)
{
    CombatNavmeshSearch_ctor(apBuilder);
    apBuilder->m1d0 = 0;
    apBuilder->m1d8 = 0;
    Object2* sub = (Object2*)&apBuilder->m1e0;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m10 = 0x10000;
    sub->m18 = NiPoint3_ZERO;
    sub->m1c = NiPoint3_ZERO_y;
    sub->m20 = NiPoint3_ZERO_z;
    (&sub->m24)[0] = 0;
    CombatPathingRequest* value2 = apBuilder->m170;
    apBuilder->m0 = CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyCovered;
    if (value2->vf8(apBuilder) == 0)
    {
        apBuilder->m1c8 = 2;
    }
    void* value3 = apBuilder->m1d8;
    apBuilder->m1d0 = apBuilder;
    CombatCoverSearch_SetRequest(value3, (&apBuilder->m170)[0]);
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(sub, apBuilder);
    return apBuilder;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingSearchPolicyCovered

// @f4 0x1408b2910  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
class CombatNavmeshSearch;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R> class BSTSmartPointer {
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
};

class CombatPathingRequest {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);
    virtual void vf00();
    uint64_t unk008;
    uint64_t NodeHeap_Arena_pHead;
    uint64_t NodeHeap_Arena_ppTail;
    uint64_t NodeHeap_Arena_pCurr;
    uint64_t NodeHeap_Arena_pAvail;
    uint64_t NodeHeap_Arena_pCurrAddPos;
    uint64_t NodeHeap_Arena_pCurrHeadPos;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t AStarNodeMap_pRoot;
    uint64_t AStarNodeMap_pAvailNodes;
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
    uint64_t pBestNodeSoFar;
    uint64_t pLastSearchedNode;
    uint64_t pStartAStarNode;
    uint64_t SearchTimer_iStartTime;
    uint64_t SearchTimer_iTargetTime;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t NodeArray_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t LinkArray_pBuffer;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t WaypointArray_pBuffer;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t pAlternateGoalNode;
    uint32_t eState;
    uint32_t unk1cc;
};

class CombatPathingGoalPolicyStandard {
public:
    CombatPathingGoalPolicyStandard() : pSearch(0) {}
    void Setup(CombatNavmeshSearch* apSearch);
    CombatNavmeshSearch* pSearch;
    uint64_t pRequest, unk10, unk18, unk20;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : pSearch(0), pRequest(0), uiFlags(0x10000), bBackward(false) {}
    void Setup(CombatNavmeshSearch* apSearch);
    CombatNavmeshSearch* pSearch;
    uint64_t pRequest;
    uint32_t uiFlags;
    bool bBackward;
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(CombatPathingRequest const& arRequest);
};

template <class P> class CombatPathingSearchPolicyTunnel : public P {
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0), bTunneled(false) {}
    void Setup(CombatNavmeshSearch* apSearch) {
        P::Setup(apSearch);
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*this->pSearch->spRequest);
        bTunneled = false;
    }
    float fTunnelCost;
    bool bTunneled;
};

template <class G, class S> class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);
    virtual void vf00();
};

struct SearchPolicyRef { CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>* p; };
// src: PC_PDB_2019 0x1408b2910
template <> CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    SearchPolicyRef policy = { this };
    if (!spRequest->SetupSearch(this))
        eState = 2;
    CombatPathingGoalPolicyStandard::Setup(this);
    policy.p->Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408b2a50  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyCovered {
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyCovered;

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyCovered(VtableObject* object)
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(object);
    object->vtable = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyCovered;
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyCovered

// @f4 0x1408b2a80  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyStandard {
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyStandard;

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyStandard(VtableObject* object)
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(object);
    object->vtable = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyStandard;
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyStandard

// @f4 0x1408b2ab0  game/ai/combat/CombatPathBuilder.h:175
extern char CombatPathBuilderT_vftable_CombatPathingGoalPolicyCovered;

void CombatPathBuilderOpen_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatPathBuilderT_ctor_CombatPathingGoalPolicyCovered(VtableObject* object)
{
    CombatPathBuilderOpen_ctor(object);
    object->vtable = &CombatPathBuilderT_vftable_CombatPathingGoalPolicyCovered;
    return object;
}

// @f4 0x1408b2ae0  game/ai/combat/CombatPathBuilder.h:175
extern char CombatPathBuilderT_vftable_CombatPathingGoalPolicyStandard;

void CombatPathBuilderStandard_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatPathBuilderT_ctor_CombatPathingGoalPolicyStandard(VtableObject* object)
{
    CombatPathBuilderStandard_ctor(object);
    object->vtable = &CombatPathBuilderT_vftable_CombatPathingGoalPolicyStandard;
    return object;
}

// @f4 0x1408b2b40  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone {
struct CombatController;
struct CombatPathContext;

struct CoverReference
{
    const void* dispatch;
    long referenceCount;
};

struct SharedPathData
{
    long referenceCount;
};

struct CoverReferencePtr
{
    CoverReference* value;

    CoverReferencePtr(const CoverReferencePtr& source) : value(source.value)
    {
        CoverReference* cover = source.value;
        if (cover)
            _InterlockedIncrement(&cover->referenceCount);
    }
};

struct OwnedCoverReferencePtr
{
    CoverReference* value;

    OwnedCoverReferencePtr(const OwnedCoverReferencePtr& source) : value(source.value)
    {
        CoverReference* cover = source.value;
        if (cover)
            _InterlockedIncrement(&cover->referenceCount);
        value = cover;
    }
};

struct SharedPathDataPtr
{
    SharedPathData* value;

    SharedPathDataPtr(const SharedPathDataPtr& source) : value(source.value)
    {
        SharedPathData* data = source.value;
        if (data)
            _InterlockedIncrement(&data->referenceCount);
    }
};


struct CombatCoveredPath
{
    const void* dispatch;

    CombatPathRequestCovered& Request()
    {
        return *reinterpret_cast<CombatPathRequestCovered*>(
            reinterpret_cast<uint8_t*>(this) + 0xd0);
    }
};

extern const char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered;
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(CombatCoveredPath* path, CombatController* controller,
                   CombatPathContext* context);

CombatCoveredPath* CombatPathT_ctor_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone(CombatCoveredPath* path, CombatController* apActor,
                                const CombatPathRequestCovered* arRequest,
                                const CombatPathDestinationNone* arDestination,
                                CombatPathContext* aParameters)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, apActor, aParameters);
    path->Request().CombatPathRequestCovered::CombatPathRequestCovered(*arRequest);
    path->dispatch = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered;
    return path;
}
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b2bf0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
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


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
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
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestCovered*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b2ca0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
uint64_t CombatPath_ctor(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char CombatCoveredPath_vftable[];
extern unsigned char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone[];

uint64_t CombatPathT_ctor_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(uint64_t self, uint64_t apActor, uint64_t arRequest, uint64_t arDestination, uint64_t aParameters)
{
    CombatPath_ctor(self, apActor, aParameters);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatCoveredPath_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x40) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x50) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x58) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x68) = static_cast<uint64_t>(0);
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arRequest);
    *reinterpret_cast<uint32_t*>(self + 0x70) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(self + 0x74) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>(self + 0x78) = value611;
    const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arRequest);
    if (!(value821 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value821)->value);
    }
    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arRequest + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x80) = value941;
    const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(arRequest + 0x8);
    if (!(value1051 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1051)->value);
    }
    *reinterpret_cast<uint64_t*>(self + 0x80) = value1051;
    const uint64_t value1251 = *reinterpret_cast<const uint64_t*>(arRequest + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x88) = value1251;
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(arRequest + 0x10);
    if (!(value1361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value1361)->value);
    }
    const uint32_t value1481 = *reinterpret_cast<const uint32_t*>(arRequest + 0x18);
    *reinterpret_cast<uint32_t*>(self + 0x90) = value1481;
    const uint32_t value1571 = *reinterpret_cast<const uint32_t*>(arRequest + 0x1c);
    *reinterpret_cast<uint32_t*>(self + 0x94) = value1571;
    const uint32_t value1661 = *reinterpret_cast<const uint32_t*>(arRequest + 0x20);
    *reinterpret_cast<uint32_t*>(self + 0x98) = value1661;
    const uint32_t value1751 = *reinterpret_cast<const uint32_t*>(arRequest + 0x24);
    *reinterpret_cast<uint32_t*>(self + 0x9c) = value1751;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatPathT_vftable_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone);
    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b2d70  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone_Actor {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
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
template CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestCovered*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone_Actor

// @f4 0x1408b3020  game/ai/combat/CombatPathingRequest.h:65
namespace ns_CombatPathingSearchArea_ctor_CombatCoveredPath {
// src: PC_PDB_2019 0x1408b3020

extern char NiRefObject_vftable[];  // NiRefObject vtable
extern char CombatObject_vftable[];  // CombatObject vtable
extern char CombatPathingSearchArea_vftable[];  // CombatPathingSearchArea vtable
extern long NiRefObject_ms_uiObjects;

void BSTArrayBase_ctor(BSTArrayBase* obj);  // BSTArrayBase::BSTArrayBase

struct CombatPathingSearchArea {
    void* vtable;         // 0x00
    uint32_t refCount;    // 0x08
    uint32_t reserved;    // 0x0c
    uint32_t flags;       // 0x10
    uint8_t pad[0x144];   // 0x14
    BSTArrayBase array;   // 0x158

    CombatPathingSearchArea();
};

CombatPathingSearchArea::CombatPathingSearchArea() {
    // NiRefObject base
    vtable = &NiRefObject_vftable;
    refCount = 0;

    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    // CombatObject base
    vtable = &CombatObject_vftable;
    // The flag lives 0x148 bytes before the array; address it from the array pointer.
    enum { kFlagWordsBeforeArray = 0x52 };
    uint32_t* flagsPtr = reinterpret_cast<uint32_t*>(&array) - kFlagWordsBeforeArray;
    *flagsPtr = 0x80000000u;

    // BSTArrayBase member
    BSTArrayBase_ctor(&array);

    // Final derived vtable
    vtable = &CombatPathingSearchArea_vftable;
}
}   // namespace ns_CombatPathingSearchArea_ctor_CombatCoveredPath

// @f4 0x1408b3280
namespace ns_CombatMathUtilities_ShapeCollection_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct ShapeCollection : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
ShapeCollection* CombatMathUtilities_ShapeCollection_ctor(ShapeCollection* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_ctor

// @f4 0x1408b3370
namespace ns_BSScrapArray_BSTTuple_NiPoint3_float_dtor {
struct BSTTupleNiPoint3Float;  // BSTTuple<NiPoint3,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<NiPoint3,float>, BSScrapArrayAllocator>
struct BSTTupleNiPoint3FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_NiPoint3_float_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleNiPoint3FloatArrayScrap::BSScrapArray_BSTTuple_NiPoint3_float_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_NiPoint3_float_dtor

// @f4 0x1408b33a0
namespace ns_BSScrapArray_CombatNavmeshSearchNode_dtor {
struct CombatNavmeshSearchNode;  // CombatNavmeshSearchNode
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>
struct CombatNavmeshSearchNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_CombatNavmeshSearchNode_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatNavmeshSearchNodeArrayScrap::BSScrapArray_CombatNavmeshSearchNode_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_CombatNavmeshSearchNode_dtor

// @f4 0x1408b33d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CombatCoverSearchDebugData {


// src: PC_PDB_2019 (class name)
class CombatCoverSearchDebugData : public NiRefObject
{
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1408b33d0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_dtor_CombatCoverSearchDebugData

// @f4 0x1408b3450  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_dtor {
struct BSTTupleFloatCombatController;  // BSTTuple<float,CombatController*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,CombatController*>, BSTArrayHeapAllocator>
struct BSTTupleFloatCombatControllerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatCombatControllerArray::BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_dtor

// @f4 0x1408b3490  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_dtor

// @f4 0x1408b34c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_dtor

// @f4 0x1408b34f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_GenericShape {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTArray_dtor_GenericShape(SmallArray140* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_GenericShape

// @f4 0x1408b3590
namespace ns_BSTSmallArray_CombatMathUtilities_GenericShape_2_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTSmallArray_CombatMathUtilities_GenericShape_2_dtor(SmallArray140* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTSmallArray_CombatMathUtilities_GenericShape_2_dtor

// @f4 0x1408b3610
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
extern "C" long _InterlockedDecrement(long* value);

struct CombatCoverSearch
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Object
{
    uint8_t unknown000[0x1d8];
    CombatCoverSearch* refCounted;
};

void CombatNavmeshSearch_dtor(Object* object);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(Object* object)
{
    CombatCoverSearch* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->m_uiRefCount) == 0)
        refCounted->DeleteThis();
    CombatNavmeshSearch_dtor(object);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b3640
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingSearchPolicyCovered {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CombatCoverSearch {
public:
    virtual ~CombatCoverSearch();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x1d8.
struct RefHolder1d8 {
    char pad00[0x1d8];               // 00
    CombatCoverSearch* object;  // 1d8
};

void CombatNavmeshSearch_dtor(RefHolder1d8* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x1d8, then hands the object on to 0x1408638f0.
void CombatNavmeshSearchT_dtor_CombatPathingSearchPolicyCovered(RefHolder1d8* holder)
{
    CombatCoverSearch* held = holder->object;
    if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
        held->DeleteThis();
    }
    CombatNavmeshSearch_dtor(holder);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingSearchPolicyCovered

// @f4 0x1408b3670
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CombatCoverSearch {
public:
    virtual ~CombatCoverSearch();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x1d8.
struct RefHolder1d8 {
    char pad00[0x1d8];               // 00
    CombatCoverSearch* object;  // 1d8
};

void CombatNavmeshSearch_dtor(RefHolder1d8* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x1d8, then hands the object on to 0x1408638f0.
void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(RefHolder1d8* holder)
{
    CombatCoverSearch* held = holder->object;
    if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
        held->DeleteThis();
    }
    CombatNavmeshSearch_dtor(holder);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408b36c0
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyCovered {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CombatCoverSearch {
public:
    virtual ~CombatCoverSearch();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x1d8.
struct RefHolder1d8 {
    char pad00[0x1d8];               // 00
    CombatCoverSearch* object;  // 1d8
};

void CombatNavmeshSearch_dtor(RefHolder1d8* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x1d8, then hands the object on to 0x1408638f0.
void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyCovered(RefHolder1d8* holder)
{
    CombatCoverSearch* held = holder->object;
    if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
        held->DeleteThis();
    }
    CombatNavmeshSearch_dtor(holder);
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyCovered

// @f4 0x1408b3700
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyCovered {
// src: reasoned name. A part embedded at +0x80 that is cleared first.
class CombatRayCastPath {
public:
    void CombatRayCastPath_dtor();
};

// src: reasoned name. An object that clears its embedded part and then its base state.
class PartedObject {
public:
    void CombatPathBuilder_dtor();  // clears the base state
    void CombatPathBuilderT_dtor_CombatPathingGoalPolicyCovered();

    char unk00[0x80];
    CombatRayCastPath part;  // 80
};

// Clears the part at +0x80, then the base state.
void PartedObject::CombatPathBuilderT_dtor_CombatPathingGoalPolicyCovered()
{
    part.CombatRayCastPath_dtor();
    CombatPathBuilder_dtor();
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyCovered

// @f4 0x1408b3720
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyStandard {
struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
    uint8_t unknown081[0x3f];
    uint8_t unknown0c0[0x110];
};

void CombatRayCastPath_dtor(uint8_t* element);
void BSPathingLocation_dtor(uint8_t* field);
void CombatPathBuilder_dtor(Object* object);

void CombatPathBuilderT_dtor_CombatPathingGoalPolicyStandard(Object* object)
{
    uint8_t* element = &object->unknown0c0[0x110];
    for (int i = 1; i >= 0; --i)
    {
        element -= 0x88;
        CombatRayCastPath_dtor(element);
    }
    BSPathingLocation_dtor(&object->unknown080);
    CombatPathBuilder_dtor(object);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyStandard

// @f4 0x1408b37a0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
extern void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered[];  // the vtable of this CombatPathT instance (src: RTTI .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@)

// src: RTTI (CombatPathT<...>, decorated .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@), seen as its vtable, its request state at +0x14 and the member
// destroyed at +0xd0.
struct CombatPathView {
    void** vtable;      // 00
    char unk08[0xc];    // 08
    uint32_t state;     // 14
    char unk18[0xb8];
    char member[8];     // D0
};

void CombatPath_Fail(CombatPathView* path);  // cancels the pending request
void CombatPathRequestCovered_dtor(void* member);                   // the member's destructor
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathView* path);     // the base part's destructor

// src: RTTI (this CombatPathT instance's destructor, written out as a free function). Sets the vtable, cancels the
// request while one is pending (states 1 to 4), destroys the member and then the base part.
void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(CombatPathView* path)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered;
    if (path->state - 1 <= 3) {
        CombatPath_Fail(path);
    }
    CombatPathRequestCovered_dtor(path->member);
    CombatSharedPathT_CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408b37e0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone[];  // the vtable of this CombatPathT instance (src: RTTI .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@)

// src: RTTI (CombatPathT<...>, decorated .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@), seen as its vtable, its request state at +0x14 and the member
// destroyed at +0x98.
struct CombatPathView {
    void** vtable;      // 00
    char unk08[0xc];    // 08
    uint32_t state;     // 14
    char unk18[0x80];
    char member[8];     // 98
};

void CombatPath_Fail(CombatPathView* path);  // cancels the pending request
void CombatPathRequestCovered_dtor(void* member);                   // the member's destructor
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathView* path);     // the base part's destructor

// src: RTTI (this CombatPathT instance's destructor, written out as a free function). Sets the vtable, cancels the
// request while one is pending (states 1 to 4), destroys the member and then the base part.
void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(CombatPathView* path)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone;
    if (path->state - 1 <= 3) {
        CombatPath_Fail(path);
    }
    CombatPathRequestCovered_dtor(path->member);
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b3820  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern "C" void* CombatPathT_vftable_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone;
extern "C" void CombatPath_Fail();
extern "C" void CombatPathRequestCovered_dtor(void* self);
extern "C" void CombatCoveredPath_dtor(void* self);

struct CombatPathT {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(CombatPathT* self)
{
    self->vtable = &CombatPathT_vftable_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone;
    uint32_t state = self->unk14 - 1;
    if (state <= 3) {
        CombatPath_Fail();
    }
    CombatPathRequestCovered_dtor(reinterpret_cast<uint8_t*>(self) + 0x78);
    CombatCoveredPath_dtor(self);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b3860  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern void* CombatPathT_vftable_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone[];  // the vtable of this CombatPathT instance (src: RTTI .?AV?$CombatPathT@VCombatPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@)

// src: RTTI (CombatPathT<...>, decorated .?AV?$CombatPathT@VCombatPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@), seen as its vtable, its request state at +0x14 and the member
// destroyed at +0x40.
struct CombatPathView {
    void** vtable;      // 00
    char unk08[0xc];    // 08
    uint32_t state;     // 14
    char unk18[0x28];
    char member[8];     // 40
};

void CombatPath_Fail(CombatPathView* path);  // cancels the pending request
void CombatPathRequestCovered_dtor(void* member);                   // the member's destructor
void CombatPath_dtor(CombatPathView* path);     // the base part's destructor

// src: RTTI (this CombatPathT instance's destructor, written out as a free function). Sets the vtable, cancels the
// request while one is pending (states 1 to 4), destroys the member and then the base part.
void CombatPathT_dtor_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(CombatPathView* path)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone;
    if (path->state - 1 <= 3) {
        CombatPath_Fail(path);
    }
    CombatPathRequestCovered_dtor(path->member);
    CombatPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b3940
namespace ns_CombatCoveredPathDebugData_dtor {
struct CombatCoveredPathDebugData;
struct BSPathingSolution;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Member18_Object
{
	char data[0x18];
};

struct CombatCoveredPathDebugData
{
	char pad00[0x10];
	BSPathingSolution* spPath;
	Member18_Object CoverSearchDataArray;
	BSFixedString Name;
};

struct BSPathingSolution
{
	volatile long u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSTArray_dtor_CombatCoverSearchDebugData(void*);
void BSPathingSolution_dtor(BSPathingSolution*);
void MemoryManager_UpdateInitState(void*, void*);
void CombatObjectBase_dtor(CombatCoveredPathDebugData*);

void CombatCoveredPathDebugData_dtor(CombatCoveredPathDebugData* apThis)
{
	apThis->Name.~BSFixedString();
	BSTArray_dtor_CombatCoverSearchDebugData(&apThis->CoverSearchDataArray);
	BSPathingSolution* p102 = apThis->spPath;
	if (p102)
	{
	if (!_InterlockedDecrement(&p102->u0))
	{
	BSPathingSolution_dtor(p102);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p102, false);
	}
	}
	CombatObjectBase_dtor(apThis);
}
}   // namespace ns_CombatCoveredPathDebugData_dtor

// @f4 0x1408b39d0
namespace ns_CombatPathRequestCovered_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
protected:
    static void UpdateInitState(char*, unsigned int*) throw();
    friend struct SolutionPtr;
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

struct BSPathingSolution {
    long uiRefCount;
    ~BSPathingSolution() throw();
};

struct SolutionPtr {
    BSPathingSolution* p;
    ~SolutionPtr() throw()
    {
        BSPathingSolution* obj = p;
        if (obj && AtomicDecrement(&obj->uiRefCount) == 0) {
            obj->~BSPathingSolution();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(obj, false);
        }
    }
};

class CombatCoverSearch {
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};
struct CoverSearchPtr {
    CombatCoverSearch* p;
    ~CoverSearchPtr() throw()
    {
        CombatCoverSearch* obj = p;
        if (obj && AtomicDecrement(&obj->m_uiRefCount) == 0)
            obj->DeleteThis();
    }
};

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest() throw();
    long refCount;
};
struct PathingPtr {
    CombatPathingRequest* p;
    ~PathingPtr() throw()
    {
        CombatPathingRequest* obj = p;
        if (obj && AtomicDecrement(&obj->refCount) == 0)
            delete obj;
    }
};

struct CombatPathRequestBase {
    PathingPtr request;
};

class CombatPathRequestCovered : public CombatPathRequestBase {
public:
    ~CombatPathRequestCovered() throw();

    CoverSearchPtr spCoverSearch;
    SolutionPtr spPath;
};

// src: PC_PDB_2019 0x1408b39d0
CombatPathRequestCovered::~CombatPathRequestCovered() throw()
{
}
}   // namespace ns_CombatPathRequestCovered_dtor

// @f4 0x1408b3ab0
#pragma push_macro("LocalCombatPathingRequest")
#pragma push_macro("LocalContainer")
#pragma push_macro("LocalMemoryManager")
namespace ns_CombatPathingRequestCovered_dtor {
// addr: 0x1408b3ab0
// src: Fallout CombatPathingRequestCovered destructor (PC_PDB_2019 0x1408b3ab0)

#define LocalMemoryManager MemoryManager
#define LocalContainer Container
#define LocalCombatPathingRequest CombatPathingRequest

template <class T> struct BSTSmartPointer;

class LocalMemoryManager
{
    template <class T> friend struct BSTSmartPointer;
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void Deallocate(void* apMem, bool abAligned);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

struct LocalContainer
{
    long uiRefCount;
    ~LocalContainer();
};

struct CombatCoverSearch
{
    virtual void Unk00();
    virtual void DeleteThis();
    long uiRefCount;
};

template <class T>
struct BSTSmartPointer
{
    T* pPtr;
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->uiRefCount);
            if (newCount == 0)
            {
                p->~T();
                if (MemoryManager_Instance_uiinitFence != 2)
                    LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(p, false);
            }
        }
    }
};

template <class T>
struct NiPointer
{
    T* pObject;
    ~NiPointer()
    {
        T* p = pObject;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->uiRefCount);
            if (newCount == 0)
                p->DeleteThis();
        }
    }
};

struct __declspec(novtable) LocalCombatPathingRequest
{
    char pad008[0x160];
    virtual ~LocalCombatPathingRequest();
};

struct CombatPathingRequestCovered : LocalCombatPathingRequest
{
    NiPointer<CombatCoverSearch> spCoverSearch;
    BSTSmartPointer<LocalContainer> spSolution;

    void CombatPathingRequestCovered_dtor();
};

void CombatPathingRequestCovered::CombatPathingRequestCovered_dtor()
{
    spSolution.~BSTSmartPointer<LocalContainer>();
    spCoverSearch.~NiPointer<CombatCoverSearch>();
    LocalCombatPathingRequest::~LocalCombatPathingRequest();
}
}   // namespace ns_CombatPathingRequestCovered_dtor
#pragma pop_macro("LocalCombatPathingRequest")
#pragma pop_macro("LocalContainer")
#pragma pop_macro("LocalMemoryManager")

// @f4 0x1408b3ba0
namespace ns_CombatSuppressiveFireRequest_dtor {
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t CombatSuppressiveFireRequest_dtor(uint64_t self)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    if (!(value91 == 0)) {
        const uint32_t atomicValue181 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value91 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue181 != 0)) {
            const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value91);
            reinterpret_cast<NiRefObject*>(value91)->DeleteThis();
        }
    }
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value301 == 0)) {
        BSTArrayHeapAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    }
    BSTArrayBase_dtor(self + 0x10);
    return BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatSuppressiveFireRequest_dtor

// @f4 0x1408b3bf0
namespace ns_CombatMathUtilities_ShapeCollection_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct ShapeCollection : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void CombatMathUtilities_ShapeCollection_dtor(ShapeCollection* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_dtor

// @f4 0x1408b3c30  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatCoverLocation_operator_assign_CombatCoveredPath {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatCoverLocation_operator_assign_CombatCoveredPath(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatCoverLocation_operator_assign_CombatCoveredPath

// @f4 0x1408b3c70  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatCoverSearch_operator_assign_CombatCoveredPath(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1408b3cb0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatCoverSearch_operator_assign_CombatCoveredPath_2 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatCoverSearch_operator_assign_CombatCoveredPath_2(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatCoverSearch_operator_assign_CombatCoveredPath_2

// @f4 0x1408b3cf0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatCoverSearchDebugData_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatCoverSearchDebugData_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatCoverSearchDebugData_operator_assign

// @f4 0x1408b3d30  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatCoverSearchResult_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatCoverSearchResult_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatCoverSearchResult_operator_assign

// @f4 0x1408b3d70  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatPathingSearchArea_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatPathingSearchArea_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatPathingSearchArea_operator_assign

// @f4 0x1408b3db0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatSuppressiveFireBehavior_operator_assign_CombatCoveredPath(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1408b3df0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatSuppressiveFireBehavior_operator_assign_CombatCoveredPath_2 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatSuppressiveFireBehavior_operator_assign_CombatCoveredPath_2(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatSuppressiveFireBehavior_operator_assign_CombatCoveredPath_2

// @f4 0x1408b3fe0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathRequestCovered {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathRequestCovered(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathRequestCovered

// @f4 0x1408b4030
namespace ns_AutoRegisterCombatObject_CombatCoveredPathDebugData_scalar_deleting_dtor {

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<CombatObjectBase>* AutoRegisterCombatObject_CombatCoveredPathDebugData_scalar_deleting_dtor(IBSTCreator<CombatObjectBase>* creator, unsigned int flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCoveredPathDebugData_scalar_deleting_dtor

// @f4 0x1408b4080
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestCovered {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestCovered(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathRequestCovered

// @f4 0x1408b40d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoveredPathDebugData {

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
//   AutoRegisterCreator<CombatCoveredPathDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatCoveredPathDebugData_BSTCreateFactoryManager_unsignedint_CombatObjectBase_512_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCoveredPathDebugData

// @f4 0x1408b4120
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestCovered {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestCovered(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestCovered

// @f4 0x1408b4170
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathRequestCovered {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathRequestCovered(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathRequestCovered

// @f4 0x1408b41c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoveredPathDebugData {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_CombatCoveredPathDebugData(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCoveredPathDebugData

// @f4 0x1408b4210
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestCovered {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestCovered(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestCovered

// @f4 0x1408b4260
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestCovered {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestCovered(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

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
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestCovered

// @f4 0x1408b42b0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestCovered {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestCovered(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestCovered

// @f4 0x1408b4300
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_320 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_320(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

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
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_320

// @f4 0x1408b4350
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestCovered {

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
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathRequestCovered

// @f4 0x1408b43a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoveredPathDebugData {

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
//   BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatCoveredPathDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatCoveredPathDebugData

// @f4 0x1408b43f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestCovered {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestCovered(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestCovered

// @f4 0x1408b4440
namespace ns_BSTTuple_scalar_deleting_dtor_CombatCoverSearchDebugData {
// src: reasoned name. A heap object holding one counted reference at +8.
struct CountedRefHolderAt8 {
    void* unk00;               // 00
    CountedRefObject* object;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolderAt8* BSTTuple_scalar_deleting_dtor_CombatCoverSearchDebugData(CountedRefHolderAt8* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_CombatCoverSearchDebugData

// @f4 0x1408b44b0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void CombatNavmeshSearch_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b4530
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingSearchPolicyCovered {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void CombatNavmeshSearch_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingSearchPolicyCovered(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingSearchPolicyCovered

// @f4 0x1408b45b0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void CombatNavmeshSearch_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408b4630
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408b4690
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408b46f0
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyCovered {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void CombatNavmeshSearch_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyCovered(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyCovered

// @f4 0x1408b4770
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyStandard {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyStandard(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyStandard

// @f4 0x1408b47d0
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered {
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

struct CombatRayCastPath;
struct PathBuilder;

void CombatRayCastPath_dtor(CombatRayCastPath* policy) throw();
void CombatPathBuilder_dtor(PathBuilder* builder) throw();

// Goal policy state torn down by its own routine.
struct CombatRayCastPath
{
    ~CombatRayCastPath() { CombatRayCastPath_dtor(this); }

    uint8_t data[0x10];
};

// Path builder with a covered-goal policy at 0x80; the base builder's teardown runs out of line.
struct PathBuilder
{
    uint8_t baseData[0x80];
    CombatRayCastPath goalPolicy;  // 0x80

    PathBuilder* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered(uint32_t flags);
};

// Deleting destructor: tears down the goal policy and the base builder, then frees it when asked to.
PathBuilder* PathBuilder::CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered(uint32_t flags)
{
    goalPolicy.~CombatRayCastPath();
    CombatPathBuilder_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyCovered

// @f4 0x1408b4840
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyStandard {
extern "C" void CombatRayCastPath_dtor(void* self);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void CombatPathBuilder_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[0x150];
};

extern "C" Cls* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyStandard(Cls* self, uint32_t flags)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1D0;
    int edi = 1;
    do {
        rbx -= 0x88;
        CombatRayCastPath_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x80);
    CombatPathBuilder_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyStandard

// @f4 0x1408b48f0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* path);
void CombatPathRequestCovered_dtor(void* request);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestCovered_dtor(path->request);
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408b4970
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* path);
void CombatPathRequestCovered_dtor(void* request);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestCovered_dtor(path->request);
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408b49f0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestCovered {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestCovered_DestinationNone* path);
void CombatPathRequestCovered_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestCovered_DestinationNone* CombatPathT_CoveredPath_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestCovered_dtor(path->request);
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408b4a70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestCovered_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestCovered@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone[];
void CombatPath_Fail(CombatPathT_Path_RequestCovered_DestinationNone* path);
void CombatPathRequestCovered_dtor(void* request);
void CombatPath_dtor(CombatPathT_Path_RequestCovered_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestCovered_DestinationNone* CombatPathT_Path_RequestCovered_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestCovered_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestCovered_dtor(path->request);
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b4af0
namespace ns_CombatCoveredPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatCoveredPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatCoveredPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatCoveredPath_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatCoveredPath_scalar_deleting_dtor

// @f4 0x1408b4b50
namespace ns_CombatCoveredPathDebugData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatCoveredPathDebugData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatCoveredPathDebugData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatCoveredPathDebugData_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatCoveredPathDebugData_scalar_deleting_dtor

// @f4 0x1408b4bb0
namespace ns_CombatPathBuilderCovered_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathBuilder_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathBuilderCovered_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPathBuilder_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathBuilderCovered_scalar_deleting_dtor

// @f4 0x1408b4c10
namespace ns_CombatPathingRequestCovered_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathingRequestCovered_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequestCovered_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPathingRequestCovered_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathingRequestCovered_scalar_deleting_dtor

// @f4 0x1408b4c70
namespace ns_CombatPathingSearchArea_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void CombatObjectBase_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct SmallArrayHeapAllocatorCore
{
    uint32_t m_flags;
    uint32_t m_capacity;
    union
    {
        void* m_data;
        uint8_t m_inline[0x140];
    };

    void* QBuffer()
    {
        return (m_flags & 0x80000000u) ? m_inline : m_data;
    }
};

struct ShapeCollection
{
    SmallArrayHeapAllocatorCore m_allocator;
    uint32_t m_count;

    void Destroy()
    {
        if (m_allocator.QBuffer())
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&m_allocator);
            m_count = 0;
        }
        BSTArrayBase_dtor(&m_count);
    }
};

struct CombatObject
{
    void* m_vfptr;
    uint32_t m_refCount;
};

class CombatPathingSearchArea : public CombatObject, public ShapeCollection
{
public:
    void* CombatPathingSearchArea_scalar_deleting_dtor(unsigned int flags);
};

void* CombatPathingSearchArea::CombatPathingSearchArea_scalar_deleting_dtor(unsigned int flags)
{
    Destroy();
    CombatObjectBase_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_CombatPathingSearchArea_scalar_deleting_dtor

// @f4 0x1408b4e00  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_Add {
// A BSTArray seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

// src: reasoned name. One 0x28-byte item of the array.
struct CombatNavmeshSearchNode {
    char unk[0x28];
};

void BSTArray_ConstructItems_CombatNavmeshSearchNode_BSScrapArrayAllocator(ScrapArrayParts* array, uint32_t index, uint32_t count, const CombatNavmeshSearchNode& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x28-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_Add(ScrapArrayParts* array, const CombatNavmeshSearchNode& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x28);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems_CombatNavmeshSearchNode_BSScrapArrayAllocator(array, index, 1, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_Add

// @f4 0x1408b4e70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_GenericShape_320 {
namespace CombatMathUtilities
{
	class GenericShape;
}

// Small-buffer allocator: a capacity word (bit 31 set while the block is on the heap),
// then either the heap pointer or N bytes of inline storage.  src: PC_PDB_2019 0x1408b4e70
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity;
	union {
		void* heap;
		char local[N];
	} data;
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b4e70
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	uint32_t Add(const T& aValue);
};

typedef BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > GenericShapeArray;

void BSTArray_ConstructItems_CombatMathUtilities_GenericShape(GenericShapeArray* array, uint32_t aiStartIndex, uint32_t aiCount,
	const CombatMathUtilities::GenericShape& aP0);

// Appends one element and returns its index, or 0xFFFFFFFF when the array cannot grow.
// src: PC_PDB_2019 0x1408b4e70
template <>
uint32_t GenericShapeArray::Add(const CombatMathUtilities::GenericShape& aValue)
{
	uint32_t cap = capacity;
	cap &= ~0x80000000u;

	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > functor(this);

	const uint32_t index = AddUninitialized(functor, cap, 0xA0);
	if (index != static_cast<uint32_t>(-1)) {
		BSTArray_ConstructItems_CombatMathUtilities_GenericShape(this, index, 1, aValue);
	}
	return index;
}
}   // namespace ns_BSTArray_Add_GenericShape_320

// @f4 0x1408b4ef0  game/ai/combat/CombatCoverUtilities.h:394
namespace ns_CombatCoverSearch_AddCoverKey {
struct HashMap {
    uint8_t pad[0x20];
    void* buckets;
};

struct CombatCoverSearch {
    uint8_t pad[0xd8];
    HashMap map;
    bool AddCoverKey(uint32_t key);
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* m, void* buckets, uint32_t hash, uint32_t* a, uint32_t* b, uint8_t* c);
void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(HashMap* m);

bool CombatCoverSearch::AddCoverKey(uint32_t auiCoverKey)
{
    uint32_t hash;
    uint8_t found;
    HashMap* m = &map;
    BSCRC32_GenerateCRC_2(&hash, auiCoverKey, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(m, m->buckets, h, &auiCoverKey, &auiCoverKey, &found);
    while (!ok) {
        BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(m);
        ok = BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(m, m->buckets, h, &auiCoverKey, &auiCoverKey, &found);
    }
    return ok;
}
}   // namespace ns_CombatCoverSearch_AddCoverKey

// @f4 0x1408b6290  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
// src: PC_PDB_2019 0x1408b6290 (function name, parameter and local names)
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


// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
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

// src: PC_PDB_2019 0x1408b6290
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b6390  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingSearchPolicyCovered {
// src: PC_PDB_2019 0x1408b6390 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (QNavmeshID in slot 1)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
};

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

struct BSFastNavmeshEdgeHandle;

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

template <class NodeT, class EdgeT>
class AStarNode;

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


// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
};


// src: PDB 1.10.155 (members)
class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicy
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

// src: PC_PDB_2019 0x1408b6390
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingSearchPolicyCovered

// @f4 0x1408b6490  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
// src: PC_PDB_2019 0x1408b6490 (function name, parameter and local names)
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

struct BSFastNavmeshEdgeHandle;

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

template <class NodeT, class EdgeT>
class AStarNode;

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


// src: PDB 1.10.155 (member, GetHeuristic)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    NiPointer<CombatCoverSearch> spCoverSearch;  // 08
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover
{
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

// src: PC_PDB_2019 0x1408b6490
template <>
CombatAStarNode*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::
    AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    const unsigned __int64 uiKey = node;
    return CombatAStarSearch::AddStartNode(uiKey, node, afCost, GetHeuristic(node));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408b6830  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
// src: reasoned name. A 0x20-byte item of the array.
struct ScrapItem20 {
    char bytes[0x20];
};

// src: reasoned name. A scrap-heap array of 0x20-byte items (block at +8, count at +0x18).
struct ScrapItem20Array {
    void* heap;           // 00
    ScrapItem20* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

// src: reasoned name. Something that takes items one at a time (vtable slot 3), with a weight.
class ScrapItem20Taker {
public:
    virtual void Unk00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void Take(const ScrapItem20* item, float weight);  // 03 (reasoned name)
};

// src: reasoned name (one instance of a template). Hands every item of the array to the taker with weight 0.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(ScrapItem20Taker* taker, const ScrapItem20Array* arStartNodeArray)
{
    const ScrapItem20* it = arStartNodeArray->size == 0 ? 0 : arStartNodeArray->data;
    const ScrapItem20* end = arStartNodeArray->size == 0 ? 0 : arStartNodeArray->data + arStartNodeArray->size;
    for (; it != end; ++it) {
        taker->Take(it, 0.0f);
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b6890  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingSearchPolicyCovered {
// src: reasoned name. A 0x20-byte item of the array.
struct ScrapItem20 {
    char bytes[0x20];
};

// src: reasoned name. A scrap-heap array of 0x20-byte items (block at +8, count at +0x18).
struct ScrapItem20Array {
    void* heap;           // 00
    ScrapItem20* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

// src: reasoned name. Something that takes items one at a time (vtable slot 3), with a weight.
class ScrapItem20Taker {
public:
    virtual void Unk00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void Take(const ScrapItem20* item, float weight);  // 03 (reasoned name)
};

// src: reasoned name (one instance of a template). Hands every item of the array to the taker with weight 0.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingSearchPolicyCovered(ScrapItem20Taker* taker, const ScrapItem20Array* arStartNodeArray)
{
    const ScrapItem20* it = arStartNodeArray->size == 0 ? 0 : arStartNodeArray->data;
    const ScrapItem20* end = arStartNodeArray->size == 0 ? 0 : arStartNodeArray->data + arStartNodeArray->size;
    for (; it != end; ++it) {
        taker->Take(it, 0.0f);
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingSearchPolicyCovered

// @f4 0x1408b68f0  game/ai/combat/CombatPathBuilder.inl:229
struct CombatEntry
{
    uint64_t data[4];
};

struct CombatEntries
{
    void* allocator;
    CombatEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    CombatEntry* Iterator(uint32_t index) const
    {
        CombatEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

class CombatEntryVisitor
{
public:
    virtual void Reset();
    virtual void Begin();
    virtual void End();
    virtual void Visit(CombatEntry& entry, float elapsed);

    void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(const CombatEntries& entries);
};

void CombatEntryVisitor::CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(const CombatEntries& entries)
{
    CombatEntry* current = entries.Iterator(0);
    CombatEntry* end = entries.Iterator(entries.count);
    while (current != end)
    {
        Visit(*current, 0.0f);
        ++current;
    }
}

// @f4 0x1408b6950  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
// src: reasoned name. A 0x20-byte item of the array.
struct ScrapItem20 {
    char bytes[0x20];
};

// src: reasoned name. A scrap-heap array of 0x20-byte items (block at +8, count at +0x18).
struct ScrapItem20Array {
    void* heap;           // 00
    ScrapItem20* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

// src: reasoned name. Something that takes items one at a time (vtable slot 3), with a weight.
class ScrapItem20Taker {
public:
    virtual void Unk00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void Take(const ScrapItem20* item, float weight);  // 03 (reasoned name)
};

// src: reasoned name (one instance of a template). Hands every item of the array to the taker with weight 0.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(ScrapItem20Taker* taker, const ScrapItem20Array* arStartNodeArray)
{
    const ScrapItem20* it = arStartNodeArray->size == 0 ? 0 : arStartNodeArray->data;
    const ScrapItem20* end = arStartNodeArray->size == 0 ? 0 : arStartNodeArray->data + arStartNodeArray->size;
    for (; it != end; ++it) {
        taker->Take(it, 0.0f);
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408b69b0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
struct Entry
{
    uint64_t recordData[4];
};

struct EntryArray
{
    void* allocator;
    Entry* entries;
    uint64_t storageState;
    uint32_t count;

    const Entry* GetIterator(uint32_t index, uint32_t entryCount) const
    {
        const Entry* iterator = 0;
        if (entryCount)
            iterator = entries + index;
        return iterator;
    }
};

struct EntryProcessor
{
    virtual ~EntryProcessor();
    virtual void BeginProcessing();
    virtual void EndProcessing();
    virtual void Process(const Entry& entry, float weight);

    void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(const EntryArray& source);
};

void EntryProcessor::CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(const EntryArray& arStartNodeArray)
{
    uint32_t count = arStartNodeArray.count;
    const Entry* current = arStartNodeArray.GetIterator(0, count);
    const Entry* end = arStartNodeArray.GetIterator(count, count);
    for (; current != end; ++current)
        Process(*current, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408b6a10  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_AddUninitialized {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_AddUninitialized(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1408b6a50  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_AddUninitialized {
// A BSTArray of 0x28-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray28 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x28-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_AddUninitialized(ScrapArray28* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x28);
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1408b6a90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_GenericShape {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0xa0-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CombatMathUtilities(SmallArray140* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x140>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0xa0);
}
}   // namespace ns_BSTArray_AddUninitialized_GenericShape

// @f4 0x1408b6ad0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 320); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_Allocate

// @f4 0x1408b6ae0  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_320_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_320_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x140);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_320_Allocate

// @f4 0x1408b6da0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestCovered_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestCovered_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408b6db0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestCovered_Build(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestCovered(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestCovered_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408b6dc0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestCovered_Build(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestCovered_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b6dd0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestCovered_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestCovered_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b6de0  game/ai/combat/CombatTunnelPath.inl:85
namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatPathingSearchPolicyStandard {
struct HandleValueOwner {
    uint8_t unk00[0x18];
    float value;   // 18
};

// src: reasoned layout from this function: the fourth argument (a 16-bit index at +8, 0xFFFF for none)
struct BSFastNavmeshEdgeHandle {
    uint8_t unk00[8];
    uint16_t usTriangle;   // 08
};

float CombatPathingSearchPolicyStandard_CalculateCost(HandleValueOwner* owner, void* a, void* b, BSFastNavmeshEdgeHandle* key);   // the value for a real index

// src: the function's name is not known. Returns the owner's +0x18 value for the 0xFFFF index, else CombatPathingSearchPolicyStandard_CalculateCost.
float CombatPathingSearchPolicyTunnel_CalculateCost_CombatPathingSearchPolicyStandard(HandleValueOwner* owner, void* arStartLocation, void* arEndLocation, BSFastNavmeshEdgeHandle* arConnection)
{
    if (arConnection->usTriangle == 0xFFFF) {
        return owner->value;
    }
    return CombatPathingSearchPolicyStandard_CalculateCost(owner, arStartLocation, arEndLocation, arConnection);
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatPathingSearchPolicyStandard

// @f4 0x1408b6e00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CombatCoverSearchDebugData {


// src: PC_PDB_2019 0x1408b6e00 (element type)
class CombatCoverSearchDebugData : public NiRefObject {
};

// Two values kept together.  src: PC_PDB_2019 0x1408b6e00 (element type)
template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1408b6e00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x1408b6e00
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
	if (this->data) {
		const uint32_t count = this->size;
		T* item = static_cast<T*>(this->data);
		for (uint32_t i = 0; i < count; ++i, ++item) {
			item->~T();
		}
		if (abFreeMemory) {
			this->Deallocate();
		}
		this->size = 0;
	}
}

template void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace ns_BSTArray_Clear_CombatCoverSearchDebugData

// @f4 0x1408b6e80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_Clear {
struct BSTTupleFloatCombatController;  // BSTTuple<float,CombatController*>

// BSTArray<BSTTuple<float,CombatController*>, BSTArrayHeapAllocator>
struct BSTTupleFloatCombatControllerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatCombatControllerArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_Clear

// @f4 0x1408b6eb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Clear

// @f4 0x1408b6ee0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_Clear {
struct CombatCoverEdge;  // CombatCoverEdge

// BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>
struct CombatCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverEdgeArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_Clear

// @f4 0x1408b6f10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_Clear {
struct CombatCoverEdgeLocation;  // CombatCoverEdgeLocation

// BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>
struct CombatCoverEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverEdgeLocationArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatCoverEdgeLocation_BSTArrayHeapAllocator_Clear

// @f4 0x1408b6f40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_Clear {
struct CombatCoverEdgeSegment;  // CombatCoverEdgeSegment

// BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>
struct CombatCoverEdgeSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverEdgeSegmentArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_Clear

// @f4 0x1408b6f70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_Clear

// @f4 0x1408b6fa0  bscore/BSTArray.inl:1188
// BSTArray_Clear_GenericShape: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
};

struct SmallArray {
    void BSTArray_Clear_GenericShape(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 148
};

void SmallArray::BSTArray_Clear_GenericShape(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}

// @f4 0x1408b6fe0  bspathfinding/BSPathingSolution.h:477
void BSPathingNode_dtor(uint64_t);

void BSPathingSolution_ClearCurrentPathingNodes(int64_t self)

{

  int64_t value1;

  uint64_t value2;

  value1 = *(int64_t *)&((fields::BSPathingSolution *)self)->CurrentPathingNodes_pBuffer;

  if (value1 != 0) {

    if (((fields::BSPathingSolution *)self)->CurrentPathingNodes_iSize != 0) {

      value2 = (uint64_t)((fields::BSPathingSolution *)self)->CurrentPathingNodes_iSize;

      do {

        BSPathingNode_dtor((uint64_t)(value1));

        value1 = value1 + 0x48;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    ((fields::BSPathingSolution *)self)->CurrentPathingNodes_iSize = 0;

  }

  return;

}

// @f4 0x1408b7040  game/ai/combat/CombatCoverUtilities.h:397
struct ArrayState
{
    void* elements;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void KeepStorageAndClear()
    {
        if (elements)
            count = 0;
    }
};

struct CacheEntry
{
    void* value;
    CacheEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(CacheEntry* entry, void* value);
void BSTScatterTableKernel_NoOpFunctor_uint64_BSTSetKeyValuePolicy(CacheEntry* entry, void* value);

template <void (*ReleaseEntry)(CacheEntry*, void*)>
struct CacheTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    CacheEntry* chainEnd;
    void* allocationPolicy;
    CacheEntry* entries;

    void KeepStorageAndClear()
    {
        CacheEntry* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    ReleaseEntry(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
        {
            capacity = 0;
        }


    }
};

struct CacheState
{
    uint8_t ownerState[0x88];
    ArrayState pending;
    ArrayState active;
    ArrayState completed;
    void* cacheOwner;
    CacheTable<BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy> primary;
    void* secondaryOwner;
    CacheTable<BSTScatterTableKernel_NoOpFunctor_uint64_BSTSetKeyValuePolicy> secondary;

    void CombatCoverSearch_ClearSearchData();
};

void CacheState::CombatCoverSearch_ClearSearchData()
{
    pending.KeepStorageAndClear();
    active.KeepStorageAndClear();
    completed.KeepStorageAndClear();
    primary.KeepStorageAndClear();
    primary.freeCount = primary.capacity;
    primary.freeSearchIndex = primary.capacity;
    secondary.KeepStorageAndClear();
    secondary.freeCount = secondary.capacity;
    secondary.freeSearchIndex = secondary.capacity;
}

// @f4 0x1408b7150  game/ai/combat/CombatPathingRequest.h:74
namespace ns_CombatPathingSearchArea_Clone {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(void*, void*) throw();
void BSTArrayBase_ctor(void*) throw();
void BSTArray_CopyTo_CombatMathUtilities(void*, void*) throw();

static inline void* AllocHeap(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

class NiRefObject {
public:
    virtual ~NiRefObject() throw() {}
    long m_uiRefCount;

    NiRefObject() throw() : m_uiRefCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
};

struct CombatObjectData {
    uint32_t m_unk00;
    uint8_t m_pad04[0x144];
    uint8_t m_unk148[8];

    CombatObjectData() throw() : m_unk00(0x80000000) {
        BSTArrayBase_ctor(m_unk148);
    }
};

class CombatObject : public NiRefObject {
public:
    CombatObjectData m_data;
};

class CombatPathingSearchArea : public CombatObject {
public:
    static void* operator new(size_t size) throw() {
        return AllocHeap(size);
    }
    static void operator delete(void*) throw() {}
public:
    CombatPathingSearchArea* Clone() const;
};

CombatPathingSearchArea*CombatPathingSearchArea::Clone() const {
    CombatPathingSearchArea* area = new CombatPathingSearchArea();
    BSTArray_CopyTo_CombatMathUtilities((uint8_t*)this + 0x10, area ? &area->m_data : nullptr);
    return area;
}
}   // namespace ns_CombatPathingSearchArea_Clone

// @f4 0x1408b7210  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CombatPathingRequestCovered_CloneRequest {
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
    virtual void GetType();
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
struct CombatCoveredPathParameters
{
    CombatCoveredPathParameters() : a(0), b(0) {}
    void* a;
    void* b;
};

class CombatCoverSearch;
class BSPathingSolution;
class CombatPathingRequestCovered : public CombatPathingRequest
{
public:
    CombatPathingRequestCovered() : spCoverSearch(0), spPath(0), Parameters(), uiPathNode(0xffffffff) {}
    virtual ~CombatPathingRequestCovered();

    static void* operator new(size_t size) { return Allocate(size); }

    CombatCoverSearch* spCoverSearch;            // 0x168
    BSPathingSolution* spPath;                   // 0x170
    CombatCoveredPathParameters Parameters; // 0x178
    uint32_t uiPathNode;            // 0x188
    char pad18c[4];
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


// src: PC_PDB_2019 0x1408b7210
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

template CombatPathingRequestCovered* CombatPathRequest<CombatPathingRequestCovered>::CloneRequest();
}   // namespace ns_CombatPathRequest_CombatPathingRequestCovered_CloneRequest

// @f4 0x1408b7300  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestCovered_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestCovered_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408b7310  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestCovered_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestCovered_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408b7320  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestCovered_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestCovered_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b7330  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestCovered_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestCovered_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b7340  bscore/BSTArray.inl:1313
// src: reasoned name. One 0x10-byte item: its constructor clears the word at +0x8.
struct ClearedItem10 {
    ClearedItem10() : cleared(0) {}

    char unk00[0x8];
    void* cleared;  // 8
};

// src: reasoned name. The array's block of items.
struct ClearedItemArray10 {
    ClearedItem10* items;  // 00
};

// src: reasoned name (one instance of a construct-range template). Constructs count items in place from the index.
void BSTArray_ConstructDefaultItems_NiPointer_CombatCoverSearchDebugData(ClearedItemArray10* array, uint32_t index, uint32_t count)
{
    ClearedItem10* item = &array->items[index];
    if (count) {
        uint64_t left = count;
        do {
            new (item) ClearedItem10;
            ++item;
        } while (--left);
    }
}

// @f4 0x1408b7370  bscore/BSTArray.inl:1313
void BSTArray_ConstructDefaultItems_CombatNavmeshSearchNode(uint8_t *self,uint32_t aiStartIndex,uint32_t aiCount)
{
    struct { uint64_t v; } w_v1;
    int64_t v2;

    v2 = *(int64_t *)self + (uint64_t)aiStartIndex * 0x28;
    if (aiCount != 0) {
        w_v1.v = (uint64_t)aiCount;
        do {
            if (v2 != 0) {
                *(uint64_t *)(v2 + 0x20) = 0;
            }
            v2 = v2 + 0x28;
            w_v1.v = w_v1.v - 1;
        } while (w_v1.v != 0);
    }
    return;
}

// @f4 0x1408b73a0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_CombatMathUtilities {
struct BSTArray_ConstructDefaultItems_CombatMathUtilities_Struct {
    uint32_t flags;
    uint32_t pad04;
    uint8_t* data;
};

extern "C" void BSTArray_ConstructDefaultItems_CombatMathUtilities(BSTArray_ConstructDefaultItems_CombatMathUtilities_Struct* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = self->data;
    }
    uint8_t* elem = base + static_cast<uint64_t>(aiStartIndex) * 0xA0;
    if (aiCount != 0) {
        uint64_t n = aiCount;
        do {
            if (elem != nullptr) {
                elem[2] = 0xFF;
            }
            elem += 0xA0;
        } while (--n);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatMathUtilities

// @f4 0x1408b73e0  game/ai/combat/CombatMathUtilities.h:348
namespace ns_CombatMathUtilities_ShapeCollection_CopyTo {
void BSTArray_CopyTo_CombatMathUtilities();

void CombatMathUtilities_ShapeCollection_CopyTo(void)
{
    BSTArray_CopyTo_CombatMathUtilities();
    return;
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_CopyTo

// @f4 0x1408b73f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathRequestCovered {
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
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime, fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatPathingRequest;
class CombatCoverSearch;
class CombatPathRequestCovered {
    CombatPathingRequest* spRequest;
    CombatCoverSearch* spCoverSearch;
    BSPathingSolution* spPath;
    struct CombatCoveredPathParameters {
        unsigned __int64 values[2];
    } Parameters;
public:
    CombatPathRequestCovered() : spRequest(nullptr), spCoverSearch(nullptr), spPath(nullptr), Parameters() {}
};
typedef CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone> CoveredPath;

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

template <>
// src: PC_PDB_2019 0x1408b73f0
CombatObjectBase* BSTDerivedCreator<CoveredPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CoveredPath), 0, false);
    return new (storage) CoveredPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathRequestCovered

// @f4 0x1408b7580  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatPathingRequestCovered_BSPathingRequest_Create {
extern uint8_t CombatPathingRequestCovered_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatPathingRequest_ctor(uint64_t);

uint64_t * BSTDerivedCreator_CombatPathingRequestCovered_BSPathingRequest_Create(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(400),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatPathingRequest_ctor((uint64_t)(destination1));
    *destination1 = (uint64_t)CombatPathingRequestCovered_vftable;
    destination1[0x2d] = 0;
    destination1[0x2e] = 0;
    destination1[0x2f] = 0;
    destination1[0x30] = 0;
    *(uint32_t *)(destination1 + 0x31) = 0xffffffff;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_CombatPathingRequestCovered_BSPathingRequest_Create

// @f4 0x1408b7610  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCovered {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyCovered;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCovered
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCovered* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCovered* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCovered(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCovered* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1f8, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x200, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyCovered;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCovered

// @f4 0x1408b7720  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyStandard {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyStandard;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyStandard
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyStandard* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyStandard* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyStandard(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyStandard* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x210, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x218, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyStandard;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyStandard

// @f4 0x1408b8b10  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestCovered_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestCovered_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408b8b20  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestCovered_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestCovered_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408b8b30  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestCovered_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestCovered_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b8b40  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestCovered_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestCovered_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b8b50  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_Deallocate {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_Deallocate

// @f4 0x1408b8b60  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_320_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_320_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_320_Deallocate

// @f4 0x1408b8b70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathRequestCovered {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathRequestCovered(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathRequestCovered(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathRequestCovered

// @f4 0x1408b8b90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_CombatCoveredPathDebugData_CombatObjectBase_Destroy {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatCoveredPathDebugData_CombatObjectBase_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatCoveredPathDebugData_CombatObjectBase_Destroy(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_CombatCoveredPathDebugData_CombatObjectBase_Destroy

// @f4 0x1408b8bb0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_CombatPathingRequestCovered_BSPathingRequest_Destroy {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatPathingRequestCovered_BSPathingRequest_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatPathingRequestCovered_BSPathingRequest_Destroy(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_CombatPathingRequestCovered_BSPathingRequest_Destroy

// @f4 0x1408b8bd0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_NiPointer_CombatCoverSearchDebugData {
extern "C" long _InterlockedDecrement(long volatile* value);


class CombatCoverSearchDebugData : public NiRefObject {};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1408b8bd0
void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> > Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace ns_BSTArray_DestructItems_NiPointer_CombatCoverSearchDebugData

// @f4 0x1408b8ca0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
    virtual bool unk00();
    virtual bool GetType();
    virtual bool CopyTo();
    virtual bool Write();
    virtual bool Read();
    virtual bool CheckValid();
    virtual bool PrintDebugText();
    virtual bool UpdateRequest();
    virtual bool SetupSearch();
    virtual bool StartSearch();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    CombatPathingRequest* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b8cd0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingSearchPolicyCovered {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    CombatPathingRequest* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatPathingSearchPolicyCovered(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingSearchPolicyCovered

// @f4 0x1408b8d00  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    CombatPathingRequest* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408b8d30  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    CombatPathingRequest* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408b8d60  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    CombatPathingRequest* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408b8db0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestCovered_GetClassType_uiclassType;
extern uint32_t CombatPathRequestCovered_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered |= 1;
        if ((CombatPathRequestCovered_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
            CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CoveredPath");
        }
        uint32_t value = CombatPathRequestCovered_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408b8e60  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestCovered_GetClassType_uiclassType;
extern uint32_t CombatPathRequestCovered_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestCovered;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestCovered;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestCovered()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestCovered & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestCovered |= 1;
        if ((CombatPathRequestCovered_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
            CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CoveredPath");
        }
        uint32_t value = CombatPathRequestCovered_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestCovered = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestCovered;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408b8f10  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestCovered_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestCovered_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationNone_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestCovered_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
        CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    return CombatPathRequestCovered_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b8ff0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestCovered_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestCovered_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationNone_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestCovered_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
        CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    return CombatPathRequestCovered_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408b90d0  game/ai/combat/CombatCoveredPath.h:220
namespace ns_CombatCoveredPathDebugData_GetClassType {
extern uint32_t CombatCoveredPathDebugData_GetClassType_local_static_guard;
extern const char str_CombatCoveredPathDebugData[];
extern uint32_t CombatCoveredPathDebugData_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoveredPathDebugData_GetClassType()
{
    if ((CombatCoveredPathDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPathDebugData_GetClassType_local_static_guard |= 1;
        CombatCoveredPathDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPathDebugData);
    }
    return CombatCoveredPathDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoveredPathDebugData_GetClassType

// @f4 0x1408b9110  game/ai/combat/CombatPath.h:520
namespace ns_CombatPathDestinationNone_GetClassType {
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern const char str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathDestinationNone_GetClassType()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationNone_GetClassType

// @f4 0x1408b9150  game/ai/combat/CombatCoveredPath.h:136
namespace ns_CombatPathRequestCovered_GetClassType {
// Hashes an engine name string to its 32-bit identifier.
int CombatObjectBase_GenerateClassType(const char* name);

extern int CombatPathRequestCovered_GetClassType_local_static_guard; // one-time guard for the cached identifier
extern int CombatPathRequestCovered_GetClassType_uiclassType; // cached identifier of the "CoveredPath" name

// src: unknown name; caches the identifier of the "CoveredPath" name
int CombatPathRequestCovered_GetClassType()
{
    if (!(CombatPathRequestCovered_GetClassType_local_static_guard & 1)) {
        CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
        CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    return CombatPathRequestCovered_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestCovered_GetClassType

// @f4 0x1408b9190  game/ai/combat/CombatCoveredPath.cpp:852
namespace ns_CombatPathingGoalPolicyCovered_GetClassType {
extern int CombatPathingGoalPolicyCovered_GetClassType_local_static_guard;
extern int CombatPathingGoalPolicyCovered_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int CombatPathingGoalPolicyCovered_GetClassType()
{
    if ((CombatPathingGoalPolicyCovered_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyCovered_GetClassType_local_static_guard = CombatPathingGoalPolicyCovered_GetClassType_local_static_guard | 1;
        int result = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "CombatPathingGoalPolicyCovered", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyCovered_GetClassType_uiclassType = result;
    }
    return CombatPathingGoalPolicyCovered_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyCovered_GetClassType

// @f4 0x1408b91e0  game/ai/combat/CombatPathingPolicy.h:73
namespace ns_CombatPathingGoalPolicyLocation_GetClassType {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_uiclassType;  // the cached type id

// src: STRING "CombatPathingGoalPolicyLocation" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathingGoalPolicyLocation_GetClassType()
{
    uint32_t id;
    if (!(CombatPathingGoalPolicyLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyLocation_GetClassType_local_static_guard |= 1;
        id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingGoalPolicyLocation", 0, 0);
        CombatPathingGoalPolicyLocation_GetClassType_uiclassType = id;
    }
    return CombatPathingGoalPolicyLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyLocation_GetClassType

// @f4 0x1408b9230  game/ai/combat/CombatCoveredPath.h:172
namespace ns_CombatPathingRequestCovered_GetClassType {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingRequestCovered_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingRequestCovered_GetClassType_uiclassType;  // the cached type id

// src: STRING "CombatPathingRequestCovered" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathingRequestCovered_GetClassType()
{
    uint32_t id;
    if (!(CombatPathingRequestCovered_GetClassType_local_static_guard & 1)) {
        CombatPathingRequestCovered_GetClassType_local_static_guard |= 1;
        id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingRequestCovered", 0, 0);
        CombatPathingRequestCovered_GetClassType_uiclassType = id;
    }
    return CombatPathingRequestCovered_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestCovered_GetClassType

// @f4 0x1408b9280  game/ai/combat/CombatCoveredPath.cpp:867
namespace ns_CombatPathingSearchPolicyCovered_GetClassType {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* crc, const char* text, uint32_t length, uint32_t flags);

extern uint32_t CombatPathingSearchPolicyCovered_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyCovered_GetClassType_uiclassType;

// CRC of a type name.
inline uint32_t NameCRC(const char* name)
{
    uint32_t crc = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, name, BSCRC32::FORCE_CASE_NONE, 0);
    return crc;
}

// Type ID of CombatPathingSearchPolicyCovered, computed on first use.
uint32_t CombatPathingSearchPolicyCovered_GetClassType()
{
    if (!(CombatPathingSearchPolicyCovered_GetClassType_local_static_guard & 1))
    {
        CombatPathingSearchPolicyCovered_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyCovered_GetClassType_uiclassType = NameCRC("CombatPathingSearchPolicyCovered");
    }
    return CombatPathingSearchPolicyCovered_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyCovered_GetClassType

// @f4 0x1408b92d0  game/ai/combat/CombatPathingPolicy.h:126
namespace ns_CombatPathingSearchPolicyStandard_GetClassType {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;  // the cached type id

// src: STRING "CombatPathingSearchPolicyStandard" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathingSearchPolicyStandard_GetClassType()
{
    uint32_t id;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = id;
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyStandard_GetClassType

// @f4 0x1408b93b0  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingGoalPolicyCovered[];
extern uint32_t CombatPathingGoalPolicyCovered_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyCovered_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyCovered_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyCovered_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingGoalPolicyCovered, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyCovered_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyCovered_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 0x1d0;
    }
    return nullptr;
}

// @f4 0x1408b9430  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingGoalPolicyCovered[];
extern uint32_t CombatPathingGoalPolicyCovered_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyCovered_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingSearchPolicyCovered(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyCovered_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyCovered_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingGoalPolicyCovered, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyCovered_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyCovered_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x1408b94b0  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingGoalPolicyCovered[];
extern uint32_t CombatPathingGoalPolicyCovered_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyCovered_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyCovered_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyCovered_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingGoalPolicyCovered, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyCovered_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyCovered_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x1408b9530  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
struct CombatPathingGoalPolicyLocation;

extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* name, uint32_t caseMode, uint32_t seed);

inline uint32_t LocationPolicyId()
{
    if (!(CombatPathingGoalPolicyLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyLocation_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyLocation_GetClassType_uiclassType = hash;
        return hash;
    }
    return CombatPathingGoalPolicyLocation_GetClassType_uiclassType;
}

struct CombatNavmeshSearch
{
    CombatPathingGoalPolicyLocation* LocationPolicy()
    {
        const size_t locationPolicyOffset = 0x1d0;
        return reinterpret_cast<CombatPathingGoalPolicyLocation*>(
            this + locationPolicyOffset);
    }


};

CombatPathingGoalPolicyLocation* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(CombatNavmeshSearch* search, uint32_t auiType)
{
    if (LocationPolicyId() == auiType && search)
        return search->LocationPolicy();
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408b95b0  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingGoalPolicyLocation[];
extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyLocation_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingGoalPolicyLocation, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x1408bb890  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bb8a0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestCovered();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestCovered(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestCovered();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bb8b0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bb8c0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bb8d0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 0xf8;
    }
    return nullptr;
}

// @f4 0x1408bb940  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestCovered(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 192;
    }
    return nullptr;
}

// @f4 0x1408bb9b0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0xa0];
    uint8_t unknown0a0;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(Actor* object, uint32_t auiType)
{
    uint32_t flags = CombatPathDestinationNone_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (cachedTypeId == auiType && object != NULL)
        return &object->unknown0a0;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bba20  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestCovered(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 104;
    }
    return nullptr;
}

// @f4 0x1408bba90  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
extern int CombatPathRequestCovered_GetClassType_local_static_guard;
extern int CombatPathRequestCovered_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(void* self, int auiType)
{
    int& flag = CombatPathRequestCovered_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CoveredPath");
        CombatPathRequestCovered_GetClassType_uiclassType = result;
    }
    if (CombatPathRequestCovered_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bbb00  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct CoveredPathData
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

extern uint32_t CombatPathRequestCovered_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestCovered_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered(CoveredPathData* object, uint32_t auiType)
{
    uint32_t flags = CombatPathRequestCovered_GetClassType_local_static_guard;
    if ((flags & 1) == 0)
    {
        CombatPathRequestCovered_GetClassType_local_static_guard = flags | 1;
        CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    if (CombatPathRequestCovered_GetClassType_uiclassType == auiType && object != NULL)
        return &object->unknown098;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bbb70  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
// The path part of the combat path object.
struct CombatPathData
{
    uint8_t pathData[0x78];
};

// The covered-path part (CombatCoveredPath), the second base at 0x78.
struct CoveredPathPart
{
    uint64_t coveredData;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone, ...>
class CoveredCombatPath : public CombatPathData, public CoveredPathPart
{
public:
    CoveredPathPart* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(uint32_t type);
};

extern uint32_t CombatPathRequestCovered_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestCovered_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// Returns the covered-path part when asked for that type, otherwise null.
CoveredPathPart* CoveredCombatPath::CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(uint32_t auiType)
{
    if (!(CombatPathRequestCovered_GetClassType_local_static_guard & 1))
    {
        CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
        CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CoveredPath");
    }
    if (CombatPathRequestCovered_GetClassType_uiclassType == auiType)
        return this;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bbbe0  game/ai/combat/CombatPath.inl:36
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CoveredPath[];
extern uint32_t CombatPathRequestCovered_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestCovered_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestCovered_GetClassType_local_static_guard & 1)) {
        CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CoveredPath);
        CombatPathRequestCovered_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestCovered_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}

// @f4 0x1408bbc50  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bbc60  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestCovered(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bbc70  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern const char str_CombatCoveredPath[];
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bbcb0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern const char str_CombatPath[];
extern uint32_t CombatPath_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bbd00  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bbd10  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bbd20  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bbd30  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bbd40  game/ai/combat/CombatPath.h:293
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathRequest_CombatPathingRequestCovered_GetRequest(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}

// @f4 0x1408bbd50  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bbd60  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bbd70  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bbd80  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bbd90  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
extern uint32_t CombatPathRequestCovered_GetClassType_local_static_guard;
extern const char str_CoveredPath[];
extern uint32_t CombatPathRequestCovered_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered()
{
    if ((CombatPathRequestCovered_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
        CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CoveredPath);
    }
    return CombatPathRequestCovered_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bbdd0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
extern uint32_t CombatPathRequestCovered_GetClassType_local_static_guard;
extern const char str_CoveredPath[];
extern uint32_t CombatPathRequestCovered_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestCovered()
{
    if ((CombatPathRequestCovered_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
        CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CoveredPath);
    }
    return CombatPathRequestCovered_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bbe10  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern uint32_t CombatPathRequestCovered_GetClassType_local_static_guard;
extern const char str_CoveredPath[];
extern uint32_t CombatPathRequestCovered_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone()
{
    if ((CombatPathRequestCovered_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
        CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CoveredPath);
    }
    return CombatPathRequestCovered_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bbe50  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
extern uint32_t CombatPathRequestCovered_GetClassType_local_static_guard;
extern const char str_CoveredPath[];
extern uint32_t CombatPathRequestCovered_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathT_GetRequestType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone()
{
    if ((CombatPathRequestCovered_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestCovered_GetClassType_local_static_guard |= 1;
        CombatPathRequestCovered_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CoveredPath);
    }
    return CombatPathRequestCovered_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bbe90  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, const char* name, uint32_t flags, uint32_t options);


struct CombatNavmeshSearch {
    char prefix[0x1e0];
    CombatPathingSearchPolicyStandard searchPolicy;
};

// Returns the search policy sub-object when asked for the type id registered under its name, otherwise null.
void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(CombatNavmeshSearch* search, uint32_t typeId)
{
    uint32_t cachedId;
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t resolved = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&resolved, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = resolved;
        cachedId = resolved;
    } else {
        cachedId = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (cachedId == typeId && search != nullptr) {
        return &search->searchPolicy;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408bbf10  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingSearchPolicyCovered {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x1e0];
    uint8_t unknown1e0;
};

extern int CombatPathingSearchPolicyCovered_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyCovered_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingSearchPolicyCovered(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyCovered_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyCovered_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyIndex, "CombatPathingSearchPolicyCovered", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyCovered_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyCovered_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown1e0;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingSearchPolicyCovered

// @f4 0x1408bbf90  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCovered {
struct CombatPathingSearchPolicyStandard; // src: PDB 1.10.155

extern unsigned int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern unsigned int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern const char str_CombatPathingSearchPolicyStandard[];

void __fastcall BSCRC32_GenerateCRC_char_ForceCaseMode( // BSCRC32::GenerateCRC // src: PDB 1.10.155
    unsigned int *puicResult,
    const char *pszString,
    unsigned int uiFlags,
    unsigned int uiSeed);

CombatPathingSearchPolicyStandard * CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCovered( // CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::GetSearchPolicy // src: PDB 1.10.155
    void *thisPtr,
    unsigned int auiType)
{
    unsigned int uicClassType;

    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        unsigned int auiTypea = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1u;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&auiTypea, str_CombatPathingSearchPolicyStandard, BSCRC32::FORCE_CASE_NONE, 0);
        uicClassType = auiTypea;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = auiTypea;
    }
    else
    {
        uicClassType = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (uicClassType == auiType && thisPtr != nullptr)
        return (CombatPathingSearchPolicyStandard *)((char *)thisPtr + 0x1e0);
    else
        return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCovered

// @f4 0x1408bc010  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
extern int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" void BSCRC32_GenerateCRC_char_ForceCaseMode(int* out, const char* name, int a, int b);

// CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel: virtual function slot 9.
// Lazily resolves the runtime type id for CombatPathingSearchPolicyStandard and
// returns the embedded policy subobject when the requested id matches.
void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(void* self, int typeId)
{
    int flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    int id;
    if ((flags & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard = flags | 1;
        int local = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&local, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        id = local;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = id;
    }
    else
    {
        id = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (id == typeId && self)
    {
        return (char*)self + 0x1f8;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408bc090  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingSearchPolicyStandard[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingSearchPolicyStandard, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}

// @f4 0x1408bc120  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_InitialReserve

// @f4 0x1408bc160  bscore/BSTArray.inl:1486
namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 40);
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_InitialReserve

// @f4 0x1408bc400  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
namespace LocalIg {

struct Node {
    uint64_t f00;
    uint64_t navmesh;
    uint16_t triIndex;
};

struct Search {
    uint64_t f00[0x38];
    Node* bestGoal;
    uint64_t f1c8[2];
    uint64_t goalNavmesh;
    uint16_t goalTriIndex;
};

} // namespace LocalIg

extern "C" void CombatNavmeshSearch_AddWaypoint(LocalIg::Search* self, LocalIg::Node* node);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(LocalIg::Search* self);

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(LocalIg::Search* self, LocalIg::Node* apNode) {
    uint32_t res = static_cast<uint8_t>((apNode->navmesh == self->goalNavmesh && apNode->triIndex == self->goalTriIndex) ? 1 : 0);
    if (res == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (res == 2) {
        self->bestGoal = apNode;
    }
    return res == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408bc470  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
namespace LocalIg {

struct Node {
    uint64_t f00;
    uint64_t navmesh;
    uint16_t triIndex;
};

struct Search {
    uint64_t f00[0x38];
    Node* bestGoal;
    uint64_t f1c8[2];
    uint64_t goalNavmesh;
    uint16_t goalTriIndex;
};

} // namespace LocalIg

extern "C" void CombatNavmeshSearch_AddWaypoint(LocalIg::Search* self, LocalIg::Node* node);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(LocalIg::Search* self);

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(LocalIg::Search* self, LocalIg::Node* apNode) {
    uint32_t res = static_cast<uint8_t>((apNode->navmesh == self->goalNavmesh && apNode->triIndex == self->goalTriIndex) ? 1 : 0);
    if (res == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (res == 2) {
        self->bestGoal = apNode;
    }
    return res == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408bc580  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {

// Reference-counted node object (count at +8, deleted through its virtual destructor).
class NiRefObject {
public:
    virtual ~NiRefObject();
    long refCount;
};

// Pathing request shared through an intrusive count at +0.
struct BSPathingRequest {
    long refCount;
    void BSPathingSolution_dtor();
};

class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Read stream over a load-game buffer.
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void DoReadPathingRequest();
    virtual void ReadRequest(BSPathingRequest*& request);
};

struct PathingStreamLoadGame {
    const void* const* vtable;
    BGSLoadGameBuffer* buffer;
};
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* stream, BGSLoadGameBuffer* buffer);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* stream);

struct CombatPathRef {
    NiRefObject* object;
    void Set(NiRefObject* incoming)
    {
        object = incoming;
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    void Release()
    {
        NiRefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

struct CombatSharedPath {
    void CombatPathRequestCovered_LoadGame(BGSLoadGameBuffer* buffer);
};

class CombatPathManager {
public:
    void CombatPathManager_SetPath(class CombatCoveredPathT* path, const CombatPathRef& owner, BSPathingRequest*& request);
    void CombatPathManager_QueueRequest(class CombatCoveredPathT* path, const CombatPathRef& owner);
};
extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

class CombatCoveredPathT {
public:
    virtual ~CombatCoveredPathT();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(BGSLoadGameBuffer* buffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unk08();
    virtual void Unk09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual NiRefObject* GetOwner();

    void CombatSharedPathT_CombatCoveredPath_LoadGame(BGSLoadGameBuffer* buffer);

    uint8_t unk08[0xb0];
    int32_t state;
    uint8_t unkBC[0x14];
    CombatSharedPath sharedPath;
};

void CombatCoveredPathT::CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_LoadGame(apLoadGameBuffer);
    sharedPath.CombatPathRequestCovered_LoadGame(apLoadGameBuffer);
    if (state == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        BSPathingRequest* sppath = 0;
        reinterpret_cast<BSPathingStreamRead*>(&stream)->ReadRequest(sppath);
        CombatPathRef owner;
        owner.Set(GetOwner());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->CombatPathManager_SetPath(this, owner, sppath);
        owner.Release();
        BSPathingRequest* current = sppath;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            current->BSPathingSolution_dtor();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, current, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (state == 7) {
        CombatPathRef owner;
        owner.Set(GetOwner());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->CombatPathManager_QueueRequest(this, owner);
        owner.Release();
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bc6e0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestCovered_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestCovered_LoadGame(&sub1, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bc840  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestCovered_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestCovered_LoadGame(&sub1, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bc9a0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void fn40();
    virtual void fn48();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void fn68();
    virtual void fn70();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual BSPathingRequest* GetPathingRequest();

    uint64_t unk08;
    uint32_t hActor_iBits;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestCovered_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestCovered_LoadGame(&sub1, apLoadGameBuffer);
    if (mode == 8) {
        TempObj stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = GetPathingRequest();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bcb10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of 0x18-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray18 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x18-byte items from
// srcIndex to destIndex inside the block.
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_MoveItems(HeapArray18* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, 0x18);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_MoveItems

// @f4 0x1408bcb40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of 0x28-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x28-byte items from
// srcIndex to destIndex inside the block.
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_MoveItems(HeapArray28* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, 0x28);
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x1408bcdc0  game/ai/combat/CombatPathBuilder.h:367
extern "C" void* CombatNavmeshSearchT_QSearchPolicy_CombatPathingSearchPolicyCovered(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}

// @f4 0x1408bcdd0  game/ai/combat/CombatPathBuilder.h:367
extern "C" void* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}

// @f4 0x1408bcde0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(Obj* self) { return self ? (Obj*)(self + 0x1f8) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408bcdf0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(Obj* self) { return self ? (Obj*)(self + 0x1f8) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408bce00  game/ai/combat/CombatTacticalUtilities.h:58
// An object with two 32-bit values at +0x1C and +0x20.
struct Counter
{
	void* unk00;           // 00
	void* unk08;           // 08
	void* unk10;           // 10
	int unk18;             // 18
	unsigned int m_used;   // 1C
	unsigned int m_total;  // 20

	bool CombatSuppressiveFireBehavior_QSelfSuppression() const;
};

// True when the two values are equal.
bool Counter::CombatSuppressiveFireBehavior_QSelfSuppression() const
{
	return m_used == m_total;
}

// @f4 0x1408bce10  game/ai/combat/CombatCoveredPath.h:110
namespace ns_CombatCoveredPathParameters_QStopDistance {
// src: reasoned name. An object with a float field at +0x4.
struct CombatCoveredPathParameters {
    char unk00[0x4];
    float fStopDistance;  // 4
    float QStopDistance() const;
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatCoveredPathParameters::QStopDistance() const
{
    return fStopDistance;
}
}   // namespace ns_CombatCoveredPathParameters_QStopDistance

// @f4 0x1408bce20  game/ai/combat/CombatState.h:105

// src: reasoned name. Whether the record is enabled and not blocked.
bool CombatState::QTargetUnknown() const
{
    if (bTargetLost && !bTargetSuspected) {
        return true;
    }
    return false;
}

// @f4 0x1408bce40  game/ai/combat/CombatCoverUtilities.h:498
// src: reasoned name. An owner with an embedded member at +0x98.
struct MemberOwner98 {
    char unk00[0x98];
    char member[1];  // 98
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatCoverLocation_QThreatLocation(MemberOwner98* owner)
{
    return owner->member;
}

// @f4 0x1408bce50  game/ai/combat/CombatCoverUtilities.h:272
namespace ns_CombatCoverSearchData_QThreatLocation {
// src: reasoned name. An owner with an embedded member at +0x3c.
struct CombatCoverSearchData {
    char unk00[0x3c];
    char member[1];  // 3c
    void* QThreatLocation();
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatCoverSearchData::QThreatLocation()
{
    return member;
}
}   // namespace ns_CombatCoverSearchData_QThreatLocation

// @f4 0x1408bce60  game/ai/combat/CombatTacticalUtilities.h:53
// src: reasoned name. An owner with an embedded member at +0x10.
struct MemberOwner10 {
    char unk00[0x10];
    char member[1];  // 10
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatSuppressiveFireBehavior_QThreatLocation(MemberOwner10* owner)
{
    return owner->member;
}

// @f4 0x1408bce70  game/ai/combat/CombatTacticalUtilities.h:86
namespace ns_CombatSuppressiveFireRequest_QThreatLocation {
// src: reasoned name. An owner with an embedded member at +0x2c.
struct CombatSuppressiveFireRequest {
    char unk00[0x2c];
    char member[1];  // 2c
    void* QThreatLocation();
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatSuppressiveFireRequest::QThreatLocation()
{
    return member;
}
}   // namespace ns_CombatSuppressiveFireRequest_QThreatLocation

// @f4 0x1408bce80  game/ai/combat/CombatTunnelPath.h:40
// src: reasoned name. An object with a uint8_t field at +0x1c.
struct FieldHolder_u8_1c {
    char unk00[0x1c];
    uint8_t field;  // 1c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t CombatPathingSearchPolicyTunnel_QTunneled(const FieldHolder_u8_1c* holder)
{
    return holder->field;
}

// @f4 0x1408bce90  game/ai/combat/CombatTacticalUtilities.h:49
namespace ns_CombatSuppressiveFireBehavior_QValid {
// src: reasoned name. A buffer: its room at +8 and two counts at +0x1c and +0x20.
struct CombatSuppressiveFireBehavior {
    char unk00[8];
    uint32_t m_uiRefCount;    // 08
    char unk0C[0x10];
    uint32_t hSuppressor;   // 1C
    uint32_t hRequester;  // 20
    bool QValid();
};

// src: reasoned name. Whether there is something and room for one item (two when the counts differ).
bool CombatSuppressiveFireBehavior::QValid()
{
    if (hSuppressor) {
        uint32_t needed = (hSuppressor != hRequester) + 1;
        if (m_uiRefCount >= needed) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatSuppressiveFireBehavior_QValid

// @f4 0x1408bceb0  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_CombatPathingRequestCovered_Queue {
struct BSPathingRequest {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    BSPathingRequest* ptr;
    SmartPtr(BSPathingRequest* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        BSPathingRequest* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_CombatPathingRequestCovered_Queue(BSPathingRequest** self, void* apPath) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestCovered_Queue

// @f4 0x1408bcf00  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
// A reference-counted handle: the count lives at +8 and the first vtable slot
// destroys the handle (with a dispose flag) when the count reaches zero.
// src: reasoned name (count at +8, first vtable slot call).
class BSPathingRequest {
public:
    virtual void Destroy(int dispose);
    volatile long refCount;      // +0x08
};

// The combat path keeps the held handle at +0xd0.  src: reasoned name.
struct CombatPath {
    unsigned char pad[0xd0];
    BSPathingRequest* handle;         // +0xd0
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern "C" bool CombatPathManager_QueuePath(void* manager, CombatPath* path, BSPathingRequest** handle);
extern "C" long _InterlockedIncrement(long volatile* value);
extern "C" long _InterlockedDecrement(long volatile* value);

// Keeps the held handle alive across the helper call, then balances the
// reference taken above.  CombatPathT_QueueRequest_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone is virtual slot 26 of CombatPathT
// (src: RTTI owner); the slot's own name is unknown.
bool CombatPathT_QueueRequest_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone(CombatPath* path)
{
    BSPathingRequest* handle = path->handle;
    if (handle)
        _InterlockedIncrement(&handle->refCount);

    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, path, &handle);

    BSPathingRequest* held = handle;
    if (held)
    {
        if (_InterlockedDecrement(&held->refCount) == 0)
            held->Destroy(1);
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bcf60  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
class CombatPathingRequest
{
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct PathHolder
{
    CombatPathingRequest* object;
};

class Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool CombatPathManager_QueuePath(Manager* mgr, void* path, PathHolder* holder);

class Path
{
public:
    virtual void v0();
    bool CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered();

    char pad08[0x98 - 0x8];
    CombatPathingRequest* request;      // 0x98
};

bool Path::CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered()
{
    PathHolder holder;
    holder.object = request;
    if (holder.object)
        _InterlockedIncrement(&holder.object->refCount);
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &holder);
    CombatPathingRequest* p = holder.object;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy(1);
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bcfc0  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1408bd020  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatPath_CombatPathRequestCovered(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1408bd080  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x140-byte elements.
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_Reallocate(BlockStoreOwner* owner, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x140);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_Reallocate

// @f4 0x1408bd0b0  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_320_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x140-byte elements.
void BSTSmallArrayHeapAllocator_320_Reallocate(BlockStore* store, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x140);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_320_Reallocate

// @f4 0x1408bd1d0  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_CombatPathingRequestCovered_SaveGame {
struct CombatPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, CombatPathingRequest** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    CombatPathingRequest* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_CombatPathingRequestCovered_SaveGame(Holder* holder)
{
    Handler stream;
    PathingStreamSaveGame_ctor(&stream);
    CombatPathingRequest* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->uiRefCount);
    stream.vtable->invoke(&stream, &reference);
    CombatPathingRequest* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestCovered_SaveGame

// @f4 0x1408bd230  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
struct HandlerObject;

struct HandlerTable {
    void* slots[13];
    void (*slot_68)(HandlerObject* handler, void* argument);
};

struct HandlerObject {
    HandlerTable* table;
    void* field_08;
};

struct Counted {
    long refCount;
};

struct Object {
    uint8_t field_00[0xb8];
    int field_b8;
    uint8_t field_bc[0x14];
    uint8_t field_d0[8];
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

extern void CombatSharedPathT_CombatCoveredPath_SaveGame(Object* object, void* argument);
extern void CombatPathRequestCovered_SaveGame(void* member, void* argument);
extern void PathingStreamSaveGame_ctor(HandlerObject* handler, void* argument);
extern void PathingStreamSaveGame_dtor(HandlerObject* handler);
extern void CombatPathManager_GetPath(void* context, Object* object, Counted** result);
extern void MemoryManager_Deallocate(void* heap, void* memory, int flags);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void BSPathingSolution_dtor(Counted* counted);

// Runs a handler against the object, then releases the shared result.
void CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(Object* object, void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(object, apSaveGameBuffer);
    CombatPathRequestCovered_SaveGame(object->field_d0, apSaveGameBuffer);
    if (object->field_b8 == 8) {
        HandlerObject stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        Counted* counted = 0;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, object, &counted);
        stream.table->slot_68(&stream, &counted);
        Counted* result = counted;
        if (result != 0) {
            if (_InterlockedDecrement(&result->refCount) == 0) {
                BSPathingSolution_dtor(result);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, result, 0);
            }
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bd3d0  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatCoveredPath_SaveGame(void* self, void* arg);
void CombatPathRequestCovered_SaveGame(void* member, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestCovered_SaveGame(self + 0x78, arg);
    if (*reinterpret_cast<uint32_t*>(self + 0x40) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1408bd4a0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
// Owner object: the state word at +0x14 selects the lookup path.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
};

// Counted object: the count word is the first field.
struct CountedObject {
    uint32_t refCount;
};

// Lookup helper held on the stack. Its table has the resolve method at slot 13.
struct LookupTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    void* slot_60;
    void (*resolve)(struct Lookup* lookup, CountedObject** result);
};

struct Lookup {
    LookupTable* table;
    uint64_t field_08;
};

extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void CombatPath_SaveGame(Owner* owner);
void CombatPathRequestCovered_SaveGame(void* field, void* argument);
void PathingStreamSaveGame_ctor(Lookup* lookup, void* argument);
void PathingStreamSaveGame_dtor(Lookup* lookup);
void CombatPathManager_GetPath(void* manager, Owner* owner, CountedObject** result);
void BSPathingSolution_dtor(CountedObject* object);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

void CombatPathT_SaveGame_CombatPathRequestCovered_CombatPathDestinationNone(Owner* owner, void* apSaveGameBuffer)
{
    CombatPath_SaveGame(owner);
    CombatPathRequestCovered_SaveGame(&owner->field_40, apSaveGameBuffer);
    if (owner->state == 8) {
        Lookup stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
        CountedObject* result = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &result);
        stream.table->resolve(&stream, &result);
        CountedObject* object = result;
        if (object) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                BSPathingSolution_dtor(object);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
            }
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bd580  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCovered {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bd580
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408bd850  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingSearchPolicyCovered {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

class BSNavmesh;
struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCovered {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bd850
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingSearchPolicyCovered

// @f4 0x1408bdb20  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCovered {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bdb20
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408bddf0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyStandard {
public:
    uint8_t unk00[0x8];
    BSFastNavmeshTriLocation Goal;
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bddf0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->Goal.Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408be0a0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class BSNavmesh;
struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyStandard {
public:
    uint8_t unk00[0x8];
    BSFastNavmeshTriLocation Goal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408be0a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->Goal.Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408be7f0  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 40);
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1408be830  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_CombatMathUtilities {
struct CombatMathUtilities_GenericShape;  // CombatMathUtilities::GenericShape

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
struct CombatMathUtilities_GenericShapeArraySmall320 : BSTSmallArrayHeapAllocator<320>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void CombatMathUtilities_GenericShapeArraySmall320::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 160  /* sizeof(CombatMathUtilities::GenericShape) */);
}
}   // namespace ns_BSTArray_SetAllocSize_CombatMathUtilities

// @f4 0x1408be8c0  game/ai/combat/CombatCoveredPath.cpp:866
namespace ns_CombatPathingSearchPolicyCovered_SetData {

float NiPoint3_GetZAngleFromVector(const void* direction);  // the heading of a direction

// src: reasoned name. An object with a position at +0x18 and a heading at +0x24.
struct CombatPathingSearchPolicyCovered {
    char unk00[0x18];
    NiPoint3 Start;  // 18
    float fDirection;        // 24
    void SetData(const NiPoint3& position, const void* direction);
};

// src: reasoned name. Sets the position and the heading from the direction.
void CombatPathingSearchPolicyCovered::SetData(const NiPoint3& arStart, const void* arDirection)
{
    Start.x = arStart.x;
    Start.y = arStart.y;
    Start.z = arStart.z;
    fDirection = NiPoint3_GetZAngleFromVector(arDirection);
}
}   // namespace ns_CombatPathingSearchPolicyCovered_SetData

// @f4 0x1408be970  game/ai/combat/CombatPathingRequest.h:149
namespace ns_CombatPathingRequest_SetSearchArea {
// A reference-counted object that frees itself.  src: reasoned name
struct CombatPathingSearchArea {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x158.  src: reasoned name
struct CombatPathingRequest {
    char unknown000[0x158];
    CombatPathingSearchArea* spSearchArea;

    void CombatPathingRequest_SetSearchArea(CombatPathingSearchArea* other);
};

// Takes a reference to the new object and releases the old one.
void CombatPathingRequest::CombatPathingRequest_SetSearchArea(CombatPathingSearchArea* apSearchArea)
{
    CombatPathingSearchArea* old = spSearchArea;
    if (old != apSearchArea) {
        if (apSearchArea)
            _InterlockedIncrement(&apSearchArea->refCount);
        spSearchArea = apSearchArea;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_CombatPathingRequest_SetSearchArea

// @f4 0x1408be9b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_NiPointer_CombatCoverSearchDebugData {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatCoverSearchDebugData
{
public:
    virtual ~CombatCoverSearchDebugData();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && AtomicDecrement(&pObject->m_uiRefCount) == 0)
            pObject->DeleteThis();
    }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);   // BSTArrayHeapAllocator::Allocate
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);   // BSTArrayHeapAllocator::Reallocate

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> > DebugDataEntry;

// src: PC_PDB_2019 0x1408be9b0
template <>
bool BSTArray<DebugDataEntry, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DebugDataEntry* it = (DebugDataEntry*)data;
            uint32_t n = size;
            if (n) {
                size_t i = n;
                do {
                    it->~DebugDataEntry();
                    ++it;
                } while (--i);
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(DebugDataEntry));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(DebugDataEntry));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_NiPointer_CombatCoverSearchDebugData

// @f4 0x1408beae0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_SetSize {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSFastNavmeshEdgeHandleArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_SetSize

// @f4 0x1408beb70  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem {
    uint8_t pad[0x20];
    uint64_t a;
    Elem() : a(0) {}
};

struct Arr : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem* p = reinterpret_cast<Elem*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1408beb70
bool Arr::SetSize(uint32_t aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (data) {
            uiSize = 0;
        }
    } else if (aiNewSize == uiSize) {
        bResult = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Elem));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, uiSize, 0, 0, sizeof(Elem));
            }
            if (bResult) {
                ConstructRange(uiSize, aiNewSize - uiSize);
            }
        } else if (aiNewSize >= uiSize) {
            ConstructRange(uiSize, aiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_SetSize

// @f4 0x1408bec60  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_CombatMathUtilities {
extern "C" {
bool __fastcall BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize, uint32_t localBytes);
bool __fastcall BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize, uint32_t localBytes);
void __fastcall BSTArray_ConstructDefaultItems_CombatMathUtilities(void* arr, uint32_t start, uint32_t count);
}

struct Arr {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        uint8_t localBuf[0x140];
        void* heapData;
    };
    uint32_t uiSize;

    void* GetData() { return local ? localBuf : heapData; }


    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1408bec60
bool Arr::SetSize(uint32_t aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            uiSize = 0;
        }
    } else if (aiNewSize == uiSize) {
        bResult = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTSmallArrayHeapAllocatorCore_Allocate(this, aiNewSize, 0xa0, 0x140);
            } else {
                bResult = BSTSmallArrayHeapAllocatorCore_Reallocate(this, aiNewSize, uiSize, 0, 0, 0xa0, 0x140);
            }
            if (bResult) {
                BSTArray_ConstructDefaultItems_CombatMathUtilities(this, uiSize, aiNewSize - uiSize);
            }
        } else if (aiNewSize >= uiSize) {
            BSTArray_ConstructDefaultItems_CombatMathUtilities(this, uiSize, aiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_SetSize_CombatMathUtilities

// @f4 0x1408bee00  game/ai/combat/CombatTunnelPath.inl:20
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyStandard_Setup {
uint64_t CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch();
float CombatTunnelPathController_CalculateTunnelCost(uint64_t);

float CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyStandard_Setup(uint64_t self)
{
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x170);
    const float callResult2 = CombatTunnelPathController_CalculateTunnelCost(value3);
    *reinterpret_cast<uint8_t*>(self + 0x1c) = 0;
    *reinterpret_cast<float*>(self + 0x18) = callResult2;
    return callResult2;
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyStandard_Setup

// @f4 0x1408bee50  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 248, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bee60  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestCovered(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 192, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bee70  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 160, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bee80  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
// CombatPathT_SetupDestination_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone: passes itself to CombatPathDestinationNone_SetupRequest of its part at +0x68.
// src: reasoned (name unknown)
struct Object;

struct Part {
    uint64_t unk00;  // 00

    void CombatPathDestinationNone_SetupRequest(Object* a_owner);
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    Part part;  // 68

    void CombatPathT_SetupDestination_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone();
};

void Object::CombatPathT_SetupDestination_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone()
{
    part.CombatPathDestinationNone_SetupRequest(this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bee90  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct CombatCoveredPathParameters
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	Membere0_Object ke0;
	CombatCoveredPathParameters ke8;
};

void CombatPathingRequestCovered_SetData(unsigned __int64, unsigned __int64, void*, void*);

void CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(Object* apThis)
{
	CombatPathingRequestCovered_SetData(apThis->ud0, apThis->ud8, &apThis->ke0, &apThis->ke8);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408beec0  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
struct Object;

struct Membera8_Object
{
	char data[0x8];
};


struct Object
{
	char pad00[0x98];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	Membera8_Object ka8;
	CombatCoveredPathParameters kb0;
};

void CombatPathingRequestCovered_SetData(unsigned __int64, unsigned __int64, void*, void*);

void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered(Object* apThis)
{
	CombatPathingRequestCovered_SetData(apThis->u98, apThis->ua0, &apThis->ka8, &apThis->kb0);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408beef0  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x78];
    void* first;  // 78
    void* second;  // 80
    void* third;  // 88
    void* fourth;  // 90
};

void CombatPathingRequestCovered_SetData(void* first, void* second, void* third, void* fourth);  // the call

// src: reasoned name. Calls 0x1408adb10 with the two pointers and the addresses of the next two fields.
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(Record* record)
{
    CombatPathingRequestCovered_SetData(record->first, record->second, &record->third, &record->fourth);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bef10  game/ai/combat/CombatPath.h:270
namespace ns_CombatPathT_SetupRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
class RequestTarget;
class RequestKey;

void* CombatPathingRequestCovered_SetData(RequestTarget* target, RequestKey* key, void* result, void* extra);  // runs the request

// src: reasoned name. A stored request: target at +0x40, key at +0x48, result storage at +0x50, extra at +0x58.
class StoredRequest {
public:
    void* CombatPathT_SetupRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone();

    char unk00[0x40];
    RequestTarget* target;  // 40
    RequestKey* key;        // 48
    char result[8];         // 50
    char extra[8];          // 58
};

// Runs the stored request.
void* StoredRequest::CombatPathT_SetupRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone()
{
    return CombatPathingRequestCovered_SetData(target, key, result, extra);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bef30  game/ai/combat/CombatObject.h:45
namespace ns_CombatObjectT_SkipLoad {
void CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager();

void CombatObjectT_SkipLoad(void)
{
    CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager();
    return;
}
}   // namespace ns_CombatObjectT_SkipLoad

// @f4 0x1408bf020  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestCovered_Start(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestCovered_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bf030  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestCovered_Start(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestCovered_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bf040  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestCovered_Start(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestCovered_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bf050  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestCovered_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestCovered_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bf060  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    CombatPathingRequest* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408bf0c0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingSearchPolicyCovered {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    CombatPathingRequest* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch_CombatPathingSearchPolicyCovered(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingSearchPolicyCovered

// @f4 0x1408bf120  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    CombatPathingRequest* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408bf180  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    CombatPathingRequest* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408bf1d0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    CombatPathingRequest* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408bf230  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered {
// The object tested here: a kind at +0x14 and a flags byte at +0x38.  src: reasoned name
struct ModeOwner {
    char unknown000[0x14];
    int kind;
    char unknown018[0x20];
    uint8_t flags;

    void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone();
};

void CombatPath_Restart(ModeOwner* owner);
void CombatPath_SetState(ModeOwner* owner, int mode);

static inline int CurrentMode(ModeOwner* owner)
{
    return (owner->kind == 2 && (owner->flags & 1)) ? 2 : 0;
}

void ModeOwner::CombatPathT_UpdateDestination_CombatSharedPathT_CombatPathRequestCovered_CombatPathDestinationNone()
{
    switch (CurrentMode(this)) {
    case 1:
        CombatPath_SetState(this, 6);
        break;
    case 2:
        CombatPath_Restart(this);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestCovered

// @f4 0x1408bf260  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestCovered {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestCovered(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestCovered

// @f4 0x1408bf290  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bf2c0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestCovered(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestCovered_CombatPathDestinationNone

// @f4 0x1408bf2f0  bscore/BSTArray.inl:276

extern "C" uint64_t* BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}

// @f4 0x1408bf310  bscore/BSTArray.inl:276

extern "C" uint64_t* BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}

// @f4 0x1408bf330  bscore/BSTArray.inl:297
// src: reasoned name. A 0x18-byte item.
struct ScrapItem18 {
    char bytes[0x18];
};

// src: reasoned name. The iterator handed back (one item pointer).
struct ScrapItem18Iterator {
    ScrapItem18* item;
};

// src: reasoned name (the class exists only to make the target a member). A scrap-heap array of 0x18-byte
// items (block at +8, count at +0x18).
class ScrapItem18Array {
public:
    ScrapItem18Iterator BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_end();

    void* heap;          // 00
    ScrapItem18* data;   // 08
    uint32_t capacity;   // 10
    uint32_t pad14;      // 14
    uint32_t size;       // 18
};

// src: reasoned name (BSTArray<T>::end, one instance of the template). The iterator past the last item, or a
// null one when the array is empty.
ScrapItem18Iterator ScrapItem18Array::BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_end()
{
    ScrapItem18Iterator result;
    result.item = size == 0 ? 0 : data + size;
    return result;
}

// @f4 0x1408bf360  bscore/BSTArray.inl:297
namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_end {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint64_t* BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk18;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk08;
        uint64_t multiplier = static_cast<uint64_t>(count) * 5;
        *dest = base + (multiplier << 3);
    }

    return dest;
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSScrapArrayAllocator_end

// @f4 0x142a72330  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoveredPath {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoveredPath();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoveredPath() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoveredPath);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoveredPath

// @f4 0x142a72360  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatCoveredPath()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a72370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoveredPath {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoveredPath;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoveredPath()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoveredPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoveredPath

// @f4 0x142a72380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoveredPath {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoveredPath;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoveredPath()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoveredPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoveredPath

// @f4 0x142a72390  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoveredPath {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoveredPath;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoveredPath()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoveredPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoveredPath

// @f4 0x142a723a0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatCoveredPath {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;

void init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatCoveredPath()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatSuppressiveFireRequest_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatCoveredPath

// @f4 0x142a723c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatCoveredPath {
extern float DEG_1_CombatCoveredPath;
extern float real_41700000;
extern float DEG_15_CombatCoveredPath;

void init_DEG_15_CombatCoveredPath()
{
	DEG_15_CombatCoveredPath = real_41700000 * DEG_1_CombatCoveredPath;
}
}   // namespace ns_init_DEG_15_CombatCoveredPath

// @f4 0x142a723e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatCoveredPath {
extern float DEG_TO_RAD_CombatCoveredPath;
extern float DEG_1_CombatCoveredPath;

void init_DEG_1_CombatCoveredPath()
{
    DEG_1_CombatCoveredPath = DEG_TO_RAD_CombatCoveredPath;
}
}   // namespace ns_init_DEG_1_CombatCoveredPath

// @f4 0x142a72400  bscore/bscoremath.h:49
namespace ns_init_DEG_45_CombatCoveredPath {
extern float DEG_1_CombatCoveredPath;
extern float real_42340000;
extern float DEG_45_CombatCoveredPath;

void init_DEG_45_CombatCoveredPath()
{
	DEG_45_CombatCoveredPath = real_42340000 * DEG_1_CombatCoveredPath;
}
}   // namespace ns_init_DEG_45_CombatCoveredPath

// @f4 0x142a72420  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatCoveredPath[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatCoveredPath()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatCoveredPath, 0);
}

// @f4 0x142a72430  game/ai/combat/CombatCoveredPath.cpp:75
namespace ns_init_autoRegisterCombatPathingRequestCovered {
extern int CombatPathingRequestCovered_GetClassType_local_static_guard;
extern int CombatPathingRequestCovered_GetClassType_uiclassType;
extern unsigned char autoRegisterCombatPathingRequestCovered[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestCovered(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterCombatPathingRequestCovered();

void init_autoRegisterCombatPathingRequestCovered()
{
    if ((CombatPathingRequestCovered_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingRequestCovered_GetClassType_local_static_guard = CombatPathingRequestCovered_GetClassType_local_static_guard | 1;
        int local = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&local, "CombatPathingRequestCovered", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestCovered_GetClassType_uiclassType = local;
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestCovered(autoRegisterCombatPathingRequestCovered, CombatPathingRequestCovered_GetClassType_uiclassType);
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestCovered);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestCovered

// @f4 0x142a724a0  game/ai/combat/CombatCoveredPath.cpp:78
namespace ns_init_autoRegisterCombatPathingRequestCoveredBuilder {
extern int CombatPathingRequestCovered_GetClassType_local_static_guard;
extern int CombatPathingRequestCovered_GetClassType_uiclassType;
extern unsigned char autoRegisterCombatPathingRequestCoveredBuilder[];
void AutoRegisterPathBuilderFactory_ctor_CombatPathingRequestCovered(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterCombatPathingRequestCoveredBuilder();

void init_autoRegisterCombatPathingRequestCoveredBuilder()
{
    if ((CombatPathingRequestCovered_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingRequestCovered_GetClassType_local_static_guard = CombatPathingRequestCovered_GetClassType_local_static_guard | 1;
        int local = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&local, "CombatPathingRequestCovered", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestCovered_GetClassType_uiclassType = local;
    }
    AutoRegisterPathBuilderFactory_ctor_CombatPathingRequestCovered(autoRegisterCombatPathingRequestCoveredBuilder, CombatPathingRequestCovered_GetClassType_uiclassType);
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestCoveredBuilder);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestCoveredBuilder

// @f4 0x142a72510  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatCoveredPath {
extern float fHk2BSScaleSC_CombatCoveredPath;
extern float fBS2HkScaleSC_CombatCoveredPath;

float init_bhkConvert_fBS2HkScaleSC_CombatCoveredPath()
{
    fBS2HkScaleSC_CombatCoveredPath = 1.0f / fHk2BSScaleSC_CombatCoveredPath;
    return 1.0f / fHk2BSScaleSC_CombatCoveredPath;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatCoveredPath

// @f4 0x142a72530  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoveredPath {
extern float DEG_15_CombatCoveredPath;
extern float fMaxAngleToConsiderForwardC_CombatCoveredPath;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoveredPath()
{
    fMaxAngleToConsiderForwardC_CombatCoveredPath = DEG_15_CombatCoveredPath;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoveredPath

// @f4 0x142a72550  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatCoveredPath {
extern float DEG_1_CombatCoveredPath;
extern float fSmallAngleS_CombatCoveredPath;

void init_Movement_Constants_fSmallAngleS_CombatCoveredPath()
{
    fSmallAngleS_CombatCoveredPath = DEG_1_CombatCoveredPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatCoveredPath

// @f4 0x142a72570  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatCoveredPath {
extern float DEG_1_CombatCoveredPath;
extern float fSmallAngleSpeedS_CombatCoveredPath;

void init_Movement_Constants_fSmallAngleSpeedS_CombatCoveredPath()
{
    fSmallAngleSpeedS_CombatCoveredPath = DEG_1_CombatCoveredPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatCoveredPath

// @f4 0x142a72590  game/ai/combat/CombatCoveredPath.cpp:82
namespace ns_init_registerCombatCoveredPathDebugData {
extern unsigned char registerCombatCoveredPathDebugData[];
void AutoRegisterCombatObject_CombatCoveredPathDebugData_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatCoveredPathDebugData();

void init_registerCombatCoveredPathDebugData()
{
    AutoRegisterCombatObject_CombatCoveredPathDebugData_ctor(registerCombatCoveredPathDebugData);
    atexit_atonexit(atexit_registerCombatCoveredPathDebugData);
}
}   // namespace ns_init_registerCombatCoveredPathDebugData

// @f4 0x142a725b0  game/ai/combat/CombatCoveredPath.cpp:81
namespace ns_init_registerCombatPath_Covered_None {
extern unsigned char registerCombatPath_Covered_None[];
void AutoRegisterCombatObject_ctor_CombatPathRequestCovered(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatPath_Covered_None();

void init_registerCombatPath_Covered_None()
{
    AutoRegisterCombatObject_ctor_CombatPathRequestCovered(registerCombatPath_Covered_None);
    atexit_atonexit(atexit_registerCombatPath_Covered_None);
}
}   // namespace ns_init_registerCombatPath_Covered_None

// @f4 0x142a725d0  game/ai/combat/CombatCoveredPath.cpp:84
namespace ns_init_usCoveredPathShapeIDConst {
extern unsigned short usCoveredPathShapeIDConst;
unsigned short CombatObjectBase_GenerateClassType(const char*);

void init_usCoveredPathShapeIDConst()
{
    usCoveredPathShapeIDConst = CombatObjectBase_GenerateClassType("Covered Path Shape");
}
}   // namespace ns_init_usCoveredPathShapeIDConst

// @f4 0x142a725f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatCoveredPath {
extern float fBS2HkScaleSC_CombatCoveredPath;
extern float vBS2HkScaleSC_CombatCoveredPath;
extern float vBS2HkScaleSC_m128_f32_1_CombatCoveredPath;
extern float vBS2HkScaleSC_m128_f32_2_CombatCoveredPath;

void init_bhkConvert_vBS2HkScaleSC_CombatCoveredPath()
{
	vBS2HkScaleSC_CombatCoveredPath = fBS2HkScaleSC_CombatCoveredPath;
	vBS2HkScaleSC_m128_f32_1_CombatCoveredPath = fBS2HkScaleSC_CombatCoveredPath;
	vBS2HkScaleSC_m128_f32_2_CombatCoveredPath = fBS2HkScaleSC_CombatCoveredPath;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatCoveredPath

// @f4 0x142a72620  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatCoveredPath {
extern float fHk2BSScaleSC_CombatCoveredPath;
extern float vHk2BSScaleSC_CombatCoveredPath;
extern float vHk2BSScaleSC_m128_f32_1_CombatCoveredPath;
extern float vHk2BSScaleSC_m128_f32_2_CombatCoveredPath;

void init_bhkConvert_vHk2BSScaleSC_CombatCoveredPath()
{
	vHk2BSScaleSC_CombatCoveredPath = fHk2BSScaleSC_CombatCoveredPath;
	vHk2BSScaleSC_m128_f32_1_CombatCoveredPath = fHk2BSScaleSC_CombatCoveredPath;
	vHk2BSScaleSC_m128_f32_2_CombatCoveredPath = fHk2BSScaleSC_CombatCoveredPath;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatCoveredPath

// @f4 0x142bc59d0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bc5a30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoveredPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoveredPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoveredPath

// @f4 0x142bc5a40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoveredPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoveredPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoveredPath

// @f4 0x142bc5a50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoveredPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoveredPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoveredPath

// @f4 0x142bc5a60
namespace ns_atexit_autoRegisterCombatPathingRequestCovered {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterCombatPathingRequestCovered;

void atexit_autoRegisterCombatPathingRequestCovered()
{
    autoRegisterCombatPathingRequestCovered = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestCovered

// @f4 0x142bc5a70
namespace ns_atexit_autoRegisterCombatPathingRequestCoveredBuilder {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterCombatPathingRequestCoveredBuilder;

void atexit_autoRegisterCombatPathingRequestCoveredBuilder()
{
    autoRegisterCombatPathingRequestCoveredBuilder = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestCoveredBuilder

// @f4 0x142bc5a80
namespace ns_atexit_registerCombatCoveredPathDebugData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCoveredPathDebugData;

void atexit_registerCombatCoveredPathDebugData()
{
    registerCombatCoveredPathDebugData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCoveredPathDebugData

// @f4 0x142bc5a90
namespace ns_atexit_registerCombatPath_Covered_None {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatPath_Covered_None;

void atexit_registerCombatPath_Covered_None()
{
    registerCombatPath_Covered_None = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPath_Covered_None
