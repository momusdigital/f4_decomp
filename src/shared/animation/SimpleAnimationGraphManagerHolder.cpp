// Functions of shared/animation/SimpleAnimationGraphManagerHolder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/Group.h"
#include "shared/ManagedObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "fields/SimpleAnimationGraphManagerHolder.h"
#include "enums/BS_TASK_STATE.h"

// @f4 0x1408216e0  shared/animation/SimpleAnimationGraphManagerHolder.cpp:65
namespace ns_SimpleAnimationGraphManagerHolder_ctor {
struct SimpleAnimationGraphManagerHolder
{
	void** pVtable;
	unsigned __int64 spAnimationGraphManager;
	unsigned __int64 spLoadingTask;
};
extern void* SimpleAnimationGraphManagerHolder_vftable[];
void IAnimationGraphManagerHolder_ctor(SimpleAnimationGraphManagerHolder* apThis);

SimpleAnimationGraphManagerHolder* SimpleAnimationGraphManagerHolder_ctor(SimpleAnimationGraphManagerHolder* apThis)
{
	IAnimationGraphManagerHolder_ctor(apThis);
	apThis->pVtable = SimpleAnimationGraphManagerHolder_vftable;
	apThis->spAnimationGraphManager = 0;
	apThis->spLoadingTask = 0;
	return apThis;
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_ctor

// @f4 0x140821720  shared/animation/SimpleAnimationGraphManagerHolder.cpp:70
namespace ns_SimpleAnimationGraphManagerHolder_dtor {
struct SimpleAnimationGraphManagerHolder;
struct BSAnimationGraphManager;
struct SimpleAnimationGraphManagerLoadingTask;

struct SimpleAnimationGraphManagerHolder
{
    void* m0; // +0x0
    BSAnimationGraphManager* spAnimationGraphManager_pPtr; // +0x8
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask; // +0x10
};

struct BSAnimationGraphManager
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct SimpleAnimationGraphManagerLoadingTask
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern unsigned char SimpleAnimationGraphManagerHolder_vftable[];
void IAnimationGraphManagerHolder_dtor(void*);
void SimpleAnimationGraphManagerHolder_ClearLoadingTask(SimpleAnimationGraphManagerHolder*);

void SimpleAnimationGraphManagerHolder_dtor(SimpleAnimationGraphManagerHolder* apArg1)
{
    apArg1->m0 = SimpleAnimationGraphManagerHolder_vftable;
    SimpleAnimationGraphManagerHolder_ClearLoadingTask(apArg1);
    if (apArg1->spAnimationGraphManager_pPtr != 0)
    {
        BSAnimationGraphManager* value2 = apArg1->spAnimationGraphManager_pPtr;
        apArg1->spAnimationGraphManager_pPtr = 0;
        long count0 = _InterlockedDecrement((long*)&value2->uiRefCount);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (apArg1->spLoadingTask != 0)
    {
        SimpleAnimationGraphManagerLoadingTask* value4 = apArg1->spLoadingTask;
        if (_InterlockedDecrement((long*)&apArg1->spLoadingTask->iRefCount) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->spAnimationGraphManager_pPtr != 0)
    {
        BSAnimationGraphManager* value6 = apArg1->spAnimationGraphManager_pPtr;
        if (_InterlockedDecrement((long*)&apArg1->spAnimationGraphManager_pPtr->uiRefCount) == 0)
        {
            value6->vf0(1);
        }
    }
    IAnimationGraphManagerHolder_dtor(apArg1);
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_dtor

// @f4 0x140821a80  shared/animation/SimpleAnimationGraphManagerHolder.cpp:118
namespace ns_SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask {
// SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask: whether the pointer at +0x10 is set.
// src: reasoned (name unknown)
class SimpleAnimationGraphManagerLoadingTask;
struct SimpleAnimationGraphManagerHolder {
    uint64_t unk00;  // 00
    uint64_t spAnimationGraphManager;  // 08
    SimpleAnimationGraphManagerLoadingTask*    spLoadingTask;  // 10

    bool SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask();
};

bool SimpleAnimationGraphManagerHolder::SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask()
{
    return spLoadingTask != 0;
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask

// @f4 0x140821a90  shared/animation/SimpleAnimationGraphManagerHolder.cpp:125
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x310];
    uint32_t state;  // 310
};

// src: reasoned name. An object holding the record at +0x10.
struct StateHolder {
    char unk00[0x10];
    Record* record;  // 10
};

// src: reasoned name. True when there is no record or its state is 3.
bool SimpleAnimationGraphManagerHolder_IsAnimationLoadingComplete(const StateHolder* holder)
{
    Record* record = holder->record;
    if (!record || record->state == 3) {
        return true;
    }
    return false;
}

// @f4 0x140821ab0  shared/animation/SimpleAnimationGraphManagerHolder.cpp:131
namespace ns_SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask {
void SimpleAnimationGraphManagerHolder_ClearLoadingTask();

void SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(void)
{
    SimpleAnimationGraphManagerHolder_ClearLoadingTask();
    return;
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask

// @f4 0x140821ac0  shared/animation/SimpleAnimationGraphManagerHolder.cpp:140
namespace ns_SimpleAnimationGraphManagerHolder_GetAnimationGraphManagerImpl {
struct SimpleAnimationGraphManagerHolder {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

extern "C" bool SimpleAnimationGraphManagerHolder_GetAnimationGraphManagerImpl(const SimpleAnimationGraphManagerHolder* self, SimpleAnimationGraphManagerHolder** arspAnimGraphMgr)
{
    SimpleAnimationGraphManagerHolder* incoming = *(SimpleAnimationGraphManagerHolder* *)&((fields::SimpleAnimationGraphManagerHolder *)self)->spAnimationGraphManager_pPtr;
    SimpleAnimationGraphManagerHolder* cur = *arspAnimGraphMgr;
    if (incoming != cur) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *arspAnimGraphMgr = incoming;
        if (cur != nullptr) {
            if (_InterlockedDecrement(&cur->refCount) == 0) {
                typedef void (*Dtor)(SimpleAnimationGraphManagerHolder*, int);
                Dtor dtor = reinterpret_cast<Dtor>(cur->vtable[0]);
                dtor(cur, 1);
            }
        }
    }
    return *arspAnimGraphMgr != nullptr;
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_GetAnimationGraphManagerImpl

// @f4 0x140821b10  shared/animation/SimpleAnimationGraphManagerHolder.cpp:149
namespace ns_SimpleAnimationGraphManagerHolder_SetAnimationGraphManagerImpl {
// Reference-counted object base: the count sits at +0x08 and the virtual
// destructor is the first vtable slot.
struct NiRefObject
{
    virtual void DeleteThis(int freeMemory);  // 0x00
    long refCount;                             // 0x08
};

// Smart pointer that keeps a reference on the object it holds.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (object != old)
        {
            if (object)
                _InterlockedIncrement(&object->refCount);
            m_pObject = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return *this;
    }

    T* m_pObject;  // 0x00
};

// Preloads the animation graph of a loaded object.
// src: RTTI ExtraAnimGraphPreload
class ExtraAnimGraphPreload
{
public:
    virtual bool SimpleAnimationGraphManagerHolder_SetAnimationGraphManagerImpl(NiPointer<NiRefObject>* graph);  // slot 5

    NiPointer<NiRefObject> m_spGraph;  // 0x08
};

void SimpleAnimationGraphManagerHolder_ClearLoadingTask(ExtraAnimGraphPreload* self);

bool ExtraAnimGraphPreload::SimpleAnimationGraphManagerHolder_SetAnimationGraphManagerImpl(NiPointer<NiRefObject>* arspAnimGraphMgr)
{
    m_spGraph = arspAnimGraphMgr->m_pObject;
    if (!m_spGraph.m_pObject)
        SimpleAnimationGraphManagerHolder_ClearLoadingTask(this);
    return true;
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_SetAnimationGraphManagerImpl

// @f4 0x140821b70  shared/animation/SimpleAnimationGraphManagerHolder.cpp:159
namespace ns_SimpleAnimationGraphManagerHolder_ConstructAnimationGraph {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class BShkbAnimationGraph
{
public:
    virtual void* Delete(uint32_t flags);

    uint32_t uiRefCount;
    char body[0x3c4];
};

BShkbAnimationGraph* BShkbAnimationGraph_ctor(BShkbAnimationGraph* self, int a, int b);

class SimpleAnimationGraphManagerHolder
{
public:
    virtual void v0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual bool SimpleAnimationGraphManagerHolder_ConstructAnimationGraph(BShkbAnimationGraph** out);
};

bool SimpleAnimationGraphManagerHolder::SimpleAnimationGraphManagerHolder_ConstructAnimationGraph(BShkbAnimationGraph** aspAnimGraph)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BShkbAnimationGraph* graph = (BShkbAnimationGraph*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x3d0, 0x10, true);
    BShkbAnimationGraph* created = graph ? BShkbAnimationGraph_ctor(graph, 0, 0) : 0;
    BShkbAnimationGraph* old = *aspAnimGraph;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement((long*)&created->uiRefCount);
        *aspAnimGraph = created;
        if (old && _InterlockedDecrement((long*)&old->uiRefCount) == 0)
            old->Delete(1);
    }
    return *aspAnimGraph != 0;
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_ConstructAnimationGraph

// @f4 0x140821c10  shared/animation/SimpleAnimationGraphManagerHolder.cpp:165
// Does nothing (an empty override or callback).
void SimpleAnimationGraphManagerHolder_BackgroundTaskFinishedLoading()
{
}

// @f4 0x140821c20  shared/animation/SimpleAnimationGraphManagerHolder.cpp:169
namespace ns_SimpleAnimationGraphManagerHolder_ClearLoadingTask {
struct SimpleAnimationGraphManagerHolder;
struct SimpleAnimationGraphManagerLoadingTask;

struct SimpleAnimationGraphManagerHolder
{
    uint8_t pad0[0x10];
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask; // +0x10
    void ClearLoadingTask();
};

struct SimpleAnimationGraphManagerLoadingTask
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
    uint8_t pad34[0x2dc];
    int uiState; // +0x310
};


void IAnimationGraphManagerLoadingTask_CancelLoadingTask(void*);
extern "C" __declspec(dllimport) void __stdcall Sleep(int);

void SimpleAnimationGraphManagerHolder::ClearLoadingTask()
{
    if (spLoadingTask != 0)
    {
        if (spLoadingTask->uiState != 3)
        {
            IAnimationGraphManagerLoadingTask_CancelLoadingTask(spLoadingTask);
        }
        if (spLoadingTask->uiState != 4)
        {
            int cur = 0;
            while (spLoadingTask->uiState != 3)
            {
                int value4;
                int value5;
                if ((unsigned int)cur < 0x2710)
                {
                    value4 = cur + 1;
                    value5 = 0;
                }
                else
                {
                    value4 = cur;
                    value5 = 1;
                }
                Sleep(value5);
                cur = value4;
            }
        }
    }
    if (spLoadingTask != 0)
    {
        SimpleAnimationGraphManagerLoadingTask* value6 = spLoadingTask;
        spLoadingTask = 0;
        long count0 = _InterlockedDecrement((long*)&value6->iRefCount);
        if (count0 == 0)
        {
            value6->vf0(1);
            return;
        }
    }
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_ClearLoadingTask

// @f4 0x140821cd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SimpleAnimationGraphManagerHolder_lambda_add39a4f_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool SimpleAnimationGraphManagerHolder_lambda_add39a4f_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_lambda_add39a4f_operator_call

// @f4 0x140821d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SimpleAnimationGraphManagerHolder_lambda_16bc7d47_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SimpleAnimationGraphManagerHolder_lambda_16bc7d47_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SimpleAnimationGraphManagerHolder_lambda_16bc7d47_operator_call

// @f4 0x140821db0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SimpleAnimationGraphManagerHolder_lambda_16bc7d47_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SimpleAnimationGraphManagerHolder_lambda_16bc7d47_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SimpleAnimationGraphManagerHolder_lambda_16bc7d47_helper_func_cdecl

// @f4 0x140821e10  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_16bc7d47 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_lambda_16bc7d47(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_16bc7d47

// @f4 0x140821f10  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_add39a4f {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_add39a4f(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_add39a4f

// @f4 0x1408220e0  shared/animation/SimpleAnimationGraphManagerHolder.cpp:36
namespace ns_SimpleAnimationGraphManagerLoadingTask_ctor {
struct SimpleAnimationGraphManagerLoadingTask;

struct SimpleAnimationGraphManagerLoadingTask
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x2b0];
	unsigned __int64 rSimpleAnimGraphHolder;
};

extern void* SimpleAnimationGraphManagerLoadingTask_vftable_QueuedFile[];
extern void* SimpleAnimationGraphManagerLoadingTask_vftable_BSResource[];
void IAnimationGraphManagerLoadingTask_ctor_BSScrapArray(SimpleAnimationGraphManagerLoadingTask*, unsigned __int64, unsigned int);

SimpleAnimationGraphManagerLoadingTask* SimpleAnimationGraphManagerLoadingTask_ctor(SimpleAnimationGraphManagerLoadingTask* apThis, unsigned __int64 arSimpleAnimGraphHolder, unsigned __int64 arProjectFilenameA, unsigned int aePriority)
{
	IAnimationGraphManagerLoadingTask_ctor_BSScrapArray(apThis, arProjectFilenameA, (unsigned int)aePriority);
	apThis->rSimpleAnimGraphHolder = arSimpleAnimGraphHolder;
	apThis->pVtable = SimpleAnimationGraphManagerLoadingTask_vftable_QueuedFile;
	apThis->pVtable60 = SimpleAnimationGraphManagerLoadingTask_vftable_BSResource;
	return apThis;
}
}   // namespace ns_SimpleAnimationGraphManagerLoadingTask_ctor

// @f4 0x140822150  shared/animation/SimpleAnimationGraphManagerHolder.cpp:40
namespace ns_SimpleAnimationGraphManagerLoadingTask_dtor {
extern "C" void* SimpleAnimationGraphManagerLoadingTask_vftable_QueuedFile;
extern "C" void* SimpleAnimationGraphManagerLoadingTask_vftable_BSResource;
extern "C" void IAnimationGraphManagerLoadingTask_CancelLoadingTask(void* self);
extern "C" void IAnimationGraphManagerLoadingTask_dtor(void* self);

extern "C" void SimpleAnimationGraphManagerLoadingTask_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    int32_t state = *reinterpret_cast<int32_t*>(p + 0x34);
    *reinterpret_cast<void**>(p) = &SimpleAnimationGraphManagerLoadingTask_vftable_QueuedFile;
    *reinterpret_cast<void**>(p + 0x60) = &SimpleAnimationGraphManagerLoadingTask_vftable_BSResource;
    if (state < 4) {
        IAnimationGraphManagerLoadingTask_CancelLoadingTask(self);
    }
    IAnimationGraphManagerLoadingTask_dtor(self);
}
}   // namespace ns_SimpleAnimationGraphManagerLoadingTask_dtor

// @f4 0x140822190  gamebryo/corelibs/nimain/nismartpointer.h:155
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_SimpleAnimationGraphManagerLoadingTask_operator_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}

// @f4 0x140822200
namespace ns_SimpleAnimationGraphManagerHolder_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void SimpleAnimationGraphManagerHolder_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SimpleAnimationGraphManagerHolder_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    SimpleAnimationGraphManagerHolder_dtor(apArg1, apArg2);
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
}   // namespace ns_SimpleAnimationGraphManagerHolder_scalar_deleting_dtor

// @f4 0x140822260
namespace ns_SimpleAnimationGraphManagerLoadingTask_scalar_deleting_dtor {
struct SimpleAnimationGraphManagerLoadingTask;

struct SimpleAnimationGraphManagerLoadingTask
{
    void* m0; // +0x0
    uint8_t pad8[0x2c];
    int eState; // +0x34
    uint8_t pad38[0x28];
    void* m60; // +0x60
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char SimpleAnimationGraphManagerLoadingTask_vftable_QueuedFile[];
extern unsigned char SimpleAnimationGraphManagerLoadingTask_vftable_BSResource[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* IAnimationGraphManagerLoadingTask_dtor(SimpleAnimationGraphManagerLoadingTask*);
void* IAnimationGraphManagerLoadingTask_CancelLoadingTask(SimpleAnimationGraphManagerLoadingTask*, int);
void* MemoryManager_Deallocate(void*, SimpleAnimationGraphManagerLoadingTask*, int);
void* MemoryManager_UpdateInitState(void*, void*);

SimpleAnimationGraphManagerLoadingTask* SimpleAnimationGraphManagerLoadingTask_scalar_deleting_dtor(SimpleAnimationGraphManagerLoadingTask* apArg1, int apArg2)
{
    apArg1->m0 = SimpleAnimationGraphManagerLoadingTask_vftable_QueuedFile;
    apArg1->m60 = SimpleAnimationGraphManagerLoadingTask_vftable_BSResource;
    if (apArg1->eState < BS_TASK_STATE_FINISHED)
    {
        IAnimationGraphManagerLoadingTask_CancelLoadingTask(apArg1, apArg2);
    }
    IAnimationGraphManagerLoadingTask_dtor(apArg1);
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
}   // namespace ns_SimpleAnimationGraphManagerLoadingTask_scalar_deleting_dtor

// @f4 0x1408222f0  shared/animation/SimpleAnimationGraphManagerHolder.cpp:48
// src: reasoned name. An object with a void* field at +0x318.
struct FieldHolder_ptr_318 {
    char unk00[0x318];
    void* field;  // 318
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* SimpleAnimationGraphManagerLoadingTask_GetGraphManagerToLoad(const FieldHolder_ptr_318* holder)
{
    return holder->field;
}

// @f4 0x140822300  bsmain/IOManager.h:458
// src: unknown; tests whether the state value at +0x34 has reached 4.
struct StateRecord
{
    uint8_t header[0x34];
    int32_t state;      // +0x34
};

bool IOTask_GetTaskFinished(const StateRecord* record)
{
    return record->state >= 4;
}

// @f4 0x140822310  shared/animation/IAnimationGraphManagerHolder.h:283
bool IAnimationGraphManagerLoadingTask_QAborted(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x310) == 0x4u;
}

// @f4 0x140822320  shared/animation/IAnimationGraphManagerHolder.h:282
bool IAnimationGraphManagerLoadingTask_QCompleted(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x310) == 0x3u;
}

// @f4 0x140822330  gamebryo/corelibs/nimain/nismartpointer.h:82
// src: reasoned name. A counted object (count at +0x30, deleted through its virtual destructor at zero).
class CountedAt30 {
public:
    virtual ~CountedAt30();

    char unk08[0x28];  // 08
    long refCount;     // 30
};

// src: reasoned name (one instance of a release template; the first parameter is the unused owner). Drops one
// reference and deletes the object at zero.
void NiPointer_SimpleAnimationGraphManagerLoadingTask_Release(void* owner, CountedAt30* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
}

// @f4 0x140822350  shared/animation/SimpleAnimationGraphManagerHolder.cpp:53
extern "C" bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* self);

struct Cls {
    uint8_t unk00[0x318];
    void* ptr318;
};

extern "C" void SimpleAnimationGraphManagerLoadingTask_ReportTaskFinished(Cls* self)
{
    if (IAnimationGraphManagerHolder_HasAnimationGraphManager(self->ptr318)) {
        void* p = self->ptr318;
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[3])(p, 0);
    }
    void* p = self->ptr318;
    void** vt = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*)>(vt[0x1a])(p);
}

// @f4 0x142a6caa0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SimpleAnimationGraphManagerHolder {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_SimpleAnimationGraphManagerHolder;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_SimpleAnimationGraphManagerHolder(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_SimpleAnimationGraphManagerHolder);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_SimpleAnimationGraphManagerHolder

// @f4 0x142a6cab0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SimpleAnimationGraphManagerHolder[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SimpleAnimationGraphManagerHolder()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SimpleAnimationGraphManagerHolder, 0);
}

// @f4 0x142bc2b20
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_SimpleAnimationGraphManagerHolder()
{
}
