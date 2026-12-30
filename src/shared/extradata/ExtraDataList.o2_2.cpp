// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <emmintrin.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/FACTION_RANK.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefBase.h"
#include "shared/RefCountedObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ValueChainNode.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/SyncQueueObj.h"
#include "shared/FixedString.h"
#include "shared/ListNode.h"
#include "fields/ExtraMissingRefIDs.h"
#include "types/BGSKeyword.h"
#include "types/BGSGodRays.h"
#include "types/ActorCause.h"
#include "types/PackageSchedule.h"
#include "types/BGSMessage.h"
#include "types/MagicCaster.h"
#include "types/BGSSaveGameBuffer.h"

// @f4 0x1400ad5b0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_operator_mul_RefrInteraction {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_operator_mul_RefrInteraction(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_operator_mul_RefrInteraction

// @f4 0x1400ad5c0  gamebryo/corelibs/nimain/nismartpointer.h:131
namespace ns_NiPointer_TESObjectREFR_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_TESObjectREFR_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_TESObjectREFR_operator_mul

// @f4 0x1400ad5d0  bscore/BSTObjectArena.h:517
namespace ns_BSTObjectArena_Iterator_operator_mul_NiAVObject {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_operator_mul_NiAVObject(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_Iterator_operator_mul_NiAVObject

// @f4 0x1400ad5e0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_ExtraFollower_FollowerInfo_operator_inc

// @f4 0x1400ad5f0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_SubgraphHandle_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_SubgraphHandle_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_SubgraphHandle_operator_inc

// @f4 0x1400ad600  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BGSLocationRefType_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BGSLocationRefType_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BGSLocationRefType_operator_inc

// @f4 0x1400ad610  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_NiAVObject_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_NiAVObject_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_NiAVObject_operator_inc

// @f4 0x1400ad620  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString_operator_inc(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace ns_BSTArrayIterator_BSTTuple_BSFixedString_BSFixedString_operator_inc

// @f4 0x1400ad630  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_ExtraPowerLinks_Element_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_ExtraPowerLinks_Element_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_ExtraPowerLinks_Element_operator_inc

// @f4 0x1400ad640  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_FACTION_RANK_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_FACTION_RANK_operator_inc(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace ns_BSTArrayIterator_FACTION_RANK_operator_inc

// @f4 0x1400ad650  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_ExtraLinkedRef_LinkedRef_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_ExtraLinkedRef_LinkedRef_operator_inc(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace ns_BSTArrayIterator_ExtraLinkedRef_LinkedRef_operator_inc

// @f4 0x1400ad660  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_inc(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace ns_BSTArrayIterator_ExtraLinkedRefChildren_LinkedRefChild_operator_inc

// @f4 0x1400ad670  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_operator_inc_RefrInteraction {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_operator_inc_RefrInteraction(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_operator_inc_RefrInteraction

// @f4 0x1400ad680  bscore/BSTObjectArena.h:491
namespace ns_BSTObjectArena_Iterator_operator_inc_NiAVObject {
struct BlockIt {
    uint8_t* cur;
    uint8_t* end;
};

BlockIt* BSTObjectArena_Iterator_operator_inc_NiAVObject(BlockIt* self)
{
    uint8_t* end = self->end;
    uint8_t* next_slot = end + 0x100;
    self->cur += 8;
    if (self->cur < next_slot)
        return self;
    uint8_t* next = *(uint8_t**)next_slot;
    self->end = next;
    if (!next)
        return self;
    self->cur = next;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_NiAVObject

// @f4 0x1400ad6b0  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_BGSLocationRefType_BGSLocationRefType_operator_call_ExtraDataList {
bool ArrayEqualFunctor_BGSLocationRefType_BGSLocationRefType_operator_call_ExtraDataList(void* apThis, void** arOne, void** arTwo)
{
	return *arOne == *arTwo;
}
}   // namespace ns_ArrayEqualFunctor_BGSLocationRefType_BGSLocationRefType_operator_call_ExtraDataList

// @f4 0x1400ad6c0  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_BGSLocationRefType_BGSLocationRefType_operator_call_ExtraDataList_2 {
bool ArrayEqualFunctor_BGSLocationRefType_BGSLocationRefType_operator_call_ExtraDataList_2(void* apThis, void** arOne, void** arTwo)
{
	return *arOne == *arTwo;
}
}   // namespace ns_ArrayEqualFunctor_BGSLocationRefType_BGSLocationRefType_operator_call_ExtraDataList_2

// @f4 0x1400ad6d0  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_TESForm_TESForm_operator_call {
bool ArrayEqualFunctor_TESForm_TESForm_operator_call(void* apThis, void** arOne, void** arTwo)
{
	return *arOne == *arTwo;
}
}   // namespace ns_ArrayEqualFunctor_TESForm_TESForm_operator_call

// @f4 0x1400ad6e0  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_operator_call_ExtraLinkedRefChildren {
struct Key16 {
    void* ptr;
    uint32_t value;
};

struct KeyCmp {
    bool ArrayEqualFunctor_operator_call_ExtraLinkedRefChildren(const Key16* a, const Key16* b);
};

bool KeyCmp::ArrayEqualFunctor_operator_call_ExtraLinkedRefChildren(const Key16* arOne, const Key16* arTwo)
{
    return arOne->ptr == arTwo->ptr && arOne->value == arTwo->value;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_ExtraLinkedRefChildren

// @f4 0x1400ad700  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSGodRays_operator_call {
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSGodRays; looks up a form and checks the requested type.
BGSGodRays* LookupGodRays(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<BGSGodRays*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSGodRays_operator_call

// @f4 0x1400ad730  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESObjectREFR_operator_call {
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESObjectREFR; looks up a form and checks the requested type.
TESObjectREFR* LookupObjectReference(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESObjectREFR_operator_call

// @f4 0x1400ad760  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESWorldSpace_operator_call {
class TESWorldSpace : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESWorldSpace; looks up a form and checks the requested type.
TESWorldSpace* LookupWorldSpace(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESWorldSpace_operator_call

// @f4 0x1400ad810  shared/extradata/ExtraDataList.cpp:9273
namespace ns_LinkedRefFinder_operator_call {

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    const unsigned int* Addr() const { return &handle.value; }
    Handle handle;
};

class BGSRefAlias {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetLinkedRef(BGSKeyword* kw) const;
};

struct SmartPtr {
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        if (ptr) {
            BSHandleRefObject* ref = &ptr->handleRef;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
    TESObjectREFR* ptr;
};

extern bool ResolveHandle(const unsigned int* handle, SmartPtr& out);

struct Functor {
    uint64_t pad00;
    TESObjectREFR* outRef;
    BGSKeyword* keyword;
};

static __forceinline uint32_t ResolveAndStore(const unsigned int* h, Functor* self) {
    SmartPtr sp;
    ResolveHandle(h, sp);
    self->outRef = sp.ptr;
    return (sp.ptr == 0) ? 1 : 0;
}

extern "C" uint32_t LinkedRefFinder_operator_call(Functor* self, const BGSRefAlias* arRefAlias) {
    return ResolveAndStore(arRefAlias->GetLinkedRef(self->keyword).Addr(), self);
}
}   // namespace ns_LinkedRefFinder_operator_call

// @f4 0x1400ad8a0  shared/extradata/ExtraDataList.cpp:9469
namespace ns_SearchLinkedRefChildrenFunctor_operator_call {
class Functor
{
public:
    virtual void v0();
    virtual int SearchLinkedRefChildrenFunctor_operator_call(void* parent, void* child) throw();

    void* target;       // 0x08
    void* current;      // 0x10
    void* found;        // 0x18
};

int Functor::SearchLinkedRefChildrenFunctor_operator_call(void* apKeyword, void* apRef) throw()
{
    int result = 1;
    if (apKeyword == target) {
        void* held = current;
        if (held == apRef)
            current = 0;
        else if (!held) {
            found = apRef;
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_SearchLinkedRefChildrenFunctor_operator_call

// @f4 0x1400ad8d0  shared/extradata/ExtraDataList.cpp:15114
namespace ns_VoiceTypeFinder_operator_call {
extern "C" void* BGSRefAlias_GetForcedVoiceType(void* input);

// src: reasoned name
uint32_t StoreResolvedPointerAndCheckNull(void** slots, void* arRefAlias)
{
    void* resolved = BGSRefAlias_GetForcedVoiceType(arRefAlias);
    slots[1] = resolved;
    return resolved == 0;
}
}   // namespace ns_VoiceTypeFinder_operator_call

// @f4 0x1400ad8f8
namespace ns_NonActorMagicCaster_vector_deleting_dtor {
struct NonActorMagicCasterPrimaryBase {
    virtual ~NonActorMagicCasterPrimaryBase();
    char pad[0x10];
};

struct NonActorMagicCasterSecondaryBase {
    virtual ~NonActorMagicCasterSecondaryBase();
};

class NonActorMagicCaster : public NonActorMagicCasterPrimaryBase, public NonActorMagicCasterSecondaryBase {
public:
    // src: RTTI 0x1400ad8f8
    virtual ~NonActorMagicCaster();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<NonActorMagicCaster>();
}   // namespace ns_NonActorMagicCaster_vector_deleting_dtor

// @f4 0x1400ad910
namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_ExtraFollowerSwimBreadcrumb_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_ExtraFollowerSwimBreadcrumb_scalar_deleting_dtor(int flags)
{
    BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_scalar_deleting_dtor

// @f4 0x1400ad970
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSSimpleList_REF_ACTIVATE_DATA_dtor(void* object);

void* BSSimpleList_REF_ACTIVATE_DATA_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSSimpleList_REF_ACTIVATE_DATA_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_scalar_deleting_dtor

// @f4 0x1400ad9d0
namespace ns_BSSimpleList_RunOncePackage_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSSimpleList_RunOncePackage_dtor(void* object);

void* BSSimpleList_RunOncePackage_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSSimpleList_RunOncePackage_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSSimpleList_RunOncePackage_scalar_deleting_dtor

// @f4 0x1400ada30
namespace ns_BSSimpleList_Crime_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSSimpleList_Crime_dtor(void* object);

void* BSSimpleList_Crime_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSSimpleList_Crime_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSSimpleList_Crime_scalar_deleting_dtor

// @f4 0x1400ada90
namespace ns_BSSimpleList_TESObjectREFR_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESObjectREFR_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESObjectREFR_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESObjectREFR_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESObjectREFR_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_scalar_deleting_dtor

// @f4 0x1400adaf0
namespace ns_BSSimpleList_scalar_deleting_dtor_TESObjectREFR {
struct MemoryManager;
struct ListNode;

typedef void (*ReleaseNode)(ListNode* node, void* context);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_RemoveAll(ListNode* head, ReleaseNode release, void* context);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ListNode* BSSimpleList_scalar_deleting_dtor_TESObjectREFR(ListNode* head, uint32_t flags)
{
    BSSimpleList_RemoveAll(head, 0, 0);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, head, false);
    }
    return head;
}
}   // namespace ns_BSSimpleList_scalar_deleting_dtor_TESObjectREFR

// @f4 0x1400adb50
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_16 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_16(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_16

// @f4 0x1400adba0
namespace ns_BSTHashMap_scalar_deleting_dtor_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_BSFixedString_NiPoint3(void*, int);

void* BSTHashMap_scalar_deleting_dtor_BSFixedString(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BSFixedString_NiPoint3((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_BSFixedString

// @f4 0x1400adc00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTSetKeyValuePolicy {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, (a set: no value)>: one slot of the hash table.
struct UintSetEntry {
    uint32_t key;
    UintSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintSetEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSTSetKeyValuePolicy(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintSetEntry* UintSetEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSTSetKeyValuePolicy(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTSetKeyValuePolicy

// @f4 0x1400adc50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_BSTSetKeyValuePolicy {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESObjectREFR*, (a set: no value)>: one slot of the hash table.
struct TESObjectREFRSetEntry {
    void* key;
    TESObjectREFRSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESObjectREFRSetEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_BSTSetKeyValuePolicy(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESObjectREFRSetEntry* TESObjectREFRSetEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_BSTSetKeyValuePolicy(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1400adca0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSCurrent {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSCurrent::Action*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSCurrent(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSCurrent_ActionEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSCurrent(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSCurrent

// @f4 0x1400adcf0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ExtraAnimSounds {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSTScatterTableEntry_dtor_ExtraAnimSounds(void* object);

void* BSTScatterTableEntry_scalar_deleting_dtor_ExtraAnimSounds(void* object, unsigned int flags)
{
    BSTScatterTableEntry_dtor_ExtraAnimSounds(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ExtraAnimSounds

// @f4 0x1400add50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_NiPoint3 {
// The game's heap and the state of its one-time construction.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// An object that clears its handle before its base part is destroyed.
struct HandleOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;

    HandleOwner* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_NiPoint3(uint32_t flags);
};

void BSFixedString_dtor(HandleOwner* object);

// Destroys the object and, when bit 0 of the flags is set, returns its memory to the heap.
HandleOwner* HandleOwner::BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_NiPoint3(uint32_t flags)
{
    unk18 = 0;
    BSFixedString_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_NiPoint3

// @f4 0x1400addb0
namespace ns_BSTSmartPointer_scalar_deleting_dtor_RefrInteraction {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_RefrInteraction(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_RefrInteraction

// @f4 0x1400ade20
namespace ns_BSTTuple_BSFixedString_BSFixedString_scalar_deleting_dtor {
struct StringPair {
    FixedString first;
    FixedString second;
};

extern "C" {
    extern int32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    void BSFixedString_dtor(FixedString*);
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

StringPair* BSTTuple_BSFixedString_BSFixedString_scalar_deleting_dtor(StringPair* pair, unsigned flags)
{
    BSFixedString_dtor(&pair->second);
    BSFixedString_dtor(&pair->first);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pair, false);
    }
    return pair;
}
}   // namespace ns_BSTTuple_BSFixedString_BSFixedString_scalar_deleting_dtor

// @f4 0x1400ade90
namespace ns_BSCurrent_ActionArray_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCurrent_ActionArray_dtor(void* object);

void* BSCurrent_ActionArray_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSCurrent_ActionArray_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSCurrent_ActionArray_scalar_deleting_dtor

// @f4 0x1400adef0
namespace ns_BGSDecalGroup_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSDecalGroup_dtor(void* object);

void* BGSDecalGroup_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BGSDecalGroup_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSDecalGroup_scalar_deleting_dtor

// @f4 0x1400adf50
namespace ns_BGSObjectInstance_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* memory, bool aligned);

struct TBO_InstanceData {
    virtual void Destroy(uint32_t flags);
    volatile long referenceCount;
};

class TESForm;
struct BGSObjectInstance {
    const TESForm* pObject;
    TBO_InstanceData* spInstanceData;

    BGSObjectInstance* BGSObjectInstance_scalar_deleting_dtor(uint32_t flags);
};

BGSObjectInstance* BGSObjectInstance::BGSObjectInstance_scalar_deleting_dtor(uint32_t flags)
{
    TBO_InstanceData* retained = spInstanceData;
    if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
        retained->Destroy(1);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSObjectInstance_scalar_deleting_dtor

// @f4 0x1400adfc0
namespace ns_BipedAnim_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BipedAnim_dtor(void* object);

void* BipedAnim_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BipedAnim_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BipedAnim_scalar_deleting_dtor

// @f4 0x1400ae020
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_ExtraAttachedArrows3D_DataItem_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** ExtraAttachedArrows3D_DataItem_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1400ae090
namespace ns_DoorTeleportData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void DoorTeleportData_dtor(void* object);

void* DoorTeleportData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    DoorTeleportData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_DoorTeleportData_scalar_deleting_dtor

// @f4 0x1400ae0f0
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSPointerHandle {
struct MemoryPool;

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* BSTScrapSet_Entry_scalar_deleting_dtor_BSPointerHandle(void* object, int flags)
{
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSPointerHandle

// @f4 0x1400ae140
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraActivateText_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraActivateText_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraActivateText_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae190
namespace ns_ExtraActorCause_scalar_deleting_dtor {
struct ExtraActorCause;

struct ExtraActorCause
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    ActorCause* spActorCause; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSExtraData_vftable[];
extern unsigned char ExtraActorCause_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ActorCause_DecRefCount(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraActorCause_scalar_deleting_dtor(ExtraActorCause* apArg1, int apArg2)
{
    apArg1->m0 = ExtraActorCause_vftable;
    if (apArg1->spActorCause != 0)
    {
        void* value = apArg1->spActorCause;
        apArg1->spActorCause = 0;
        ActorCause_DecRefCount(value);
    }
    if (apArg1->spActorCause != 0)
    {
        ActorCause_DecRefCount(apArg1->spActorCause);
    }
    apArg1->m0 = BSExtraData_vftable;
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
}   // namespace ns_ExtraActorCause_scalar_deleting_dtor

// @f4 0x1400ae220
namespace ns_ExtraActorValueStorage_scalar_deleting_dtor {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, int zero);
extern "C" void ActorValueStorage_dtor(void* p);
extern "C" void* BSExtraData_vftable;
void* ExtraActorValueStorage_scalar_deleting_dtor(void* self, uint32_t flag)
{
    ActorValueStorage_dtor((char*)self + 0x18);
    *(void**)self = &BSExtraData_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraActorValueStorage_scalar_deleting_dtor

// @f4 0x1400ae290
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraAlphaCutoff_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraAlphaCutoff_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraAlphaCutoff_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae2e0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraAmmo_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraAmmo_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraAmmo_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae330
namespace ns_ExtraAnimSounds_scalar_deleting_dtor {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_ExtraAnimSounds();
void BSTScatterTableBase_KillTable_ExtraAnimSounds(void* member, void (*callback)(), bool destroy);
void MemoryManager_UpdateInitState(void* allocator, uint32_t* state);
void MemoryManager_Deallocate(void* allocator, void* object, uint32_t flags);

extern const uintptr_t BSExtraData_vftable[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

// src: reasoned name from the BSExtraData vtable and conditional deallocation.
void* DestroyExtraData(uint8_t* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_ExtraAnimSounds(object + 0x20, BSTScatterTableKernel_NoOpFunctor_ExtraAnimSounds, true);
    *reinterpret_cast<const uintptr_t**>(object) = BSExtraData_vftable;

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ExtraAnimSounds_scalar_deleting_dtor

// @f4 0x1400ae3a0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraAttachRef_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraAttachRef_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraAttachRef_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae3f0
namespace ns_ExtraAttachRefChildren_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSSimpleList_dtor(void* a);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
BSExtraData* ExtraAttachRefChildren_scalar_deleting_dtor(BSExtraData* self, uint32_t flags)
{
    BSSimpleList_dtor((char*)self + 0x60);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraAttachRefChildren_scalar_deleting_dtor

// @f4 0x1400ae460
namespace ns_ExtraAttachedArrows3D_scalar_deleting_dtor {
class ExtraAttachedArrows3D {
public:
    void* ExtraAttachedArrows3D_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAttachedArrows3D_dtor(void* object);

void* ExtraAttachedArrows3D::ExtraAttachedArrows3D_scalar_deleting_dtor(unsigned int flags)
{
    ExtraAttachedArrows3D_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraAttachedArrows3D_scalar_deleting_dtor

// @f4 0x1400ae4c0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraBadPosition_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraBadPosition_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraBadPosition_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae510
namespace ns_ExtraBoneScaleMap_scalar_deleting_dtor {
class ExtraBoneScaleMap {
public:
    void* ExtraBoneScaleMap_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraBoneScaleMap_dtor(void* object);

void* ExtraBoneScaleMap::ExtraBoneScaleMap_scalar_deleting_dtor(unsigned int flags)
{
    ExtraBoneScaleMap_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraBoneScaleMap_scalar_deleting_dtor

// @f4 0x1400ae570
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCachedScale_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCachedScale_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCachedScale_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae5c0
namespace ns_ExtraCellWaterEnvMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void TESTexture_dtor(void* a);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
BSExtraData* ExtraCellWaterEnvMap_scalar_deleting_dtor(BSExtraData* self, uint32_t flags)
{
    TESTexture_dtor((char*)self + 0x18);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraCellWaterEnvMap_scalar_deleting_dtor

// @f4 0x1400ae630
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCharge_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCharge_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCharge_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae680
namespace ns_ExtraCollisionData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
class ExtraCollisionData { public: virtual void f() {} char pad[8]; };
char* ExtraCollisionData_scalar_deleting_dtor(char* self, uint32_t flags)
{
    void* p = *(void**)(self + 0x18);
    ((ExtraCollisionData*)self)->ExtraCollisionData::ExtraCollisionData();
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraCollisionData_scalar_deleting_dtor

// @f4 0x1400ae730
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCombatStyle_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCombatStyle_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCombatStyle_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae780
namespace ns_ExtraCombinedRefs_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_dtor_TESObjectREFR_BSTSetKeyValuePolicy(void* a);
void BSTArrayBase_dtor(void* a);
void BSTArrayHeapAllocator_dtor(void* a);
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void* a);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
char* ExtraCombinedRefs_scalar_deleting_dtor(char* self, uint32_t flags)
{
    BSTScatterTableBase_dtor_TESObjectREFR_BSTSetKeyValuePolicy(self + 0x68);
    BSTArrayHeapAllocator* a = (BSTArrayHeapAllocator*)(self + 0x48);
    if (a->data) {
        a->Deallocate();
        *(uint32_t*)(self + 0x58) = 0;
    }
    BSTArrayBase_dtor(self + 0x58);
    BSTArrayHeapAllocator_dtor(self + 0x48);
    BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(self + 0x20);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraCombinedRefs_scalar_deleting_dtor

// @f4 0x1400ae820
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCount_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCount_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCount_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae870
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCreatureAwakeSound_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCreatureAwakeSound_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCreatureAwakeSound_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400ae8c0
namespace ns_ExtraCulledBone_scalar_deleting_dtor {
class ExtraCulledBone {
public:
    void* ExtraCulledBone_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraCulledBone_dtor(void* object);

void* ExtraCulledBone::ExtraCulledBone_scalar_deleting_dtor(unsigned int flags)
{
    ExtraCulledBone_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraCulledBone_scalar_deleting_dtor

// @f4 0x1400ae920
namespace ns_Workshop_ExtraData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void Workshop_ExtraData_dtor(void* object);

void* Workshop_ExtraData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    Workshop_ExtraData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_Workshop_ExtraData_scalar_deleting_dtor

// @f4 0x1400ae980
namespace ns_ExtraEditorID_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(void* a);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
BSExtraData* ExtraEditorID_scalar_deleting_dtor(BSExtraData* self, uint32_t flags)
{
    BSFixedString_dtor((char*)self + 0x18);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraEditorID_scalar_deleting_dtor

// @f4 0x1400ae9f0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraEnchantment_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEnchantment_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraEnchantment_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aea40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraEssentialProtected_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEssentialProtected_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraEssentialProtected_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aea90
namespace ns_ExtraFXPickNodes_scalar_deleting_dtor {
class ExtraFXPickNodes {
public:
    void* ExtraFXPickNodes_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraFXPickNodes_dtor(void* object);

void* ExtraFXPickNodes::ExtraFXPickNodes_scalar_deleting_dtor(unsigned int flags)
{
    ExtraFXPickNodes_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraFXPickNodes_scalar_deleting_dtor

// @f4 0x1400aeaf0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraFavorCost_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraFavorCost_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraFavorCost_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aeb40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraFavorite_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraFavorite_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraFavorite_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aeb90
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraFlags_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraFlags_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraFlags_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aebe0
namespace ns_ExtraFollower_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
};

struct Arr {
    void* data;
    uint64_t pad;
    uint32_t size;
};

struct ExtraFollower : BSExtraData {
    char pad[0x10];
    Arr ActorFollowerArray;
};

void* ExtraFollower_scalar_deleting_dtor(ExtraFollower* self, uint32_t flags)
{
    if (self->ActorFollowerArray.data) {
        BSTArrayHeapAllocator_Deallocate(&self->ActorFollowerArray);
        self->ActorFollowerArray.size = 0;
    }
    BSTArrayBase_dtor(&self->ActorFollowerArray.size);
    BSTArrayHeapAllocator_dtor(&self->ActorFollowerArray);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraFollower_scalar_deleting_dtor

// @f4 0x1400aec70
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraForcedLandingMarker_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraForcedLandingMarker_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraForcedLandingMarker_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aecc0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraForcedTarget_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraForcedTarget_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraForcedTarget_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aed10
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraFromAlias_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraFromAlias_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraFromAlias_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aed60
namespace ns_ExtraGIDBuffer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

class ExtraGIDBuffer { public: virtual ~ExtraGIDBuffer() {} };

struct S {
    char pad[0x18];
    void* sub;
};

void* ExtraGIDBuffer_scalar_deleting_dtor(S* self, uint32_t flags)
{
    void* sub = self->sub;
    ((ExtraGIDBuffer*)self)->ExtraGIDBuffer::ExtraGIDBuffer();
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sub, 0);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraGIDBuffer_scalar_deleting_dtor

// @f4 0x1400aee10
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraGlobal_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraGlobal_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraGlobal_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aee60
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraHasNoRumors_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraHasNoRumors_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraHasNoRumors_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aeeb0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraHeadTrackingWeight_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraHeadTrackingWeight_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraHeadTrackingWeight_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aef00
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraHeadingTarget_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraHeadingTarget_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraHeadingTarget_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400aef50
namespace ns_ExtraHealth_scalar_deleting_dtor {
extern const unsigned char BSExtraData_vftable[];  // BSExtraData vftable
extern unsigned char MemoryManager_Instance_cbuffer[];        // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;           // MemoryManager initFence

extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// ExtraHealth::`scalar deleting destructor'  // src: PDB 1.10.155
void *ExtraHealth_scalar_deleting_dtor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = BSExtraData_vftable;

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_ExtraHealth_scalar_deleting_dtor

// @f4 0x1400aefa0
namespace ns_ExtraHorse_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraHorse_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExtraData_vftable;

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
}   // namespace ns_ExtraHorse_scalar_deleting_dtor

// @f4 0x1400aeff0
namespace ns_ExtraIgnoredAttractKeywords_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
};

struct Arr {
    void* data;
    uint64_t pad;
    uint32_t size;
};

struct ExtraIgnoredAttractKeywords : BSExtraData {
    char pad[0x10];
    Arr IgnoredKeywordsA;
};

void* ExtraIgnoredAttractKeywords_scalar_deleting_dtor(ExtraIgnoredAttractKeywords* self, uint32_t flags)
{
    if (self->IgnoredKeywordsA.data) {
        BSTArrayHeapAllocator_Deallocate(&self->IgnoredKeywordsA);
        self->IgnoredKeywordsA.size = 0;
    }
    BSTArrayBase_dtor(&self->IgnoredKeywordsA.size);
    BSTArrayHeapAllocator_dtor(&self->IgnoredKeywordsA);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraIgnoredAttractKeywords_scalar_deleting_dtor

// @f4 0x1400af080
namespace ns_ExtraInteriorLODWorldspace_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Base of the extra-data records kept in a reference's extra-data list.
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint32_t flags;
    uint8_t type;
};

// Deleting destructor of an extra-data record with nothing of its own to release.
BSExtraData* ExtraInteriorLODWorldspace_scalar_deleting_dtor(BSExtraData* extra, unsigned int flags)
{
    extra->BSExtraData::~BSExtraData();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, false);
    }
    return extra;
}
}   // namespace ns_ExtraInteriorLODWorldspace_scalar_deleting_dtor

// @f4 0x1400af0d0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraInvestedGold_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraInvestedGold_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraInvestedGold_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400af120
namespace ns_ExtraKeywords_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
};

struct Arr {
    void* data;
    uint64_t pad;
    uint32_t size;
};

struct ExtraKeywords : BSExtraData {
    char pad[0x10];
    Arr Overrides;
};

void* ExtraKeywords_scalar_deleting_dtor(ExtraKeywords* self, uint32_t flags)
{
    if (self->Overrides.data) {
        BSTArrayHeapAllocator_Deallocate(&self->Overrides);
        self->Overrides.size = 0;
    }
    BSTArrayBase_dtor(&self->Overrides.size);
    BSTArrayHeapAllocator_dtor(&self->Overrides);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraKeywords_scalar_deleting_dtor

// @f4 0x1400af1b0
namespace ns_ExtraLargeRefOwnerCells_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class BSExtraData;
struct ExtraLargeRefOwnerCells {
    void* vtable;
    BSExtraData* pNext;
    void* field_10;
    BSTArrayHeapAllocator cells;
    BSTArrayBase cellCount;
};

void* ExtraLargeRefOwnerCells_scalar_deleting_dtor(ExtraLargeRefOwnerCells* extra, uint32_t flags)
{
    if (extra->cells.data) {
        extra->cells.Deallocate();
        extra->cellCount.size = 0;
    }
    BSTArrayBase_dtor(&extra->cellCount);
    BSTArrayHeapAllocator_dtor(&extra->cells);
    extra->vtable = &BSExtraData_vftable;

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, 0);
    }
    return extra;
}
}   // namespace ns_ExtraLargeRefOwnerCells_scalar_deleting_dtor

// @f4 0x1400af240
namespace ns_ExtraLeveledItem_scalar_deleting_dtor {
struct BSExtraData
{
    const void* dispatch;
};


extern const char BSExtraData_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSExtraData* ExtraLeveledItem_scalar_deleting_dtor(BSExtraData* record, uint32_t flags)
{
    record->dispatch = &BSExtraData_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, false);
    }
    return record;
}
}   // namespace ns_ExtraLeveledItem_scalar_deleting_dtor

// @f4 0x1400af290
namespace ns_ExtraLightData_scalar_deleting_dtor {
struct MemoryManager;
struct ExtraLightData
{
    const void* vtable;
};

extern const void* BSExtraData_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ExtraLightData* ExtraLightData_scalar_deleting_dtor(ExtraLightData* extra, unsigned int deleteFlags)
{
    extra->vtable = BSExtraData_vftable;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, false);
    }
    return extra;
}
}   // namespace ns_ExtraLightData_scalar_deleting_dtor

// @f4 0x1400af2e0
namespace ns_ExtraLitWaterRefs_scalar_deleting_dtor {
class ExtraLitWaterRefs {
public:
    void* ExtraLitWaterRefs_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraLitWaterRefs_dtor(void* object);

void* ExtraLitWaterRefs::ExtraLitWaterRefs_scalar_deleting_dtor(unsigned int flags)
{
    ExtraLitWaterRefs_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraLitWaterRefs_scalar_deleting_dtor

// @f4 0x1400af340
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraLocation_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraLocation_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraLocation_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400af390
namespace ns_ExtraLock_scalar_deleting_dtor {
class ExtraLock {
public:
    void* ExtraLock_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraLock_dtor(void* object);

void* ExtraLock::ExtraLock_scalar_deleting_dtor(unsigned int flags)
{
    ExtraLock_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraLock_scalar_deleting_dtor

// @f4 0x1400af3f0
namespace ns_ExtraMaterialSwap_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraMaterialSwap_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExtraData_vftable;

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
}   // namespace ns_ExtraMaterialSwap_scalar_deleting_dtor

// @f4 0x1400af440
namespace ns_ExtraMissingRefIDs_scalar_deleting_dtor {
extern "C" {
extern const void* const BSExtraData_vftable[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* alloc);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
}

struct Arr {
    uint32_t cap;
    uint32_t pad04;
    void* data;
    uint32_t size;

    __forceinline ~Arr() {
        void* p = (cap & 0x80000000u) ? &data : data;
        if (p) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

struct Extra {
    const void* vftable;
    uint8_t pad08[0x10];
    Arr arr;

    // Destroys ExtraData array and optionally frees this object.
    // src: PC_PDB_2019 0x1400af440
    void* ScalarDtor(uint32_t flags);
};

void* Extra::ScalarDtor(uint32_t flags) {
    arr.~Arr();
    vftable = BSExtraData_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraMissingRefIDs_scalar_deleting_dtor

// @f4 0x1400af4e0
namespace ns_ExtraModRank_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraModRank_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExtraData_vftable;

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
}   // namespace ns_ExtraModRank_scalar_deleting_dtor

// @f4 0x1400af530
namespace ns_ExtraModelSwap_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraModelSwap_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExtraData_vftable;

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
}   // namespace ns_ExtraModelSwap_scalar_deleting_dtor

// @f4 0x1400af580
namespace ns_ExtraNavMeshPortal_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

// src: RTTI class key ??_R0?AVBSExtraData@@@8 and the vtable ??_7BSExtraData@@6B@
struct BSExtraData
{
    BSExtraData(unsigned char mode);

    virtual void unk00();
};

// A fresh extra-data object; mode bit 0 asks the pool to keep track of it as well.
BSExtraData::BSExtraData(unsigned char mode)
{
    if (mode & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_ExtraNavMeshPortal_scalar_deleting_dtor

// @f4 0x1400af5d0
namespace ns_ExtraObjectBreakable_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* BSExtraData_vftable[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BreakableArray;
void BSTArrayHeapAllocator_Deallocate(BreakableArray* array) throw();
void BSTArrayBase_dtor(uint32_t* count) throw();
void BSTArrayHeapAllocator_dtor(BreakableArray* array) throw();

struct BreakableArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    __forceinline ~BreakableArray() throw()
    {
        if (entries)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ExtraObjectBreakable
{
    const void* vtable;
    ExtraObjectBreakable* next;
    uint8_t type;
    uint32_t recordFlags;
    BreakableArray breakableObjects;

    ExtraObjectBreakable* ExtraObjectBreakable_scalar_deleting_dtor(uint32_t flags);
};

ExtraObjectBreakable* ExtraObjectBreakable::ExtraObjectBreakable_scalar_deleting_dtor(uint32_t flags)
{
    breakableObjects.BreakableArray::~BreakableArray();
    vtable = BSExtraData_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraObjectBreakable_scalar_deleting_dtor

// @f4 0x1400af660
namespace ns_ExtraObjectHealth_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraObjectHealth_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExtraData_vftable;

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
}   // namespace ns_ExtraObjectHealth_scalar_deleting_dtor

// @f4 0x1400af6b0
namespace ns_ExtraObjectSavedDynamicIdles_scalar_deleting_dtor {
class ExtraObjectSavedDynamicIdles {
public:
    void* ExtraObjectSavedDynamicIdles_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraObjectSavedDynamicIdles_dtor(void* object);

void* ExtraObjectSavedDynamicIdles::ExtraObjectSavedDynamicIdles_scalar_deleting_dtor(unsigned int flags)
{
    ExtraObjectSavedDynamicIdles_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraObjectSavedDynamicIdles_scalar_deleting_dtor

// @f4 0x1400af710
namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_scalar_deleting_dtor {
class ExtraObjectSavedUnrecoverableSubgraphs {
public:
    void* ExtraObjectSavedUnrecoverableSubgraphs_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraObjectSavedUnrecoverableSubgraphs_dtor(void* object);

void* ExtraObjectSavedUnrecoverableSubgraphs::ExtraObjectSavedUnrecoverableSubgraphs_scalar_deleting_dtor(unsigned int flags)
{
    ExtraObjectSavedUnrecoverableSubgraphs_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraObjectSavedUnrecoverableSubgraphs_scalar_deleting_dtor

// @f4 0x1400af770
namespace ns_ExtraOcclusionPlaneRefData_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char ExtraOcclusionPlaneRefData_vftable[];
    extern char BSExtraData_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void ExtraOcclusionPlaneRefData_Clear(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct LocalExtraOcclusionPlaneRefData {
    void* vptr;

    LocalExtraOcclusionPlaneRefData(int flag);
};

LocalExtraOcclusionPlaneRefData::LocalExtraOcclusionPlaneRefData(int flag)
{
    vptr = ExtraOcclusionPlaneRefData_vftable;
    ExtraOcclusionPlaneRefData_Clear(this);
    vptr = BSExtraData_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_ExtraOcclusionPlaneRefData_scalar_deleting_dtor

// @f4 0x1400af7e0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraOpenCloseActivateRef_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraOpenCloseActivateRef_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraOpenCloseActivateRef_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400af830
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraOriginalReference_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraOriginalReference_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraOriginalReference_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400af880
namespace ns_ExtraOutfitItem_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraOutfitItem_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExtraData_vftable;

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
}   // namespace ns_ExtraOutfitItem_scalar_deleting_dtor

// @f4 0x1400af8d0
namespace ns_ExtraOwnership_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}
    BSExtraData* ExtraOwnership_scalar_deleting_dtor(uint32_t flags);
};

BSExtraData* BSExtraData::ExtraOwnership_scalar_deleting_dtor(uint32_t flags)
{
    this->BSExtraData::~BSExtraData();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraOwnership_scalar_deleting_dtor

// @f4 0x1400af920
namespace ns_ExtraPackageData_scalar_deleting_dtor {
class ExtraPackageData {
public:
    void* ExtraPackageData_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraPackageData_dtor(void* object);

void* ExtraPackageData::ExtraPackageData_scalar_deleting_dtor(unsigned int flags)
{
    ExtraPackageData_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraPackageData_scalar_deleting_dtor

// @f4 0x1400af980
namespace ns_ExtraPatrolRefData_scalar_deleting_dtor {
class ExtraPatrolRefData {
public:
    void* ExtraPatrolRefData_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraPatrolRefData_dtor(void* object);

void* ExtraPatrolRefData::ExtraPatrolRefData_scalar_deleting_dtor(unsigned int flags)
{
    ExtraPatrolRefData_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraPatrolRefData_scalar_deleting_dtor

// @f4 0x1400af9e0
namespace ns_ExtraPoison_scalar_deleting_dtor {
class ExtraPoison;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void ExtraPoison_dtor(ExtraPoison* extra);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ExtraPoison* ExtraPoison_scalar_deleting_dtor(ExtraPoison* extra, uint32_t deleteFlags)
{
    ExtraPoison_dtor(extra);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, false);
    }
    return extra;
}
}   // namespace ns_ExtraPoison_scalar_deleting_dtor

// @f4 0x1400afa40
namespace ns_ExtraPortalRefData_scalar_deleting_dtor {
extern const void* ExtraPortalRefData_vftable[];
extern const void* BSExtraData_vftable[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void ExtraPortalRefData_Clear(void* object);
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// src: RTTI ExtraPortalRefData and BSExtraData; reasoned deleting-destructor name.
void* DestroyExtraPortalRefData(void* object, unsigned int flags)
{
    *static_cast<const void**>(object) = ExtraPortalRefData_vftable;
    ExtraPortalRefData_Clear(object);
    *static_cast<const void**>(object) = BSExtraData_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraPortalRefData_scalar_deleting_dtor

// @f4 0x1400afab0
namespace ns_ExtraPowerLinks_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

class BSExtraData {
public:
    virtual void anchor() {}
    BSExtraData(uint8_t b) {
        if (b & 1) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
        }
    }
};

struct ExtraPowerLinks : BSExtraData {
    char pad[0x10];
    BSTArrayHeapAllocator alloc;
    uint32_t PowerLinksA_iSize;
};

ExtraPowerLinks* ExtraPowerLinks_scalar_deleting_dtor(ExtraPowerLinks* self, uint32_t b)
{
    if (self->alloc.data) {
        self->alloc.Deallocate();
        self->PowerLinksA_iSize = 0;
    }
    BSTArrayBase_dtor(&self->PowerLinksA_iSize);
    BSTArrayHeapAllocator_dtor(&self->alloc);
    self->BSExtraData::BSExtraData((uint8_t)b);
    return self;
}
}   // namespace ns_ExtraPowerLinks_scalar_deleting_dtor

// @f4 0x1400afb40
namespace ns_ExtraPreVisRefs_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void*);

class BSExtraData {
public:
    virtual void anchor() {}
    BSExtraData(uint32_t b) {
        if (b & 1) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
        }
    }
};

BSExtraData* ExtraPreVisRefs_scalar_deleting_dtor(BSExtraData* self, uint32_t b)
{
    BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy((char*)self + 0x20);
    self->BSExtraData::BSExtraData(b);
    return self;
}
}   // namespace ns_ExtraPreVisRefs_scalar_deleting_dtor

// @f4 0x1400afbb0
namespace ns_ExtraPrimitive_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

class BGSPrimitive;
class ExtraPrimitive {
public:
    virtual ~ExtraPrimitive() {}
    char pad[0x10];
    BGSPrimitive* p18;
    ExtraPrimitive(uint32_t b) {
        if (p18)
            delete (ExtraPrimitive*)p18;
    }
};

class BSExtraData {
public:
    virtual void anchor() {}
    BSExtraData(uint32_t b) {
        if (b & 1) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
        }
    }
};

BSExtraData* ExtraPrimitive_scalar_deleting_dtor(BSExtraData* self, uint32_t b)
{
    ((ExtraPrimitive*)self)->ExtraPrimitive::ExtraPrimitive(b);
    self->BSExtraData::BSExtraData(b);
    return self;
}
}   // namespace ns_ExtraPrimitive_scalar_deleting_dtor

// @f4 0x1400afc30
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraProjectedDecalData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraProjectedDecalData_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraProjectedDecalData_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afc80
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraRadioData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRadioData_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraRadioData_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afcd0
namespace ns_ExtraRadioReceiver_scalar_deleting_dtor {
struct MemoryManager;

struct ExtraRadioReceiver
{
    const void* const* vtable;
};

extern const void* const BSExtraData_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeExtraData(ExtraRadioReceiver* extra)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, false);
}

ExtraRadioReceiver* ExtraRadioReceiver_scalar_deleting_dtor(ExtraRadioReceiver* extra, uint32_t deletionFlags)
{
    extra->vtable = BSExtraData_vftable;
    if (deletionFlags & 1)
        FreeExtraData(extra);
    return extra;
}
}   // namespace ns_ExtraRadioReceiver_scalar_deleting_dtor

// @f4 0x1400afd20
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraRadioRepeater_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRadioRepeater_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraRadioRepeater_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afd70
namespace ns_ExtraRadius_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSExtraData
{
    virtual ~BSExtraData() {}
    virtual uint32_t GetType() const;

    BSExtraData* next;
};

struct ExtraRadius : BSExtraData
{
    float radius;

    ExtraRadius* ExtraRadius_scalar_deleting_dtor(uint32_t flags);
};

ExtraRadius* ExtraRadius::ExtraRadius_scalar_deleting_dtor(uint32_t flags)
{
    this->BSExtraData::~BSExtraData();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraRadius_scalar_deleting_dtor

// @f4 0x1400afdc0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraRangedDistOverride_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRangedDistOverride_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraRangedDistOverride_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afe10
namespace ns_ExtraRank_scalar_deleting_dtor {
extern const unsigned char BSExtraData_vftable[];  // BSExtraData vftable
extern unsigned char MemoryManager_Instance_cbuffer[];        // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;           // MemoryManager initFence

extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// ExtraRank::`scalar deleting destructor'  // src: PDB 1.10.155
void *ExtraRank_scalar_deleting_dtor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = BSExtraData_vftable;

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_ExtraRank_scalar_deleting_dtor

// @f4 0x1400afe60
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraReferenceHandles_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraReferenceHandles_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraReferenceHandles_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400afeb0
namespace ns_ExtraReflectedRefs_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, void*);
extern void BSTArrayBase_dtor(void*);
extern void BSTArrayHeapAllocator_dtor(void*);
extern char BSExtraData_vftable;          // BSExtraData vtable (address-form binding)

// Stand-in (Q5 flagged until include/ has the class).
class ExtraReflectedRefs {
public:
    void* vtbl;                 // +0x00
    char pad1[0x10];            // Q4 debt (0x08-0x17)
    BSTArrayHeapAllocator f18;  // +0x18 (data, capacity)
    uint32_t RefList_iSize;               // +0x28 size

    ExtraReflectedRefs* ExtraReflectedRefs_scalar_deleting_dtor(int flags);
};

ExtraReflectedRefs* ExtraReflectedRefs::ExtraReflectedRefs_scalar_deleting_dtor(int flags)
{
    if (f18.data) {
        f18.Deallocate();
        RefList_iSize = 0;
    }
    BSTArrayBase_dtor(&RefList_iSize);
    BSTArrayHeapAllocator_dtor(&f18);
    vtbl = &BSExtraData_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_ExtraReflectedRefs_scalar_deleting_dtor

// @f4 0x1400aff40
namespace ns_ExtraReflectorRefs_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

class BSExtraData {
public:
    virtual void anchor() {}
    BSExtraData(uint8_t b) {
        if (b & 1) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
        }
    }
};

struct ExtraReflectorRefs : BSExtraData {
    char pad[0x10];
    BSTArrayHeapAllocator alloc;
    uint32_t RefList_iSize;
};

ExtraReflectorRefs* ExtraReflectorRefs_scalar_deleting_dtor(ExtraReflectorRefs* self, uint32_t b)
{
    if (self->alloc.data) {
        self->alloc.Deallocate();
        self->RefList_iSize = 0;
    }
    BSTArrayBase_dtor(&self->RefList_iSize);
    BSTArrayHeapAllocator_dtor(&self->alloc);
    self->BSExtraData::BSExtraData((uint8_t)b);
    return self;
}
}   // namespace ns_ExtraReflectorRefs_scalar_deleting_dtor

// @f4 0x1400affd0
namespace ns_ExtraScale_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState( void* mgr, uint32_t* initFlag );
void MemoryManager_Deallocate( void* mgr, void* ptr, bool aligned );

class BSExtraData // src: RTTI
{
public:
    virtual ~BSExtraData() {}

    static void FreeData( void* ptr )
    {
        if ( MemoryManager_Instance_uiinitFence != 2 )
        {
            MemoryManager_UpdateInitState( &MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence );
        }
        MemoryManager_Deallocate( &MemoryManager_Instance_cbuffer, ptr, false );
    }
};

class ExtraScale : public BSExtraData // src: RTTI
{
public:
    virtual ~ExtraScale() {}
};

ExtraScale* ExtraScale_scalar_deleting_dtor( ExtraScale* self, uint32_t flags )
{
    self->ExtraScale::~ExtraScale();
    if ( ( flags & 1 ) != 0 )
    {
        BSExtraData::FreeData( self );
    }
    return self;
}
}   // namespace ns_ExtraScale_scalar_deleting_dtor

// @f4 0x1400b0020
namespace ns_ExtraSceneData_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* mgr, uint32_t* initFlag);
void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

class BSExtraData {  // src: RTTI
public:
    virtual ~BSExtraData() {}

    static void FreeData(void* ptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    }
};

class ExtraSceneData : public BSExtraData {  // src: RTTI
public:
    virtual ~ExtraSceneData() {}
};

ExtraSceneData* ExtraSceneData_scalar_deleting_dtor(ExtraSceneData* self, uint32_t flags) {  // src: RTTI
    self->ExtraSceneData::~ExtraSceneData();
    if (flags & 1) {
        BSExtraData::FreeData(self);
    }
    return self;
}
}   // namespace ns_ExtraSceneData_scalar_deleting_dtor

// @f4 0x1400b0070
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraSoundOutputOverride_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraSoundOutputOverride_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraSoundOutputOverride_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b00c0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraStartingPosition_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraStartingPosition_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraStartingPosition_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b0110
namespace ns_ExtraTeleport_scalar_deleting_dtor {
class ExtraTeleport {
public:
    void* ExtraTeleport_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraTeleport_dtor(void* object);

void* ExtraTeleport::ExtraTeleport_scalar_deleting_dtor(unsigned int flags)
{
    ExtraTeleport_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraTeleport_scalar_deleting_dtor

// @f4 0x1400b0170
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraTeleportName_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraTeleportName_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraTeleportName_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b01c0
namespace ns_ExtraTextDisplayData_scalar_deleting_dtor {
extern "C" {
    void BSFixedStringCS_dtor(void* p);
    extern void* BSExtraData_vftable;
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}
struct ExtraTextDisplayData { void* vtbl; };
ExtraTextDisplayData* ExtraTextDisplayData_scalar_deleting_dtor(ExtraTextDisplayData* self, uint32_t b)
{
    BSFixedStringCS_dtor((char*)self + 0x18);
    self->vtbl = &BSExtraData_vftable;
    if (b & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraTextDisplayData_scalar_deleting_dtor

// @f4 0x1400b0230
namespace ns_ExtraTimeLeft_scalar_deleting_dtor {
struct BSExtraData
{
    virtual ~BSExtraData() {}
};

struct ExtraTimeLeft : BSExtraData
{
    ExtraTimeLeft* ExtraTimeLeft_scalar_deleting_dtor(uint32_t deletionFlags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ExtraTimeLeft* ExtraTimeLeft::ExtraTimeLeft_scalar_deleting_dtor(uint32_t deletionFlags)
{
    BSExtraData::~BSExtraData();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraTimeLeft_scalar_deleting_dtor

// @f4 0x1400b0280
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraTransitionCellCount_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraTransitionCellCount_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraTransitionCellCount_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b02d0
namespace ns_ExtraTresPassPackage_scalar_deleting_dtor {
class ExtraTresPassPackage {
public:
    void* ExtraTresPassPackage_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraTresPassPackage_dtor(void* object);

void* ExtraTresPassPackage::ExtraTresPassPackage_scalar_deleting_dtor(unsigned int flags)
{
    ExtraTresPassPackage_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraTresPassPackage_scalar_deleting_dtor

// @f4 0x1400b0330
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraUniqueID_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraUniqueID_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraUniqueID_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b0380
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraVoiceType_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraVoiceType_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraVoiceType_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400b03d0
namespace ns_ExtraWaterCurrentZoneData_scalar_deleting_dtor {
extern "C" {
    void BSTScatterTableBase_dtor_BSCurrent(void* p);
    extern void* BSExtraData_vftable;
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}
struct ExtraWaterCurrentZoneData { void* vtbl; };
ExtraWaterCurrentZoneData* ExtraWaterCurrentZoneData_scalar_deleting_dtor(ExtraWaterCurrentZoneData* self, uint32_t b)
{
    BSTScatterTableBase_dtor_BSCurrent((char*)self + 0x20);
    self->vtbl = &BSExtraData_vftable;
    if (b & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraWaterCurrentZoneData_scalar_deleting_dtor

// @f4 0x1400b0440
namespace ns_ExtraWaterLightRefs_scalar_deleting_dtor {
class ExtraWaterLightRefs {
public:
    void* ExtraWaterLightRefs_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraWaterLightRefs_dtor(void* object);

void* ExtraWaterLightRefs::ExtraWaterLightRefs_scalar_deleting_dtor(unsigned int flags)
{
    ExtraWaterLightRefs_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraWaterLightRefs_scalar_deleting_dtor

// @f4 0x1400b04a0
namespace ns_TESObjectREFRDef_IAliasFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESObjectREFRDef_IAliasFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESObjectREFRDef_IAliasFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESObjectREFRDef_IAliasFunctor_vftable;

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
}   // namespace ns_TESObjectREFRDef_IAliasFunctor_scalar_deleting_dtor

// @f4 0x1400b04f0
namespace ns_TESObjectREFRDef_ILinkedReferenceFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESObjectREFRDef_ILinkedReferenceFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESObjectREFRDef_ILinkedReferenceFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESObjectREFRDef_ILinkedReferenceFunctor_vftable;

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
}   // namespace ns_TESObjectREFRDef_ILinkedReferenceFunctor_scalar_deleting_dtor

// @f4 0x1400b0540
namespace ns_LinkedRefFinder_scalar_deleting_dtor {
struct AliasFunctorVTable;

struct LinkedRefFinder
{
    const AliasFunctorVTable* vtable;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const AliasFunctorVTable TESObjectREFRDef_IAliasFunctor_vftable;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

LinkedRefFinder* LinkedRefFinder_scalar_deleting_dtor(LinkedRefFinder* functor, uint32_t deletionFlags)
{
    functor->vtable = &TESObjectREFRDef_IAliasFunctor_vftable;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, functor, false);
    }
    return functor;
}
}   // namespace ns_LinkedRefFinder_scalar_deleting_dtor

// @f4 0x1400b0590
namespace ns_MapMarkerData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void MapMarkerData_dtor(void* object);

void* MapMarkerData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    MapMarkerData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MapMarkerData_scalar_deleting_dtor

// @f4 0x1400b05f0
namespace ns_NonActorMagicCaster_scalar_deleting_dtor {
class NonActorMagicCaster {
public:
    void* NonActorMagicCaster_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void NonActorMagicCaster_dtor(void* object);

void* NonActorMagicCaster::NonActorMagicCaster_scalar_deleting_dtor(unsigned int flags)
{
    NonActorMagicCaster_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_NonActorMagicCaster_scalar_deleting_dtor

// @f4 0x1400b0650
namespace ns_RoomRefData_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the member type; its destructor is BSSimpleList_dtor.
class Part_BSSimpleList_dtor
{
public:
    ~Part_BSSimpleList_dtor() throw();

    void* data[2];
};

class Pair
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* RoomRefData_scalar_deleting_dtor(uint32_t flags);

    Part_BSSimpleList_dtor first;    // 0x00
    Part_BSSimpleList_dtor second;   // 0x10
};

// Deleting destructor: destroys both parts and frees the pair when bit 0 of the flags is set.
void* Pair::RoomRefData_scalar_deleting_dtor(uint32_t flags)
{
    this->Pair::~Pair();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_RoomRefData_scalar_deleting_dtor

// @f4 0x1400b06c0
namespace ns_SearchLinkedRefChildrenFunctor_scalar_deleting_dtor {
struct MemoryManager;
struct SearchLinkedRefChildrenFunctor
{
    const void* vtable;

    SearchLinkedRefChildrenFunctor* SearchLinkedRefChildrenFunctor_scalar_deleting_dtor(uint32_t deletionFlags);
};

extern const char TESObjectREFRDef_ILinkedReferenceFunctor_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

SearchLinkedRefChildrenFunctor* SearchLinkedRefChildrenFunctor::SearchLinkedRefChildrenFunctor_scalar_deleting_dtor(
    uint32_t deletionFlags)
{
    vtable = &TESObjectREFRDef_ILinkedReferenceFunctor_vftable;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_SearchLinkedRefChildrenFunctor_scalar_deleting_dtor

// @f4 0x1400b0710
namespace ns_ExtraAnimSounds_SoundData_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSFixedString
{
    void BSFixedString_dtor();
};

struct SoundData
{
    void* dispatchTable;
    BSFixedString NodeName;
};

SoundData* ExtraAnimSounds_SoundData_scalar_deleting_dtor(SoundData* object, uint32_t deletionFlags)
{
    object->NodeName.BSFixedString_dtor();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraAnimSounds_SoundData_scalar_deleting_dtor

// @f4 0x1400b0770
namespace ns_VoiceTypeFinder_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESObjectREFRDef_IAliasFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* VoiceTypeFinder_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESObjectREFRDef_IAliasFunctor_vftable;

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
}   // namespace ns_VoiceTypeFinder_scalar_deleting_dtor

// @f4 0x1400b08a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_ExtraDataList {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_unsigned_int_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* aValue)
{
	return array->PushBack(*aValue);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_ExtraDataList

// @f4 0x1400b0900  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Add {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Add(BGSLocationRefType* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSLocationRefTypePtrArray::BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Add(BGSLocationRefType* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSLocationRefType*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSLocationRefType**>(data)[index]) BGSLocationRefType*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Add

// @f4 0x1400b0960  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList {
struct NiAVObject;  // NiAVObject

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList(NiAVObject* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NiAVObjectPtrArray::BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList(NiAVObject* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NiAVObject*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiAVObject**>(data)[index]) NiAVObject*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList

// @f4 0x1400b09c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Add_ExtraDataList {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_TESForm_BSTArrayHeapAllocator_Add_ExtraDataList(TESForm* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t TESFormPtrArray::BSTArray_TESForm_BSTArrayHeapAllocator_Add_ExtraDataList(TESForm* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(TESForm*));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESForm**>(data)[index]) TESForm*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Add_ExtraDataList

// @f4 0x1400b0a20  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_Add_ExtraDataList {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BGSKeyword_BSTArrayHeapAllocator_Add_ExtraDataList(BGSKeyword* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSKeywordPtrArray::BSTArray_BGSKeyword_BSTArrayHeapAllocator_Add_ExtraDataList(BGSKeyword* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSKeyword*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSKeyword**>(data)[index]) BGSKeyword*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_Add_ExtraDataList

// @f4 0x1400b0a80  bscore/BSTArray.inl:584
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Add {
struct FollowerInfo
{
    FollowerInfo(const FollowerInfo& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Add(Array* array, const FollowerInfo* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(FollowerInfo));
    if (index != 0xffffffff)
        new ((FollowerInfo*)array->data + index) FollowerInfo(*aValue);
    return index;
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Add

// @f4 0x1400b0af0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ExtraLinkedRefChildren {
struct LinkedRefChild
{
    void* object;
    uint32_t flags;
};

template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;
    union
    {
        LinkedRefChild inlineEntry;
        LinkedRefChild* heapEntries;
    };
};

template <class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    virtual bool Allocate(uint32_t count, uint32_t elementSize);
    virtual bool Resize(uint32_t count, uint32_t copyCount, uint32_t oldOffset,
                        uint32_t newOffset, uint32_t elementSize);

    Allocator* allocator;
};

struct SmallEntryArray
{
    BSTSmallArrayHeapAllocator<16> storage;
    uint32_t count;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >* allocator,
                      uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Add_ExtraLinkedRefChildren(SmallEntryArray* array, const LinkedRefChild& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator;
    allocator.allocator = &array->storage;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator,
                                     array->storage.capacityAndStorage & 0x7fffffff, sizeof(LinkedRefChild));
    if (index != UINT32_MAX)
    {
        LinkedRefChild* entries = array->storage.capacityAndStorage & 0x80000000
                            ? &array->storage.inlineEntry : array->storage.heapEntries;
        LinkedRefChild* destination = entries + index;
        if (destination)
        {
            destination->object = aValue.object;
            destination->flags = aValue.flags;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ExtraLinkedRefChildren

// @f4 0x1400b0b70  bscore/BSTArray.inl:584
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<16> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to two pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x18
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_Add

// @f4 0x1400b0bf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_RefrInteraction {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_RefrInteraction(CountedArray* array, Counted** aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
            if (*aValue) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*aValue)->refCount));
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_RefrInteraction

// @f4 0x1400b0c60  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Add {
extern void* BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Reserve();
extern void SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(void*, void*);

struct S { char pad[0x38]; uint32_t field; };

uint32_t BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Add(S* self, void* arElem)
{
    void* p = BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Reserve();
    if (p)
        SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(p, arElem);
    return self->field - 1;
}
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x1400b0cd0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_ExtraFollowerSwimBreadcrumb_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_AddHead

// @f4 0x1400b0d70  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_REF_ACTIVATE_DATA_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_AddHead

// @f4 0x1400b0e10  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_RunOncePackage_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_RunOncePackage_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_RunOncePackage_AddHead

// @f4 0x1400b0eb0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_Crime_AddHead {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ListValue;
struct NodeAllocatorContext;

struct ListNode
{
    ListValue* value;
    ListNode* next;

    explicit ListNode(ListValue* nodeValue) throw() : value(nodeValue), next(0) {}
};

typedef ListNode* (*CreateNode)(ListValue* value, NodeAllocatorContext* context);

__forceinline ListNode* AllocateNode(ListValue* const& value)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
    return storage ? new (storage) ListNode(value) : 0;
}

void BSSimpleList_Crime_AddHead(ListNode* head, ListValue* const& item, CreateNode apAllocateFn, NodeAllocatorContext* apArg)
{
    ListValue* inserted = item;
    if (inserted)
    {
        if (head->value)
        {
            ListNode* previous = apAllocateFn ? apAllocateFn(head->value, apArg) : AllocateNode(head->value);
            previous->next = head->next;
            head->next = previous;
            inserted = item;
        }
        head->value = inserted;
    }
}
}   // namespace ns_BSSimpleList_Crime_AddHead

// @f4 0x1400b0f50  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_SayOnceTopicInfos_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_SayOnceTopicInfos_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_SayOnceTopicInfos_AddHead

// @f4 0x1400b0ff0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESObjectREFR_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESObjectREFR_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_AddHead

// @f4 0x1400b1090  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_AddHead {
extern "C" uint64_t MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

extern "C" void* MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

struct Node
{
    uint32_t value;
    uint32_t unk04;
    Node* next;
};

struct SourceValue
{
    uint32_t value;
};

typedef Node* (*Callback)(uint32_t* value, void* arg);

void BSSimpleList_AddHead(Node* object, SourceValue* source, Callback apAllocateFn, void* apArg)
{
    uint32_t initial = source->value;

    if (initial == 0)
        return;

    uint32_t currentValue = object->value;
    if (currentValue == 0)
    {
        object->value = source->value;
        return;
    }

    Node* node;
    if (apAllocateFn != 0)
    {
        uint32_t local = currentValue;
        node = apAllocateFn(&local, apArg);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        node = (Node*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, 0);
        if (node != 0)
        {
            node->value = object->value;
            (&node->next)[0] = 0;
        }
        else
            node = 0;
    }

    node->next = object->next;
    object->next = node;
    object->value = source->value;
}
}   // namespace ns_BSSimpleList_AddHead

// @f4 0x1400b1140  bscore/BSTArray.inl:714
namespace ns_BSTArray_float_BSTArrayHeapAllocator_AddN {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArray_float_BSTArrayHeapAllocator_ConstructItems_float(Object*, int, int, void*);
unsigned char BSTArrayBase_SetAllocSize(void*, void*, int, int, int);

int BSTArray_float_BSTArrayHeapAllocator_AddN(Object* aValue, void* aiHowMany, int apArg1)
{
    StackObj30 tmp;
    int value = aValue->m10;
    int value2 = aValue->m10 + apArg1;
    int value3 = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    int value4;
    if ((BSTArrayBase_SetAllocSize(&aValue->m10, &tmp, value3, value2, 4)) == 0)
    {
        value4 = -1;
    }
    else
    {
        BSTArray_float_BSTArrayHeapAllocator_ConstructItems_float(aValue, aValue->m10, apArg1, aiHowMany);
        aValue->m10 += apArg1;
        value4 = value;
    }
    return value4;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_AddN

// @f4 0x1400b11d0  bscore/BSTArray.inl:714
namespace ns_BSTArray_bool_BSTArrayHeapAllocator_AddN {
struct ByteArray : BSTArrayHeapAllocator, BSTArrayBase {};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCount, uint32_t itemSize);

// Appends count copies of one byte value; returns the index of the first new item, or -1.
uint32_t BSTArray_bool_BSTArrayHeapAllocator_AddN(ByteArray* self, const uint8_t* aValue, uint32_t aiHowMany)
{
    uint32_t oldSize = self->size;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    if (!BSTArrayBase_SetAllocSize(self, functor, self->capacity, oldSize + aiHowMany, 1)) {
        return 0xffffffff;
    }
    uint8_t* dest = (uint8_t*)self->data + self->size;
    if (aiHowMany) {
        size_t n = aiHowMany;
        do {
            if (dest) {
                *dest = *aValue;
            }
            ++dest;
            --n;
        } while (n);
    }
    self->size += aiHowMany;
    return oldSize;
}
}   // namespace ns_BSTArray_bool_BSTArrayHeapAllocator_AddN

// @f4 0x1400b1280  shared/extradata/ExtraDataObjects.h:2669
namespace ns_ExtraLargeRefOwnerCells_AddOwner {
// Acquires the spin lock for the current thread.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);

extern BSSpinLock ExtraLargeRefOwnerCells_Lock;

// Array of object pointers.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends the item unless the array already holds it.
    void AddUnique_TESForm_BSTArrayHeapAllocator(void* const& item);
};

// Stand-in: the item array sits at +0x18.
class BSExtraData;
struct ExtraLargeRefOwnerCells {
    void* unk00;
    BSExtraData* pNext;
    void* unk10;
    ItemArray items;

    void ExtraLargeRefOwnerCells_AddOwner(void* item);
};

void ExtraLargeRefOwnerCells::ExtraLargeRefOwnerCells_AddOwner(void* apOwner)
{
    BSSpinLock_Lock(&ExtraLargeRefOwnerCells_Lock, 0);
    items.AddUnique_TESForm_BSTArrayHeapAllocator(apOwner);
    ExtraLargeRefOwnerCells_Lock.Unlock();
}
}   // namespace ns_ExtraLargeRefOwnerCells_AddOwner

// @f4 0x1400b12e0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_ExtraFollowerSwimBreadcrumb_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_ExtraFollowerSwimBreadcrumb_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_AddTail

// @f4 0x1400b13b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_AddUninitialized {
// src: reasoned name
uint32_t AddUninitializedFourByteItem(BSTArrayHeapAllocator* allocator)
{
    const uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(allocator + 1);
    return array->AddUninitialized(functor, capacity, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1400b13f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_AddUninitialized {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationRefTypePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSLocationRefType*));
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1400b1430  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_AddUninitialized_ExtraDataList {
struct NiAVObject;  // NiAVObject

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiAVObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiAVObject*));
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_AddUninitialized_ExtraDataList

// @f4 0x1400b1470  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_AddUninitialized {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESForm*));
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1400b14b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_AddUninitialized_ExtraDataList {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSKeywordPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSKeyword*));
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_AddUninitialized_ExtraDataList

// @f4 0x1400b14f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ExtraMissingRefIDs {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_AddUninitialized_ExtraMissingRefIDs(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_ExtraMissingRefIDs

// @f4 0x1400b1530  bscore/BSTArray.inl:731
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_AddUninitialized {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraPowerLinks_ElementArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(ExtraPowerLinks::Element) */);
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1400b1570  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ExtraFollower {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraFollower_FollowerInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(ExtraFollower::FollowerInfo) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ExtraFollower

// @f4 0x1400b15b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ExtraLinkedRefChildren {
struct ExtraLinkedRefChildren_LinkedRefChild;  // ExtraLinkedRefChildren::LinkedRefChild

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

// BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRefChildren_LinkedRefChildArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraLinkedRefChildren_LinkedRefChildArraySmall16::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ExtraLinkedRefChildren::LinkedRefChild) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ExtraLinkedRefChildren

// @f4 0x1400b15f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_AddUninitialized {
struct SubgraphHandle;  // SubgraphHandle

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

// BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>
struct SubgraphHandleArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubgraphHandleArraySmall16::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(SubgraphHandle) */);
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_AddUninitialized

// @f4 0x1400b1630  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_RefrInteraction {
struct BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_RefrInteraction

// @f4 0x1400b1670  bscore/bstbtree.h:151
// A record filled from one entry of a table.
struct ResultRecord {
    uint32_t value;  // offset 0
    uint64_t link;   // offset 8
};

// Table of four-byte codes followed, at offset 0x20, by an array of links.
struct LinkTable {
    uint32_t codes[8];  // offset 0x00
    uint64_t links[1];  // offset 0x20
};

// Copy a code and the following link from the table into a result record.
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPointerHandle(ResultRecord* out, const LinkTable* table, uint32_t index)
{
    memcpy_s(out, sizeof(out->value), &table->codes[index], sizeof(out->value));
    out->link = table->links[index + 1];
}

// @f4 0x1400b16c0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 16); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_Allocate

// @f4 0x1400b16d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTSetKeyValuePolicy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTSetKeyValuePolicy(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTSetKeyValuePolicy

// @f4 0x1400b1740  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1400b17b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_float_BSTArrayHeapAllocator_Clear {
// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void FloatArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_Clear

// @f4 0x1400b17e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_Clear {
struct CellGrassData;  // CellGrassData

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CellGrassDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1810  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_Clear {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Workshop_DeletedItemInfoPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1840  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Clear {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLocationRefTypePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1870  bscore/BSTArray.inl:1188
namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_Clear {
struct DECAL_CREATION_DATA;  // DECAL_CREATION_DATA

// BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator>
struct DECAL_CREATION_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DECAL_CREATION_DATAPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_Clear

// @f4 0x1400b18a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_Clear {
struct DismemberedLimb;  // DismemberedLimb

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DismemberedLimbPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_Clear

// @f4 0x1400b18d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Clear_ExtraDataList {
struct NiAVObject;  // NiAVObject

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiAVObjectPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Clear_ExtraDataList

// @f4 0x1400b1900  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Clear {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PowerUtils_PowerGridPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1930  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Clear {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFormPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1960  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_Clear_ExtraDataList {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSKeywordPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_Clear_ExtraDataList

// @f4 0x1400b1990  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Clear {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSKeywordBoolArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Clear

// @f4 0x1400b19c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_BSFixedString {
extern "C" void BSFixedString_dtor(void* element);

// src: reasoned name; destroys each pair and optionally releases the array storage.
void ClearArrayOfPairs(BSTArrayHeapAllocator* allocator, bool abFreeMemory)
{
    uint64_t* item = static_cast<uint64_t*>(allocator->data);
    if (item)
    {
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(allocator + 1);
        uint32_t count = base->size;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(item + 1);
                BSFixedString_dtor(item);
                item += 2;
            } while (--remaining);
        }

        if (abFreeMemory)
            allocator->Deallocate();

        base->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_BSFixedString

// @f4 0x1400b1a40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ExtraMissingRefIDs {
// BSTArray_Clear_ExtraMissingRefIDs: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
};

struct SmallArray {
    void BSTArray_Clear_ExtraMissingRefIDs(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray::BSTArray_Clear_ExtraMissingRefIDs(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ExtraMissingRefIDs

// @f4 0x1400b1a80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_Clear {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ExtraPowerLinks_ElementArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1ab0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Clear {
struct FACTION_RANK;  // FACTION_RANK

// BSTArray<FACTION_RANK, BSTArrayHeapAllocator>
struct FACTION_RANKArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void FACTION_RANKArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1ae0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Clear {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ExtraFollower_FollowerInfoArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1b10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_Clear {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ExtraGuardedRefData_GuardInfoArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1b40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ExtraLinkedRefChildren {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);

void BSTArray_Clear_ExtraLinkedRefChildren(Object* object, bool abFreeMemory)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (abFreeMemory)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        }
        object->value = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ExtraLinkedRefChildren

// @f4 0x1400b1b80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_Clear {
struct SmallArray;
void BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(SmallArray* array, uint32_t first, uint32_t count); // destroys a range of items

// src: reasoned (a small array: inline storage when bit 31 of the header is set, size at 0x78)
struct SmallArray
{
    void BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_Clear(bool freeMemory);
    void BSTSmallArrayHeapAllocatorCore_Deallocate(); // frees the heap storage

    uint32_t header;    // 0x00
    uint32_t unk04;
    void*    storage;   // 0x08, or the start of the inline items
    uint8_t  unk10[0x68];
    uint32_t size;      // 0x78
};

// Destroys every item, optionally frees the storage, and empties the array.
void SmallArray::BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_Clear(bool abFreeMemory)
{
    void* items = (header & 0x80000000) ? &storage : storage;
    if (items)
    {
        BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_DestructItems(this, 0, size);
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_Clear

// @f4 0x1400b1bd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_Clear {
// BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
};

struct SmallArray {
    void BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray::BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x1400b1c10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_Clear {
// BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
};

struct SmallArray {
    void BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x1400b1c50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_RefrInteraction {

struct RefrInteraction : SyncQueueObj {};        // src: PDB 1.10.155

// BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_RefrInteraction
{
    RefrInteraction* pPtr;
};

// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BSTArray_RefrInteraction
{
    BSTSmartPointer_RefrInteraction* pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
void BSTArrayHeapAllocator_Deallocate(BSTArray_RefrInteraction* apArray);

// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear  // src: PDB 1.10.155
void BSTArray_Clear_RefrInteraction(BSTArray_RefrInteraction* this_, bool abFreeMemory)
{
    BSTSmartPointer_RefrInteraction* pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                RefrInteraction* pObject = pBuffer->pPtr;
                if (pObject != nullptr && _InterlockedDecrement(&pObject->uiRefCount) == 0)
                    delete pObject;
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_RefrInteraction

// @f4 0x1400b1cd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_Clear {
struct AITimeStamp;  // AITimeStamp

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void AITimeStampArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1d00  bscore/BSTArray.inl:1188
// BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Clear: empties a heap array of keyed entries: when it has a buffer, releases each entry's counted object
// (the last release deletes it), gives the buffer back when asked, and sets the size to 0. The array uses include/
// BSTArray.h; the entry, its counted pointer and the counted object are private stand-ins in own words.

struct CountedObject
{
    virtual ~CountedObject();

    long refCount;
};

// A pointer that holds one reference to its object.
struct CountedPointer
{
    ~CountedPointer()
    {
        CountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    CountedObject* object;
};

struct KeyedEntry
{
    void* key;
    CountedPointer value;
};

struct KeyedEntryArray
{
    void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Clear(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void KeyedEntryArray::BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Clear(bool release)
{
    KeyedEntry* entries = static_cast<KeyedEntry*>(allocator.data);
    if (entries)
    {
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size; ++i)
            entries[i].~KeyedEntry();
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}

// @f4 0x1400b1d80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Clear {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::~BSFixedString  // src: modding community (Buffout 4 PDB)
    void BSFixedString_dtor();

    uint8_t bytes[8];
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void BSFixedStringArray::Clear(bool abFreeMemory)
{
    if (data) {
        BSFixedString* items = static_cast<BSFixedString*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].BSFixedString_dtor();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1df0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_Clear {
struct Elem24 {
    RefBase* obj;
    uint64_t unk08;
    uint64_t unk10;
};

struct ScrapArr {
    Elem24* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem24* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ExtraAttachedArrows3D_DataItem_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1e70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bool_BSTArrayHeapAllocator_Clear {
// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BoolArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_bool_BSTArrayHeapAllocator_Clear

// @f4 0x1400b1ec0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear {
struct FixedName {
  const char *entry;
};
void BSFixedString_dtor(FixedName *);
void BSTArrayBase_dtor(BSTArrayBase *);
struct SmallAllocator {
  unsigned flags;
  union {
    void *heap;
    void *embedded;
  };
  void BSTSmallArrayHeapAllocatorCore_Deallocate();
  void *data() { return flags >> 31 ? &embedded : heap; }
};
template <class T> struct SmallArray : SmallAllocator, BSTArrayBase {
  void dispose() {
    if (data()) {
      unsigned active = size;
      T *item = static_cast<T *>(data());
      if (active) {
        size_t remaining = active;
        do {
          item->~T();
          ++item;
        } while (--remaining);
      }
      BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct Name : FixedName {
  ~Name() { BSFixedString_dtor(this); }
};
struct Record {
  void *type;
  SmallArray<unsigned> indices;
  SmallArray<void *> objects;
  SmallArray<Name> names;
  void *owner;
  FixedName label;
  void *context[2];
  void dispose() {
    BSFixedString_dtor(&label);
    names.dispose();
    objects.dispose();
    indices.dispose();
  }
};
struct Page {
  Record entries[32];
  Page *next;
};
struct RecordQueue {
  void *allocator;
  Page *head, **tailLink, *tail, *spare;
  Record *write, *read;
  unsigned count;
  void BSTObjectArenaScrapAlloc_Deallocate(Page *);
  void removePage(bool freePage) {
    Page *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = reinterpret_cast<Record *>(next);
    }
    if (freePage)
      BSTObjectArenaScrapAlloc_Deallocate(head);
    else {
      head->next = spare;
      spare = head;
    }
    head = next;
  }
  void BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(bool freePages);
};
void RecordQueue::BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(bool abFreeMemory) {
  while (count) {
    read->dispose();
    if (++read >= head->entries + 32)
      removePage(abFreeMemory);
    --count;
  }
  while (head)
    removePage(abFreeMemory);
  tail = 0;
  write = 0;
  read = 0;
  tailLink = &head;
  if (abFreeMemory)
    while (spare) {
      Page *next = spare->next;
      BSTObjectArenaScrapAlloc_Deallocate(spare);
      spare = next;
    }
}
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1400b2110  shared/extradata/ExtraDataObjects.h:3057
namespace ns_ExtraAttachedArrows3D_DataItem_Clear {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void ExtraAttachedArrows3D_DataItem_Clear(uint64_t self)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
        const uint32_t atomicValue261 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue261 != 0)) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->DeleteThis();
        }
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x10) = static_cast<uint64_t>(0);
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_Clear

// @f4 0x1400b2150  shared/extradata/ExtraDataCell.h:68
namespace ns_ExtraCombinedRefs_Clear {
void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(const uint32_t& key, const uint32_t& value);

struct CombinedRefEntry {
    uint32_t key;
    uint32_t value;
    CombinedRefEntry* next;
};

struct CombinedRefMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    char unk18[0x10];
    CombinedRefEntry* entries;
};

struct CombinedRefKeys {
    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class ExtraCombinedRefs {
public:
    void Clear();

    char unk00[0x18];
    CombinedRefMap CombinedRefIDMap;
    CombinedRefKeys KeyA;
};

// src: PC_PDB_2019 0x1400b2150
void ExtraCombinedRefs::Clear()
{
    KeyA.Clear();
    CombinedRefEntry* entry = CombinedRefIDMap.entries;
    if (entry) {
        for (uint32_t remaining = CombinedRefIDMap.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(entry->key, entry->value);
                entry->next = 0;
            }
        }
    } else {
        CombinedRefIDMap.capacity = 0;
    }
    CombinedRefIDMap.freeCount = CombinedRefIDMap.capacity;
    CombinedRefIDMap.lastFree = CombinedRefIDMap.capacity;
}
}   // namespace ns_ExtraCombinedRefs_Clear

// @f4 0x1400b21e0  shared/extradata/ExtraDataObjects.h:2295
namespace ns_ExtraOcclusionPlaneRefData_Clear {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
    struct ExtraOcclusionPlaneRefData { char pad[0x18]; void* field18;
    void Clear();
};

void ExtraOcclusionPlaneRefData::Clear()
{
    void* p = field18;
    if (p) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
    field18 = nullptr;
}
}   // namespace ns_ExtraOcclusionPlaneRefData_Clear

// @f4 0x1400b2250  shared/extradata/ExtraDataObjects.h:2328
namespace ns_ExtraPortalRefData_Clear {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
    struct ExtraPortalRefData { char pad[0x18]; void* field18;
    void Clear();
};

void ExtraPortalRefData::Clear()
{
    void* p = field18;
    if (p) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
    field18 = nullptr;
}
}   // namespace ns_ExtraPortalRefData_Clear

// @f4 0x1400b22c0  shared/extradata/ExtraDataCell.h:93
namespace ns_ExtraPreVisRefs_Clear {
struct Entry {
    void* unk00;
    void* unk08;
};

struct ExtraPreVisRefs {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t PreVisRefIDSet_uiSize;
    uint32_t PreVisRefIDSet_uiFree;
    uint32_t PreVisRefIDSet_uiLastFree;
    uint64_t PreVisRefIDSet_pTerminator;
    uint64_t unk38;
    Entry* PreVisRefIDSet_pTable;
    void Clear();
};

void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(Entry* a, Entry* b);

void ExtraPreVisRefs::Clear()
{
    Entry* entry = PreVisRefIDSet_pTable;
    if (entry) {
        uint32_t n = PreVisRefIDSet_uiSize;
        if (n) {
            void* zero = nullptr;
            do {
                --n;
                if (entry->unk08 != zero) {
                    BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy(entry, entry);
                    entry->unk08 = zero;
                }
                ++entry;
            } while (n);
        }
    } else {
        PreVisRefIDSet_uiSize = 0;
    }
    uint32_t c = PreVisRefIDSet_uiSize;
    PreVisRefIDSet_uiFree = c;
    PreVisRefIDSet_uiLastFree = c;
}
}   // namespace ns_ExtraPreVisRefs_Clear

// @f4 0x1400b2340  shared/extradata/ExtraDataObjects.h:2362
namespace ns_ExtraRoomRefData_Clear {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" void BSSimpleList_dtor(void*);
    struct ExtraRoomRefData { char pad[0x18]; void* field18;
    void Clear();
};
void ExtraRoomRefData::Clear()
{
    void* p = field18;
    if (p) {
        BSSimpleList_dtor((char*)p + 0x10);
        BSSimpleList_dtor(p);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
    field18 = nullptr;
}
}   // namespace ns_ExtraRoomRefData_Clear

// @f4 0x1400b23d0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_ClearFront {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t* base;
    uint8_t unknown010[0x20];
    uint8_t* cursor;
    int32_t remaining;
};

void SubGraphData_dtor(uint8_t* buffer);
void BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(Object* object, uint8_t flag);

void BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_ClearFront(Object* object, uint8_t abFreeMemory)
{
    SubGraphData_dtor(object->cursor);
    uint8_t* limit = object->base + 0xe00;
    object->cursor += 0x70;
    if (object->cursor >= limit)
        BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(object, abFreeMemory);
    --object->remaining;
}
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1400b2420  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BSPointerHandle {
struct TreePage
{
    TreePage* parent;
    TreePage* leftSibling;
    TreePage* rightSibling;
    uint64_t keyMask;
    TreePage* nextFree;
};

struct PageTree
{
    void* allocator;
    uint32_t count;
    uint32_t allocatedBytes;
    TreePage* root;
    TreePage* freePages;

    void BSTBTreePolicy_ClearImpl_BSPointerHandle(bool releasePages);
};

struct PageReleaseContext {};

void BSTBTreePolicy_ClearNode_BSPointerHandle(PageTree* tree, TreePage** root, PageReleaseContext* releaseContext, bool releasePages);
void BSTObjectArenaScrapAlloc_Deallocate(PageTree* tree, TreePage* page);

void PageTree::BSTBTreePolicy_ClearImpl_BSPointerHandle(bool releasePages)
{
    PageReleaseContext context;
    BSTBTreePolicy_ClearNode_BSPointerHandle(this, &root, &context, releasePages);
    if (releasePages)
    {
        TreePage* page = freePages;
        while (page)
        {
            TreePage* releasedPage = page;
            page = page->nextFree;
            BSTObjectArenaScrapAlloc_Deallocate(this, releasedPage);
        }
    }
    count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSPointerHandle

// @f4 0x1400b24a0  game/magic/MagicCaster.h:130
namespace ns_MagicCaster_ClearMagicNode {
// Does nothing (an empty override or callback).
void MagicCaster_ClearMagicNode()
{
}
}   // namespace ns_MagicCaster_ClearMagicNode

// @f4 0x1400b24b0  shared/extradata/ExtraDataObjects.h:3772
namespace ns_ExtraActivateText_CompareImpl {

class ExtraActivateText : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& other) const;
private:
    const char* activateText;
};

bool ExtraActivateText::CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraActivateText&>(arCompare).activateText != activateText;
}
}   // namespace ns_ExtraActivateText_CompareImpl

// @f4 0x1400b24c0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_ConstructDefaultItems {
// Does nothing (an empty override or callback).
void BSTArray_DismemberedLimb_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1400b24d0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ConstructDefaultItems {
// Does nothing (an empty override or callback).
void BSTArray_NiAVObject_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1400b24e0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ConstructDefaultItems {
// Does nothing (an empty override or callback).
void BSTArray_TESForm_BSTArrayHeapAllocator_ConstructDefaultItems()
{
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1400b24f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ConstructDefaultItems {
struct Holder16 {
    void* data;
};

void BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ConstructDefaultItems(Holder16* holder, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* p = (uint8_t*)holder->data + (uint64_t)aiStartIndex * 16;
    if (aiCount) {
        uint64_t n = aiCount;
        do {
            if (p) {
                *(uint64_t*)p = 0;
                p[8] = 0;
            }
            p += 16;
        } while (--n);
    }
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1400b2520  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_ExtraFollower {
struct Holder8 {
    void* data;
};

void BSTArray_ConstructDefaultItems_ExtraFollower(Holder8* holder, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* p = (uint8_t*)holder->data + (uint64_t)aiStartIndex * 8;
    if (aiCount) {
        uint64_t n = aiCount;
        do {
            if (p)
                *(uint32_t*)p = 0;
            p += 8;
        } while (--n);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraFollower

// @f4 0x1400b2550  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_ExtraGuardedRefData {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_ExtraGuardedRefData()
{
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraGuardedRefData

// @f4 0x1400b2560  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_SubgraphHandle_16 {
void SubgraphHandle_ctor_BSSubGraphDataTypes(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructDefaultItems_SubgraphHandle_16(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            SubgraphHandle_ctor_BSSubGraphDataTypes(current);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_SubgraphHandle_16

// @f4 0x1400b25f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ConstructDefaultItems {
void BGSObjectInstance_ctor_TESForm(void* item, uint32_t unused1, uint32_t unused2);

struct Item16
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner16
{
    Item16* items;
};

void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ConstructDefaultItems(Owner16* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Item16* item = &owner->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (item)
            BGSObjectInstance_ctor_TESForm(item, 0, 0);
        ++item;
    }
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1400b2640  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_ExtraAttachedArrows3D {
struct Array824 {
    void* data;
};

void BSTArray_ConstructDefaultItems_ExtraAttachedArrows3D(Array824* self, unsigned int aiStartIndex, unsigned int aiCount)
{
    uint64_t* p = (uint64_t*)((char*)self->data + (uint64_t)aiStartIndex * 24);
    if (aiCount) {
        size_t n = aiCount;
        do {
            if (p) {
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
            }
            p += 3;
        } while (--n);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_ExtraAttachedArrows3D

// @f4 0x1400b2680  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_uint_BSTSetKeyValuePolicy {
struct Holder680 {
    int code;       // 0x0
    uint64_t value; // 0x8
};

void BSTScatterTableKernel_ConstructEntry_uint_BSTSetKeyValuePolicy(Holder680* apEntry, uint64_t apNext, int* aKey)
{
    if (apEntry) {
        int code = *aKey;
        apEntry->value = apNext;
        apEntry->code = code;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_uint_BSTSetKeyValuePolicy

// @f4 0x1400b2690  shared/extradata/ExtraDataObjects.h:3216
namespace ns_ExtraFlags_Copy {
struct ExtraFlags
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int uiFlags;
    void Copy(const ExtraFlags& source);
};
void ExtraFlags::Copy(const ExtraFlags& arCopy)
{
    uiFlags = arCopy.uiFlags;
}
}   // namespace ns_ExtraFlags_Copy

// @f4 0x1400b26a0  shared/extradata/ExtraDataObjects.h:564
namespace ns_OWNERSHIP_DATA_Copy {
struct OWNERSHIP_DATA {
    uint64_t pOwner;  // 0x0
    uint32_t uiRefOwnerID; // 0x8
    uint8_t bNoCrime;   // 0xc
    void Copy(OWNERSHIP_DATA& src);
};

void OWNERSHIP_DATA::Copy(OWNERSHIP_DATA& arCopy)
{
    pOwner = arCopy.pOwner;
    uiRefOwnerID = arCopy.uiRefOwnerID;
    bNoCrime = arCopy.bNoCrime;
}
}   // namespace ns_OWNERSHIP_DATA_Copy

// @f4 0x1400b26c0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_Deallocate

// @f4 0x1400b26d0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_uint_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BSTSetKeyValuePolicy

// @f4 0x1400b2710  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1400b2750  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSCurrent {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_BSCurrent(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSCurrent

// @f4 0x1400b2790  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ExtraAnimSounds {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_ExtraAnimSounds(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ExtraAnimSounds

// @f4 0x1400b27d0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_NiPoint3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_NiPoint3(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_NiPoint3

// @f4 0x1400b2830  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSPointerHandle {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* owner, void* entry);

// src: reasoned name from the release call and free-list insertion.
void ReleaseOrRecycleEntry(void* owner, void* apNode, bool abFreeMemory)
{
    uint8_t* const ownerBytes = static_cast<uint8_t*>(owner);
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(owner, apNode);
        *reinterpret_cast<uint32_t*>(ownerBytes + 0x0c) -= 8;
        return;
    }

    void*& freeList = *reinterpret_cast<void**>(ownerBytes + 0x18);
    void* const previousHead = freeList;
    uint8_t* const entryBytes = static_cast<uint8_t*>(apNode);
    *reinterpret_cast<uint32_t*>(entryBytes + 0x68) = 0;
    *reinterpret_cast<void**>(entryBytes + 0x20) = previousHead;
    freeList = apNode;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSPointerHandle

// @f4 0x1400b28c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_float_BSTArrayHeapAllocator_DestructItems {
void BSTArray_float_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b28d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CellGrassData_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1400b28e0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1400b28f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b2900  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b2910  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_DismemberedLimb_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b2920  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_DestructItems_ExtraDataList {
// Does nothing (an empty override or callback).
void BSTArray_NiAVObject_BSTArrayHeapAllocator_DestructItems_ExtraDataList()
{
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_DestructItems_ExtraDataList

// @f4 0x1400b2930  bscore/BSTArray.inl:1452
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b2940  bscore/BSTArray.inl:1452
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESForm_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b2950  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_DestructItems_ExtraDataList {
// Does nothing (an empty override or callback).
void BSTArray_BGSKeyword_BSTArrayHeapAllocator_DestructItems_ExtraDataList()
{
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_DestructItems_ExtraDataList

// @f4 0x1400b2960  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b2b70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_RefrInteraction {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_RefrInteraction(RefObjectPtrArray* a_array, uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** iter = a_array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_RefrInteraction

// @f4 0x1400b2bd0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_DestructItems {
struct Entry
{
    uint64_t key;
    RefCountedObject* object;
};

struct EntryArray
{
    Entry* data;
};

void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_DestructItems(EntryArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entries = array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        RefCountedObject* object = entries[i].object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b2c20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_DestructItems {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::~BSFixedString  // src: modding community (Buffout 4 PDB)
    void BSFixedString_dtor();

    uint8_t bytes[8];
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSFixedStringArray::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSFixedString_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b2c60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ExtraAttachedArrows3D {
struct NiRefObject { virtual void f0(); virtual void DeleteThis(); long refs; };
struct Entry { NiRefObject* obj; void* pad8; void* pad10; };
struct Arr { Entry* data; };
void BSTArray_DestructItems_ExtraAttachedArrows3D(Arr* arr, unsigned int aiStartIndex, unsigned int aiCount)
{
    Entry* e = arr->data + aiStartIndex;
    if (!aiCount) return;
    unsigned __int64 n = aiCount;
    do {
        NiRefObject* o = e->obj;
        if (o && _InterlockedDecrement(&o->refs) == 0) o->DeleteThis();
        ++e;
    } while (--n);
}
}   // namespace ns_BSTArray_DestructItems_ExtraAttachedArrows3D

// @f4 0x1400b2cb0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_bool_BSTArrayHeapAllocator_DestructItems {
void BSTArray_bool_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_bool_BSTArrayHeapAllocator_DestructItems

// @f4 0x1400b2cc0  bscore/BSTObjectArena.h:535
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_End {
struct Source2cc0 {
    uint64_t unk00; // 0x0
    uint64_t unk08; // 0x8
    uint64_t unk10; // 0x10
    void* entry;    // 0x18
    uint64_t unk20; // 0x20
    uint64_t cap;   // 0x28
};

struct Result2cc0 {
    uint64_t value; // 0x0
    uint64_t zero;  // 0x8
};

Result2cc0* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_End(Source2cc0* self, Result2cc0* out)
{
    uint64_t value = self->cap;
    void* entry = self->entry;
    if (entry) {
        uint64_t* p = (uint64_t*)((char*)entry + 0x100);
        if (value >= (uint64_t)p) {
            uint64_t candidate = *p;
            if (candidate) value = candidate;
        }
    }
    out->value = value;
    out->zero = 0;
    return out;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_End

// @f4 0x1400b2d00  shared/extradata/ExtraInitActions.h:150
namespace ns_ExtraInitActions_FinishLoadGame {
class InitActionI;

class BSExtraData;
struct ExtraInitActions
{
    void* unk00;
    BSExtraData* pNext;
    void* unk10;
    InitActionI* upHead;
    void FinishLoadGame(void* context);
};

class InitActionI
{
public:
    virtual void vf00();
    virtual void OnInit();
    virtual void OnDetach();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Visit(void* context);

    InitActionI* upNext;
};

void ExtraInitActions::FinishLoadGame(void* arRef)
{
    for (InitActionI* e = upHead; e != nullptr; e = e->upNext)
        e->Visit(arRef);
}
}   // namespace ns_ExtraInitActions_FinishLoadGame

// @f4 0x1400b2d60  shared/extradata/ExtraDataObjects.h:2898
namespace ns_ExtraMissingRefIDs_GetActivateParentData {
// src: reasoned name
bool FindValueForKey(const void* table, uint32_t auiSearchID, uint32_t* arfOutDelay)
{
    typedef uint32_t Entry[2];

    const uint8_t* bytes = static_cast<const uint8_t*>(table);
    const uint32_t count = *reinterpret_cast<const uint32_t*>(bytes + 0x28);
    bool found = false;

    for (uint32_t index = 0; index < count; ++index) {
        const Entry* entries;
        if (*reinterpret_cast<const uint32_t*>(bytes + 0x18) & 0x80000000u)
            entries = reinterpret_cast<const Entry*>(bytes + 0x20);
        else
            entries = *reinterpret_cast<const Entry* const*>(bytes + 0x20);

        const uint32_t entryIndex = index;
        if (entries[index][0] == auiSearchID) {
            index = count;
            found = true;
            *arfOutDelay = entries[entryIndex][1];
        }
    }

    return found;
}
}   // namespace ns_ExtraMissingRefIDs_GetActivateParentData

// @f4 0x1400b2e00  shared/extradata/ExtraDataObjects.h:2932
namespace ns_ExtraMissingRefIDs_GetAttachRef {
class ExtraMissingRefIDs;
extern "C" void* TESForm_GetFormByNumericID(int x);
void ExtraMissingRefIDs_GetAttachRef(const ExtraMissingRefIDs* self)
{
    void* p = TESForm_GetFormByNumericID(*(int *)&((fields::ExtraMissingRefIDs *)self)->uiAttachRefID);
    if (!p) return;
    reinterpret_cast<TESForm*>(p)->IsReference();
}
}   // namespace ns_ExtraMissingRefIDs_GetAttachRef

// @f4 0x1400b2e80  shared/extradata/ExtraDataObjects.h:2922
namespace ns_ExtraMissingRefIDs_GetEnableParentRef {
class ExtraMissingRefIDs;
extern "C" void* TESForm_GetFormByNumericID(int x);
void ExtraMissingRefIDs_GetEnableParentRef(const ExtraMissingRefIDs* self)
{
    void* p = TESForm_GetFormByNumericID(*(int *)&((fields::ExtraMissingRefIDs *)self)->uiEnableParentID);
    if (!p) return;
    reinterpret_cast<TESForm*>(p)->IsReference();
}
}   // namespace ns_ExtraMissingRefIDs_GetEnableParentRef

// @f4 0x1400b2fd0  game/magic/MagicCaster.h:188
namespace ns_MagicCaster_GetIsDualCasting {
class MagicCaster;

// src: RTTI and CommonLibF4, MagicCaster::GetIsDualCasting, slot 0x17.
extern "C" bool MagicCaster_GetIsDualCasting(const MagicCaster*)
{
    return false;
}
}   // namespace ns_MagicCaster_GetIsDualCasting

// @f4 0x1400b2fe0  shared/tesforms/objects/TESObjectWEAP.h:871
namespace ns_TESObjectWEAP_GetIsPlayable {
struct TESObjectWEAP {
    uint64_t unk000;
    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName;
    uint64_t unk078;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk0a0;
    uint64_t pSwapForm;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t TextureName;
    uint64_t unk0c8;
    uint64_t pFormEnchanting;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t pData;
    uint64_t unk0f0;
    uint64_t pEquipSlot;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName;
    uint64_t unk120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t WeaponData_pAttackSound;
    uint64_t WeaponData_pAttackSound2D;
    uint64_t WeaponData_pAttackLoop;
    uint64_t WeaponData_pAttackFailSound;
    uint64_t WeaponData_pIdleSound;
    uint64_t WeaponData_pEquipSound;
    uint64_t WeaponData_pUnEquipSound;
    uint64_t WeaponData_pFastEquipSound;
    uint64_t WeaponData_pBlockBashData;
    uint64_t WeaponData_pImpactDataSet;
    uint64_t WeaponData_pNPCAddAmmoList;
    uint64_t WeaponData_pAmmo;
    uint64_t WeaponData_pEquipSlot;
    uint64_t WeaponData_pEffect;
    uint64_t WeaponData_pKeywords;
    uint64_t WeaponData_pAimModel;
    uint64_t WeaponData_pZoomData;
    uint64_t WeaponData_pRangedData;
    uint64_t WeaponData_pEnchantments;
    uint64_t WeaponData_pMaterialSwapA;
    uint64_t WeaponData_pDamageTypesA;
    uint64_t WeaponData_pActorValuesA;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    unsigned int unk2a8 : 20;
    unsigned int flag : 1;
    unsigned int rest2a8 : 11;
};

struct InstanceData {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t pAttackSound;
    uint64_t pAttackSound2D;
    uint64_t pAttackLoop;
    uint64_t pAttackFailSound;
    uint64_t pIdleSound;
    uint64_t pEquipSound;
    uint64_t pUnEquipSound;
    uint64_t pFastEquipSound;
    uint64_t pBlockBashData;
    uint64_t pImpactDataSet;
    uint64_t pNPCAddAmmoList;
    uint64_t pAmmo;
    uint64_t pEquipSlot;
    uint64_t pEffect;
    uint64_t pKeywords;
    uint64_t pAimModel;
    uint64_t pZoomData;
    uint64_t pRangedData;
    uint64_t pEnchantments;
    uint64_t pMaterialSwapA;
    uint64_t pDamageTypesA;
    uint64_t pActorValuesA;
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
    unsigned int unk110 : 20;
    unsigned int flag : 1;
    unsigned int rest110 : 11;
};

bool TESObjectWEAP_GetIsPlayable(const TESObjectWEAP* s, InstanceData* apData) { bool b = apData ? apData->flag : s->flag; return b == false; }
}   // namespace ns_TESObjectWEAP_GetIsPlayable

// @f4 0x1400b3010  bscore/BSSimpleList.inl:80
namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_GetItem {
// Returns the object it is given unchanged.
void* BSSimpleList_ExtraFollowerSwimBreadcrumb_GetItem(void* object)
{
    return object;
}
}   // namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_GetItem

// @f4 0x1400b3020  bscore/BSSimpleList.inl:80
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_GetItem {
void* BSSimpleList_REF_ACTIVATE_DATA_GetItem(void* value)
{
    return value;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_GetItem

// @f4 0x1400b3030  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_RunOncePackage_GetItem(void* self) { return self; }

// @f4 0x1400b3040  bscore/BSSimpleList.inl:80
namespace ns_BSSimpleList_Crime_GetItem {
// Returns the object itself.
void* BSSimpleList_Crime_GetItem(void* self) { return self; }
}   // namespace ns_BSSimpleList_Crime_GetItem

// @f4 0x1400b3050  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_SayOnceTopicInfos_GetItem(void* self) { return self; }

// @f4 0x1400b3060  bscore/BSSimpleList.inl:80
namespace ns_BSSimpleList_GetItem {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace ns_BSSimpleList_GetItem

// @f4 0x1400b3070  game/savegame/buffers/BGSLoadFormBuffer.h:89
struct BGSLoadFormData
{
	char pad00[0x20];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
    bool GetLoadingPackageFromExtraData() const;
};

bool BGSLoadFormData::GetLoadingPackageFromExtraData() const
{
	return ucField;
}

// @f4 0x1400b3080  game/savegame/BGSSaveLoadGame.h:189
namespace ns_BGSSaveLoadGame_GetLoadingSaveData {
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

bool BGSSaveLoadGame_GetLoadingSaveData()
{
    return ((BGSSaveLoadGame_iThreadSpecificFlags >> 3) & 1) ? true : false;
}
}   // namespace ns_BGSSaveLoadGame_GetLoadingSaveData

// @f4 0x1400b30b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSTSetKeyValuePolicy {
struct Slot { uint64_t value; uint64_t key; };
struct Table { uint32_t unk00; uint32_t mask; int32_t count; uint32_t index; };
Slot* BSTScatterTableKernel_GetNewEntry_uint_BSTSetKeyValuePolicy(Table* self, Slot* apTable) {
  int n = self->count;
  Slot* result = nullptr;
  if (n) {
    uint32_t mask = self->mask - 1;
    do {
      self->index = (self->index - 1) & mask;
      Slot* s = &apTable[self->index];
      if (s->key == 0) result = s;
    } while (!result);
    self->count = n - 1;
  }
  return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BSTSetKeyValuePolicy

// @f4 0x1400b3100  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_ExtraFollowerSwimBreadcrumb_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_GetNext

// @f4 0x1400b3110  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_REF_ACTIVATE_DATA_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_GetNext

// @f4 0x1400b3120  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_RunOncePackage_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_RunOncePackage_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_RunOncePackage_GetNext

// @f4 0x1400b3130  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_Crime_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_Crime_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_Crime_GetNext

// @f4 0x1400b3140  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_SayOnceTopicInfos_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_SayOnceTopicInfos_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_SayOnceTopicInfos_GetNext

// @f4 0x1400b3150  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_GetNext

// @f4 0x1400b3160  shared/extradata/ExtraDataList.h:761
namespace ns_BSExtraData_GetNext {
struct BSExtraData {
    uint64_t unk00;
    BSExtraData* pNext;
    BSExtraData* GetNext();
};

BSExtraData* BSExtraData::GetNext() {
    return pNext;
}
}   // namespace ns_BSExtraData_GetNext

// @f4 0x1400b3170  shared/ai/Package.h:271
namespace ns_TESPackage_GetPackType {
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t PackData_iPackFlags;
    int8_t PackData_cPackType;
    int GetPackType();
};

int TESPackage::GetPackType() {
    return PackData_cPackType;
}
}   // namespace ns_TESPackage_GetPackType

// @f4 0x1400b3180  shared/ai/Package.h:276
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    uint64_t pPackLoc;
    uint64_t pPackTarg;
    uint64_t pIdleCollection;
    uint8_t packSched_PSData_eMonth;
    void* GetPackageSchedule();
};

void* TESPackage::GetPackageSchedule() {
    return &packSched_PSData_eMonth;
}

// @f4 0x1400b3190  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_GetPtr_BGSWaterUpdateI {
// A record whose first field is a pointer.
struct PointerFirstRecord
{
    void* first;                     // 0x00
};

// Returns the record's first pointer.
void* BSTSmartPointer_GetPtr_BGSWaterUpdateI(const PointerFirstRecord* record)
{
    return record->first;
}
}   // namespace ns_BSTSmartPointer_GetPtr_BGSWaterUpdateI

// @f4 0x1400b31a0  game/savegame/buffers/BGSLoadFormBuffer.h:85
namespace ns_BGSLoadFormData_GetReconstructedForm {
struct BGSLoadFormData
{
	char pad00[0x20];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
    bool GetReconstructedForm() const;
};

bool BGSLoadFormData::GetReconstructedForm() const
{
	return ucField;
}
}   // namespace ns_BGSLoadFormData_GetReconstructedForm

// @f4 0x1400b31b0  game/savegame/BGSSaveLoadGame.h:186
namespace ns_BGSSaveLoadGame_GetReconstructingForms {
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

bool BGSSaveLoadGame_GetReconstructingForms()
{
    return ((BGSSaveLoadGame_iThreadSpecificFlags >> 2) & 1) ? true : false;
}
}   // namespace ns_BGSSaveLoadGame_GetReconstructingForms

// @f4 0x1400b31e0  shared/fileio/TESDataHandler.h:376
namespace ns_TESDataHandler_GetRegionList {
class TESRegionList;
struct TESDataHandler {
    char m_pad_0x0[0xf50];
    TESRegionList* pRegionList;
    TESRegionList* GetRegionList();
};

TESRegionList* TESDataHandler::GetRegionList() { return pRegionList; }
}   // namespace ns_TESDataHandler_GetRegionList

// @f4 0x1400b31f0  game/savegame/BGSSaveLoadGame.h:157
namespace ns_BGSSaveLoadGame_GetSaveGameLoading {
struct BGSSaveLoadGame
{
    char pad00[0x360];
    uint32_t iGlobalFlags;     // 0x360
    bool GetSaveGameLoading();
};

// Tests flag bit 1 of the object's flags word.
bool BGSSaveLoadGame::GetSaveGameLoading()
{
    return iGlobalFlags & 2 ? true : false;
}
}   // namespace ns_BGSSaveLoadGame_GetSaveGameLoading

// @f4 0x1400b3200  shared/formcomponents/TESTexture.h:47
namespace ns_TESTexture_GetTextureName_ExtraDataList {
struct TESTexture;

struct TESTexture
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void GetTextureName();
};

void* BSFixedString_QString(void*);

void TESTexture::GetTextureName()
{
    BSFixedString_QString(&m8);
}
}   // namespace ns_TESTexture_GetTextureName_ExtraDataList

// @f4 0x1400b3210  gamebryo/corelibs/nimain/NiAVObject.inl:214
namespace ns_NiAVObject_GetTranslate {
struct NiAVObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
    void* GetTranslate();
};

void* NiAVObject::GetTranslate() {
    return &unk60;
}
}   // namespace ns_NiAVObject_GetTranslate

// @f4 0x1400b3220  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct Table3220 {
    uint32_t   unk00; // 0x0
    uint32_t   capacity; // 0x4
};


uint8_t* BSTScatterTableKernel_HashToEntry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table3220* self, uint8_t* apTable, unsigned int auiHashValue)
{
    size_t mask = self->capacity - 1;
    return apTable + ((mask & (size_t)auiHashValue) * 16);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1400b3240  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1400b3250  bsdevices/BSInputEnableManager.h:360
namespace ns_BSInputEnableLayer_IncRef {
void BSInputEnableLayer_IncRef(BSSpinLock* lock)
{
    _InterlockedIncrement((long*)&lock->lockCount);
}
}   // namespace ns_BSInputEnableLayer_IncRef

// @f4 0x1400b3260  shared/ai/ActorCause.h:65
namespace ns_ActorCause_IncRefCount {
// The compiler lowers a call to this function to a locked 32-bit increment;
// the new value is unused here.
extern "C" long _InterlockedIncrement(volatile long* Addend);

// The object type here is not identified; the stand-in models only the
// counter word at offset 0x14.
struct ActorCause {
    uint32_t hActor;
    uint32_t kOrigin_x;
    uint32_t kOrigin_y;
    uint32_t kOrigin_z;
    uint32_t iActorCauseID;
    volatile long counter14;
    void IncRefCount();
};

static_assert(offsetof(ActorCause, counter14) == 0x14, "");

// Atomically increases the object's counter.
void ActorCause::IncRefCount() {
    _InterlockedIncrement(&counter14);
}
}   // namespace ns_ActorCause_IncRefCount

// @f4 0x1400b3270  bscore/BSTArray.inl:1486
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_InitialReserve {
extern "C" void BSTArrayBase_InitialReserve(void* base, void* functor, uint32_t cap, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
struct Functor { void* vtbl; void* alloc; };
void BSTArray_unsigned_int_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    Functor f;
    f.vtbl = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    f.alloc = self;
    BSTArrayBase_InitialReserve((char*)self + 0x10, &f, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1400b32d0  game/magic/MagicCaster.h:94
namespace ns_MagicCaster_InterruptCastImpl {
class MagicCaster;

// src: RTTI slot 9. InterruptCastImpl is inferred from the corresponding casting hooks.
extern "C" void MagicCaster_InterruptCastImpl(MagicCaster*, bool /* depleteEnergy */)
{
}
}   // namespace ns_MagicCaster_InterruptCastImpl

// @f4 0x1400b33c0  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_IsEmpty {
// Tests whether both fields of a small object are null. // src: reasoned name

struct PairTest {
    void* first;
    void* second;
};

bool PairTest_IsEmpty(PairTest* self)
{
    return self->second == 0 && self->first == 0;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_IsEmpty

// @f4 0x1400b33e0  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_RunOncePackage_IsEmpty {
struct Pair {
    uint64_t   first; // 0x0
    uint64_t   second; // 0x8
};


bool BSSimpleList_RunOncePackage_IsEmpty(Pair* self)
{
    return self->second == 0 && self->first == 0;
}
}   // namespace ns_BSSimpleList_RunOncePackage_IsEmpty

// @f4 0x1400b3400  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_TESObjectREFR_IsEmpty {
struct Pair {
    uint64_t   first; // 0x0
    uint64_t   second; // 0x8
};


bool BSSimpleList_TESObjectREFR_IsEmpty(Pair* self)
{
    return self->second == 0 && self->first == 0;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_IsEmpty

// @f4 0x1400b3420  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_IsEmpty {
// Tests whether a small object has no pointer and no flag set. // src: reasoned name

struct EmptyTest {
    int flag;
    int unused04;
    void* pointer;
};

bool EmptyTest_IsEmpty(EmptyTest* self)
{
    return self->pointer == 0 && self->flag == 0;
}
}   // namespace ns_BSSimpleList_IsEmpty

// @f4 0x1400b3440  shared/extradata/ExtraDataObjects.h:2599
namespace ns_ExtraAliasInstanceArray_IsEmpty {
struct ExtraAliasInstanceArray {
    char m_pad_0x0[0x28];
    int pAliasArrayA_iSize;
    bool IsEmpty();
};

bool ExtraAliasInstanceArray::IsEmpty() { return pAliasArrayA_iSize == 0; }
}   // namespace ns_ExtraAliasInstanceArray_IsEmpty

// @f4 0x1400b3450  shared/extradata/ExtraDataObjects.h:2679
namespace ns_ExtraLargeRefOwnerCells_IsEmpty {
struct ExtraLargeRefOwnerCells {
    char m_pad_0x0[0x28];
    int OwnerCellsA_iSize;
    bool IsEmpty();
};

bool ExtraLargeRefOwnerCells::IsEmpty() { return OwnerCellsA_iSize == 0; }
}   // namespace ns_ExtraLargeRefOwnerCells_IsEmpty

// @f4 0x1400b3460  shared/extradata/ExtraDataObjects.h:1293
namespace ns_ExtraLinkedRef_IsEmpty {
struct ExtraLinkedRef {
    char m_pad_0x0[0x30];
    int LinkedRefsA_iSize;
    bool IsEmpty();
};

bool ExtraLinkedRef::IsEmpty() { return LinkedRefsA_iSize == 0; }
}   // namespace ns_ExtraLinkedRef_IsEmpty

// @f4 0x1400b3470  bscore/BSSimpleList.inl:52
namespace ns_BSSimpleList_Crime_IsInList {
struct Node {
    uint64_t   value; // 0x0
    void*      next; // 0x8
};


bool BSSimpleList_Crime_IsInList(Node* self, Node* item)
{
    if (self) {
        uint64_t value = item->value;
        do {
            if (self->value == value) break;
            self = (Node*)self->next;
        } while (self);
    }
    return self != nullptr;
}
}   // namespace ns_BSSimpleList_Crime_IsInList

// @f4 0x1400b3490  bscore/BSSimpleList.inl:52
namespace ns_BSSimpleList_SayOnceTopicInfos_IsInList {
struct Node {
    uint64_t   value; // 0x0
    void*      next; // 0x8
};


bool BSSimpleList_SayOnceTopicInfos_IsInList(Node* self, Node* item)
{
    if (self) {
        uint64_t value = item->value;
        do {
            if (self->value == value) break;
            self = (Node*)self->next;
        } while (self);
    }
    return self != nullptr;
}
}   // namespace ns_BSSimpleList_SayOnceTopicInfos_IsInList

// @f4 0x1400b34b0  bscore/BSSimpleList.inl:52
namespace ns_BSSimpleList_TESObjectREFR_IsInList {
struct Node {
    uint64_t   value; // 0x0
    void*      next; // 0x8
};


bool BSSimpleList_TESObjectREFR_IsInList(Node* self, Node* item)
{
    if (self) {
        uint64_t value = item->value;
        do {
            if (self->value == value) break;
            self = (Node*)self->next;
        } while (self);
    }
    return self != nullptr;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_IsInList

// @f4 0x1400b34d0  bscore/BSSimpleList.inl:52
namespace ns_BSSimpleList_IsInList {
struct Node {
    uint32_t   value; // 0x0
    uint32_t unk004;
    void*      next; // 0x8
};


bool BSSimpleList_IsInList(Node* self, Node* item)
{
    if (self) {
        uint32_t value = item->value;
        do {
            if (self->value == value) break;
            self = (Node*)self->next;
        } while (self);
    }
    return self != nullptr;
}
}   // namespace ns_BSSimpleList_IsInList

// @f4 0x1400b34f0  shared/extradata/ExtraDataObjects.h:1156
namespace ns_ExtraEnableStateParent_IsInverse {
struct ExtraEnableStateParent {
    void* f000; void* f008; void* f010;
    unsigned char cFlags;
    bool IsInverse();
};

// src: reasoned - low bit of the byte at 0x18
bool ExtraEnableStateParent::IsInverse()
{
    if (cFlags & 1)
        return true;
    return false;
}
}   // namespace ns_ExtraEnableStateParent_IsInverse

// @f4 0x1400b3500  game/savegame/buffers/BGSLoadGameBuffer.h:79
namespace ns_BGSLoadGameBuffer_LoadData_char {
class BGSLoadGameBuffer;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_char(BGSLoadGameBuffer* apArg1, void* apData, void* auiSize)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apData, auiSize, 1);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_char

// @f4 0x1400b3510  game/savegame/buffers/BGSLoadGameBuffer.h:81
namespace ns_BGSLoadGameBuffer_LoadData_short {
class BGSLoadGameBuffer;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_short(BGSLoadGameBuffer* apArg1, void* apData, void* auiSize)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apData, auiSize, 2);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_short

// @f4 0x1400b3520  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_MoveItems {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSLocationRefTypePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSLocationRefType*));
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400b3550  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_MoveItems {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFormPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESForm*));
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400b3580  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_MoveItems {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSKeywordPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSKeyword*));
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400b35b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_MoveItems {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraPowerLinks_ElementArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(ExtraPowerLinks::Element) */);
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400b35e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_MoveItems {
struct FACTION_RANK;  // FACTION_RANK

// BSTArray<FACTION_RANK, BSTArrayHeapAllocator>
struct FACTION_RANKArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void FACTION_RANKArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(FACTION_RANK) */);
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400b3610  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_MoveItems {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraFollower_FollowerInfoArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(ExtraFollower::FollowerInfo) */);
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x1400b3640  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ExtraLinkedRefChildren {
struct ExtraLinkedRefChildren_LinkedRefChild;  // ExtraLinkedRefChildren::LinkedRefChild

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

// BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRefChildren_LinkedRefChildArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraLinkedRefChildren_LinkedRefChildArraySmall16::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(GetData(), aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(ExtraLinkedRefChildren::LinkedRefChild) */);
}
}   // namespace ns_BSTArray_MoveItems_ExtraLinkedRefChildren

// @f4 0x1400b3680  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_RefrInteraction {
struct BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerRefrInteractionBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_RefrInteraction

// @f4 0x1400b36b0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSPointerHandle {
// Parallel record table: 32-bit words from the start, 64-bit entries from offset 0x28.
struct ParallelTable
{
    uint32_t words[1];
    uint8_t unk_04[0x24];
    uint64_t entries[1];
};

// Copies a run of words and a run of 64-bit entries between two tables.
void BSTBTreePolicy_MoveToNode_BSPointerHandle(ParallelTable* apDestNode, uint32_t auiDestIndex, ParallelTable* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0)
    {
        memcpy_s(&apDestNode->words[auiDestIndex], auiCount * sizeof(uint32_t), &apSourceNode->words[auiSourceIndex], auiCount * sizeof(uint32_t));
        memcpy_s(&apDestNode->entries[auiDestIndex], auiCount * sizeof(uint64_t), &apSourceNode->entries[auiSourceIndex], auiCount * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSPointerHandle

// @f4 0x1400b3740  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSPointerHandle {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSPointerHandle(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x20);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 8;
    }
    *reinterpret_cast<void**>(node + 0x20) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSPointerHandle

// @f4 0x1400b3790  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BSTSetKeyValuePolicy

// @f4 0x1400b37a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1400b37b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSCurrent {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSCurrent()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSCurrent

// @f4 0x1400b37c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ExtraAnimSounds {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ExtraAnimSounds()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ExtraAnimSounds

// @f4 0x1400b37d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiPoint3 {
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiPoint3()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_NiPoint3

// @f4 0x1400b37e0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEnd(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1400b37f0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0xe00); }
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1400b3800  bscore/BSTObjectArena.h:68
void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x1400b3810  game/ai/RefrInteraction.h:75
namespace ns_RefrInteraction_QActorHandle {
// RefrInteraction_QActorHandle: returns the 32-bit handle at +0x10 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct RefrInteraction {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t hActor;  // 10

    Handle RefrInteraction_QActorHandle();
};

Handle RefrInteraction::RefrInteraction_QActorHandle()
{
    return Handle(hActor);
}
}   // namespace ns_RefrInteraction_QActorHandle

// @f4 0x1400b3820  shared/extradata/ExtraDataObjects.h:2594
struct ExtraAliasInstanceArray {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    uint8_t unk18;
    void* QAliasArray();
};

void* ExtraAliasInstanceArray::QAliasArray() {
    return &unk18;
}

// @f4 0x1400b3830  bscore/BSTArray.inl:367
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_NiAVObject_BSTArrayHeapAllocator_QAllocSize(Owner* p) { return p->value; }
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1400b3840  bscore/BSTArray.inl:367
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_QAllocSize(Owner* p) { return p->value; }
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1400b3850  bscore/BSTArray.inl:367
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_QAllocSize {
unsigned int BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_QAllocSize

// @f4 0x1400b3860  bscore/BSTSmallArray.inl:28
namespace ns_BSTSmallArrayHeapAllocator_16_QAllocSize {
unsigned int BSTSmallArrayHeapAllocator_16_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_16_QAllocSize

// @f4 0x1400b3870  shared/extradata/ExtraDataObjects.h:4124
namespace ns_ExtraInvestedGold_QAmount {
// Stand-in for the pointed-to type until include/ defines it.
struct ExtraInvestedGold {
    uint8_t unknown0[24];
    int Amount;
    int QAmount();
};

// Reads the value through argument 1.
int ExtraInvestedGold::QAmount() { return Amount; }
}   // namespace ns_ExtraInvestedGold_QAmount

// @f4 0x1400b3880  bsmain/BSCurrent.h:83
struct Velocities {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* QAngular();
};

void* Velocities::QAngular() {
    return &unk10;
}

// @f4 0x1400b3890  shared/extradata/ExtraDataObjects.h:3211
namespace ns_ExtraFlags_QAnyFlagsSet {
// ExtraFlags_QAnyFlagsSet: whether the 32-bit value at +0x18 is not zero.
// src: reasoned (name unknown)
struct ExtraFlags {
    uint64_t unk00;  // 00
    uint64_t pNext;  // 08
    uint64_t unk10;  // 10
    uint32_t uiFlags;  // 18

    bool ExtraFlags_QAnyFlagsSet();
};

bool ExtraFlags::ExtraFlags_QAnyFlagsSet()
{
    return uiFlags != 0;
}
}   // namespace ns_ExtraFlags_QAnyFlagsSet

// @f4 0x1400b38a0  bsmain/BSCurrent.h:302
namespace ns_BSCurrent_ActionArray_QBase {
// Stand-in for the pointed-to type until include/ defines it.
struct ActionArray {
    uint64_t pBuffer;
    uint64_t QBase();
};

// Reads the value through argument 1.
uint64_t ActionArray::QBase() { return pBuffer; }
}   // namespace ns_BSCurrent_ActionArray_QBase

// @f4 0x1400b38b0  bscore/BSTSmallArray.inl:68
namespace ns_BSTSmallArrayHeapAllocator_16_QBuffer_ExtraDataList {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_16_QBuffer_ExtraDataList();
};

void* Cls::BSTSmallArrayHeapAllocator_16_QBuffer_ExtraDataList()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_16_QBuffer_ExtraDataList

// @f4 0x1400b38d0  bscore/BSTSmallArray.inl:77
namespace ns_BSTSmallArrayHeapAllocator_16_QBuffer_ExtraDataList_2 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_16_QBuffer_ExtraDataList_2();
};

void* Cls::BSTSmallArrayHeapAllocator_16_QBuffer_ExtraDataList_2()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_16_QBuffer_ExtraDataList_2

// @f4 0x1400b38f0  bscore/BSTSmallArray.inl:68
namespace ns_BSTSmallArrayHeapAllocator_112_QBuffer_ExtraDataList {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_112_QBuffer_ExtraDataList();
};

void* Cls::BSTSmallArrayHeapAllocator_112_QBuffer_ExtraDataList()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_112_QBuffer_ExtraDataList

// @f4 0x1400b3910  bscore/BSTSmallArray.inl:77
namespace ns_BSTSmallArrayHeapAllocator_112_QBuffer_ExtraDataList_2 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_112_QBuffer_ExtraDataList_2();
};

void* Cls::BSTSmallArrayHeapAllocator_112_QBuffer_ExtraDataList_2()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_112_QBuffer_ExtraDataList_2

// @f4 0x1400b3930  shared/extradata/ExtraDataObjects.h:2999
class TESQuest;
struct ExtraTextDisplayData {
    unsigned char unk00[0x20];
    BGSMessage* pDisplayNameText;   // 0x20
    TESQuest* pOwnerQuest;   // 0x28
    bool QCanHaveCustomName();
};

bool ExtraTextDisplayData::QCanHaveCustomName()
{
    return pDisplayNameText == nullptr && pOwnerQuest == nullptr;
}

// @f4 0x1400b3950  shared/extradata/ExtraDataObjects.h:865
namespace ns_ExtraReferenceHandles_QContainerReference {
// ExtraReferenceHandles_QContainerReference: returns the 32-bit handle at +0x1C by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct ExtraReferenceHandles {
    uint64_t unk00;  // 00
    uint64_t pNext;  // 08
    uint64_t unk10;  // 10
    uint32_t hOriginalRef;  // 18
    uint32_t hContainerRef;  // 1C

    Handle ExtraReferenceHandles_QContainerReference();
};

Handle ExtraReferenceHandles::ExtraReferenceHandles_QContainerReference()
{
    return Handle(hContainerRef);
}
}   // namespace ns_ExtraReferenceHandles_QContainerReference

// @f4 0x1400b3960  bsmain/BSCurrent.h:299
namespace ns_BSCurrent_ActionArray_QCount {
// Stand-in for the pointed-to type until include/ defines it.
struct ActionArray {
    uint8_t unknown0[16];
    int uiCount;
    int QCount();
};

// Reads the value through argument 1.
int ActionArray::QCount() { return uiCount; }
}   // namespace ns_BSCurrent_ActionArray_QCount

// @f4 0x1400b3970  shared/extradata/ExtraDataObjects.h:2090
namespace ns_ExtraFactionChanges_QCrimeFaction {
class TESFaction;
struct ExtraFactionChanges {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t FactionChangesA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    TESFaction* pCrimeFaction;
    TESFaction* QCrimeFaction();
};

TESFaction* ExtraFactionChanges::QCrimeFaction() {
    return pCrimeFaction;
}
}   // namespace ns_ExtraFactionChanges_QCrimeFaction

// @f4 0x1400b3980  bsmain/BSCurrent.h:305
namespace ns_BSCurrent_ActionArray_QEffectiveSize {
// Stand-in for the pointed-to type until include/ defines it.
struct ActionArray {
    uint8_t unknown0[12];
    int uiEffectiveSize;
    int QEffectiveSize();
};

// Reads the value through argument 1.
int ActionArray::QEffectiveSize() { return uiEffectiveSize; }
}   // namespace ns_BSCurrent_ActionArray_QEffectiveSize

// @f4 0x1400b3990  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x1400b39a0  game/savegame/buffers/BGSSaveLoadBuffer.h:53
namespace ns_BGSSaveLoadBuffer_QEmpty {
struct BGSSaveLoadBuffer
{
    uint64_t pBuffer;
    bool QEmpty();
};

bool BGSSaveLoadBuffer::QEmpty()
{
    return pBuffer == 0;
}
}   // namespace ns_BGSSaveLoadBuffer_QEmpty

// @f4 0x1400b39b0  shared/extradata/ExtraDataObjects.h:3573
namespace ns_ExtraKeywords_QEmpty {
struct ExtraKeywords {
    char m_pad_0x0[0x28];
    int Overrides_iSize;
    bool QEmpty();
};

bool ExtraKeywords::QEmpty() { return Overrides_iSize == 0; }
}   // namespace ns_ExtraKeywords_QEmpty

// @f4 0x1400b39c0  shared/misc/BGSLocalizedString.h:83
namespace ns_BGSLocalizedString_QEmptyString {
extern int BGSLocalizedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BGSLocalizedString_QEmptyString_empty[];
void BGSLocalizedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BGSLocalizedString_QEmptyString_empty();

void* BGSLocalizedString_QEmptyString()
{
    if ((BGSLocalizedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BGSLocalizedString_QEmptyString_local_static_guard = BGSLocalizedString_QEmptyString_local_static_guard | 1;
        BGSLocalizedString_ctor_char(BGSLocalizedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BGSLocalizedString_QEmptyString_empty);
    }
    return BGSLocalizedString_QEmptyString_empty;
}
}   // namespace ns_BGSLocalizedString_QEmptyString

// @f4 0x1400b3a20  bssystem/BSFixedString.h:259
namespace ns_BSFixedStringCS_QEmptyString {
extern int BSFixedStringCS_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedStringCS_QEmptyString_empty[];
void BSFixedStringCS_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedStringCS_QEmptyString_empty();

void* BSFixedStringCS_QEmptyString()
{
    if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringCS_QEmptyString_local_static_guard = BSFixedStringCS_QEmptyString_local_static_guard | 1;
        BSFixedStringCS_ctor_char(BSFixedStringCS_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }
    return BSFixedStringCS_QEmptyString_empty;
}
}   // namespace ns_BSFixedStringCS_QEmptyString

// @f4 0x1400b3e50  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400b3fa0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(void* apPtr)
{
    if (apPtr != 0) {
        if (BSInputEnableLayer_DecRef(apPtr) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, 0);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release

// @f4 0x1400b3ff0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BipedAnim_Release {
class MemoryManager;

struct BipedAnim {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BipedAnim_dtor(BipedAnim* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(BipedAnim* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        BipedAnim_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BipedAnim_Release

// @f4 0x1400b4060  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraAnimSounds_SoundData_Release {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, int);
extern void BSFixedString_dtor(void*);

struct SoundData { long ref; char pad[8]; };

void BSTSmartPointerIntrusiveRefCount_ExtraAnimSounds_SoundData_Release(SoundData* apPtr)
{
    if (!apPtr)
        return;
    if (_InterlockedDecrement(&apPtr->ref) == 0) {
        BSFixedString_dtor((char*)apPtr + 8);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraAnimSounds_SoundData_Release

// @f4 0x1400b41a0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_Remove {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_REF_ACTIVATE_DATA_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_REF_ACTIVATE_DATA_Remove(ListNode* list, void** itemPointer, NodeCallback apDeallocateFn, void* apArg)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn) {
                apDeallocateFn(second, apArg);
                return;
            }
            BSSimpleList_REF_ACTIVATE_DATA_dtor(second);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(node, apArg);
            return;
        }
        BSSimpleList_REF_ACTIVATE_DATA_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_Remove

// @f4 0x1400b42d0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_RunOncePackage_Remove {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_RunOncePackage_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_RunOncePackage_Remove(ListNode* list, void** itemPointer, NodeCallback apDeallocateFn, void* apArg)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn) {
                apDeallocateFn(second, apArg);
                return;
            }
            BSSimpleList_RunOncePackage_dtor(second);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(node, apArg);
            return;
        }
        BSSimpleList_RunOncePackage_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_BSSimpleList_RunOncePackage_Remove

// @f4 0x1400b4400  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESObjectREFR_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_TESObjectREFR_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESObjectREFR_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_TESObjectREFR_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_TESObjectREFR_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESObjectREFR_Remove

// @f4 0x1400b4530  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_Remove {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle() : uiHandle(0) {}

    bool operator==(const ObjectRefHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    bool operator!=(const ObjectRefHandle& arRhs) const { return uiHandle != arRhs.uiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

typedef BSSimpleList<ObjectRefHandle> RefHandleList;
typedef void (*RefHandleListFunc)(RefHandleList* apNode, void* apArg);

// BSSimpleList<BSPointerHandle<TESObjectREFR>>::RemoveAll (bound in the shared symbol map)
void BSSimpleList_RemoveAll(RefHandleList* apList, RefHandleListFunc apFunc, void* apArg);

// BSSimpleList<BSPointerHandle<TESObjectREFR>>::Remove
// src: PC_PDB_2019 0x1400b4530
void BSSimpleList_Remove(RefHandleList* apList, const ObjectRefHandle& item, RefHandleListFunc apDeallocateFn, void* apArg)
{
    if (!item) {
        return;
    }
    if (!apList->m_pkNext && !apList->m_item) {
        return;
    }

    RefHandleList* pPrev = apList;
    RefHandleList* pNode = apList;
    for (; pNode; pPrev = pNode, pNode = pNode->m_pkNext) {
        if (pNode->m_item == item) {
            break;
        }
    }
    if (!pNode) {
        return;
    }

    if (pNode == apList) {
        RefHandleList* pNext = apList->m_pkNext;
        if (pNext) {
            apList->m_pkNext = pNext->m_pkNext;
            apList->m_item = pNext->m_item;
            pNext->m_pkNext = nullptr;
            if (apDeallocateFn) {
                apDeallocateFn(pNext, apArg);
            } else {
                BSSimpleList_RemoveAll(pNext, nullptr, nullptr);
                MemoryManager::GetSingleton().Deallocate(pNext, false);
            }
        } else {
            apList->m_item = ObjectRefHandle();
        }
    } else {
        pPrev->m_pkNext = pNode->m_pkNext;
        pNode->m_pkNext = nullptr;
        if (apDeallocateFn) {
            apDeallocateFn(pNode, apArg);
        } else {
            BSSimpleList_RemoveAll(pNode, nullptr, nullptr);
            MemoryManager::GetSingleton().Deallocate(pNode, false);
        }
    }
}
}   // namespace ns_BSSimpleList_Remove

// @f4 0x1400b4660  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Remove {
void BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_Remove

// @f4 0x1400b46c0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_Remove {
void BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_Remove

// @f4 0x1400b4720  bscore/BSTArray.inl:1040
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Remove {
void BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 16);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Remove

// @f4 0x1400b4780  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_ExtraLinkedRefChildren {
extern void BSTArrayBase_MoveItems(BSTArrayBase*, void*, unsigned, unsigned, unsigned, unsigned);

class BGSKeyword;
class ExtraLinkedRefChildren {
public:
    struct LinkedRefChild {
        BGSKeyword* keyword;
        unsigned childHandle;
    };
};

template<unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template <>
// src: PC_PDB_2019 0x1400b4780
void BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16> >::Remove(
    unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        if (GetData())
            size = 0;
    } else {
        const unsigned remaining = size - aiIndex - aiHowMany;
        BSTArrayBase_MoveItems(this, GetData(), aiIndex, aiIndex + aiHowMany,
                      remaining, sizeof(ExtraLinkedRefChildren::LinkedRefChild));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_ExtraLinkedRefChildren

// @f4 0x1400b4800  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_RefrInteraction {
struct RefrInteraction {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t uiRefCount;
};

struct RefArray {
    RefrInteraction** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefrInteraction* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove_RefrInteraction(RefArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->base.size) {
        RefrInteraction** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefrInteraction** item = array->data + aiIndex;
        if (aiHowMany != 0) {
            for (uint64_t remaining = aiHowMany; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, aiIndex, aiIndex + aiHowMany, array->base.size - aiIndex - aiHowMany, 8);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_RefrInteraction

// @f4 0x1400b48f0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct ListNode
{
    void* item;      // 00
    ListNode* next;  // 08

    void BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(void (*a_func)(ListNode*, void*), void* a_context);
};

void ListNode::BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(void (*apDeallocateFn)(ListNode*, void*), void* apArg)
{
    while (next) {
        ListNode* node = next;
        ListNode* following = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(next, apArg);
        } else if (ListNode* doomed = next) {
            doomed->BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll(0, 0);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_ExtraFollowerSwimBreadcrumb_RemoveAll

// @f4 0x1400b49c0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_RemoveAll {

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_REF_ACTIVATE_DATA_scalar_deleting_dtor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_REF_ACTIVATE_DATA_RemoveAll(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (apDeallocateFn != NULL)
            apDeallocateFn(list->head, apArg);
        else if (list->head != NULL)
            BSSimpleList_REF_ACTIVATE_DATA_scalar_deleting_dtor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_RemoveAll

// @f4 0x1400b4a50  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_RunOncePackage_RemoveAll {

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_RunOncePackage_scalar_deleting_dtor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_RunOncePackage_RemoveAll(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (apDeallocateFn != NULL)
            apDeallocateFn(list->head, apArg);
        else if (list->head != NULL)
            BSSimpleList_RunOncePackage_scalar_deleting_dtor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_RunOncePackage_RemoveAll

// @f4 0x1400b4ae0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_Crime_RemoveAll {

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_Crime_scalar_deleting_dtor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_Crime_RemoveAll(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (apDeallocateFn != NULL)
            apDeallocateFn(list->head, apArg);
        else if (list->head != NULL)
            BSSimpleList_Crime_scalar_deleting_dtor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_Crime_RemoveAll

// @f4 0x1400b4b70  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESObjectREFR_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct ListNode
{
    void* item;      // 00
    ListNode* next;  // 08

    void BSSimpleList_TESObjectREFR_RemoveAll(void (*a_func)(ListNode*, void*), void* a_context);
};

void ListNode::BSSimpleList_TESObjectREFR_RemoveAll(void (*apDeallocateFn)(ListNode*, void*), void* apArg)
{
    while (next) {
        ListNode* node = next;
        ListNode* following = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(next, apArg);
        } else if (ListNode* doomed = next) {
            doomed->BSSimpleList_TESObjectREFR_RemoveAll(0, 0);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_TESObjectREFR_RemoveAll

// @f4 0x1400b4d00  bscore/BSTArray.inl:1076
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1400b4da0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_RemoveAt {
// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1400b4da0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<FACTION_RANK>);
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1400b4e40  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_ExtraLinkedRefChildren {
struct LinkedRefChild
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTArrayIterator
{
    explicit BSTArrayIterator(LinkedRefChild* p) : ptr(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    LinkedRefChild* ptr;
};

struct SmallArray
{
    uint32_t flags;
    uint32_t pad04;
    LinkedRefChild* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    LinkedRefChild* Data()
    {
        if (flags & 0x80000000)
            return (LinkedRefChild*)&heapData;
        return heapData;
    }
    BSTArrayIterator BSTArray_RemoveAt_ExtraLinkedRefChildren(BSTArrayIterator aWhere);
};

void BSTArray_Remove_ExtraLinkedRefChildren(SmallArray* self, uint32_t index, uint32_t count);

BSTArrayIterator SmallArray::BSTArray_RemoveAt_ExtraLinkedRefChildren(BSTArrayIterator aWhere)
{
    BSTArrayIterator where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    BSTArray_Remove_ExtraLinkedRefChildren(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator(0);
    return BSTArrayIterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_ExtraLinkedRefChildren

// @f4 0x1400b4ed0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_RefrInteraction {
// src: PC_PDB_2019 0x1400b4ed0
class RefrInteraction;
// src: PC_PDB_2019 0x1400b4ed0
struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer to an object.
// src: PC_PDB_2019 BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>
template <class T, class RefCount>
class BSTSmartPointer
{
public:
	T* pPtr;  // 00
};

// A position in an array whose elements may not be changed through it.
// src: PC_PDB_2019 BSTArrayConstIterator<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount> >
template <class T>
class BSTArrayConstIterator
{
public:
	BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
	BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}

	const T* pCurrent;  // 00
};

// The number of elements from one position to another.
template <class T>
inline ptrdiff_t operator-(BSTArrayConstIterator<T> aLeft, BSTArrayConstIterator<T> aRight)
{
	return aLeft.pCurrent - aRight.pCurrent;
}

// A position in an array.
// src: PC_PDB_2019 BSTArrayIterator<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount> >
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
	BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
	BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
};

// The engine's dynamic array: the allocator's block, then the element count.
// src: PC_PDB_2019 0x1400b4ed0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	typedef BSTArrayIterator<T> iterator;

	// src: PC_PDB_2019 0x1400b4800
	void Remove(uint32_t aiIndex, uint32_t aiHowMany);

	// The first element of the block.
	T* GetData() { return static_cast<T*>(this->data); }
	// The position of the first element.
	iterator begin() { return iterator(GetData()); }

	// Removes the element at a position and returns the position of the element that followed it, or an empty
	// position when the array is left with no elements.
	// src: PC_PDB_2019 0x1400b4ed0
	iterator RemoveAt(iterator aWhere)
	{
		uint32_t index = static_cast<uint32_t>(aWhere - begin());
		Remove(index, 1);
		if (this->size == 0)
			return iterator(0);
		return iterator(GetData() + index);
	}
};

template BSTArrayIterator<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> >
BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(
	BSTArrayIterator<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> > aWhere);
}   // namespace ns_BSTArray_RemoveAt_RefrInteraction

// @f4 0x1400b4f40  bscore/BSTArray.inl:1146
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_uint {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESFormPtrArray::BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(TESForm*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1400b4fa0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_RemoveFast {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSKeyword_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSKeywordPtrArray::BSTArray_BGSKeyword_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BGSKeyword*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1400b5000  bscore/BSTArray.inl:1121
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator EraseUnordered(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::EraseUnordered(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1400b5090  bscore/BSTArray.inl:1146
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveFast_uint {
struct ExtraPowerLinks_Element;  // ExtraPowerLinks::Element

// BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>
struct ExtraPowerLinks_ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void ExtraPowerLinks_ElementArray::BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 8  /* sizeof(ExtraPowerLinks::Element) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1400b50f0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
class TESFaction;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionRankArray;
typedef BSTArrayIterator<FACTION_RANK> FactionRankIterator;

template<>
// src: PC_PDB_2019 0x1400b50f0
FactionRankIterator FactionRankArray::RemoveFast(FactionRankIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(FACTION_RANK));
    --size;
    return FactionRankIterator(*this, index);
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1400b5180  bscore/BSTArray.inl:1146
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_RemoveFast_uint {
struct FACTION_RANK;  // FACTION_RANK

// BSTArray<FACTION_RANK, BSTArrayHeapAllocator>
struct FACTION_RANKArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_FACTION_RANK_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void FACTION_RANKArray::BSTArray_FACTION_RANK_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 16  /* sizeof(FACTION_RANK) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1400b51e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_uint {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void ExtraFollower_FollowerInfoArray::BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 8  /* sizeof(ExtraFollower::FollowerInfo) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1400b5240  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_ExtraLinkedRefChildren_LinkedRefChild_BSTSmallArrayHeapAllocator_16_BSTArrayIterator {
class ExtraLinkedRefChildren {
public:
    struct LinkedRefChild {
        BGSKeyword* keyword;
        unsigned childHandle;
    };
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16>> LinkArray;
typedef BSTArrayIterator<ExtraLinkedRefChildren::LinkedRefChild> LinkIterator;

template<>
// src: PC_PDB_2019 0x1400b5240
LinkIterator LinkArray::RemoveFast(LinkIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(ExtraLinkedRefChildren::LinkedRefChild));
    --size;
    return LinkIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_ExtraLinkedRefChildren_LinkedRefChild_BSTSmallArrayHeapAllocator_16_BSTArrayIterator

// @f4 0x1400b5300  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ExtraLinkedRefChildren_LinkedRefChild_BSTSmallArrayHeapAllocator_16_uint {
// A dynamic array with inline-or-heap storage: flags at 0 (bit 31 = inline),
// the block/inline storage at 0x08 and the shared size bookkeeping at 0x18.
struct InlineArray {
    uint32_t flags;     // 0x00
    uint32_t data04;    // 0x04
    void* data08;       // 0x08
    uint64_t data10;    // 0x10
    BSTArrayBase base;  // 0x18
};

void BSTArray_RemoveFast_ExtraLinkedRefChildren(InlineArray* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t size = self->base.size;
    uint32_t space = size - aiIndex - aiHowMany;
    uint32_t moved = (space < aiHowMany) ? space : aiHowMany;
    uint32_t tail = size - moved;

    void* items = (self->flags & 0x80000000u) ? (void*)&self->data08 : self->data08;
    self->base.MoveItems(items, aiIndex, tail, moved, 16);
    self->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ExtraLinkedRefChildren_LinkedRefChild_BSTSmallArrayHeapAllocator_16_uint

// @f4 0x1400b5360  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_RefrInteraction {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_BSTSmartPointer_RefrInteraction(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_RefrInteraction_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_RefrInteraction_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTSmartPointer_RefrInteraction(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_RefrInteraction

// @f4 0x1400b53d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_RefrInteraction_BSTSmartPointerIntrusiveRefCount_uint {
// Removes a_count smart pointers starting at a_start without keeping order: releases them, then fills the gap with
// the elements from the end of the array.

class NiRefObject
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

struct RefPointerArray
{
	void BSTArray_RemoveFast_BSTSmartPointer_RefrInteraction(uint32_t a_start, uint32_t a_count);

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void RefPointerArray::BSTArray_RemoveFast_BSTSmartPointer_RefrInteraction(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = base.size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiRefObject** entry = static_cast<NiRefObject**>(allocator.data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i) {
		NiRefObject* object = entry[i];
		if (object && _InterlockedDecrement(&object->refCount) == 0)
			object->DeleteThis(1);
	}
	base.MoveItems(allocator.data, aiIndex, base.size - moveCount, moveCount, sizeof(NiRefObject*));
	base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_RefrInteraction_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x1400b5490  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_REF_ACTIVATE_DATA_RemoveHead {
struct ListItem;

struct ListNode
{
    ListItem* item;
    ListNode* next;
};

typedef void (*DestroyListNode)(ListNode*, void*);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_REF_ACTIVATE_DATA_dtor(ListNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeListNode(ListNode* node)
{
    BSSimpleList_REF_ACTIVATE_DATA_dtor(node);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
}

void BSSimpleList_REF_ACTIVATE_DATA_RemoveHead(ListNode* head, DestroyListNode apDeallocateFn, void* apArg)
{
    ListNode* successor = head->next;
    if (successor)
    {
        head->next = successor->next;
        head->item = successor->item;
        successor->next = 0;
        if (apDeallocateFn)
            return apDeallocateFn(successor, apArg);

        return FreeListNode(successor);
    }

    head->item = 0;
}
}   // namespace ns_BSSimpleList_REF_ACTIVATE_DATA_RemoveHead

// @f4 0x1400b5510  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_RemoveHead_TESObjectREFR {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct ListNode
{
    uint32_t value;
    ListNode* next;
};

typedef void (*ReleaseNode)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, ReleaseNode releaseNode, void* context);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSSimpleList_RemoveHead(ListNode* head, ReleaseNode apDeallocateFn, void* apArg)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->value = next->value;
        next->next = 0;
        if (apDeallocateFn)
            return apDeallocateFn(next, apArg);

        BSSimpleList_RemoveAll(next, 0, 0);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, next, false);
    }

    head->value = 0;
}
}   // namespace ns_BSSimpleList_RemoveHead_TESObjectREFR

// @f4 0x1400b55a0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0xe00];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool abFreeMemory) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x1400b5620  shared/extradata/ExtraDataObjects.h:2674
namespace ns_ExtraLargeRefOwnerCells_RemoveOwner {
extern "C" {
extern BSSpinLock ExtraLargeRefOwnerCells_Lock;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
void RemoveFirstEqualFast_TESForm_BSTArrayHeapAllocator_TESForm(void* collection, void** entry);
}

// src: reasoned name
void UpdateCollectionUnderLock(void* owner, void* apOwner)
{
    BSSpinLock_Lock(&ExtraLargeRefOwnerCells_Lock, 0);
    RemoveFirstEqualFast_TESForm_BSTArrayHeapAllocator_TESForm(static_cast<uint8_t*>(owner) + 0x18, &apOwner);

    uint32_t count = ExtraLargeRefOwnerCells_Lock.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0) {
        ExtraLargeRefOwnerCells_Lock.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(
            (long*)&ExtraLargeRefOwnerCells_Lock.lockCount,
            static_cast<long>(remaining), static_cast<long>(count));
    } else {
        _InterlockedDecrement(
            (long*)&ExtraLargeRefOwnerCells_Lock.lockCount);
    }
}
}   // namespace ns_ExtraLargeRefOwnerCells_RemoveOwner

// @f4 0x1400b5680  game/magic/MagicCaster.h:89


extern "C" void MagicCaster_StartCharge(void* self);
// src: PC_PDB_2019 0x1400b5680
void MagicCaster::RequestCastImpl() { MagicCaster_StartCharge(this); }


// @f4 0x1400b5690  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Reserve {
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0xe00];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x10];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0xe00)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0xe08);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x70;
    return result;
}
}   // namespace ns_BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1400b5790  game/savegame/buffers/BGSSaveGameBuffer.h:83
namespace ns_BGSSaveGameBuffer_SaveData_char {
extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t capacity);
void BGSSaveGameBuffer_SaveDataEndian(void* buffer, const uint8_t* source, uint32_t count,
                   uint32_t itemSize, uint32_t growth);
}

// src: reasoned name
void BGSSaveGameBuffer_SaveData_char(BGSSaveGameBuffer* buffer, const uint8_t* apData, uint32_t auiSize,
                 uint32_t aiUnusuedMetaDataArg)
{
    if (auiSize == 1) {
        const uint8_t value = *apData;
        uint32_t& size = buffer->iBufferPosition;
        const uint32_t newSize = size + 1;
        if (newSize > buffer->iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
        }

        const uint32_t index = size;
        uint8_t* const data = *reinterpret_cast<uint8_t**>(reinterpret_cast<char*>(buffer) + 0x08);
        data[index] = value;
        size = newSize;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(buffer, apData, auiSize, 1, aiUnusuedMetaDataArg);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_char

// @f4 0x1400b5800  game/savegame/buffers/BGSSaveGameBuffer.h:85
namespace ns_BGSSaveGameBuffer_SaveData_short {
struct BGSSaveGameBuffer
{
    void* vtable;
    unsigned char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void SaveData(const uint16_t& source, uint32_t byteCount, uint32_t writeFlags);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t requiredCapacity);
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* buffer, const void* source, uint32_t byteCount,
                   uint32_t elementSize, uint32_t writeFlags);

void BGSSaveGameBuffer::SaveData(const uint16_t& apData, uint32_t auiSize, uint32_t aiUnusuedMetaDataArg)
{
    if (auiSize == sizeof(uint16_t))
    {
        const uint16_t value = apData;
        const uint32_t newSize = iBufferPosition + auiSize;
        if (newSize > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, newSize);
        memcpy(Buffer + iBufferPosition, &value, sizeof(value));
        iBufferPosition = newSize;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(this, &apData, auiSize, sizeof(uint16_t), aiUnusuedMetaDataArg);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_short

// @f4 0x1400b5880  shared/extradata/ExtraDataCell.h:121
namespace ns_ExtraEditorID_Set {
extern "C" {
    void* BSFixedString_ctor_char(void* p);
    void BSFixedString_operator_assign_2(void* self, void* v);
    void BSFixedString_dtor(void* p);
}
void ExtraEditorID_Set(char* self)
{
    void* local;
    void* v = BSFixedString_ctor_char(&local);
    BSFixedString_operator_assign_2(self + 0x18, v);
    BSFixedString_dtor(&local);
}
}   // namespace ns_ExtraEditorID_Set

// @f4 0x1400b58e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_float_BSTArrayHeapAllocator_SetAllocSize {
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void FloatArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 4  /* sizeof(float) */);
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1400b5920  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetAllocSize {
struct NiAVObject;  // NiAVObject
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiAVObjectPtrArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, sizeof(NiAVObject*));
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1400b5960  bscore/BSTArray.inl:451
namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetAllocSize {
struct ExtraFollower_FollowerInfo;  // ExtraFollower::FollowerInfo
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>
struct ExtraFollower_FollowerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void ExtraFollower_FollowerInfoArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(ExtraFollower::FollowerInfo) */);
}
}   // namespace ns_BSTArray_ExtraFollower_FollowerInfo_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1400b59a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetAllocSize {
struct SubgraphHandle;  // SubgraphHandle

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

// BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>
struct SubgraphHandleArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SubgraphHandleArraySmall16::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(SubgraphHandle) */);
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_SetAllocSize

// @f4 0x1400b59e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_bool_BSTArrayHeapAllocator_SetAllocSize {
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BoolArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 1  /* sizeof(bool) */);
}
}   // namespace ns_BSTArray_bool_BSTArrayHeapAllocator_SetAllocSize
