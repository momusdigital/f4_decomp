// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <functional>
#include <new>
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <type_traits>
#include <stdarg.h>
#include <stddef.h>
#include <emmintrin.h>
#include <algorithm>
#include <stdio.h>
#include <xutility>
#include "shared/ArrayCount.h"
#include "shared/DispatchView.h"
#include "shared/HashMap.h"
#include "shared/ListNode.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCounted.h"
#include "shared/RefCountedBlock.h"
#include "shared/RefStub.h"
#include "shared/Vector3.h"
#include "shared/RefCountedObject.h"
#include "shared/RefObject.h"
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"
#include "shared/BSTArrayIterator.h"
#include "shared/FixedString.h"
#include "shared/BSAnimationDBData.h"
#include "types/ScrapHeap.h"
#include "types/ImageSpaceEffectScalableAmbientObscuranceCS.h"
#include "enums/BSContainer.h"
#include "shared/BSSystemFile.h"

// @f4 0x140549c10
namespace ns_BSScrapArray_BSScript_Variable_dtor {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSScript_Variable_Cleanup(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_BSScript_Variable_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSScript_Variable_Cleanup(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSScrapArray_BSScript_Variable_dtor

// @f4 0x140549c70  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESQuestStageItem_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESQuestStageItem_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESQuestStageItem_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESQuestStageItem_dtor

// @f4 0x140549d90  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTriShape_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTriShape_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_dtor

// @f4 0x140549dc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_dtor

// @f4 0x140549df0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_float_TESObjectREFR {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_float_TESObjectREFR();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_float_TESObjectREFR()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_float_TESObjectREFR

// @f4 0x140549e20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

typedef void (*FUN_VTABLE_DTOR)(void*);

struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Element {
    RefCounted* ptr;
};

struct Array {
    uint64_t unk00;
    Element* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" void BSTArray_dtor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager(Array* self)
{
    Element* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                RefCounted* obj = p->ptr;
                if (obj != nullptr) {
                    RefCounted* inner = reinterpret_cast<RefCounted*>(
                        reinterpret_cast<uint8_t*>(obj) + 0x20);
                    long prev = _InterlockedExchangeAdd(&inner->refCount, -1);
                    if ((prev - 1) & 0x3ff) {
                    } else {
                        FUN_VTABLE_DTOR dtor =
                            reinterpret_cast<FUN_VTABLE_DTOR>(inner->vtable[1]);
                        dtor(inner);
                    }
                }
                ++p;
            }
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
}
}   // namespace ns_BSTArray_dtor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager

// @f4 0x140549ea0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESScriptFunctions_Console {
void BSTArray_Clear_TESScriptFunctions_Console(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_TESScriptFunctions_Console(void* apArg1)
{
    BSTArray_Clear_TESScriptFunctions_Console(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_TESScriptFunctions_Console

// @f4 0x140549ed0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_dtor {
struct ResourceValue
{
    uint32_t type;
    uintptr_t payload;
};

struct ResourceValueArray;
void BSScript_Variable_Cleanup(ResourceValue* value);
void BSScrapArrayAllocator_Deallocate(ResourceValueArray* array);
void BSTArrayBase_dtor(uint32_t* count);

struct ResourceValueArray
{
    void* scrapHeap;
    ResourceValue* entries;
    size_t capacity;
    uint32_t count;

    void BSTArray_BSScript_Variable_BSScrapArrayAllocator_dtor();
};

void ResourceValueArray::BSTArray_BSScript_Variable_BSScrapArrayAllocator_dtor()
{
    ResourceValue* cursor = entries;
    if (cursor)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSScript_Variable_Cleanup(cursor);
                ++cursor;
            }
            while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_dtor

// @f4 0x14054a010  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSInputEnableManager {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item { uint64_t pad00; void* str; uint64_t pad10; ~Item() { BSFixedString_dtor(&str); } };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSInputEnableManager

// @f4 0x14054a150  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiObjectNET {
struct ResourceKey;
struct ResourceValue;
struct ResourceEntry
{
    ResourceKey* key;
    ResourceValue* value;
    void* occupancy;

    void Clear()
    {
        if (occupancy)
        {
            ResourceValue* storedValue = value;
            ResourceKey* storedKey = key;
            BSTScatterTableKernel_NoOpFunctor_NiObjectNET(storedKey, storedValue);
            occupancy = 0;
        }
    }

    static void BSTScatterTableKernel_NoOpFunctor_NiObjectNET(ResourceKey* const& key, ResourceValue* const& value);
};

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t available;
    uint32_t nextFree;
    void* sentinel;
    void* allocator;
    ResourceEntry* entries;

    void ResetCounters()
    {
        capacity = 0;
        available = 0;
        nextFree = 0;
    }
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableBase_dtor_NiObjectNET(ResourceTable* table)
{
    ResourceEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            }
            while (remaining);
        }

        ResourceEntry* storage = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
        table->capacity = 0;
        table->available = 0;
        table->entries = 0;
        table->nextFree = 0;
    }
    else
    {
        table->ResetCounters();
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiObjectNET

// @f4 0x14054a210  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy {
extern "C" void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy(void* a, void* b);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Elem {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(Cls* self)
{
    void* rbx = self->unk20;
    if (rbx != nullptr) {
        uint32_t edi = self->unk04;
        if (edi != 0) {
            do {
                --edi;
                Elem* elem = static_cast<Elem*>(rbx);
                if (elem->unk08 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy(elem, elem);
                    elem->unk08 = nullptr;
                    BSFixedString_dtor(elem);
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
        void* blk = self->unk20;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, blk, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk20 = nullptr;
        self->unk0c = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
    self->unk0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x14054a460  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_PropertyGroupInfo {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSScript_PropertyGroupInfo_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_PropertyGroupInfo(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_PropertyGroupInfo_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_PropertyGroupInfo

// @f4 0x14054a4c0  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_dtor_uint {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor_uint();
};

void ObjectStub::BSTThreadScrapFunction_dtor_uint()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_dtor_uint

// @f4 0x14054a510  bscore/bstscrapfunction.h:95
struct ScriptCallable
{
    virtual void Copy();
    virtual void Move();
    virtual void Invoke();
    virtual const void* TargetType() const;
    virtual void Destroy(bool deallocate);
};

struct ScriptVisitor
{
    void* inlineStorage[3];
    ScriptCallable* callable;

    void Reset()
    {
        if (callable)
        {
            callable->Destroy(callable != reinterpret_cast<ScriptCallable*>(inlineStorage));
            callable = nullptr;
        }
    }

    ~ScriptVisitor()
    {
        Reset();
    }
};

void BSTThreadScrapFunction_void_cdecl_void_dtor(ScriptVisitor& visitor)
{
    visitor.Reset();
    visitor.~ScriptVisitor();
}

// @f4 0x14054a560  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_dtor();
};

void ObjectStub::BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_dtor

// @f4 0x14054a6f0  bsresource/bsresourceentry.h:148
extern "C" {
    void BSResource_EntryBase_dtor(void* param);
}


struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void BSResource_Entry_dtor_NiTexture(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    BSResource_EntryBase_dtor(self);
}

// @f4 0x14054a7a0
namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct BSFixedString
{
    ~BSFixedString();
};

struct IVirtualMachine
{
    virtual void unknown000(int value);
    long uiRefCount;
};

struct Object
{
    IVirtualMachine* refCounted;
    BSFixedString fixedString;
};

void std_Callable_base_SetPapyrusVarFunctor_0_dtor(Object* object)
{
    object->fixedString.~BSFixedString();
    IVirtualMachine* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->uiRefCount) == 0)
        refCounted->unknown000(1);
}
}   // namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_dtor

// @f4 0x14054a7e0
namespace ns_std_Callable_obj_SetPapyrusVarFunctor_0_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct BSFixedString
{
    ~BSFixedString();
};

struct IVirtualMachine
{
    virtual void unknown000(int value);
    long uiRefCount;
};

struct Object
{
    IVirtualMachine* refCounted;
    BSFixedString fixedString;
};

void std_Callable_obj_SetPapyrusVarFunctor_0_dtor(Object* object)
{
    object->fixedString.~BSFixedString();
    IVirtualMachine* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->uiRefCount) == 0)
        refCounted->unknown000(1);
}
}   // namespace ns_std_Callable_obj_SetPapyrusVarFunctor_0_dtor

// @f4 0x14054a870  VC/functional:516
namespace ns_std_Func_class_dtor_BSContainer_uint {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSContainer_uint(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSContainer_uint

// @f4 0x14054a8a0  VC/functional:515
namespace ns_std_Func_class_dtor_Interface3D {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_Interface3D(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_Interface3D

// @f4 0x14054a8d0  VC/functional:516
namespace ns_std_Func_class_dtor_char {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_char(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_char

// @f4 0x14054a900  VC/functional:514
namespace ns_std_Func_class_dtor_TESScriptFunctions_Console {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_TESScriptFunctions_Console(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_TESScriptFunctions_Console

// @f4 0x14054a930  VC/functional:515
namespace ns_std_Func_class_dtor_BSScrapArray {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSScrapArray(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSScrapArray

// @f4 0x14054aab0  VC/functional:239
namespace ns_std_Func_impl_dtor_SetPapyrusVarFunctor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* std_Func_impl_vftable_SetPapyrusVarFunctor;
extern "C" void* std_Func_base_vftable_BSContainer_ForEachResult;

struct IVirtualMachine {
    void** vtable;
    volatile long refCount;
};

struct std_Func_impl_dtor_SetPapyrusVarFunctor_Struct {
    void* vtable;
    IVirtualMachine* unk08;
    uint64_t unk10;
};

extern "C" void std_Func_impl_dtor_SetPapyrusVarFunctor(std_Func_impl_dtor_SetPapyrusVarFunctor_Struct* self)
{
    self->vtable = &std_Func_impl_vftable_SetPapyrusVarFunctor;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    IVirtualMachine* ref = self->unk08;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFunc)(IVirtualMachine*, int);
            ReleaseFunc func = reinterpret_cast<ReleaseFunc>(ref->vtable[0]);
            func(ref, 1);
        }
    }
    self->vtable = &std_Func_base_vftable_BSContainer_ForEachResult;
}
}   // namespace ns_std_Func_impl_dtor_SetPapyrusVarFunctor

// @f4 0x14054ab00  VC/sstream:76
extern "C" {
    void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Tidy(void* self);
    void* imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ[];
}

extern "C" {
    void* std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_vftable[];
}

void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_dtor(void* self) {
    *(void**)self = std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_vftable;
    std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Tidy(self);
    void (*ctor)(void*) = (void (*)(void*))imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ[0];
    ctor(self);
}

// @f4 0x14054ab30  VC/sstream:643
namespace ns_std_basic_stringstream_char_std_char_traits_char_std_allocator_char_dtor {
extern "C" void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Tidy(void* self);
extern "C" void* std_basic_stringstream_vftable;
extern "C" void* std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_vftable;
extern "C" void (*imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ)(void*);
extern "C" void (*imp_1_basic_iostream_DU_char_traits_D_std_std_UEAA_XZ)(void*);

extern "C" void std_basic_stringstream_char_std_char_traits_char_std_allocator_char_dtor(void* self)
{
    uint8_t* rdi = static_cast<uint8_t*>(self);
    uint8_t* rcx = rdi - 0x80;
    void* rax = *reinterpret_cast<void**>(rdi - 0x98);
    int32_t off = *reinterpret_cast<int32_t*>(static_cast<uint8_t*>(rax) + 4);
    *reinterpret_cast<void**>(rcx + off - 0x18) = &std_basic_stringstream_vftable;
    void* rax2 = *reinterpret_cast<void**>(rcx - 0x18);
    int32_t off2 = *reinterpret_cast<int32_t*>(static_cast<uint8_t*>(rax2) + 4);
    *reinterpret_cast<int32_t*>(rcx + off2 - 0x1c) = off2 - 0x98;
    *reinterpret_cast<void**>(rcx) = &std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_vftable;
    std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Tidy(rcx);
    imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ(rdi - 0x80);
    imp_1_basic_iostream_DU_char_traits_D_std_std_UEAA_XZ(rdi - 0x78);
}
}   // namespace ns_std_basic_stringstream_char_std_char_traits_char_std_allocator_char_dtor

// @f4 0x14054aba0  VC/functional:637
namespace ns_std_function_BSContainer_ForEachResult_cdecl_unsigned_int_float_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_BSContainer_ForEachResult_cdecl_unsigned_int_float_dtor();
};

void ObjectStub::std_function_BSContainer_ForEachResult_cdecl_unsigned_int_float_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_unsigned_int_float_dtor

// @f4 0x14054abf0  VC/functional:637
namespace ns_std_function_void_cdecl_Interface3D_Renderer_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_Interface3D_Renderer_dtor();
};

void ObjectStub::std_function_void_cdecl_Interface3D_Renderer_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_Interface3D_Renderer_dtor

// @f4 0x14054ac40  VC/functional:637
namespace ns_std_function_void_cdecl_char_char_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_char_char_dtor();
};

void ObjectStub::std_function_void_cdecl_char_char_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_char_char_dtor

// @f4 0x14054ac90  VC/functional:637
namespace ns_std_function_void_cdecl_void_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void ReleaseStored();
};

void ObjectStub::ReleaseStored()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_void_dtor

// @f4 0x14054ace0  VC/functional:637
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_bool_cdecl_BSScrapArray_BSScript_Variable_dtor();
};

void ObjectStub::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_dtor

// @f4 0x14054ad80  bsmain/BSStream.h:132
namespace ns_BSStream_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct BSStream
{
	void** pVtable;
	char pad08[0x6f8];
	NiRefObject* spNodeReferences;
};
extern void* BSStream_vftable[];
void BSStream_KillObjectRefMap(BSStream* apThis);
void NiStream_dtor(BSStream* apThis);

void BSStream_dtor(BSStream* apThis)
{
	apThis->pVtable = BSStream_vftable;
	BSStream_KillObjectRefMap(apThis);
	if (NiRefObject* p700 = apThis->spNodeReferences)
	{
		if (_InterlockedDecrement(&p700->m_uiRefCount) == 0)
			p700->DeleteThis();
	}
	NiStream_dtor(apThis);
}
}   // namespace ns_BSStream_dtor

// @f4 0x14054aeb0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1712
namespace ns_OutputInfoStream_dtor {
struct BSSystemFile
{
    uint32_t uiFlags;
    void* hFile;
};

struct OutputInfoStream
{
    const void* dispatch;
    size_t position;
    char buffer[512];
    BSSystemFile file;
    uint32_t pendingBytes;

    void OutputInfoStream_dtor();
};

extern const void* const OutputInfoStream_vftable[];
uint32_t BSSystemFile_DoWrite(BSSystemFile* file, const void* data, size_t size, size_t& written);
void BSSystemFile_dtor(BSSystemFile* file);
void NiBinaryStream_dtor(OutputInfoStream* stream);

void OutputInfoStream::OutputInfoStream_dtor()
{
    dispatch = OutputInfoStream_vftable;
    if (pendingBytes)
    {
        size_t written = 0;
        const uint32_t result = BSSystemFile_DoWrite(&file, buffer, pendingBytes, written);
        const uint32_t fileMode = 0x80000000;
        file.uiFlags = (file.uiFlags & fileMode) | result;
        pendingBytes = 0;
    }

    BSSystemFile_dtor(&file);
    NiBinaryStream_dtor(this);
}
}   // namespace ns_OutputInfoStream_dtor

// @f4 0x14054af30
namespace ns_PrintPapyrusObjectsOnAliasToConsole_dtor {
// src: PC_PDB_2019 0x14054af30 IAliasFunctor::~IAliasFunctor
extern uint8_t TESObjectREFRDef_IAliasFunctor_vftable[];

struct Ref
{
    void** vtbl;            // 0
    volatile long refCount; // 8
};
struct FnImpl
{
    void** vtbl;
};
struct FuncHolder
{
    uint8_t buf[0x18];   // 0x08
    FnImpl* impl;        // 0x20
};
struct Functor
{
    void** vptr;         // 0x00
    FuncHolder fn;       // 0x08
    Ref* ref;            // 0x28
    ~Functor();
};

Functor::~Functor()
{
    Ref* r = ref;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        ((void(*)(Ref*, int))r->vtbl[0])(r, 1);
    FuncHolder* f = &fn;
    FnImpl* p = f->impl;
    void** v = p ? p->vtbl : nullptr;
    if (p)
    {
        bool heap = (p != (FnImpl*)f);
        ((void(*)(FnImpl*, bool))v[4])(p, heap);
        f->impl = nullptr;
    }
    p = f->impl;
    if (p)
    {
        void** v2 = p->vtbl;
        bool heap = (p != (FnImpl*)f);
        ((void(*)(FnImpl*, bool))v2[4])(p, heap);
        f->impl = nullptr;
    }
    vptr = (void**)TESObjectREFRDef_IAliasFunctor_vftable;
}
}   // namespace ns_PrintPapyrusObjectsOnAliasToConsole_dtor

// @f4 0x14054b060
namespace ns_BSScript_PropertyTypeInfo_dtor {
extern "C" void BSFixedString_dtor(void* self);

struct PropertyTypeInfo {
    uint8_t unk00[8];
    uint8_t unk08[0x18];
    void* kGetFunction;
    void* kSetFunction;
    uint8_t unk30[8];
    uint8_t unk38[8];
};

extern "C" void BSScript_PropertyTypeInfo_dtor(PropertyTypeInfo* self)
{
    BSFixedString_dtor(&self->unk38);
    void* p28 = self->kSetFunction;
    if (p28 != nullptr) {
        RefCounted* rc = static_cast<RefCounted*>(p28);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    void* p20 = self->kGetFunction;
    if (p20 != nullptr) {
        RefCounted* rc = static_cast<RefCounted*>(p20);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    BSFixedString_dtor(&self->unk08);
    BSFixedString_dtor(self);
}
}   // namespace ns_BSScript_PropertyTypeInfo_dtor

// @f4 0x14054b0e0
namespace ns_SetPapyrusVarFunctor_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct BSFixedString
{
    ~BSFixedString();
};

struct IVirtualMachine
{
    virtual void unknown000(int value);
    long uiRefCount;
};

struct SetPapyrusVarFunctor
{
    IVirtualMachine* pvm;
    BSFixedString strVar;
};

void SetPapyrusVarFunctor_dtor(SetPapyrusVarFunctor* object)
{
    object->strVar.~BSFixedString();
    IVirtualMachine* refCounted = object->pvm;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->uiRefCount) == 0)
        refCounted->unknown000(1);
}
}   // namespace ns_SetPapyrusVarFunctor_dtor

// @f4 0x14054b120  VC/IStream:94
namespace ns_std_basic_istream_Sentry_base_dtor {
extern "C" __declspec(dllimport) void* __cdecl imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(void* self);

struct std_basic_istream_Sentry_base_dtor_Struct {
    void* unk00;
};

extern "C" void std_basic_istream_Sentry_base_dtor(std_basic_istream_Sentry_base_dtor_Struct* self)
{
    void* p = self->unk00;
    void* vtable = *reinterpret_cast<void**>(p);
    int32_t offset = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    void* obj = reinterpret_cast<uint8_t*>(p) + offset;
    void* result = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(obj);
    if (result != nullptr) {
        void* p2 = self->unk00;
        void* vtable2 = *reinterpret_cast<void**>(p2);
        int32_t offset2 = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable2) + 4);
        void* obj2 = reinterpret_cast<uint8_t*>(p2) + offset2;
        void* result2 = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(obj2);
        void* vtable3 = *reinterpret_cast<void**>(result2);
        typedef void (*Func)(void*);
        Func func = *reinterpret_cast<Func*>(reinterpret_cast<uint8_t*>(vtable3) + 0x10);
        func(result2);
    }
}
}   // namespace ns_std_basic_istream_Sentry_base_dtor

// @f4 0x14054b170
namespace ns_std_basic_istream_sentry_dtor {
extern "C" __declspec(dllimport) void* __cdecl imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(void* self);

struct std_basic_istream_Sentry_base_dtor_Struct {
    void* unk00;
};

extern "C" void std_basic_istream_sentry_dtor(std_basic_istream_Sentry_base_dtor_Struct* self)
{
    void* p = self->unk00;
    void* vtable = *reinterpret_cast<void**>(p);
    int32_t offset = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    void* obj = reinterpret_cast<uint8_t*>(p) + offset;
    void* result = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(obj);
    if (result != nullptr) {
        void* p2 = self->unk00;
        void* vtable2 = *reinterpret_cast<void**>(p2);
        int32_t offset2 = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable2) + 4);
        void* obj2 = reinterpret_cast<uint8_t*>(p2) + offset2;
        void* result2 = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(obj2);
        void* vtable3 = *reinterpret_cast<void**>(result2);
        typedef void (*Func)(void*);
        Func func = *reinterpret_cast<Func*>(reinterpret_cast<uint8_t*>(vtable3) + 0x10);
        func(result2);
    }
}
}   // namespace ns_std_basic_istream_sentry_dtor

// @f4 0x14054b1c0  bscore/bsstring.h:968
namespace ns_BSStaticStringT_1024_operator_assign {
void BSStringT_char_1024_FixedLengthMemoryManagementPol_Set(void*, void*, int);

void* BSStaticStringT_1024_operator_assign(void* apArg1, void* apString)
{
    BSStringT_char_1024_FixedLengthMemoryManagementPol_Set(apArg1, apString, 0);
    return apArg1;
}
}   // namespace ns_BSStaticStringT_1024_operator_assign

// @f4 0x14054b200  bssystem/BSTSmartPointer.h:194
// BSTSmartPointer_operator_assign_BSScript_IFunction_TESScriptFunctions_Console: smart pointer assignment. Takes a reference to the new object and releases the
// old one, deleting it with the last reference.


struct RefCountedPtr
{
    RefCountedPtr& BSTSmartPointer_operator_assign_BSScript_IFunction_TESScriptFunctions_Console(const RefCountedPtr& a_rhs);

    RefCountedObject* object;
};

RefCountedPtr& RefCountedPtr::BSTSmartPointer_operator_assign_BSScript_IFunction_TESScriptFunctions_Console(const RefCountedPtr& a_rhs)
{
    RefCountedObject* newObject = a_rhs.object;
    RefCountedObject* oldObject = object;
    if (newObject != oldObject) {
        if (newObject) {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0) {
            delete oldObject;
        }
    }
    return *this;
}

// @f4 0x14054b260  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console {
class ScrapHeap;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. A heap object with an intrusive reference count at +0.
class SharedBlock {
public:
    void BSScript_PropertyGroupInfo_dtor();  // tears the object down before its memory is freed

    volatile long refCount;  // 00
};

// src: modding community (BSTSmartPointer with an intrusive count: assignment takes the new reference first)
class SharedBlockPtr {
public:
    SharedBlockPtr& BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(const SharedBlockPtr& other);

    SharedBlock* object;  // 00
};

// Points at other's object: takes its reference, then drops the old one, destroying and freeing it when it was
// the last.
SharedBlockPtr& SharedBlockPtr::BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(const SharedBlockPtr& aRhs)
{
    SharedBlock* incoming = aRhs.object;
    SharedBlock* old = object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        object = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->BSScript_PropertyGroupInfo_dtor();
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console

// @f4 0x14054b2e0  bsmain/Setting.h:1052
namespace ns_SettingT_INIPrefSettingCollection_operator_assign_int {
struct Object
{
    uint64_t pad;
    uint32_t value;         // 0x08
};

void SettingHandlerMap_SettingUpdated(Object* self, uint32_t value) throw();

Object* SettingT_INIPrefSettingCollection_operator_assign_int(Object* self, uint32_t aiValue)
{
    self->value = aiValue;
    SettingHandlerMap_SettingUpdated(self, aiValue);
    return self;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_operator_assign_int

// @f4 0x14054b300  bsmain/Setting.h:1058
namespace ns_SettingT_INIPrefSettingCollection_operator_assign_float {
struct FloatHolder {
    void* unk00;
    float value;
};

void SettingHandlerMap_SettingUpdated(FloatHolder* self);

FloatHolder* SettingT_INIPrefSettingCollection_operator_assign_float(FloatHolder* self, float afValue)
{
    self->value = afValue;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_operator_assign_float

// @f4 0x14054b320  bsmain/Setting.h:1061
namespace ns_SettingT_INIPrefSettingCollection_operator_assign_bool {
struct FloatHolder;

struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};
void SettingHandlerMap_SettingUpdated(FloatHolder*);

FlaggedObject* SettingT_INIPrefSettingCollection_operator_assign_bool(FlaggedObject* self, bool abValue)
{
    self->flag = (uint8_t)abValue;
    SettingHandlerMap_SettingUpdated((FloatHolder*)self);
    return self;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_operator_assign_bool

// @f4 0x14054b350  bsscript/BSScriptPropertyTypeInfo.h:86
// Stand-in for BSFixedString; its assignment operator is BSFixedString_operator_assign.
class BSFixedString_operator_assign_
{
public:
    BSFixedString_operator_assign_& operator=(const BSFixedString_operator_assign_& other);

    const char* data;
};


struct Settings
{
    BSFixedString_operator_assign_ name;       // 0x00
    BSFixedString_operator_assign_ group;      // 0x08
    uint64_t value;                         // 0x10
    uint32_t flags;                         // 0x18
    uint32_t pad1c;
    RefObject* first;             // 0x20
    RefObject* second;            // 0x28
    uint32_t extraA;                        // 0x30
    uint32_t extraB;                        // 0x34
    BSFixedString_operator_assign_ tail;       // 0x38

    Settings& BSScript_PropertyTypeInfo_operator_assign(const Settings& other);
};

static void Assign(RefObject*& dst, RefObject* src)
{
    RefObject* old = dst;
    if (src != old)
    {
        if (src)
            _InterlockedIncrement(&src->refCount);
        dst = src;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
    }
}

Settings& Settings::BSScript_PropertyTypeInfo_operator_assign(const Settings& other)
{
    name = other.name;
    group = other.group;
    value = other.value;
    flags = other.flags;
    Assign(first, other.first);
    Assign(second, other.second);
    extraA = other.extraA;
    extraB = other.extraB;
    tail = other.tail;
    return *this;
}

// @f4 0x14054b440  bsscript/BSScriptVariable.h:63
namespace ns_BSScript_Variable_operator_assign {
void BSScript_Variable_Assign(void* apThis);

void* BSScript_Variable_operator_assign(void* apThis)
{
	BSScript_Variable_Assign(apThis);
	return apThis;
}
}   // namespace ns_BSScript_Variable_operator_assign

// @f4 0x14054b6d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1716
namespace ns_OutputInfoStream_operator_cast_bool {
// The system file handle an OutputInfoStream writes through. Its low 30 bits hold the last error code.
struct BSSystemFile {
    uint32_t errorCode : 30;
    uint32_t unk30 : 1;
    uint32_t unk31 : 1;
};


// src: RTTI .?AVOutputInfoStream@?A0xca8c400b@@ (base NiBinaryStream); slot 1 of its vtable is
// NiBinaryStream's "operator bool() const", the stream-is-usable test.
class OutputInfoStream : public NiBinaryStream {
public:
    virtual bool OutputInfoStream_operator_cast_bool() const;

    char buffer[0x200];   // 010 pending bytes, flushed when full
    BSSystemFile file;    // 210
    uint32_t bufferUsed;  // 220
};

// The stream is usable while its file reports no error.
bool OutputInfoStream::OutputInfoStream_operator_cast_bool() const
{
    return file.errorCode == 0;
}
}   // namespace ns_OutputInfoStream_operator_cast_bool

// @f4 0x14054b6e0  VC/IStream:118
// Reasoned: 0 when the flag at 0x08 is set, -1 otherwise.
struct std_basic_istream_sentry_operator_int_std_Bool_struct_ptr64_Object
{
    int32_t std_basic_istream_sentry_operator_int_std_Bool_struct_ptr64() const;

    uint64_t unk00;
    bool     flag; // 0x08
};

int32_t std_basic_istream_sentry_operator_int_std_Bool_struct_ptr64_Object::std_basic_istream_sentry_operator_int_std_Bool_struct_ptr64() const
{
    return flag ? 0 : -1;
}

// @f4 0x14054b6f0  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_ActiveEffect {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_ActiveEffect(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_ActiveEffect

// @f4 0x14054b700  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_IFunction {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_IFunction(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_IFunction

// @f4 0x14054b710  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_MovementControllerNPC {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_MovementControllerNPC(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_MovementControllerNPC

// @f4 0x14054b720  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_Object {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_Object(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_Object

// @f4 0x14054b730  bssystem/BSTSmartPointer.h:255
namespace ns_BSTSmartPointer_operator_arrow_PropertyGroupInfo {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_operator_arrow_PropertyGroupInfo(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_operator_arrow_PropertyGroupInfo

// @f4 0x14054b740  gamebryo/corelibs/nimain/nismartpointer.h:137
namespace ns_NiPointer_ActorKnowledge_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_ActorKnowledge_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_ActorKnowledge_operator_arrow

// @f4 0x14054b750  gamebryo/corelibs/nimain/nismartpointer.h:137
namespace ns_NiPointer_BSFaceGenModel_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSFaceGenModel_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSFaceGenModel_operator_arrow

// @f4 0x14054b760  gamebryo/corelibs/nimain/nismartpointer.h:137
namespace ns_NiPointer_BSFaceGenPendingHeadData_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSFaceGenPendingHeadData_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSFaceGenPendingHeadData_operator_arrow

// @f4 0x14054b770  gamebryo/corelibs/nimain/nismartpointer.h:137
namespace ns_NiPointer_BSFaceGenModelMap_Entry_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSFaceGenModelMap_Entry_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSFaceGenModelMap_Entry_operator_arrow

// @f4 0x14054b780  bsresource/BSResourceEntryDB.h:383
namespace ns_BSResource_RHandleType_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSResource_RHandleType_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_BSResource_RHandleType_operator_arrow

// @f4 0x14054b790  VC/Memory:1408
namespace ns_std_unique_ptr_ConsoleData_std_default_delete_ConsoleData_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_unique_ptr_ConsoleData_std_default_delete_ConsoleData_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_std_unique_ptr_ConsoleData_std_default_delete_ConsoleData_operator_arrow

// @f4 0x14054b7a0  bscore/BSTArray.inl:1602
namespace ns_BSTArrayConstIterator_TESQuestTarget_REF_DATA_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_TESQuestTarget_REF_DATA_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayConstIterator_TESQuestTarget_REF_DATA_operator_mul

// @f4 0x14054b7b0  bscore/BSTArray.inl:1602
namespace ns_BSTArrayConstIterator_BSScript_Variable_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_BSScript_Variable_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayConstIterator_BSScript_Variable_operator_mul

// @f4 0x14054b7c0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_BGSLocation_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_BGSLocation_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_BGSLocation_operator_mul

// @f4 0x14054b7d0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_TESQuestTarget_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_TESQuestTarget_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_TESQuestTarget_operator_mul

// @f4 0x14054b7e0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_operator_mul_BSTTuple {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_operator_mul_BSTTuple(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_operator_mul_BSTTuple

// @f4 0x14054b7f0  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_operator_mul_ActiveEffect {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_operator_mul_ActiveEffect(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_operator_mul_ActiveEffect

// @f4 0x14054b800  bscore/BSTArray.inl:1707
namespace ns_BSTArrayIterator_operator_mul_BSScript {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_operator_mul_BSScript(Owner* p) { return p->value; }
}   // namespace ns_BSTArrayIterator_operator_mul_BSScript

// @f4 0x14054b810  VC/Memory:1403
namespace ns_std_unique_ptr_ConsoleData_std_default_delete_ConsoleData_operator_mul {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_unique_ptr_ConsoleData_std_default_delete_ConsoleData_operator_mul(Owner* p) { return p->value; }
}   // namespace ns_std_unique_ptr_ConsoleData_std_default_delete_ConsoleData_operator_mul

// @f4 0x14054b820  gamebryo/corelibs/nimain/NiColor.inl:97
Vector3* operator_mul_NiColor(Vector3* object, float scale, const Vector3* source)
{
    *object = *source;
    object->x *= scale;
    object->y *= scale;
    object->z *= scale;
    return object;
}

// @f4 0x14054b860  gamebryo/corelibs/nimain/NiColor.inl:56
Vector3* NiColor_operator_mul(const Vector3& source, Vector3* result, float scale)
{
    *result = source;
    result->x *= scale;
    result->y *= scale;
    result->z *= scale;
    return result;
}

// @f4 0x14054b8a0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_TESQuestTarget_REF_DATA_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_TESQuestTarget_REF_DATA_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_TESQuestTarget_REF_DATA_operator_inc

// @f4 0x14054b8b0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_BSScript_Variable_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayConstIterator_BSScript_Variable_operator_inc(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace ns_BSTArrayConstIterator_BSScript_Variable_operator_inc

// @f4 0x14054b8c0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BGSLocation_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BGSLocation_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BGSLocation_operator_inc

// @f4 0x14054b8d0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_TESQuestTarget_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_TESQuestTarget_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_TESQuestTarget_operator_inc

// @f4 0x14054b8e0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_operator_inc_BSTTuple {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_operator_inc_BSTTuple(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace ns_BSTArrayIterator_operator_inc_BSTTuple

// @f4 0x14054b8f0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_operator_inc_ActiveEffect {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_operator_inc_ActiveEffect(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_operator_inc_ActiveEffect

// @f4 0x14054b900  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_operator_inc_BSScript {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_operator_inc_BSScript(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_operator_inc_BSScript

// @f4 0x14054b910  bscore/BSTScatterTable.h:829
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_TESQuest {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_operator_inc_TESQuest(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_TESQuest

// @f4 0x14054b930  bscore/BSTScatterTable.h:829
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_TESForm {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_operator_inc_TESForm(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_TESForm

// @f4 0x14054b950  bscore/BSTScatterTable.h:829
// One entry in the stride-0x18 table walked by this iterator.
struct BSTScatterTableBase_ConstIterator_operator_inc_NiPointer_Entry {
    char reserved[0x10];
    void* target;
};

// Iterator holding a cursor and the end of the table.
struct BSTScatterTableBase_ConstIterator_operator_inc_NiPointer_Iter {
    BSTScatterTableBase_ConstIterator_operator_inc_NiPointer_Entry* current;
    BSTScatterTableBase_ConstIterator_operator_inc_NiPointer_Entry* end;
};

// Advances the cursor one entry at a time, skipping entries whose target
// pointer is null, and returns the iterator.
BSTScatterTableBase_ConstIterator_operator_inc_NiPointer_Iter* BSTScatterTableBase_ConstIterator_operator_inc_NiPointer(BSTScatterTableBase_ConstIterator_operator_inc_NiPointer_Iter* self) {
    BSTScatterTableBase_ConstIterator_operator_inc_NiPointer_Entry* end = self->end;
    do {
        ++self->current;
    } while (self->current < end && self->current->target == nullptr);
    return self;
}

// @f4 0x14054b970  bscore/BSTScatterTable.h:829
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_uint64 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_operator_inc_uint64(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_uint64

// @f4 0x14054b990  gamebryo/corelibs/nimain/NiColor.inl:74
// src: RTTI
class NiPoint3
{
public:

    NiPoint3 NiColor_operator_div(float divisor) const;

    float x;
    float y;
    float z;
};

// Division by a scalar: a copy scaled by the reciprocal.
NiPoint3 NiPoint3::NiColor_operator_div(float divisor) const
{
    NiPoint3 result(*this);
    float scale = 1.0f / divisor;
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    return result;
}

// @f4 0x14054b9e0  bscore/bsttuple.h:128
int TupleUtils_FirstObjectSortingFunctor_operator_call(void* object, const float& left, const float& right)
{
    int result = 0;
    if (left > right)
        return 1;
    if (right > left)
        result = -1;
    return result;
}

// @f4 0x14054ba00  bscore/bsttuple.h:265
struct Record
{
    unsigned int field00;
    unsigned int value;
};

// src: reasoned - compares the record's value with the supplied value.
bool RecordValueEquals(const void*, const Record* record, const unsigned int* value)
{
    return *value == record->value;
}

// @f4 0x14054ba10  VC/functional:514
namespace ns_std_Func_class_operator_call_TESScriptFunctions_Console {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_TESScriptFunctions_Console(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_TESScriptFunctions_Console

// @f4 0x14054ba70  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:11083
namespace ns_AddSpellFunctor_operator_call {
struct SpellItem;
struct ObjectRegistry;

typedef uint32_t (*ObjectKindQuery)(SpellItem* object);

struct ObjectDispatch
{
    const ObjectKindQuery& GetKind() const
    {
        enum { KindSlot = 103 };
        return reinterpret_cast<const ObjectKindQuery*>(this)[KindSlot];
    }
};

struct SpellItem
{
    const ObjectDispatch* dispatch;
};

struct CountingVisitor
{
    uint32_t count;
};

extern ObjectRegistry* pPlayer_2;
bool Actor_AddSpell(ObjectRegistry* registry, SpellItem* object);

uint32_t AddSpellFunctor_operator_call(CountingVisitor* visitor, SpellItem* apForm)
{
    uint32_t kind = apForm->dispatch->GetKind()(apForm);
    if ((kind & ~3u) == 0 && kind != 1)
    {
        if (Actor_AddSpell(pPlayer_2, apForm))
        {
            ++visitor->count;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AddSpellFunctor_operator_call

// @f4 0x14054bad0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:5616
extern "C" {
    void ActorKnowledge_ClearDetectionState(void* param);
}

int32_t ClearDetectionStateFunctor_operator_call(void* param_rdi, void* param_rsi, void** param_r8)
{
    ActorKnowledge_ClearDetectionState(*param_r8);
    return 1;
}

// @f4 0x14054bbd0  shared/formcomponents/TESForm.h:323
namespace ns_TESForm_FormSortFunc_operator_call {
struct FORM_ENUM_STRING
{
    int formID;
    const char* formString;
    unsigned int formCode;
};

extern FORM_ENUM_STRING formEnumString[];

class TESFileArray;
class TESForm
{
public:
    struct FormSortFunc
    {
        int operator()(const TESForm* ap1, const TESForm* ap2) const;
    };

    virtual void slot00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;
    virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
    virtual const char* GetFormEditorID() const = 0;

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 0x14054bbd0
int TESForm::FormSortFunc::operator()(const TESForm* ap1, const TESForm* ap2) const
{
    int iRet = 0;
    if (ap1 && ap2) {
        unsigned int type1 = formEnumString[ap1->cFormType].formCode;
        unsigned int type2 = formEnumString[ap2->cFormType].formCode;
        if (type1 == type2) {
            int cmp = _stricmp(ap1->GetFormEditorID(), ap2->GetFormEditorID());
            if (cmp == 0) {
                if (ap1->iFormID != ap2->iFormID) {
                    return ap1->iFormID > ap2->iFormID ? 1 : -1;
                }
            }
            return cmp;
        }
        return type1 > type2 ? 1 : -1;
    } else if (ap1) {
        return 1;
    } else if (ap2) {
        iRet = -1;
    }
    return iRet;
}
}   // namespace ns_TESForm_FormSortFunc_operator_call

// @f4 0x14054bca0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:9065
namespace ns_OutputFaceGenModelsToFile_operator_call {
extern const char str_3u_s[];


struct ModelDetail
{
    uint64_t unk00;
    int count;
};

namespace BSFaceGenModelMap
{
struct Entry
{
    uint8_t unk00[0x10];
    ModelDetail* detail;
};
}

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};


int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace anonymous_namespace
{
struct OutputFaceGenModelsToFile
{
    char buffer[0x208];
    NiBinaryStream* pStream;

    BSContainer::ForEachResult operator()(const BSFixedString& aName, const NiPointer<BSFaceGenModelMap::Entry>& aspEntry);
};
}

// src: PC_PDB_2019 0x14054bca0
BSContainer::ForEachResult anonymous_namespace::OutputFaceGenModelsToFile::operator()(const BSFixedString& aName, const NiPointer<BSFaceGenModelMap::Entry>& aspEntry)
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    if (pStream)
    {
        if (aspEntry.m_pObject)
        {
            const char* name = aName.QString();
            FormatTextBuffer(buffer, sizeof(buffer), str_3u_s, aspEntry.m_pObject->detail->count - 1, name);
            pStream->PutS(buffer);
        }
        eResult = BSContainer::kContinue;
    }
    return eResult;
}
}   // namespace ns_OutputFaceGenModelsToFile_operator_call

// @f4 0x14054c120  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:6229
namespace ns_ShowGlobalHelp_operator_call {
struct Setting;
struct SettingDispatch
{
    const void* inheritedFormMethods[58];
    const char* (*GetName)(Setting* setting);
};

struct Setting
{
    const SettingDispatch* dispatch;
    void* owner;
    uint32_t formFlags;
    uint32_t formId;
    const char* editorId;
    const char* displayName;
    void* valueSource;
    float value;
};

struct SettingFilter
{
    const char* name;
};

struct Console;
extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
const char* BSstristr_BGSModelMaterialSwap(const char* name, const char* filter);
void ConsoleLog_PrintLine(Console* console, const char* format, ...);

uint32_t ShowGlobalHelp_operator_call(const SettingFilter* filter, Setting* apForm)
{
    const char* nameFilter = filter->name;
    if (nameFilter && BSstristr_BGSModelMaterialSwap(apForm->dispatch->GetName(apForm), nameFilter))
    {
        Console* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        const double value = apForm->value;
        const char* name = apForm->dispatch->GetName(apForm);
        ConsoleLog_PrintLine(console, "%s = %0.2f", name, value);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ShowGlobalHelp_operator_call

// @f4 0x14054c1a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:9523
namespace ns_ShowQuestTargetsFunctor_operator_call {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;      // the console log singleton

// src: PC_PDB_2019 (ConsoleLog::PrintLine 0x141262e90)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
    // src: reasoned name (the singleton accessor; the caller reads the pointer before evaluating the arguments)
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }
};

extern const char str_Current_quest_s[];     // the quest line format (takes the editor ID)
extern const char str_u_current_targets[];     // the target count line format

// src: PC_PDB_2019 (TESQuest : BGSStoryManagerTreeForm : TESForm; only the form's virtuals are used here)
class TESQuest : public TESForm
{
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: reasoned layout (a quest target's own target list at 0x20)
class TESQuestTarget
{
public:
    char unk00[0x20];
    BSTArray<TESQuestTarget*> SubTargetsA;   // 0x20
};

// src: PC_PDB_2019 (QuestTargetArray : BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>, 0x20)
class QuestTargetArray : public BSTArray<TESQuestTarget*>
{
public:
    unsigned __int64 uiNextRepath;   // 0x18
};

// src: PC_PDB_2019 (<lambda_f10b88618cc2265bb8643bf0b2249100>, TESScriptFunctions_Console.cpp: prints one target and
// counts it; its operator() is out of line at 0x1405353a0)
struct lambda_f10b88618cc2265bb8643bf0b2249100
{
    explicit lambda_f10b88618cc2265bb8643bf0b2249100(int& ariTargetCount) : riTargetCount(ariTargetCount) {}

    BSContainer::ForEachResult TESScriptFunctions_Console_lambda_f10b8861_operator_call(TESQuestTarget* apTarget) const;
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget) const { return TESScriptFunctions_Console_lambda_f10b8861_operator_call(apTarget); }

    int& riTargetCount;
};

namespace
{
class ShowQuestTargetsFunctor
{
public:
    BSContainer::ForEachResult operator()(TESQuest* const& arQuest, QuestTargetArray* arpTargetList);
};
}

// src: PC_PDB_2019 0x14054c1a0
BSContainer::ForEachResult ShowQuestTargetsFunctor::operator()(TESQuest* const& arQuest, QuestTargetArray* arpTargetList)
{
    if (arpTargetList)
    {
        ConsoleLog::GetSingleton()->PrintLine(str_Current_quest_s, arQuest->GetFormEditorID());
        ConsoleLog::GetSingleton()->PrintLine(str_u_current_targets, arpTargetList->size);
        int iTargetCount = 1;
        QuestTargetArray::iterator it = arpTargetList->begin();
        QuestTargetArray::iterator itEnd = arpTargetList->end();
        // Q14: guarded do/while with the printing lambda made once inside the guard (the game builds the lambda after
        // the empty test and before the loop; a for loop with a per-iteration lambda keeps its store inside the loop,
        // a lambda made before the begin/end reads stores it too early)
        if (it != itEnd)
        {
            lambda_f10b88618cc2265bb8643bf0b2249100 kPrint(iTargetCount);
            do
            {
                (*it)->SubTargetsA.ForEach(kPrint);
                ++it;
            } while (it != itEnd);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_ShowQuestTargetsFunctor_operator_call

// @f4 0x14054c2b0  bscore/bsstring.h:978
namespace ns_BSStaticStringT_512_operator_add_assign {
void BSStringT_char_512_FixedLengthMemoryManagementPol_operator_add_assign(void* apThis);

void* BSStaticStringT_512_operator_add_assign(void* apThis)
{
	BSStringT_char_512_FixedLengthMemoryManagementPol_operator_add_assign(apThis);
	return apThis;
}
}   // namespace ns_BSStaticStringT_512_operator_add_assign

// @f4 0x14054c2d0  bscore/bsstring.h:978
namespace ns_BSStaticStringT_1024_operator_add_assign {
void BSStringT_char_1024_FixedLengthMemoryManagementPol_operator_add_assign(void* apThis);

void* BSStaticStringT_1024_operator_add_assign(void* apThis)
{
	BSStringT_char_1024_FixedLengthMemoryManagementPol_operator_add_assign(apThis);
	return apThis;
}
}   // namespace ns_BSStaticStringT_1024_operator_add_assign

// @f4 0x14054c2f0  bscore/bsstring.h:869
namespace ns_BSStringT_char_512_FixedLengthMemoryManagementPol_operator_add_assign {
// A string with a 512-byte inline buffer: the text pointer, a cached length (0xFFFF when not known) and the
// capacity.
struct BufferedString {
    char buffer[0x200];   // 000
    char* text;           // 200
    uint16_t length;      // 208
    uint16_t capacity;    // 20A
};

void BSStringT_char_512_FixedLengthMemoryManagementPol_Set(BufferedString* string, const char* text, size_t size);  // sets the text with room for a size

// The string's length (counted when not cached).
inline uint32_t BufferedLength(const BufferedString* string)
{
    return string->length == 0xFFFF ? static_cast<uint32_t>(strlen(string->text)) : string->length;
}

// src: reasoned name (appends to a buffered string; the real name is not known yet).
// Appends text: grows the string when the result does not fit (cutting it to the new capacity), copies the text in
// (with an overlap-safe move when the text lies inside the string) and caches the new length. Returns the string.
BufferedString* BSStringT_char_512_FixedLengthMemoryManagementPol_operator_add_assign(BufferedString* string, const char* apString)
{
    if (apString) {
        size_t count = strlen(apString);
        size_t total = BufferedLength(string) + count;
        size_t capacity = string->capacity;
        if (total >= capacity) {
            BSStringT_char_512_FixedLengthMemoryManagementPol_Set(string, string->text, total);
            capacity = string->capacity;
            const size_t last = capacity - 1;
            total = total < last ? total : last;
            count = total - BufferedLength(string);
        }
        if (string->text) {
            const uint32_t length = BufferedLength(string);
            char* end = string->text + length;
            const size_t room = capacity - length;
            const size_t copied = room < count ? room : count;
            if (apString + count > end && string->text + copied > apString) {
                memmove_s(end, copied, apString, count);
            } else {
                memcpy_s(end, copied, apString, count);
            }
            string->text[total] = 0;
            string->length = static_cast<uint16_t>(total <= 0xFFFF ? total : 0xFFFF);
        } else {
            BSStringT_char_512_FixedLengthMemoryManagementPol_Set(string, apString, 0);
        }
    }
    return string;
}
}   // namespace ns_BSStringT_char_512_FixedLengthMemoryManagementPol_operator_add_assign

// @f4 0x14054c480  bscore/bsstring.h:869
namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_operator_add_assign {
// A string with a 1024-byte inline buffer: the text pointer, a cached length (0xFFFF when not known) and the
// capacity.
struct BufferedString1024 {
    char buffer[0x400];   // 000
    char* text;           // 400
    uint16_t length;      // 408
    uint16_t capacity;    // 40A
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_Set(BufferedString1024* string, const char* text, size_t size);  // sets the text with room for a size

// The string's length (counted when not cached).
inline uint32_t BufferedLength1024(const BufferedString1024* string)
{
    return string->length == 0xFFFF ? static_cast<uint32_t>(strlen(string->text)) : string->length;
}

// src: reasoned name (appends to a 1024-byte buffered string; the real name is not known yet).
// Appends text: grows the string when the result does not fit (cutting it to the new capacity), copies the text in
// (with an overlap-safe move when the text lies inside the string) and caches the new length. Returns the string.
BufferedString1024* BSStringT_char_1024_FixedLengthMemoryManagementPol_operator_add_assign(BufferedString1024* string, const char* apString)
{
    if (apString) {
        size_t count = strlen(apString);
        size_t total = BufferedLength1024(string) + count;
        size_t capacity = string->capacity;
        if (total >= capacity) {
            BSStringT_char_1024_FixedLengthMemoryManagementPol_Set(string, string->text, total);
            capacity = string->capacity;
            const size_t last = capacity - 1;
            total = total < last ? total : last;
            count = total - BufferedLength1024(string);
        }
        if (string->text) {
            const uint32_t length = BufferedLength1024(string);
            char* end = string->text + length;
            const size_t room = capacity - length;
            const size_t copied = room < count ? room : count;
            if (apString + count > end && string->text + copied > apString) {
                memmove_s(end, copied, apString, count);
            } else {
                memcpy_s(end, copied, apString, count);
            }
            string->text[total] = 0;
            string->length = static_cast<uint16_t>(total <= 0xFFFF ? total : 0xFFFF);
        } else {
            BSStringT_char_1024_FixedLengthMemoryManagementPol_Set(string, apString, 0);
        }
    }
    return string;
}
}   // namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_operator_add_assign

// @f4 0x14054c610
namespace ns_std_basic_stringstream_vbase_destructor {
namespace std {
template <class T> struct char_traits;
template <> struct char_traits<char> {};
template <class C, class T>
class __declspec(dllimport) basic_ios
{
public:
    virtual ~basic_ios() throw();
    char data[0x48];
};
}

typedef std::basic_ios<char, std::char_traits<char> > Ios;

void std_basic_stringstream_char_std_char_traits_char_std_allocator_char_dtor(Ios* ios) throw();

struct Stream
{
    char pad00[0x98];
    Ios ios;      // 0x98

    void std_basic_stringstream_vbase_destructor() throw();
};

void Stream::std_basic_stringstream_vbase_destructor() throw()
{
    std_basic_stringstream_char_std_char_traits_char_std_allocator_char_dtor(&ios);
    ios.std::basic_ios<char, std::char_traits<char> >::~basic_ios();
}
}   // namespace ns_std_basic_stringstream_vbase_destructor

// @f4 0x14054c634
void std_basic_stringstream_scalar_deleting_dtor(void* p);

void std_basic_stringstream_vector_deleting_dtor(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    std_basic_stringstream_scalar_deleting_dtor((uint8_t*)p - offset);
}

// @f4 0x14054c650
namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_Actor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct Actor {
    void** vtable;
    volatile long refCount;
};

struct NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct {
    Actor* ptr;
};

extern "C" NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* BSPointerHandleSmartPointer_scalar_deleting_dtor_Actor(NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* self, int flags)
{
    Actor* obj = self->ptr;
    if (obj != nullptr) {
        Actor* base = reinterpret_cast<Actor*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_Actor

// @f4 0x14054c6d0
namespace ns_BSSimpleList_TESQuestStageItem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESQuestStageItem_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESQuestStageItem_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESQuestStageItem_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESQuestStageItem_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESQuestStageItem_scalar_deleting_dtor

// @f4 0x14054c730
namespace ns_BSTHashMap_scalar_deleting_dtor_char {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_NiObjectNET(void*, int);

void* BSTHashMap_scalar_deleting_dtor_char(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_NiObjectNET((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_char

// @f4 0x14054c790
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiObjectNET {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_NiObjectNET(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiObjectNET

// @f4 0x14054c7e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_BSTSetKeyValuePolicy {

struct NamedRecord
{
    FixedString name;
    void* record;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NamedRecord* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_BSTSetKeyValuePolicy(NamedRecord* record, uint32_t flags)
{
    record->record = 0;
    BSFixedString_dtor(&record->name);
    const uint32_t releaseStorage = 1;
    if (flags & releaseStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, false);
    }
    return record;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x14054c840
namespace ns_BSTSmartPointer_scalar_deleting_dtor_PropertyGroupInfo {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BSScript_PropertyGroupInfo_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct PropertyGroupInfo {
    long uiRefCount;
};

struct ManagedPointer {
    PropertyGroupInfo* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_dtor_PropertyGroupInfo(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_dtor_PropertyGroupInfo(unsigned int flags) {
    PropertyGroupInfo* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0) {
            BSScript_PropertyGroupInfo_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_PropertyGroupInfo

// @f4 0x14054c8e0
namespace ns_BSResource_Entry_scalar_deleting_dtor_NiTexture {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSResource_EntryBase_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSResource_Entry_scalar_deleting_dtor_NiTexture(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    BSResource_EntryBase_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_NiTexture

// @f4 0x14054c950
namespace ns_std_Func_base_scalar_deleting_dtor_BSContainer_ForEachResult_float {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_BSContainer_ForEachResult_float(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSContainer_ForEachResult_float

// @f4 0x14054c9a0
namespace ns_std_Func_base_scalar_deleting_dtor_Interface3D {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_Interface3D;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_Interface3D(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_Interface3D;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_Interface3D

// @f4 0x14054c9f0
namespace ns_std_Func_base_scalar_deleting_dtor_char {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_char;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_char(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_char;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_char

// @f4 0x14054ca40
namespace ns_std_Func_base_scalar_deleting_dtor_TESScriptFunctions_Console {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_TESScriptFunctions_Console(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_TESScriptFunctions_Console

// @f4 0x14054ca90
namespace ns_std_Func_base_scalar_deleting_dtor_BSScrapArray {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSScrapArray;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_BSScrapArray(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSScrapArray;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSScrapArray

// @f4 0x14054cae0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSScrapArray {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSScrapArray;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Callable_fun_BSScrapArray(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSScrapArray;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSScrapArray

// @f4 0x14054cb30
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_13e98d26 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_13e98d26(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_13e98d26

// @f4 0x14054cb80
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2d6b8ee0 {
// The function object's virtual table base; its slot 5 is the deleting destructor.
// src: RTTI (std::_Func_base<BSContainer::ForEachResult, BSScript::Object *, ...>)
namespace BSContainer {
enum ForEachResult {
    ForEachResult_Continue,
    ForEachResult_Stop
};
}

namespace BSScript {
class Object;
}

typedef std::_Func_base<BSContainer::ForEachResult, BSScript::Object *,
    std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> FuncBase;

// The engine scratch-heap the function object was allocated from.
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void *heap, void *lock);
void MemoryManager_Deallocate(void *heap, void *memory, char aligned);

// src: RTTI (the std::function implementation object)
struct FuncImpl : FuncBase {
    FuncImpl *std_Func_impl_scalar_deleting_dtor_lambda_2d6b8ee0(unsigned char dealloc);
};

FuncImpl *FuncImpl::std_Func_impl_scalar_deleting_dtor_lambda_2d6b8ee0(unsigned char dealloc)
{
    this->FuncImpl::~FuncImpl();
    if (dealloc & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2d6b8ee0

// @f4 0x14054cbd0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_3265f8f8 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSScrapArray;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_3265f8f8(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSScrapArray;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_3265f8f8

// @f4 0x14054cc20
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_37beb9fc {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_37beb9fc(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_37beb9fc

// @f4 0x14054cc70
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_48efb91e {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_48efb91e(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_48efb91e

// @f4 0x14054ccc0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4ebcbf81 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_ForEachResult;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_4ebcbf81(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_ForEachResult;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_4ebcbf81

// @f4 0x14054cd10
namespace ns_std_Func_impl_scalar_deleting_dtor_Interface3D {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_Interface3D;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Interface3D(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_Interface3D;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Interface3D

// @f4 0x14054cd60
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_8011a55e {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_8011a55e(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_8011a55e

// @f4 0x14054cdb0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_80b87164 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_80b87164(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_80b87164

// @f4 0x14054ce00
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_8698aa50 {
struct MemoryManager;
struct CallableBase
{
    const void* vtable;
};

extern const void* std_Func_base_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CallableBase* std_Func_impl_scalar_deleting_dtor_lambda_8698aa50(CallableBase* callable, uint32_t flags)
{
    callable->vtable = std_Func_base_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callable, false);
    }
    return callable;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_8698aa50

// @f4 0x14054ce50
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_9ef11ac1 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_9ef11ac1(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_9ef11ac1

// @f4 0x14054cea0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a268fc89 {
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// std::_Func_base<BSContainer::ForEachResult, unsigned int, float, ...> vtable.  src: RTTI
extern const void* std_Func_base_vftable_BSContainer_uint[];

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// A std::function target holding a BSContainer::ForEach lambda, allocated from the scrap heap.  src: RTTI
struct ForEachFunctionImpl {
    const void* const* vtable;

    ForEachFunctionImpl* std_Func_impl_scalar_deleting_dtor_lambda_a268fc89(uint32_t flags);
};

// Scalar deleting destructor: restores the base vtable and frees the object when bit 0 is set.
ForEachFunctionImpl* ForEachFunctionImpl::std_Func_impl_scalar_deleting_dtor_lambda_a268fc89(uint32_t flags) {
    vtable = std_Func_base_vftable_BSContainer_uint;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a268fc89

// @f4 0x14054cef0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b0b33eca {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_b0b33eca(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b0b33eca

// @f4 0x14054cf40
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ba9be308 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

extern const void* std_Func_base_vftable_BSContainer_ForEachResult[];

struct ScriptObjectVisitorFunction
{
    const void* dispatch;
    ScriptObjectVisitorFunction* std_Func_impl_scalar_deleting_dtor_lambda_ba9be308(uint32_t flags);
};

ScriptObjectVisitorFunction* ScriptObjectVisitorFunction::std_Func_impl_scalar_deleting_dtor_lambda_ba9be308(uint32_t flags)
{
    dispatch = std_Func_base_vftable_BSContainer_ForEachResult;
    if (flags & 1)
        FreeAllocation(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ba9be308

// @f4 0x14054cf90
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_bddc1f6b {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_char;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_bddc1f6b(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_char;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_bddc1f6b

// @f4 0x14054cfe0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_beab7441 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_beab7441(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_beab7441

// @f4 0x14054d030
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d628282d {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_ForEachResult;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_d628282d(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_ForEachResult;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d628282d

// @f4 0x14054d080
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_de5fa4cf {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_ForEachResult;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_de5fa4cf(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_ForEachResult;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_de5fa4cf

// @f4 0x14054d0d0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_e6a7dd07 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_ForEachResult;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_e6a7dd07(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_ForEachResult;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_e6a7dd07

// @f4 0x14054d120
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_eea0087e {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSContainer_uint;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_eea0087e(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSContainer_uint;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_eea0087e

// @f4 0x14054d170
namespace ns_std_Func_impl_scalar_deleting_dtor_SetPapyrusVarFunctor {
struct Object;
struct IVirtualMachine;

struct Object
{
    void* m0; // +0x0
    IVirtualMachine* m8; // +0x8
    unsigned char m10; // +0x10
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char std_Func_base_vftable_BSContainer_ForEachResult[];
extern unsigned char std_Func_impl_vftable_SetPapyrusVarFunctor[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* std_Func_impl_scalar_deleting_dtor_SetPapyrusVarFunctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = std_Func_impl_vftable_SetPapyrusVarFunctor;
    BSFixedString_dtor(&apArg1->m10, apArg2);
    if (apArg1->m8 != 0)
    {
        IVirtualMachine* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m0 = std_Func_base_vftable_BSContainer_ForEachResult;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_SetPapyrusVarFunctor

// @f4 0x14054d200
namespace ns_std_basic_stringbuf_scalar_deleting_dtor {
struct StringBufObject
{
    void** vtable;
};

extern "C" void* std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern "C" void std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Tidy(StringBufObject* object);
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);
extern "C" __declspec(dllimport) void imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ(void* object);

StringBufObject* std_basic_stringbuf_scalar_deleting_dtor(StringBufObject* object, int flags)
{
    object->vtable = std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_vftable;
    std_basic_stringbuf_char_std_char_traits_char_std_allocator_char_Tidy(object);
    imp_1_basic_streambuf_DU_char_traits_D_std_std_UEAA_XZ(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_std_basic_stringbuf_scalar_deleting_dtor

// @f4 0x14054d270
namespace ns_std_basic_stringstream_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14054d270
// std::basic_stringstream<char,std::char_traits<char>,std::allocator<char> >::`scalar deleting destructor'

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void std_basic_stringstream_char_std_char_traits_char_std_allocator_char_dtor(void*);
// __imp_??1?$basic_ios@DU?$char_traits@D@std@@@std@@UEAA@XZ at 0x142c17650
extern void* const PTR;
}
void MemoryManager_UpdateInitState(char*, int*);

typedef struct {
    void Deallocate(void*, bool);
} MemoryManager;

void* __stdcall stringstream_scalar_deleting_destructor(void* self, unsigned int flags)
{
    char* base = (char*)self - 0x98;
    std_basic_stringstream_char_std_char_traits_char_std_allocator_char_dtor(base + 0x98);
    ((void (__stdcall*)(void*))PTR)(base + 0x98);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(base, false);
    }
    return base;
}
}   // namespace ns_std_basic_stringstream_scalar_deleting_dtor

// @f4 0x14054d2f0
namespace ns_BSInputEnableManager_ActiveDisableLayerInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSInputEnableManager_ActiveDisableLayerInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSInputEnableManager_ActiveDisableLayerInfo_scalar_deleting_dtor

// @f4 0x14054d350
namespace ns_BSStream_scalar_deleting_dtor {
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

struct BSStream
{
	void** pVtable;
	char pad08[0x6f8];
	NiRefObject* spNodeReferences;
};
extern void* BSStream_vftable[];
void BSStream_KillObjectRefMap(BSStream* apThis);
void NiStream_dtor(BSStream* apThis);

BSStream* BSStream_scalar_deleting_dtor(BSStream* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BSStream_vftable;
	BSStream_KillObjectRefMap(apThis);
	if (NiRefObject* p700 = apThis->spNodeReferences)
	{
		if (_InterlockedDecrement(&p700->m_uiRefCount) == 0)
			p700->DeleteThis();
	}
	NiStream_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSStream_scalar_deleting_dtor

// @f4 0x14054d3d0
namespace ns_ConsoleData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ConsoleData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ConsoleData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ConsoleData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ConsoleData_scalar_deleting_dtor

// @f4 0x14054d430
namespace ns_ForceReloadLoadingTask_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IAnimationGraphManagerLoadingTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ForceReloadLoadingTask_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IAnimationGraphManagerLoadingTask_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ForceReloadLoadingTask_scalar_deleting_dtor

// @f4 0x14054d490
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BShkbHkxDB {
// src: PC_PDB_2019 0x14054d490

class BSFixedString
{
public:
    ~BSFixedString() throw();
};


namespace BShkbHkxDB
{
    struct DBTraits
    {
        struct CArgs;
    };
}

namespace BSResource
{
    struct EntryBase
    {
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class EntryT>
    class EntryQueue
    {
    public:
        void Push(EntryT* apEntry);
        char m_pad[24];
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<BSAnimationDBData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        char m_pad[0x22700];
        EntryQueue<EntryType> m_queues[32];
        unsigned int m_queueIndex;
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimDB;
typedef BSResource::Entry<BSAnimationDBData*,
    BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimDB>::CArgs> AnimEntry;

struct HandleEntry
{
    AnimEntry* Handle;
    BSFixedString Name;
    unsigned int NextBusy;
};

class MemoryManager
{
    friend void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BShkbHkxDB(HandleEntry* apThis, unsigned int auiFlags);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
public:
    void Deallocate(void* apMem, bool abArg);
};

extern "C" AnimDB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BShkbHkxDB(HandleEntry* apThis, unsigned int auiFlags)
{
    HandleEntry* self = apThis;

    self->Name.~BSFixedString();

    AnimEntry* entry = self->Handle;
    if (entry) {
        AnimDB* db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            struct { unsigned int b : 32; } v;
            v.b = db->m_queueIndex;
            v.b += 0x1f;
            v.b &= 0x1f;
            db->m_queues[v.b].Push(entry);
        }
    }

    if (auiFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BShkbHkxDB

// @f4 0x14054d540
namespace ns_IUIMessageData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void UIMessage_dtor(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { UIMessage_dtor(this); }

	void* IUIMessageData_scalar_deleting_dtor(unsigned int flags);
};

void* IUIMessageData::IUIMessageData_scalar_deleting_dtor(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IUIMessageData_scalar_deleting_dtor

// @f4 0x14054d5a0
namespace ns_Script_ResetDialogueFlags_MobDialogueFlagResetter_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char MobIterOperator_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* Script_ResetDialogueFlags_MobDialogueFlagResetter_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &MobIterOperator_vftable;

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
}   // namespace ns_Script_ResetDialogueFlags_MobDialogueFlagResetter_scalar_deleting_dtor

// @f4 0x14054d5f0
namespace ns_MobIterOperator_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char MobIterOperator_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* MobIterOperator_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &MobIterOperator_vftable;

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
}   // namespace ns_MobIterOperator_scalar_deleting_dtor

// @f4 0x14054d640
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void OutputInfoStream_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* OutputInfoStream_scalar_deleting_dtor(void* object, uint32_t flags)
{
    OutputInfoStream_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14054d6a0
namespace ns_PrintPapyrusObjectsOnAliasToConsole_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void PrintPapyrusObjectsOnAliasToConsole_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* PrintPapyrusObjectsOnAliasToConsole_scalar_deleting_dtor(void* object, uint32_t flags)
{
    PrintPapyrusObjectsOnAliasToConsole_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_PrintPapyrusObjectsOnAliasToConsole_scalar_deleting_dtor

// @f4 0x14054d700
namespace ns_BSScript_PropertyGroupInfo_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSScript_PropertyGroupInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSScript_PropertyGroupInfo_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSScript_PropertyGroupInfo_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSScript_PropertyGroupInfo_scalar_deleting_dtor

// @f4 0x14054d760
namespace ns_Script_ModifyFaceGen_ReplaceHeadTask_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFaceGenPendingHeadData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Script_ModifyFaceGen_ReplaceHeadTask_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFaceGenPendingHeadData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_Script_ModifyFaceGen_ReplaceHeadTask_scalar_deleting_dtor

// @f4 0x14054d7c0
namespace ns_BSScript_Variable_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSScript_Variable_Cleanup(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSScript_Variable_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSScript_Variable_Cleanup(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSScript_Variable_scalar_deleting_dtor

// @f4 0x14054d850  bssystem/BSTSmartPointer.h:416
void BSScript_Object_IncRef(void*);

void* BSTSmartPointerIntrusiveRefCount_BSScript_Object_Acquire(void* apArg1)
{
    if (apArg1 != 0)
    {
        BSScript_Object_IncRef(apArg1);
    }
    return apArg1;
}

// @f4 0x14054d890  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_Add_TESScriptFunctions_Console {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};

unsigned int BSTArray_BSTriShape_BSScrapArrayAllocator_Add(Object* apThis, Arg1* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = amValue->u0;
	}
	return r0;
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_Add_TESScriptFunctions_Console

// @f4 0x14054d8f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_Add

// @f4 0x14054d950  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console {
// BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleActorBSUntypedPointerHandle215 {
    BSPointerHandleActorBSUntypedPointerHandle215(const BSPointerHandleActorBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSPointerHandleActorBSUntypedPointerHandle215&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::Add(BSPointerHandleActorBSUntypedPointerHandle215&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleActorBSUntypedPointerHandle215));
    new (&static_cast<BSPointerHandleActorBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleActorBSUntypedPointerHandle215(amValue);
    return index;
}
}   // namespace ns_BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console

// @f4 0x14054d9b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console_2 {
// BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleActorBSUntypedPointerHandle215 {
    BSPointerHandleActorBSUntypedPointerHandle215(const BSPointerHandleActorBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPointerHandleActorBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::Add(const BSPointerHandleActorBSUntypedPointerHandle215& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleActorBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleActorBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleActorBSUntypedPointerHandle215(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console_2

// @f4 0x14054da10  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager {
class TESFileArray;
struct Actor
{
    void* dispatch;
    TESFileArray* SourceFiles;
    void* parent;
    void* properties;
    void* controller;
    volatile long referenceCount;
};

struct ObjectPointer
{
    Actor* object;

    ObjectPointer(const ObjectPointer& source) : object(source.object)
    {
        Actor* retained = source.object;
        if (retained)
            _InterlockedIncrement(&retained->referenceCount);
        object = retained;
    }
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* scrapHeap;
    ObjectPointer* entries;
    uint32_t capacity;
};

struct AllocatorFunctorVTable;
extern const AllocatorFunctorVTable BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct ScrapAllocatorFunctor
{
    const AllocatorFunctorVTable* vtable;
    BSScrapArrayAllocator* allocator;
};
uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, ScrapAllocatorFunctor* allocator,
                      uint32_t capacity, uint32_t elementSize);

struct ObjectArray : BSScrapArrayAllocator
{
    uint32_t size;
    uint32_t BSTArray_Add_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager(const ObjectPointer& source);
};

uint32_t ObjectArray::BSTArray_Add_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager(const ObjectPointer& aValue)
{
    ScrapAllocatorFunctor allocator = { &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&size, &allocator, capacity, sizeof(ObjectPointer));
    if (index != UINT32_MAX)
    {
        ObjectPointer* slot = entries + index;
        if (slot)
            new (slot) ObjectPointer(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager

// @f4 0x14054da80  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_unique_ptr_TESScriptFunctions_Console {
// The inline-or-heap block of a BSTSmallArray: bit 31 of the capacity word says the items live in the local buffer.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

// An owning pointer that hands its object over when moved.
struct OwnedPointer {
    OwnedPointer(OwnedPointer& other) : object(other.Release()) {}

    void* Release()
    {
        void* released = object;
        object = 0;
        return released;
    }

    void* object;
};

struct OwnedPointerSmallArray : BSTSmallArrayHeapAllocator<0x200>, BSTArrayBase {
    OwnedPointer* GetData() { return (capacity & 0x80000000) ? reinterpret_cast<OwnedPointer*>(local) : static_cast<OwnedPointer*>(heap); }

    uint32_t BSTArray_Add_unique_ptr_TESScriptFunctions_Console(OwnedPointer& item);
};

// Appends an item, taking its object over, and returns the new item's index.
uint32_t OwnedPointerSmallArray::BSTArray_Add_unique_ptr_TESScriptFunctions_Console(OwnedPointer& amValue)
{
    uint32_t currentCapacity = capacity & 0x7FFFFFFF;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(OwnedPointer));
    new (GetData() + index) OwnedPointer(amValue);
    return index;
}
}   // namespace ns_BSTArray_Add_unique_ptr_TESScriptFunctions_Console

// @f4 0x14054db00  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BSScript_Variable_Assign(void*, void*);

struct Functor {
    void* vftable;
    void* allocator;
};

struct Elem {
    uint64_t m_o0;
    uint64_t m_o8;
};

struct Obj {
    uint64_t m_o0;
    Elem* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

uint32_t BSTArray_BSScript_Variable_BSScrapArrayAllocator_Add(Obj* self, void* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o18, &functor, self->m_o10, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        Elem* elem = self->m_o8 + idx;
        if (elem) {
            elem->m_o0 = 0;
            *(uint32_t*)&elem->m_o0 = 0;
            elem->m_o8 = 0;
            BSScript_Variable_Assign(elem, aValue);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_Add

// @f4 0x14054dba0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_AddUninitialized {
struct BSTriShape;  // BSTriShape
class ScrapHeap;

// BSTArray<BSTriShape*, BSScrapArrayAllocator>
struct BSTriShapePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTriShapePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTriShape*));
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14054dbe0  bscore/BSTArray.inl:731
namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_ForceReloadLoadingTask;  // `anonymous_namespace'::ForceReloadLoadingTask
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ForceReloadLoadingTask*, BSScrapArrayAllocator>
struct Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_ForceReloadLoadingTask*));
}
}   // namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14054dc20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_float_BSPointerHandle_TESObjectREFR {
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>
class ScrapHeap;

// BSTArray<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>, BSScrapArrayAllocator>
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_float_BSPointerHandle_TESObjectREFR

// @f4 0x14054dc60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x14054dca0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceActorHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager>>
class ScrapHeap;

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager>>, BSScrapArrayAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceActorHandleManagerArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceActorHandleManagerArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor

// @f4 0x14054dce0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_UIMessage {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x200>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_UIMessage();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_UIMessage()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_UIMessage

// @f4 0x14054dd20  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_AddUninitialized {
struct BSScript_Variable;  // BSScript::Variable
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_VariableArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14054dd60  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x14054df20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTriShape_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTriShape_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_Clear

// @f4 0x14054df50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_Clear

// @f4 0x14054df80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_float_BSPointerHandle_TESObjectREFR {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSTTuple_float(bool enable);
};

void NiCamera::BSTArray_Clear_BSTTuple_float(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_float_BSPointerHandle_TESObjectREFR

// @f4 0x14054e080  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager {
struct NiRefObject {
    virtual void vslot_0();
    virtual void vslot_1();
    uint32_t m_uiRefCount;
};

struct ContainedItem {
    uint8_t field_000[0x20];
    NiRefObject ref;
};

struct ItemContainer {
    uint8_t field_000[8];
    ContainedItem** items;
    uint8_t field_010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(ItemContainer* container);

void BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor(ItemContainer* container, bool abFreeMemory) {
    if (container->items != nullptr) {
        if (container->count != 0) {
            ContainedItem** item = container->items;
            for (uint64_t remaining = container->count; remaining != 0; --remaining, ++item) {
                ContainedItem* contained = *item;
                if (contained != nullptr) {
                    NiRefObject* ref = &contained->ref;
                    uint32_t remainingReferences = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->m_uiRefCount), -1)) - 1;
                    if ((remainingReferences & 0x3ff) == 0) {
                        ref->vslot_1();
                    }
                }
            }
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(container);
        }
        container->count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager

// @f4 0x14054e110  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESScriptFunctions_Console {
// An array element carries its reference count at +0 and is destroyed by a
// plain (non-virtual) routine.  src: reasoned from the call site
class RefCountedElement {
public:
    volatile long refCount;   // +0x00
};

// Array header: block at +0, capacity at +8, element count at +0x10.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {};

void BSScript_PropertyGroupInfo_dtor(RefCountedElement* element);
extern void MemoryManager_UpdateInitState(unsigned char* heap, int* state);
extern void MemoryManager_Deallocate(unsigned char* heap, void* block, void* flags);
extern unsigned char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTArray_Clear_TESScriptFunctions_Console(ElementArray* self, bool abFreeMemory)
{
    RefCountedElement** items = static_cast<RefCountedElement**>(self->data);
    if (items != nullptr) {
        uint32_t count = self->size;
        if (count != 0) {
            uint64_t i = count;
            do {
                RefCountedElement* element = *items;
                if (element != nullptr) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        BSScript_PropertyGroupInfo_dtor(element);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, nullptr);
                    }
                }
                ++items;
            } while (--i != 0);
        }
        if (abFreeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESScriptFunctions_Console

// @f4 0x14054e1c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_Clear {
extern "C" void BSScript_Variable_Cleanup(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSScript_Variable_BSScrapArrayAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSScript_Variable_Cleanup(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_Clear

// @f4 0x14054e230  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSInputEnableManager {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t unk00;
    void* str;
    uint64_t unk10;

    ~Item() {
        BSFixedString_dtor(&str);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSInputEnableManager

// @f4 0x14054e390  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSInputEnableManager {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BSInputEnableManager(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    void* f08;
    uint8_t unk10[0x20];
    void* f30;
    int32_t f38;
};

extern "C" void BSTObjectArena_ClearFront_BSInputEnableManager(Cls* self, uint8_t abFreeMemory)
{
    BSFixedString_dtor(static_cast<uint8_t*>(self->f30) + 8);
    uint8_t* end = static_cast<uint8_t*>(self->f08) + 0x300;
    self->f30 = static_cast<uint8_t*>(self->f30) + 0x18;
    if (self->f30 >= end) {
        BSTObjectArena_RemoveHeadPage_BSInputEnableManager(self, abFreeMemory);
    }
    --self->f38;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSInputEnableManager

// @f4 0x14054e3f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ConstructDefaultItems {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
    void BSFixedString_ctor();

    uint8_t bytes[8];
};
class ScrapHeap;

// BSTArray<BSFixedString, BSScrapArrayAllocator>
struct BSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSFixedStringArrayScrap::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        if (item) {
            item->BSFixedString_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ConstructDefaultItems

// @f4 0x14054e470  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSetKeyValuePolicy {
// The fixed-string copy constructor.  src: RTTI (BSFixedString)
extern "C" void BSFixedString_ctor_2(void* pDest, const void* pSource);

// The object holding a fixed string and a pointer.  src: reasoned name
struct Object {
    uint8_t m_kField00[0x08];   // +0x00
    void* m_pField08;           // +0x08
};

// Initialises the object when it is present.  src: reasoned name
void BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSetKeyValuePolicy(Object* apEntry, void* apNext, const void* aKey)
{
    if (apEntry == NULL)
        return;

    BSFixedString_ctor_2(apEntry->m_kField00, aKey);
    apEntry->m_pField08 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x14054e570  bsscript/bsscripttypetraitsstring.inl:140
namespace ns_BSScript_TypeTraits_BSFixedString_CreateVarFromValue_TESScriptFunctions_Console {
// src: PC_PDB_2019 0x14054e570
void BSScript_Variable_FromString(void* self, const void* str);

struct BSFixedString { uint64_t pad[2]; };
struct IVirtualMachine { uint8_t pad; };

union TypeWord
{
    uint64_t all;
    uint32_t type;
};

struct Variable
{
    uint64_t type;
    uint64_t value;
    void FromString(const BSFixedString& s) { BSScript_Variable_FromString(this, &s); }
};

Variable* BSScript_TypeTraits_BSFixedString_CreateVarFromValue(Variable* out, const BSFixedString& akValue, IVirtualMachine& arVM)
{
    uint64_t* pv = &out->value;
    Variable* self = out;
    TypeWord t;
    t.all = 0;
    t.type = 2;
    self->type = t.all;
    *pv = 0;
    self->FromString(akValue);
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BSFixedString_CreateVarFromValue_TESScriptFunctions_Console

// @f4 0x14054e600  bsscript/bsscripttypetraitsfloat.inl:51
namespace ns_BSScript_TypeTraits_float_CreateVarFromValue {
namespace BSScript
{
    class IVirtualMachine;

    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        TypeInfo() : raw(0) {}
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
        enum RawType { kNone = 0, kFloat = 4 };
        RawType GetRawType() const;
    };

    struct Variable
    {
        Variable() : VarType(), uiValue(0) {}
        explicit Variable(const TypeInfo& t) { VarType = t; uiValue = 0; }

        void SetFloat(float f)
        {
            if (VarType.GetRawType() == TypeInfo::kFloat)
                uiValue = *(uint32_t*)&f;
        }

        TypeInfo VarType;       // 0x00
        uint64_t uiValue;       // 0x08
    };

    template <class T> struct TypeTraits;
    template <>
    struct TypeTraits<float>
    {
        static Variable CreateVarFromValue(float akValue, IVirtualMachine& arVM);
    };

    // src: PC_PDB_2019 0x14054e600
    Variable TypeTraits<float>::CreateVarFromValue(float akValue, IVirtualMachine& arVM)
    {
        Variable var(TypeInfo(4));
        var.SetFloat(akValue);
        return var;
    }
}
}   // namespace ns_BSScript_TypeTraits_float_CreateVarFromValue

// @f4 0x14054e650  bsscript/bsscripttypetraitsstring.inl:33
namespace ns_BSScript_TypeTraits_BSFixedString_CreateVarFromValue_TESScriptFunctions_Console_2 {
// src: PC_PDB_2019 0x14054e570
void BSScript_Variable_FromString(void* self, const void* str);

struct BSFixedString { uint64_t pad[2]; };
struct IVirtualMachine { uint8_t pad; };

union TypeWord
{
    uint64_t all;
    uint32_t type;
};

struct Variable
{
    uint64_t type;
    uint64_t value;
    void FromString(const BSFixedString& s) { BSScript_Variable_FromString(this, &s); }
};

Variable* BSScript_TypeTraits_BSFixedString_CreateVarFromValue(Variable* out, const BSFixedString& akValue, IVirtualMachine& arVM)
{
    uint64_t* pv = &out->value;
    Variable* self = out;
    TypeWord t;
    t.all = 0;
    t.type = 2;
    self->type = t.all;
    *pv = 0;
    self->FromString(akValue);
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BSFixedString_CreateVarFromValue_TESScriptFunctions_Console_2

// @f4 0x14054e690  bsscript/bsscripttypetraitsbool.inl:51
namespace ns_BSScript_TypeTraits_bool_CreateVarFromValue {
uint32_t BSScript_TypeInfo_GetRawType();

struct ValueTag {
    ValueTag() : raw(0) {}
    union {
        uint64_t raw;
        uint32_t kind;
    };
};

struct TaggedValue {
    ValueTag tag;
    uint64_t data;
};

// A kind-5 value whose data is flag when the current mode is 5, else 0.
TaggedValue BSScript_TypeTraits_bool_CreateVarFromValue(bool akValue) {
    ValueTag tag;
    tag.kind = 5;
    TaggedValue result;
    result.tag = tag;
    result.data = 0;
    if (BSScript_TypeInfo_GetRawType() == 5) {
        result.data = akValue != false;
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_bool_CreateVarFromValue

// @f4 0x14054e6f0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiObjectNET {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiObjectNET(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiObjectNET

// @f4 0x14054e730  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x14054e7f0  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_NiTexture {
extern "C" void BSResource_EntryBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x20];
    RefCounted* unk20;
};

extern "C" void BSResource_REntryCache_Destroy_NiTexture(void* self, Cls* apEntry)
{
    if (apEntry == nullptr) {
        return;
    }
    RefCounted* rc = apEntry->unk20;
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    BSResource_EntryBase_dtor(apEntry);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apEntry, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_NiTexture

// @f4 0x14054e8a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BShkbHkxDB_2 {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};


namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
};

template <class T, class A> class BSTArray;

template <class DB, int N> class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        HkxEntry* pEntry;
        BSFixedString strName;
        uint64_t unk10;
    };
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>::HandleEntry HkxHandleEntry;

template <>
class BSTArray<HkxHandleEntry, BSTSmallArrayHeapAllocator<48> > : public BSTSmallArrayHeapAllocator<48>, public BSTArrayBase {
public:
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

// src: PC_PDB_2019 0x14054e8a0
void BSTArray<HkxHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(uint32_t aiStartIndex, uint32_t aiCount) {
    HkxHandleEntry* pItems = local ? (HkxHandleEntry*)&buffer[0] : (HkxHandleEntry*)heap;
    HkxHandleEntry* pItem = &pItems[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
        pItem->strName.~BSFixedString();
        HkxEntry* pEntry = pItem->pEntry;
        if (pEntry) {
            BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->ReleaseQueue.uiStep + 31;
                pDB->ReleaseQueue.Buckets[ruiPrev & 31].Push(pEntry);
            }
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BShkbHkxDB_2

// @f4 0x14054e940  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor {
struct NiRefObject {
    virtual void Vfn0();
    virtual void Vfn8();
    long m_uiRefCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRefObject ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void BSTArray_DestructItems_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor(uint32_t startIdx, uint32_t count);
};

void Container::BSTArray_DestructItems_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor(uint32_t aiStartIndex, uint32_t aiCount) {
    Elem** p = items + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRefObject* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor

// @f4 0x14054e9a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TESScriptFunctions_Console {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct SharedData;
void BSScript_PropertyGroupInfo_dtor(SharedData* data);

// Shared, counted data kept on the engine's heap.
struct SharedData {
    ~SharedData() { BSScript_PropertyGroupInfo_dtor(this); }

    void operator delete(void* block) { MemoryManager_Deallocate(GetMemoryManager(), block, false); }

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~SharedData();
            operator delete(this);
        }
    }

    volatile long refCount;
};

// Counted pointer to the shared data.
struct SharedDataPointer {
    ~SharedDataPointer()
    {
        if (data) {
            data->DecRef();
        }
    }

    SharedData* data;
};

// The storage of an array of the pointers.
struct SharedDataArray {
    void BSTArray_DestructItems_PropertyGroupInfo(uint32_t index, uint32_t count);

    SharedDataPointer* data;
};

// Ends count elements starting at an index, dropping their references.
void SharedDataArray::BSTArray_DestructItems_PropertyGroupInfo(uint32_t aiStartIndex, uint32_t aiCount)
{
    SharedDataPointer* item = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        item->~SharedDataPointer();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_TESScriptFunctions_Console

// @f4 0x14054ea20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_DestructItems {
// BSScript::Variable (16 bytes)
struct BSScript_Variable {
    // BSScript::Variable::~Variable  // src: modding community (Buffout 4 PDB)
    void BSScript_Variable_Cleanup();

    uint8_t bytes[16];
};
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_VariableArrayScrap::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSScript_Variable* item = &static_cast<BSScript_Variable*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSScript_Variable_Cleanup();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_DestructItems

// @f4 0x14054ea60  bsmain/BSQueuedResourceCollection.h:237
void BSTArray_Clear_BShkbHkxDB_48(void *adjusted, bool value);

void BSQueuedResourceCollection_DoClearHandles_BShkbHkxDB(void *object) {
  BSTArray_Clear_BShkbHkxDB_48(static_cast<char *>(object) + 0x88, true);
}

// @f4 0x14054ea70  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BShkbHkxDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_0db57a48(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BShkbHkxDB(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_0db57a48(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BShkbHkxDB

// @f4 0x14054ea90  bsmain/BSQueuedResourceCollection.h:234
namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BShkbHkxDB {
// State word of a resource entry. // src: PDB 1.10.155
struct ResourceEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

// Handle holding a pointer to its resource entry. // src: PDB 1.10.155
struct EntryHandle
{
    ResourceEntry* pEntry;
};

// Handle entry in BSQueuedResourceCollection. // src: PDB 1.10.155
struct HandleEntry
{
    EntryHandle Handle;
    const char* Name;
    uint32_t NextBusy;
};

// BSTSmallArray implementation. // src: PDB 1.10.155
template <class T, size_t N>
struct BSTSmallArray
{
    uint32_t uiUsingInternalBuffer;
    union
    {
        T* pExternal;
        T Buffer[N];
    };
    uint32_t size;

    T* data()
    {
        if (uiUsingInternalBuffer & 0x80000000)
            return Buffer;
        return pExternal;
    }

    T& operator[](size_t aIndex)
    {
        return data()[aIndex];
    }
};

// Collection base and collection types. // src: PDB 1.10.155
struct BSQueuedResourceCollection
{
    char Pad00[0x78];
    uint32_t uiBusyCount;
    char Pad7C[0xC];
    BSTSmallArray<HandleEntry, 2> HandlesA;
    uint32_t BusyList;

    // BSQueuedResourceCollection::DoGetBusyHandleCount // src: PDB 1.10.155
    uint32_t DoGetBusyHandleCount(void* aUnused = nullptr);
};

uint32_t BSQueuedResourceCollection::DoGetBusyHandleCount(void* aUnused)
{
    uint32_t* p_BusyList = &this->BusyList;
    uint32_t BusyList = this->BusyList;
    if (BusyList != (uint32_t)-1)
    {
        do
        {
            ResourceEntry* res = this->HandlesA[BusyList].Handle.pEntry;
            uint32_t state = 0;
            if (res)
            {
                state = res->Ctrl & 0x70000000;
                state += 0xF0000000;
            }
            if (!res || (state & 0xEFFFFFFF) != 0)
            {
                *p_BusyList = this->HandlesA[BusyList].NextBusy;
                --this->uiBusyCount;
            }
            else
            {
                p_BusyList = &this->HandlesA[BusyList].NextBusy;
            }
            BusyList = *p_BusyList;
        } while (BusyList != (uint32_t)-1);
        return this->uiBusyCount;
    }
    else
    {
        return this->uiBusyCount;
    }
}
}   // namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BShkbHkxDB

// @f4 0x14054eb30  bsmain/BSQueuedResourceCollection.h:213
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_02dfc106(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue_BShkbHkxDB(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_02dfc106(apThis, &iValue);
}

// @f4 0x14054eb50  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1674
// Reports that this object has no value to give: zero.
int OutputInfoStream_DoRead()
{
    return 0;
}

// @f4 0x14054eb60  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BShkbHkxDB {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush_BShkbHkxDB(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB, field, object->unknown00f);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BShkbHkxDB

// @f4 0x14054eb80  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1734
namespace ns_OutputInfoStream_DoWrite {
struct OutputInfoStream {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t buffer[0x200];
    uint32_t File_uiFlags;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21c;
    uint32_t uiPos;
    uint64_t DoWrite(const uint8_t* data, uint64_t count);
};

uint32_t BSSystemFile_DoWrite(uint32_t* state, uint8_t* buffer, uint32_t size, uint64_t* out);

static inline void applyFlushResult(uint32_t* state, uint32_t* length, uint32_t result)
{
    *state &= 0x80000000;
    *state |= result;
    *length = 0;
}

uint64_t OutputInfoStream::DoWrite(const uint8_t* apvBuffer, uint64_t auiBytes)
{
    uint64_t index = 0;
    uint8_t* dest = buffer + uiPos;

    while (auiBytes != 0) {
        --auiBytes;
        if (uiPos == 0x200) {
            uint64_t out = 0;
            uint32_t result = BSSystemFile_DoWrite(&File_uiFlags, buffer, 0x200, &out);
            applyFlushResult(&File_uiFlags, &uiPos, result);
        }
        *dest++ = apvBuffer[index];
        ++index;
        ++uiPos;
    }

    return index;
}
}   // namespace ns_OutputInfoStream_DoWrite

// @f4 0x14054ed30  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1751
struct SmallArrayHeader {
    uint32_t BSSystemFile_DoWrite(void* localStorage, uint64_t count, void** newData);

    uint32_t capacityFlags;
    uint32_t pad04;
    void* heap;
};

struct EventQueue {
    void OutputInfoStream_FlushBuffer();

    uint8_t unk00[0x10];
    uint8_t storage[0x200];
    SmallArrayHeader header;
    uint32_t size;
};

// Clears the queue, shrinking back to local storage.
void EventQueue::OutputInfoStream_FlushBuffer() {
    if (size) {
        void* newData = 0;
        uint32_t capacity = header.BSSystemFile_DoWrite(storage, size, &newData);
        header.capacityFlags &= 0x80000000;
        header.capacityFlags |= capacity;
        size = 0;
    }
}

// @f4 0x14054ed90  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSTextureDB {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_f0b46634(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_BSTextureDB(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_lambda_f0b46634((uint8_t*)self + 0x22600, &ptr);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSTextureDB

// @f4 0x14054edb0  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_f0b46634(void* self, void* ptr);

extern "C" void BSResource_EntryDB_BSTextureDB_DBTraits_FlushReleases_bool(void* self, uint8_t abFullQueue)
{
    if (abFullQueue) {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x100;
        uint8_t* p = base + 0x22600;
        uint64_t count = 0x40;
        do {
            BSResource_EntryBucketQueue_Process_lambda_f0b46634(p, &base);
            --count;
        } while (count != 0);
    } else {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x100;
        BSResource_EntryBucketQueue_Process_lambda_f0b46634(base + 0x22600, &base);
    }
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_FlushReleases_bool

// @f4 0x14054ee40  bsmain/BSQueuedResourceCollection.h:249
namespace ns_BSQueuedResourceCollection_ForceLoad_BShkbHkxDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_0db57a48(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad_BShkbHkxDB(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_0db57a48(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_ForceLoad_BShkbHkxDB

// @f4 0x14054ee60  bsscript/BSScriptVariable.h:181
namespace ns_BSScript_Variable_FromBool {
extern "C" int BSScript_TypeInfo_GetRawType(void* self);

struct Variable {
    uint64_t VarType;
    uint64_t unk08;
};

extern "C" void BSScript_Variable_FromBool(Variable* self, bool abValue)
{
    int result = BSScript_TypeInfo_GetRawType(self);
    if (result == 5) {
        self->unk08 = (abValue != 0) ? 1 : 0;
    }
}
}   // namespace ns_BSScript_Variable_FromBool

// @f4 0x14054eea0  bsscript/BSScriptVariable.h:163
namespace ns_BSScript_Variable_FromFloat {
struct Variable;
int32_t BSScript_TypeInfo_GetRawType(Variable* object);

// Reasoned: stores the float's bits as the value (0x08) when the kind is 4.
struct Variable
{
    void BSScript_Variable_FromFloat(float value);

    uint64_t unk00;
    uint64_t VarType; // 0x08
};

void Variable::BSScript_Variable_FromFloat(float afValue)
{
    if (BSScript_TypeInfo_GetRawType(this) == 4)
        VarType = *(uint32_t*)&afValue;
}
}   // namespace ns_BSScript_Variable_FromFloat

// @f4 0x14054eed0  bsscript/BSScriptVariable.h:124
namespace ns_BSScript_Variable_FromInt {
int BSScript_TypeInfo_GetRawType(void*);

void BSScript_Variable_FromInt(void* apArg1, uint32_t aiValue)
{
    if (BSScript_TypeInfo_GetRawType(apArg1) == 3) {
        *(uint64_t*)((uint8_t*)apArg1 + 8) = aiValue;
    }
}
}   // namespace ns_BSScript_Variable_FromInt

// @f4 0x14054ef20  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_TESForm_BSTScatterTableHeapAllocator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_TESForm_BSTScatterTableHeapAllocator(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_TESForm_BSTScatterTableHeapAllocator

// @f4 0x14054ef60  bscore/BSTScatterTable.h:1406
namespace ns_BSTScatterTableBase_GetAtImpl_TESForm_ConstIterator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_TESForm_ConstIterator(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESForm_ConstIterator

// @f4 0x14054f000  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18153
namespace ns_ForceReloadLoadingTask_GetGraphManagerToLoad {
struct ForceReloadLoadingTask
{
    uint8_t unk00[0x318];
    void* rActor;
};

extern "C" void* ForceReloadLoadingTask_GetGraphManagerToLoad(ForceReloadLoadingTask* self)
{
    void* ptr = self->rActor;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x48;
        return adjusted_ptr;
    }

    return nullptr;
}
}   // namespace ns_ForceReloadLoadingTask_GetGraphManagerToLoad

// @f4 0x14054f020  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_TESQuestStageItem_GetItem(void* self) { return self; }

// @f4 0x14054f030  shared/distantterrain/BGSTerrainManager.h:111
extern uint64_t BGSTerrainManager_spLODLandRoot;

uint64_t BGSTerrainManager_GetLODLandRoot()
{
    return BGSTerrainManager_spLODLandRoot;
}

// @f4 0x14054f040  bscore/BSTArray.inl:546
uint64_t BSTArray_GetLast_BSPointerHandle(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 4);
}

// @f4 0x14054f050  gamebryo/corelibs/nimain/NiTexture.inl:35
extern uint64_t NiTexture_ms_pkHead;

uint64_t NiTexture_GetListHead()
{
    return NiTexture_ms_pkHead;
}

// @f4 0x14054f060  gamebryo/corelibs/nimain/NiTexture.inl:25
namespace ns_NiTexture_GetListNext {
struct NiTexture {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t m_pkPrev;
    NiTexture* m_pkNext;
    NiTexture* GetListNext();
};

NiTexture* NiTexture::GetListNext() {
    return m_pkNext;
}
}   // namespace ns_NiTexture_GetListNext

// @f4 0x14054f070  bsshader/BSShaderManager.h:579
extern uint8_t BSShaderManager_St_bLiteBrite;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the byte global 0x146721bc5.
uint8_t BSShaderManager_GetLiteBrite()
{
    return BSShaderManager_St_bLiteBrite;
}

// @f4 0x14054f080  bspathfinding/IMovementState.h:86
struct IMovementState;

struct IMovementState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    void GetLookingHeight();
};


void IMovementState::GetLookingHeight()
{
    DoGetLookingHeight();
}

// @f4 0x14054f090  gamebryo/corelibs/nimain/NiRTTI.h:32
// Stand-in for the pointed-to type until include/ defines it.
struct NiRTTI {
    uint64_t m_pcName;
    uint64_t GetName();
};

// Reads the value through argument 1.
uint64_t NiRTTI::GetName() { return m_pcName; }

// @f4 0x14054f0a0  gamebryo/corelibs/nimain/NiTexture.h:123
namespace ns_NiTexture_GetName {
struct NiTexture {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* GetName();
};

void* NiTexture::GetName() {
    return &unk10;
}
}   // namespace ns_NiTexture_GetName

// @f4 0x14054f0b0  bscore/BSTScatterTable.h:236
struct BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy_Entry {
    uint64_t key;
    uint64_t next;
};

struct BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Takes a free slot from the table by walking its free cursor backwards; returns null when none are free.
BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy_Entry* BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy(BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy_Table* table, BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy_Entry* entries)
{
    BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy_Entry* result = 0;
    if (table->freeCount) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy_Entry* entry = &entries[table->freeCursor];
            if (entry->next == 0) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// @f4 0x14054f100  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_TESQuestStageItem_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_TESQuestStageItem_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_TESQuestStageItem_GetNext

// @f4 0x14054f110  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_QuestTargetArray {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_QuestTargetArray(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_QuestTargetArray

// @f4 0x14054f130  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSFixedString_TESForm {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSFixedString_TESForm(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSFixedString_TESForm

// @f4 0x14054f150  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSFaceGenModelMap {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSFaceGenModelMap(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSFaceGenModelMap

// @f4 0x14054f170  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_uint64_BSFixedString {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_uint64_BSFixedString(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_uint64_BSFixedString

// @f4 0x14054f190  shared/tesforms/character/TESQuestStage.h:220
namespace ns_TESQuestStageItem_GetOwner {
class TESQuest;
struct TESQuestStageItem {
    uint64_t objConditions;
    uint64_t m_pNextQuest;
    uint64_t unk10;
    TESQuest* m_pOwner;
    TESQuest* GetOwner();
};

TESQuest* TESQuestStageItem::GetOwner() {
    return m_pOwner;
}
}   // namespace ns_TESQuestStageItem_GetOwner

// @f4 0x14054f1a0  bsmain/BSUtilities.h:309
extern void* BSUtilities_pPersonalPath;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145edb640.
void* BSUtilities_GetPersonalPath()
{
    return &BSUtilities_pPersonalPath;
}

// @f4 0x14054f1b0  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_GetPtr {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_GetPtr(Owner* p) { return p->value; }
}   // namespace ns_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_GetPtr

// @f4 0x14054f1c0  shared/tesforms/character/TESQuestTarget.h:110
namespace ns_TESQuestTarget_GetRefData {
// TESQuestTarget_GetRefData: entry a_index of the pointer array at +0x20, or null when a_index is not below the count at +0x30.
// src: reasoned (name unknown)
struct TESQuestTarget {
    uint64_t unk00;  // 00
    uint64_t objConditions;  // 08
    uint64_t unk10;  // 10
    uint64_t pKeyword;  // 18
    void**   TargetA_pBuffer;  // 20
    uint32_t TargetA_iAllocSize;  // 28
    uint32_t unk2C;  // 2C
    uint32_t TargetA_iSize;  // 30

    void* TESQuestTarget_GetRefData(uint32_t a_index);
};

void* TESQuestTarget::TESQuestTarget_GetRefData(uint32_t auiIndex)
{
    return auiIndex < TargetA_iSize ? TargetA_pBuffer[auiIndex] : 0;
}
}   // namespace ns_TESQuestTarget_GetRefData

// @f4 0x14054f1e0  bsshader/BSShaderManager.h:206
extern void* BSShaderManager_pShaderErrorCallback;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x146721a60.
void* BSShaderManager_GetShaderErrorCallback()
{
    return BSShaderManager_pShaderErrorCallback;
}

// @f4 0x14054f1f0  shared/tesforms/character/TESTopic.h:437
extern uint8_t TESTopic_bShowConversationStats;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the byte global 0x1459db488.
uint8_t TESTopic_GetShowConversationStats()
{
    return TESTopic_bShowConversationStats;
}

// @f4 0x14054f200  gamebryo/corelibs/nimain/NiLight.inl:52
    struct NiLight { char m_pad[1];
    NiLight* GetSpecularColor();
};
NiLight* NiLight::GetSpecularColor() { return (NiLight*)(this + 0x138); }

// @f4 0x14054f210  game/interface/menus/Console.h:65
namespace ns_Console_GetTargetREFR {
extern uint32_t Console_hPickRef; // the default value

struct Object
{
    Object* Console_GetTargetREFR();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object* Object::Console_GetTargetREFR()
{
    value = Console_hPickRef;
    return this;
}
}   // namespace ns_Console_GetTargetREFR

// @f4 0x14054f220  bsgraphics/win32/BSGraphicsRenderer.inl:1499
// Reads a byte field from an object. // src: reasoned name

unsigned char BSGraphics_Renderer_GetTextureDegradeLevel(void* unused, void* self)
{
    return *(unsigned char*)((char*)self + 0x3d);
}

// @f4 0x14054f230  shared/water/TESWater.h:541
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xA8.
uint8_t TESWaterSystem_GetWaterEnabled(void* object)
{
    return *(static_cast<char*>(object) + 0xA8);
}

// @f4 0x14054f240  shared/distantterrain/BGSTerrainManager.h:122
extern void* BGSTerrainManager_spWaterNode;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x145a544c0.
void* BGSTerrainManager_GetWaterNode()
{
    return BGSTerrainManager_spWaterNode;
}

// @f4 0x14054f250  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSFixedString_BSTSetKeyValuePolicy(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x14054f270  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSFixedString_BSTSetKeyValuePolicy(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14054f280  shared/misc/VatsEffectControl.h:59
struct EventBinding
{
    uint64_t state[13];
};

struct EventRegistration
{
    uint64_t registrationState[7];
    EventBinding binding;
    bool registered;
};

struct EventSource;
struct EventHandler;
extern EventSource BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern EventHandler BSGeometrySegmentFlagData_SegmentBoneDefaultC;

void BSGeometrySegmentFlagData_SetAllSegmentBoneNames(EventBinding* binding, EventSource* source);
void BSGeometrySegmentFlagData_SetSegmentBoneName(EventBinding* binding, uint32_t eventCode, EventHandler* handler);

void VatsEffectTarget_HighlightPart_TESScriptFunctions_Console(EventRegistration* registration, uint32_t event)
{
    if (!registration->registered)
        BSGeometrySegmentFlagData_SetAllSegmentBoneNames(&registration->binding, &BSGeometrySegmentFlagData_SegmentBoneDisabledC);

    BSGeometrySegmentFlagData_SetSegmentBoneName(&registration->binding, (static_cast<uint32_t>(static_cast<uint8_t>(event)) << 16) | 0xff00,
                  &BSGeometrySegmentFlagData_SegmentBoneDefaultC);
    registration->registered = true;
}

// @f4 0x14054f3c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BSTriShape_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BSTriShape_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_InitialReserve

// @f4 0x14054f400  bscore/BSTArray.inl:1486
namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_InitialReserve

// @f4 0x14054f440  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTTuple_float_BSPointerHandle {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSTTuple_float_BSPointerHandle(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSTTuple_float_BSPointerHandle(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSTTuple_float_BSPointerHandle

// @f4 0x14054f480  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSPointerHandle_Actor {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSPointerHandle_Actor(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSPointerHandle_Actor(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_InitialReserve_BSPointerHandle_Actor

// @f4 0x14054f4c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSPointerHandleSmartPointer {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BSPointerHandleSmartPointer(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BSPointerHandleSmartPointer

// @f4 0x14054f500  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialReserve

// @f4 0x14054f5e0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialSetup {

union VariableValue {
    void* ptr;
    uint32_t num;
};

struct Variable {
    VariableValue value;
    void* next;
};

class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

bool BSTArrayBase_InitialReserve(void*, void*, int, int);

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialSetup(BSTArray* self, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    unsigned int maxSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    self->size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    bool result = BSTArrayBase_InitialReserve(&self->size, &functor, maxSize, 16);
    if (result && aiInitialSize != 0)
    {
        Variable* p = (Variable*)self->data;
        uint64_t count = aiInitialSize;
        do
        {
            if (p != nullptr)
            {
                p->value.ptr = nullptr;
                (&p->value.num)[0] = 0;
                p->next = nullptr;
            }
            p = (Variable*)((uint8_t*)p + 16);
        } while (--count != 0);
        self->size = aiInitialSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialSetup

// @f4 0x14054f690  bsmain/BSStream.h:139
namespace ns_BSStream_KillObjectRefMap {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableBase_dtor_NiObjectNET(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSStream_KillObjectRefMap(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0x6f8 / 8]);
    if (ptr != nullptr) {
        BSTScatterTableBase_dtor_NiObjectNET(ptr + 8);
        HeapFree(ptr);
        self[0x6f8 / 8] = nullptr;
        return;
    }
    self[0x6f8 / 8] = nullptr;
}
}   // namespace ns_BSStream_KillObjectRefMap

// @f4 0x14054f720  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiObjectNET {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiObjectNET()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiObjectNET

// @f4 0x14054f730  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x14054f740  shared/misc/BGSActionData.h:180
struct BGSActionData
{
    void BGSActionData_OnlyRun();

    uint8_t unk00[0x58];
    uint32_t uiFlags; // 0x58
};

// Sets the field at 0x58 to 2.
void BGSActionData::BGSActionData_OnlyRun()
{
    uiFlags = 2;
}

// @f4 0x14054f750  bsmain/Setting.h:387
namespace ns_SettingCollection_Setting_Open_char {
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t destSize, const char* src);

struct Cls {
    void* vtable;
    char buf[0x104];
};

extern "C" void SettingCollection_Setting_Open_char(Cls* self, const char* apFileName, uint8_t abWrite)
{
    if (apFileName != nullptr) {
        if (apFileName != self->buf) {
            strcpy_s(self->buf, 0x104, apFileName);
        }
    } else {
        self->buf[0] = 0;
    }
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(Cls*, uint8_t);
    Fn fn = reinterpret_cast<Fn>(vt[5]);
    fn(self, abWrite);
}
}   // namespace ns_SettingCollection_Setting_Open_char

// @f4 0x14054f7d0  bsresource/bsresourceentryqueue.h:71
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_NiTexture(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}

// @f4 0x14054f930  bsmenu/IUIMessageData.h:23
class IUIMessageData;

IUIMessageData* IUIMessageData_QData_TESScriptFunctions_Console(IUIMessageData* self)
{
    return self;
}

// @f4 0x14054f940  bsmenu/IUIMessageData.h:24
namespace ns_IUIMessageData_QData_TESScriptFunctions_Console_2 {
class IUIMessageData;

IUIMessageData* IUIMessageData_QData_TESScriptFunctions_Console_2(IUIMessageData* self)
{
    return self;
}
}   // namespace ns_IUIMessageData_QData_TESScriptFunctions_Console_2

// @f4 0x14054f950  bsgraphics/BSGraphicsRenderTargetManager.h:167
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xF9C.
float BSGraphics_RenderTargetManager_QDecreaseSpeed(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xF9C);
}

// @f4 0x14054f960  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_BSInputEnableManager {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_BSInputEnableManager();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_BSInputEnableManager()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSInputEnableManager

// @f4 0x14054f970  bsscript/BSScriptObjectTypeInfo.h:384
struct CellCoord {
    uint32_t x;
    uint32_t y;
};

struct CellGrid {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t gridX;
    uint32_t gridY;
    uint64_t unk48;
    void** cells;
};

void* BSScript_ObjectTypeInfo_QEmptyStateMemberFunctions(CellGrid* grid)
{
    uint32_t gy = grid->gridY;
    uint32_t gx = grid->gridX;

    uint64_t a = (gy >> 10) & 0x3ff;
    uint64_t b = (gx >> 8) & 0x3ff;
    uint64_t c = gy & 0x3ff;
    uint64_t d = (gy >> 20) & 0x1ff;
    uint64_t e = (gx >> 3) & 0x1f;

    uint64_t index = (a * 3 + b + c) * 3 + d + e;
    return &grid->cells[index];
}

// @f4 0x14054f9d0  game/interface/Interface3DRenderer.h:120
namespace ns_Interface3D_Renderer_QEnabled {
struct Renderer {
    uint64_t ColorFXInfosA_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t BackgroundFXInfosA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CachedQuadsLock;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t OpacityAlpha;
    uint8_t bEnabled;
    unsigned int QEnabled();
};

unsigned int Renderer::QEnabled() {
    return bEnabled;
}
}   // namespace ns_Interface3D_Renderer_QEnabled

// @f4 0x14054f9e0  shared/camera/TESCamera.h:44
namespace ns_TESCamera_QEnabled {
struct TESCamera {
    uint64_t unk00;
    uint64_t RotationInput;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t spCameraRoot;
    uint64_t spCurrentState;
    uint8_t bEnabled;
    unsigned int QEnabled();
};

unsigned int TESCamera::QEnabled() {
    return bEnabled;
}
}   // namespace ns_TESCamera_QEnabled

// @f4 0x14054f9f0  shared/events/BGSStoryEventManager.h:93
// Stand-in for the pointed-to type until include/ defines it.
struct BGSStoryEventManager {
    uint8_t unknown0[16];
    int RegisteredEventArray_iSize;
    int QEventCount();
};

// Reads the value through argument 1.
int BGSStoryEventManager::QEventCount() { return RegisteredEventArray_iSize; }

// @f4 0x14054fa00  bsshader/ShadowSceneNode.h:543
namespace ns_ShadowSceneNode_QEyePosition {
    struct ShadowSceneNode { char m_pad[1];
    ShadowSceneNode* QEyePosition();
};
ShadowSceneNode* ShadowSceneNode::QEyePosition() { return (ShadowSceneNode*)(this + 0x30c); }
}   // namespace ns_ShadowSceneNode_QEyePosition

// @f4 0x14054fa10  shared/misc/LocalMap.h:88
extern uint8_t LocalMapRenderer_bFogOfWarEnabled;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the byte global 0x1436da580.
uint8_t LocalMapRenderer_QFogOfWarEnabled()
{
    return LocalMapRenderer_bFogOfWarEnabled;
}

// @f4 0x14054fa20  bsgraphics/BSGraphicsRenderTargetManager.h:147
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xF8C.
float BSGraphics_RenderTargetManager_QGetDynamicHeightRatio(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xF8C);
}

// @f4 0x14054fa30  bsgraphics/BSGraphicsRenderTargetManager.h:138
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xF88.
float BSGraphics_RenderTargetManager_QGetDynamicWidthRatio(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xF88);
}

// @f4 0x14054fa40  bsgraphics/BSGraphicsRenderTargetManager.h:162
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xFA5.
uint8_t BSGraphics_RenderTargetManager_QGetFreezeDynamicResolution(void* object)
{
    return *(static_cast<char*>(object) + 0xFA5);
}

// @f4 0x14054fa50  bsscript/BSScriptObjectTypeInfo.h:474
// BSScript_PropertyGroupInfo_QHasProperties: reports whether the object's count field is non-zero.
// Target's real name is unknown (no provenance source), hence the placeholder (Q9).
struct BSScript_PropertyGroupInfo_QHasProperties_Arg {
    char     _pad0[0x30];   // 0x00..0x2F: preceding fields, not read here
    uint32_t count;         // 0x30
};

bool BSScript_PropertyGroupInfo_QHasProperties(BSScript_PropertyGroupInfo_QHasProperties_Arg* obj) {
    return obj->count > 0;
}

// @f4 0x14054fa60  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18148
namespace ns_ForceReloadLoadingTask_QHeldActor {
struct ForceReloadLoadingTask {
    char m_pad_0x0[0x318];
    void* rActor;
    void* QHeldActor();
};

void* ForceReloadLoadingTask::QHeldActor() { return rActor; }
}   // namespace ns_ForceReloadLoadingTask_QHeldActor

// @f4 0x14054fa70  shared/tesforms/character/BGSCharacterMorph.h:201
struct FacialBoneRegion {
    char m_pad[0x88];
    int uiID;
    int QID();
};

int FacialBoneRegion::QID() { return uiID; }

// @f4 0x14054fa80  bsgraphics/BSGraphicsRenderTargetManager.h:166
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xF98.
float BSGraphics_RenderTargetManager_QIncreaseSpeed(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xF98);
}

// @f4 0x14054fa90  shared/events/BGSMiscEvents.h:112
extern uint32_t BGSDialogueEvent_uiIndex;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the 32-bit global 0x14374ab74.
uint32_t BGSDialogueEvent_QIndex()
{
    return BGSDialogueEvent_uiIndex;
}

// @f4 0x14054faa0  bsscript/BSScriptObjectTypeInfo.h:368
uint64_t BSScript_ObjectTypeInfo_QInitialValues(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x40);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    return value2 + ((static_cast<uint64_t>((static_cast<uint32_t>((static_cast<uint64_t>(value1) >> 8)) & 0x3ff)) + (static_cast<uint64_t>((static_cast<uint32_t>((static_cast<uint64_t>(value1) >> 8)) & 0x3ff)) * 2) + static_cast<uint64_t>((static_cast<uint32_t>((static_cast<uint64_t>(value1) >> 3)) & 0x1f))) * 8);
}

// @f4 0x14054fad0  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_BGSLOSGenerator {
extern void* BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;

bool BSTSingletonSDMBase_QInitialized_BGSLOSGenerator()
{
    return BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_BGSLOSGenerator

// @f4 0x14054fae0  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_CombatDebugManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatDebugManager;

bool BSTSingletonSDMBase_QInitialized_CombatDebugManager()
{
    return BSTSingletonSDMBase_pinstanceS_CombatDebugManager != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_CombatDebugManager

// @f4 0x14054faf0  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_NavMeshCoverGenerator {
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;

bool BSTSingletonSDMBase_QInitialized_NavMeshCoverGenerator()
{
    return BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_NavMeshCoverGenerator

// @f4 0x14054fb00  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_BGSLOSGenerator_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f0.
void* BSTSingletonSDM_BGSLOSGenerator_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;
}
}   // namespace ns_BSTSingletonSDM_BGSLOSGenerator_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x14054fb10  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_CombatDebugManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatDebugManager;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da200.
void* BSTSingletonSDM_QInstance_CombatDebugManager()
{
    return BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
}
}   // namespace ns_BSTSingletonSDM_QInstance_CombatDebugManager

// @f4 0x14054fb20  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da210.
void* BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_ControlMap;
}
}   // namespace ns_BSTSingletonSDM_ControlMap_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x14054fb30  bscore/bstsingleton.h:200
extern void* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da220.
void* BSTSingletonSDM_QInstance_DistanceEventHandler()
{
    return BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
}

// @f4 0x14054fb40  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_LOSEventHandler {
extern void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da228.
void* BSTSingletonSDM_QInstance_LOSEventHandler()
{
    return BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
}
}   // namespace ns_BSTSingletonSDM_QInstance_LOSEventHandler

// @f4 0x14054fb50  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_NavMeshCoverGenerator {
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f8.
void* BSTSingletonSDM_QInstance_NavMeshCoverGenerator()
{
    return BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;
}
}   // namespace ns_BSTSingletonSDM_QInstance_NavMeshCoverGenerator

// @f4 0x14054fb60  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da218.
void* BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_PlayerControls;
}
}   // namespace ns_BSTSingletonSDM_PlayerControls_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x14054fb70  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_TimerEventHandler {
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da230.
void* BSTSingletonSDM_QInstance_TimerEventHandler()
{
    return BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
}
}   // namespace ns_BSTSingletonSDM_QInstance_TimerEventHandler

// @f4 0x14054fb80  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_UISaveLoadManager {
extern void* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da208.
void* BSTSingletonSDM_QInstance_UISaveLoadManager()
{
    return BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
}
}   // namespace ns_BSTSingletonSDM_QInstance_UISaveLoadManager

// @f4 0x14054fb90  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_BGSLOSGenerator {
extern void* BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f0.
void* BSTSingletonSDMBase_QInstance_BGSLOSGenerator()
{
    return BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BGSLOSGenerator

// @f4 0x14054fba0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_CombatDebugManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatDebugManager;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da200.
void* BSTSingletonSDMBase_QInstance_CombatDebugManager()
{
    return BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_CombatDebugManager

// @f4 0x14054fbb0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_ControlMap {
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da210.
void* BSTSingletonSDMBase_QInstance_ControlMap()
{
    return BSTSingletonSDMBase_pinstanceS_ControlMap;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_ControlMap

// @f4 0x14054fbc0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_DistanceEventHandler {
extern void* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da220.
void* BSTSingletonSDMBase_QInstance_DistanceEventHandler()
{
    return BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_DistanceEventHandler

// @f4 0x14054fbd0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_LOSEventHandler {
extern void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da228.
void* BSTSingletonSDMBase_QInstance_LOSEventHandler()
{
    return BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_LOSEventHandler

// @f4 0x14054fbe0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_NavMeshCoverGenerator {
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f8.
void* BSTSingletonSDMBase_QInstance_NavMeshCoverGenerator()
{
    return BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_NavMeshCoverGenerator

// @f4 0x14054fbf0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_PlayerControls {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da218.
void* BSTSingletonSDMBase_QInstance_PlayerControls()
{
    return BSTSingletonSDMBase_pinstanceS_PlayerControls;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_PlayerControls

// @f4 0x14054fc00  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_TimerEventHandler {
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da230.
void* BSTSingletonSDMBase_QInstance_TimerEventHandler()
{
    return BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_TimerEventHandler

// @f4 0x14054fc10  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_UISaveLoadManager {
extern void* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da208.
void* BSTSingletonSDMBase_QInstance_UISaveLoadManager()
{
    return BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_UISaveLoadManager

// @f4 0x14054fc20  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSLOSGenerator {
extern void* BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da1f0.
void* BSTSingletonSDMBase_QInstancePtr_BGSLOSGenerator()
{
    return &BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSLOSGenerator

// @f4 0x14054fc30  bscore/bstsingleton.h:81
extern void* BSTSingletonSDMBase_pinstanceS_CombatDebugManager;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da200.
void* BSTSingletonSDMBase_QInstancePtr_CombatDebugManager()
{
    return &BSTSingletonSDMBase_pinstanceS_CombatDebugManager;
}

// @f4 0x14054fc40  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_ControlMap {
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da210.
void* BSTSingletonSDMBase_QInstancePtr_ControlMap()
{
    return &BSTSingletonSDMBase_pinstanceS_ControlMap;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_ControlMap

// @f4 0x14054fc50  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_DistanceEventHandler {
extern void* BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da220.
void* BSTSingletonSDMBase_QInstancePtr_DistanceEventHandler()
{
    return &BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_DistanceEventHandler

// @f4 0x14054fc60  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_LOSEventHandler {
extern void* BSTSingletonSDMBase_pinstanceS_LOSEventHandler;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da228.
void* BSTSingletonSDMBase_QInstancePtr_LOSEventHandler()
{
    return &BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_LOSEventHandler

// @f4 0x14054fc70  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_NavMeshCoverGenerator {
extern void* BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da1f8.
void* BSTSingletonSDMBase_QInstancePtr_NavMeshCoverGenerator()
{
    return &BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_NavMeshCoverGenerator

// @f4 0x14054fc80  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_PlayerControls {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da218.
void* BSTSingletonSDMBase_QInstancePtr_PlayerControls()
{
    return &BSTSingletonSDMBase_pinstanceS_PlayerControls;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_PlayerControls

// @f4 0x14054fc90  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_TimerEventHandler {
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da230.
void* BSTSingletonSDMBase_QInstancePtr_TimerEventHandler()
{
    return &BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_TimerEventHandler

// @f4 0x14054fca0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_UISaveLoadManager {
extern void* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da208.
void* BSTSingletonSDMBase_QInstancePtr_UISaveLoadManager()
{
    return &BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_UISaveLoadManager

// @f4 0x14054fcb0  bsscript/BSScriptPropertyTypeInfo.h:115
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt30DiffersWithFFFFFFFF(const uint32_t* fields) {
    return fields[12] != 0xffffffff;
}

// @f4 0x14054fcc0  game/ai/camera/PlayerCamera.h:162
void PlayerCamera_QCameraEquals(void*, int);

void PlayerCamera_QIsInFreeCameraMode(void* apArg1)
{
    PlayerCamera_QCameraEquals(apArg1, 3);
}

// @f4 0x14054fcd0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESQuest_QuestTargetArray_QKey(void* self) { return self; }

// @f4 0x14054fce0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BSFaceGenModelMap(void* self) { return self; }

// @f4 0x14054fcf0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int64_BSFixedString_QKey(void* self) { return self; }

// @f4 0x14054fd00  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_QuestTargetArray(void* self) { return self; }

// @f4 0x14054fd10  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_QKey {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_QKey(Owner* p) { return p->value; }
}   // namespace ns_BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_QKey

// @f4 0x14054fd20  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BSFixedString_BSTSetKeyValuePolicy(void* self) { return self; }

// @f4 0x14054fd30  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BSFaceGenModelMap(void* self) { return self; }

// @f4 0x14054fd40  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_uint64_BSFixedString(void* self) { return self; }

// @f4 0x14054fd50  bscore/bstset.h:32
// Returns the object itself.
void* BSTSetKeyValuePolicy_BSFixedString_BSFixedString_QKey(void* self) { return self; }

// @f4 0x14054fd60  bsmain/BSStream.h:92
namespace ns_BSStreamObjectRefMap_KVSPol_char_NiObjectNET_QKey {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSStreamObjectRefMap_KVSPol_char_NiObjectNET_QKey(Owner* p) { return p->value; }
}   // namespace ns_BSStreamObjectRefMap_KVSPol_char_NiObjectNET_QKey

// @f4 0x14054fd70  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.h:65
// Stand-in for the pointed-to type until include/ defines it.
struct BSResourceNiBinaryStream {
    uint8_t unknown0[40];
    int eLastError;
    int QLastError();
};

// Reads the value through argument 1.
int BSResourceNiBinaryStream::QLastError() { return eLastError; }

// @f4 0x14054fd80  shared/tesforms/objects/TESObjectTREE.h:71
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x100.
float TESObjectTREE_QLeafAmplitude(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x100);
}

// @f4 0x14054fd90  shared/tesforms/objects/TESObjectTREE.h:73
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x104.
float TESObjectTREE_QLeafFrequency(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x104);
}

// @f4 0x14054fda0  bscore/bsstring.h:514
// src: reasoned — uses a cached length unless the word contains the scan
// sentinel.
uint64_t GetCachedTextLength256(const void *buffer) {
  const uint8_t *data = static_cast<const uint8_t *>(buffer);
  uint16_t length = *reinterpret_cast<const uint16_t *>(data + 0x208);
  if (length == 0xFFFF) {
    return static_cast<uint32_t>(
        strlen(*reinterpret_cast<const char *const *>(data + 0x200)));
  }
  return length;
}

// @f4 0x14054fdd0  bscore/bsstring.h:514
// src: reasoned — uses a cached length unless the word contains the scan
// sentinel.
uint64_t GetCachedTextLength512(const void *buffer) {
  const uint8_t *data = static_cast<const uint8_t *>(buffer);
  uint16_t length = *reinterpret_cast<const uint16_t *>(data + 0x408);
  if (length == 0xFFFF) {
    return static_cast<uint32_t>(
        strlen(*reinterpret_cast<const char *const *>(data + 0x400)));
  }
  return length;
}

// @f4 0x14054fe00  bscore/bsstring.h:516
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt20A(const uint16_t* fields) {
    return fields[261];
}

// @f4 0x14054fe10  bscore/bsstring.h:516
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt40A(const uint16_t* fields) {
    return fields[517];
}

// @f4 0x14054fe20  bsmenu/UI.h:209
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x248.
uint8_t UI_QMenuSystemVisible(void* object)
{
    return *(static_cast<char*>(object) + 0x248);
}

// @f4 0x14054fe30  bsscript/BSScriptObjectTypeInfo.h:466
namespace ns_BSScript_PropertyGroupInfo_QName {
struct PropertyGroupInfo {
    uint64_t unk00;
    uint8_t unk08;
    void* QName();
};

void* PropertyGroupInfo::QName() {
    return &unk08;
}
}   // namespace ns_BSScript_PropertyGroupInfo_QName

// @f4 0x14054fe40  game/interface/Interface3DRenderer.h:122
namespace ns_Interface3D_Renderer_QName {
    struct Renderer { char m_pad[1];
    Renderer* QName();
};
Renderer* Renderer::QName() { return (Renderer*)(this + 0x208); }
}   // namespace ns_Interface3D_Renderer_QName

// @f4 0x14054fe50  bsscript/BSScriptObjectTypeInfo.h:392
namespace ns_BSScript_ObjectTypeInfo_QNamedStates {
struct ObjectTypeInfo;

struct ObjectTypeInfo
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	char pad4c[0x4];
	unsigned __int64 pData;
    unsigned __int64 QNamedStates();
};

unsigned __int64 ObjectTypeInfo::QNamedStates()
{

	return pData + (((((((((unsigned __int64)((unsigned int)((unsigned __int64)u44 >> 0xa) & 0x3ff) * 3) + (unsigned __int64)((unsigned int)((unsigned __int64)u40 >> 8) & 0x3ff)) + (unsigned __int64)(u44 & 0x3ff)) * 3) + (unsigned __int64)(u48 & 0x7ff)) + (unsigned __int64)((unsigned int)((unsigned __int64)u44 >> 0x14) & 0x1ff)) + (unsigned __int64)((unsigned int)((unsigned __int64)u40 >> 3) & 0x1f)) * 8);
}
}   // namespace ns_BSScript_ObjectTypeInfo_QNamedStates

// @f4 0x14054fec0  gamebryo/corelibs/nimain/NiAVObject.h:259
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt10EBy1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[135]) & 0x1;
}

// @f4 0x14054fed0  bsgraphics/BSGraphicsRenderTargetManager.h:173
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xFA6.
uint8_t BSGraphics_RenderTargetManager_QOnlyIncreaseWhenMoving(void* object)
{
    return *(static_cast<char*>(object) + 0xFA6);
}

// @f4 0x14054fee0  bsshader/ShadowSceneNode.h:417
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x227.
uint8_t ShadowSceneNode_QOpaqueWireframe(void* object)
{
    return *(static_cast<char*>(object) + 0x227);
}

// @f4 0x14054fef0  bsscript/BSScriptPropertyTypeInfo.h:105
namespace ns_BSScript_PropertyTypeInfo_QPermissions {
// Stand-in for the pointed-to type until include/ defines it.
struct PropertyTypeInfo {
    uint8_t unknown0[24];
    int ePermissions;
    int QPermissions();
};

// Reads the value through argument 1.
int PropertyTypeInfo::QPermissions() { return ePermissions; }
}   // namespace ns_BSScript_PropertyTypeInfo_QPermissions

// @f4 0x14054ff00  bsscript/BSScriptObjectTypeInfo.h:372
struct BSScript_ObjectTypeInfo_QProperties_Struct {
    uint8_t unk00[0x40];
    uint32_t unk40;
    uint32_t unk44;
    uint8_t unk48[0x8];
    uint64_t* unk50;
};

extern "C" uint64_t* BSScript_ObjectTypeInfo_QProperties(BSScript_ObjectTypeInfo_QProperties_Struct* self)
{
    uint64_t r8 = self->unk40;
    uint64_t rdx = self->unk44;
    uint64_t rax = r8;
    rdx &= 0x3FF;
    r8 >>= 3;
    rax >>= 8;
    r8 &= 0x1F;
    rax &= 0x3FF;
    rdx += rax;
    uint64_t* p = self->unk50;
    rdx = rdx * 3 + r8;
    return p + rdx;
}

// @f4 0x14054ff40  bsshader/BSShaderAccumulator.h:147
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xC4.
uint8_t BSShaderAccumulator_QRenderDecals(void* object)
{
    return *(static_cast<char*>(object) + 0xC4);
}

// @f4 0x14054ff50  gamebryo/corelibs/nimain/NiTexture.h:136
struct ObjectWithPointer38 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *pointer38;
};

void *NiTexture_QRendererTexture(ObjectWithPointer38 *object) { return object->pointer38; }

// @f4 0x14054ff60  game/ai/ProcessLists.h:238
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x216.
uint8_t ProcessLists_QRunAnimations(void* object)
{
    return *(static_cast<char*>(object) + 0x216);
}

// @f4 0x14054ff70  game/ai/ProcessLists.h:237
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x215.
uint8_t ProcessLists_QRunMovement(void* object)
{
    return *(static_cast<char*>(object) + 0x215);
}

// @f4 0x14054ff80  game/ai/ProcessLists.h:236
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x214.
uint8_t ProcessLists_QRunSchedules(void* object)
{
    return *(static_cast<char*>(object) + 0x214);
}

// @f4 0x14054ff90  game/interface/menus/Console.h:68
extern void* Console_pScopeQuest;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x145adb408.
void* Console_QScopeQuest()
{
    return Console_pScopeQuest;
}

// @f4 0x14054ffa0  shared/tesforms/gameplay/TESScript.h:2518
extern __declspec(thread) uint64_t Script_pScopeRef;

uint64_t Script_QScopeRef()
{
    const uint64_t value241 = Script_pScopeRef;
    return value241;
}

// @f4 0x14054ffc0  shared/tesforms/gameplay/BGSListForm.h:122
int BGSListForm_QScriptAddedTempFormCount(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x38);
  if (nested) {
    return *reinterpret_cast<const uint32_t *>(
        static_cast<const char *>(nested) + 0x10);
  }
  return 0;
}

// @f4 0x14054ffd0  bshavok/bhkCharacterController.inl:104
struct bhkCharacterController_QShapeType_Object {
    uint8_t base[0x354];
    uint32_t value;
};

// Returns the 32-bit field at offset 0x354.
uint32_t bhkCharacterController_QShapeType(bhkCharacterController_QShapeType_Object* object)
{
    return object->value;
}

// @f4 0x14054ffe0  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_QSize_BSInputEnableManager {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize_BSInputEnableManager(Owner* p) { return p->value; }
}   // namespace ns_BSTObjectArena_QSize_BSInputEnableManager

// @f4 0x14054fff0  shared/misc/GlobalFunc.h:525
extern void* FixedStrings_strSpecialIdle_AreaEffect;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458d4e60.
void* FixedStrings_QSpecialIdle_AreaEffect()
{
    return &FixedStrings_strSpecialIdle_AreaEffect;
}

// @f4 0x140550000  bsscript/BSScriptObject.h:79
namespace ns_BSScript_Object_QState {
struct Object {
    uint64_t unk00;
    uint64_t pType;
    uint8_t unk10;
    void* QState();
};

void* Object::QState() {
    return &unk10;
}
}   // namespace ns_BSScript_Object_QState

// @f4 0x140550010  bsscript/BSScriptObjectTypeInfo.h:378
namespace ns_BSScript_ObjectTypeInfo_QStaticFunctions {
struct ObjectTypeInfo;

struct ObjectTypeInfo
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
	char pad48[0x8];
	unsigned __int64 pData;
    unsigned __int64 QStaticFunctions();
};

unsigned __int64 ObjectTypeInfo::QStaticFunctions()
{

	return pData + (((((((unsigned __int64)((unsigned int)((unsigned __int64)u44 >> 0xa) & 0x3ff) * 3) + (unsigned __int64)((unsigned int)((unsigned __int64)u40 >> 8) & 0x3ff)) + (unsigned __int64)(u44 & 0x3ff)) * 3) + (unsigned __int64)((unsigned int)((unsigned __int64)u40 >> 3) & 0x1f)) * 8);
}
}   // namespace ns_BSScript_ObjectTypeInfo_QStaticFunctions

// @f4 0x140550060  bscore/bsstring.h:698
namespace ns_BSStringT_char_512_FixedLengthMemoryManagementPol_QString {
extern unsigned char str_empty[];

uint64_t BSStringT_char_512_FixedLengthMemoryManagementPol_QString(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x200);
    return (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(str_empty);
}
}   // namespace ns_BSStringT_char_512_FixedLengthMemoryManagementPol_QString

// @f4 0x140550080  bscore/bsstring.h:698
namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_QString {
extern unsigned char str_empty[];

uint64_t BSStringT_char_1024_FixedLengthMemoryManagementPol_QString(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x400);
    return (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(str_empty);
}
}   // namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_QString

// @f4 0x1405500a0  shared/misc/BGSActionData.h:108
struct ActionOutput {
    uint64_t AnimEvent;
    uint8_t unk08;
    void* QTargetAnimEvent();
};

void* ActionOutput::QTargetAnimEvent() {
    return &unk08;
}

// @f4 0x1405500b0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1284.
void* BSTScatterTableKernel_QTerminatorAddr_BSFixedString_BSTSetKeyValuePolicy()
{
    return &BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;
}

// @f4 0x1405500c0  bsshader/BSMeshCombinerComputeShader.h:62
extern unsigned int BSMeshCombinerComputeShader_Threads2ExponentS;

// src: reasoned - produces a one-bit mask using the global shift count.
unsigned int GetGlobalBitMask()
{
    return 1u << BSMeshCombinerComputeShader_Threads2ExponentS;
}

// @f4 0x1405500d0  bsresource/bsresourceentrycache.h:84
namespace ns_BSResource_REntryCache_QTombstone {
extern void* BSResource_REntryCache_deadbeef_NiTexture;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f10c8.
void* BSResource_REntryCache_QTombstone()
{
    return &BSResource_REntryCache_deadbeef_NiTexture;
}
}   // namespace ns_BSResource_REntryCache_QTombstone

// @f4 0x1405500e0  shared/speedtree/BSTreeManager.h:85
namespace ns_BSTreeManager_QTreesEnabled {
struct BSTreeManager {
    uint8_t unk00;
    uint8_t bTreesEnabled;
    unsigned int QTreesEnabled();
};

unsigned int BSTreeManager::QTreesEnabled() {
    return bTreesEnabled;
}
}   // namespace ns_BSTreeManager_QTreesEnabled

// @f4 0x1405500f0  bsscript/BSScriptPropertyTypeInfo.h:101
struct Value
{
    uint32_t elements[2];
};

struct Source
{
    char prefix[16];
    Value value;
};

Value* BSScript_PropertyTypeInfo_QType(const Source* source, Value* destination)
{
    *destination = source->value;
    return destination;
}

// @f4 0x140550100  bsscript/bsscripttypetraitsstring.inl:101
namespace ns_BSScript_TypeTraits_BSFixedString_QTypeInfo_TESScriptFunctions_Console {
struct IVirtualMachine {
    uint64_t state;
};

IVirtualMachine* BSScript_TypeTraits_BSFixedString_QTypeInfo_TESScriptFunctions_Console(IVirtualMachine* self)
{
    self->state = 0;
    IVirtualMachine* result = self;
    *(uint32_t*)&self->state = 2;
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BSFixedString_QTypeInfo_TESScriptFunctions_Console

// @f4 0x140550120  bsscript/bsscripttypetraitsint.inl:18
uint64_t BSScript_TypeTraits_int_QTypeInfo(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 3;
    return arg1;
}

// @f4 0x140550140  bsscript/bsscripttypetraitsfloat.inl:18
uint64_t BSScript_TypeTraits_float_QTypeInfo(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 4;
    return arg1;
}

// @f4 0x140550160  bsscript/bsscripttypetraitsstring.inl:18
namespace ns_BSScript_TypeTraits_BSFixedString_QTypeInfo_TESScriptFunctions_Console_2 {
struct IVirtualMachine {
    uint64_t state;
};

IVirtualMachine* BSScript_TypeTraits_BSFixedString_QTypeInfo_TESScriptFunctions_Console_2(IVirtualMachine* self)
{
    self->state = 0;
    IVirtualMachine* result = self;
    *(uint32_t*)&self->state = 2;
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BSFixedString_QTypeInfo_TESScriptFunctions_Console_2

// @f4 0x140550180  bsscript/bsscripttypetraitsbool.inl:18
uint64_t BSScript_TypeTraits_bool_QTypeInfo(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 5;
    return arg1;
}

// @f4 0x1405501a0  game/magic/ActiveEffect.h:311
struct ActiveEffect
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 HitEffectController_pEffect;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 PersistentSound;
    unsigned __int64 unk38;
    unsigned __int64 spSourceNode;
    unsigned __int64 pSpell;
    unsigned __int64 pEffect;
    unsigned __int64 pTarget;
    unsigned __int64 pSource;
    unsigned __int64 pHitEffects;
    unsigned __int64 pDisplacementSpell;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned int eConditionStatus;
    unsigned short usUniqueID;
    unsigned short QUniqueID() const;
};
unsigned short ActiveEffect::QUniqueID() const
{
    return usUniqueID;
}

// @f4 0x1405501b0  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.h:153
namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_QUseAsync {
extern uint8_t ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the byte global 0x146723be0.
uint8_t ImageSpaceEffectScalableAmbientObscuranceCS_QUseAsync()
{
    return ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscuranceCS_QUseAsync

// @f4 0x1405501c0  shared/facegen/BSFaceGenManager.h:166
unsigned char BSFaceGenManager_QUseEmotions(const void* record)
{
    return static_cast<const unsigned char*>(record)[0x34a4];
}

// @f4 0x1405501d0  bsscript/BSScriptObjectTypeInfo.h:355
namespace ns_BSScript_ObjectTypeInfo_QUserFlags {
struct ObjectTypeInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t pParentTypeInfo;
    uint64_t sDocString;
    uint64_t kPropertyGroups_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* pData;
    void* QUserFlags();
};

void* ObjectTypeInfo::QUserFlags() {
    return pData;
}
}   // namespace ns_BSScript_ObjectTypeInfo_QUserFlags

// @f4 0x1405501e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESQuest_QuestTargetArray_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESQuest_QuestTargetArray_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESQuest_QuestTargetArray_QValue

// @f4 0x1405501f0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSFaceGenModelMap {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSFaceGenModelMap(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSFaceGenModelMap

// @f4 0x140550200  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSFixedString_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int64_BSFixedString_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int64_BSFixedString_QValue

// @f4 0x140550210  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_QuestTargetArray {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_QuestTargetArray(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_QuestTargetArray

// @f4 0x140550220  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_QValue {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_QValue(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_char_NiObjectNET_BSStreamObjectRefMap_KVSPol_QValue

// @f4 0x140550230  bscore/BSTScatterTable.h:78
// Returns the object itself.
void* BSTScatterTableEntry_QValue_BSFixedString_BSTSetKeyValuePolicy(void* self) { return self; }

// @f4 0x140550240  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFaceGenModelMap {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFaceGenModelMap(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFaceGenModelMap

// @f4 0x140550250  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint64_BSFixedString {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_uint64_BSFixedString(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint64_BSFixedString

// @f4 0x140550260  bscore/bstset.h:33
// Returns the object itself.
void* BSTSetKeyValuePolicy_BSFixedString_BSFixedString_QValue(void* self) { return self; }

// @f4 0x140550270  bsmain/BSStream.h:93
namespace ns_BSStreamObjectRefMap_KVSPol_char_NiObjectNET_QValue {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSStreamObjectRefMap_KVSPol_char_NiObjectNET_QValue(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSStreamObjectRefMap_KVSPol_char_NiObjectNET_QValue

// @f4 0x140550280  bsscript/BSScriptObjectTypeInfo.h:399
namespace ns_BSScript_ObjectTypeInfo_QVariableUserFlags {
struct ObjectTypeInfo;

struct ObjectTypeInfo
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	char pad4c[0x4];
	unsigned __int64 pData;
    unsigned __int64 QVariableUserFlags();
};

unsigned __int64 ObjectTypeInfo::QVariableUserFlags()
{

	return pData + ((((((((((unsigned __int64)((unsigned int)((unsigned __int64)u44 >> 0xa) & 0x3ff) * 3) + (unsigned __int64)((unsigned int)((unsigned __int64)u40 >> 8) & 0x3ff)) + (unsigned __int64)(u44 & 0x3ff)) * 3) + ((unsigned __int64)((unsigned int)((unsigned __int64)u48 >> 0xb) & 0x7f) * 2)) + (unsigned __int64)((unsigned int)((unsigned __int64)u44 >> 0x14) & 0x1ff)) + (unsigned __int64)((unsigned int)((unsigned __int64)u40 >> 3) & 0x1f)) + (unsigned __int64)(u48 & 0x7ff)) * 8);
}
}   // namespace ns_BSScript_ObjectTypeInfo_QVariableUserFlags

// @f4 0x140550300  bsscript/BSScriptObjectTypeInfo.h:361
namespace ns_BSScript_ObjectTypeInfo_QVariables {
struct VariableInfo
{
    uint8_t unknown000[8];
};

class ObjectTypeInfo
{
public:
    VariableInfo* BSScript_ObjectTypeInfo_QVariables();

    uint8_t unknown000[0x40];
    uint32_t index;
    uint8_t unknown044[0xc];
    VariableInfo* pData;
};

VariableInfo* ObjectTypeInfo::BSScript_ObjectTypeInfo_QVariables()
{
    uint64_t slot = index;
    VariableInfo* entryArray = pData;
    slot >>= 3;
    return &entryArray[(uint32_t)slot & 0x1f];
}
}   // namespace ns_BSScript_ObjectTypeInfo_QVariables

// @f4 0x140550320  shared/tesforms/character/TESQuest.h:328
namespace ns_TESQuest_QWantDormant {
struct TESQuest;

struct TESQuest
{
	char pad00[0xf4];
	unsigned short data_usFlags;
    unsigned int QWantDormant();
};

unsigned int TESQuest::QWantDormant()
{

	return (data_usFlags >> 0xe) & 1;
}
}   // namespace ns_TESQuest_QWantDormant

// @f4 0x140550330  bsshader/ShadowSceneNode.h:413
struct ShadowSceneNode
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 m_kName;
    unsigned __int64 m_spControllers;
    unsigned __int64 pExtra;
    unsigned __int64 m_pkParent;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 m_kChildren_m_pBase;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 lLightList_pBuffer;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 lShadowLightList_pBuffer;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 lAmbientLightList_pBuffer;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 lLightQueueAdd_pBuffer;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 lLightQueueRemove_pBuffer;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 SSNLightQueueCrit;
    unsigned __int64 DecalList_pBuffer;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 pSunLight;
    unsigned __int64 pCloudSunLight;
    unsigned __int64 pSunShadowLight;
    unsigned __int64 pLocalSunLight;
    unsigned __int64 unk218;
    unsigned int AverageLightPos_z;
    unsigned short unk224;
    unsigned char bWireframe;
    unsigned char QWireframe() const;
};
unsigned char ShadowSceneNode::QWireframe() const
{
    return bWireframe;
}

// @f4 0x140550340  game/misc/Main.h:173
struct Main {
    uint64_t unk00;
    uint64_t sortedVisibleHighActorsA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiLocalMapRenderDelay;
    uint8_t bQuitGame;
    void QuitGame();
};

void Main::QuitGame() {
    bQuitGame = 1;
}

// @f4 0x140550350  bsmain/bsbitstream.h:105
struct BitReader
{
    const uint64_t* cursor;
    uint64_t bitOffset;
};

uint64_t BSBitReader_Read32(BitReader* reader)
{
    const uint64_t* cursor = reader->cursor;
    uint64_t bitOffset = reader->bitOffset;

    uint64_t value = *cursor >> bitOffset;

    const uint64_t newOffset = bitOffset + 0x20;
    if (newOffset > 0x40)
    {
        const uint64_t shift = 0x40 - bitOffset;
        value += cursor[1] << shift;
    }

    reader->bitOffset = newOffset & 0x3f;
    reader->cursor = cursor + (newOffset >> 6);

    return value;
}

// @f4 0x1405503a0  bsmain/bsbitstream.h:72
struct BitCursor
{
    uint64_t* words;
    uint64_t bitPos;
};

uint64_t BSBitReader_Read(BitCursor* cursor, uint64_t bitCount)
{
    uint64_t bitPos = cursor->bitPos;
    uint64_t* words = cursor->words;
    uint64_t value = words[0] >> bitPos;
    uint64_t end = bitPos + bitCount;

    if (end > 64)
    {
        uint64_t highShift = 64 - bitPos;
        value += words[1] << highShift;
    }

    cursor->bitPos = end & 63;
    cursor->words = words + (end >> 6);

    uint64_t mask = (1ULL << bitCount) - 1;
    return value & mask;
}

// @f4 0x1405504b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x140550620  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_PropertyGroupInfo_Release {
class MemoryManager;

struct PropertyGroupInfo {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_PropertyGroupInfo_dtor(PropertyGroupInfo* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(PropertyGroupInfo* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        BSScript_PropertyGroupInfo_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_PropertyGroupInfo_Release

// @f4 0x1405506b0  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSTextureDB {
// src: RTTI and the reference-counted texture payload.
class NiTexture : public NiObject {};

template <class T>
class NiPointer {
public:
    ~NiPointer() throw()
    {
        if (pObject)
            pObject->DecRefCount();
    }

private:
    T* pObject;
};

// src: PC_PDB_2019 atomic value type and the interlocked cache transitions.
template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue(T value) : value(value) {}

    T CompareExchange(const BSTAtomicValue& desired, const BSTAtomicValue& expected)
    {
        return _InterlockedCompareExchange(&value,
                                           desired.value, expected.value);
    }

    void Exchange(T desiredValue)
    {
        const BSTAtomicValue desired(desiredValue);
        const T newValue = desired.value;
        _InterlockedExchange(&value, newValue);
    }

private:
    volatile T value;
};

namespace BSResource {

// src: PC_PDB_2019 and the resource ID used to index the cache.
struct ID {
    unsigned int file;
    unsigned int ext;
    unsigned int dir;
};

class Location;

struct EntryBase {
    ID id;
    BSTAtomicValue<long> state;
    Location* location;

protected:
    ~EntryBase() throw();
};

template <class T, class Args>
class Entry : public EntryBase {
public:
    static void operator delete(void* memory) throw()
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    Entry* pNext;
    T Data;
    unsigned int UserFlags;
};

template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
    typedef Traits DBTraits;
    typedef BSResource::Entry<NiPointer<NiTexture>, CArgs> EntryType;
};

template <class E>
class EntryQueue {
public:
    void Push(E* entry);

private:
    E* head;
    E* tail;
    BSSpinLock lock;
};

template <class E, unsigned int BucketCount>
struct EntryBucketQueue {
    EntryQueue<E> buckets[BucketCount];
};

template <class E>
struct REntryCache {
    BSTAtomicValue<long> lock;
    E** entries;
    unsigned int capacity;
    unsigned int deletedCount;
    unsigned int liveCount;
};

struct EntryDBBaseUtil {
    std::aligned_storage<16, 8>::type state;
};

template <class Traits>
struct EntryDBBase : EntryDBBaseUtil, Traits::DBTraits {
    typedef typename Traits::EntryType EntryType;

    __declspec(align(128)) REntryCache<EntryType> ECache;
    __declspec(align(128)) std::aligned_storage<0x22500, 8>::type EStreamer;
    EntryBucketQueue<EntryType, 64> ReleaseQueue;

private:
    void ReleaseEntry(EntryType* apEntry, unsigned int auiStep);
};

enum EntryCacheTryReleaseResult {
    kReleased = 0,
    kStillInUse = 2,
    kAlreadyUncached = 3
};

}

namespace BSTextureDB {
struct DBTraits {
    static bool IsReleasable(const BSResource::ID& id, const NiPointer<NiTexture>& data);
    static void Destroy(NiPointer<NiTexture>& data);
};
}

typedef BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                 BSResource::EntryDB<BSTextureDB::DBTraits> > TextureEntryDBTraits;

extern "C" BSResource::EntryBase BSResource_REntryCache_deadbeef_NiTexture;

// src: PC_PDB_2019 0x1405506b0
template <>
void BSResource::EntryDBBase<TextureEntryDBTraits>::ReleaseEntry(EntryType* apEntry, unsigned int auiStep)
{
    const long writeLock = INT32_MIN;
    const long releasePending = 0x40000000;
    const long releasing = 0x70000000;
    const BSTAtomicValue<long> lockValue(writeLock);
    const BSTAtomicValue<long> unlocked(0);
    unsigned int result = static_cast<unsigned int>(ECache.lock.CompareExchange(lockValue, unlocked));
    if (result != 0)
        goto deferRelease;

    _mm_mfence();
    {
        result += kStillInUse;
        if (BSTextureDB::DBTraits::IsReleasable(apEntry->id, apEntry->Data)) {
            const BSTAtomicValue<long> releaseValue(releasing);
            const BSTAtomicValue<long> expected(releasePending);
            if (apEntry->state.CompareExchange(releaseValue, expected) == releasePending) {
                EntryType** entries = ECache.entries;
                const unsigned int mask = ECache.capacity - 1;
                unsigned int remaining = ECache.capacity;
                unsigned int slot = apEntry->id.file;
                result = kAlreadyUncached;
                slot &= mask;
                do {
                    EntryType* current = entries[slot];
                    if (current == apEntry) {
                        entries[slot] = static_cast<EntryType*>(&BSResource_REntryCache_deadbeef_NiTexture);
                        ++ECache.deletedCount;
                        --ECache.liveCount;
                        result = kReleased;
                        break;
                    }
                    if (!current)
                        remaining = 1;
                    else
                        slot = (slot * 5 + 1) & mask;
                } while (--remaining != 0);
            }
        }
    }
    _mm_mfence();
    ECache.lock.Exchange(0);
    if (result == kReleased || result == kAlreadyUncached) {
        BSTextureDB::DBTraits::Destroy(apEntry->Data);
        delete apEntry;
        return;
    }

deferRelease:
    ReleaseQueue.buckets[(auiStep - 1) & 63].Push(apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSTextureDB

// @f4 0x140550860  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESQuestStageItem_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct ListNode
{
    void* item;      // 00
    ListNode* next;  // 08

    void BSSimpleList_TESQuestStageItem_RemoveAll(void (*a_func)(ListNode*, void*), void* a_context);
};

void ListNode::BSSimpleList_TESQuestStageItem_RemoveAll(void (*apDeallocateFn)(ListNode*, void*), void* apArg)
{
    while (next) {
        ListNode* node = next;
        ListNode* following = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(next, apArg);
        } else if (ListNode* doomed = next) {
            doomed->BSSimpleList_TESQuestStageItem_RemoveAll(0, 0);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_TESQuestStageItem_RemoveAll

// @f4 0x140550930  gamebryo/corelibs/nimain/nitpointerlistbase.inl:16
namespace ns_NiTPointerListBase_RemoveAll_BSOcclusionShape {
struct ListNode
{
    ListNode* next;
    uint8_t unknown008[0x8];
    uint64_t unknown010;
};

struct Object
{
    ListNode* first;
    uint64_t unknown008;
    uint32_t unknown010;
};

void BSPointerAllocator_Deallocate(uint32_t* value, ListNode* node);

void NiTPointerListBase_RemoveAll_BSOcclusionShape(Object* object)
{
    ListNode* node = object->first;
    while (node)
    {
        ListNode* current = node;
        node = current->next;
        current->unknown010 = 0;
        BSPointerAllocator_Deallocate(&object->unknown010, current);
    }
    object->unknown010 = 0;
    object->first = nullptr;
    object->unknown008 = 0;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_BSOcclusionShape

// @f4 0x140550990  bsmain/BSPortalGraph.h:224
namespace ns_BSPortalGraph_RemoveAllOccluders {
struct ListNode
{
    ListNode* next;
    uint8_t unknown008[0x8];
    uint64_t unknown010;
};

struct BSPortalGraph
{
    uint8_t unknown000[0x10];
    ListNode* lOccluderList_m_pkHead;
    uint64_t lOccluderList_m_pkTail;
    uint32_t lOccluderList_m_kAllocator;
    void RemoveAllOccluders();
};

extern "C" void BSPointerAllocator_Deallocate(uint32_t* value, ListNode* node);

void BSPortalGraph::RemoveAllOccluders()
{
    ListNode* node = lOccluderList_m_pkHead;
    while (node)
    {
        ListNode* current = node;
        node = current->next;
        current->unknown010 = 0;
        BSPointerAllocator_Deallocate(&lOccluderList_m_kAllocator, current);
    }
    lOccluderList_m_kAllocator = 0;
    lOccluderList_m_pkHead = nullptr;
    lOccluderList_m_pkTail = 0;
}
}   // namespace ns_BSPortalGraph_RemoveAllOccluders

// @f4 0x1405509f0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSInputEnableManager {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BSInputEnableManager(Object* object, bool abFreeMemory)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSInputEnableManager

// @f4 0x140550a70  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18159
void IAnimationGraphManagerLoadingTask_SetDefaultTargets();

void ForceReloadLoadingTask_ReportTaskFinished(void)
{
    IAnimationGraphManagerLoadingTask_SetDefaultTargets();
    return;
}

// @f4 0x140550a80  bsdevices/BSInputEnableManager.h:357
namespace ns_BSInputEnableLayer_Reset {
struct BSInputEnableLayer;

struct BSInputEnableLayer
{
	unsigned int uiLayerID;
    void Reset();
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_ResetLayer(unsigned __int64, unsigned int);

void BSInputEnableLayer::Reset()
{
	BSInputEnableManager_ResetLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, uiLayerID);
}
}   // namespace ns_BSInputEnableLayer_Reset

// @f4 0x140550a90  bscore/BSPerformanceTimer.h:185
// Does nothing (an empty override or callback).
void BSPerformanceTimerManager_ResetAllTimers()
{
}

// @f4 0x140550aa0  bscore/BSTScatterTable.h:151
uint32_t BSTScatterTableKernel_RoundUp_BSTSetKeyValuePolicy(uint32_t count)
{
    uint32_t result = 1;
    uint32_t attempts = result + 30;
    if (count > result)
    {
        while (attempts-- != 0 && (result += result) < count)
        {
        }
    }
    return result;
}

// @f4 0x140550ad0  bscore/bsstring.h:813
void BSStringT_char_512_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_char_512_FixedLengthMemoryManagementPol_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_char_512_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_char_512_FixedLengthMemoryManagementPol_VSPrintF(target, format, args);
    va_end(args);
}

// @f4 0x140550b00  bscore/bsstring.h:813
void BSStringT_char_1024_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_char_1024_FixedLengthMemoryManagementPol_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_VSPrintF(target, format, args);
    va_end(args);
}

// @f4 0x140550b30  gamebryo/corelibs/nimain/NiStream.inl:119
// Saves an object's link ID to the stream: the ID the stream gave the object, written as four bytes.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
// src: RTTI (NiStream)
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;

    void SaveLinkID(const NiObject* object);   // SaveLinkID (src: CommonLibF4 NiStream.h, slot 0x0B)

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};


void NiStream::SaveLinkID(const NiObject* object)
{
    uint32_t linkID = GetLinkIDFromObject(object);
    ostr->Write(&linkID, sizeof(linkID));
}

// @f4 0x140550b70  bssystem/BSSystemFile.h:133
namespace ns_BSSystemFile_Seek {
int BSSystemFile_DoSeek(void*);

void BSSystemFile_Seek(void* apArg1)
{
    int result = BSSystemFile_DoSeek(apArg1);
    *((int*)apArg1) &= 0x80000000;
    *((int*)apArg1) |= result;
}
}   // namespace ns_BSSystemFile_Seek

// @f4 0x140550b90  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1718
namespace ns_OutputInfoStream_Seek {
// Seeks and reports the new position.  src: reasoned name
extern "C" int BSSystemFile_DoSeek(void* aField, int64_t aOffset, uint32_t aMode, void* aOut);

// The stream object.  src: reasoned name
struct OutputInfoStream
{
    char pad000[0x210];
    unsigned int File_uiFlags;  // 0x210
    void Seek(int64_t aOffset);
};

// Seeks and keeps the high flag bit.
// src: reasoned name
void OutputInfoStream::Seek(int64_t aiNumBytes)
{
    int64_t ulscratch;
    int result = BSSystemFile_DoSeek(&File_uiFlags, aiNumBytes, BSSystemFile::SM_CUR, &ulscratch);
    File_uiFlags = (File_uiFlags & 0x80000000) | result;
}
}   // namespace ns_OutputInfoStream_Seek

// @f4 0x140550bd0  bscore/bsstring.h:717
namespace ns_BSStringT_char_512_FixedLengthMemoryManagementPol_Set {
// src: PC_PDB_2019 0x140550bd0
template <class T, int N>
struct FixedLengthMemoryManagementPol {
    T cBuffer[N];
};

template <class T, int N, template <class, int> class Policy>
struct BSStringT : Policy<T, N> {
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const T* apString, unsigned __int64 auiMaxLen);
};

template <class T, int N, template <class, int> class Policy>
bool BSStringT<T, N, Policy>::Set(const T* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 len = apString ? strlen(apString) : 0;
    if (auiMaxLen == 0)
        auiMaxLen = len + 1;
    else
        ++auiMaxLen;
    if (auiMaxLen > sMaxLen) {
        pString = this->cBuffer;
        sMaxLen = N;
        if (auiMaxLen > N)
            auiMaxLen = N;
    }
    if (auiMaxLen <= len)
        len = auiMaxLen - 1;
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                unsigned __int64 count = len;
                if (sMaxLen < count)
                    count = sMaxLen;
                if (apString + len > pString && pString + count > apString)
                    memmove_s(pString, count, apString, len);
                else
                    memcpy_s(pString, count, apString, len);
                pString[len] = 0;
                unsigned short shortLen = 0xFFFF;
                if (len <= shortLen)
                    shortLen = (unsigned short)len;
                sLen = shortLen;
            } else {
                sLen = 0;
            }
        } else if (auiMaxLen) {
            pString[0] = 0;
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return len != 0;
}

template bool BSStringT<char, 512, FixedLengthMemoryManagementPol>::Set(const char* apString, unsigned __int64 auiMaxLen);
}   // namespace ns_BSStringT_char_512_FixedLengthMemoryManagementPol_Set

// @f4 0x140550cf0  bscore/bsstring.h:717
namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_Set {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* apDest, size_t auiDestSize, const void* apSrc,
    size_t auiCount);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* apDest, size_t auiDestSize, const void* apSrc,
    size_t auiCount);

template <class T, unsigned int SIZE>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[SIZE];  // +0x000
};

template <class T, unsigned int SIZE, template <class, unsigned int> class MemPol>
class BSStringT : public MemPol<T, SIZE>
{
public:
    bool Set(const T* apString, unsigned __int64 auiMaxLen);

    T* pString;       // +0x400
    uint16_t sLen;    // +0x408
    uint16_t sMaxLen; // +0x40a
};

// src: PC_PDB_2019 0x140550cf0
template <>
bool BSStringT<char, 1024, FixedLengthMemoryManagementPol>::Set(const char* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLen = apString ? strlen(apString) : 0;
    // auiMaxLen becomes the buffer size needed, terminator included
    if (auiMaxLen == 0)
        auiMaxLen = uiLen + 1;
    else
        ++auiMaxLen;

    if (auiMaxLen > sMaxLen)
    {
        pString = Buffer;
        sMaxLen = 1024;
        if (auiMaxLen > 1024)
            auiMaxLen = 1024;
    }
    if (auiMaxLen <= uiLen)
        uiLen = auiMaxLen - 1;

    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                unsigned __int64 uiDestSize = sMaxLen < uiLen ? sMaxLen : uiLen;
                if (apString + uiLen > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLen);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLen);
                pString[uiLen] = 0;
                uint16_t usLen = 0xFFFF;
                if (uiLen <= 0xFFFF)
                    usLen = (uint16_t)uiLen;
                sLen = usLen;
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxLen)
        {
            pString[0] = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return uiLen != 0;
}
}   // namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_Set

// @f4 0x140550e30  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetAllocSize {
struct BSScript_Variable;  // BSScript::Variable
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSScript_VariableArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140550e70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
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
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140551010  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140551440  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize {
namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
    };

    struct Variable
    {
        Variable() : type(0), value(0) {}

        TypeInfo type;      // 0x00
        uint64_t value;     // 0x08
    };
}

void BSScript_Variable_Cleanup(BSScript::Variable* variable);
bool BSScrapArrayAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                   uint32_t itemSize);

// Scrap-heap array of script variables.
class BSScript_VariableArrayScrap
{
public:
    bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(uint32_t newSize);
    void DestructItems(uint32_t index, uint32_t count);
    void ConstructItems(uint32_t index, uint32_t count)
    {
        BSScript::Variable* item = data + index;
        if (count)
        {
            uint64_t i = count;
            do
            {
                new (item) BSScript::Variable();
                ++item;
            } while (--i);
        }
    }
    void* scrapHeap;                // 0x00
    BSScript::Variable* data;       // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    uint32_t size;                  // 0x18
};

bool BSScript_VariableArrayScrap::BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
        {
            BSScript::Variable* item = data;
            uint32_t count = size;
            if (count)
            {
                uint64_t i = count;
                do
                {
                    BSScript_Variable_Cleanup(item);
                    ++item;
                } while (--i);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t cur = size;
        if (aiNewSize == cur)
        {
            ok = true;
        }
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(BSScript::Variable));
            else
                ok = BSScrapArrayAllocator_Reallocate(this, aiNewSize, cur, 0, 0, sizeof(BSScript::Variable));
            if (ok)
                ConstructItems(size, aiNewSize - size);
        }
        else if (aiNewSize < cur)
        {
            DestructItems(aiNewSize, cur - aiNewSize);
        }
        else
        {
            ConstructItems(cur, aiNewSize - cur);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize

// @f4 0x1405515b0  game/interface/menus/Console.h:64
namespace ns_Console_SetTargetNonRef3D {
struct NiAVObject
{
    virtual void Unk00();
    virtual void Release();

    long m_uiRefCount;
};

extern NiAVObject* Console_spNonRefPick3D;

void Console_SetTargetNonRef3D(NiAVObject* ap3D)
{
    NiAVObject* previous = Console_spNonRefPick3D;
    if (previous == ap3D)
        return;

    if (ap3D != 0)
        _InterlockedIncrement(&ap3D->m_uiRefCount);

    Console_spNonRefPick3D = ap3D;

    if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
        previous->Release();
}
}   // namespace ns_Console_SetTargetNonRef3D

// @f4 0x1405515f0  bsmain/IOManager.h:110
extern unsigned int BSTaskThread_sUpdateSleepValue;
void BSTaskThread_SetUpdateSleepValue(unsigned int value)
{
    BSTaskThread_sUpdateSleepValue = value;
}

// @f4 0x140551600  bsshader/ImageSpaceEffectScalableAmbientObscuranceCS.h:152

extern unsigned char ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
void ImageSpaceEffectScalableAmbientObscuranceCS::SetUseAsync(bool value)
{
    ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync = value;
}


// @f4 0x140551610  shared/facegen/BSFaceGenManager.h:167
namespace ns_BSFaceGenManager_SetUseEmotions {
struct BSFaceGenManager {
    char m_pad[0x34a4];
    unsigned char bEmotions;
    void SetUseEmotions(bool v);
};

void BSFaceGenManager::SetUseEmotions(bool abUseEmotions) { bEmotions = abUseEmotions; }
}   // namespace ns_BSFaceGenManager_SetUseEmotions

// @f4 0x140551620  shared/facegen/BSFaceGenManager.h:172
namespace ns_BSFaceGenManager_SetUseProceduralEyeBlinking {
struct BSFaceGenManager {
    char m_pad[0x34f0];
    unsigned char bUseProceduralEyeBlinking;
    void SetUseProceduralEyeBlinking(bool v);
};

void BSFaceGenManager::SetUseProceduralEyeBlinking(bool abUse) { bUseProceduralEyeBlinking = abUse; }
}   // namespace ns_BSFaceGenManager_SetUseProceduralEyeBlinking

// @f4 0x140551630  bscore/BSTScatterTable.h:79
// Does nothing (an empty override or callback).
void BSTScatterTableEntry_SetValue_BSFixedString_BSTSetKeyValuePolicy()
{
}

// @f4 0x140551640  bscore/bstset.h:34
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_BSFixedString_BSFixedString_SetValue()
{
}

// @f4 0x140551650  bsshader/ShadowSceneNode.h:546
extern uint8_t bEnableWetnessMaterials_uValue_str;

void ShadowSceneNode_SetWetnessLevel(uint64_t self, float afWetnessLevel)
{
    const uint8_t value1 = bEnableWetnessMaterials_uValue_str;
    if (!(value1 == 0)) {
        *reinterpret_cast<float*>(self + 0x2f8) = afWetnessLevel;
        return;
    }
    *reinterpret_cast<float*>(self + 0x2f8) = _mm_cvtss_f32(_mm_setzero_ps());
    return;
}

// @f4 0x140551670  shared/speedtree/BSTreeManager.h:101
namespace ns_BSTreeManager_SetWindDirection {
struct BSTreeManager
{
    unsigned __int64 unk00;
    unsigned __int64 pICamera;
    unsigned __int64 kSkinnedLock;
    unsigned __int64 kTreeLock;
    unsigned __int64 kSkinnedTreeList_pBuffer;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 kSortedVisibleTreeA_pBuffer;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 kTreeList_pBuffer;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 kWindDir;
    void SetWindDirection(const unsigned __int64* source);
};

void BSTreeManager::SetWindDirection(const unsigned __int64* arWindDir)
{
    kWindDir = *arWindDir;
}
}   // namespace ns_BSTreeManager_SetWindDirection

// @f4 0x140551680  bsshader/ShadowSceneNode.h:414
namespace ns_ShadowSceneNode_SetWireframe {
struct ShadowSceneNode {
    char m_pad[0x226];
    unsigned char bWireframe;
    void SetWireframe(bool v);
};

void ShadowSceneNode::SetWireframe(bool abTF) { bWireframe = abTF; }
}   // namespace ns_ShadowSceneNode_SetWireframe

// @f4 0x140551690  bsmain/Setting.h:366
namespace ns_SettingCollection_Setting_SettingFile {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* SettingCollection_Setting_SettingFile(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_SettingCollection_Setting_SettingFile

// @f4 0x1405516a0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_Swap_BSPointerHandle {
struct PointerArray {
    void* unk00;
    void** data;
};

void BSTArray_Swap_BSPointerHandle(PointerArray* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    void** items = array->data;

    void** firstSlot = &items[aiIndex1];
    void** secondSlot = &items[aiIndex2];

    void* firstValue = *firstSlot;
    void* secondValue = *secondSlot;

    *firstSlot = secondValue;
    *secondSlot = firstValue;
}
}   // namespace ns_BSTArray_Swap_BSPointerHandle

// @f4 0x1405516c0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Swap {
struct PointerArray {
    void* unk00;
    void** data;
};

void BSTArray_BSFixedString_BSScrapArrayAllocator_Swap(PointerArray* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    void** items = array->data;

    void** firstSlot = &items[aiIndex1];
    void** secondSlot = &items[aiIndex2];

    void* firstValue = *firstSlot;
    void* secondValue = *secondSlot;

    *firstSlot = secondValue;
    *secondSlot = firstValue;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Swap
