// Functions of game/ai/combat/CombatPathingPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include "MemoryManager.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/BSPathingLockData.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "enums/BSContainer.h"

// @f4 0x1411ec530  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatPathingPolicy_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathingPolicy_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatPathingPolicy_lambda_3917b636_operator_call

// @f4 0x1411ec580  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPathingPolicy_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1411ec610  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatPathingPolicy_lambda_50e2a419_operator_call {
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

uint32_t CombatPathingPolicy_lambda_50e2a419_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatPathingPolicy_lambda_50e2a419_operator_call

// @f4 0x1411ec680  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatPathingPolicy_lambda_c5a75d2a_operator_call {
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

uint32_t CombatPathingPolicy_lambda_c5a75d2a_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatPathingPolicy_lambda_c5a75d2a_operator_call

// @f4 0x1411ec6f0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatPathingPolicy_lambda_9decd87b_operator_call {
typedef bool (*CombatPathingPolicy_lambda_9decd87b_operator_call_Test)(unsigned char* item, unsigned char* other);

extern CombatPathingPolicy_lambda_9decd87b_operator_call_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int CombatPathingPolicy_lambda_9decd87b_operator_call(unsigned char** owner, unsigned char* arShape)
{
    if (arShape[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape[2]][other[2]](arShape, other);
        if (result != (unsigned char)(arShape[3] & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatPathingPolicy_lambda_9decd87b_operator_call

// @f4 0x1411ec750  game/ai/combat/CombatPathingPolicy.cpp:35
extern float real_42800000;

extern "C" void FindTriangleForLocationTraversableFilter_ctor(void* filter, uint8_t flags, float height, float radius);
extern "C" bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(void* location, void* filter);
extern "C" bool BSPathingLocation_GetFastNavMeshTriLocation(const void* location, void* result);

struct BSFastNavmeshTriLocation {
    uint64_t tri;
    uint16_t flags;
    uint8_t pad0A[6];
    float position[3];
};

struct FindTriangleForLocationTraversableFilter {
    uint8_t data[0x20];
};

struct CombatPathingRequest {
    uint8_t data[0xdc];
    uint8_t flagsByte;
    uint8_t padDD[0x23];
};


class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    void SetupGoal(CombatPathingRequest* apRequest);
    BSFastNavmeshTriLocation Goal;
};

// src: PC_PDB_2019 0x1411ec750
void CombatPathingGoalPolicyLocation::SetupGoal(CombatPathingRequest* apRequest)
{
    FindTriangleForLocationTraversableFilter filter;
    FindTriangleForLocationTraversableFilter_ctor(&filter, apRequest->flagsByte, 0.0f, real_42800000);

    void* location = reinterpret_cast<uint8_t*>(apRequest) + 0x58;
    if (!BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(location, &filter) || !BSPathingLocation_GetFastNavMeshTriLocation(location, &Goal)) {
        float x = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 0);
        float y = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 4);
        float z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 8);
        Goal.tri = 0;
        Goal.flags = 0xffff;
        Goal.position[0] = x;
        Goal.position[1] = y;
        Goal.position[2] = z;
    }
}

// @f4 0x1411ec7e0  game/ai/combat/CombatPathingPolicy.cpp:49
namespace ns_CombatPathingGoalPolicyStandard_Setup {
struct CombatPathingGoalPolicyStandard_Setup_Part
{
    uint8_t data[8];
};

void BSPathingLocation_GetFastNavMeshTriLocation(CombatPathingGoalPolicyStandard_Setup_Part* source, void* destination);

struct CombatPathingGoalPolicyStandard_Setup_Shared
{
    uint8_t            unk00[0x80];
    CombatPathingGoalPolicyStandard_Setup_Part part; // 0x80
};

struct CombatNavmeshSearch
{
    uint8_t               unk000[0x168];
    CombatPathingGoalPolicyStandard_Setup_Shared* pBuilder; // 0x168
};

// Reasoned: a view bound to an owner; copies the owner's shared part into itself.
struct CombatPathingGoalPolicyStandard
{
    void CombatPathingGoalPolicyStandard_Setup(CombatNavmeshSearch* owner);

    CombatNavmeshSearch* pSearch; // 0x00
    uint8_t              data[8]; // 0x08
};

void CombatPathingGoalPolicyStandard::CombatPathingGoalPolicyStandard_Setup(CombatNavmeshSearch* apSearch)
{
    pSearch = apSearch;
    BSPathingLocation_GetFastNavMeshTriLocation(&apSearch->pBuilder->part, data);
}
}   // namespace ns_CombatPathingGoalPolicyStandard_Setup

// @f4 0x1411ec800  game/ai/combat/CombatPathingPolicy.cpp:187
namespace ns_CombatPathingSearchPolicyStandard_CanCrossEdge {
class BSNavmesh;
class CombatPathingRequest;

// The kind of record an edge's extra information entry carries.
// 1 and 2 are the two directions of a one-way ledge edge: a backward search blocks the other direction.
enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_NONE = -1,
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE_UP = 1,
    EDGE_EXTRA_INFO_LEDGE_DOWN = 2,
};

// The flags of a navmesh triangle (BSNavmeshTriangle::usTriangleFlags).
enum BSNavmeshTriangleFlags
{
    NAVMESH_TRIANGLE_NO_LARGE_ACTOR = 0x01,
    NAVMESH_TRIANGLE_SWIM_WATER = 0x04,
    NAVMESH_TRIANGLE_DOOR = 0x08,
    NAVMESH_TRIANGLE_FLOAT_WATER = 0x10,
};

struct BSNavmeshTriangle
{
    unsigned short usVertex[3];        // 0x00
    unsigned short usEdgeExtraInfo[3]; // 0x06
    unsigned int fHeight;                // 0x0c
    unsigned int uiDoorEdges;          // 0x10
    unsigned short usTriangleFlags;    // 0x14
    unsigned short unk16;              // 0x16
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;       // 0x00
    unsigned short usTriangle; // 0x08
    unsigned short unk0A;      // 0x0a
    unsigned int unk0C;        // 0x0c
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex; // 0x10
};

class BSNavmesh
{
public:
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);

    void* unk00;                   // 0x00
    void* unk08;                   // 0x08
    void* Vertices_pBuffer;                   // 0x10
    void* unk18;                   // 0x18
    void* unk20;                   // 0x20
    BSNavmeshTriangle* pTriangles; // 0x28
};

namespace BSPathingLockDataUtils
{
    bool CanActorOpenClosedDoorsOnNavmeshTriangle(BSNavmesh& arNavmesh, unsigned short ausTriangle,
                                                  const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& arspLockData,
                                                  float& arfCost);
}

template<> class BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLockData* pPtr; // 0x0
};

class BSPathingAvoidNodeArray;
class CombatPathingRequest
{
public:
    void* unk00;     // 0x00
    void* unk08;     // 0x08
    void* unk10;     // 0x10
    void* unk18;     // 0x18
    BSNavmeshInfo* Start_Location_pNavMesh;     // 0x20
    void* Start_Location_pNavMeshes;     // 0x28
    BSPathingCell* Start_Location_spCell_pPtr;     // 0x30
    void* unk38;     // 0x38
    void* unk40;     // 0x40
    void* unk48;     // 0x48
    void* unk50;     // 0x50
    void* unk58;     // 0x58
    void* unk60;     // 0x60
    BSNavmeshInfo* Goal_Location_pNavMesh;     // 0x68
    void* Goal_Location_pNavMeshes;     // 0x70
    BSPathingCell* Goal_Location_spCell_pPtr;     // 0x78
    void* unk80;     // 0x80
    void* unk88;     // 0x88
    void* unk90;     // 0x90
    BSPathingAvoidNodeArray* Restrictions_spAvoidNodeArray_m_pObject;     // 0x98
    void* unkA0;     // 0xa0
    void* unkA8;     // 0xa8
    void* unkB0;     // 0xb0
    void* unkB8;     // 0xb8
    void* unkC0;     // 0xc0
    void* unkC8;     // 0xc8
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData; // 0xd0
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle& arStartEdge, const BSFastNavmeshEdgeHandle& arEndEdge) const;

    CombatPathingRequest* pRequest; // 0x08
    bool bBackwardSearch;           // 0x10
    bool bLargeActor;               // 0x11
    bool bCanWalk;                  // 0x12
    bool bCanSwim;                  // 0x13
    bool bCanFloat;                 // 0x14
};

// Checks the destination triangle's traversal flags and, for a door triangle, whether the actor can open it.
// Q14: an inlined static helper with the four flag checks in a single `||` chain places the shared `return false`
// block after the walk check and lets the edge check jump forward to it.
static inline bool CanCrossTriangle(const CombatPathingSearchPolicyStandard& arPolicy, const BSFastNavmeshEdgeHandle& arEndEdge, float& arfIgnore)
{
    const BSNavmeshTriangle& rTriangle = arEndEdge.pNavMesh->pTriangles[arEndEdge.usTriangle];
    if ((arPolicy.bLargeActor && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_NO_LARGE_ACTOR)) ||
        (!arPolicy.bCanSwim && !arPolicy.bCanFloat && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_SWIM_WATER)) ||
        (!arPolicy.bCanFloat && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_FLOAT_WATER)) ||
        (!arPolicy.bCanWalk && !(rTriangle.usTriangleFlags & (NAVMESH_TRIANGLE_SWIM_WATER | NAVMESH_TRIANGLE_FLOAT_WATER))))
        return false;
    if (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_DOOR)
    {
        if (!arPolicy.pRequest)
            return false;
        return BSPathingLockDataUtils::CanActorOpenClosedDoorsOnNavmeshTriangle(*arEndEdge.pNavMesh, arEndEdge.usTriangle, arPolicy.pRequest->spLockData, arfIgnore);
    }
    return true;
}

// src: PC_PDB_2019 0x1411ec800
bool CombatPathingSearchPolicyStandard::CanCrossEdge(const BSFastNavmeshEdgeHandle& arStartEdge, const BSFastNavmeshEdgeHandle& arEndEdge) const
{
    float fignore = 0.0f;
    // A one-way edge may only be crossed in the direction of the search.
    // Q14: widening GetEdgeType's return value through a 64-bit integer keeps the call result in edx
    // and allocates eax to the ternary expression (`mov edx, eax; xor eax, eax; ...; cmp edx, eax`).
    const long long iEdgeType = static_cast<long long>(BSNavmesh::GetEdgeType(arStartEdge));
    if (static_cast<EDGE_EXTRA_INFO_TYPE>(iEdgeType) == (bBackwardSearch ? EDGE_EXTRA_INFO_LEDGE_DOWN : EDGE_EXTRA_INFO_LEDGE_UP))
        return false;
    return CanCrossTriangle(*this, arEndEdge, fignore);
}
}   // namespace ns_CombatPathingSearchPolicyStandard_CanCrossEdge

// @f4 0x1411ecd60  game/ai/combat/CombatPathingPolicy.cpp:63
namespace ns_CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch {
// src: reasoned (flags at 0xDC)
struct CombatPathingRequest
{
    uint8_t unk000[0xDC];
    bool    flag0 : 1; // 0xDC
    bool    flag1 : 1;
    bool    flag2 : 1;
    bool    flag3 : 1;
};

// src: reasoned
struct CombatNavmeshSearch
{
    uint8_t         unk000[0x170];
    CombatPathingRequest* data; // 0x170
};

bool BSPathingRequest_GetLargeCreature(CombatPathingRequest* data);

// src: reasoned
struct CombatPathingSearchPolicyStandard
{
    void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(CombatNavmeshSearch* source);

    CombatNavmeshSearch* pSearch; // 0x00
    CombatPathingRequest*   data;   // 0x08
    uint8_t           bBackwardSearch;
    bool              valid;  // 0x11
    bool              flag0;  // 0x12
    bool              flag1;  // 0x13
    bool              flag3;  // 0x14
};

// Captures the source, its data and the data's flags.
void CombatPathingSearchPolicyStandard::CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(CombatNavmeshSearch* apSearch)
{
    pSearch = apSearch;
    data = apSearch->data;
    valid = BSPathingRequest_GetLargeCreature(data);
    flag0 = data->flag0;
    flag1 = data->flag1;
    flag3 = data->flag3;
}
}   // namespace ns_CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch

// @f4 0x1411ecdc0  game/ai/combat/CombatPathingPolicy.cpp:72
namespace ns_CombatPathingSearchPolicyStandard_Setup_CombatPathingRequest {
uint64_t BSPathingRequest_GetLargeCreature(uint64_t);

void CombatPathingSearchPolicyStandard_Setup_CombatPathingRequest(uint64_t self, uint64_t apRequest)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apRequest;
    const uint64_t callResult1 = BSPathingRequest_GetLargeCreature(apRequest);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint8_t*>(self + 0x11) = static_cast<uint8_t>(callResult1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(self + 0x12) = (static_cast<uint8_t>(static_cast<uint32_t>(value5)) & 1);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(self + 0x13) = ((static_cast<uint8_t>(static_cast<uint32_t>(value7)) >> 1) & 1);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(self + 0x14) = ((static_cast<uint8_t>(static_cast<uint32_t>(value9)) >> 3) & 1);
}
}   // namespace ns_CombatPathingSearchPolicyStandard_Setup_CombatPathingRequest

// @f4 0x1411ece20  game/ai/combat/CombatPathingPolicy.cpp:83
// Actor queried for its combat state; the ninety-first virtual function is one of the queries.
class Actor
{
public:
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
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
    virtual void Slot50();
    virtual void Slot51();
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot76();
    virtual void Slot77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual bool IsInCombatState();
};

bool Actor_UsesLargeActorPathing(Actor* actor);
bool Actor_DoesWalk(Actor* actor);
bool Actor_FightsInWater(Actor* actor);

// Cached state flags of an actor.
struct ActorStateSnapshot
{
    uint8_t pad00[0x11];
    bool flag11;  // 0x11
    bool flag12;  // 0x12
    bool flag13;  // 0x13
    bool flag14;  // 0x14

    void CombatPathingSearchPolicyStandard_Setup_Actor(Actor* actor);
};

// Records the actor's state flags, if there is an actor.
void ActorStateSnapshot::CombatPathingSearchPolicyStandard_Setup_Actor(Actor* actor)
{
    if (actor)
    {
        flag11 = Actor_UsesLargeActorPathing(actor);
        flag12 = Actor_DoesWalk(actor);
        flag13 = Actor_FightsInWater(actor);
        flag14 = actor->IsInCombatState();
    }
}

// @f4 0x1411ecfc0  game/ai/combat/CombatPathingPolicy.cpp:231
// Stand-in types for the objects this routine touches.  It takes a ref-counted
// resource from a local resolver object, records it on the owner and streams a
// fixed identifier from the owner to a sink.
struct ResultObj;

// vtable of the ref-counted value returned by the local resolver
struct ResultVtbl {
    void (*destroy)(ResultObj* self, int flag);
};

struct ResultObj {
    ResultVtbl* vtbl;
    volatile long refCount;
};

struct ResolverObj;

struct ResolverVtbl {
    void (*slot0)();
    void (*slot1)();
    void (*slot2)();
    void (*slot3)();
    void (*slot4)();
    void (*slot5)();
    void (*slot6)();
    void (*slot7)();
    void (*slot8)();
    void (*slot9)();
    void (*slot10)();
    void (*slot11)();
    void (*slot12)();
    void (*get)(ResolverObj* self, ResultObj** out);
};

struct ResolverObj {
    ResolverVtbl* vtbl;
    char reserved[8];
};

// owner object passed in rcx
struct OwnerObj {
    void* unused0;
    ResultObj* result;
    char identifier[5];
};

struct SinkObj;

void PathingStreamLoadGame_ctor(ResolverObj* resolver);
void PathingStreamLoadGame_dtor(ResolverObj* resolver);
void BGSLoadGameBuffer_LoadDataEndian(SinkObj* sink, const char* data, int length, int flags);

// CombatPathingSearchPolicyStandard_LoadGame
void CombatPathingSearchPolicyStandard_LoadGame(OwnerObj* owner, SinkObj* sink)
{
    ResolverObj resolver;
    PathingStreamLoadGame_ctor(&resolver);

    ResultObj* result = nullptr;
    resolver.vtbl->get(&resolver, &result);
    owner->result = result;

    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[0], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[1], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[2], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[3], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[4], 1, 1);

    ResultObj* held = result;
    if (held != nullptr) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            held->vtbl->destroy(held, 1);
    }

    PathingStreamLoadGame_dtor(&resolver);
}

// @f4 0x1411ed0b0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathingPolicy_lambda_9da8b514_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1411ed130  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatPathingPolicy_lambda_38e1c352_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathingPolicy_lambda_38e1c352_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatPathingPolicy_lambda_38e1c352_operator_call

// @f4 0x1411ed1c0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatPathingPolicy_lambda_05016cf5_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1411ed1e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPathingPolicy_lambda_05016cf5_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CombatPathingPolicy_lambda_05016cf5_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatPathingPolicy_lambda_05016cf5_helper_func_cdecl

// @f4 0x1411ed230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPathingPolicy_lambda_3518bb8d_operator_call {
extern "C" char *BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void *table, void *form);

struct FormStub
{
    void *vtable;
    unsigned int unk08;
    volatile unsigned int flags;   // +0x0c: a volatile member of the type, not a volatile local
};

// src: reasoned name - tests a form's flag bits and, for two of them, records the form in the shared table
bool RecordFormInFlagRange(void *self, FormStub **aHandle)
{
    FormStub *form = *aHandle;
    char *table = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    unsigned int bits = form->flags & 0x70000000;

    if (bits == 0x10000000 || bits == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(table + 0x100, form);
        (void)form->flags;
    }

    return true;
}
}   // namespace ns_CombatPathingPolicy_lambda_3518bb8d_operator_call

// @f4 0x1411ed280  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPathingPolicy_lambda_3518bb8d_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x142ac0580  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingPolicy

// @f4 0x142ac05b0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPathingPolicy()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac05c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy

// @f4 0x142ac05d0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy);
}

// @f4 0x142ac05e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy

// @f4 0x142ac05f0  bscore/bscoremath.h:47
extern float DEG_1_CombatPathingPolicy;
extern float real_41700000;
extern float DEG_15_CombatPathingPolicy;

void init_DEG_15_CombatPathingPolicy()
{
	DEG_15_CombatPathingPolicy = real_41700000 * DEG_1_CombatPathingPolicy;
}

// @f4 0x142ac0610  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatPathingPolicy {
extern float DEG_TO_RAD_CombatPathingPolicy;
extern float DEG_1_CombatPathingPolicy;

void init_DEG_1_CombatPathingPolicy()
{
    DEG_1_CombatPathingPolicy = DEG_TO_RAD_CombatPathingPolicy;
}
}   // namespace ns_init_DEG_1_CombatPathingPolicy

// @f4 0x142ac0630  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatPathingPolicy[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatPathingPolicy()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatPathingPolicy, 0);
}

// @f4 0x142ac0640  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathingPolicy {
extern float fHk2BSScaleSC_CombatPathingPolicy;
extern float fBS2HkScaleSC_CombatPathingPolicy;

float init_bhkConvert_fBS2HkScaleSC_CombatPathingPolicy()
{
    fBS2HkScaleSC_CombatPathingPolicy = 1.0f / fHk2BSScaleSC_CombatPathingPolicy;
    return 1.0f / fHk2BSScaleSC_CombatPathingPolicy;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathingPolicy

// @f4 0x142ac0660  bspathfinding/MovementDefines.h:247
extern float DEG_15_CombatPathingPolicy;
extern float fMaxAngleToConsiderForwardC_CombatPathingPolicy;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathingPolicy()
{
    fMaxAngleToConsiderForwardC_CombatPathingPolicy = DEG_15_CombatPathingPolicy;
}

// @f4 0x142ac0680  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathingPolicy {
extern float DEG_1_CombatPathingPolicy;
extern float fSmallAngleS_CombatPathingPolicy;

void init_Movement_Constants_fSmallAngleS_CombatPathingPolicy()
{
    fSmallAngleS_CombatPathingPolicy = DEG_1_CombatPathingPolicy;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathingPolicy

// @f4 0x142ac06a0  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatPathingPolicy;
extern float fSmallAngleSpeedS_CombatPathingPolicy;

void init_Movement_Constants_fSmallAngleSpeedS_CombatPathingPolicy()
{
    fSmallAngleSpeedS_CombatPathingPolicy = DEG_1_CombatPathingPolicy;
}

// @f4 0x142ac06c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathingPolicy {
extern float fBS2HkScaleSC_CombatPathingPolicy;
extern float vBS2HkScaleSC_CombatPathingPolicy;
extern float vBS2HkScaleSC_m128_f32_1_CombatPathingPolicy;
extern float vBS2HkScaleSC_m128_f32_2_CombatPathingPolicy;

void init_bhkConvert_vBS2HkScaleSC_CombatPathingPolicy()
{
	vBS2HkScaleSC_CombatPathingPolicy = fBS2HkScaleSC_CombatPathingPolicy;
	vBS2HkScaleSC_m128_f32_1_CombatPathingPolicy = fBS2HkScaleSC_CombatPathingPolicy;
	vBS2HkScaleSC_m128_f32_2_CombatPathingPolicy = fBS2HkScaleSC_CombatPathingPolicy;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathingPolicy

// @f4 0x142ac06f0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_CombatPathingPolicy;
extern float vHk2BSScaleSC_CombatPathingPolicy;
extern float vHk2BSScaleSC_m128_f32_1_CombatPathingPolicy;
extern float vHk2BSScaleSC_m128_f32_2_CombatPathingPolicy;

void init_bhkConvert_vHk2BSScaleSC_CombatPathingPolicy()
{
	vHk2BSScaleSC_CombatPathingPolicy = fHk2BSScaleSC_CombatPathingPolicy;
	vHk2BSScaleSC_m128_f32_1_CombatPathingPolicy = fHk2BSScaleSC_CombatPathingPolicy;
	vHk2BSScaleSC_m128_f32_2_CombatPathingPolicy = fHk2BSScaleSC_CombatPathingPolicy;
}

// @f4 0x142bed910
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

// @f4 0x142bed970
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingPolicy()
{
}

// @f4 0x142bed980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingPolicy

// @f4 0x142bed990
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingPolicy()
{
}
