// Functions of shared/tesforms/objects/BGSArtObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>
#include "shared/EntryBase.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "BSFixedString.h"

// @f4 0x1402e5200  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSArtObject_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1402e5210  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSArtObject_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1402e5260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSArtObject_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSArtObject_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSArtObject_lambda_4b841932_operator_call

// @f4 0x1402e52b0  shared/tesforms/objects/BGSArtObject.cpp:41
uint64_t TESBoundObject_ctor();
uint64_t BGSKeywordForm_ctor(uint64_t);
uint64_t BGSModelMaterialSwap_ctor(uint64_t);

extern unsigned char BGSArtObject_vftable_TESBoundObject[];
extern unsigned char BGSArtObject_vftable_BaseFormComponent[];
extern unsigned char BGSArtObject_vftable_IKeywordFormBase[];
extern unsigned char BGSArtObject_vftable_BGSModelMaterialSwap[];

uint64_t BGSArtObject_ctor(uint64_t self)
{
    TESBoundObject_ctor();
    BGSKeywordForm_ctor(self + 0x68);
    BGSModelMaterialSwap_ctor(self + 0x88);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSArtObject_vftable_TESBoundObject);
    *reinterpret_cast<uint8_t*>(self + 0x1a) = 0x81;
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(BGSArtObject_vftable_BaseFormComponent);
    *reinterpret_cast<uint32_t*>(self + 0xc8) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x70) = reinterpret_cast<uintptr_t>(BGSArtObject_vftable_IKeywordFormBase);
    *reinterpret_cast<uint64_t*>(self + 0x88) = reinterpret_cast<uintptr_t>(BGSArtObject_vftable_BGSModelMaterialSwap);
    return self;
}

// @f4 0x1402e5340  shared/tesforms/objects/BGSArtObject.cpp:49
namespace ns_BGSArtObject_dtor {
struct BGSArtObject
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
	void** pVtable70;
	char pad78[0x10];
	void** pVtable88;
};
extern void* BGSArtObject_vftable_TESBoundObject[];
extern void* BGSArtObject_vftable_BaseFormComponent[];
extern void* BGSArtObject_vftable_IKeywordFormBase[];
extern void* BGSArtObject_vftable_BGSModelMaterialSwap[];
void TESForm_ClearData(BGSArtObject* apThis);
void BGSModelMaterialSwap_dtor(void* apThis);
void BGSKeywordForm_dtor(void* apThis);
void TESBoundObject_dtor(BGSArtObject* apThis);

void BGSArtObject_dtor(BGSArtObject* apThis)
{
	apThis->pVtable = BGSArtObject_vftable_TESBoundObject;
	apThis->pVtable68 = BGSArtObject_vftable_BaseFormComponent;
	apThis->pVtable70 = BGSArtObject_vftable_IKeywordFormBase;
	apThis->pVtable88 = BGSArtObject_vftable_BGSModelMaterialSwap;
	TESForm_ClearData(apThis);
	BGSModelMaterialSwap_dtor(&apThis->pVtable88);
	BGSKeywordForm_dtor(&apThis->pVtable68);
	TESBoundObject_dtor(apThis);
}
}   // namespace ns_BGSArtObject_dtor

// @f4 0x1402e57d0  shared/tesforms/objects/BGSArtObject.cpp:154
namespace ns_BGSArtObjectCloneTask_PollAvailableState {
// src: reasoned name
class NiNode;
struct BGSArtObjectCloneTask {
    char unknown000[0x34];
    uint32_t eState;
    char unknown038[0x88];
    NiNode* spClone;

    bool BGSArtObjectCloneTask_PollAvailableState() const;
};

// True when the object has an owner and is in state 5.
bool BGSArtObjectCloneTask::BGSArtObjectCloneTask_PollAvailableState() const
{
    return spClone && eState == 5;
}
}   // namespace ns_BGSArtObjectCloneTask_PollAvailableState

// @f4 0x1402e57f0  shared/tesforms/objects/BGSArtObject.cpp:106
namespace ns_BGSArtObjectCloneTask_Create {
class BGSArtObject;
// The clone task created here is a reference-counted engine object whose first virtual
// slot disposes of it when the last reference goes away.
struct BGSArtObjectCloneTask {
    virtual void dispose(int) = 0;

    unsigned char reserved[0x28];
    volatile long refCount;  // +0x30
};

struct CloneTaskSlot {
    BGSArtObjectCloneTask* task;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* object, uint32_t* state);
void* MemoryManager_Allocate(void* allocator, uint32_t size, uint32_t alignment, bool aligned);
void* BGSArtObjectCloneTask_ctor(void* object, void* source);
void* QueuedFile_QueueMe(void* object);
}

// Creates a fresh clone task for source and installs it in the slot, releasing the
// previous task when its last reference is dropped.  // src: RTTI (BGSArtObjectCloneTask)
void* BGSArtObjectCloneTask_Create(CloneTaskSlot* slot, BGSArtObject* apArtObject)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* created = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    if (created)
        created = BGSArtObjectCloneTask_ctor(created, apArtObject);

    BGSArtObjectCloneTask* previous = slot->task;
    if (previous != created) {
        if (created)
            _InterlockedIncrement(&reinterpret_cast<BGSArtObjectCloneTask*>(created)->refCount);
        slot->task = static_cast<BGSArtObjectCloneTask*>(created);
        if (previous) {
            long remaining = _InterlockedDecrement(&previous->refCount);
            if (remaining == 0)
                previous->dispose(1);
        }
    }
    return QueuedFile_QueueMe(slot->task);
}
}   // namespace ns_BGSArtObjectCloneTask_Create

// @f4 0x1402e5890  shared/tesforms/objects/BGSArtObject.cpp:113
namespace ns_BGSArtObjectCloneTask_DoRequestHandles {
// addr: 0x1402e5890
// src: public symbol name BGSArtObjectCloneTask::DoRequestHandles, PC_PDB_2019 0x1402e5890

struct EntryQueue {
    char unknown000[0x18];
    void BSResource_EntryQueue_Push_NiNode(EntryBase* entry);
};

struct ModelDB {
    char unknown000[0x88700];
    EntryQueue queues[512];
    volatile uint32_t queueIndex;
};


struct ArgsType {
    uint64_t unknown000;
    uint8_t flags;
};

struct ModelHandle {
    EntryBase* entry;
};

struct BGSArtObject {
    char unknown000[0x88];
    char model[1];
};

struct BGSArtObjectCloneTask;

extern "C" BSFixedString* BSFixedString_ctor(BSFixedString* s);
extern "C" void BSFixedString_dtor(BSFixedString* s);
extern ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern "C" int TESModelDB_Request(void* model, ModelHandle* handle, BGSArtObjectCloneTask* file, const ArgsType* args);
extern "C" void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_Add(BGSArtObjectCloneTask* task, ModelHandle* handle, bool pending, BSFixedString* name);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase* entry);

struct BGSArtObjectCloneTask {
    char unknown000[0xb8];
    BGSArtObject* pArtObject;
    void BGSArtObjectCloneTask_DoRequestHandles();
};

void BGSArtObjectCloneTask::BGSArtObjectCloneTask_DoRequestHandles()
{
    ModelHandle modelHandle;
    ArgsType args;
    modelHandle.entry = 0;
    BGSArtObject* art = pArtObject;
    void* model = art ? art->model : 0;
    args.unknown000 = 0;
    args.flags = (args.flags & 0xfd) | 0x3d;
    int result = TESModelDB_Request(model, &modelHandle, this, &args);
    if (result == 6 || result == 0) {
        BSFixedString name;
        BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_Add(this, &modelHandle, result == 6, BSFixedString_ctor(&name));
        BSFixedString_dtor(&name);
    }
    EntryBase* entry = modelHandle.entry;
    if (entry) {
        ModelDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            uint32_t prev = db->queueIndex;
            prev += 511;
            prev = ((prev & 511) ? prev : prev) & 511;
            db->queues[prev].BSResource_EntryQueue_Push_NiNode(entry);
        }
    }
}
}   // namespace ns_BGSArtObjectCloneTask_DoRequestHandles

// @f4 0x1402e5970  shared/tesforms/objects/BGSArtObject.cpp:124
extern "C" void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern "C" void BackgroundProcessThread_AddTask(void* self, void* arg);

struct BGSArtObjectCloneTask_DoOnCollectionFinished_Struct {
    uint8_t unk00[0x34];
    uint32_t unk34;
    uint8_t unk38[0x50];
    uint32_t unk88;
    uint8_t unk8c[0x4];
    void* unk90;
    uint8_t unk98[0x10];
    uint32_t unka8;
};

extern "C" void BGSArtObjectCloneTask_DoOnCollectionFinished(BGSArtObjectCloneTask_DoOnCollectionFinished_Struct* self)
{
    if (self->unka8 == 0)
        return;
    void** slot;
    if ((self->unk88 & 0x80000000U) != 0)
        slot = &self->unk90;
    else
        slot = reinterpret_cast<void**>(self->unk90);
    if (*slot == nullptr)
        return;
    if (self->unk34 == 6)
        return;
    void* global = BSTSingletonSDMBase_pinstanceS_ModelLoader;
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0x1300);
    BackgroundProcessThread_AddTask(obj, self);
}

// @f4 0x1402e59c0  shared/tesforms/objects/BGSArtObject.cpp:132
namespace ns_BGSArtObjectCloneTask_Process {
struct RefObject
{
    void** vtable;
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(T* p) throw() : m_pObject(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p)
        {
            long count0 = _InterlockedDecrement(&p->refCount);
            if (count0 == 0)
                ((void (*)(T*))p->vtable[1])(p);
        }
    }
    NiPointer& operator=(NiPointer const& other) throw()
    {
        T* old = m_pObject;
        T* p = other.m_pObject;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            m_pObject = p;
            if (old)
            {
                long prev = _InterlockedExchangeAdd(&old->refCount, -1);
                --prev;
                if (prev == 0)
                    ((void (*)(T*))old->vtable[1])(old);
            }
        }
        _mm_mfence();
        return *this;
    }
};

struct NiAVObject : RefObject
{
};

struct FaceGenSubobject
{
    void** vtable;
};

struct BGSArtObject
{
    void** vtable;
    char pad70[0x68];
    FaceGenSubobject faceGen;
    char pad78[0x10];
    void* materialSwap;
};

extern "C" void BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(void*, void*, void*, void*, void*);
extern "C" void BSFaceGenUtils_ApplyBlendedSkinTintToObject(void*);
extern void* PlayerChildKeyword_pForm;

class BGSArtObjectCloneTask
{
protected:
    virtual bool Process() throw();
    char pad0[0xb0];
    BGSArtObject* pArtObject;
    NiPointer<NiAVObject> spClone;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1402e59c0
bool BGSArtObjectCloneTask::Process() throw()
{
    if (pArtObject)
    {
        NiPointer<NiAVObject> sp3d;
        ((void (*)(BGSArtObject*, void*, NiPointer<NiAVObject>*, void*))
            pArtObject->vtable[0x270 / 8])(pArtObject, 0, &sp3d, 0);
        NiAVObject* p3d = sp3d.m_pObject;

        NiAVObject* clone = (NiAVObject*)
            ((void* (*)(NiAVObject*))p3d->vtable[0x20 / 8])(p3d);
        if (clone)
            _InterlockedIncrement(&clone->refCount);

        void* swap = pArtObject ? &pArtObject->materialSwap : 0;
        BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(clone, swap, 0, 0, 0);

        void** faceVtbl = *(void***)((char*)pArtObject + 0x70);
        bool hasFaceGen = ((bool (*)(void*, void*, void*))faceVtbl[1])(
            (char*)pArtObject + 0x70, PlayerChildKeyword_pForm, 0);
        if (hasFaceGen)
            BSFaceGenUtils_ApplyBlendedSkinTintToObject(clone);

        NiPointer<NiAVObject>* dst = &spClone;
        NiAVObject* old = dst->m_pObject;
        if (old != clone)
        {
            if (clone)
                _InterlockedIncrement(&clone->refCount);
            dst->m_pObject = clone;
            if (old)
            {
                long prev = _InterlockedExchangeAdd(&old->refCount, -1);
                --prev;
                if (prev == 0)
                    ((void (*)(NiAVObject*))old->vtable[1])(old);
            }
        }
        _mm_mfence();

        if (clone)
        {
            long prev = _InterlockedExchangeAdd(&clone->refCount, -1);
            --prev;
            if (prev == 0)
                ((void (*)(NiAVObject*))clone->vtable[1])(clone);
        }
    }
    return false;
}
}   // namespace ns_BGSArtObjectCloneTask_Process

// @f4 0x1402e5b00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSArtObject_lambda_52f0f12f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSArtObject_lambda_52f0f12f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSArtObject_lambda_52f0f12f_operator_call

// @f4 0x1402e5b80  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSArtObject_lambda_949c7b0e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1402e5bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSArtObject_lambda_9fb19220_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSArtObject_lambda_9fb19220_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSArtObject_lambda_9fb19220_operator_call

// @f4 0x1402e5c40  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSArtObject_lambda_9fb19220_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1402e5cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSArtObject_lambda_1be21d53_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSArtObject_lambda_1be21d53_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSArtObject_lambda_1be21d53_operator_call

// @f4 0x1402e5d10  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSArtObject_lambda_1be21d53_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1402e5e20  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_52f0f12f {
struct ResourceEntry {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry {
    ResourceEntry* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry* pHeap;
        HandleEntry Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apStreamer, ResourceEntry* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x1402e5e20
uint32_t BSQueuedResourceCollection::ProcessBusyHandles(const RescheduleFunctor& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_52f0f12f

// @f4 0x1402e5f40  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_9fb19220 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    } HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* BSResource_Streamer_PopMatchingEntry_NiNode(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (BSResource_Streamer_PopMatchingEntry_NiNode(&streamer, resource, args)) {
                    BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::ProcessBusyHandles()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_9fb19220

// @f4 0x1402e60c0  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_ctor {
// The texture collection's virtual table and the table stored in its 0x60 slot.
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_1_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSModelDB_1_IEntryDB[];

struct UnkCollectionEntry
{
    uint64_t unk00;
};

struct UnkCollection
{
    const void* const* vtable; // 0x00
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
    const void* const* unk60;  // 0x60
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t unk88;            // 0x88
    uint32_t unk8C;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    UnkCollectionEntry unkA8; // 0xA8
    uint32_t unkB0;            // 0xB0
};

void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(UnkCollection* object);
void* BSTArrayBase_ctor(uint32_t*);

void* BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_ctor(UnkCollection* object)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(object);

    object->vtable = BSQueuedResourceCollection_vftable_BSModelDB_1_QueuedFile;
    object->unk60 = BSQueuedResourceCollection_vftable_BSModelDB_1_IEntryDB;
    object->unk88 = 0x80000000;
    BSTArrayBase_ctor((uint32_t*)&object->unkA8);
    object->unkB0 = 0xffffffff;

    return object;
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_ctor

// @f4 0x1402e6110  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSModelDB_24 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BSModelDB_1(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BSModelDB_24

// @f4 0x1402e6140  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BSModelDB_1(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}

// @f4 0x1402e6170  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSArtObject_129_ctor {
class BGSArtObject;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSArtObject, 129>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(129, this);
}
}   // namespace ns_ConcreteFormFactory_BGSArtObject_129_ctor

// @f4 0x1402e61e0  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_1 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_3(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_1(Object* destination, Object* aRhs)
{
    destination->unknown000 = aRhs->unknown000;
    aRhs->unknown000 = 0;
    BSFixedString_ctor_3(destination->unknown008, aRhs->unknown008);
    destination->unknown010 = aRhs->unknown010;
    aRhs->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_1

// @f4 0x1402e6230  bsmain/BSQueuedResourceCollection.h:104
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_1_NiPointer_NiNode {
void BSFixedString_ctor_3(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_1_NiPointer_NiNode(void** apThis, void** amHandle, void* amName)
{
	apThis[0] = *amHandle;
	*amHandle = 0;
	BSFixedString_ctor_3(apThis + 1, amName);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSModelDB_1_NiPointer_NiNode

// @f4 0x1402e6270
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_dtor {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear_BSModelDB_1(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x20.  src: reasoned name
struct Member88 {
    char unknown000[0x20];
    ArrayCount count;
    ~Member88() { BSTArray_Clear_BSModelDB_1(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner();
};

// The members and the base are torn down.
Owner::~Owner()
{
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_1_dtor

// @f4 0x1402e62c0  bscore/BSTArray.inl:155
void BSTArray_Clear_BSModelDB_1(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BSModelDB_1(void* apArg1)
{
    BSTArray_Clear_BSModelDB_1(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}

// @f4 0x1402e62e0
namespace ns_BSTSmallArray_dtor_BSModelDB_1 {
void BSTArray_Clear_BSModelDB_1(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BSModelDB_1(void* apArg1)
{
    BSTArray_Clear_BSModelDB_1(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20));
}
}   // namespace ns_BSTSmallArray_dtor_BSModelDB_1

// @f4 0x1402e6300  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSArtObject_129_dtor {
class BGSArtObject;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSArtObject, 129>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(129);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSArtObject_129_dtor

// @f4 0x1402e6360  bsmain/BSQueuedResourceCollection.h:117
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_1 {
// addr: 0x1402e6360
// src: PC_PDB_2019 0x1402e6360
// src: reasoned layout

// One ring queue of pending entries.
struct EntryQueue {
    char unknown000[0x18];
};

// Model database with a ring of 512 release queues and the current queue index.
struct ModelDB {
    char unknown000[0x88700];
    EntryQueue queues[512];
    volatile uint32_t queueIndex;
};


extern ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSFixedString_dtor(BSFixedString* str);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase* entry);
void BSResource_EntryQueue_Push_NiNode(EntryQueue* queue, EntryBase* entry);

// Handle entry: resource handle, name, next busy index.
struct HandleEntry {
    EntryBase* handle;
    BSFixedString name;
    uint32_t nextBusy;

    void BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_1();
};

// Releases the name, then pushes the entry onto the previous release queue when requested.
void HandleEntry::BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_1()
{
    BSFixedString_dtor(&name);
    EntryBase* entry = handle;
    if (entry) {
        ModelDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            uint32_t prev = db->queueIndex;
            prev += 511;
            prev = ((prev & 511) ? prev : prev) & 511;
            BSResource_EntryQueue_Push_NiNode(&db->queues[prev], entry);
        }
    }
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_1

// @f4 0x1402e63d0  gamebryo/corelibs/nimain/nismartpointer.h:155
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_BGSArtObjectCloneTask_operator_assign(RefCounted** apThis, RefCounted* apObject)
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

// @f4 0x1402e6470
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSModelDB_1 {
// src: PC_PDB_2019 0x1402e6470
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::scalar deleting destructor

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSModelDB_1(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA, a one-slot small array of handle entries
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear_BSModelDB_1(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint32_t count;
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>
struct ModelQueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~ModelQueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
ModelQueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BSModelDB_1(ModelQueuedCollection* self, unsigned int flags) {
    self->~ModelQueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSModelDB_1

// @f4 0x1402e6500
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSArtObject_129_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSArtObject;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSArtObject, 129>* ConcreteFormFactory_BGSArtObject_129_scalar_deleting_dtor(ConcreteFormFactory<BGSArtObject, 129>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSArtObject, 129>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSArtObject_129_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e6570
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSArtObject_129_84_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSArtObject;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSArtObject, 129>* ConcreteObjectFormFactory_BGSArtObject_129_84_4_scalar_deleting_dtor(ConcreteFormFactory<BGSArtObject, 129>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSArtObject, 129>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSArtObject_129_84_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e65e0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSArtObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSArtObject_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSArtObject_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1402e6640
namespace ns_BGSArtObjectCloneTask_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSArtObjectCloneTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSArtObjectCloneTask_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSArtObjectCloneTask_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSArtObjectCloneTask_scalar_deleting_dtor

// @f4 0x1402e66a0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_1(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSModelDB_1(void* object, uint32_t flags)
{
    BSQueuedResourceCollection_HandleEntry_dtor_BSModelDB_1(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1402e68d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSModelDB_1 {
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
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSModelDB_1();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSModelDB_1()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BSModelDB_1

// @f4 0x1402e69f0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSArtObject_129_Create {
class MemoryManager;
class BGSArtObject;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSArtObject* BGSArtObject_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSArtObject, static_cast<ENUM_FORM_ID>(129)> {
public:
    virtual BGSArtObject* Create();
};

// src: RTTI identifies the form factory specialization.
BGSArtObject* ConcreteFormFactory<BGSArtObject, static_cast<ENUM_FORM_ID>(129)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xd0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSArtObject_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSArtObject_129_Create

// @f4 0x1402e6af0  bsmain/BSQueuedResourceCollection.h:237
void BSTArray_Clear_BSModelDB_1(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BSModelDB_1(void* apArg1)
{
    BSTArray_Clear_BSModelDB_1((uint8_t*)apArg1 + 0x88, true);
}

// @f4 0x1402e6b00  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BSModelDB_1 {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_9fb19220(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BSModelDB_1(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_9fb19220(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BSModelDB_1

// @f4 0x1402e6b20  bsmain/BSQueuedResourceCollection.h:234
// addr: 0x1402e6b20
// src: public symbol PC_PDB_2019 0x1402e6b20
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,1>::DoGetBusyHandleCount()

struct QueuedEntry {
    char pad00[0xC];
    volatile uint32_t uiFlags;
};

struct QueuedElement {
    QueuedEntry* pEntry;
    void* pData;
    uint32_t uiNext;
    uint32_t pad14;
};

struct QueuedElementArray {
    uint32_t uiCapacity;
    uint32_t pad04;
    union {
        QueuedElement* pHeap;
        char kLocal[sizeof(QueuedElement)];
    };
};

struct LocalBSQueuedResourceCollection {
    void* vtable;
    char pad08[0x70];
    uint32_t uiBusyCount;
    char pad7C[0xC];
    QueuedElementArray kElements;
    char padA8[0x8];
    uint32_t BusyList;
};

unsigned int BSQueuedResourceCollection_DoGetBusyHandleCount_BSModelDB_1(LocalBSQueuedResourceCollection* self)
{
    uint32_t* pLink = &self->BusyList;
    uint32_t index;
    while ((index = *pLink) != 0xFFFFFFFFu) {
        QueuedElement* pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement*)self->kElements.kLocal : self->kElements.pHeap;
        QueuedEntry* pEntry = pData[index].pEntry;
        bool bBusy = false;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            bBusy = state == 0x10000000u || state == 0x20000000u;
        }
        if (bBusy) {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement*)self->kElements.kLocal : self->kElements.pHeap;
            pLink = &pData[index].uiNext;
        } else {
            pData = (self->kElements.uiCapacity & 0x80000000u) ? (QueuedElement*)self->kElements.kLocal : self->kElements.pHeap;
            *pLink = pData[index].uiNext;
            --self->uiBusyCount;
        }
    }
    return self->uiBusyCount;
}

// @f4 0x1402e6bc0  bsmain/BSQueuedResourceCollection.h:213
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_52f0f12f(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue_BSModelDB_1(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_52f0f12f(apThis, &iValue);
}

// @f4 0x1402e6be0  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSModelDB_1 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush_BSModelDB_1(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_BSModelDB, field, object->unknown00f);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSModelDB_1

// @f4 0x1402e6c00  bsmain/BSQueuedResourceCollection.h:249
namespace ns_BSQueuedResourceCollection_ForceLoad_BSModelDB_1 {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_9fb19220(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad_BSModelDB_1(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_9fb19220(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_ForceLoad_BSModelDB_1

// @f4 0x1402e6c20  bsmain/BSQueuedResourceCollection.h:182
namespace ns_BSQueuedResourceCollection_GenerateKey_BSModelDB_1 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSModelDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1402e6c20
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BSModelDB_1

// @f4 0x1402e6c70  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSArtObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSArtObjectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x81);
}

// @f4 0x1402e6c80  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSArtObject_129_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSArtObject_129_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSArtObject_129_GetFormName

// @f4 0x1402e6c90  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSArtObject_129_84_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSArtObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSArtObjectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSArtObject_129_84_4_GetObjectCategory

// @f4 0x1402e6ca0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSArtObject_129_84_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSArtObject_129_84_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSArtObject_129_84_4_GetObjectName

// @f4 0x1402e6cb0  shared/formcomponents/TESForm.h:234
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSArtObject factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSArtObjectFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x54);
}

// @f4 0x1402e6cc0  bsmain/BSQueuedResourceCollection.h:244
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl_BSModelDB_1_NiNode()
{
}

// @f4 0x1402e6cd0  bsmain/BSQueuedResourceCollection.h:227
struct Obj { char m_pad[1]; };
Obj* BSQueuedResourceCollection_QRequestedHandles_BGSArtObject(Obj* self) { return (Obj*)(self + 0x88); }

// @f4 0x1402e6ce0  gamebryo/corelibs/nimain/nismartpointer.h:82
class ReferencedObject {
public:
  virtual ~ReferencedObject();
};
// src: reasoned — releases an intrusive reference and deletes the last owner.
void ReleaseReferencedObject(void *context, ReferencedObject *object) {
  (void)context;
  if (object && _InterlockedDecrement(reinterpret_cast<long *>(
                    reinterpret_cast<uint8_t *>(object) + 0x30)) == 0) {
    delete object;
  }
}

// @f4 0x1429c0f40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSArtObject[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSArtObject()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSArtObject, 0);
}

// @f4 0x1429c0f50  shared/tesforms/objects/BGSArtObject.cpp:36
extern void* sArtObjectFactory;
extern void* ConcreteObjectFormFactory_BGSArtObject_129_84_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sArtObjectFactory();
int atexit_atonexit(void (*apFunc)());

void init_sArtObjectFactory()
{
	IFormFactory_RegisterFormFactory(0x81, &sArtObjectFactory);
	sArtObjectFactory = ConcreteObjectFormFactory_BGSArtObject_129_84_4_vftable;
	atexit_atonexit(atexit_sArtObjectFactory);
}
