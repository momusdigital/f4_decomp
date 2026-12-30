// Functions of game/ai/combat/CombatBehaviorMisc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/BehaviorThread.h"
#include "shared/CombatBehaviorBranch.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/RefCounted.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/CombatObjectBase.h"
#include "shared/FixedString.h"
#include "ActorState.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/BSPathingSolution.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatUnreachableTarget.h"
#include "BSFixedString.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/CombatBehaviorTreeNode.h"

// @f4 0x14117c390  game/ai/combat/CombatBehaviorTreeNode.inl:25
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct RefObject {
    virtual void slot0();
    virtual void Release();  // vtable slot 1
    long refCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release();
    }
};

struct ObjectList {
    uint8_t* data;      // +0x0
    uint32_t capacity;  // +0x8
    uint32_t byteSize;  // +0xc
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Exit(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->data + (list->byteSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->byteSize -= 16;
}

// @f4 0x14117c3f0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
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

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14117c420  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual void StartSearch();
	virtual bool FinishSearch(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x14117c450  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual void StartSearch();
	virtual bool FinishSearch(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(char* apThis)
{
	if (!(*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x14117c480  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual void StartSearch();
	virtual bool FinishSearch(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x14117c4b0  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindValidLocation {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117c4c0  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyReturnToCombatArea {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyReturnToCombatArea(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117c4d0  bscore/BSTArray.inl:481

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntryArray {
    CombatUnreachableTarget* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
CombatUnreachableTarget* BSTArray_CombatUnreachableTarget_BSTArrayHeapAllocator_GetAt(IndexedEntryArray* array, uint32_t index)
{
    return &array->data[index];
}

// @f4 0x14117c4e0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_Actor_AITimeStamp {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp(void*);

void BSTHashMapBase_GetAt_Actor_AITimeStamp(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_Actor_AITimeStamp

// @f4 0x14117c4f0  bscore/BSTScatterTable.h:301
struct HashEntry1581f0 {
    uint32_t key;
    uint32_t unk04;
    HashEntry1581f0* next;
};

struct HashTable1581f0 {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry1581f0* end;
};

HashEntry1581f0* BSTScatterTableKernel_GetAt_Actor_AITimeStamp(HashTable1581f0* table, HashEntry1581f0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}

// @f4 0x14117c540  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp

// @f4 0x14117c5d0  game/ai/combat/combatpathingrequestgeneric.h:62
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindValidLocation();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindValidLocation();
    return;
}

// @f4 0x14117c5e0  game/ai/combat/combatpathingrequestgeneric.h:62
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyReturnToCombatArea(uint8_t *self);

extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyReturnToCombatArea(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
                CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                CombatPathBuilderOpen_GetClassType_uiclassType = home_18;
                return home_18;
            }
        }
        else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
            CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            CombatPathBuilderOpen_GetClassType_uiclassType = home_10;
            return home_10;
        }
    }
    else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
        CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = home_8;
        return home_8;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}

// @f4 0x14117c6c0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatState {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatState;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatState();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatState()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatState & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatState = CombatBehaviorTreeConditionalNode_local_static_guard_CombatState | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatState, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatState);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatState;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatState

// @f4 0x14117c720  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatUnreachableTargetAddedEvent {

extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent;
extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent;
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent();

void BSFixedString_ctor_char(BSFixedString* object, const char* name);
void atexit_atonexit(void (*function)());

BSFixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatUnreachableTargetAddedEvent()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatUnreachableTargetAddedEvent

// @f4 0x14117c780  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCheckUnreachableTarget {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCheckUnreachableTarget()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCheckUnreachableTarget

// @f4 0x14117c7e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocation {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocation

// @f4 0x14117c840  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationLargeActor {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationLargeActor()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationLargeActor

// @f4 0x14117c8a0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationOnNavmesh {
extern const char str_CombatBehaviorTreeNodeObject[];  // "CombatBehaviorTreeNodeObject"
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh[];
extern unsigned CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh;

extern void BSFixedString_ctor_char(void* aString, const void* aSource);
extern void atexit_atonexit(void (*aFunc)());
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh();

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::GetClassType // src: PDB 1.10.155
void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationOnNavmesh()
{
    unsigned guard = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh;
    if ((guard & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh = guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh, str_CombatBehaviorTreeNodeObject);
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x14117c900  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorReturnToCombatArea {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorReturnToCombatArea()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorReturnToCombatArea

// @f4 0x14117c960  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation {
// CRC-style name hash, and the shared word-filling primitive it wraps.
int32_t CombatObjectBase_GenerateClassType(const char* name) throw();
void BSCRC32_GenerateCRC_char_ForceCaseMode(int32_t* outHash, const char* name, int32_t mode, int32_t seed) throw();

// Cached class-name hashes and their one-word "already computed" flags.
extern int32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern int32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindValidLocation;
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindValidLocation;

// Hash of the goal policy that searches for a valid location, computed once.
static inline int32_t FindValidLocationHash()
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        int32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = hash;
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}

// Hash of the standard combat pathing search policy, computed once.
static inline int32_t SearchStandardHash()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        int32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

int32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation()
{
    if (!(CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindValidLocation & 1)) {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindValidLocation |= 1;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindValidLocation = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ FindValidLocationHash() ^
                        SearchStandardHash();
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindValidLocation;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117ca40  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyReturnToCombatArea;
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyReturnToCombatArea;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyReturnToCombatArea & 1)) {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyReturnToCombatArea |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&goalHash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
            CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyReturnToCombatArea = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyReturnToCombatArea;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117cb20  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc {
extern uint32_t CombatPathT_local_static_guard_15;
extern uint32_t CombatPathT_uiclassType_4;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorMisc()
{
    if ((CombatPathT_local_static_guard_15 & 1) == 0) {
        CombatPathT_local_static_guard_15 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_4 = id;
        return id;
    }
    return CombatPathT_uiclassType_4;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc

// @f4 0x14117cbb0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_2 {
extern uint32_t CombatPathT_local_static_guard_13;
extern uint32_t CombatPathT_uiclassType_3;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorMisc_2()
{
    if ((CombatPathT_local_static_guard_13 & 1) == 0) {
        CombatPathT_local_static_guard_13 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_3 = id;
        return id;
    }
    return CombatPathT_uiclassType_3;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorMisc_2

// @f4 0x14117cc40  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
extern uint32_t CombatPathT_local_static_guard_14;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation()
{
    if ((CombatPathT_local_static_guard_14 & 1) == 0) {
        CombatPathT_local_static_guard_14 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117ccd0  game/ai/combat/CombatPath.h:260
extern uint32_t CombatPathT_local_static_guard_12;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea()
{
    if ((CombatPathT_local_static_guard_12 & 1) == 0) {
        CombatPathT_local_static_guard_12 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;
}

// @f4 0x14117cd60  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117ce10  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117cec0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117cf70  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117d020  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindValidLocation;
extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindValidLocation;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char str_CombatPathingGoalPolicyFindValidLocation[];
extern "C" const char str_CombatPathingSearchPolicyStandard[];
extern "C" const char str_CombatPathingRequestGeneric[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = StringHash(str_CombatPathingGoalPolicyFindValidLocation);
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(str_CombatPathingSearchPolicyStandard);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindValidLocation & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindValidLocation |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindValidLocation = StringHash(str_CombatPathingRequestGeneric) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindValidLocation;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117d130  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyReturnToCombatArea;
extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyReturnToCombatArea;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char str_CombatPathingGoalPolicyReturnToCombatAre[];
extern "C" const char str_CombatPathingSearchPolicyStandard[];
extern "C" const char str_CombatPathingRequestGeneric[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = StringHash(str_CombatPathingGoalPolicyReturnToCombatAre);
    }
    return CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(str_CombatPathingSearchPolicyStandard);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyReturnToCombatArea & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyReturnToCombatArea |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyReturnToCombatArea = StringHash(str_CombatPathingRequestGeneric) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyReturnToCombatArea;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117d240  game/ai/combat/CombatBehaviorMisc.h:266
namespace ns_CombatDisableActionController_GetClassType {
extern uint32_t CombatDisableActionController_GetClassType_local_static_guard, CombatDisableActionController_GetClassType_uiclassType;
extern const char str_CombatDisableActionController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatDisableActionController; caches the registered type ID.
uint32_t CombatDisableActionController_GetClassType() {
    if (!(CombatDisableActionController_GetClassType_local_static_guard & 1)) {
        CombatDisableActionController_GetClassType_local_static_guard |= 1;
        return CombatDisableActionController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatDisableActionController);
    }
    return CombatDisableActionController_GetClassType_uiclassType;
}
}   // namespace ns_CombatDisableActionController_GetClassType

// @f4 0x14117d280  game/ai/combat/CombatBehaviorMisc.cpp:769
namespace ns_CombatPathingGoalPolicyFindValidLocation_GetClassType {
extern unsigned int CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindValidLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindValidLocation()
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFindValidLocation_GetClassType

// @f4 0x14117d2d0  game/ai/combat/CombatBehaviorMisc.cpp:607
namespace ns_CombatPathingGoalPolicyReturnToCombatArea_GetClassType {
extern unsigned int CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyReturnToCombatArea", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyReturnToCombatArea()
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyReturnToCombatArea_GetClassType

// @f4 0x14117d360  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct NavmeshSearch;

struct CombatPathingGoalPolicy {
    NavmeshSearch* pSearch;
};

struct NavmeshSearch {
    std::aligned_storage<0x1d0, 8>::type searchState;
    CombatPathingGoalPolicy goalPolicy;
};

extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* name, uint32_t seed, uint32_t flags);

inline uint32_t FindValidLocationId()
{
    const uint32_t guard = CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
    if (!(guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard = guard | 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = hash;
        return hash;
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}

CombatPathingGoalPolicy* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation(NavmeshSearch* search, uint32_t auiType)
{
    if (FindValidLocationId() == auiType && search)
        return &search->goalPolicy;
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14117d3e0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindValidLocation" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x14117d460  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyReturnToCombatArea" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x14117d4e0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyReturnToCombatArea" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x14117d560  bscore/BSTScatterTable.h:236
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_Actor_AITimeStamp(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}

// @f4 0x14117ed50  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc {
void CombatPathT_GetClassType_CombatBehaviorMisc();

void CombatPathT_GetObjectType_CombatBehaviorMisc(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc

// @f4 0x14117ed60  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_2 {
void CombatPathT_GetClassType_CombatBehaviorMisc_2();

void CombatPathT_GetObjectType_CombatBehaviorMisc_2(void)
{
    CombatPathT_GetClassType_CombatBehaviorMisc_2();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorMisc_2

// @f4 0x14117ed70  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117ed80  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatBehaviorMisc {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatBehaviorMisc(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatBehaviorMisc

// @f4 0x14117ed90  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117eda0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117edb0  game/ai/combat/CombatPath.h:259
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation();
    return;
}

// @f4 0x14117edc0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117edd0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_AITimeStamp {
// BSTScatterTableKernel_GetOccupied_AITimeStamp: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_AITimeStamp(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_AITimeStamp

// @f4 0x14117edf0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc {
// Forward declarations
struct CombatPathT_CombatSharedPathT_CombatCoveredPath; // src: PDB 1.10.155

unsigned __fastcall CombatObjectBase_GenerateClassType(const char *aName); // CombatObjectBase::GenerateClassType // src: PDB 1.10.155

extern const char str_CombatPathDestinationNone[]; // "CombatPathDestinationNone"
extern unsigned CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned CombatPathDestinationNone_GetClassType_local_static_guard;

CombatPathT_CombatSharedPathT_CombatCoveredPath *__fastcall CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorMisc(
    CombatPathT_CombatSharedPathT_CombatCoveredPath *thisPtr,
    unsigned int auiType) // src: PDB 1.10.155
{
    unsigned int ClassType; // src: PDB 1.10.155

    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1u;
        ClassType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = ClassType;
    }
    else
    {
        ClassType = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (ClassType == auiType && thisPtr != nullptr)
        return (CombatPathT_CombatSharedPathT_CombatCoveredPath *)((char *)thisPtr + 0x108);
    else
        return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc

// @f4 0x14117ee60  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_2 {
extern "C" {
    extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
    extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
    uint32_t CombatObjectBase_GenerateClassType(const char* name);
}

struct Base {
    uint8_t unk00[0x130];
};

struct Derived : Base {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationLocation" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
Derived* Cast(void* obj, uint32_t auiType) {
    uint32_t guard = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t id;
    if (!(guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard = guard | 1;
        id = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = id;
    } else {
        id = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    return (id == auiType && obj) ? (Derived*)((uint8_t*)obj + 0x130) : 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_2

// @f4 0x14117eed0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_3 {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorMisc(void* self, int auiType)
{
    int& flag = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_3

// @f4 0x14117ef40  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_4 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

// The once-only flag and the value of the type number below.  In the game they belong to a function-local static;
// here they are named by address so that they bind to the game's own.
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

// The destination part of a combat path.  src: RTTI
class CombatPathDestinationLocation {
public:
    // The number that stands for this type, looked up by name the first time it is asked for.
    static uint32_t GetTypeID()
    {
        if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        return CombatPathDestinationLocation_GetClassType_uiclassType;
    }

    uint64_t unk00;
};

// The parts of the path that come before the destination.
class CombatPathFirstParts {
public:
    virtual ~CombatPathFirstParts();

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
};

// A combat path put together from its parts.  src: RTTI (CombatPathT)
class CombatPathT : public CombatPathFirstParts, public CombatPathDestinationLocation {
public:
    void* GetPathDestination(uint32_t typeID);
};

// Gives the path's destination part when asked for by its type number, else null.
void* CombatPathT::GetPathDestination(uint32_t auiType)
{
    if (CombatPathDestinationLocation::GetTypeID() == auiType) {
        return static_cast<CombatPathDestinationLocation*>(this);
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorMisc_4

// @f4 0x14117efb0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(void* self, int auiType)
{
    int& flag = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xb0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f020  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Actor
{
    uint8_t unknown000[0xd8];
    uint8_t unknown0d8;
};

extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(Actor* object, uint32_t auiType)
{
    uint32_t cachedTypeID;
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeID == auiType && object != NULL)
        return &object->unknown0d8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f090  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;

int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(void* self, int auiType)
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = CombatPathDestinationNone_GetClassType_local_static_guard | 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }

    if (CombatPathDestinationNone_GetClassType_uiclassType != auiType || self == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(self) + 0x78;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f100  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
extern "C" {
    extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
    extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
    uint32_t CombatObjectBase_GenerateClassType(const char* name);
}

struct Base {
    uint8_t unk00[0xa0];
};

struct Derived : Base {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationLocation" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
Derived* Cast(void* obj, uint32_t auiType) {
    uint32_t guard = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t id;
    if (!(guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard = guard | 1;
        id = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = id;
    } else {
        id = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    return (id == auiType && obj) ? (Derived*)((uint8_t*)obj + 0xa0) : 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f170  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatBehaviorMisc(SomeObject* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation(object) == auiType && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc

// @f4 0x14117f1b0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_2 {
struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea(Actor* object, uint32_t typeId);

uint8_t* CombatPathT_GetPathRequest_CombatBehaviorMisc_2(Actor* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea(object, auiType) == auiType && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_2

// @f4 0x14117f1f0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_3 {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorMisc_3(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_3

// @f4 0x14117f230  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_4 {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorMisc_4(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorMisc_4

// @f4 0x14117f270  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation(void* a1);

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f2b0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea(void* a1);

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f2f0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
struct CombatPathBase
{
    const void* const* vtable;  // 00
    uint8_t unk08[0x38];        // 08
};

struct CombatPathInterface
{
    const void* const* vtable;  // 00
};

struct CombatPathFindValidLocation : CombatPathBase, CombatPathInterface
{
    void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(uint32_t typeID);
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();

// Returns the path interface when the requested type id is this path's own type id, otherwise null.
void* CombatPathFindValidLocation::CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation() == auiType)
        return static_cast<CombatPathInterface*>(this);
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f330  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea(void* a1);

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f370  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorMisc(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc

// @f4 0x14117f380  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_2 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorMisc_2(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorMisc_2

// @f4 0x14117f390  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f3a0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f3b0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f3f0  game/ai/combat/CombatPath.h:262
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

// @f4 0x14117f430  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f470  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f4d0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc

// @f4 0x14117f4e0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_2 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_2(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_2

// @f4 0x14117f4f0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_3 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_3(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_3

// @f4 0x14117f500  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_4 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorMisc_4(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorMisc_4

// @f4 0x14117f510  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f520  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f530  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f540  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f550  game/ai/combat/CombatPath.h:293
__int64 CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindValidLocation(const __int64* value)
{
    return *value;
}

// @f4 0x14117f560  game/ai/combat/CombatPath.h:293
__int64 CombatPathRequest_GetRequest_CombatPathingGoalPolicyReturnToCombatArea(const __int64* value)
{
    return *value;
}

// @f4 0x14117f570  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc

// @f4 0x14117f580  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_2 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatBehaviorMisc_2(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorMisc_2

// @f4 0x14117f590  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f5a0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f5b0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f5c0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f5d0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f5e0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f5f0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();

void CombatPathT_GetRequestType_CombatBehaviorMisc(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc

// @f4 0x14117f600  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_2 {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();

void CombatPathT_GetRequestType_CombatBehaviorMisc_2(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_2

// @f4 0x14117f610  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_3 {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();

void CombatPathT_GetRequestType_CombatBehaviorMisc_3(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_3

// @f4 0x14117f620  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_4 {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();

void CombatPathT_GetRequestType_CombatBehaviorMisc_4(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorMisc_4

// @f4 0x14117f630  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f640  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f650  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117f660  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117f670  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
// The cached id and its one-time-init state.  src: reasoned name
extern "C" int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" unsigned int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;

// Resolves a named policy id.  src: reasoned name
void BSCRC32_GenerateCRC_char_ForceCaseMode(int* aOut, const char* aName, unsigned int aFlags, unsigned int aMode);

// Returns the policy record at +0x1E8 when the id matches.
// src: reasoned name
void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(void* aObject, int aId)
{
    int id;
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        int value = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&value, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = value;
        id = value;
    }
    else
    {
        id = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }

    if (id == aId && aObject != NULL)
        return (char*)aObject + 0x1E8;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14117f6f0  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {
// Cached policy type IDs for the combat pathing templates. Bit 0 of the flags
// word marks that the search-policy ID has been resolved.  src: RTTI owner
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;   // flags: bit 1 -> search policy ID resolved
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;        // cached CombatPathingSearchPolicyStandard ID

// Resolves a named pathing policy type into its runtime ID.  src: callee list
void BSCRC32_GenerateCRC_char_ForceCaseMode(int* outId, const char* policyName, int unused1, int unused2);

// Virtual slot 9 of CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard> (src: RTTI in the pack).  Returns the
// embedded search-policy object when its type ID matches the requested ID.
void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(void* thisPtr, int requestedId)
{
    int policyId;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1u)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1u;
        int resolved = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&resolved, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = resolved;
        policyId = resolved;
    } else {
        policyId = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }

    if (policyId != requestedId || !thisPtr)
        return nullptr;

    return (char*)thisPtr + 0x1e8;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x14117f770  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x210];
    uint8_t unknown210;
};

extern int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown210;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x14117f7f0  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x210];
    uint8_t unknown210;
};

extern int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown210;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x14117f870  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatState {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatState;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatState();

void* CombatBehaviorTreeConditionalNode_GetType_CombatState()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatState & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatState = CombatBehaviorTreeConditionalNode_local_static_guard_CombatState | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatState, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatState);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatState;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatState

// @f4 0x14117f8d0  game/ai/combat/CombatBehaviorTreeNode.h:91
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatUnreachableTargetAddedEvent()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent;
}

// @f4 0x14117f930  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCheckUnreachableTarget {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCheckUnreachableTarget()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCheckUnreachableTarget

// @f4 0x14117f990  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_GetType

// @f4 0x14117f9f0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationLargeActor {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationLargeActor()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationLargeActor

// @f4 0x14117fa50  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationOnNavmesh {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationOnNavmesh()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x14117fab0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorReturnToCombatArea {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorReturnToCombatArea()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorReturnToCombatArea

// @f4 0x14117fb10  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindValidLocation {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindValidLocation

// @f4 0x14117fb20  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyReturnToCombatArea {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyReturnToCombatArea(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x14117fb30  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x14117fb50  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x14117fb70  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_AITimeStamp(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14117ff00  game/ai/combat/CombatBehaviorMisc.cpp:738
namespace ns_CombatBehaviorTreeFindValidLocation_Initialize {
struct BehaviorTree;
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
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


struct ActorReference { virtual ~ActorReference(); };
typedef bool (Actor::*ActorTest)() const;
struct ActorExpression { ActorTest test; };
struct ConstantNode : TreeNode { TreeNode* child; int value; };
struct ActorNode : TreeNode { TreeNode* child; ActorExpression expression; };
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindValidLocationOnNavmesh;
extern const char CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindValidLocationLargeActor;
extern const char CombatBehaviorTreeValueNodeT_vftable_Actor_bool;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFindValidLocation_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_ConditionalChildSelector;

void CombatBehaviorTreeFindValidLocation_Initialize(BehaviorTree* tree)
{
    ActorExpression largeActor = { &Actor::IsOnInvalidTriangle };
    ActorExpression generalActor = { &Actor::IsOnWaterTriangle };
    TreeNode* navmesh;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindValidLocationOnNavmesh;
        navmesh = storage;
    } else {
        navmesh = 0;
    }
    ConstantNode* navmeshValue;
    if (ConstantNode* storage = AllocateNode<ConstantNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable;
        storage->child = navmesh;
        storage->value = 1;
        navmeshValue = storage;
    } else {
        navmeshValue = 0;
    }
    FixedString navmeshText;
    BSFixedString_operator_assign_2(&navmesh->name, BSFixedString_ctor_char(&navmeshText, "Find Valid Navmesh Location"));
    BSFixedString_dtor(&navmeshText);
    char navmeshLabel[260];
    FormatTextBuffer(navmeshLabel, sizeof(navmeshLabel), "ValueNode - %s", "Find Valid Navmesh Location");
    TreeBranch navmeshBranch;
    CombatBehaviorTree_AddNode(&navmeshBranch, navmeshLabel, navmeshValue);
    TreeNode* large;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindValidLocationLargeActor;
        large = storage;
    } else {
        large = 0;
    }
    ActorNode* largeValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = large;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_Actor_bool;
        storage->expression = largeActor;
        largeValue = storage;
    } else {
        largeValue = 0;
    }
    FixedString largeText;
    BSFixedString_operator_assign_2(&large->name, BSFixedString_ctor_char(&largeText, "Find Valid Large Actor Location"));
    BSFixedString_dtor(&largeText);
    char largeLabel[260];
    FormatTextBuffer(largeLabel, sizeof(largeLabel), "ValueNode - %s", "Find Valid Large Actor Location");
    TreeBranch largeBranch;
    CombatBehaviorTree_AddNode(&largeBranch, largeLabel, largeValue);
    TreeNode* general;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorFindValidLocation_vftable;
        general = storage;
    } else {
        general = 0;
    }
    ActorNode* generalValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = general;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_Actor_bool;
        storage->expression = generalActor;
        generalValue = storage;
    } else {
        generalValue = 0;
    }
    FixedString generalText;
    BSFixedString_operator_assign_2(&general->name, BSFixedString_ctor_char(&generalText, "Find Valid Location"));
    BSFixedString_dtor(&generalText);
    char generalLabel[260];
    FormatTextBuffer(generalLabel, sizeof(generalLabel), "ValueNode - %s", "Find Valid Location");
    TreeBranch generalBranch;
    CombatBehaviorTree_AddNode(&generalBranch, generalLabel, generalValue);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_ConditionalChildSelector;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeBranch* branches = CombatBehaviorTree_TreeBuilder_operator_comma(&generalBranch, &largeBranch);
    branches = CombatBehaviorTree_TreeBuilder_operator_comma(branches, &navmeshBranch);
    TreeBranch selectorBranch;
    TreeBranch* root = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&selectorBranch, "Find Valid Location Selector", selector), branches);
    CombatBehaviorTree_CreateTree(tree, CombatBehaviorTree_TreeBuilder_GetNode(root));
    selectorBranch.Release();
    generalBranch.Release();
    largeBranch.Release();
    navmeshBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeFindValidLocation_Initialize

// @f4 0x1411803c0  game/ai/combat/CombatBehaviorMisc.cpp:579
namespace ns_CombatBehaviorTreeReturnToCombatArea_Initialize {
class CombatBehaviorTreeReturnToCombatArea;
struct CombatBehaviorTreeNodeObject {
    void* vtable;
};

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct LocalArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* CombatBehaviorTreeNodeObject_CombatBehaviorReturnToCombatArea_vftable[];
extern const char str_Return_To_Combat_Area[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNodeObject* object);
void* CombatBehaviorTree_AddNode(LocalArray* array, const char* name, CombatBehaviorTreeNodeObject* object);
void* CombatBehaviorTree_TreeBuilder_GetNode(void* element);
void CombatBehaviorTree_CreateTree(void* target, void* element);

void CombatBehaviorTreeReturnToCombatArea_Initialize(CombatBehaviorTreeReturnToCombatArea* target)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorTreeNodeObject* object =
        (CombatBehaviorTreeNodeObject*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
    if (object) {
        CombatBehaviorTreeNode_ctor(object);
        object->vtable = CombatBehaviorTreeNodeObject_CombatBehaviorReturnToCombatArea_vftable;
    } else {
        object = 0;
    }

    LocalArray array;
    void* element = CombatBehaviorTree_AddNode(&array, str_Return_To_Combat_Area, object);
    void* result = CombatBehaviorTree_TreeBuilder_GetNode(element);
    CombatBehaviorTree_CreateTree(target, result);
    array.Destroy();
}
}   // namespace ns_CombatBehaviorTreeReturnToCombatArea_Initialize

// @f4 0x1411804a0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {

struct SearchNode
{
    uint64_t unk00;
    CombatNavmeshSearchNode unk08;
};

struct SearchState
{
    uint8_t unk00[8];
};

struct NavSearch
{
    uint8_t pad[0x1c0];
    SearchNode* unk1C0;
    uint8_t pad2[8];
    SearchState unk1D0;
};

uint8_t CombatPathingGoalPolicyFindValidLocation_IsGoal(SearchState* state, CombatNavmeshSearchNode* payload);
void CombatNavmeshSearch_AddWaypoint(NavSearch* self, SearchNode* node);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(NavSearch* self);

bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(NavSearch* self, SearchNode* apNode)
{
    uint32_t result = CombatPathingGoalPolicyFindValidLocation_IsGoal(&self->unk1D0, &apNode->unk08);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->unk1C0 = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141180510  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {

struct SearchVisit
{
    const void* dispatch;
    CombatNavmeshSearchNode candidate;
};

struct NavmeshSearch;

struct NavmeshGoalPolicy
{
    NavmeshSearch* search;
};

struct NavmeshSearch
{
    uint8_t searchState[0x1c0];
    const SearchVisit* deferredVisit;
    uintptr_t searchFlags;
    NavmeshGoalPolicy goalPolicy;

    bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(const SearchVisit& visit);
};

uint8_t CombatPathingGoalPolicyFindValidLocation_IsGoal(NavmeshGoalPolicy* policy, const CombatNavmeshSearchNode& candidate);
void CombatNavmeshSearch_AddWaypoint(NavmeshSearch* search, const SearchVisit& visit);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(NavmeshSearch* search);

bool NavmeshSearch::CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(const SearchVisit& apNode)
{
    enum CandidateResult { Accepted = 1, Deferred = 2, UpdateSearch = 5 };
    const unsigned result = CombatPathingGoalPolicyFindValidLocation_IsGoal(&goalPolicy, apNode.candidate);
    if (result == UpdateSearch)
    {
        CombatNavmeshSearch_AddWaypoint(this, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(this);
    }
    else if (result == Deferred)
    {
        deferredVisit = &apNode;
    }
    return result == Accepted;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x141180580  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct SearchNode;

// Goal policy of the search (return to the combat area); classifies a node's location.
struct GoalPolicy {
    uint8_t CombatPathingGoalPolicyReturnToCombatArea_IsGoal(const void* location);
};

// Navmesh search node: the location starts at +0x08.
struct SearchNode {
    void* unk00;
    uint8_t location[0x28];
};

// Combat navmesh search: the found node at +0x1c0, the goal policy at +0x1d0.
struct Search {
    void CombatNavmeshSearch_AddWaypoint(SearchNode* node);
    void AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
    bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(SearchNode* node);

    uint8_t unk00[0x1c0];
    SearchNode* goalNode;
    void* unk1c8;
    GoalPolicy goal;
};

bool Search::CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(SearchNode* apNode)
{
    int result = goal.CombatPathingGoalPolicyReturnToCombatArea_IsGoal(apNode->location);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
    } else if (result == 2) {
        goalNode = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411805f0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
struct CombatPathingNodeLocation
{
    uint32_t unk00;
};

struct CombatPathingSearchNode
{
    void* unk00;
    CombatPathingNodeLocation location;
};

class CombatPathingGoalPolicyReturnToCombatArea
{
public:
    uint8_t CombatPathingGoalPolicyReturnToCombatArea_IsGoal(const CombatPathingNodeLocation* location);
};

class CombatPathingSearchPolicyStandard;

class CombatNavmeshSearch
{
public:
    void CombatNavmeshSearch_AddWaypoint(CombatPathingSearchNode* node);
    void AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch
{
public:
    bool IsGoalNode(CombatPathingSearchNode* node);
};

// Tests the node against the goal policy at +0x1d0: 5 finishes the search at this node, 2 records it as the goal.
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::IsGoalNode(
    CombatPathingSearchNode* apNode)
{
    CombatPathingGoalPolicyReturnToCombatArea* goalPolicy =
        reinterpret_cast<CombatPathingGoalPolicyReturnToCombatArea*>(reinterpret_cast<uint8_t*>(this) + 0x1d0);
    int result = goalPolicy->CombatPathingGoalPolicyReturnToCombatArea_IsGoal(&apNode->location);
    if (result == 5)
    {
        CombatNavmeshSearch_AddWaypoint(apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
    }
    else if (result == 2)
    {
        *reinterpret_cast<CombatPathingSearchNode**>(reinterpret_cast<uint8_t*>(this) + 0x1c0) = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x141180660  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatUnreachableTargetAddedEvent {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorEventSink_ctor_CombatBehaviorWaitForEvent_CombatUnreachableTargetAddedEvent(uint8_t* field);
void CombatFlagsT_int_LoadGame(void* destination, void* source);

struct Element
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002[2];
    uint32_t unknown004;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatUnreachableTargetAddedEvent(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorEventSink_ctor_CombatBehaviorWaitForEvent_CombatUnreachableTargetAddedEvent(&element->unknown001);
        element->unknown004 = 3;
    }
    CombatFlagsT_int_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition + 4, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatUnreachableTargetAddedEvent

// @f4 0x1411806d0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCheckUnreachableTarget {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member1_Blob1
{
	char data[0x1];
};

struct Member2_Blob1
{
	char data[0x12];
};

#pragma pack(push, 1)
struct Blob1
{
	char pad00[0x1];
	Member1_Blob1 k1;
	Member2_Blob1 k2;
	unsigned __int64 u14;
	unsigned int u1c;
	char* p20;
	char pad28[0x8];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};
#pragma pack(pop)

extern char BSTScatterTableKernel_deadbeef_AITimeStamp[];
void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorEventSink_ctor_CombatBehaviorCheckUnreachableTarget_CombatUnreachableTargetAddedEvent(void*);
void CombatBehaviorEventSink_ctor_CombatAreaChangedEvent(void*);
void CombatBehaviorCheckUnreachableTarget_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCheckUnreachableTarget(void*, Arg1* apThread, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = apThread->uc + 0x50;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->uc;
	apThread->uc = v0;
	Blob1* v2 = (Blob1*)(apThread->u0 + (unsigned __int64)v1);
	if (v2)
	{
	CombatBehaviorEventSink_ctor_CombatBehaviorCheckUnreachableTarget_CombatUnreachableTargetAddedEvent(&v2->k1);
	CombatBehaviorEventSink_ctor_CombatAreaChangedEvent(&v2->k2);
	v2->u14 = 0;
	v2->u1c = 0;
	v2->u30 = 0;
	v2->p20 = BSTScatterTableKernel_deadbeef_AITimeStamp;
	v2->u38 = 0;
	v2->u40 = 0xff7fffff;
	v2->u44 = 0xff7fffff;
	v2->u48 = 0;
	}
	CombatBehaviorCheckUnreachableTarget_LoadGame((Blob2*)(apThread->u0 + (unsigned __int64)apThread->u120), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCheckUnreachableTarget

// @f4 0x141180770  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocation {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocation(Cls* self, Cls* obj, void* apLoadGameBuffer)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocation

// @f4 0x1411807f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationLargeActor {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationLargeActor(Cls* self, Cls* obj, void* apLoadGameBuffer)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationLargeActor

// @f4 0x141180870  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationOnNavmesh {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationOnNavmesh(Cls* self, Cls* obj, void* apLoadGameBuffer)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x141180aa0  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindValidLocation {
uint64_t CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindValidLocation();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindValidLocation(uint64_t self, uint64_t apLoadGameBuffer)
{
    CombatPathRequest_LoadGame_CombatPathingGoalPolicyFindValidLocation();
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x1c, 1, 1);
    return CombatPathingSearchPolicyStandard_LoadGame(self + 0x20, apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141180b00  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea {


struct LoadSource;


class CombatNavmeshSearch;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);
void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);
void CombatPathingSearchPolicyStandard_LoadGame(CombatPathingSearchPolicyStandard* a_record, LoadSource* a_source);

class LoadedObject;

void CombatPathRequest_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(LoadedObject* a_object, LoadSource* a_source);

// Loads the first part through CombatPathRequest_LoadGame_CombatPathingGoalPolicyReturnToCombatArea, then the object pointer at +0x30, the point at +0x38 and the record at
// +0x48 from the source.
class LoadedObject
{
public:
	void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
	NiPoint3               m_point;   // 38
	CombatPathingSearchPolicyStandard            m_record;  // 48
};

void LoadedObject::CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(LoadSource* apLoadGameBuffer)
{
	CombatPathRequest_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(this, apLoadGameBuffer);
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m_point, 12, 4);
	CombatPathingSearchPolicyStandard_LoadGame(&m_record, apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141180b70  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};


// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141180b70
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc

// @f4 0x141180d10  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_2 {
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
    uint64_t unk40;
    uint64_t spCoveredPath_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spCoverSearchResult_m_pObject;
    uint64_t spAimController_m_pObject;
    uint64_t spSuppressiveFireBehavior_m_pObject;
    uint64_t unk70;
    uint64_t spPath_pPtr;
    uint64_t spMeetPartnerPath_m_pObject;
    uint64_t spPartnerPath_m_pObject;
    uint64_t spPartnerFollowPath_m_pObject;
    uint64_t spMovementRequest_m_pObject;
    uint64_t PartnerArray_pBuffer;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t InternalFlags_Flags;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
    uint64_t GoalData_pSearch;
    uint64_t GoalData_Goal_pNavMesh;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t GoalData_spCombatArea_m_pObject;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t SearchData_pSearch;
    uint64_t SearchData_pRequest;
    uint64_t unk128;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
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
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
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
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorMisc_2

// @f4 0x141180e80  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};


// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141180e80
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141181020  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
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
    uint64_t GoalData_pSearch;
    uint64_t GoalData_Goal_pNavMesh;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t GoalData_spCombatArea_m_pObject;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t SearchData_pSearch;
    uint64_t SearchData_pRequest;
    uint64_t unkf0;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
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
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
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
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141181190  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};


// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141181190
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141181320  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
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
    uint64_t GoalData_pSearch;
    uint64_t GoalData_Goal_pNavMesh;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t GoalData_spCombatArea_m_pObject;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t SearchData_pSearch;
    uint64_t SearchData_pRequest;
    uint64_t unkd0;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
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
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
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
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141181490  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager


// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141181490
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141181620  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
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
    uint64_t GoalData_pSearch;
    uint64_t GoalData_Goal_pNavMesh;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t GoalData_spCombatArea_m_pObject;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t SearchData_pSearch;
    uint64_t SearchData_pRequest;
    uint64_t unk98;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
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
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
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
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141181790  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindValidLocation {
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>::LoadGame  // src: PDB 1.10.155

struct BGSLoadGameBuffer;

struct CombatPathingGoal  // src: PDB 1.10.155
{
    float fLocation[3];
    uint8_t ucTraversalFlags;
    uint8_t pad[3];
};

struct CombatPathingRequestGeneric  // src: PDB 1.10.155
{
    uint8_t pad0[0x170];
    CombatPathingGoal GoalData;
    uint8_t SearchData[8];
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

extern "C" {
void CombatPathingRequest_LoadGame(CombatPathingRequestGeneric* self, BGSLoadGameBuffer* buffer);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* data, uint32_t byteCount, uint32_t elementSize);
void CombatPathingSearchPolicyStandard_LoadGame(void* self, BGSLoadGameBuffer* buffer);
}

void CombatPathingRequestGeneric::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest_LoadGame(this, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &GoalData.fLocation, 0xC, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &GoalData.ucTraversalFlags, 1, 1);
    CombatPathingSearchPolicyStandard_LoadGame(&SearchData, apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindValidLocation

// @f4 0x1411817f0  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }


class CombatObject
{
public:
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;      // 0x08
};

// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load
template <class T, class M, class S, class L> class CombatObjectT
{
public:
    static T* Load(L* buffer);
};



class CombatPathingRequest
{
public:
    virtual void v0(); virtual void GetType(); virtual void CopyTo(); virtual void Write();
    virtual void Read(); virtual void CheckValid(); virtual void PrintDebugText(); virtual void UpdateRequest();
    virtual void SetupSearch(); virtual void StartSearch(); virtual void FinishSearch(); virtual void FinishedPath();
    virtual void FinishedSearch(); virtual void FinishedBuilding(); virtual void GetBuilderType(); virtual void CreateBuilder();
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    char pad[0x190 - 8];
};

template <class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatObject* object;       // 0x190
    char goalData[16];         // 0x198
    Search SearchData;          // 0x1a8
};

// src: PC_PDB_2019 0x1411817f0
template <class Goal, class Search>
void CombatPathingRequestGeneric<Goal, Search>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    CombatObject* loaded = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    CombatObject* old = object;
    if (old != loaded)
    {
        if (loaded)
            _InterlockedIncrement(&loaded->refCount);
        object = loaded;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    apLoadGameBuffer->LoadDataEndian(goalData, 12, 4);
    SearchData.LoadGame(apLoadGameBuffer);
}

template class CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>;
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141181870  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Actor_AITimeStamp()
{
}

// @f4 0x141181880  game/ai/combat/CombatBehaviorFlowControl.inl:392
namespace ns_CombatBehaviorWaitForEventBase_ProcessEvent {
// The combat behavior thread that runs the current actor's behavior tree.  src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread {
public:
    void Resume();  // src: PC_PDB_2019 0x1410c7de0
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Combat behavior flags.  src: PC_PDB_2019 (CombatFlagsT<int>)
struct Unknown_Flags {
    bool IsSet(int flag) const { return ((static_cast<uint32_t>(value) >> flag) & 1) != 0; }
    void Clear(int flag) { value &= ~(1 << flag); }

    int value;
};

class CombatUnreachableTargetAddedEvent;

// A behavior branch that waits for an event and resumes the behavior thread when it arrives.
// src: PC_PDB_2019 (CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatUnreachableTargetAddedEvent const>, ...>)
class Unknown {
public:
    void CombatBehaviorWaitForEventBase_ProcessEvent(const CombatUnreachableTargetAddedEvent& event);

    uint32_t unk00;
    Unknown_Flags Flags;
};

// ProcessEvent: if the branch is waiting, stops waiting and resumes the behavior thread.
// src: PC_PDB_2019 0x141181880
void Unknown::CombatBehaviorWaitForEventBase_ProcessEvent(const CombatUnreachableTargetAddedEvent&)
{
    if (Flags.IsSet(2)) {
        Flags.Clear(2);
        CombatBehaviorController_pCurrentThread->Resume();
    }
}
}   // namespace ns_CombatBehaviorWaitForEventBase_ProcessEvent

// @f4 0x1411818c0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411818d0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc

// @f4 0x1411818e0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411818f0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc {
struct Object {
    uint8_t pad0[0x118];
    void* field;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc

// @f4 0x141181900  game/ai/combat/CombatBehaviorFlowControl.h:354
namespace ns_CombatBehaviorWaitForEventBase_QFlag {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
};
bool CombatBehaviorWaitForEventBase_QFlag(const Record* record, unsigned int aFlags)
{
    return (record->unk04 & aFlags) != 0;
}
}   // namespace ns_CombatBehaviorWaitForEventBase_QFlag

// @f4 0x141181910  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct Object
{
    char pad[0x1d0];
    char member;        // 0x1d0
};

void* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(Object* object)
{
    return object ? &object->member : 0;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141181920  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc(Obj* self) { return self ? (Obj*)(self + 0x1d0) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc

// @f4 0x141181930  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(Obj* self) { return self ? (Obj*)(self + 0x1d0) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x141181940  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc(Obj* self) { return self ? (Obj*)(self + 0x1d0) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc

// @f4 0x141181950  game/ai/combat/combatpathingrequestgeneric.h:67
namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation(Obj* self) { return (Obj*)(self + 0x168); }
}   // namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141181960  game/ai/combat/combatpathingrequestgeneric.h:67
namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea(Obj* self) { return (Obj*)(self + 0x168); }
}   // namespace ns_CombatPathingRequestGeneric_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141181970  shared/misc/handletypes.h:117
// Copies the 32-bit value pointed to by src into the 32-bit value pointed to
// by dst and returns dst.
void* HandleDetail_AsKeyStorage_QKey_AITimeStamp(const void* src, void* dst)
{
    *static_cast<int*>(dst) = *static_cast<const int*>(src);
    return dst;
}

// @f4 0x141181980  bscore/BSTScatterTable.h:77
// BSTScatterTableEntry_QKey_AITimeStamp: copies the 32-bit value the first pointer refers to into the
// one the second pointer refers to, and returns the destination pointer.
int *BSTScatterTableEntry_QKey_AITimeStamp(int *pSrc, int *pDst)
{
    *pDst = *pSrc;
    return pDst;
}

// @f4 0x141181990  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(Obj* self) { return self ? (Obj*)(self + 0x1e8) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411819a0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(Obj* self) { return self ? (Obj*)(self + 0x1e8) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411819b0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(Obj* self) { return self ? (Obj*)(self + 0x210) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411819c0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard(Obj* self) { return self ? (Obj*)(self + 0x210) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x1411819d0  game/ai/combat/combatpathingrequestgeneric.h:68
namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation(Obj* self) { return (Obj*)(self + 0x180); }
}   // namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation

// @f4 0x1411819e0  game/ai/combat/combatpathingrequestgeneric.h:68
namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea {
struct Obj { char m_pad[1]; };
Obj* CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea(Obj* self) { return (Obj*)(self + 0x1a8); }
}   // namespace ns_CombatPathingRequestGeneric_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x1411819f0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_AITimeStamp {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_AITimeStamp(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_AITimeStamp

// @f4 0x141181a00  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_AITimeStamp {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_AITimeStamp(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_AITimeStamp

// @f4 0x141181a10  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AITimeStamp {
extern char BSTScatterTableKernel_deadbeef_AITimeStamp;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_AITimeStamp() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_AITimeStamp() const
{
    return &BSTScatterTableKernel_deadbeef_AITimeStamp;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AITimeStamp

// @f4 0x141181a20  game/ai/combat/CombatState.h:170

// src: reasoned layout from this function: an array (its data first)
struct CombatState {
    CombatUnreachableTarget* UnreachableTargetArray_pBuffer;   // 00
    CombatUnreachableTarget* QUnreachableTarget(uint32_t index);
};

// src: the function's name is not known. Returns the address of the element at the index.
CombatUnreachableTarget* CombatState::QUnreachableTarget(uint32_t index)
{
    return &UnreachableTargetArray_pBuffer[index];
}

// @f4 0x141181a30  game/ai/combat/CombatState.h:169
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int CombatState_QUnreachableTargetCount(const UnknownRecord* record)
{
    return record->unk10;
}

// @f4 0x141181a40  shared/misc/handletypes.h:118
namespace ns_HandleDetail_AsKeyStorage_QValue_AITimeStamp {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* HandleDetail_AsKeyStorage_QValue_AITimeStamp(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_AITimeStamp

// @f4 0x141181a50  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_AITimeStamp {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_AITimeStamp(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_AITimeStamp

// @f4 0x141181a60  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindValidLocation {
class NiRefObject
{
public: // members
    virtual void DeleteThis(uint32_t flags); // the scalar deleting destructor

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    volatile long refCount;
};

template <class T>
class NiPointer
{
public: // members
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    T* object;
};

struct QueuedObjectManager;

extern QueuedObjectManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
bool CombatPathManager_QueuePath(QueuedObjectManager* manager, void* key, NiPointer<NiRefObject>& object);

// src: reasoned name (hands a reference-counted copy of the object to the global manager)
bool CombatPathRequest_Queue_CombatPathingGoalPolicyFindValidLocation(const NiPointer<NiRefObject>& object, void* apPath)
{
    NiPointer<NiRefObject> copy(object);
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, copy);
    if (copy.object)
        copy.object->DecRefCount();
    return result;
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141181ab0  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyReturnToCombatArea {
class NiRefObject
{
public: // members
    virtual void DeleteThis(uint32_t flags); // the scalar deleting destructor

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    volatile long refCount;
};

template <class T>
class NiPointer
{
public: // members
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    T* object;
};

struct QueuedObjectManager;

extern QueuedObjectManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
bool CombatPathManager_QueuePath(QueuedObjectManager* manager, void* key, NiPointer<NiRefObject>& object);

// src: reasoned name (hands a reference-counted copy of the object to the global manager)
bool CombatPathRequest_Queue_CombatPathingGoalPolicyReturnToCombatArea(const NiPointer<NiRefObject>& object, void* apPath)
{
    NiPointer<NiRefObject> copy(object);
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, copy);
    if (copy.object)
        copy.object->DecRefCount();
    return result;
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141181b00  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd0.
struct CountedArgumentOwnerd0 {
    char unk00[0xd0];                // 00
    CombatPathingRequest* argument;  // d0
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd0 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorMisc(CountedArgumentOwnerd0* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc

// @f4 0x141181b60  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_2 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd0.
struct CountedArgumentOwnerd0 {
    char unk00[0xd0];                // 00
    CombatPathingRequest* argument;  // d0
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd0 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorMisc_2(CountedArgumentOwnerd0* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorMisc_2

// @f4 0x141181bc0  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// Reference-counted path request object.
class BSPathingRequest
{
public: // members
    virtual ~BSPathingRequest();

    long uiRefCount;
};

// Intrusive smart pointer to a path request.
class CombatPathRequestPtr
{
public: // members
    explicit CombatPathRequestPtr(BSPathingRequest* object) : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~CombatPathRequestPtr()
    {
        BSPathingRequest* object = ptr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    BSPathingRequest* ptr;
};

struct CombatPath {
    const void* const* vtable;
    uint8_t unknown08[0x90];
    BSPathingRequest* request;
};

extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool CombatPathManager_QueuePath(void* manager, CombatPath* path, CombatPathRequestPtr* request) throw();

// src: reasoned name (hands the path and its current request to the global pathing manager)
bool CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(CombatPath* path)
{
    CombatPathRequestPtr request(path->request);
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, path, &request);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141181c20  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
// Reference-counted path request object.
class BSPathingRequest
{
public: // members
    virtual ~BSPathingRequest();

    long uiRefCount;
};

// Intrusive smart pointer to a path request.
class CombatPathRequestPtr
{
public: // members
    explicit CombatPathRequestPtr(BSPathingRequest* object) : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~CombatPathRequestPtr()
    {
        BSPathingRequest* object = ptr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    BSPathingRequest* ptr;
};

struct CombatPath {
    const void* const* vtable;
    uint8_t unknown08[0x90];
    BSPathingRequest* request;
};

extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool CombatPathManager_QueuePath(void* manager, CombatPath* path, CombatPathRequestPtr* request) throw();

// src: reasoned name (hands the path and its current request to the global pathing manager)
bool CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(CombatPath* path)
{
    CombatPathRequestPtr request(path->request);
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, path, &request);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141181c80  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    long uiRefCount;
};

struct PathDataPointer
{
    BSPathingRequest* object;

    PathDataPointer(BSPathingRequest* value) : object(value)
    {
        if (object)
            _InterlockedIncrement(&object->uiRefCount);
    }
    void Release()
    {
        BSPathingRequest* current = object;
        if (current && _InterlockedDecrement(&current->uiRefCount) == 0)
            delete current;
    }
};

class CombatPath;

class CombatPathManager
{
public:
    bool CombatPathManager_QueuePath(CombatPath* path, const PathDataPointer& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

class CombatPath
{
public:
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spPathController_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    BSPathingRequest* data;

    bool CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation();
};

// Passes a counted reference to the path data at +0x78 to the path manager.
bool CombatPath::CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation()
{
    PathDataPointer current(data);
    bool result = BSTSingletonSDMBase_pinstanceS_CombatPathManager->CombatPathManager_QueuePath(this, current);
    current.Release();
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141181ce0  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x78.
struct CountedArgumentOwner78 {
    char unk00[0x78];                // 00
    CombatPathingRequest* argument;  // 78
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x78 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(CountedArgumentOwner78* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141181d40  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// A reference-counted object; slot 0 deletes it.  src: reasoned name
struct BSPathingRequest {
    virtual void DeleteThis(uint32_t freeMemory);
    volatile long refCount;   // +0x08

    inline void IncRef() { _InterlockedIncrement(&refCount); }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// The combat path that owns a counted destination record.  src: RTTI
// (?$CombatPathT@... virtual function slot 26)
struct CombatPath {
    char pad00[0x40];         // +0x00
    BSPathingRequest* destination;  // +0x40
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern "C" bool CombatPathManager_QueuePath(void* manager, CombatPath* self, BSPathingRequest** destination);

// Finds a valid destination and stores it in the path.  src: reasoned name
bool FindDestination(CombatPath* self)
{
    BSPathingRequest* destination = self->destination;
    if (destination != NULL)
        destination->IncRef();

    bool found = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &destination);

    if (destination != NULL)
        destination->DecRef();

    return found;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141181da0  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x40.
struct CountedArgumentOwner40 {
    char unk00[0x40];                // 00
    CombatPathingRequest* argument;  // 40
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x40 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(CountedArgumentOwner40* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141181e00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Actor_AITimeStamp {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp* next;
};

struct Table_BSTScatterTableBase_Rehash_Actor_AITimeStamp
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(Table_BSTScatterTableBase_Rehash_Actor_AITimeStamp* table, Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp* source);

void BSTScatterTableBase_Rehash_Actor_AITimeStamp(Table_BSTScatterTableBase_Rehash_Actor_AITimeStamp* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp* entries = (Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_Actor_AITimeStamp* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Actor_AITimeStamp

// @f4 0x141181f50  game/ai/combat/CombatState.h:171
// A 40-byte array element.
struct ArrayEntry40
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// A BSTArray of 40-byte elements: the heap block, then the count.
struct ArrayEntry40Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void CombatState_RemoveUnreachableTarget(uint32_t a_index);
};

// Removes the element at a_index, moving the ones after it down.
void ArrayEntry40Array::CombatState_RemoveUnreachableTarget(uint32_t a_index)
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, a_index, a_index + 1, base.size - a_index - 1, sizeof(ArrayEntry40));
		--base.size;
	}
}

// @f4 0x141181fa0  game/ai/combat/CombatBehaviorTreeNode.inl:59
struct FrameValueStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

class FrameValueArgument;
void CombatFlagsT_int_SaveGame(void* value, FrameValueArgument* argument);   // works on the frame's value at +4

// src: the function's name is not known. Passes the current frame's +4 value and the third argument to CombatFlagsT_int_SaveGame.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatUnreachableTargetAddedEvent(void* owner, FrameValueStack* stack, FrameValueArgument* argument)
{
    CombatFlagsT_int_SaveGame(stack->data + (static_cast<uint64_t>(stack->frame) + 4), argument);
}

// @f4 0x141181fc0  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorCheckUnreachableTarget_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCheckUnreachableTarget(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorCheckUnreachableTarget_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}

// @f4 0x141181fe0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocation {
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocation(void* apUnused, char* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocation

// @f4 0x141182000  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationLargeActor(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save_CombatObject(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}

// @f4 0x141182020  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationOnNavmesh {
struct CombatBehaviorThread
{
	char* Stack_pBuffer;          // 00
	void* unk008;
	void* unk010;
	void* StackFrameArray_ExtendedBuffer_Core_Buffer;
	void* unk020;
	void* unk028;
	void* unk030;
	void* unk038;
	void* unk040;
	void* unk048;
	void* unk050;
	void* unk058;
	void* unk060;
	void* unk068;
	void* unk070;
	void* unk078;
	void* unk080;
	void* unk088;
	void* unk090;
	void* unk098;
	void* unk0A0;
	void* unk0A8;
	void* unk0B0;
	void* unk0B8;
	void* unk0C0;
	void* unk0C8;
	void* unk0D0;
	void* unk0D8;
	void* unk0E0;
	void* unk0E8;
	void* unk0F0;
	void* unk0F8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	unsigned int uiStackPosition; // 120: byte offset of the value inside m_data
};

void* CombatObjectT_Save_CombatObject(void* a_target, void* a_value);

struct ValueHandler
{
	void* CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationOnNavmesh(CombatBehaviorThread* a_block, void* a_target);
};

void* ValueHandler::CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationOnNavmesh(CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
	return CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apThread->Stack_pBuffer + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x141182040  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorReturnToCombatArea {
struct SavedObject;
struct SaveBuffer;
struct RecordSerializer;

struct SavedObjectPair {
    SavedObject* first;
    SavedObject* second;
};

struct ObjectRecordBuffer {
    const uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    std::aligned_storage<0x110, 8>::type writerState;
    uint32_t recordOffset;
};

void CombatObjectT_Save_CombatObject(SaveBuffer* buffer, const SavedObject* object);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorReturnToCombatArea(RecordSerializer*, const ObjectRecordBuffer* apThread, SaveBuffer* apSaveGameBuffer)
{
    const auto* pair = reinterpret_cast<const SavedObjectPair*>(apThread->data + apThread->recordOffset);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, pair->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, pair->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorReturnToCombatArea

// @f4 0x141182090  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindValidLocation {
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
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindValidLocation(Holder* holder)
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
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindValidLocation

// @f4 0x1411820f0  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyReturnToCombatArea {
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
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(Holder* holder)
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
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141182150  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation {
// Reference-counted object: vtable at +0x00, reference count at +0x08.
struct CombatPathingRequest {
    void** vtable;
    long uiRefCount;
};

// Holder of one counted reference, copied in and released at scope end.
struct ReferenceHolder {
    CombatPathingRequest* object;
};

// Local scope object built from the key argument.
struct ScopeObject {
    void** vtable;
    uint8_t unk_08[0x8];
};

void PathingStreamSaveGame_ctor(ScopeObject* scope, void* key);
void PathingStreamSaveGame_dtor(ScopeObject* scope);
void CombatPathingGoalPolicyFindValidLocation_SaveGame(void* member, void* key);
int CombatPathingSearchPolicyStandard_SaveGame(void* member, void* key);

struct Owner {
    ReferenceHolder holder;      // +0x00
    uint8_t unk_08[0x18];        // +0x08
    uint8_t unk_20[0x10];        // +0x20
};

// Generic per-owner step: copies the held reference, calls the scope object's slot 12, then forwards.
int CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation(Owner* owner, void* apSaveGameBuffer)
{
    {
        ScopeObject scope;
        PathingStreamSaveGame_ctor(&scope, apSaveGameBuffer);

        ReferenceHolder copy;
        copy.object = owner->holder.object;
        if (copy.object != 0) {
            _InterlockedIncrement(&copy.object->uiRefCount);
        }

        reinterpret_cast<void (*)(ScopeObject*, ReferenceHolder*)>(scope.vtable[12])(&scope, &copy);

        CombatPathingRequest* held = copy.object;
        if (held != 0) {
            if (_InterlockedDecrement(&held->uiRefCount) == 0) {
                reinterpret_cast<void (*)(CombatPathingRequest*, int)>(held->vtable[0])(held, 1);
            }
        }

        PathingStreamSaveGame_dtor(&scope);
    }
    CombatPathingGoalPolicyFindValidLocation_SaveGame(&owner->unk_08, apSaveGameBuffer);
    return CombatPathingSearchPolicyStandard_SaveGame(&owner->unk_20, apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141182270  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc {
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
extern void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation(void* member, void* argument);
extern void PathingStreamSaveGame_ctor(HandlerObject* handler, void* argument);
extern void PathingStreamSaveGame_dtor(HandlerObject* handler);
extern void CombatPathManager_GetPath(void* context, Object* object, Counted** result);
extern void MemoryManager_Deallocate(void* heap, void* memory, int flags);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void BSPathingSolution_dtor(Counted* counted);

// Runs a handler against the object, then releases the shared result.
void CombatPathT_SaveGame_CombatCoveredPath_CombatPathingGoalPolicyFindValidLocation(Object* object, void* apSaveGameBuffer)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(object, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation(object->field_d0, apSaveGameBuffer);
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
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorMisc

// @f4 0x1411826a0  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
class BGSSaveFormBuffer;
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathManager;

template <class Goal, class Search>
class CombatPathRequestGeneric;

template <class Base, class Request, class Destination>
class CombatPathT {
public:
    void Save(BGSSaveFormBuffer* buffer);
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>
    ReturnToCombatAreaRequest;
typedef CombatPathT<CombatCoveredPath, ReturnToCombatAreaRequest, CombatPathDestinationLocation>
    ReturnToCombatAreaPath;

struct SerializedPath {
    volatile long referenceCount;
};

struct PathingStreamSaveGame {
    typedef void (*WritePath)(PathingStreamSaveGame*, SerializedPath**);

    const WritePath* dispatch;
    BGSSaveFormBuffer* buffer;
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatCoveredPath_SaveGame(ReturnToCombatAreaPath* path, BGSSaveFormBuffer* buffer);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(ReturnToCombatAreaRequest* request, BGSSaveFormBuffer* buffer);
void CombatPathDestinationLocation_SaveGame(CombatPathDestinationLocation* destination, BGSSaveFormBuffer* buffer);
void PathingStreamSaveGame_ctor(PathingStreamSaveGame* stream, BGSSaveFormBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStreamSaveGame* stream);
void CombatPathManager_GetPath(CombatPathManager* manager, ReturnToCombatAreaPath* path, SerializedPath** result);
void BSPathingSolution_dtor(SerializedPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: RTTI (owning path specialization) and the PathingStreamSaveGame writer.
template <>
void ReturnToCombatAreaPath::Save(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned char* path = reinterpret_cast<unsigned char*>(this);
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(reinterpret_cast<ReturnToCombatAreaRequest*>(path + 0x78), apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(reinterpret_cast<CombatPathDestinationLocation*>(path + 0xd8), apSaveGameBuffer);

    const uint32_t condition = *reinterpret_cast<const uint32_t*>(path + 0x40);
    if (condition == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);

        SerializedPath* sppath = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
        stream.dispatch[13](&stream, &sppath);

        SerializedPath* retained = sppath;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0) {
            BSPathingSolution_dtor(retained);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, retained, false);
        }

        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141182770  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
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
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation(void* field, void* argument);
void PathingStreamSaveGame_ctor(Lookup* lookup, void* argument);
void PathingStreamSaveGame_dtor(Lookup* lookup);
void CombatPathManager_GetPath(void* manager, Owner* owner, CountedObject** result);
void BSPathingSolution_dtor(CountedObject* object);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

void CombatPathT_SaveGame_CombatPathingGoalPolicyFindValidLocation_CombatPathDestinationNone(Owner* owner, void* apSaveGameBuffer)
{
    CombatPath_SaveGame(owner);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation(&owner->field_40, apSaveGameBuffer);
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
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141182840  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {

// Path state of a combat path; 0x40 bytes.  src: PDB 1.10.155
struct CombatPath {
    void* vtable;                   // NiRefObject header
    unsigned char pad08[0x0C];
    int eState;                     // 0x14
    unsigned char pad18[0x28];
};

// CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,
// CombatPathingSearchPolicyStandard> subobject; 0x60 bytes at offset 0x40.  src: PDB 1.10.155
struct CombatPathRequest {
    unsigned char pad0[0x60];
};


// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
class CombatPathT {
public:
    CombatPath base;                            // +0x00, CombatPath base class
    CombatPathRequest request;                  // +0x40
    CombatPathDestinationLocation destination;  // +0xA0
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// Save stream over a BGSSaveGameBuffer; 0x10 bytes, PathingStream vtable pointer first.  src: PDB 1.10.155
struct PathingStreamSaveGame {
    void* pVtbl;
    unsigned char pad8[0x08];
};

// Intrusive-ref-count smart pointer holding a BSPathingSolution.  src: PDB 1.10.155
struct BSPathingSolutionPtr;

// Slot 13 of the PathingStream vtable writes a pathing solution into the stream.  src: reasoned
typedef void (*DoWritePathingSolution_t)(PathingStreamSaveGame* self, BSPathingSolution** appSolution);
struct PathingStreamVTable {
    void* slot[13];
    DoWritePathingSolution_t DoWritePathingSolution;
};

// Intrusive-ref-count smart pointer holding a BSPathingSolution.  src: PDB 1.10.155
struct BSPathingSolutionPtr {
    BSPathingSolution* pPtr;
};

extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;                // CombatPathManager singleton instance pointer
extern unsigned char MemoryManager_Instance_cbuffer[];      // MemoryManager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;         // MemoryManager initialization state

void CombatPath_SaveGame(CombatPath* self, BGSSaveGameBuffer* apSaveGameBuffer);                        // CombatPath::SaveGame
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(CombatPathRequest* self, BGSSaveGameBuffer* apSaveGameBuffer);                 // request base SaveGame
void CombatPathDestinationLocation_SaveGame(CombatPathDestinationLocation* self, BGSSaveGameBuffer* apSaveGameBuffer);     // destination SaveGame
void PathingStreamSaveGame_ctor(PathingStreamSaveGame* pStream, BGSSaveGameBuffer* apSaveGameBuffer);          // PathingStreamSaveGame ctor
void PathingStreamSaveGame_dtor(PathingStreamSaveGame* pStream);                                               // PathingStreamSaveGame dtor
void CombatPathManager_GetPath(void* apManager, CombatPathT* apPath, BSPathingSolutionPtr* appSolution);      // CombatPathManager::GetPath
void BSPathingSolution_dtor(BSPathingSolution* apSolution);                                                // BSPathingSolution::~BSPathingSolution
void MemoryManager_UpdateInitState(unsigned char* apMemoryManager, unsigned int* apInitFence);                    // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(unsigned char* apMemoryManager, void* apMemory, bool abFree);                  // MemoryManager::Deallocate

// Saves the path and, when it is still seeking its destination, also writes the live solution.
void CombatPathT::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPath_SaveGame(&base, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(&request, apSaveGameBuffer);
    CombatPathDestinationLocation_SaveGame(&destination, apSaveGameBuffer);

    if (base.eState == 8)
    {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);

        BSPathingSolutionPtr sppath;
        sppath.pPtr = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);

        ((PathingStreamVTable*)stream.pVtbl)->DoWritePathingSolution(&stream, &sppath.pPtr);

        BSPathingSolution* pPtr = sppath.pPtr;
        if (pPtr != nullptr && _InterlockedDecrement((long*)pPtr) == 0)
        {
            BSPathingSolution_dtor(pPtr);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
        }

        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141182910  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation {
struct Object
{
    void* unk00;
};

void CombatPathingRequest_SaveGame(Object* self);
void CombatPathingGoalPolicyFindValidLocation_SaveGame(void* self, void* arg);
void CombatPathingSearchPolicyStandard_SaveGame(void* self, void* arg);

void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation(Object* self, void* apSaveGameBuffer)
{
    CombatPathingRequest_SaveGame(self);
    CombatPathingGoalPolicyFindValidLocation_SaveGame((char*)self + 0x168, apSaveGameBuffer);
    CombatPathingSearchPolicyStandard_SaveGame((char*)self + 0x180, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141182950  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea {
struct Object;



struct Object
{
	char pad00[0x168];
	CombatPathingGoalPolicyReturnToCombatArea k168;
	CombatPathingSearchPolicyStandard k1a8;
};

void CombatPathingRequest_SaveGame();
void CombatPathingGoalPolicyReturnToCombatArea_SaveGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea(Object* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatPathingRequest_SaveGame();
	CombatPathingGoalPolicyReturnToCombatArea_SaveGame(&apThis->k168, apSaveGameBuffer);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k1a8, apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141182990  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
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

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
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

// src: PC_PDB_2019 0x141182990
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141182c40  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindValidLocation {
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

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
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

// src: PC_PDB_2019 0x141182c40
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard >::Search()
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141182ef0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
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

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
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

// src: PC_PDB_2019 0x141182ef0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411831a0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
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

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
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

// src: PC_PDB_2019 0x1411831a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard >::Search()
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
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x141183900  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2 {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2

// @f4 0x141183a90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_Actor_AITimeStamp(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_Actor_AITimeStamp(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2

// @f4 0x141183bc0  game/ai/combat/CombatState.h:174
namespace ns_CombatState_SetUnreachableTarget {
struct CombatState;
struct Actor;
struct BGSWorldLocation;

void CombatState_ModifyUnreachableTargetDistance(CombatState* state, Actor* target, const BGSWorldLocation* location,
                  float distance, bool add);

void CombatState_SetUnreachableTarget(CombatState* state, Actor* apTarget, const BGSWorldLocation& arTargetWorldLoc, float afDistance)
{
    CombatState_ModifyUnreachableTargetDistance(state, apTarget, &arTargetWorldLoc, afDistance, false);
}
}   // namespace ns_CombatState_SetUnreachableTarget

// @f4 0x141183c00  game/ai/combat/CombatBehaviorMisc.cpp:605
uint64_t CombatPathingGoalPolicyLocation_SetupGoal(uint64_t, uint64_t);

uint64_t CombatPathingGoalPolicyReturnToCombatArea_Setup(uint64_t self, uint64_t apSearch)
{
    *reinterpret_cast<uint64_t*>(self) = apSearch;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apSearch + 0x170);
    CombatPathingGoalPolicyLocation_SetupGoal(self, value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x168);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
    *reinterpret_cast<uint8_t*>(value6 + 0xad) = 1;
    return value6;
}

// @f4 0x141183c40  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc

// @f4 0x141183c50  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_2 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_2(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 304, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_2

// @f4 0x141183c60  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_3 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_3(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_3

// @f4 0x141183c70  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_4 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorMisc_4(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 248, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorMisc_4

// @f4 0x141183c80  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141183c90  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141183ca0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141183cb0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 160, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141183cc0  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindValidLocation()
{
}

// @f4 0x141183cd0  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyReturnToCombatArea()
{
}

// @f4 0x141183ce0  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc()
{
}

// @f4 0x141183cf0  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorMisc_2()
{
}

// @f4 0x141183d00  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation()
{
}

// @f4 0x141183d10  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea()
{
}

// @f4 0x141183d20  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation()
{
}

// @f4 0x141183d30  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea()
{
}

// @f4 0x141183d40  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation()
{
}

// @f4 0x141183d50  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea()
{
}

// @f4 0x141183d60  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindValidLocation {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct CombatPathingGoalPolicyFindValidLocation {
    uint64_t pSearch;
    NiPoint3 GoalLocation;
    bool ucTraversalFlags;
};

extern "C" bool CombatPathingRequest_SetupSearch(void* self, CombatNavmeshSearch* search);
extern "C" CombatPathingGoalPolicyFindValidLocation* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation(CombatNavmeshSearch* search);
extern "C" CombatPathingSearchPolicyStandard* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(CombatNavmeshSearch* search);

struct SetupReq {
    uint8_t unk00[0x168];
    CombatPathingGoalPolicyFindValidLocation goal;
    CombatPathingSearchPolicyStandard searchPol;

    bool SetupSearch(CombatNavmeshSearch* search);
};

bool SetupReq::SetupSearch(CombatNavmeshSearch* apSearch) {
    bool ok = CombatPathingRequest_SetupSearch(this, apSearch);
    if (ok) {
        CombatPathingGoalPolicyFindValidLocation* dstGoal = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation(apSearch);
        if (dstGoal) {
            *dstGoal = goal;
        }
        CombatPathingSearchPolicyStandard* dstSearch = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141183e10  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyReturnToCombatArea {

struct Owner {
    uint8_t unk000[0x168];
    uint8_t unk168[0x40];
    CombatPathingSearchPolicyStandard unk1a8;
};

bool CombatPathingRequest_SetupSearch(Owner* owner, void* target);
void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea(void* target);
void CombatPathingGoalPolicyReturnToCombatArea_operator_assign(void* object, void* data);
CombatPathingSearchPolicyStandard* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* target);

bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyReturnToCombatArea(Owner* owner, void* apSearch)
{
    bool result = CombatPathingRequest_SetupSearch(owner, apSearch);
    if (result)
    {
        void* object = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea(apSearch);
        if (object)
            CombatPathingGoalPolicyReturnToCombatArea_operator_assign(object, owner->unk168);
        CombatPathingSearchPolicyStandard* destination = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (destination)
            *destination = owner->unk1a8;
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141184050  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorMisc(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc

// @f4 0x141184060  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_2 {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorMisc_2(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorMisc_2

// @f4 0x141184070  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// Forward declarations
struct CombatPathRequestGeneric; // src: PDB 1.10.155
struct CombatPathT; // src: PDB 1.10.155

__int64 __fastcall CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation(CombatPathRequestGeneric *request, CombatPathT *path);

// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::StartRequest // src: PDB 1.10.155
__int64 __fastcall CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(CombatPathT *thisPtr)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation((CombatPathRequestGeneric *)((char *)thisPtr + 0x98), thisPtr);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141184080  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141184090  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x1411840a0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x1411840b0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindValidLocation(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x1411840c0  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyReturnToCombatArea(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x1411840d0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual bool StartSearch(void* apArg);
};

bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(char* apThis)
{
	bool bResult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bResult && (*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->StartSearch(apThis))
		bResult = true;
	return bResult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141184120  game/ai/combat/CombatPathBuilder.inl:361
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}

// @f4 0x141184170  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual bool StartSearch(void* apArg);
};

bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(char* apThis)
{
	bool bResult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bResult && (*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->StartSearch(apThis))
		bResult = true;
	return bResult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411841c0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual bool StartSearch(void* apArg);
};

bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard(char* apThis)
{
	bool bResult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bResult && (*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->StartSearch(apThis))
		bResult = true;
	return bResult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x141184210  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatUnreachableTargetAddedEvent {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWaitForEventBase_Update_CombatUnreachableTargetAddedEvent(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatUnreachableTargetAddedEvent(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatUnreachableTargetAddedEvent(BehaviorThread* apThread)
{
    CombatBehaviorWaitForEventBase_Update_CombatUnreachableTargetAddedEvent(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatUnreachableTargetAddedEvent

// @f4 0x141184220  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCheckUnreachableTarget {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCheckUnreachableTarget_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCheckUnreachableTarget(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCheckUnreachableTarget(BehaviorThread* apThread)
{
    CombatBehaviorCheckUnreachableTarget_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCheckUnreachableTarget

// @f4 0x141184230  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindValidLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update(BehaviorThread* apThread)
{
    CombatBehaviorFindValidLocation_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update

// @f4 0x141184240  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationLargeActor {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorFindValidLocation_Update(unsigned __int64, CombatBehaviorThread*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationLargeActor(int, CombatBehaviorThread* apThread) { CombatBehaviorFindValidLocation_Update(apThread->uiStackPosition + apThread->Stack_pBuffer, apThread); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationLargeActor

// @f4 0x141184250  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationOnNavmesh {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorFindValidLocation_Update(unsigned __int64, CombatBehaviorThread*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationOnNavmesh(int, CombatBehaviorThread* apThread) { CombatBehaviorFindValidLocation_Update(apThread->uiStackPosition + apThread->Stack_pBuffer, apThread); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x141184260  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorReturnToCombatArea_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update(BehaviorThread* apThread)
{
    CombatBehaviorReturnToCombatArea_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update

// @f4 0x141184270  game/ai/combat/CombatBehaviorFlowControl.inl:368
namespace ns_CombatBehaviorWaitForEventBase_Update_CombatUnreachableTargetAddedEvent {
class CombatUnreachableTargetAddedEvent;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t eState;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x141184270
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = CombatBehaviorController_pCurrentThread->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    } else {
        CombatBehaviorController_pCurrentThread->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatUnreachableTargetAddedEvent const>, CombatUnreachableTargetAddedEvent const>::Update();
}   // namespace ns_CombatBehaviorWaitForEventBase_Update_CombatUnreachableTargetAddedEvent

// @f4 0x141184320  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc {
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

void CombatPathT_UpdateDestination_CombatBehaviorMisc(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc

// @f4 0x141184350  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_2 {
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

void CombatPathT_UpdateDestination_CombatBehaviorMisc_2(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_2

// @f4 0x141184380  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_3 {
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

void CombatPathT_UpdateDestination_CombatBehaviorMisc_3(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_3

// @f4 0x1411843b0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_4 {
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

void CombatPathT_UpdateDestination_CombatBehaviorMisc_4(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorMisc_4

// @f4 0x1411843e0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141184410  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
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

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x141184440  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141184470  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea {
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

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea(Obj* obj)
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
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x1411844a0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatState {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatState(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatState(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatState

// @f4 0x1411844b0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatUnreachableTargetAddedEvent {
class CombatUnreachableTargetAddedEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatUnreachableTargetAddedEvent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorBranch_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatUnreachableTargetAddedEvent

// @f4 0x1411844c0  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorCheckUnreachableTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCheckUnreachableTarget(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x1411844d0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocation {
class CombatBehaviorFindValidLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocation(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocation

// @f4 0x1411844e0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationLargeActor {
class CombatBehaviorFindValidLocationLargeActor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationLargeActor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationLargeActor

// @f4 0x1411844f0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationOnNavmesh {
class CombatBehaviorFindValidLocationOnNavmesh;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationOnNavmesh(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x141184500  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorReturnToCombatArea {
class CombatBehaviorReturnToCombatArea;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorReturnToCombatArea(CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorReturnToCombatArea

// @f4 0x142abe7c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc

// @f4 0x142abe7f0  bsmain/bspointerhandlemanager.h:614
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void BSReadWriteLock_ctor(void *object);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMisc() { BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock); }

// @f4 0x142abe800  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc

// @f4 0x142abe810  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc

// @f4 0x142abe820  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc

// @f4 0x142abe830  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatBehaviorMisc {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatAreaChangedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatBehaviorMisc()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatAreaChangedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatBehaviorMisc

// @f4 0x142abe850  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatBehaviorMisc {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatBehaviorMisc()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatBehaviorMisc

// @f4 0x142abe870  game/ai/combat/CombatBehaviorMisc.cpp:288
namespace ns_init_CheckUnreachableTargetTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCheckUnreachableTarget {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCheckUnreachableTarget CheckUnreachableTargetTree;
// vtable of CombatBehaviorTreeCheckUnreachableTarget (src: RTTI)
extern const void* const CombatBehaviorTreeCheckUnreachableTarget_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_CheckUnreachableTargetTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "CheckUnreachableTarget": dynamic initializer of the global CombatBehaviorTreeCheckUnreachableTarget
void InitCombatBehaviorTreeCheckUnreachableTarget()
{
    CombatBehaviorTree_ctor(&CheckUnreachableTargetTree, "CheckUnreachableTarget");
    CheckUnreachableTargetTree.vtable = CombatBehaviorTreeCheckUnreachableTarget_vftable;
    atexit_atonexit(atexit_CheckUnreachableTargetTree);
}
}   // namespace ns_init_CheckUnreachableTargetTree

// @f4 0x142abe8b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorMisc {
extern float DEG_1_CombatBehaviorMisc;
extern float DEG_15_CombatBehaviorMisc;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorMisc()
{
    DEG_15_CombatBehaviorMisc = DEG_1_CombatBehaviorMisc * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorMisc

// @f4 0x142abe8d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorMisc {
extern float DEG_TO_RAD_CombatBehaviorMisc;
extern float DEG_1_CombatBehaviorMisc;

void init_DEG_1_CombatBehaviorMisc()
{
    DEG_1_CombatBehaviorMisc = DEG_TO_RAD_CombatBehaviorMisc;
}
}   // namespace ns_init_DEG_1_CombatBehaviorMisc

// @f4 0x142abe8f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorMisc[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMisc()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorMisc, 0);
}

// @f4 0x142abe900  game/ai/combat/CombatBehaviorMisc.cpp:748
namespace ns_init_FindValidLocationTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindValidLocation {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFindValidLocation FindValidLocationTree;
// vtable of CombatBehaviorTreeFindValidLocation (src: RTTI)
extern const void* const CombatBehaviorTreeFindValidLocation_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_FindValidLocationTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "FindValidLocation": dynamic initializer of the global CombatBehaviorTreeFindValidLocation
void InitCombatBehaviorTreeFindValidLocation()
{
    CombatBehaviorTree_ctor(&FindValidLocationTree, "FindValidLocation");
    FindValidLocationTree.vtable = CombatBehaviorTreeFindValidLocation_vftable;
    atexit_atonexit(atexit_FindValidLocationTree);
}
}   // namespace ns_init_FindValidLocationTree

// @f4 0x142abe940  game/ai/combat/CombatBehaviorMisc.cpp:582
namespace ns_init_ReturnToCombatAreaTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeReturnToCombatArea {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeReturnToCombatArea ReturnToCombatAreaTree;
// vtable of CombatBehaviorTreeReturnToCombatArea (src: RTTI)
extern const void* const CombatBehaviorTreeReturnToCombatArea_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ReturnToCombatAreaTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "ReturnToCombatArea": dynamic initializer of the global CombatBehaviorTreeReturnToCombatArea
void InitCombatBehaviorTreeReturnToCombatArea()
{
    CombatBehaviorTree_ctor(&ReturnToCombatAreaTree, "ReturnToCombatArea");
    ReturnToCombatAreaTree.vtable = CombatBehaviorTreeReturnToCombatArea_vftable;
    atexit_atonexit(atexit_ReturnToCombatAreaTree);
}
}   // namespace ns_init_ReturnToCombatAreaTree

// @f4 0x142abe980  game/ai/combat/CombatBehaviorMisc.cpp:778
namespace ns_init_autoRegisterCombatPathingRequestFindValidLocation {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindValidLocation(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindValidLocation(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindValidLocation(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFindValidLocation();

extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_61;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_62;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindValidLocation_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_63;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_64;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_65;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindValidLocation() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindValidLocation(&autoRegisterCombatPathingRequestFindValidLocation, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindValidLocation(&autoRegisterCombatPathingRequestFindValidLocation_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindValidLocation(&autoRegisterCombatPathingRequestFindValidLocation_at_10);
    autoRegisterCombatPathingRequestFindValidLocation.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_61;
    autoRegisterCombatPathingRequestFindValidLocation_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_62;
    autoRegisterCombatPathingRequestFindValidLocation_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindValidLocation_CombatPath;
    autoRegisterCombatPathingRequestFindValidLocation_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_63;
    autoRegisterCombatPathingRequestFindValidLocation_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_64;
    autoRegisterCombatPathingRequestFindValidLocation_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_65;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFindValidLocation);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFindValidLocation

// @f4 0x142abea20  game/ai/combat/CombatBehaviorMisc.cpp:616
namespace ns_init_autoRegisterCombatPathingRequestReturnToCombatArea {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyReturnToCombatArea(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyReturnToCombatArea(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyReturnToCombatArea(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestReturnToCombatArea();

extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_8;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_10;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_18;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_20;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_55;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_56;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_57;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_58;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_59;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_60;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestReturnToCombatArea() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyReturnToCombatArea(&autoRegisterCombatPathingRequestReturnToCombatArea, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyReturnToCombatArea(&autoRegisterCombatPathingRequestReturnToCombatArea_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyReturnToCombatArea(&autoRegisterCombatPathingRequestReturnToCombatArea_at_10);
    autoRegisterCombatPathingRequestReturnToCombatArea.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_55;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_56;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_57;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_58;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_59;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_60;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestReturnToCombatArea);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestReturnToCombatArea

// @f4 0x142abeac0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMisc {
extern float fHk2BSScaleSC_CombatBehaviorMisc;
extern float fBS2HkScaleSC_CombatBehaviorMisc;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMisc()
{
    fBS2HkScaleSC_CombatBehaviorMisc = 1.0f / fHk2BSScaleSC_CombatBehaviorMisc;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMisc

// @f4 0x142abeae0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMisc {
extern float DEG_15_CombatBehaviorMisc;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorMisc;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMisc()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorMisc = DEG_15_CombatBehaviorMisc;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMisc

// @f4 0x142abeb00  bspathfinding/MovementDefines.h:205
extern float DEG_1_CombatBehaviorMisc;
extern float fSmallAngleS_CombatBehaviorMisc;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorMisc()
{
    fSmallAngleS_CombatBehaviorMisc = DEG_1_CombatBehaviorMisc;
}

// @f4 0x142abeb20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMisc {
extern float DEG_1_CombatBehaviorMisc;
extern float fSmallAngleSpeedS_CombatBehaviorMisc;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMisc()
{
    fSmallAngleSpeedS_CombatBehaviorMisc = DEG_1_CombatBehaviorMisc;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMisc

// @f4 0x142abeb40  game/ai/combat/CombatBehaviorMisc.cpp:951
namespace ns_init_registerCombatDisableActionController {
struct GlobalObject;
extern GlobalObject registerCombatDisableActionController;
void AutoRegisterCombatObject_CombatDisableActionController_ctor(GlobalObject* object);
void atexit_registerCombatDisableActionController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatDisableActionController()
{
    AutoRegisterCombatObject_CombatDisableActionController_ctor(&registerCombatDisableActionController);
    return atexit_atonexit(atexit_registerCombatDisableActionController);
}
}   // namespace ns_init_registerCombatDisableActionController

// @f4 0x142abeb60  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMisc {
extern float fBS2HkScaleSC_CombatBehaviorMisc;
extern float vBS2HkScaleSC_CombatBehaviorMisc;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorMisc;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorMisc;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMisc()
{
	vBS2HkScaleSC_CombatBehaviorMisc = fBS2HkScaleSC_CombatBehaviorMisc;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorMisc = fBS2HkScaleSC_CombatBehaviorMisc;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorMisc = fBS2HkScaleSC_CombatBehaviorMisc;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMisc

// @f4 0x142abeb90  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMisc {
extern float fHk2BSScaleSC_CombatBehaviorMisc;
extern float vHk2BSScaleSC_CombatBehaviorMisc;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorMisc;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorMisc;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMisc()
{
	vHk2BSScaleSC_CombatBehaviorMisc = fHk2BSScaleSC_CombatBehaviorMisc;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorMisc = fHk2BSScaleSC_CombatBehaviorMisc;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorMisc = fHk2BSScaleSC_CombatBehaviorMisc;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMisc

// @f4 0x142becb70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc

// @f4 0x142becbd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc

// @f4 0x142becbe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc

// @f4 0x142becbf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc

// @f4 0x142becc00
namespace ns_atexit_CheckUnreachableTargetTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CheckUnreachableTargetTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_CheckUnreachableTargetTree() { CombatBehaviorTree_dtor(&CheckUnreachableTargetTree); }
}   // namespace ns_atexit_CheckUnreachableTargetTree

// @f4 0x142becc10
namespace ns_atexit_FindValidLocationTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FindValidLocationTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_FindValidLocationTree() { CombatBehaviorTree_dtor(&FindValidLocationTree); }
}   // namespace ns_atexit_FindValidLocationTree

// @f4 0x142becc20
namespace ns_atexit_ReturnToCombatAreaTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReturnToCombatAreaTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ReturnToCombatAreaTree() { CombatBehaviorTree_dtor(&ReturnToCombatAreaTree); }
}   // namespace ns_atexit_ReturnToCombatAreaTree

// @f4 0x142becc30
namespace ns_atexit_autoRegisterCombatPathingRequestFindValidLocation {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestFindValidLocation;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestFindValidLocation()
{
    autoRegisterCombatPathingRequestFindValidLocation.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestFindValidLocation

// @f4 0x142becc70
namespace ns_atexit_autoRegisterCombatPathingRequestReturnToCombatArea {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestReturnToCombatArea;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestReturnToCombatArea()
{
    autoRegisterCombatPathingRequestReturnToCombatArea.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestReturnToCombatArea

// @f4 0x142beccb0
namespace ns_atexit_registerCombatDisableActionController {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
};
extern CreatorRegistrations registerCombatDisableActionController;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_registerCombatDisableActionController()
{
    registerCombatDisableActionController.~CreatorRegistrations();
}
}   // namespace ns_atexit_registerCombatDisableActionController

// @f4 0x142beccc0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatState {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatState;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatState() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatState); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatState

// @f4 0x142beccd0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent

// @f4 0x142becce0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget

// @f4 0x142beccf0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation

// @f4 0x142becd00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor); }

// @f4 0x142becd10
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x142becd20
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea
