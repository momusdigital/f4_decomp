// Functions of game/ai/combat/CombatPathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingSolution.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/ConstructedObject.h"
#include "shared/DispatchObject.h"
#include "shared/Factory.h"
#include "shared/FixedString.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefObject.h"
#include "shared/Registrant.h"
#include "BSFixedString.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatPathingRequestBuilder.h"
#include "TESForm.h"
#include "shared/ReferenceHandle.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/IBSTCreator.h"
#include "fields/CombatPathingRequest.h"
#include "fields/CombatPathingRequestAdapter.h"
#include "fields/CombatPathingRequestMultiGoal.h"
#include "fields/BGSSaveGameBuffer.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSPathingStreamWrite.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "types/CombatPathingLocationGoal.h"
#include "types/CombatPathingLocationWeightedGoal.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x1411ed3e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatPathingRequest_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathingRequest_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatPathingRequest_lambda_3917b636_operator_call

// @f4 0x1411ed430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPathingRequest_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPathingRequest_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatPathingRequest_lambda_4b841932_operator_call

// @f4 0x1411ed4b0  game/ai/combat/CombatPathingRequest.cpp:629
namespace ns_CombatPathingSearchArea_SaveGame {
struct Target;
struct CombatPathingSearchArea {
    uint8_t unk00[0x10];
    uint8_t data[8];
};

void CombatObjectT_SaveGame_CombatObject(CombatPathingSearchArea* source, Target* target);
void CombatMathUtilities_Save_ShapeCollection(Target* target, void* data);

// Applies source's data to target.
void CombatPathingSearchArea_SaveGame(CombatPathingSearchArea* source, Target* apSaveGameBuffer) {
    CombatObjectT_SaveGame_CombatObject(source, apSaveGameBuffer);
    CombatMathUtilities_Save_ShapeCollection(apSaveGameBuffer, source ? source->data : 0);
}
}   // namespace ns_CombatPathingSearchArea_SaveGame

// @f4 0x1411ed500  game/ai/combat/CombatPathingRequest.cpp:637
namespace ns_CombatPathingSearchArea_LoadGame {
class BGSLoadGameBuffer;
// The base-class stub.  src: traced callee
extern "C" void CombatObjectT_LoadGame_CombatObject(void* p);

// The path builder.  src: traced callee
extern "C" void CombatMathUtilities_Load_ShapeCollection(void* a1, void* a2);

// The pathing search area.  src: RTTI (CombatPathingSearchArea)
struct CombatPathingSearchArea {
    uint8_t m_pad000[0x10];
    uint8_t m_field10[4];   // +0x10
};

// Builds the path from the search area.  src: reasoned name
void CombatPathingSearchArea_LoadGame(CombatPathingSearchArea* self, BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(self);
    return CombatMathUtilities_Load_ShapeCollection(apLoadGameBuffer, self ? (char*)self + 0x10 : (char*)0);
}
}   // namespace ns_CombatPathingSearchArea_LoadGame

// @f4 0x1411ed550  game/ai/combat/CombatPathingRequest.cpp:44
namespace ns_CombatPathingSearchArea_GetObjectType {
extern uint32_t CombatPathingSearchArea_GetClassType_local_static_guard, CombatPathingSearchArea_GetClassType_uiclassType;
extern const char str_CombatPathingSearchArea[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingSearchArea; caches the registered type ID.
uint32_t CombatPathingSearchArea_GetObjectType() {
    if (!(CombatPathingSearchArea_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchArea_GetClassType_local_static_guard |= 1;
        return CombatPathingSearchArea_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathingSearchArea);
    }
    return CombatPathingSearchArea_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchArea_GetObjectType

// @f4 0x1411ed5a0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatPathingRequest_lambda_3f9052bf_operator_call {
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

uint32_t CombatPathingRequest_lambda_3f9052bf_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatPathingRequest_lambda_3f9052bf_operator_call

// @f4 0x1411ed610  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatPathingRequest_lambda_3763d2dd_operator_call {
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

uint32_t CombatPathingRequest_lambda_3763d2dd_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatPathingRequest_lambda_3763d2dd_operator_call

// @f4 0x1411ed680  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatPathingRequest_lambda_1856b3b6_operator_call {
struct Node
{
    char pad00[2];
    uint8_t kind;       // 0x02
    uint8_t flags;      // 0x03
};

typedef bool (*Handler)(Node* node, Node* other);

extern Handler** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct Holder
{
    Node* node;

    int CombatPathingRequest_lambda_1856b3b6_operator_call(Node* other);
};

int Holder::CombatPathingRequest_lambda_1856b3b6_operator_call(Node* arShape)
{
    if (arShape->flags & 0x80)
    {
        Node* mine = node;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->kind][mine->kind](arShape, mine);
        if (result != (bool)(arShape->flags & 1))
            return false;
    }
    return true;
}
}   // namespace ns_CombatPathingRequest_lambda_1856b3b6_operator_call

// @f4 0x1411ed6e0  game/ai/combat/CombatPathingRequest.cpp:93
namespace ns_CombatPathingRequest_ctor {
struct CombatPathingRequest
{
	void** pVtable;
	char pad08[0x138];
	volatile unsigned __int64 u140;
	volatile unsigned int u148;
	volatile unsigned int u14c;
	volatile unsigned int u150;
	char pad154[0x4];
	volatile unsigned __int64 u158;
	volatile unsigned __int64 u160;
};
extern void* CombatPathingRequest_vftable[];
void BSPathingRequest_ctor(CombatPathingRequest* apThis);

CombatPathingRequest* CombatPathingRequest_ctor(CombatPathingRequest* apThis)
{
	BSPathingRequest_ctor(apThis);
	apThis->pVtable = CombatPathingRequest_vftable;
	apThis->u140 = 0;
	apThis->u148 = 0;
	apThis->u14c = 0x7f7fffff;
	apThis->u150 = 0x7f7fffff;
	apThis->u158 = 0;
	apThis->u160 = 0;
	return apThis;
}
}   // namespace ns_CombatPathingRequest_ctor

// @f4 0x1411ed740  game/ai/combat/CombatPathingRequest.cpp:102
namespace ns_CombatPathingRequest_dtor {
struct CombatPathingRequest;
struct BSPathingSolution;
struct CombatPathingSearchArea;

struct CombatPathingRequest
{
    void* m0; // +0x0
    uint8_t pad8[0x150];
    CombatPathingSearchArea* spSearchArea; // +0x158
    BSPathingSolution* spUpdatingPath; // +0x160
};

struct BSPathingSolution
{
    int uiRefCount; // +0x0
};

struct CombatPathingSearchArea
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char CombatPathingRequest_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingSolution_dtor(void*);
void BSPathingRequest_dtor(CombatPathingRequest*);

void CombatPathingRequest_dtor(CombatPathingRequest* apArg1)
{
    BSPathingSolution* value = apArg1->spUpdatingPath;
    apArg1->m0 = CombatPathingRequest_vftable;
    if (value != 0)
    {
        long count0 = _InterlockedDecrement((long*)&value->uiRefCount);
        if (count0 == 0)
        {
            BSPathingSolution_dtor(value);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
    if (apArg1->spSearchArea != 0)
    {
        CombatPathingSearchArea* value5 = apArg1->spSearchArea;
        if (_InterlockedDecrement((long*)&apArg1->spSearchArea->m_uiRefCount) == 0)
        {
            value5->DeleteThis();
        }
    }
    BSPathingRequest_dtor(apArg1);
}
}   // namespace ns_CombatPathingRequest_dtor

// @f4 0x1411eda30  game/ai/combat/CombatPathingRequest.cpp:182
namespace ns_CombatPathingRequest_SetupSearch {
class CombatPathingRequest;

bool CombatPathingRequest_SetupSearch(const CombatPathingRequest*)
{
    return true;
}
}   // namespace ns_CombatPathingRequest_SetupSearch

// @f4 0x1411eda40  game/ai/combat/CombatPathingRequest.cpp:35
namespace ns_CombatPathingRequest_StartSearch {
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

bool CombatPathingRequest_StartSearch(const CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>*)
{
    return true;
}
}   // namespace ns_CombatPathingRequest_StartSearch

// @f4 0x1411eda50  game/ai/combat/CombatPathingRequest.cpp:36
namespace ns_CombatPathingRequest_FinishSearch {
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

bool CombatPathingRequest_FinishSearch(const CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>*)
{
    return true;
}
}   // namespace ns_CombatPathingRequest_FinishSearch

// @f4 0x1411eda60  game/ai/combat/CombatPathingRequest.cpp:194
namespace ns_CombatPathingRequest_FinishedPath {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct CombatPathingRequest {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58[0x2a];
    uint8_t Goal_Location_uiFlags;
    uint8_t Goal_Location_uiClientData;
    uint8_t unk84;
};

struct Source {
    uint8_t unk00[0x90];
    Entry* entries;
    uint8_t unk98[0x8];
    uint32_t count;
    uint8_t unkA4[0x4];
    uint32_t lastIndex;
};

void BSPathingLocation_operator_assign(void* target, Entry* entry);

void CombatPathingRequest_FinishedPath(CombatPathingRequest* owner, Source** arspPath)
{
    if ((owner->Goal_Location_uiFlags & 2) <= 0)
    {
        return;
    }
    Source* src = *arspPath;
    Entry* entry;
    if (src->count == 0)
    {
        entry = 0;
    }
    else
    {
        entry = &src->entries[src->count - 1];
    }
    uint8_t saved = owner->Goal_Location_uiClientData;
    BSPathingLocation_operator_assign(&owner->unk58, entry);
    owner->Goal_Location_uiClientData = saved;
}
}   // namespace ns_CombatPathingRequest_FinishedPath

// @f4 0x1411edad0  game/ai/combat/CombatPathingRequest.cpp:211
namespace ns_CombatPathingRequest_FinishedSearch {
class CombatPathingRequest;

void CombatPathingRequest_FinishedSearch(CombatPathingRequest*)
{
}
}   // namespace ns_CombatPathingRequest_FinishedSearch

// @f4 0x1411edae0  game/ai/combat/CombatPathingRequest.cpp:231
namespace ns_CombatPathingRequest_FinishedBuilding {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class BSPathingSolution;
struct CombatPathingRequest {
    uint8_t unk00[0x144];
    uint32_t Flags;
    uint8_t unk148[0x18];
    BSPathingSolution* spUpdatingPath;
};

struct RefCounted {
    volatile long refCount;
};

extern "C" void CombatPathingRequest_FinishedBuilding(CombatPathingRequest* self, CombatPathBuilder* apPathBuilder)
{
    self->Flags |= 1U;
    if (apPathBuilder == nullptr || *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apPathBuilder) + 0x48) != 5) {
        self->Flags |= 2U;
    }
    void* rbx = self->spUpdatingPath;
    if (rbx != nullptr) {
        self->spUpdatingPath = nullptr;
        RefCounted* rc = static_cast<RefCounted*>(rbx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSPathingSolution_dtor(rbx);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
}
}   // namespace ns_CombatPathingRequest_FinishedBuilding

// @f4 0x1411edb70  game/ai/combat/CombatPathingRequest.cpp:141
namespace ns_CombatPathingRequest_AddAvoidNode {
extern "C" long _InterlockedIncrement(long volatile* value);

struct MemoryManager;
struct BSPathingAvoidNodeArray;
struct SoundDefArrayBase;

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;

extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t flags, uint32_t align);
extern "C" void* BSTArrayHeapAllocator_ctor(void* array);
extern "C" void* BSTArrayBase_ctor(void* array);
extern "C" void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(BSPathingAvoidNodeArray* object);
extern "C" void* BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_Add_BGSProcedureStayAway(BSPathingAvoidNodeArray* array, void* item);

// The base of the reference-counted array; its zero-initializer is a shared helper.
struct SoundDefArrayBase {
    uint32_t size;           // +0x00
};

// The reference-counted array of automatic weapon sound definitions.  src: reasoned name
struct BSPathingAvoidNodeArray {
    void* pBuffer;              // +0x00
    uint32_t iAllocSize;       // +0x08
    uint32_t unk0c;          // +0x0c
    SoundDefArrayBase base;  // +0x10
    uint32_t unk14;          // +0x14
    long m_uiRefCount;           // +0x18
    uint32_t unk1c;          // +0x1c
};

// The owner keeps the array behind a reference-counted slot.  src: reasoned name
struct CombatPathingRequest {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90;
    BSPathingAvoidNodeArray* Restrictions_spAvoidNodeArray;    // +0x98
    void* AddAvoidNode(void* item);
};

void* CombatPathingRequest::AddAvoidNode(void* arAvoidNode)
{
    BSPathingAvoidNodeArray* array = Restrictions_spAvoidNodeArray;
    if (!array) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSPathingAvoidNodeArray), 0, 0);
        BSPathingAvoidNodeArray* fresh;
        if (memory) {
            fresh = (BSPathingAvoidNodeArray*)memory;
            BSTArrayHeapAllocator_ctor(fresh);
            BSTArrayBase_ctor(&fresh->base);
            fresh->m_uiRefCount = 0;
            _InterlockedIncrement(&fresh->m_uiRefCount);
        } else {
            fresh = 0;
        }
        array = fresh;

        BSPathingAvoidNodeArray* previous = Restrictions_spAvoidNodeArray;
        if (previous != array) {
            if (array)
                _InterlockedIncrement(&array->m_uiRefCount);
            Restrictions_spAvoidNodeArray = array;
            if (previous)
                BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(previous);
        }
        if (array)
            BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(array);
    }
    return BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_Add_BGSProcedureStayAway(array, arAvoidNode);
}
}   // namespace ns_CombatPathingRequest_AddAvoidNode

// @f4 0x1411edc50  game/ai/combat/CombatPathingRequest.cpp:174
class PathValueContext;

class PathValueSource {
public:
    virtual ~PathValueSource();
    virtual float GetValue() const;
};

extern const float real_3f800000;

// src: reasoned name from forwarding the value query or returning the default.
float QueryPathValueOrDefault(const PathValueContext* context)
{
    PathValueSource* source = *reinterpret_cast<PathValueSource* const*>(
        reinterpret_cast<const unsigned char*>(context) + 0x100);
    if (source) {
        return source->GetValue();
    }
    return real_3f800000;
}

// @f4 0x1411edc80  game/ai/combat/CombatPathingRequest.cpp:329
namespace ns_CombatPathingRequest_CopyTo {
// src: PC_PDB_2019 0x1411edc80 (declaration types; members are read and written at byte offsets)

uint8_t* BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(uint8_t*, uint8_t*);
uint8_t* CombatPathingSearchArea_Clone(uint8_t*);
void BSPathingRequest_CopyTo(uint8_t*, uint8_t*);

void CombatPathingRequest_CopyTo(uint8_t* self, uint8_t* apRequest)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* clone;
    uint64_t t2;
    int32_t interlockedDecrement;
    BSPathingRequest_CopyTo(self, apRequest);
    *(uint32_t*)(apRequest + 0x140) = ((fields::CombatPathingRequest *)self)->hActor_iBits;
    *(uint32_t*)(apRequest + 0x144) = *(uint32_t *)&((fields::CombatPathingRequest *)self)->Flags_Flags;
    *(uint32_t*)(apRequest + 0x14c) = *(uint32_t *)&((fields::CombatPathingRequest *)self)->fSearchRadius;
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper((apRequest + 0x160), (self + 0x160));
    t0 = *(uint64_t *)&((fields::CombatPathingRequest *)self)->spSearchArea_m_pObject;
    if ((t0 != (uint64_t)0)) {
        clone = CombatPathingSearchArea_Clone((uint8_t*)t0);
        v0 = clone;
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(apRequest + 0x158);
    if ((t2 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v1 = v0;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(apRequest + 0x158) = (uint64_t)v1;
        if ((t2 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
}
}   // namespace ns_CombatPathingRequest_CopyTo

// @f4 0x1411edd20  game/ai/combat/CombatPathingRequest.cpp:37
class CombatPathingRequestCovered;

int CombatPathingRequest_GetBuilderType(const CombatPathingRequestCovered*)
{
    return 0;
}

// @f4 0x1411edd30  game/ai/combat/CombatPathingRequest.cpp:38
namespace ns_CombatPathingRequest_CreateBuilder {
class CombatPathingRequest;

int CombatPathingRequest_CreateBuilder(const CombatPathingRequest*)
{
    return 0;
}
}   // namespace ns_CombatPathingRequest_CreateBuilder

// @f4 0x1411edd40  game/ai/combat/CombatPathingRequest.cpp:345
namespace ns_CombatPathingRequest_SetUpdatingPath {
struct CombatPathingRequest;

struct CombatPathingRequest
{
    uint8_t pad0[0x160];
    unsigned char m160; // +0x160
    void SetUpdatingPath();
};

void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void*);

void CombatPathingRequest::SetUpdatingPath()
{
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(&m160);
}
}   // namespace ns_CombatPathingRequest_SetUpdatingPath

// @f4 0x1411edd60  game/ai/combat/CombatPathingRequest.cpp:159
namespace ns_CombatPathingRequest_CheckLocationBlocked {
// src: PC_PDB_2019 0x1411edd60

namespace {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct PathingBlockTable {
    uint32_t u00;
    uint32_t countA;
    uint32_t countB;
};

struct PathingBlockManager {
    uint8_t u00[0x20];
    PathingBlockTable table;
    uint8_t u2C[0x48 - 0x2C];
    BSSpinLock lock;
};

struct CheckArgs {
    const NiPoint3* location;
    const float* radius;
};

struct CheckFunctor {
    int* result;
    CheckArgs* args;
};
}  // namespace

extern "C" {
extern PathingBlockManager* BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
void BSTScatterTableBase_ForEachImpl_lambda_e605f7e8(PathingBlockTable*, CheckFunctor*);
}

class CombatPathingRequest {
public:
    bool CheckLocationBlocked(const NiPoint3& arLocation, float afRadius);
};

bool CombatPathingRequest::CheckLocationBlocked(const NiPoint3& arLocation, float afRadius) {
    PathingBlockManager* mgr = BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
    CheckArgs args = {&arLocation, &afRadius};
    PathingBlockTable* table = &mgr->table;
    uint32_t countA = table->countA;
    int notBlocked = 1;
    if (countA != table->countB) {
        LockGuard guard(&mgr->lock);
        CheckFunctor fn = {&notBlocked, &args};
        BSTScatterTableBase_ForEachImpl_lambda_e605f7e8(table, &fn);
    }
    return notBlocked == 0;
}
}   // namespace ns_CombatPathingRequest_CheckLocationBlocked

// @f4 0x1411ede10  game/ai/combat/CombatPathingRequest.cpp:253
namespace ns_CombatPathingRequest_AddAlternatePathStart {
struct EntryCollection;

struct BSPathingStart
{
    std::aligned_storage<0x2b, 1>::type entryState;
    unsigned char mode : 2;
    unsigned char reservedFlag : 1;
    unsigned char optionEnabled : 1;
    uint32_t optionData;
    float Tangent;
};

void BSPathingRequest_AddOptionalStart(EntryCollection* collection, const BSPathingStart& entry,
                   bool useParameter, float parameter, bool optionEnabled);

void CombatPathingRequest_AddAlternatePathStart(EntryCollection* collection, const BSPathingStart& arPathStart)
{
    BSPathingRequest_AddOptionalStart(collection, arPathStart, arPathStart.mode == 1, arPathStart.Tangent, arPathStart.optionEnabled != 0);
}
}   // namespace ns_CombatPathingRequest_AddAlternatePathStart

// @f4 0x1411ede50  game/ai/combat/CombatPathingRequest.cpp:260
namespace ns_CombatPathingRequest_AddAlternatePathStarts {
class CombatPathingRequest;
struct Entry
{
    char pad00[0x2b];
    uint8_t flags;              // 0x2b
    char pad2c[4];
    float value;                // 0x30
    char pad34[4];
};

struct EntryArray
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

void BSPathingRequest_AddOptionalStart(void* self, Entry* entry, bool flag, float value, bool extra);

void CombatPathingRequest_AddAlternatePathStarts(CombatPathingRequest* self, EntryArray* arPathStartArray)
{
    Entry* it = arPathStartArray->begin();
    Entry* last = arPathStartArray->end();
    for (; it != last; ++it)
        BSPathingRequest_AddOptionalStart(self, it, (it->flags & 3) == 1, it->value, (it->flags >> 3) & 1);
}
}   // namespace ns_CombatPathingRequest_AddAlternatePathStarts

// @f4 0x1411edee0  game/ai/combat/CombatPathingRequest.cpp:270
namespace ns_CombatPathingRequest_AddSearchArea_CombatMathUtilities {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct Item {
    uint16_t type;
    uint16_t unk02;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
};

struct ItemArray {
    uint32_t capacity;  // 00, top bit set: items stored inline
    uint32_t unk04;
    Item* heapItems;    // 08
    uint32_t IsInline() const { return capacity >> 31; }
    Item* Data() { return IsInline() ? (Item*)&heapItems : heapItems; }
};

struct CombatPathingSearchArea {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t m_uiRefCount;  // 08
    uint32_t unk0c;
    ItemArray ShapeArray;    // 10
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingAvoidNodeArray;
class BSPathingLockData;
class IMovementParameters;
struct CombatPathingRequest {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    BSNavmeshInfo* Start_Location_pNavMesh;
    void* Start_Location_pNavMeshes;
    BSPathingCell* Start_Location_spCell;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    BSNavmeshInfo* Goal_Location_pNavMesh;
    void* Goal_Location_pNavMeshes;
    BSPathingCell* Goal_Location_spCell;
    void* unk080;
    void* unk088;
    void* unk090;
    BSPathingAvoidNodeArray* Restrictions_spAvoidNodeArray;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    BSPathingLockData* ActorAttributes_spLockData;
    void* unk0d8;
    void* unk0e0;
    void* ActorAvoidanceParameters_Actors_ExtendedBuffer_Core_Buffer;
    void* unk0f0;
    void* unk0f8;
    IMovementParameters* spDefaultParameters;
    void* unk108;
    void* unk110;
    void* unk118;
    void* OptionalStartArray_pBuffer;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    CombatPathingSearchArea* spSearchArea;     // 158
    void AddSearchArea(void* key, uint16_t type, bool reset);
};

CombatPathingSearchArea* CombatPathingSearchArea_ctor(void* memory) throw();
void CombatMathUtilities_ShapeCollection_RemoveShapes(ItemArray* array, uint16_t type) throw();
uint32_t BSTArray_Add_CombatMathUtilities_GenericShape(ItemArray* array, void* key) throw();

void CombatPathingRequest::AddSearchArea(void* arShape, uint16_t ausSearchAreaID, bool abAddUnique)
{
    if (!spSearchArea) {
        CombatPathingSearchArea* created = (CombatPathingSearchArea*)HeapAllocate(0x160);
        if (created)
            created = CombatPathingSearchArea_ctor(created);
        CombatPathingSearchArea* old = spSearchArea;
        if (old != created) {
            if (created)
                _InterlockedIncrement((long*)&created->m_uiRefCount);
            spSearchArea = created;
            if (old) {
                if (_InterlockedDecrement((long*)&old->m_uiRefCount) == 0)
                    old->Destroy();
            }
        }
    } else if (abAddUnique) {
        CombatMathUtilities_ShapeCollection_RemoveShapes(&spSearchArea->ShapeArray, ausSearchAreaID);
    }
    CombatPathingSearchArea* h = spSearchArea;
    uint32_t index = BSTArray_Add_CombatMathUtilities_GenericShape(&h->ShapeArray, arShape);
    Item* items = h->ShapeArray.Data();
    items[index].type = ausSearchAreaID;
}
}   // namespace ns_CombatPathingRequest_AddSearchArea_CombatMathUtilities

// @f4 0x1411ee260  game/ai/combat/CombatPathingRequest.cpp:321
struct CombatPathingRequest_RemoveSearchAreas_Part
{
    void CombatMathUtilities_ShapeCollection_RemoveShapes();
};

struct CombatPathingRequest_RemoveSearchAreas_Data
{
    uint8_t            unk00[0x10];
    CombatPathingRequest_RemoveSearchAreas_Part part; // 0x10
};

// Reasoned: forwards to the part inside the optional data at 0x158.
struct CombatPathingRequest_RemoveSearchAreas_Owner
{
    void CombatPathingRequest_RemoveSearchAreas();

    uint8_t             unk000[0x158];
    CombatPathingRequest_RemoveSearchAreas_Data* data; // 0x158
};

void CombatPathingRequest_RemoveSearchAreas_Owner::CombatPathingRequest_RemoveSearchAreas()
{
    if (data)
        data->part.CombatMathUtilities_ShapeCollection_RemoveShapes();
}

// @f4 0x1411ee280  game/ai/combat/CombatPathingRequest.cpp:353
namespace ns_CombatPathingRequest_Write {
class Arg1;
class CombatPathingRequest;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void DoWriteNumericID();
	virtual void DoWritePathingRequest();
	virtual void DoWritePathingSolution();
	virtual void DoWritePlayIdleResult();
	virtual void V15();
	virtual unsigned int GetType();
	unsigned __int64 u8;
};

class CombatPathingRequest
{

public:
	virtual void V0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual void StartSearch();
	virtual void FinishSearch();
	virtual void FinishedPath();
	virtual void FinishedSearch();
	virtual void FinishedBuilding();
	virtual void GetBuilderType();
	virtual void CreateBuilder();
	virtual void SaveGame(unsigned __int64);
};

unsigned int PathingStreamSaveGame_GetClassType();
void BSPathingRequest_Write(CombatPathingRequest*, Arg1*);

void CombatPathingRequest_Write(CombatPathingRequest* apThis, Arg1* arStream)
{
	unsigned int r0 = arStream->GetType();
	unsigned int v0 = (unsigned int)r0;
	unsigned int classType = PathingStreamSaveGame_GetClassType();
	if (v0 == (unsigned int)classType)
	{
	apThis->SaveGame(arStream->u8);
	return;
	}
	BSPathingRequest_Write(apThis, arStream);
}
}   // namespace ns_CombatPathingRequest_Write

// @f4 0x1411ee2f0  game/ai/combat/CombatPathingRequest.cpp:363
namespace ns_CombatPathingRequest_Read {
class Arg1;
class CombatPathingRequest;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void DoReadPathingRequest();
	virtual void DoReadPathingSolution();
	virtual void DoReadPlayIdleResult();
	virtual void V16();
	virtual unsigned int GetType();
	unsigned __int64 u8;
};

class CombatPathingRequest
{

public:
	virtual void V0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual void StartSearch();
	virtual void FinishSearch();
	virtual void FinishedPath();
	virtual void FinishedSearch();
	virtual void FinishedBuilding();
	virtual void GetBuilderType();
	virtual void CreateBuilder();
	virtual void SaveGame();
	virtual void LoadGame(unsigned __int64);
};

unsigned int PathingStreamLoadGame_GetClassType();
void BSPathingRequest_Read(CombatPathingRequest*, Arg1*);

void CombatPathingRequest_Read(CombatPathingRequest* apThis, Arg1* arStream)
{
	unsigned int r0 = arStream->GetType();
	unsigned int v0 = (unsigned int)r0;
	unsigned int classType = PathingStreamLoadGame_GetClassType();
	if (v0 == (unsigned int)classType)
	{
	apThis->LoadGame(arStream->u8);
	return;
	}
	BSPathingRequest_Read(apThis, arStream);
}
}   // namespace ns_CombatPathingRequest_Read

// @f4 0x1411ee360  game/ai/combat/CombatPathingRequest.cpp:373
namespace ns_CombatPathingRequest_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *, TESForm *, unsigned);
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void release() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
struct ObjectReference : TESForm {
  NiRefObject handle;
};
struct ResolvedReference {
  ObjectReference *value;
  ResolvedReference(ObjectReference *p) : value(p) {}
  void release() {
    ObjectReference *old = value;
    if (old)
      old->handle.release();
  }
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const ReferenceHandle &, ObjectReference *&);

struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[13];
    void (*writePath)(PathingStreamSaveGame *, const void *);
  } *methods;
  BGSSaveGameBuffer *buffer;
};
extern void PathingStreamSaveGame_ctor(PathingStreamSaveGame *, BGSSaveGameBuffer *);
extern void PathingStreamSaveGame_dtor(PathingStreamSaveGame *);
struct CombatObject;
extern void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer *, CombatObject *);
extern void CombatFlagsT_int_SaveGame(const void *flags, BGSSaveGameBuffer *);
extern void BSPathingRequest_Write(const void *, PathingStreamSaveGame &);

class BSPathingRequest {
public:
  virtual void Write(BSPathingStreamWrite &) const;
  char requestState[0x138];
};
class BSPathingSolution;
class CombatPathingRequest : public BSPathingRequest {
public:
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  ReferenceHandle hActor;
  unsigned Flags;
  float fTargetHeight;
  float fSearchRadius;
  float fSearchDistance;
  CombatObject *spSearchArea;
  BSPathingSolution* spUpdatingPath;
};
// src: PC_PDB_2019 0x1411ee360
void CombatPathingRequest::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
  PathingStreamSaveGame stream;
  PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
  BSPathingRequest_Write(this, stream);
  {
    ReferenceHandle handle = hActor;
    ObjectReference *ref = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, ref);
    ResolvedReference resolved(ref);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, resolved.value, 0);
    resolved.release();
  }
  CombatFlagsT_int_SaveGame(&Flags, apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&fTargetHeight, sizeof(fTargetHeight));
  apSaveGameBuffer->SaveData(&fSearchRadius, sizeof(fSearchRadius));
  apSaveGameBuffer->SaveData(&fSearchDistance, sizeof(fSearchDistance));
  CombatObjectT_Save_CombatObject(apSaveGameBuffer, spSearchArea);
  stream.methods->writePath(&stream, &spUpdatingPath);
  CombatObjectT_Save_CombatObject(apSaveGameBuffer, 0);
  PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathingRequest_SaveGame

// @f4 0x1411ee4d0  game/ai/combat/CombatPathingRequest.cpp:397
namespace ns_CombatPathingRequest_LoadGame {
class BGSLoadGameBuffer;
class BSPathingRequest;
class CombatPathingRequest;
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void *, unsigned int, unsigned int);
};
class BSPathingRequest {
public:
    virtual void Read(BSPathingStreamRead &);
};
class CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
};

bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint8_t *, uint8_t *);
void CombatFlagsT_int_LoadGame(uint8_t *, uint8_t *);

uint8_t PathingStreamLoadGame_ctor(uint8_t *, uint8_t *);
void PathingStreamLoadGame_dtor(uint8_t *);
uint8_t * CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint8_t *);

inline uint32_t decref_20(uint8_t * v1, uint8_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*v2);
    if (count == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v1 + 8))(v1);
    }
    return count;
}

// src: PC_PDB_2019 0x1411ee4d0
void CombatPathingRequest::LoadGame(BGSLoadGameBuffer * apLoadGameBuffer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apLoadGameBuffer;
    uint8_t *v1;
    uint8_t *v2;
    int64_t stream [2];

    PathingStreamLoadGame_ctor((uint8_t *)stream,a1);
    ((BSPathingRequest *)(self))->BSPathingRequest::Read(*(BSPathingStreamRead *)(stream));
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5 (a1,(uint8_t *)(self + 0x140));
    CombatFlagsT_int_LoadGame((uint8_t *)(self + 0x144),a1);
    ((BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x148), 4, 4);
    ((BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x14c), 4, 4);
    ((BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x150), 4, 4);
    v2 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(a1);
    v1 = *(uint8_t **)(self + 0x158);
    if (v1 != v2) {
        if (v2 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 8));
        }
        *(uint8_t **)(self + 0x158) = v2;
        if (v1 != (uint8_t *)0x0) {
            v2 = v1 + 8;
            decref_20(v1, v2);
        }
    }
    (*(void (**)(int64_t *, uint8_t *))(stream[0] + 0x70))(stream,self + 0x160);
    CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(a1);
    PathingStreamLoadGame_dtor((uint8_t *)stream);
    return;
}
}   // namespace ns_CombatPathingRequest_LoadGame

// @f4 0x1411ee5d0  game/ai/combat/CombatPathingRequest.cpp:39
namespace ns_CombatPathingRequestStandard_GetType {
class CombatPathingRequestStandard;
extern const char str_CombatPathingRequestStandard[];  // "CombatPathingRequestStandard"
extern unsigned CombatPathingRequestStandard_GetClassType_uiclassType;
extern unsigned CombatPathingRequestStandard_GetClassType_local_static_guard;

extern "C" void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int caseMode, int flags);

// src: PDB 1.10.155 - CombatPathingRequestStandard::GetType
unsigned int CombatPathingRequestStandard_GetType(const CombatPathingRequestStandard* self)
{
    unsigned int guard = CombatPathingRequestStandard_GetClassType_local_static_guard;
    if ((guard & 1) == 0) {
        unsigned int aiCRC = 0;
        CombatPathingRequestStandard_GetClassType_local_static_guard = guard | 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&aiCRC, str_CombatPathingRequestStandard, BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestStandard_GetClassType_uiclassType = aiCRC;
        return aiCRC;
    }
    return CombatPathingRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestStandard_GetType

// @f4 0x1411ee630  game/ai/combat/CombatPathingRequest.cpp:421
namespace ns_CombatPathingRequestAdapter_CopyTo {
// src: PC_PDB_2019 0x1411ee630 (declaration types; members are read and written at byte offsets)

uint8_t* BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(uint8_t*, uint8_t*);
uint8_t* CombatPathingSearchArea_Clone(uint8_t*);
void BSPathingRequest_CopyTo(uint8_t*, uint8_t*);

void CombatPathingRequestAdapter_CopyTo(uint8_t* self, uint8_t* apRequest)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* clone;
    uint64_t t2;
    int32_t interlockedDecrement;
    uint64_t t4;
    uint64_t t5;
    int32_t interlockedDecrement2;
    BSPathingRequest_CopyTo(self, apRequest);
    *(uint32_t*)(apRequest + 0x140) = ((fields::CombatPathingRequestAdapter *)self)->hActor_iBits;
    *(uint32_t*)(apRequest + 0x144) = *(uint32_t *)&((fields::CombatPathingRequestAdapter *)self)->Flags_Flags;
    *(uint32_t*)(apRequest + 0x14c) = *(uint32_t *)&((fields::CombatPathingRequestAdapter *)self)->fSearchRadius;
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper((apRequest + 0x160), (self + 0x160));
    t0 = *(uint64_t *)&((fields::CombatPathingRequestAdapter *)self)->spSearchArea_m_pObject;
    if ((t0 != (uint64_t)0)) {
        clone = CombatPathingSearchArea_Clone((uint8_t*)t0);
        v0 = clone;
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(apRequest + 0x158);
    if ((t2 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v1 = v0;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(apRequest + 0x158) = (uint64_t)v1;
        if ((t2 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
    t4 = *(uint64_t *)&((fields::CombatPathingRequestAdapter *)self)->spRequest_pPtr;
    t5 = *(uint64_t*)(apRequest + 0x168);
    if ((t4 != t5)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint64_t*)(apRequest + 0x168) = v2;
        if ((t5 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5)))(t5, 1);
            }
        }
    }
}
}   // namespace ns_CombatPathingRequestAdapter_CopyTo

// @f4 0x1411ee720  game/ai/combat/CombatPathingRequest.cpp:40
namespace ns_CombatPathingRequestAdapter_GetType {
extern unsigned int CombatPathingRequestAdapter_GetClassType_local_static_guard;
extern unsigned int CombatPathingRequestAdapter_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A CombatPathingRequestAdapter type object's CRC getter (it does not use the object).
struct LocalCombatPathingRequestAdapter {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "CombatPathingRequestAdapter", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int LocalCombatPathingRequestAdapter::GetTypeCRC() const
{
    if (!(CombatPathingRequestAdapter_GetClassType_local_static_guard & 1))
    {
        CombatPathingRequestAdapter_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingRequestAdapter", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestAdapter_GetClassType_uiclassType = crc;
    }
    return CombatPathingRequestAdapter_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestAdapter_GetType

// @f4 0x1411ee780  game/ai/combat/CombatPathingRequest.cpp:433
namespace ns_CombatPathingRequestAdapter_SaveGame {
class BGSSaveGameBuffer;

class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void DoWriteNumericID();
    virtual void WriteObject(void* object);
};

// Stack image of a PathingStreamSaveGame: built and torn down by its out-of-line constructor and destructor.
struct PathingStreamSaveGameData {
    const void* const* vtable;
    BGSSaveGameBuffer* buffer;
};

PathingStreamSaveGameData* PathingStreamSaveGame_ctor(PathingStreamSaveGameData* stream, BGSSaveGameBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStreamSaveGameData* stream);

class CombatPathingRequestAdapter {
public:
    void* GetRequestData() { return this + 0x168; }
    void CombatPathingRequest_SaveGame(BGSSaveGameBuffer* buffer);
    void SaveGame(BGSSaveGameBuffer* buffer);
};

// Saves the base request, then the adapted request data through a pathing stream.
void CombatPathingRequestAdapter::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) {
    CombatPathingRequest_SaveGame(apSaveGameBuffer);
    PathingStreamSaveGameData stream;
    PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
    reinterpret_cast<BSPathingStreamWrite*>(&stream)->WriteObject(GetRequestData());
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathingRequestAdapter_SaveGame

// @f4 0x1411ee7e0  game/ai/combat/CombatPathingRequest.cpp:443
namespace ns_CombatPathingRequestAdapter_LoadGame {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void CombatPathingRequest_LoadGame();
void PathingStreamLoadGame_ctor(uint64_t, uint64_t);
void PathingStreamLoadGame_dtor(uint64_t);

void CombatPathingRequestAdapter_LoadGame(int64_t self,uint64_t apLoadGameBuffer)

{
  int64_t stream [2];

  CombatPathingRequest_LoadGame();
  PathingStreamLoadGame_ctor((uint64_t)(stream),(uint64_t)(apLoadGameBuffer));
  (*reinterpret_cast<const StoredCallback1*>((stream[0] + 0x68)))((uint64_t)(stream), (uint64_t)(self + 0x168));
  PathingStreamLoadGame_dtor((uint64_t)(stream));
  return;
}
}   // namespace ns_CombatPathingRequestAdapter_LoadGame

// @f4 0x1411ee840  game/ai/combat/CombatPathingRequest.cpp:487
namespace ns_CombatPathingRequestMultiGoal_SetupSearch {
class CombatNavmeshSearch;
// CombatPathingRequestMultiGoal virtual function slot 8: unless flag bit 1 is set, marks the path state of the given
// context; always reports success.  src: RTTI (owner class)

struct PathState
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	bool marked;     // 10
};

PathState* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* a_context);

class CombatPathingRequestMultiGoal  // src: RTTI
{
public:
	bool IsFlag1Set() const { return ((flags >> 1) & 1) != 0; }

	bool SetupSearch(CombatNavmeshSearch* a_context);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t Start_Location_pNavMesh;  // 020
	uint64_t Start_Location_pNavMeshes;  // 028
	uint64_t Start_Location_spCell_pPtr;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t Goal_Location_pNavMesh;  // 068
	uint64_t Goal_Location_pNavMeshes;  // 070
	uint64_t Goal_Location_spCell_pPtr;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t Restrictions_spAvoidNodeArray_m_pObject;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t ActorAttributes_spLockData_pPtr;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t spDefaultParameters_pPtr;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t OptionalStartArray_pBuffer;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint32_t hActor_iBits;   // 140
	uint32_t flags;    // 144
};

bool CombatPathingRequestMultiGoal::SetupSearch(CombatNavmeshSearch* apSearch)
{
	if (!IsFlag1Set())
		CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch)->marked = true;
	return true;
}
}   // namespace ns_CombatPathingRequestMultiGoal_SetupSearch

// @f4 0x1411eec70  game/ai/combat/CombatPathingRequest.cpp:42
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestMultiGoal();

void CombatPathingRequestMultiGoal_GetBuilderType(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestMultiGoal();
    return;
}

// @f4 0x1411eec80  game/ai/combat/CombatPathingRequest.cpp:43
uint8_t * CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyMultiGoal(uint8_t *, uint8_t *);
uint8_t * CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestMultiGoal(uint8_t *, uint8_t *);
inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint8_t * CombatPathingRequestMultiGoal_CreateBuilder(uint8_t *self, uint8_t *arspSolution)
{
    uint8_t *v1;

    if (((!bit_1(*(uint32_t *)&((fields::CombatPathingRequestMultiGoal *)self)->Flags_Flags)) || (((uint8_t)self[0x144] & 1) == 0)) && ((!bit_1(*(uint32_t *)&((fields::CombatPathingRequestMultiGoal *)self)->Flags_Flags) || (((uint8_t)self[0x144] & 1) != 0)))) {
        v1 = CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyMultiGoal (self,arspSolution);
        return v1;
    }
    v1 = CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestMultiGoal (self,arspSolution);
    return v1;
}

// @f4 0x1411eecc0  game/ai/combat/CombatPathingRequest.cpp:474
namespace ns_CombatPathingRequestMultiGoal_CopyTo {
// src: PC_PDB_2019 0x1411eecc0 (declaration types; members are read and written at byte offsets)

bool BSTArray_CopyTo_CombatPathingLocationWeightedGoal(uint8_t*, uint8_t*);
uint8_t* BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(uint8_t*, uint8_t*);
uint8_t* CombatPathingSearchArea_Clone(uint8_t*);
void BSPathingRequest_CopyTo(uint8_t*, uint8_t*);

void CombatPathingRequestMultiGoal_CopyTo(uint8_t* self, uint8_t* apRequest)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* clone;
    uint64_t t2;
    int32_t interlockedDecrement;
    BSPathingRequest_CopyTo(self, apRequest);
    *(uint32_t*)(apRequest + 0x140) = ((fields::CombatPathingRequestMultiGoal *)self)->hActor_iBits;
    *(uint32_t*)(apRequest + 0x144) = *(uint32_t *)&((fields::CombatPathingRequestMultiGoal *)self)->Flags_Flags;
    *(uint32_t*)(apRequest + 0x14c) = *(uint32_t *)&((fields::CombatPathingRequestMultiGoal *)self)->fSearchRadius;
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper((apRequest + 0x160), (self + 0x160));
    t0 = *(uint64_t *)&((fields::CombatPathingRequestMultiGoal *)self)->spSearchArea_m_pObject;
    if ((t0 != (uint64_t)0)) {
        clone = CombatPathingSearchArea_Clone((uint8_t*)t0);
        v0 = clone;
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(apRequest + 0x158);
    if ((t2 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v1 = v0;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(apRequest + 0x158) = (uint64_t)v1;
        if ((t2 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
    BSTArray_CopyTo_CombatPathingLocationWeightedGoal((self + 0x168), (apRequest + 0x168));
}
}   // namespace ns_CombatPathingRequestMultiGoal_CopyTo

// @f4 0x1411eed80  game/ai/combat/CombatPathingRequest.cpp:41
namespace ns_CombatPathingRequestMultiGoal_GetType {
extern unsigned int CombatPathingRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathingRequestMultiGoal_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A CombatPathingRequestMultiGoal type object's CRC getter (it does not use the object).
struct LocalCombatPathingRequestMultiGoal {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "CombatPathingRequestMultiGoal", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int LocalCombatPathingRequestMultiGoal::GetTypeCRC() const
{
    if (!(CombatPathingRequestMultiGoal_GetClassType_local_static_guard & 1))
    {
        CombatPathingRequestMultiGoal_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingRequestMultiGoal", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestMultiGoal_GetClassType_uiclassType = crc;
    }
    return CombatPathingRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestMultiGoal_GetType

// @f4 0x1411eede0  game/ai/combat/CombatPathingRequest.cpp:597
__int64 BGSSaveGameBuffer_SaveVariableSizedValue(__int64, int);
void BGSSaveGameBuffer_ExpandBuffer(__int64, int);
void PathingStreamSaveGame_ctor(__int64, __int64);
void PathingStreamSaveGame_dtor(__int64);
void CombatPathingRequest_SaveGame();
void BSPathingLocation_Write(__int64, __int64);

void CombatPathingRequestMultiGoal_SaveGame(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    unsigned int value;
    __int64 count;
    __int64 value2;
    __int64 value3;
    __int64 ptr2;
    unsigned int value4;
    float f;
    unsigned int value5;
    unsigned int value6;
    float f2;
    __int64 ptr3;
    __int64 value7;
    CombatPathingRequest_SaveGame();
    PathingStreamSaveGame_ctor((__int64)&locals, obj2);
    __int64 ptr = obj + 360;
    __int64 index = 0;
    if (ptr != 0) {
        value = *(int *)&((fields::CombatPathingRequestMultiGoal *)obj)->GoalArray_iSize;
    } else {
        value = (unsigned int)index;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(obj2, value);
    if (value != 0) {
        count = value;
        do {
            value2 = *(__int64*)ptr;
            value3 = (__int64)&locals;
            ptr2 = value2 + index;
            BSPathingLocation_Write(ptr2, value3);
            value4 = *(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferPosition;
            f = *(float*)(ptr2 + 0x30);
            value5 = value4 + 4;
            if (value5 > (unsigned int)*(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferSize) {
                BGSSaveGameBuffer_ExpandBuffer(obj2, value5);
            }
            *(float*)((char*)(__int64)(unsigned int)*(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferPosition + *(__int64 *)&((fields::BGSSaveGameBuffer *)obj2)->Buffer_pBuffer) = f;
            *(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferPosition = value5;
            value6 = value5 + 4;
            f2 = *(float*)(ptr2 + 0x38);
            if (value6 > (unsigned int)*(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferSize) {
                BGSSaveGameBuffer_ExpandBuffer(obj2, value6);
            }
            ptr3 = (unsigned int)*(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferPosition;
            value7 = *(__int64 *)&((fields::BGSSaveGameBuffer *)obj2)->Buffer_pBuffer;
            index += 64;
            *(float*)(ptr3 + value7) = f2;
            *(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferPosition = value6;
            --count;
        } while (count != 0);
    }
    unsigned int value8 = *(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferPosition;
    unsigned int value9 = *(int *)&((fields::CombatPathingRequestMultiGoal *)obj)->uiChosenGoal;
    unsigned int value10 = value8 + 4;
    if (value10 > (unsigned int)*(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(obj2, value10);
    }
    *(int*)((char*)(__int64)(unsigned int)*(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferPosition + *(__int64 *)&((fields::BGSSaveGameBuffer *)obj2)->Buffer_pBuffer) = value9;
    __int64 value11 = (__int64)&locals;
    *(int *)&((fields::BGSSaveGameBuffer *)obj2)->iBufferPosition = value10;
    PathingStreamSaveGame_dtor(value11);
}

// @f4 0x1411ef000  game/ai/combat/CombatPathingRequest.cpp:53
namespace ns_CombatPathingRequestBuilder_BuildPath {
class CombatPathingRequestBuilder;
extern uint8_t BSPathManager_QInstance_instance;
extern uint32_t BSPathManager_QInstance_local_static_guard;
extern uint8_t atexit_BSPathManager_QInstance_instance;

struct Param
{
    void* target;
};

struct RefObject
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual RefObject* unk78(Param* arg) = 0;

    long refCount;
    void* linked;
};

void BSPathManager_ctor(void* table);
void atexit_atonexit(void* table);
RefObject* BSPathManager_GetRequestPathBuilder(void* table, RefObject** slot);
void BSPathManager_SetRequestPathBuilder(void* table, RefObject** slot, RefObject* object);
void BSPathingSolution_CopyTo(void* first, void* second);

static inline void EnsureInitialized()
{
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(&BSPathManager_QInstance_instance);
        atexit_atonexit(&atexit_BSPathManager_QInstance_instance);
    }
}

static inline void ReleaseReference(RefObject* object)
{
    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}

bool CombatPathingRequestBuilder_BuildPath(const CombatPathingRequestBuilder* unused, RefObject** slot, Param* arspSolution)
{
    RefObject* object = *slot;
    if (object != 0)
        _InterlockedIncrement(&object->refCount);

    EnsureInitialized();

    RefObject* result = BSPathManager_GetRequestPathBuilder(&BSPathManager_QInstance_instance, &object);
    ReleaseReference(object);

    if (result == 0)
    {
        result = (*slot)->unk78(arspSolution);

        RefObject* stored = *slot;
        if (stored != 0)
            _InterlockedIncrement(&stored->refCount);

        EnsureInitialized();
        BSPathManager_SetRequestPathBuilder(&BSPathManager_QInstance_instance, &stored, result);
        ReleaseReference(stored);
    }

    const bool changed = result->unk08();
    if (changed && arspSolution->target != result->linked)
        BSPathingSolution_CopyTo(result->linked, arspSolution->target);

    return changed;
}
}   // namespace ns_CombatPathingRequestBuilder_BuildPath

// @f4 0x1411ef1c0  game/ai/combat/CombatPathingRequest.cpp:650
namespace ns_CombatPathingDebugData_dtor {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class CombatPathingRequest {
public:
    virtual void* DeleteThis(unsigned flags) throw();
    volatile long refCount;
};

struct StoredRef {
    CombatPathingRequest* value;
    ~StoredRef() throw()
    {
        CombatPathingRequest* p = value;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
};

class CombatBase_CombatObjectBase_dtor
{
public:
    virtual ~CombatBase_CombatObjectBase_dtor() throw();
};

void ClearArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator(StoredArray* array, bool flag) throw();

// src: RTTI (class name)
class CombatPathingDebugData : public CombatBase_CombatObjectBase_dtor
{
public:
    virtual ~CombatPathingDebugData() throw();

    char pad08[8];
    StoredArray array;        // 0x10
    StoredRef ref;            // 0x28
    char pad30[8];
    BSFixedString name;                 // 0x38
};

CombatPathingDebugData::~CombatPathingDebugData() throw()
{
    ClearArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator(&array, true);
}
}   // namespace ns_CombatPathingDebugData_dtor

// @f4 0x1411ef250  game/ai/combat/CombatPathingRequest.cpp:753
namespace ns_CombatPathingDebugData_SaveGame {
// Engine layouts and member names. src: PDB 1.10.155
struct CombatPathingDebugData;
struct CombatFlags {
    int flags;
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    long refCount;
};

struct PathingRequestPtr {
    BSPathingRequest* pPtr;

    explicit PathingRequestPtr(BSPathingRequest* request) : pPtr(request) {
        if (request)
            _InterlockedIncrement(&request->refCount);
    }

    ~PathingRequestPtr() {
        BSPathingRequest* request = pPtr;
        if (request && _InterlockedDecrement(&request->refCount) == 0)
            delete request;
    }
};

struct BSPathingStreamWrite {
    virtual bool DoWriteString(const BSFixedString&) = 0;
    virtual bool DoWriteFloat(float) = 0;
    virtual bool DoWriteUInt64(uint64_t) = 0;
    virtual bool DoWriteInt64(int64_t) = 0;
    virtual bool DoWriteUInt32(uint32_t) = 0;
    virtual bool DoWriteInt32(int) = 0;
    virtual bool DoWriteUInt16(uint16_t) = 0;
    virtual bool DoWriteInt16(int16_t) = 0;
    virtual bool DoWriteUInt8(uint8_t) = 0;
    virtual bool DoWriteChar(char) = 0;
    virtual bool DoWriteBool(bool) = 0;
    virtual bool DoWriteNumericID(uint32_t) = 0;
    virtual bool DoWritePathingRequest(const PathingRequestPtr&) = 0;
    virtual bool DoWritePathingSolution(BSPathingSolution* const&) = 0;
};

struct PathingStreamSaveGame;
extern "C" {
    void CombatFlagsT_int_SaveGame(CombatFlags*, BGSSaveGameBuffer*);
    void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer*, const char*, bool);
    void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer*, uint32_t);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame*, BGSSaveGameBuffer*);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame*);
    void CombatObjectT_SaveGame_CombatObject(CombatPathingDebugData*, BGSSaveGameBuffer*);
    const char* BSFixedString_QString(const BSFixedString*);
}

struct PathingStreamSaveGame {
    const void* vtable;
    BGSSaveGameBuffer* apSaveGameBuffer;

    explicit PathingStreamSaveGame(BGSSaveGameBuffer* buffer) { PathingStreamSaveGame_ctor(this, buffer); }
    ~PathingStreamSaveGame() { PathingStreamSaveGame_dtor(this); }

    BSPathingStreamWrite& Writer() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T* Data() const { return static_cast<const T*>(data); }
};

template <class T>
uint32_t SaveArraySize(BGSSaveGameBuffer* buffer, const BSTArray<T>* array) {
    uint32_t count = array ? array->size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, count);
    return count;
}

struct BSNavmeshInfo {
    uint32_t numericID;
};

struct BSNavmeshTriHandle {
    BSNavmeshInfo* pNavMeshInfo;
    uint16_t usTriangle;

    void Write(BSPathingStreamWrite& stream) const {
        uint32_t id = 0;
        if (pNavMeshInfo)
            id = pNavMeshInfo->numericID;
        stream.DoWriteNumericID(id);
        stream.DoWriteUInt16(usTriangle);
    }
};

struct BSNavmeshTriLocation : BSNavmeshTriHandle {
    NiPoint3 Location;

    void Write(BSPathingStreamWrite& stream) const {
        BSNavmeshTriHandle::Write(stream);
        stream.DoWriteFloat(Location.x);
        stream.DoWriteFloat(Location.y);
        stream.DoWriteFloat(Location.z);
    }
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;

    void Write(BSPathingStreamWrite& stream) const {
        BSNavmeshTriHandle::Write(stream);
        stream.DoWriteInt32(iEdgeIndex);
    }
};

struct TrianglePair {
    BSNavmeshTriLocation first;
    BSNavmeshTriLocation second;

    void Write(BSPathingStreamWrite& stream) const {
        first.Write(stream);
        second.Write(stream);
    }
};

struct DebugGoal {
    TrianglePair triangles;
    uint8_t firstFlag;
    uint8_t secondFlag;

    void Write(BSPathingStreamWrite& stream) const {
        triangles.Write(stream);
        stream.DoWriteUInt8(firstFlag);
        stream.DoWriteUInt8(secondFlag);
    }
};

struct CombatPathingDebugData {
    struct PathData {
        BSTArray<TrianglePair> TriangleArray;
        BSTArray<BSNavmeshTriLocation> TrianglePathArray;
        BSTArray<DebugGoal> GoalArray;
        BSTArray<BSNavmeshEdgeHandle> InvalidEdgeArray;
        BSPathingSolution* spPath;
    };

    const void* vtable;
    uint32_t refCount;
    BSTArray<PathData*> PathDataArray;
    BSPathingRequest* spRequest;
    CombatFlags Flags;
    BSFixedString Name;
};

// CombatPathingDebugData::SaveGame. src: PDB 1.10.155
extern "C" void CombatPathingDebugData_SaveGame(CombatPathingDebugData* debugData, BGSSaveGameBuffer* apSaveGameBuffer) {
    CombatObjectT_SaveGame_CombatObject(debugData, apSaveGameBuffer);
    PathingStreamSaveGame stream(apSaveGameBuffer);
    PathingRequestPtr sprequest(debugData->spRequest);
    stream.Writer().DoWritePathingRequest(sprequest);

    const auto* paths = &debugData->PathDataArray;
    const uint32_t pathCount = paths ? debugData->PathDataArray.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, pathCount);
    if (pathCount) {
        size_t pathsLeft = pathCount;
        size_t pathIndex = 0;
        do {
            const auto* data = paths->Data();
            const uint32_t triangleCount = SaveArraySize(apSaveGameBuffer, &data[pathIndex]->TriangleArray);
            for (uint32_t index = 0; index < triangleCount; ++index)
                data[pathIndex]->TriangleArray.Data()[index].Write(stream.Writer());

            const auto* trianglePath = data[pathIndex];
            const uint32_t trianglePathCount = &trianglePath->TrianglePathArray ? trianglePath->TrianglePathArray.size : 0;
            BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, trianglePathCount);
            for (uint32_t index = 0; index < trianglePathCount; ++index)
                data[pathIndex]->TrianglePathArray.Data()[index].Write(stream.Writer());

            const auto* goals = data[pathIndex];
            const uint32_t goalCount = &goals->GoalArray ? goals->GoalArray.size : 0;
            BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, goalCount);
            for (uint32_t index = 0; index < goalCount; ++index)
                data[pathIndex]->GoalArray.Data()[index].Write(stream.Writer());

            const auto* invalidEdges = data[pathIndex];
            const uint32_t invalidEdgeCount = &invalidEdges->InvalidEdgeArray ? invalidEdges->InvalidEdgeArray.size : 0;
            BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, invalidEdgeCount);
            for (uint32_t index = 0; index < invalidEdgeCount; ++index)
                data[pathIndex]->InvalidEdgeArray.Data()[index].Write(stream.Writer());

            stream.Writer().DoWritePathingSolution(data[pathIndex++]->spPath);
        } while (--pathsLeft);
    }
    CombatFlagsT_int_SaveGame(&debugData->Flags, apSaveGameBuffer);
    BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&debugData->Name), false);
}
}   // namespace ns_CombatPathingDebugData_SaveGame

// @f4 0x1411efd50  game/ai/combat/CombatPathingRequest.cpp:45
namespace ns_CombatPathingDebugData_GetObjectType {
extern uint32_t CombatPathingDebugData_GetClassType_local_static_guard, CombatPathingDebugData_GetClassType_uiclassType;
extern const char str_CombatPathingDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingDebugData; caches the registered type ID.
uint32_t CombatPathingDebugData_GetObjectType() {
    if (!(CombatPathingDebugData_GetClassType_local_static_guard & 1)) {
        CombatPathingDebugData_GetClassType_local_static_guard |= 1;
        return CombatPathingDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathingDebugData);
    }
    return CombatPathingDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingDebugData_GetObjectType

// @f4 0x1411efe90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatPathingRequest_lambda_8f960104_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathingRequest_lambda_8f960104_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatPathingRequest_lambda_8f960104_operator_call

// @f4 0x1411eff10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatPathingRequest_lambda_47b6d0e6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatPathingRequest_lambda_47b6d0e6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatPathingRequest_lambda_47b6d0e6_operator_call

// @f4 0x1411effa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPathingRequest_lambda_eab367b2_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatPathingRequest_lambda_eab367b2_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatPathingRequest_lambda_eab367b2_operator_call

// @f4 0x1411effc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPathingRequest_lambda_eab367b2_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CombatPathingRequest_lambda_eab367b2_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatPathingRequest_lambda_eab367b2_helper_func_cdecl

// @f4 0x1411f0010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPathingRequest_lambda_ff6b1945_operator_call {
struct Object
{
    const void* dispatch;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ObjectRegistry
{
    uint8_t storage;
};

struct RegistryOwner
{
    uint8_t ownerState[0x100];
    ObjectRegistry registry;
};

extern RegistryOwner* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(ObjectRegistry* registry, Object* object);

bool CombatPathingRequest_lambda_ff6b1945_operator_call(void*, Object* const& aHandle)
{
    Object* object = aHandle;
    RegistryOwner* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace ns_CombatPathingRequest_lambda_ff6b1945_operator_call

// @f4 0x1411f0060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatPathingRequest_lambda_ff6b1945_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatPathingRequest_lambda_ff6b1945_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatPathingRequest_lambda_ff6b1945_helper_func_cdecl

// @f4 0x1411f00e0  game/ai/movement/StaticAvoidNodeManager.h:143
namespace ns_CombatPathingRequest_lambda_e605f7e8_operator_call {
struct Result {
    uint64_t unknown000;
};

struct Value {
    int unknown000;
};

struct Object {
    Value* unknown000;
    uint64_t unknown008;
};

extern "C" int BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_a9339ce2(void* context, Result* result);

int CombatPathingRequest_lambda_e605f7e8_operator_call(Object* object, void* source, void* apAvoidNodeArray)
{
    Result result;
    result.unknown000 = object->unknown008;
    object->unknown000->unknown000 = BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_a9339ce2(apAvoidNodeArray, &result);
    return object->unknown000->unknown000;
}
}   // namespace ns_CombatPathingRequest_lambda_e605f7e8_operator_call

// @f4 0x1411f0280  game/ai/combat/CombatMathUtilities.h:342
namespace ns_CombatMathUtilities_ShapeCollection_AddShape_CombatPathingRequest {
extern "C" uint32_t BSTArray_Add_CombatMathUtilities_GenericShape(void* self);

struct ShapeCollection {
    uint32_t flags;
    uint32_t pad04;
    void* ShapeArray_ExtendedBuffer_Core_Buffer;
};

extern "C" void CombatMathUtilities_ShapeCollection_AddShape_CombatPathingRequest(ShapeCollection* self, uint16_t arShape, uint16_t ausID)
{
    uint32_t index = BSTArray_Add_CombatMathUtilities_GenericShape(self);
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = static_cast<uint8_t*>(self->ShapeArray_ExtendedBuffer_Core_Buffer);
    }
    uint64_t offset = static_cast<uint64_t>(index) * 0xA0;
    *reinterpret_cast<uint16_t*>(base + offset) = ausID;
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_AddShape_CombatPathingRequest

// @f4 0x1411f02d0  game/ai/combat/CombatMathUtilities.h:343
namespace ns_CombatMathUtilities_ShapeCollection_AddShape_CombatFlagsT {
struct ItemArray;

uint32_t BSTArray_Add_CombatMathUtilities_GenericShape(ItemArray*, void*) throw();

struct GenericShape
{
    uint16_t usID;
    uint8_t field2;
    uint8_t flags;
};

struct CombatFlags
{
    unsigned char value;
};

struct SmallArray
{
    uint32_t size;
    uint32_t pad;

    GenericShape& operator[](uint32_t index)
    {
        uint8_t* base = (size & 0x80000000u)
            ? (uint8_t*)this + 8
            : *(uint8_t**)((uint8_t*)this + 8);
        return *(GenericShape*)(base + (uint64_t)index * 0xa0);
    }
};

struct ShapeCollection
{
    SmallArray ShapeArray;
    void AddShape(const GenericShape& arShape, uint16_t ausID, CombatFlags aFlags);
};

void ShapeCollection::AddShape(const GenericShape& arShape, uint16_t ausID, CombatFlags aFlags)
{
    uint32_t index = BSTArray_Add_CombatMathUtilities_GenericShape((ItemArray*)this, (void*)(uintptr_t)&arShape);
    ShapeArray[index].usID = ausID;
    ShapeArray[index].flags |= aFlags.value;
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_AddShape_CombatFlagsT

// @f4 0x1411f0340  bscore/BSTArray.inl:219
namespace ns_BSTArray_AppendTo_CombatMathUtilities {
struct SmallEntryArray;

extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable[];

struct ArrayAllocator
{
    const void* const* dispatch;
    SmallEntryArray* array;

    ArrayAllocator(SmallEntryArray* owner) : dispatch(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable), array(owner) {}
    void Reset() { dispatch = BSTArrayBase_IAllocatorFunctor_vftable; }
};

struct SmallEntryArray
{
    enum { EntrySize = 0xa0, InlineCapacity = 2 };
    uint32_t capacityAndStorage;
    union
    {
        void* heapStorage;
        unsigned char inlineStorage[InlineCapacity * EntrySize];
    };
    uint32_t count;

    uint32_t Capacity() const { return capacityAndStorage & 0x7fffffff; }

    const unsigned char* Data() const
    {
        if (capacityAndStorage & 0x80000000)
            return inlineStorage;
        return static_cast<const unsigned char*>(heapStorage);
    }

    const unsigned char* Begin() const
    {
        if (!count)
            return 0;
        return Data();
    }

    const unsigned char* End() const
    {
        if (!count)
            return 0;
        return Data() + static_cast<size_t>(count) * EntrySize;
    }
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t required, uint32_t entrySize);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t entrySize);
void BSTArray_ConstructItems_CombatMathUtilities_GenericShape(SmallEntryArray* array, uint32_t index, uint32_t count, const unsigned char* source);

bool BSTArray_AppendTo_CombatMathUtilities(const SmallEntryArray* source, SmallEntryArray* arDestArray)
{
    uint32_t required = source->count;
    const uint32_t capacity = arDestArray->Capacity();
    required += arDestArray->count;
    if (capacity < required)
    {
        ArrayAllocator allocator(arDestArray);
        if (!BSTArrayBase_SetAllocSize(&arDestArray->count, &allocator, capacity, required, SmallEntryArray::EntrySize))
            return false;
    }

    const unsigned char* entry = source->Begin();
    const unsigned char* end = source->End();
    if (entry == end)
        return true;
    for (; entry != end; entry += SmallEntryArray::EntrySize)
    {
        uint32_t index;
        {
            ArrayAllocator allocator(arDestArray);
            index = BSTArrayBase_AddUninitialized(&arDestArray->count, &allocator, arDestArray->Capacity(), SmallEntryArray::EntrySize);
            allocator.Reset();
        }
        if (index != UINT32_MAX)
            BSTArray_ConstructItems_CombatMathUtilities_GenericShape(arDestArray, index, 1, entry);
    }
    return true;
}
}   // namespace ns_BSTArray_AppendTo_CombatMathUtilities

// @f4 0x1411f0480  bscore/bstarrayalg.h:137
namespace ns_ClearArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void CombatPathingDebugData_PathData_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            CombatPathingDebugData_PathData_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator

// @f4 0x1411f0550  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CombatPathingLocationWeightedGoal {
void BSPathingLocation_ctor_2(void* dest, void* src);

struct CombatPathingLocationWeightedGoal
{
    uint8_t unk00[0x30];
    uint32_t fRadius;
    uint32_t unk34;
    uint32_t fCost;
    uint32_t unk3c;
};

struct Owner64
{
    CombatPathingLocationWeightedGoal* entries;
};

void BSTArray_ConstructItems_CombatPathingLocationWeightedGoal(Owner64* owner, uint32_t aiStartIndex, uint32_t aiCount, CombatPathingLocationWeightedGoal* aP0)
{
    CombatPathingLocationWeightedGoal* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry != 0)
        {
            BSPathingLocation_ctor_2(entry, aP0);
            entry->fRadius = aP0->fRadius;
            entry->fCost = aP0->fCost;
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructItems_CombatPathingLocationWeightedGoal

// @f4 0x1411f05b0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CombatPathingLocationWeightedGoal {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arSource);

    char cData[0x30];
};

struct __declspec(align(8)) GoalWeight
{
    GoalWeight& operator=(const GoalWeight& arSource)
    {
        fValue = arSource.fValue;
        return *this;
    }

    float fValue;
};

class CombatPathingLocationWeightedGoal
{
public:
    BSPathingLocation Location;
    float fWeight;
    GoalWeight Goal;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class ElementArray64
{
public:
    bool Resize(uint32_t auiSize);
};

template <>
inline bool BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<ElementArray64*>(this)->Resize(auiSize);
}

// src: PC_PDB_2019 0x1411f05b0
template <>
template <>
bool BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::CopyTo<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>(BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>& arDestArray) const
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
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatPathingLocationWeightedGoal)))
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
}   // namespace ns_BSTArray_CopyTo_CombatPathingLocationWeightedGoal

// @f4 0x1411f0a10  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_f363a52c {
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
}   // namespace ns_Find_lambda_f363a52c

// @f4 0x1411f0a60  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_ff35ff26 {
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
}   // namespace ns_Find_lambda_ff35ff26

// @f4 0x1411f0cc0  bscore/bstarrayalg.h:197
namespace ns_Find_CombatMathUtilities {
struct Entry {
    uint16_t id;
    char pad[0xa0 - 2];
};

struct Holder {
    uint32_t capacity;     // 0x00: high bit = inline storage
    uint32_t pad04;
    Entry* heap; // 0x08
    char pad10[0x148 - 0x10];
    uint32_t size;         // 0x148

    int Find_CombatMathUtilities(const uint16_t* key, uint32_t start);
};

int Holder::Find_CombatMathUtilities(const uint16_t* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    for (uint32_t i = aiStartIndex; i < size && result == -1; ++i) {
        Entry* data = (capacity & 0x80000000) ? (Entry*)&heap : heap;
        if (data[i].id == *arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_CombatMathUtilities

// @f4 0x1411f0d20  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CombatPathingDebugData {
// BSTArray_ForEach_CombatPathingDebugData: destroys every item an array points to with CombatPathingDebugData_PathData_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Item;

void CombatPathingDebugData_PathData_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_CombatPathingDebugData(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            CombatPathingDebugData_PathData_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_CombatPathingDebugData

// @f4 0x1411f0db0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_1856b3b6 {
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

// _lambda_1856b3b620f0707cf6117bd8bc4a5821_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1856b3b620f0707cf6117bd8bc4a5821 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1856b3b620f0707cf6117bd8bc4a5821_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_1856b3b6(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_1856b3b6<ShapeTest1856b3b620f0707cf6117bd8bc4a5821>(ShapeTest1856b3b620f0707cf6117bd8bc4a5821& functor)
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
}   // namespace ns_BSTArray_ForEach_lambda_1856b3b6

// @f4 0x1411f0e80  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_3763d2dd {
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

// _lambda_3763d2dd6e8c9375ffa99844776858f3_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest3763d2dd6e8c9375ffa99844776858f3 {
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

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_3763d2dd6e8c9375ffa99844776858f3_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_3763d2dd(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_3763d2dd<ShapeTest3763d2dd6e8c9375ffa99844776858f3>(ShapeTest3763d2dd6e8c9375ffa99844776858f3& functor)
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
}   // namespace ns_BSTArray_ForEach_lambda_3763d2dd

// @f4 0x1411f1010  bscore/bsthashmap.h:332
namespace ns_BSTHashMapBase_ForEach_BSNavmeshInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ForEachImpl_lambda_e605f7e8(void*);

void BSTHashMapBase_ForEach_BSNavmeshInfo(Object* apArg1)
{
    BSTScatterTableBase_ForEachImpl_lambda_e605f7e8(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ForEach_BSNavmeshInfo

// @f4 0x1411f1250  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestMultiGoal {
// src: PC_PDB_2019 0x1411f1250 (Game/AI/Combat/CombatPathingRequest.cpp)

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0
    };

    unsigned GenerateCRC(unsigned& crc, const char* __restrict data, ForceCaseMode mode, unsigned len) throw();
}

// uiclassType of CombatPathBuilderStandard / CombatPathBuilderOpen (function-local statics) and their init guards
extern unsigned CombatPathBuilderStandard_GetClassType_uiclassType;
extern unsigned CombatPathBuilderStandard_GetClassType_local_static_guard;
extern unsigned CombatPathBuilderOpen_GetClassType_uiclassType;
extern unsigned CombatPathBuilderOpen_GetClassType_local_static_guard;

class CombatPathBuilderStandard
{
public:
    static unsigned GetClassType()
    {
        if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1))
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            unsigned crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = crc;
        }
        return CombatPathBuilderStandard_GetClassType_uiclassType;
    }
};

class CombatPathBuilderOpen
{
public:
    static unsigned GetClassType()
    {
        if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1))
        {
            CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
            unsigned crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderOpen_GetClassType_uiclassType = crc;
        }
        return CombatPathBuilderOpen_GetClassType_uiclassType;
    }
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced to its flags at +0x144)
class CombatPathingRequest
{
public:
    unsigned int GetFlags() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x144);
    }

    bool IsPartial() const { return (GetFlags() & 1) != 0; }
    bool IsOpenPartial() const { if (IsOpen() && IsPartial()) return true; return false; }
    bool IsOpenComplete() const { if (IsOpen() && !IsPartial()) return true; return false; }
    bool IsOpen() const { return ((GetFlags() >> 1) & 1) != 0; }
};

class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
};

namespace CombatPathBuilderUtilities
{
    template <class T>
    unsigned int GetBuilderType(T* apRequest)
    {
        if (apRequest->IsOpenPartial() || apRequest->IsOpenComplete())
            return CombatPathBuilderStandard::GetClassType();
        return CombatPathBuilderOpen::GetClassType();
    }

    template unsigned int GetBuilderType<const CombatPathingRequestMultiGoal>(const CombatPathingRequestMultiGoal* apRequest);

}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestMultiGoal

// @f4 0x1411f1300  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestStandard {
struct CombatPathingRequestStandard {
    unsigned char unk000[0x144];
    unsigned int Flags;
    int CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestStandard();
};

struct CombatPathKey {
    int id;
    CombatPathKey() {}
    CombatPathKey(const CombatPathKey& o) : id(o.id) {}
};

CombatPathKey BSCRC32_GenerateCRC_char_ForceCaseMode(const char* name, int a, int b);

extern int CombatPathBuilderStandard_GetClassType_uiclassType;
extern int CombatPathBuilderStandard_GetClassType_local_static_guard;

static inline int GetCombatPathKey() {
    if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
        CombatPathKey key = BSCRC32_GenerateCRC_char_ForceCaseMode("CombatPathBuilderStandard", 0, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = key.id;
        return key.id;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}

int CombatPathingRequestStandard::CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestStandard() {
    bool flagged = (Flags >> 1) & 1;
    int value = flagged ? GetCombatPathKey() : GetCombatPathKey();
    return flagged ? value : value;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestStandard

// @f4 0x1411f1360  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyMultiGoal {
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
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyMultiGoal

// @f4 0x1411f13b0  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyMultiGoal {
class CombatNavmeshSearch
{
public:
    virtual void Unknown00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyLocation": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyLocationType(CombatNavmeshSearch* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicyLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyLocation_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicyLocation", nullptr, nullptr);
        CombatPathingGoalPolicyLocation_GetClassType_uiclassType = typeID;
    }
    sink->WriteTypeID(CombatPathingGoalPolicyLocation_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyMultiGoal

// @f4 0x1411f1430  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshTriLocation {
struct BSPathingStreamWrite {
    void** vtable;
};

struct BSNavmeshTriLocation {
    uint32_t* pNavMeshInfo;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t pad0c;
    float Location_x;
    float Location_y;
    float Location_z;
};

extern "C" bool BSPathingStreamWrite_Write_BSNavmeshTriLocation(BSPathingStreamWrite* self, BSNavmeshTriLocation* arVal)
{
    uint32_t* p = arVal->pNavMeshInfo;
    uint32_t value = 0;
    if (p != nullptr) {
        value = *p;
    }
    typedef void (*VFunc58)(void*, uint32_t);
    typedef void (*VFunc30)(void*, uint16_t);
    typedef void (*VFunc08)(void*, float);
    void** vtable = self->vtable;
    reinterpret_cast<VFunc58>(vtable[0x58 / 8])(self, value);
    vtable = self->vtable;
    reinterpret_cast<VFunc30>(vtable[0x30 / 8])(self, arVal->usTriangle);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arVal->Location_x);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arVal->Location_y);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arVal->Location_z);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshTriLocation

// @f4 0x1411f14b0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatPathingDebugData_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatPathingDebugData;
extern char AutoRegisterCombatObject_CombatPathingDebugData_vftable;
extern unsigned int CombatPathingDebugData_GetClassType_uiclassType;
extern unsigned int CombatPathingDebugData_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatPathingDebugData_ctor(Registrant* object)
{
    if ((CombatPathingDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatPathingDebugData_GetClassType_local_static_guard |= 1;
        CombatPathingDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathingDebugData");
    }
    unsigned int handle;
    unsigned int id = CombatPathingDebugData_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatPathingDebugData;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatPathingDebugData_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatPathingDebugData_ctor

// @f4 0x1411f15a0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatPathingSearchArea_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatPathingSearchArea;
extern char AutoRegisterCombatObject_CombatPathingSearchArea_vftable;
extern unsigned int CombatPathingSearchArea_GetClassType_uiclassType;
extern unsigned int CombatPathingSearchArea_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatPathingSearchArea_ctor(Registrant* object)
{
    if ((CombatPathingSearchArea_GetClassType_local_static_guard & 1) == 0) {
        CombatPathingSearchArea_GetClassType_local_static_guard |= 1;
        CombatPathingSearchArea_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathingSearchArea");
    }
    unsigned int handle;
    unsigned int id = CombatPathingSearchArea_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatPathingSearchArea;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatPathingSearchArea_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatPathingSearchArea_ctor

// @f4 0x1411f1690  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingDebugData;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingDebugData

// @f4 0x1411f16e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestAdapter {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestAdapter;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestAdapter

// @f4 0x1411f1730  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestMultiGoal {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatPathingRequestMultiGoal[];
extern const void* const AutoRegisterCreator_vftable_CombatPathingRequestMultiGoal[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatPathingRequestMultiGoal(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatPathingRequestMultiGoal(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatPathingRequestMultiGoal;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatPathingRequestMultiGoal;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestMultiGoal

// @f4 0x1411f1780  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestStandard {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestStandard;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestStandard

// @f4 0x1411f17d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingSearchArea {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingSearchArea;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathingSearchArea, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingSearchArea, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingSearchArea

// @f4 0x1411f1820  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingDebugData;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingDebugData

// @f4 0x1411f1870  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestAdapter {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestAdapter;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestAdapter

// @f4 0x1411f18c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestMultiGoal {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestMultiGoal;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestMultiGoal

// @f4 0x1411f1910  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestStandard {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestStandard;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestStandard

// @f4 0x1411f1960  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingSearchArea {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingSearchArea;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingSearchArea

// @f4 0x1411f19b0  bspathfinding/BSPathfind.h:553
class CombatPathingRequestMultiGoal;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x1411f1a70  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingRequestStandard {
class CombatPathingRequestStandard;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingRequestStandard

// @f4 0x1411f1b30  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestAdapter {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestAdapter;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingRequestAdapter;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestAdapter(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestAdapter;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingRequestAdapter;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestAdapter

// @f4 0x1411f1bf0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestMultiGoal {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestMultiGoal;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingRequestMultiGoal;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestMultiGoal(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestMultiGoal;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingRequestMultiGoal;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestMultiGoal

// @f4 0x1411f1cb0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestStandard {
struct PathingFactoryEntry;
struct PathingFactoryTable
{
    PathingFactoryEntry* Entries() const
    {
        const size_t entriesOffset = 0x618;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<PathingFactoryEntry* const*>(storage + entriesOffset);
    }
};

struct PathingFactoryManager
{
    PathingFactoryTable& Factories()
    {
        const size_t factoriesOffset = sizeof(void*);
        return *reinterpret_cast<PathingFactoryTable*>(reinterpret_cast<char*>(this) + factoriesOffset);
    }
};

struct PathingRequestRegistrar
{
    const void* const* dispatch;
    PathingRequestRegistrar* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestStandard(uint32_t type);
};

extern const void* const AutoRegisterFactory_vftable_CombatPathingRequestStandard[];
extern const void* const AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingRequestStandard[];
PathingFactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t type, uint32_t seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(PathingFactoryTable* table, PathingFactoryEntry* entries, uint32_t hash,
                   const uint32_t* type, PathingRequestRegistrar* const* creator, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(PathingFactoryTable* table);

PathingRequestRegistrar* PathingRequestRegistrar::AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestStandard(uint32_t aiIdentifier)
{
    dispatch = AutoRegisterFactory_vftable_CombatPathingRequestStandard;
    const uint32_t requestType = aiIdentifier;
    PathingRequestRegistrar* creator = this;
    PathingFactoryTable& table = BSTSingletonImplicit_QInstance_BSPathingRequest()->Factories();
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_2(&hashOutput, requestType, 0);
    const uint32_t hash = hashOutput;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(&table, table.Entries(), hash, &aiIdentifier, &creator, &inserted))
        BSTScatterTableBase_Rehash_BSPathingRequest_64(&table);
    dispatch = AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingRequestStandard;
    return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestStandard

// @f4 0x1411f1d70  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_ctor {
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
RecordArray* BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_ctor

// @f4 0x1411f1d90  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSNavmeshTriLocation_uchar: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSNavmeshTriLocation_uchar(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1411f1db0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSTTuple_BSNavmeshTriLocation: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSTTuple_BSNavmeshTriLocation(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1411f1dd0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1411f1df0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1411f1e10  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1411f1f20  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
struct Object;
struct Object2;
struct CombatPathingRequest;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x168];
    CombatPathingRequest* m170; // +0x170
    uint8_t pad178[0x50];
    int m1c8; // +0x1c8
    uint8_t pad1cc[0x4];
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
    unsigned short m1e0; // +0x1e0
    uint8_t pad1e2[0x6];
    float m1e8; // +0x1e8
    float m1ec; // +0x1ec
    float m1f0; // +0x1f0
    uint8_t pad1f4[0x4];
    unsigned char m1f8; // +0x1f8
};

struct Object2
{
    Object4* m0; // +0x0
    void* __restrict m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    int m18; // +0x18
    unsigned char m1c; // +0x1c
};

struct CombatPathingRequest
{
    virtual void vf0();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual unsigned char SetupSearch(void*);
    uint8_t pad8[0x8];
    float Start_Location_Location_x; // +0x10
    float Start_Location_Location_y; // +0x14
    float Start_Location_Location_z; // +0x18
    uint8_t pad1c[0x128];
    unsigned int Flags; // +0x144
};

struct Object4
{
    uint8_t pad0[0x170];
    void* m170; // +0x170
};

extern unsigned char CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyMultiGoal[];
float CombatTunnelPathController_CalculateTunnelCost(void*);
void* CombatNavmeshSearch_ctor(void*);
void* CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(Object2*, void*);

void* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(Object* apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->m1d0 = 0;
    Object2* sub = (Object2*)&apArg1->m1f8;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0x10000;
    sub->m14 = 0;
    sub->m18 = 0;
    sub->m1c = 0;
    CombatPathingRequest* value3 = apArg1->m170;
    apArg1->m0 = CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyMultiGoal;
    unsigned char result2 = value3->SetupSearch(apArg1);
    if (result2 == 0)
    {
        apArg1->m1c8 = 2;
    }
    (&apArg1->m1d0)[0] = apArg1;
    if ((((uint8_t)(apArg1->m170->Flags >> 1) & 1)) == 0)
    {
        float value6 = apArg1->m170->Start_Location_Location_x;
        float value7;
        value7 = apArg1->m170->Start_Location_Location_y;
        float value8 = apArg1->m170->Start_Location_Location_z;
        (&apArg1->m1d8)[0] = 0;
        apArg1->m1e0 = 0xffff;
        apArg1->m1e8 = value6;
        apArg1->m1ec = value7;
        apArg1->m1f0 = value8;
    }
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(sub, apArg1);
    auto t1 = sub->m0->m170;
    float result4 = CombatTunnelPathController_CalculateTunnelCost(t1);
    sub->m1c = 0;
    (*(float*)&sub->m18) = result4;
    return apArg1;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f2020  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard {
// src: PC_PDB_2019 0x1411f2020 (Game/AI/Combat/CombatPathingRequest.cpp)

class CombatNavmeshSearch;

// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced to what the search setup reads)
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual bool CheckSearch(CombatNavmeshSearch* apSearch);   // 08 (reasoned name)

    char m_unk08[0x8];
    NiPoint3 Goal;                // 10 (reasoned name: the goal position)
    char m_unk1c[0x144 - 0x1c];
    unsigned int uiFlags;         // 144

    bool GetMultipleGoals() const { return ((uiFlags >> 1) & 1) != 0; }   // reasoned name
};

// src: PC_PDB_2019 (CombatNavmeshSearch, reduced)
class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char m_unk008[0x170 - 0x8];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 170
    char m_unk178[0x1c8 - 0x178];
    int eState;                                                                          // 1c8 (reasoned name)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyMultiGoal, reduced)
class CombatPathingGoalPolicyMultiGoal
{
public:
    CombatPathingGoalPolicyMultiGoal() : pSearch(0) {}

    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        CombatPathingRequest* pRequest = apSearch->spRequest.pPtr;
        if (!pRequest->GetMultipleGoals())
        {
            NiPoint3 kGoal = pRequest->Goal;
            pGoalNavmesh = 0;
            usGoalTriangle = 0xffff;
            Goal = kGoal;
        }
    }

    CombatNavmeshSearch* pSearch;   // 00
    BSNavmesh* pGoalNavmesh;             // 08 (reasoned names)
    unsigned short usGoalTriangle;  // 10
    char m_unk12[0x6];
    NiPoint3 Goal;                  // 18
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard, reduced)
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pFirst(0), pSecond(0), usCount(0), usStep(1), bDone(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pFirst;            // 00 (reasoned names)
    CombatPathingRequest* pSecond;           // 08
    unsigned short usCount;  // 10
    unsigned short usStep;   // 12
    bool bDone;              // 14
};

// src: PC_PDB_2019
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw();
    virtual ~CombatNavmeshSearchT();
};

template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw()
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->CheckSearch(this))
        eState = 2;
    CombatPathingGoalPolicyMultiGoal::Setup(this);
    CombatPathingSearchPolicyStandard::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard

// @f4 0x1411f2100  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyMultiGoal {
// Base constructor of the object.
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(ConstructedObject* object);

extern const char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyMultiGoal;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyMultiGoal(ConstructedObject* object)
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(object);
    object->vtable = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyMultiGoal;
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyMultiGoal

// @f4 0x1411f2130  game/ai/combat/CombatPathBuilder.h:175
extern const char CombatPathBuilderT_vftable_CombatPathingGoalPolicyMultiGoal[];
void CombatPathBuilderOpen_ctor(DispatchObject* self);

DispatchObject* CombatPathBuilderT_ctor_CombatPathingGoalPolicyMultiGoal(DispatchObject* self)
{
    CombatPathBuilderOpen_ctor(self);
    self->dispatch = CombatPathBuilderT_vftable_CombatPathingGoalPolicyMultiGoal;
    return self;
}

// @f4 0x1411f2180
extern "C" {
    void BSPathingLocation_ctor_2(void* param1);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint32_t unk_field_0x30;
};

TargetObject* CombatPathingLocationGoal_ctor_CombatPathingRequest(TargetObject* self, TargetObject* source) {
    BSPathingLocation_ctor_2(self);
    uint32_t val = source->unk_field_0x30;
    self->unk_field_0x30 = val;
    return self;
}

// @f4 0x1411f21b0  game/ai/combat/CombatPathingRequest.h:217
namespace ns_CombatPathingLocationGoal_ctor_CombatPathingRequest_2 {
void BSPathingLocation_ctor(CombatPathingLocationGoal* apThis);

CombatPathingLocationGoal* CombatPathingLocationGoal_ctor_CombatPathingRequest_2(CombatPathingLocationGoal* apThis)
{
	BSPathingLocation_ctor(apThis);
	apThis->fRadius = 0;
	return apThis;
}
}   // namespace ns_CombatPathingLocationGoal_ctor_CombatPathingRequest_2

// @f4 0x1411f21d0
namespace ns_CombatPathingLocationWeightedGoal_ctor_CombatPathingRequest {

void BSPathingLocation_ctor_2(CombatPathingLocationWeightedGoal* self, const CombatPathingLocationWeightedGoal* other) throw();

CombatPathingLocationWeightedGoal* CombatPathingLocationWeightedGoal_ctor_CombatPathingRequest(CombatPathingLocationWeightedGoal* self, const CombatPathingLocationWeightedGoal& other) {
    BSPathingLocation_ctor_2(self, &other);
    self->fRadius = other.fRadius;
    self->fCost = other.fCost;
    return self;
}
}   // namespace ns_CombatPathingLocationWeightedGoal_ctor_CombatPathingRequest

// @f4 0x1411f2200  game/ai/combat/CombatPathingRequest.h:228
namespace ns_CombatPathingLocationWeightedGoal_ctor_CombatPathingRequest_2 {
void BSPathingLocation_ctor(CombatPathingLocationWeightedGoal* apThis);

CombatPathingLocationWeightedGoal* CombatPathingLocationWeightedGoal_ctor_CombatPathingRequest_2(CombatPathingLocationWeightedGoal* apThis)
{
	BSPathingLocation_ctor(apThis);
	apThis->fRadius = 0;
	apThis->fCost = 0;
	return apThis;
}
}   // namespace ns_CombatPathingLocationWeightedGoal_ctor_CombatPathingRequest_2

// @f4 0x1411f2220  game/ai/combat/CombatPathingRequest.h:196
namespace ns_CombatPathingRequestAdapter_ctor {
extern const unsigned char CombatPathingRequestAdapter_vftable[];

void BSPathingRequest_ctor(void* self);

// src: reasoned - intrusive reference-counted pointer used by pathing requests.
struct PathingPtr
{
    void* ptr;
    PathingPtr& Assign(void* value) { ptr = value; return *this; }
};

// src: reasoned - the actor handle stored in the base request.
struct ActorHandle
{
    unsigned __int64 bits;
    ActorHandle& Assign(unsigned __int64 value) { bits = value; return *this; }
};

// src: PDB 1.10.155
class CombatPathingRequestAdapter
{
public:
    CombatPathingRequestAdapter();

    const void* vftable;
    unsigned char base00[0x138];
    ActorHandle hActor;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    unsigned char pad154[4];
    PathingPtr spSearchArea;
    PathingPtr spUpdatingPath;
    PathingPtr spRequest;
};

// src: PC_PDB_2019 0x1411f2220
CombatPathingRequestAdapter::CombatPathingRequestAdapter()
{
    BSPathingRequest_ctor(this);
    hActor.Assign(0);
    fTargetHeight = 0.0f;
    fSearchRadius = 3.402823466e+38f;
    fSearchDistance = 3.402823466e+38f;
    spSearchArea.Assign(nullptr);
    const void* vtable = (const void*)&CombatPathingRequestAdapter_vftable;
    spUpdatingPath.Assign(nullptr);
    vftable = vtable;
    spRequest.Assign(nullptr);
}
}   // namespace ns_CombatPathingRequestAdapter_ctor

// @f4 0x1411f2320
// Stand-in for the base request class; its default constructor is BSPathingRequest_ctor.
class CombatPathingRequest_BSPathingRequest_ctor
{
public:
    CombatPathingRequest_BSPathingRequest_ctor();
    virtual ~CombatPathingRequest_BSPathingRequest_ctor();

    char pad008[0x140 - 0x8];
};

struct DistanceRange
{
    float minimum;
    float maximum;

    DistanceRange() : minimum(3.402823466e+38F), maximum(3.402823466e+38F) {}
};

// Intermediate request layer holding the standard request's fields.
class CombatPathingRequestFields : public CombatPathingRequest_BSPathingRequest_ctor
{
public:
    CombatPathingRequestFields()
        : target(0), flags(0), goal(0), extra(0)
    {
    }
    virtual ~CombatPathingRequestFields();

    void* target;             // 0x140
    uint32_t flags;           // 0x148
    DistanceRange distance;   // 0x14C
    void* goal;               // 0x158
    void* extra;              // 0x160
};

// src: RTTI (vtable ??_7CombatPathingRequestStandard@@6B@)
class CombatPathingRequestStandard : public CombatPathingRequestFields
{
public:
    CombatPathingRequestStandard();
    virtual ~CombatPathingRequestStandard();
};

CombatPathingRequestStandard::CombatPathingRequestStandard()
{
}

// @f4 0x1411f2380
struct HeadPart_BSTArrayHeapAllocator_ctor {
    uint8_t data[0x10];
    HeadPart_BSTArrayHeapAllocator_ctor();
};

struct TailPart_BSTArrayBase_ctor {
    uint8_t data[8];
    TailPart_BSTArrayBase_ctor();
};

struct Pair_CombatPathingDebugData_PathData_ctor {
    HeadPart_BSTArrayHeapAllocator_ctor head;
    TailPart_BSTArrayBase_ctor tail;
};

struct Quad_CombatPathingDebugData_PathData_ctor {
    Pair_CombatPathingDebugData_PathData_ctor pair0;
    Pair_CombatPathingDebugData_PathData_ctor pair1;
    Pair_CombatPathingDebugData_PathData_ctor pair2;
    Pair_CombatPathingDebugData_PathData_ctor pair3;
    void* last;  // +0x60
    Quad_CombatPathingDebugData_PathData_ctor();
};

Quad_CombatPathingDebugData_PathData_ctor::Quad_CombatPathingDebugData_PathData_ctor()
{
    last = 0;
}

// @f4 0x1411f2500  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_dtor {
struct CombatPathingDebugData_PathData;  // CombatPathingDebugData::PathData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatPathingDebugData::PathData*, BSTArrayHeapAllocator>
struct CombatPathingDebugData_PathDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatPathingDebugData_PathDataPtrArray::BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_dtor

// @f4 0x1411f2540  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSNavmeshTriLocation_uchar {
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUchar;  // BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>, BSTArrayHeapAllocator>
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSNavmeshTriLocation_uchar();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray::BSTArray_dtor_BSNavmeshTriLocation_uchar()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSNavmeshTriLocation_uchar

// @f4 0x1411f2580  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTTuple_BSNavmeshTriLocation {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTTuple_BSNavmeshTriLocation();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::BSTArray_dtor_BSTTuple_BSNavmeshTriLocation()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTTuple_BSNavmeshTriLocation

// @f4 0x1411f25c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_dtor {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshEdgeHandleArray::BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_dtor

// @f4 0x1411f2600  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_dtor {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct HeapArray
{
    ArrayStorage storage;
    uint32_t count;

    void BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_dtor();
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void HeapArray::BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_dtor()
{
    if (storage.data)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
    return BSTArrayHeapAllocator_dtor(&storage);
}
}   // namespace ns_BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_dtor

// @f4 0x1411f2640  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_dtor {
extern void BSPathingLocation_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_dtor

// @f4 0x1411f27a0
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyMultiGoal {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderT_dtor_CombatPathingGoalPolicyMultiGoal(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyMultiGoal

// @f4 0x1411f27d0
namespace ns_CombatPathingRequestAdapter_dtor {
// An object holding a counted pointer at +0x168.  src: reasoned name
struct CombatPathingRequestAdapter {
    char unknown000[0x168];
    RefObject* spRequest;

    void CombatPathingRequestAdapter_dtor();
};

void CombatPathingRequest_dtor(CombatPathingRequestAdapter* holder);

// Drops the held reference, then finishes the teardown.
void CombatPathingRequestAdapter::CombatPathingRequestAdapter_dtor()
{
    if (RefObject* held = spRequest) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    CombatPathingRequest_dtor(this);
}
}   // namespace ns_CombatPathingRequestAdapter_dtor

// @f4 0x1411f2810
namespace ns_CombatPathingRequestMultiGoal_dtor {
struct CombatPathingRequestMultiGoal;
struct Object2;

struct CombatPathingRequestMultiGoal
{
    uint8_t pad0[0x168];
    unsigned char m168; // +0x168
    uint8_t pad169[0x17];
    void* GoalLocationArray_pBuffer; // +0x180
    uint8_t pad188[0x8];
    int GoalLocationArray_iSize; // +0x190
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void CombatPathingRequest_dtor(CombatPathingRequestMultiGoal*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSPathingLocation_dtor(void*);

void CombatPathingRequestMultiGoal_dtor(CombatPathingRequestMultiGoal* apArg1)
{
    if (apArg1->GoalLocationArray_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->GoalLocationArray_pBuffer);
        apArg1->GoalLocationArray_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->GoalLocationArray_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->GoalLocationArray_pBuffer);
    Object2* sub = (Object2*)&apArg1->m168;
    void* value12 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value10 = sub->m0;
        if (sub->m10 != 0)
        {
            int value5 = sub->m10;
            void* value6 = sub->m0;
            void* cur = value6;
            unsigned __int64 cur2 = (unsigned int)value5;
            do
            {
                BSPathingLocation_dtor(cur);
                cur = (uint8_t*)cur + 0x40;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value12 = value10;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    CombatPathingRequest_dtor(apArg1);
}
}   // namespace ns_CombatPathingRequestMultiGoal_dtor

// @f4 0x1411f28e0
namespace ns_CombatPathingDebugData_PathData_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

void BSPathingSolution_dtor(BSPathingSolution*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct PathArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~PathArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct PathSolutionPtr {
    BSPathingSolution* ptr;
    ~PathSolutionPtr() throw()
    {
        BSPathingSolution* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(p, false);
        }
    }
};

struct CombatPathingDebugData {
    struct PathData {
        ~PathData() throw();
        PathArray TriangleArray;       // 0x00
        PathArray TrianglePathArray;   // 0x18
        PathArray GoalArray;           // 0x30
        PathArray InvalidEdgeArray;    // 0x48
        PathSolutionPtr spPath;        // 0x60
    };
};

// src: PC_PDB_2019 0x1411f28e0
CombatPathingDebugData::PathData::~PathData() throw()
{
}
}   // namespace ns_CombatPathingDebugData_PathData_dtor

// @f4 0x1411f29e0
// CombatPathingLocationGoal_operator_assign: assignment: copies the base part, then the value at +0x30.

struct CopiedRecord
{
    CopiedRecord* CombatPathingLocationGoal_operator_assign(const CopiedRecord& a_other);
    void BSPathingLocation_operator_assign(const CopiedRecord& a_other);

    unsigned char base[0x30];
    unsigned int value;
};

CopiedRecord* CopiedRecord::CombatPathingLocationGoal_operator_assign(const CopiedRecord& a_other)
{
    BSPathingLocation_operator_assign(a_other);
    value = a_other.value;
    return this;
}

// @f4 0x1411f2a10
// Copy assignment: assigns the base part out of line, then copies the two fields this class adds.

struct BaseRecord {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;   // counted reference
    uint16_t unk28;
    uint8_t unk2A;

    BaseRecord& BSPathingLocation_operator_assign(const BaseRecord& other);
};

struct Record : BaseRecord {
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;

    Record& CombatPathingLocationWeightedGoal_operator_assign(const Record& other);
};

Record& Record::CombatPathingLocationWeightedGoal_operator_assign(const Record& other)
{
    BSPathingLocation_operator_assign(other);
    unk30 = other.unk30;
    unk38 = other.unk38;
    return *this;
}

// @f4 0x1411f2b50  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_operator_call_CombatPathingDebugData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathingDebugData_PathData_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_operator_call_CombatPathingDebugData(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        CombatPathingDebugData_PathData_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_CombatPathingDebugData

// @f4 0x1411f2be0
namespace ns_AutoRegisterCombatObject_CombatPathingDebugData_scalar_deleting_dtor {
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

	void* AutoRegisterCombatObject_CombatPathingDebugData_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_CombatPathingDebugData_scalar_deleting_dtor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCombatObject_CombatPathingDebugData_scalar_deleting_dtor

// @f4 0x1411f2c30
namespace ns_AutoRegisterCombatObject_CombatPathingSearchArea_scalar_deleting_dtor {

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

class CombatPathingSearchArea;

// Creates objects of a base type.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

// Creator registered for one combat object class.  src: RTTI
template <class T>
class AutoRegisterCombatObject : public IBSTCreator<CombatObjectBase>
{
public:
    ~AutoRegisterCombatObject() {}
    CombatObjectBase* Create();
};

typedef AutoRegisterCombatObject<CombatPathingSearchArea> SearchAreaCreator;

// Deleting destructor of the combat pathing search area creator.
SearchAreaCreator* AutoRegisterCombatObject_CombatPathingSearchArea_scalar_deleting_dtor(SearchAreaCreator* creator, uint32_t flags)
{
    creator->SearchAreaCreator::~SearchAreaCreator();
    if (flags & 1)
        GameHeapFree(creator);
    return creator;
}
}   // namespace ns_AutoRegisterCombatObject_CombatPathingSearchArea_scalar_deleting_dtor

// @f4 0x1411f2c80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingDebugData {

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
//   AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathingDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingDebugData

// @f4 0x1411f2cd0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestAdapter {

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
//   AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestAdapter_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestAdapter

// @f4 0x1411f2d20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestMultiGoal {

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
//   AutoRegisterCreator<CombatPathingRequestMultiGoal, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestMultiGoal_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestMultiGoal

// @f4 0x1411f2d70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestStandard {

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
//   AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestStandard

// @f4 0x1411f2dc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingSearchArea {
// AutoRegisterCreator<CombatPathingSearchArea,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'  // src: PDB 1.10.155
// Restores the creator's vftable and, when the delete flag is set, frees it through the memory manager.

struct AutoRegisterCreator
{
    const void* vftable;  // +0x00
};

extern const unsigned char IBSTCreator_CombatObjectBase_vftable[];  // IBSTCreator<CombatObjectBase>::`vftable'
extern unsigned char MemoryManager_Instance_cbuffer[];        // memory manager initialization buffer
extern unsigned int MemoryManager_Instance_uiinitFence;           // memory manager initialization fence

extern void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);  // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);              // MemoryManager::UpdateInitState

AutoRegisterCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatPathingSearchArea(AutoRegisterCreator* self, int flags)
{
    self->vftable = IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingSearchArea

// @f4 0x1411f2e10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingDebugData {
extern const unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_Deallocate(unsigned char* a1, void* a2, bool a3);
extern void MemoryManager_UpdateInitState(unsigned char* a1, unsigned* a2);

// Scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<
// CombatPathingDebugData, CombatObjectBase>, BSTCreateFactoryManager<
// unsigned int, CombatObjectBase, 512> >  // src: PDB 1.10.155
struct CombatFactoryRegistrar {
    const unsigned char* vftable;
};

CombatFactoryRegistrar* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingDebugData(CombatFactoryRegistrar* self, char flags)
{
    self->vftable = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingDebugData

// @f4 0x1411f2e60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestAdapter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestAdapter(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestAdapter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestAdapter

// @f4 0x1411f2eb0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestMultiGoal {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestMultiGoal(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestMultiGoal(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestMultiGoal

// @f4 0x1411f2f00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestStandard(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestStandard

// @f4 0x1411f2f50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingSearchArea {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathingSearchArea(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathingSearchArea(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingSearchArea

// @f4 0x1411f2fa0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestMultiGoal {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestMultiGoal(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestMultiGoal(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestMultiGoal

// @f4 0x1411f2ff0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestStandard(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestStandard(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingRequestStandard

// @f4 0x1411f3040
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestAdapter {
// AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestAdapter: scalar deleting destructor for
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter, BSPathingRequest, 64>
// // src: PDB 1.10.155

extern const unsigned char IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_Deallocate(void* a1, void* a2, bool a3);
extern "C" void MemoryManager_UpdateInitState(void* a1, unsigned* a2);

struct PathingFactoryHolder
{
    const unsigned char* vftable; // 0x0
};

PathingFactoryHolder* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestAdapter(PathingFactoryHolder* thisPtr, char flags)
{
    thisPtr->vftable = IBSTCreator_BSPathingRequest_vftable;
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestAdapter

// @f4 0x1411f3090
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestMultiGoal {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestMultiGoal(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestMultiGoal(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestMultiGoal

// @f4 0x1411f30e0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestStandard(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingRequestStandard

// @f4 0x1411f3130
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingDebugData {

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
//   BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathingDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingDebugData

// @f4 0x1411f3180
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestAdapter {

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
//   BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestAdapter_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestAdapter

// @f4 0x1411f31d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestMultiGoal {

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
//   BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestMultiGoal_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestMultiGoal

// @f4 0x1411f3220
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestStandard {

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
//   BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestStandard

// @f4 0x1411f3270
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingSearchArea {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class SearchAreaCreator : public IBSTCreator<CombatObjectBase>
{
public:
    SearchAreaCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatPathingSearchArea(uint32_t deleteFlags);
};

SearchAreaCreator* SearchAreaCreator::BSTDerivedCreator_scalar_deleting_dtor_CombatPathingSearchArea(uint32_t deleteFlags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingSearchArea

// @f4 0x1411f32c0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(void* apArg1, int apArg2)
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f3320
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(void* apArg1, int apArg2)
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard

// @f4 0x1411f3380
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal(void* apArg1, int apArg2)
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
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal

// @f4 0x1411f33e0
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal {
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

Object* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal(Object* apThis, unsigned int auiFlags)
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
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyMultiGoal

// @f4 0x1411f3450
namespace ns_CombatPathingDebugData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathingDebugData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingDebugData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPathingDebugData_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathingDebugData_scalar_deleting_dtor

// @f4 0x1411f34b0
namespace ns_CombatPathingLocationWeightedGoal_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*, int);

void* CombatPathingLocationWeightedGoal_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathingLocationWeightedGoal_scalar_deleting_dtor

// @f4 0x1411f3510
namespace ns_CombatPathingRequest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPathingRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathingRequest_scalar_deleting_dtor

// @f4 0x1411f3570
namespace ns_CombatPathingRequestAdapter_scalar_deleting_dtor {
struct CombatPathingRequestAdapter;
struct BSPathingRequest;

struct CombatPathingRequestAdapter
{
    uint8_t pad0[0x168];
    BSPathingRequest* spRequest; // +0x168
};

struct BSPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* CombatPathingRequest_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequestAdapter_scalar_deleting_dtor(CombatPathingRequestAdapter* apArg1, int apArg2)
{
    if (apArg1->spRequest != 0)
    {
        BSPathingRequest* value = apArg1->spRequest;
        if (_InterlockedDecrement((long*)&apArg1->spRequest->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    CombatPathingRequest_dtor(apArg1);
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
}   // namespace ns_CombatPathingRequestAdapter_scalar_deleting_dtor

// @f4 0x1411f35f0
namespace ns_CombatPathingRequestMultiGoal_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct CombatPathingRequestMultiGoal
{
    void CombatPathingRequestMultiGoal_dtor();
    CombatPathingRequestMultiGoal* CombatPathingRequestMultiGoal_scalar_deleting_dtor(uint32_t flags);
};

CombatPathingRequestMultiGoal* CombatPathingRequestMultiGoal::CombatPathingRequestMultiGoal_scalar_deleting_dtor(uint32_t flags)
{
    CombatPathingRequestMultiGoal_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatPathingRequestMultiGoal_scalar_deleting_dtor

// @f4 0x1411f3650
namespace ns_CombatPathingRequestStandard_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequestStandard_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPathingRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathingRequestStandard_scalar_deleting_dtor

// @f4 0x1411f36b0
namespace ns_CombatPathingDebugData_PathData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathingDebugData_PathData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingDebugData_PathData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPathingDebugData_PathData_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathingDebugData_PathData_scalar_deleting_dtor

// @f4 0x1411f3730  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_Add {
struct AllocatorVtable;
extern const AllocatorVtable BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const AllocatorVtable BSTArrayBase_IAllocatorFunctor_vftable;

struct AllocatorFunctor
{
    const AllocatorVtable* dispatch;
    void* allocator;
};

struct EntryCore
{
    uint32_t id;
    uint32_t flags;
    uint32_t type;
    void* owner;
    void* context;
    void* resource;
    uint16_t category;
    uint8_t priority;
    bool enabled;
};

EntryCore* BSPathingLocation_ctor_2(EntryCore* destination, const EntryCore* source);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, AllocatorFunctor* allocator, uint32_t capacity, uint32_t stride);

struct CombatPathingLocationWeightedGoal : EntryCore
{
    uint32_t fRadius;
    uint32_t slot;
    uint32_t fCost;
    uint32_t sequence;

    CombatPathingLocationWeightedGoal(const CombatPathingLocationWeightedGoal& other) throw()
    {
        BSPathingLocation_ctor_2(this, &other);
        fRadius = other.fRadius;
        fCost = other.fCost;
    }
};

struct EntryArray
{
    CombatPathingLocationWeightedGoal* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_Add(const CombatPathingLocationWeightedGoal& entry);
};

uint32_t EntryArray::BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_Add(const CombatPathingLocationWeightedGoal& aValue)
{
    AllocatorFunctor allocator = { &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, capacity, sizeof(CombatPathingLocationWeightedGoal));
    allocator.dispatch = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != UINT32_MAX)
        new (entries + index) CombatPathingLocationWeightedGoal(aValue);
    return index;
}
}   // namespace ns_BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_Add

// @f4 0x1411f4230  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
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
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f4290  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyMultiGoal {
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
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyMultiGoal(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyMultiGoal

// @f4 0x1411f4580  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_Clear {
struct CombatPathingDebugData_PathData;  // CombatPathingDebugData::PathData

// BSTArray<CombatPathingDebugData::PathData*, BSTArrayHeapAllocator>
struct CombatPathingDebugData_PathDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatPathingDebugData_PathDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_Clear

// @f4 0x1411f45b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSNavmeshTriLocation_uchar {
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUchar;  // BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>

// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>, BSTArrayHeapAllocator>
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSNavmeshTriLocation_uchar

// @f4 0x1411f45e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_BSNavmeshTriLocation {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_BSNavmeshTriLocation

// @f4 0x1411f4610  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_Clear {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshEdgeHandleArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_Clear

// @f4 0x1411f4640  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_Clear {
struct BSNavmeshTriLocation;  // BSNavmeshTriLocation

// BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshTriLocationArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_Clear

// @f4 0x1411f4670  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_Clear {
struct ArrayEntry {
    uint64_t storage[7];
    void BSPathingLocation_dtor();
};

struct EntryArray {
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_BSPathingStart_BSTArrayHeapAllocator_Clear(bool releaseStorage);
};

void EntryArray::BSTArray_BSPathingStart_BSTArrayHeapAllocator_Clear(bool abFreeMemory)
{
    ArrayEntry* entry = entries;
    if (entry) {
        uint32_t entryCount = count;
        if (entryCount) {
            size_t remaining = entryCount;
            do {
                entry->BSPathingLocation_dtor();
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate();
        count = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_Clear

// @f4 0x1411f46e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_Clear {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_Clear

// @f4 0x1411f48e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatPathingRequestAdapter_BSPathingRequest_Create {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);


class BSPathingRequest_ctor_
{
public:
    BSPathingRequest_ctor_() throw();
    virtual void Dummy0();
    char pad08[0x140 - 8];
};

struct Ptr { Ptr() throw() : p(0) {} void* p; };

struct Limits { Limits() throw() : lo(3.402823466e+38f), hi(3.402823466e+38f) {} float lo; float hi; };

class __declspec(novtable) Mid : public BSPathingRequest_ctor_
{
public:
    Mid() throw()
        : field140(0), field148(0), field158(0), field160(0) {}
    void* field140;
    uint32_t field148;
    Limits limits;
    void* field158;
    void* field160;
};

// src: RTTI (vtable ??_7CombatPathingRequestAdapter@@6B@)
class CombatPathingRequestAdapter : public Mid
{
public:
    CombatPathingRequestAdapter() throw() {}
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    virtual void Dummy0();

    Ptr field168;
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* Create();
};

template <>
BSPathingRequest* BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>::Create()
{
    return (BSPathingRequest*)new CombatPathingRequestAdapter();
}
}   // namespace ns_BSTDerivedCreator_CombatPathingRequestAdapter_BSPathingRequest_Create

// @f4 0x1411f4980  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatPathingRequestMultiGoal_BSPathingRequest_Create {
class MemoryManager;
class CombatPathingRequestMultiGoal;
class BSPathingRequest;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern CombatPathingRequestMultiGoal* CombatPathingRequestMultiGoal_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual CombatPathingRequestMultiGoal* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
CombatPathingRequestMultiGoal* BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x1a0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return CombatPathingRequestMultiGoal_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_CombatPathingRequestMultiGoal_BSPathingRequest_Create

// @f4 0x1411f49d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatPathingRequestStandard_BSPathingRequest_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class BSPathingAvoidNodeArray;



struct BSPathingRequest;
extern void BSPathingRequest_ctor(BSPathingRequest*) throw();
struct __declspec(novtable) BSPathingRequest {
    BSPathingRequest() { BSPathingRequest_ctor(this); }
    virtual ~BSPathingRequest();
    unsigned refCount;
    unsigned __int64 Start[7];
    BSPathingGoal Goal;
    struct {
        BSPathingAvoidNodeArray* spAvoidNodeArray;
        unsigned __int64 AreaRestrictions[2];
    } Restrictions;
    unsigned __int64 SearchParameters[2];
    struct {
        unsigned __int64 movementAttributes[3];
        unsigned uiFlags;
    } ActorAttributes;
    struct {
        unsigned __int64 Actors[3];
        unsigned uiFlags;
    } ActorAvoidanceParameters;
    IMovementParameters* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};


class CombatPathingSearchArea;

template<unsigned Bits, unsigned AgeShift>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T> class CombatFlagsT {
    T value;
public:
    CombatFlagsT() : value(0) {}
};
template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
};

class __declspec(novtable) CombatPathingRequest : public BSPathingRequest {
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight, fSearchRadius, fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spUpdatingPath;
    CombatPathingRequest()
        : fTargetHeight(0.0f), fSearchRadius(FLT_MAX), fSearchDistance(FLT_MAX) {}
};
class CombatPathingRequestStandard : public CombatPathingRequest {
public:
    virtual ~CombatPathingRequestStandard();
};
template<class D, class B> class BSTDerivedCreator : public IBSTCreator<B> {
public:
    virtual B* Create() const;
};

template<>
// src: PC_PDB_2019 0x1411f49d0
BSPathingRequest* BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatPathingRequestStandard), 0, false);
    return new (storage) CombatPathingRequestStandard;
}
}   // namespace ns_BSTDerivedCreator_CombatPathingRequestStandard_BSPathingRequest_Create

// @f4 0x1411f4b00  game/ai/combat/CombatPathingRequest.h:184
namespace ns_CombatPathingRequestStandard_CreateBuilder {

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* CombatPathingRequestStandard_CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestStandard(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CombatPathingRequestStandard_CreateBuilder(void* arspSolution)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestStandard(this, arspSolution);
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestStandard(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestStandard_CreateBuilder

// @f4 0x1411f4b10  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyMultiGoal {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyMultiGoal;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyMultiGoal
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyMultiGoal* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyMultiGoal* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyMultiGoal(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyMultiGoal* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x210, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(memory, self, &self->owner);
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
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyMultiGoal;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyMultiGoal

// @f4 0x1411f5390  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatPathingDebugData_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411f53b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatPathingRequestAdapter_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411f53d0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatPathingRequestMultiGoal_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411f53f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatPathingRequestStandard_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411f5410  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatPathingSearchArea_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411f5430  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatPathingDebugData()
{
}

// @f4 0x1411f5440  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSNavmeshTriLocation_uchar()
{
}

// @f4 0x1411f5450  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple_BSNavmeshTriLocation()
{
}

// @f4 0x1411f5460  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1411f5470  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1411f5480  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_DestructItems {
// BSPathingStart (56 bytes)
struct BSPathingStart {
    // BSPathingStart::~BSPathingStart  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_dtor();

    uint8_t bytes[56];
};

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingStartArray::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPathingStart* item = &static_cast<BSPathingStart*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSPathingLocation_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_DestructItems

// @f4 0x1411f54c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_CombatPathingLocationWeightedGoal {
struct Element;
void BSPathingLocation_dtor(Element* element) throw();

// A 0x40-byte element with its own destructor.
struct Element {
    ~Element() { BSPathingLocation_dtor(this); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct ElementArray {
    void BSTArray_DestructItems_CombatPathingLocationWeightedGoal(uint32_t start, uint32_t count);

    Element* data;
};

// Destroys `count` elements starting at index `start`.
void ElementArray::BSTArray_DestructItems_CombatPathingLocationWeightedGoal(uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* elements = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        elements[i].~Element();
    }
}
}   // namespace ns_BSTArray_DestructItems_CombatPathingLocationWeightedGoal

// @f4 0x1411f5500  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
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

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f5530  game/ai/combat/CombatPathBuilder.inl:378
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}

// @f4 0x1411f5560  game/ai/combat/CombatPathingRequest.h:183
namespace ns_CombatPathingRequestStandard_GetBuilderType {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x1411f5560

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char str_CombatPathBuilderStandard[];  // "CombatPathBuilderStandard"
extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiFirstClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiLastClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiNoneClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestStandard_GetBuilderType

// @f4 0x1411f5640  game/ai/combat/CombatPathingRequest.h:326
namespace ns_CombatPathingDebugData_GetClassType {
extern uint32_t CombatPathingDebugData_GetClassType_local_static_guard, CombatPathingDebugData_GetClassType_uiclassType;
extern const char str_CombatPathingDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingDebugData; caches the registered type ID.
uint32_t CombatPathingDebugData_GetClassType() {
    if (!(CombatPathingDebugData_GetClassType_local_static_guard & 1)) {
        CombatPathingDebugData_GetClassType_local_static_guard |= 1;
        return CombatPathingDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathingDebugData);
    }
    return CombatPathingDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingDebugData_GetClassType

// @f4 0x1411f5680  game/ai/combat/CombatPathingRequest.h:203
namespace ns_CombatPathingRequestAdapter_GetClassType {
extern unsigned int CombatPathingRequestAdapter_GetClassType_local_static_guard;
extern unsigned int CombatPathingRequestAdapter_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingRequestAdapter", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingRequestAdapter()
{
    if (!(CombatPathingRequestAdapter_GetClassType_local_static_guard & 1))
    {
        CombatPathingRequestAdapter_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingRequestAdapter", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestAdapter_GetClassType_uiclassType = crc;
    }
    return CombatPathingRequestAdapter_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestAdapter_GetClassType

// @f4 0x1411f56d0  game/ai/combat/CombatPathingRequest.h:255
namespace ns_CombatPathingRequestMultiGoal_GetClassType {
extern unsigned int CombatPathingRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathingRequestMultiGoal_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingRequestMultiGoal", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingRequestMultiGoal()
{
    if (!(CombatPathingRequestMultiGoal_GetClassType_local_static_guard & 1))
    {
        CombatPathingRequestMultiGoal_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingRequestMultiGoal", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestMultiGoal_GetClassType_uiclassType = crc;
    }
    return CombatPathingRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestMultiGoal_GetClassType

// @f4 0x1411f5720  game/ai/combat/CombatPathingRequest.h:186
namespace ns_CombatPathingRequestStandard_GetClassType {
extern uint32_t CombatPathingRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingRequestStandard_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, uint32_t length, uint32_t seed);

// Type identifier of the standard combat pathing request: the hash of its name, computed on first use.
uint32_t CombatPathingRequestStandard_GetClassType()
{
    if (!(CombatPathingRequestStandard_GetClassType_local_static_guard & 1))
    {
        CombatPathingRequestStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingRequestStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestStandard_GetClassType_uiclassType = hash;
    }
    return CombatPathingRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestStandard_GetClassType

// @f4 0x1411f5770  game/ai/combat/CombatPathingRequest.h:80
namespace ns_CombatPathingSearchArea_GetClassType {
extern uint32_t CombatPathingSearchArea_GetClassType_local_static_guard, CombatPathingSearchArea_GetClassType_uiclassType;
extern const char str_CombatPathingSearchArea[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingSearchArea; caches the registered type ID.
uint32_t CombatPathingSearchArea_GetClassType() {
    if (!(CombatPathingSearchArea_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchArea_GetClassType_local_static_guard |= 1;
        return CombatPathingSearchArea_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathingSearchArea);
    }
    return CombatPathingSearchArea_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchArea_GetClassType

// @f4 0x1411f57b0  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingGoalPolicyLocation[];
extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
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

// @f4 0x1411f5830  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingGoalPolicyLocation[];
extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyLocation_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyMultiGoal(uint8_t* obj, uint32_t id)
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

// @f4 0x1411f6480  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingSearchPolicyStandard[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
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

// @f4 0x1411f6500  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingSearchPolicyStandard[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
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

// @f4 0x1411f65d0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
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

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(LocalIg::Search* self, LocalIg::Node* apNode) {
    uint32_t res = static_cast<uint8_t>((apNode->navmesh == self->goalNavmesh && apNode->triIndex == self->goalTriIndex) ? 1 : 0);
    if (res == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (res == 2) {
        self->bestGoal = apNode;
    }
    return res == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f6640  game/ai/combat/CombatPathBuilder.inl:465
struct HandleEvent
{
    uint64_t unk00;
    void* owner;
    uint16_t index;
};

struct EventTracker
{
    uint8_t unk000[0x1c0];
    const HandleEvent* pending;
    uint8_t unk1c8[0x10];
    void* owner;
    uint16_t index;

    bool IsTracked(const HandleEvent* event) const { return event->owner == owner && event->index == index; }

    void CombatNavmeshSearch_AddWaypoint(const HandleEvent* event);
    void AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
    bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(const HandleEvent* event);
};

// Classifies the event against the tracked owner/index pair and reacts to the result.
bool EventTracker::CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(const HandleEvent* event)
{
    int kind = IsTracked(event);
    if (kind == 5) {
        CombatNavmeshSearch_AddWaypoint(event);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
    } else if (kind == 2) {
        pending = event;
    }
    return kind == 1;
}

// @f4 0x1411f6760  bspathfinding/bspathingstreamhelper.h:150
namespace ns_BSPathingStream_Trait_BSNavmeshTriLocation_Read {
struct BSPathingStreamRead {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};
struct BSNavmeshInfoMap {
    virtual void Unk_00();
    virtual void GetNavMeshInfoFixID();
    virtual __int64 GetNavmeshInfo(int);
};
typedef void (*Callback)(__int64, __int64);
typedef unsigned char (*Callback2)(__int64, __int64);

extern __int64 BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

unsigned char BSPathingStream_Trait_BSNavmeshTriLocation_Read(__int64 obj, __int64 arVal)
{
    int value2;
    __int64 ptr;
    *(__int64*)obj;
    __int64 value = (__int64)&value2;
    value2 = 0;
    ((BSPathingStreamRead*)obj)->Unk_0C(value);
    unsigned int value3 = value2;
    if (value3 != 0) {
        ptr = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
        *(__int64*)ptr;
        *(__int64*)arVal = ((BSNavmeshInfoMap*)ptr)->GetNavmeshInfo((int)value3);
    } else {
        *(int*)arVal = 0;
        *(int*)(arVal + 4) = 0;
    }
    ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x30))(obj, arVal + 8);
    ((Callback)*(__int64*)((char*)*(__int64*)obj + 8))(obj, arVal + 16);
    ((Callback)*(__int64*)((char*)*(__int64*)obj + 8))(obj, arVal + 20);
    ((Callback2)*(__int64*)((char*)*(__int64*)obj + 8))(obj, arVal + 24);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriLocation_Read

// @f4 0x1411f6830  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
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
    const T& operator[](uint32_t i) const { return data[i]; }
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

extern int32_t BSTArray_ForEach_lambda_3763d2dd(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_3763d2dd(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_3763d2dd(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyMultiGoal {
public:
    uint8_t unk00[0x18];
    NiPoint3 GoalLocation;
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411f6830
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
                NiPoint3 goalLocation = this->GoalLocation;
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f6ae0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard {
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

extern int32_t BSTArray_ForEach_lambda_3763d2dd(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_3763d2dd(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_3763d2dd(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyMultiGoal {
public:
    uint8_t unk00[0x18];
    NiPoint3 GoalLocation;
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

// src: PC_PDB_2019 0x1411f6ae0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard >::Search()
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
                NiPoint3 goalLocation = this->GoalLocation;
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard

// @f4 0x1411f6fe0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_CombatPathingLocationWeightedGoal {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_CombatPathingLocationWeightedGoal(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_CombatPathingLocationWeightedGoal(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 64);
}
}   // namespace ns_BSTArray_SetAllocSize_CombatPathingLocationWeightedGoal

// @f4 0x1411f7060  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_SetSize

// @f4 0x1411f70f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSNavmeshTriLocation_uchar {
struct Array
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

bool BSTArrayHeapAllocator_Allocate(Array* array, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(Array* array, uint32_t capacity, uint32_t size,
                  uint32_t start, uint32_t offset, uint32_t entrySize);

bool BSTArray_SetSize_BSNavmeshTriLocation(Array* array, uint32_t aiNewSize)
{
    const uint32_t entrySize = 0x48;
    bool success = true;
    if (!aiNewSize)
    {
        if (array->entries)
            array->size = aiNewSize;
    }
    else
    {
        const uint32_t size = array->size;
        if (aiNewSize == size)
        {
            success = aiNewSize == size;
        }
        else if (aiNewSize > array->capacity)
        {
            if (!array->capacity)
                success = BSTArrayHeapAllocator_Allocate(array, aiNewSize, entrySize);
            else
                success = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, size, 0, 0, entrySize);
        }
    }
    if (success)
        array->size = aiNewSize;
    return success;
}
}   // namespace ns_BSTArray_SetSize_BSNavmeshTriLocation_uchar

// @f4 0x1411f7180  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSTTuple_BSNavmeshTriLocation {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 64  /* sizeof(BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 64  /* sizeof(BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BSTTuple_BSNavmeshTriLocation

// @f4 0x1411f7210  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetSize {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSFastNavmeshTriLocationArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 32  /* sizeof(BSFastNavmeshTriLocation) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 32  /* sizeof(BSFastNavmeshTriLocation) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetSize

// @f4 0x1411f72a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_SetSize {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshEdgeHandleArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24  /* sizeof(BSNavmeshEdgeHandle) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(BSNavmeshEdgeHandle) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSNavmeshEdgeHandle_BSTArrayHeapAllocator_SetSize

// @f4 0x1411f7330  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_SetSize {
struct RecordArray;
bool BSTArrayHeapAllocator_Allocate(RecordArray* array, uint32_t capacity, uint32_t elementSize);
bool BSTArrayHeapAllocator_Reallocate(RecordArray* array, uint32_t capacity, uint32_t usedCount, uint32_t first,
                   uint32_t last, uint32_t elementSize);

struct RecordArray
{
    void* data;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

    bool BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

// Sets the element count, growing the allocation when it is too small.
bool RecordArray::BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
        {
            size = aiNewSize;
        }
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x20);
        else
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 0x20);
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_BSNavmeshTriLocation_BSTArrayHeapAllocator_SetSize

// @f4 0x1411f73c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_SetSize {
struct Element64 {
    char bytes[0x40];
};

struct ElementArray64;

void BSPathingLocation_dtor(Element64* element);
void BSTArray_ConstructDefaultItems_CombatPathingLocationWeightedGoal(ElementArray64* self, uint32_t index, uint32_t count);
void BSTArray_DestructItems_CombatPathingLocationWeightedGoal(ElementArray64* self, uint32_t index, uint32_t count);
bool BSTArrayHeapAllocator_Allocate(ElementArray64* self, uint32_t newCapacity, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(ElementArray64* self, uint32_t newCapacity, uint32_t front, uint32_t shift, uint32_t back, uint32_t itemSize);

struct ElementArray64 {
    Element64* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    bool Resize(uint32_t newSize);
};

bool ElementArray64::Resize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        Element64* it = data;
        if (it) {
            uint32_t count = size;
            if (count != 0) {
                uint64_t remaining = count;
                do {
                    BSPathingLocation_dtor(it);
                    ++it;
                    --remaining;
                } while (remaining != 0);
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x40);
            } else {
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 0x40);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems_CombatPathingLocationWeightedGoal(this, size, aiNewSize - size);
            }
        } else if (aiNewSize < size) {
            BSTArray_DestructItems_CombatPathingLocationWeightedGoal(this, aiNewSize, size - aiNewSize);
        } else {
            BSTArray_ConstructDefaultItems_CombatPathingLocationWeightedGoal(this, size, aiNewSize - size);
        }
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_CombatPathingLocationWeightedGoal_BSTArrayHeapAllocator_SetSize

// @f4 0x1411f74b0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f7500  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard

// @f4 0x1411f7550  bspathfinding/bspathingstreamhelper.h:144
namespace ns_BSPathingStream_Trait_BSNavmeshTriLocation_Write {
struct BSPathingStreamWrite {
    void** vtable;
};

struct BSNavmeshTriLocation {
    uint32_t* pNavMeshInfo;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t pad0c;
    float Location_x;
    float Location_y;
    float Location_z;
};

extern "C" bool BSPathingStream_Trait_BSNavmeshTriLocation_Write(BSPathingStreamWrite* arStream, BSNavmeshTriLocation* arVal)
{
    uint32_t* p = arVal->pNavMeshInfo;
    uint32_t value = 0;
    if (p != nullptr) {
        value = *p;
    }
    typedef void (*VFunc58)(void*, uint32_t);
    typedef void (*VFunc30)(void*, uint16_t);
    typedef void (*VFunc08)(void*, float);
    void** vtable = arStream->vtable;
    reinterpret_cast<VFunc58>(vtable[0x58 / 8])(arStream, value);
    vtable = arStream->vtable;
    reinterpret_cast<VFunc30>(vtable[0x30 / 8])(arStream, arVal->usTriangle);
    vtable = arStream->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(arStream, arVal->Location_x);
    vtable = arStream->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(arStream, arVal->Location_y);
    vtable = arStream->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(arStream, arVal->Location_z);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriLocation_Write

// @f4 0x142ac0720  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingRequest();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingRequest() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatPathingRequest);
}

// @f4 0x142ac0750  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatPathingRequest()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac0760  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingRequest {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingRequest();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingRequest()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingRequest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingRequest

// @f4 0x142ac0770  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingRequest {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingRequest();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingRequest()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingRequest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingRequest

// @f4 0x142ac0780  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingRequest {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingRequest();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingRequest()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingRequest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingRequest

// @f4 0x142ac0790  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatPathingRequest {
extern float DEG_1_CombatPathingRequest;
extern float real_41700000;
extern float DEG_15_CombatPathingRequest;

void init_DEG_15_CombatPathingRequest()
{
	DEG_15_CombatPathingRequest = real_41700000 * DEG_1_CombatPathingRequest;
}
}   // namespace ns_init_DEG_15_CombatPathingRequest

// @f4 0x142ac07b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatPathingRequest {
extern float DEG_TO_RAD_CombatPathingRequest;
extern float DEG_1_CombatPathingRequest;

void init_DEG_1_CombatPathingRequest()
{
    DEG_1_CombatPathingRequest = DEG_TO_RAD_CombatPathingRequest;
}
}   // namespace ns_init_DEG_1_CombatPathingRequest

// @f4 0x142ac07d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatPathingRequest[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatPathingRequest()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatPathingRequest, 0);
}

// @f4 0x142ac07e0  game/ai/combat/CombatPathingRequest.cpp:79
namespace ns_init_autoRegisterCombatPathingRequestAdapter {
extern int CombatPathingRequestAdapter_GetClassType_local_static_guard;
extern int CombatPathingRequestAdapter_GetClassType_uiclassType;
extern unsigned char autoRegisterCombatPathingRequestAdapter[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestAdapter(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterCombatPathingRequestAdapter();

void init_autoRegisterCombatPathingRequestAdapter()
{
    if ((CombatPathingRequestAdapter_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingRequestAdapter_GetClassType_local_static_guard = CombatPathingRequestAdapter_GetClassType_local_static_guard | 1;
        int local = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&local, "CombatPathingRequestAdapter", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestAdapter_GetClassType_uiclassType = local;
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestAdapter(autoRegisterCombatPathingRequestAdapter, CombatPathingRequestAdapter_GetClassType_uiclassType);
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestAdapter);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestAdapter

// @f4 0x142ac0850  game/ai/combat/CombatPathingRequest.cpp:80
namespace ns_init_autoRegisterCombatPathingRequestMultiGoal {
extern int CombatPathingRequestMultiGoal_GetClassType_uiclassType;
extern int CombatPathingRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned char autoRegisterCombatPathingRequestMultiGoal[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestMultiGoal(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterCombatPathingRequestMultiGoal();

void init_autoRegisterCombatPathingRequestMultiGoal()
{
    int value;
    {
        int tmp;
        if ((CombatPathingRequestMultiGoal_GetClassType_local_static_guard & 1) == 0)
        {
            tmp = 0;
            CombatPathingRequestMultiGoal_GetClassType_local_static_guard = CombatPathingRequestMultiGoal_GetClassType_local_static_guard | 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingRequestMultiGoal", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingRequestMultiGoal_GetClassType_uiclassType = tmp;
            value = tmp;
        }
        else
        {
            value = CombatPathingRequestMultiGoal_GetClassType_uiclassType;
        }
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestMultiGoal(autoRegisterCombatPathingRequestMultiGoal, value);
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestMultiGoal);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestMultiGoal

// @f4 0x142ac08c0  game/ai/combat/CombatPathingRequest.cpp:84
namespace ns_init_autoRegisterCombatPathingRequestMultiGoalBuilder {
extern int CombatPathingRequestMultiGoal_GetClassType_uiclassType;
extern int CombatPathingRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned char autoRegisterCombatPathingRequestMultiGoalBuilder[];
void AutoRegisterPathBuilderFactory_ctor_CombatPathingRequestMultiGoal(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterCombatPathingRequestMultiGoalBuilder();

void init_autoRegisterCombatPathingRequestMultiGoalBuilder()
{
    int value;
    {
        int tmp;
        if ((CombatPathingRequestMultiGoal_GetClassType_local_static_guard & 1) == 0)
        {
            tmp = 0;
            CombatPathingRequestMultiGoal_GetClassType_local_static_guard = CombatPathingRequestMultiGoal_GetClassType_local_static_guard | 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingRequestMultiGoal", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingRequestMultiGoal_GetClassType_uiclassType = tmp;
            value = tmp;
        }
        else
        {
            value = CombatPathingRequestMultiGoal_GetClassType_uiclassType;
        }
    }
    AutoRegisterPathBuilderFactory_ctor_CombatPathingRequestMultiGoal(autoRegisterCombatPathingRequestMultiGoalBuilder, value);
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestMultiGoalBuilder);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestMultiGoalBuilder

// @f4 0x142ac0930  game/ai/combat/CombatPathingRequest.cpp:78
namespace ns_init_autoRegisterCombatPathingRequestStandard {
// The cached name id and its one-time-init state.  src: reasoned name
extern "C" int CombatPathingRequestStandard_GetClassType_uiclassType;
extern "C" unsigned int CombatPathingRequestStandard_GetClassType_local_static_guard;

// The table the id is registered in.  src: reasoned name
extern "C" char autoRegisterCombatPathingRequestStandard[];

// The request name and the name record's address.  src: string in the executable
extern "C" char str_CombatPathingRequestStandard[];  // "CombatPathingRequestStandard"
extern "C" char atexit_autoRegisterCombatPathingRequestStandard[];

// Resolves a named request id.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_char_ForceCaseMode(int* aOut, const char* aName, unsigned int aFlags, unsigned int aMode);

// Registers the id in the table.  src: reasoned name
extern "C" void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestStandard(void* aTable, int aId);

// The registration entry point.  src: reasoned name
extern "C" void atexit_atonexit(void* aName);

// Registers the standard combat-pathing request.
// src: reasoned name
void init_autoRegisterCombatPathingRequestStandard()
{
    int id;
    if ((CombatPathingRequestStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingRequestStandard_GetClassType_local_static_guard |= 1;
        int value = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&value, str_CombatPathingRequestStandard, BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingRequestStandard_GetClassType_uiclassType = value;
        id = value;
    }
    else
    {
        id = CombatPathingRequestStandard_GetClassType_uiclassType;
    }

    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingRequestStandard(autoRegisterCombatPathingRequestStandard, id);
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestStandard);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestStandard

// @f4 0x142ac09a0  game/ai/combat/CombatPathingRequest.cpp:83
namespace ns_init_autoRegisterCombatPathingRequestStandardBuilder {
extern int CombatPathingRequestStandard_GetClassType_uiclassType;
extern int CombatPathingRequestStandard_GetClassType_local_static_guard;
extern unsigned char autoRegisterCombatPathingRequestStandardBuilder[];
void AutoRegisterPathBuilderFactory_ctor_CombatPathingRequestStandard(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterCombatPathingRequestStandardBuilder();

void init_autoRegisterCombatPathingRequestStandardBuilder()
{
    int value;
    {
        int tmp;
        if ((CombatPathingRequestStandard_GetClassType_local_static_guard & 1) == 0)
        {
            tmp = 0;
            CombatPathingRequestStandard_GetClassType_local_static_guard = CombatPathingRequestStandard_GetClassType_local_static_guard | 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingRequestStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingRequestStandard_GetClassType_uiclassType = tmp;
            value = tmp;
        }
        else
        {
            value = CombatPathingRequestStandard_GetClassType_uiclassType;
        }
    }
    AutoRegisterPathBuilderFactory_ctor_CombatPathingRequestStandard(autoRegisterCombatPathingRequestStandardBuilder, value);
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestStandardBuilder);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestStandardBuilder

// @f4 0x142ac0a10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathingRequest {
extern float fHk2BSScaleSC_CombatPathingRequest;
extern float fBS2HkScaleSC_CombatPathingRequest;

float init_bhkConvert_fBS2HkScaleSC_CombatPathingRequest()
{
    fBS2HkScaleSC_CombatPathingRequest = 1.0f / fHk2BSScaleSC_CombatPathingRequest;
    return 1.0f / fHk2BSScaleSC_CombatPathingRequest;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatPathingRequest

// @f4 0x142ac0a30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathingRequest {
extern float DEG_15_CombatPathingRequest;
extern float fMaxAngleToConsiderForwardC_CombatPathingRequest;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathingRequest()
{
    fMaxAngleToConsiderForwardC_CombatPathingRequest = DEG_15_CombatPathingRequest;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatPathingRequest

// @f4 0x142ac0a50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathingRequest {
extern float DEG_1_CombatPathingRequest;
extern float fSmallAngleS_CombatPathingRequest;

void init_Movement_Constants_fSmallAngleS_CombatPathingRequest()
{
    fSmallAngleS_CombatPathingRequest = DEG_1_CombatPathingRequest;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatPathingRequest

// @f4 0x142ac0a70  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatPathingRequest;
extern float fSmallAngleSpeedS_CombatPathingRequest;

void init_Movement_Constants_fSmallAngleSpeedS_CombatPathingRequest()
{
    fSmallAngleSpeedS_CombatPathingRequest = DEG_1_CombatPathingRequest;
}

// @f4 0x142ac0a90  game/ai/combat/CombatPathingRequest.cpp:88
namespace ns_init_registerCombatPathingDebugData {
extern unsigned char registerCombatPathingDebugData[];
void AutoRegisterCombatObject_CombatPathingDebugData_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatPathingDebugData();

void init_registerCombatPathingDebugData()
{
    AutoRegisterCombatObject_CombatPathingDebugData_ctor(registerCombatPathingDebugData);
    atexit_atonexit(atexit_registerCombatPathingDebugData);
}
}   // namespace ns_init_registerCombatPathingDebugData

// @f4 0x142ac0ab0  game/ai/combat/CombatPathingRequest.cpp:87
namespace ns_init_registerCombatPathingSearchArea {
extern unsigned char registerCombatPathingSearchArea[];
void AutoRegisterCombatObject_CombatPathingSearchArea_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatPathingSearchArea();

void init_registerCombatPathingSearchArea()
{
    AutoRegisterCombatObject_CombatPathingSearchArea_ctor(registerCombatPathingSearchArea);
    atexit_atonexit(atexit_registerCombatPathingSearchArea);
}
}   // namespace ns_init_registerCombatPathingSearchArea

// @f4 0x142ac0ad0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathingRequest {
extern float fBS2HkScaleSC_CombatPathingRequest;
extern float vBS2HkScaleSC_CombatPathingRequest;
extern float vBS2HkScaleSC_m128_f32_1_CombatPathingRequest;
extern float vBS2HkScaleSC_m128_f32_2_CombatPathingRequest;

void init_bhkConvert_vBS2HkScaleSC_CombatPathingRequest()
{
	vBS2HkScaleSC_CombatPathingRequest = fBS2HkScaleSC_CombatPathingRequest;
	vBS2HkScaleSC_m128_f32_1_CombatPathingRequest = fBS2HkScaleSC_CombatPathingRequest;
	vBS2HkScaleSC_m128_f32_2_CombatPathingRequest = fBS2HkScaleSC_CombatPathingRequest;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatPathingRequest

// @f4 0x142ac0b00  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPathingRequest {
extern float fHk2BSScaleSC_CombatPathingRequest;
extern float vHk2BSScaleSC_CombatPathingRequest;
extern float vHk2BSScaleSC_m128_f32_1_CombatPathingRequest;
extern float vHk2BSScaleSC_m128_f32_2_CombatPathingRequest;

void init_bhkConvert_vHk2BSScaleSC_CombatPathingRequest()
{
	vHk2BSScaleSC_CombatPathingRequest = fHk2BSScaleSC_CombatPathingRequest;
	vHk2BSScaleSC_m128_f32_1_CombatPathingRequest = fHk2BSScaleSC_CombatPathingRequest;
	vHk2BSScaleSC_m128_f32_2_CombatPathingRequest = fHk2BSScaleSC_CombatPathingRequest;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatPathingRequest

// @f4 0x142bed9a0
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

// @f4 0x142beda00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingRequest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingRequest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatPathingRequest

// @f4 0x142beda10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingRequest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingRequest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatPathingRequest

// @f4 0x142beda20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingRequest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingRequest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatPathingRequest

// @f4 0x142beda30
namespace ns_atexit_autoRegisterCombatPathingRequestAdapter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterCombatPathingRequestAdapter;

void atexit_autoRegisterCombatPathingRequestAdapter()
{
    autoRegisterCombatPathingRequestAdapter = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestAdapter

// @f4 0x142beda40
namespace ns_atexit_autoRegisterCombatPathingRequestMultiGoal {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterCombatPathingRequestMultiGoal;

void atexit_autoRegisterCombatPathingRequestMultiGoal()
{
    autoRegisterCombatPathingRequestMultiGoal = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestMultiGoal

// @f4 0x142beda50
namespace ns_atexit_autoRegisterCombatPathingRequestMultiGoalBuilder {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterCombatPathingRequestMultiGoalBuilder;

void atexit_autoRegisterCombatPathingRequestMultiGoalBuilder()
{
    autoRegisterCombatPathingRequestMultiGoalBuilder = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestMultiGoalBuilder

// @f4 0x142beda60
namespace ns_atexit_autoRegisterCombatPathingRequestStandard {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterCombatPathingRequestStandard;

void atexit_autoRegisterCombatPathingRequestStandard()
{
    autoRegisterCombatPathingRequestStandard = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestStandard

// @f4 0x142beda70
namespace ns_atexit_autoRegisterCombatPathingRequestStandardBuilder {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterCombatPathingRequestStandardBuilder;

void atexit_autoRegisterCombatPathingRequestStandardBuilder()
{
    autoRegisterCombatPathingRequestStandardBuilder = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestStandardBuilder

// @f4 0x142beda80
namespace ns_atexit_registerCombatPathingDebugData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatPathingDebugData;

void atexit_registerCombatPathingDebugData()
{
    registerCombatPathingDebugData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPathingDebugData

// @f4 0x142beda90
namespace ns_atexit_registerCombatPathingSearchArea {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatPathingSearchArea;

void atexit_registerCombatPathingSearchArea()
{
    registerCombatPathingSearchArea = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatPathingSearchArea
