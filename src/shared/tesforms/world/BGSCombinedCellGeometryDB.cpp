// Functions of shared/tesforms/world/BGSCombinedCellGeometryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <atomic>
#include <cstring>
#include <Windows.h>
#include <emmintrin.h>
#include <windows.h>
#include "BSTEventSource.h"
#include <type_traits>
#include "shared/BSTAtomicValue.h"
#include "shared/BlockTree.h"
#include "shared/Bucket.h"
#include "shared/Container.h"
#include "shared/Ctrl.h"
#include "shared/Cursor.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/EntryNode.h"
#include "shared/Group.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedRef.h"
#include "shared/Part.h"
#include "shared/PointerBlockPool.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolState.h"
#include "shared/QueuedFile.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SlotBlock.h"
#include "shared/StreamRequest.h"
#include "shared/StreamRequestKey.h"
#include "shared/TreeBlock.h"
#include "shared/TreeNode.h"
#include "shared/VolInt.h"
#include "shared/CriticalSection.h"
#include "shared/NoOpFunctor.h"
#include "shared/NiRefObj.h"
#include "NiPointer.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/TESModel.h"
#include "types/NiNode.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSFadeNode.h"
#include "enums/BSContainer.h"
#include "enums/BSResource.h"
#include "shared/IOTask.h"

// @f4 0x14035bf00  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSCombinedCellGeometryDB_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14035bf20  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSCombinedCellGeometryDB_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSCombinedCellGeometryDB_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14035bf60  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSCombinedCellGeometryDB_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14035bf70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCombinedCellGeometryDB_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCombinedCellGeometryDB_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_3917b636_operator_call

// @f4 0x14035bfc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombinedCellGeometryDB_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSCombinedCellGeometryDB_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_4b841932_operator_call

// @f4 0x14035c010  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2468
namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor {
// src: reasoned name; an entry with two cleared pointers and six default flags.
struct Entry
{
    Entry();

    void* unk00;        // 0x00
    uint8_t flag0 : 1;  // 0x08
    uint8_t flag1 : 1;
    uint8_t flag2 : 1;
    uint8_t flag3 : 1;
    uint8_t flag4 : 1;
    uint8_t flag5 : 1;
    uint8_t unk8e : 2;
    void* unk10;        // 0x10
};

// Clears both pointers and sets the default flags.
Entry::Entry()
{
    unk00 = nullptr;
    flag0 = 1;
    flag1 = 0;
    flag2 = 1;
    flag3 = 1;
    flag4 = 0;
    flag5 = 1;
    void** tail = &unk10;
    *tail = nullptr;
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor

// @f4 0x14035c030  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2472
namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_NiPointer {
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType::ArgsType
// src: PC_PDB_2019 0x14035c030
struct LoadTask
{
    unsigned char reserved[0x30];
    volatile long refCount;
};

struct OwnerPointer
{
    LoadTask* ptr;
};

struct BaseFlags
{
    unsigned char f0 : 1;
    unsigned char f1 : 1;
    unsigned char f2 : 1;
    unsigned char f3 : 1;
    unsigned char f4 : 1;
    unsigned char f5 : 1;
    unsigned char : 2;
};

struct ArgsType
{
    unsigned int zeroLow;                // +0x00
    unsigned int zeroHigh;               // +0x04
    BaseFlags flags;           // +0x08
    unsigned char reserved[7];
    OwnerPointer spOwner;      // +0x10
};

ArgsType* BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_NiPointer(ArgsType* self, const OwnerPointer* arspOwner)
{
    self->zeroLow = 0;
    self->zeroHigh = 0;
    self->flags.f0 = 1;
    self->flags.f1 = 0;
    self->flags.f2 = 1;
    self->flags.f3 = 1;
    self->flags.f4 = 0;
    self->flags.f5 = 1;

    self->spOwner.ptr = arspOwner->ptr;

    LoadTask* owner = arspOwner->ptr;
    if (owner != nullptr)
        _InterlockedIncrement(&owner->refCount);

    self->spOwner.ptr = owner;
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_NiPointer

// @f4 0x14035c070  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2476
struct Counted {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t refCount;
};

struct HandleInfo {
    uint32_t id;
    uint32_t extra;
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
    uint8_t bit2 : 1;
    uint8_t bit3 : 1;
    uint8_t bit4 : 1;
    uint8_t bit5 : 1;
    Counted* object;

    HandleInfo(const HandleInfo& other);
};

HandleInfo::HandleInfo(const HandleInfo& other)
{
    id = other.id;
    extra = other.extra;
    bit0 = other.bit0;
    bit1 = other.bit1;
    bit2 = other.bit2;
    bit3 = other.bit3;
    bit4 = other.bit4;
    bit5 = other.bit5;
    object = other.object;
    Counted* held = other.object;
    if (held) {
        _InterlockedIncrement((long*)&held->refCount);
    }
    object = held;
}

// @f4 0x14035c100  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2484
namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor {
struct RefCounted {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Container {
    uint8_t unk00[0x10];
    RefCounted* ptr;
};

extern "C" {
    typedef void (*BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor_Destructor)(RefCounted* self, int);
}

extern "C" void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor(Container* rcx)
{
    Container* self = rcx;
    RefCounted* obj = self->ptr;

    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            void** vtable = obj->vtable;
            BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor_Destructor dtor = (BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor_Destructor)vtable[0];
            dtor(obj, 1);
        }
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_dtor

// @f4 0x14035c130  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2478
namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign {
struct IOTask {
    virtual void unk00(int flags) = 0;

    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
};

struct RefPtr {
    IOTask* ptr;

    RefPtr& operator=(const RefPtr& rhs)
    {
        IOTask* current = ptr;
        if (current != rhs.ptr) {
            IOTask* incoming = rhs.ptr;
            if (incoming != 0) {
                _InterlockedIncrement(&incoming->iRefCount);
            }
            ptr = incoming;
            if (current != 0) {
                if (_InterlockedDecrement(&current->iRefCount) == 0) {
                    current->unk00(1);
                }
            }
        }
        return *this;
    }
};

struct Flags {
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
    uint8_t bit2 : 1;
    uint8_t bit3 : 1;
    uint8_t bit4 : 1;
    uint8_t bit5 : 1;
    uint8_t unk06 : 2;
};

struct Record {
    uint32_t field00;
    uint32_t unk04;
    Flags flags;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    RefPtr object;
};

Record* BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign(Record* dest, const Record* arRhs)
{
    dest->field00 = arRhs->field00;
    dest->unk04 = arRhs->unk04;

    dest->flags.bit0 = arRhs->flags.bit0;
    dest->flags.bit1 = arRhs->flags.bit1;
    dest->flags.bit2 = arRhs->flags.bit2;
    dest->flags.bit3 = arRhs->flags.bit3;
    dest->flags.bit4 = arRhs->flags.bit4;
    dest->flags.bit5 = arRhs->flags.bit5;

    dest->object = arRhs->object;
    return dest;
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign

// @f4 0x14035c240  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2492
namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor {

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

// A reference-counted object whose count sits at +0x30; it deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero.
class IOTask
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

	void* iKey;  // 08
	void* pLeft;  // 10
	void* pRight;  // 18
	void* ppRoot;  // 20
	void* uiParentAndBlack;  // 28
	volatile long m_refCount;  // 30
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +8 (count at +0x30, deleted through its first virtual, the deleting destructor).
struct StorageType
{
	NiPointer<NiRefObject>        m_first;   // 0
	NiPointer<IOTask> m_second;  // 8

	void BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void StorageType::BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_dtor

// @f4 0x14035c290  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2494
namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_operator_assign {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void Unused0();
    virtual void Destroy();                 // +8
    volatile long refCount;                 // 0x08
};

class IOTask
{
public:
    virtual void* Delete(uint32_t flags);   // +0
    char pad08[0x28];
    volatile long refCount;                 // 0x30
};

struct Handles
{
    NiRefObject* first;
    IOTask* second;

    Handles* BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_operator_assign(Handles* other);
};

Handles* Handles::BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_operator_assign(Handles* arRhs)
{
    NiRefObject* oldFirst = first;
    NiRefObject* newFirst = arRhs->first;
    if (oldFirst != newFirst)
    {
        if (newFirst)
            _InterlockedIncrement(&newFirst->refCount);
        first = newFirst;
        if (oldFirst && AtomicDecrement(&oldFirst->refCount) == 0)
            oldFirst->Destroy();
    }
    IOTask* oldSecond = second;
    IOTask* newSecond = arRhs->second;
    if (oldSecond != newSecond)
    {
        if (newSecond)
            _InterlockedIncrement(&newSecond->refCount);
        second = newSecond;
        if (oldSecond && AtomicDecrement(&oldSecond->refCount) == 0)
            oldSecond->Delete(1);
    }
    return this;
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_operator_assign

// @f4 0x14035c350  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2513
namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Create {
struct Object;
struct ArgsType;
struct LoadTask;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
};

struct ArgsType
{
    uint8_t pad0[0x10];
    LoadTask* m10; // +0x10
};

struct LoadTask
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
    int eState; // +0x34
    uint8_t pad38[0xf4];
    int m12c; // +0x12c
};


extern void* BSTSingletonSDMBase_pinstanceS_Unpacker;
void* BGSCombinedCellGeometryDB_Unpacker_AddTask(void*, void*);
void* BSModelDB_DBTraits_Create(void*, void*, void*, void*, void*);

void BGSCombinedCellGeometryDB_ModelDB_DBTraits_Create(void* arspStream, void* apNameText, ArgsType* apArg3, Object* arStorage)
{
    int tmp;
    BSModelDB_DBTraits_Create(arspStream, apNameText, apArg3, arStorage, &tmp);
    if (arStorage->m8 != (void*)apArg3->m10)
    {
        void* value4 = apArg3->m10;
        Object4* value5 = arStorage->m8;
        if (apArg3->m10 != 0)
        {
            void* value2 = apArg3->m10;
            void* value3 = arStorage->m8;
            _InterlockedIncrement((long*)&apArg3->m10->m30);
            value4 = value2;
            value5 = (Object4*)value3;
        }
        arStorage->m8 = (Object4*)value4;
        if (value5 != 0)
        {
            if (_InterlockedDecrement((long*)&value5->iRefCount) == 0)
            {
                value5->vf0(1);
            }
        }
    }
    if (arStorage->m8->eState != 6)
    {
        _InterlockedIncrement((long*)&arStorage->m8->m12c);
        BGSCombinedCellGeometryDB_Unpacker_AddTask(BSTSingletonSDMBase_pinstanceS_Unpacker, arStorage);
    }
    if (arStorage->m8 != 0)
    {
        Object4* value9 = arStorage->m8;
        arStorage->m8 = 0;
        if (_InterlockedDecrement((long*)&value9->iRefCount) == 0)
        {
            value9->vf0(1);
        }
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Create

// @f4 0x14035c3f0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2531
namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Destroy {
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class IOTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void BGSCombinedCellGeometryDB_ModelDB_DBTraits_Destroy(uint64_t arStorage)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arStorage);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arStorage) = 0;
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->DeleteThis();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arStorage + 0x8);
    if (!(value401 == 0)) {
        *reinterpret_cast<uint64_t*>(arStorage + 0x8) = 0;
        const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value401)->value));
        if (!(atomicValue571 != 0)) {
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<IOTask*>(value401)->Invoke(1);
        }
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Destroy

// @f4 0x14035c450  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2537
// Always true (a trivial override).
bool BGSCombinedCellGeometryDB_ModelDB_DBTraits_IsReleasable()
{
    return true;
}

// @f4 0x14035c460  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:788
namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_ctor {
class QueuedFile;
// BGSCombinedCellGeometryDB::ModelDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BGSCombinedCellGeometryDB::ModelDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BGSCombinedCellGeometryDB_ModelDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BGSCombinedCellGeometryDB_ModelDB_IEntryDB[];
extern const void* const BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_vftable_QueuedFile[];
extern const void* const BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_vftable_BSResource[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BGSCombinedCellGeometryDB::ModelDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
QueuedHandles* ConstructBGSCombinedCellGeometryDB_ModelDB_QueuedHandles(QueuedHandles* handles, void* aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(handles, aePriority, apParent, false);
    handles->vtable = BSQueuedResourceCollection_vftable_BGSCombinedCellGeometryDB_ModelDB_QueuedFile;
    handles->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BGSCombinedCellGeometryDB_ModelDB_IEntryDB;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_vftable_QueuedFile;
    handles->postFlushNotifyVtable = BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_vftable_BSResource;
    return handles;
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_ctor

// @f4 0x14035d080  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:803
namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_GetDescription {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// The NIF combiner's task queue; the queued count sits at +0xc0.  src: STRING "Queued %u NIFs for combination."
struct QueuedHandles {
    char unknown000[0xc0];
    unsigned int queuedCount;

    bool BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_GetDescription(char* buffer, unsigned int bufferSize);
};

// Writes the queue's status line.
bool QueuedHandles::BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_GetDescription(char* apDescription, unsigned int aiSize)
{
    FormatTextBuffer(apDescription, aiSize, "Queued %u NIFs for combination.", queuedCount);
    return true;
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_GetDescription

// @f4 0x14035d0b0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:812
namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_DoOnChildrenFinished {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class IOTask
{
public:
    virtual ~IOTask();

    char pad08[0x34 - 0x08];
    volatile long iState;          // +34
};

class QueuedFile : public IOTask
{
public:
    bool QQueueing() const;
};

class IOManager
{
public:
    unsigned int GetThreadID() const;
    bool RemoveTask(IOTask* apTask);
};

extern "C" IOManager* pIOManager_2;   // IOManager singleton

namespace BSResource
{
    enum ErrorCode { };

    template <class StorageType, class CArgs>
    class Entry
    {
    public:
        char pad00[0x0c];
        volatile unsigned int uiFlags;   // +0C, bits 28-30 hold the load state
    };

    template <class T, class DB>
    class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<typename Traits::StorageType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
        typedef RHandleType<EntryType, EntryDB<Traits> > HandleType;

        ErrorCode Force(const HandleType& arHandle);
    };
}

class BGSCombinedCellGeometryDB
{
public:
    class ModelDB
    {
    public:
        struct DBTraits
        {
            struct StorageType;
        };
        class QueuedHandles;
    };
};

typedef BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> ModelEntryDB;
extern "C" ModelEntryDB* BSTSingletonSDMBase_pinstanceS_ModelDB;   // EntryDB<ModelDB::DBTraits>::pinstanceS

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T* GetData() { return (uiCapacityAndLocal & 0x80000000) ? reinterpret_cast<T*>(LocalData) : pHeap; }
    T& operator[](unsigned int i) { return GetData()[i]; }
    unsigned int GetSize() const { return uiSize; }

    unsigned int uiCapacityAndLocal;              // +00, top bit set: elements are stored locally
    union
    {
        T* pHeap;
        char LocalData[sizeof(T) * N];
    };                                            // +08
    unsigned int uiSize;
};

template <class DB, unsigned int N>
class BSQueuedResourceCollection : public QueuedFile
{
public:
    struct QueuedHandle
    {
        typename DB::HandleType Handle;
        void* pUnk08;
        void* pUnk10;
    };

    char pad38[0x78 - 0x38];
    unsigned int uiPending;                       // +78
    char pad7C[0x88 - 0x7C];
    BSTSmallArray<QueuedHandle, N> Handles;       // +88
};

class BGSCombinedCellGeometryDB::ModelDB::QueuedHandles : public BSQueuedResourceCollection<ModelEntryDB, 2>
{
protected:
    virtual void DoOnChildrenFinished();
};

// src: PC_PDB_2019 0x14035d0b0
void BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::DoOnChildrenFinished()
{
    const long iOldState = iState;
    if (!QQueueing() && (unsigned long)iOldState <= 1 && _InterlockedCompareExchange(&iState, 3, iOldState) == iOldState)
    {
        _mm_mfence();
        const unsigned int uiThreadID = GetCurrentThreadId();
        if (uiThreadID == pIOManager_2->GetThreadID())
        {
            unsigned int uiRemaining = uiPending;
            const unsigned int uiCount = Handles.GetSize();
            for (unsigned int i = 0; uiRemaining && i < uiCount; ++i)
            {
                const ModelEntryDB::EntryType* pEntry = Handles[i].Handle.pEntry;
                if (pEntry)
                {
                    const unsigned int uiState = pEntry->uiFlags & 0x70000000;
                    if (uiState == 0x10000000 || uiState == 0x20000000)
                    {
                        BSTSingletonSDMBase_pinstanceS_ModelDB->Force(Handles[i].Handle);
                        --uiRemaining;
                    }
                }
            }
            uiPending = 0;
        }
        if (uiPending == 0)
        {
            iState = 5;
            if (iOldState == 1)
                pIOManager_2->RemoveTask(this);
        }
        else
        {
            iState = iOldState;
        }
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_DoOnChildrenFinished

// @f4 0x14035d1f0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:796
// Does nothing (an empty override or callback).
void BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_OnErrorImpl()
{
}

// @f4 0x14035d200  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:678
namespace ns_BGSCombinedCellGeometryDB_Data_dtor {
extern "C" void BSTScatterTableBase_dtor_NiPointer_NiNode(void* self);
extern "C" void BSTScatterTableBase_dtor_BSFadeNode(void* self);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0x58];
    RefCounted* ptr60;
    uint8_t unk68[0x30];
};

extern "C" void BGSCombinedCellGeometryDB_Data_dtor(Cls* self)
{
    RefCounted* p = self->ptr60;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted*)>(p->vtable[1])(p);
        }
    }
    BSTScatterTableBase_dtor_NiPointer_NiNode(reinterpret_cast<uint8_t*>(self) + 0x38);
    BSTScatterTableBase_dtor_BSFadeNode(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_dtor

// @f4 0x14035d240  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:676
namespace ns_BGSCombinedCellGeometryDB_Data_ctor {
// Stand-in for the 0x28-byte block of the owner that has its own initialiser.
struct InnerBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
};

// Stand-in for the object being set up.
struct Data
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t CloneMap_uiSize;
    uint32_t CloneMap_uiFree;
    uint32_t CloneMap_uiLastFree;
    void* CloneMap_pTerminator;
    uint32_t unk20;
    uint32_t unk24;
    void* CloneMap_pTable;
    uint32_t unk30;
    uint32_t unk34;
    InnerBlock unk38;
    void* PhysicsNode;
};

extern uint32_t BSTScatterTableKernel_deadbeef_BSFadeNode;
void BSTScatterTableBase_ctor_NiPointer_NiNode(InnerBlock* block);

// Clears the counters and the links and sets up the embedded block.
Data* BGSCombinedCellGeometryDB_Data_ctor(Data* self)
{
    self->CloneMap_pTerminator = &BSTScatterTableKernel_deadbeef_BSFadeNode;
    self->CloneMap_uiSize = 0;
    self->CloneMap_uiFree = 0;
    self->CloneMap_uiLastFree = 0;
    self->CloneMap_pTable = 0;
    BSTScatterTableBase_ctor_NiPointer_NiNode(&self->unk38);
    self->PhysicsNode = 0;
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_ctor

// @f4 0x14035d2a0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:687
namespace ns_BGSCombinedCellGeometryDB_DBTraits_Destroy {
extern uint8_t MemoryManager_Instance_cbuffer[];   // the block allocator
extern int32_t MemoryManager_Instance_uiinitFence;     // its init state, 2 once ready

void MemoryManager_UpdateInitState(void* allocator, int32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);
void BSTScatterTableBase_dtor_NiPointer_NiNode(void* member);
void BSTScatterTableBase_dtor_BSFadeNode(void* member);

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: reasoned
struct Data
{
    uint64_t               unk00;
    uint8_t                list08[0x30]; // 0x08
    uint8_t                list38[0x28]; // 0x38
    NiRefObject* object;       // 0x60
};

// src: reasoned
struct Holder
{
    void BGSCombinedCellGeometryDB_DBTraits_Destroy();

    Data* data; // 0x00
};

// Destroys the held data and returns its block to the allocator.
void Holder::BGSCombinedCellGeometryDB_DBTraits_Destroy()
{
    Data* d = data;
    if (d)
    {
        NiRefObject* object = d->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
        BSTScatterTableBase_dtor_NiPointer_NiNode(d->list38);
        BSTScatterTableBase_dtor_BSFadeNode(d->list08);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, d, 0);
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_DBTraits_Destroy

// @f4 0x14035d320  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:693
// Always true (a trivial override).
bool BGSCombinedCellGeometryDB_DBTraits_IsReleasable()
{
    return true;
}

// @f4 0x14035db90  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1732
namespace ns_BGSCombinedCellGeometryDB_PreloadGrid {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CDX;
void BGSCombinedCellGeometryDB_CDX_PreloadGrid(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned int);

void BGSCombinedCellGeometryDB_PreloadGrid(unsigned int aFormID, int aStartCellX, int aStartCellY, unsigned __int64 apWorldSpace, unsigned int aePriority)
{
	BGSCombinedCellGeometryDB_CDX_PreloadGrid(BSTSingletonSDMBase_pinstanceS_CDX, (unsigned int)aFormID, (unsigned int)aStartCellX, (unsigned int)aStartCellY, apWorldSpace, (unsigned int)aePriority);
}
}   // namespace ns_BGSCombinedCellGeometryDB_PreloadGrid

// @f4 0x14035dbc0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2333
namespace ns_BGSCombinedCellGeometryDB_PurgeCache {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;

void BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_FlushReleases_bool(void*, uint32_t);
void BSResource_EntryDB_FlushReleases_bool(void*, uint32_t);

void BGSCombinedCellGeometryDB_PurgeCache(bool abMemoryPass)
{
    if (BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB != 0) {
        BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_FlushReleases_bool(BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB, abMemoryPass);
    }
    if (BSTSingletonSDMBase_pinstanceS_ModelDB != 0) {
        BSResource_EntryDB_FlushReleases_bool(BSTSingletonSDMBase_pinstanceS_ModelDB, abMemoryPass);
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_PurgeCache

// @f4 0x14035dc10  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2548
namespace ns_BGSCombinedCellGeometryDB_RegisterResourceIndexList {
struct CombinedCellGeometryIndex;

struct GeometryEntryCursor
{
    uint64_t* index;
};

extern CombinedCellGeometryIndex BSTSingletonSDMOpStaticBuffer_cBuffer_CDX;
extern CombinedCellGeometryIndex* BSTSingletonSDMBase_pinstanceS_CDX;

CombinedCellGeometryIndex* BGSCombinedCellGeometryDB_CDX_ctor(CombinedCellGeometryIndex* storage);
void BSResource_TraverseNameTextList_lambda_f7517336(const char* cellNames, const GeometryEntryCursor& cursor);

void BGSCombinedCellGeometryDB_RegisterResourceIndexList(const char* apNameTextList, uint64_t firstIndex)
{
    if (!BSTSingletonSDMBase_pinstanceS_CDX)
        BSTSingletonSDMBase_pinstanceS_CDX = BGSCombinedCellGeometryDB_CDX_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_CDX);

    uint64_t index = firstIndex;
    GeometryEntryCursor cursor = { &index };
    BSResource_TraverseNameTextList_lambda_f7517336(apNameTextList, cursor);
}
}   // namespace ns_BGSCombinedCellGeometryDB_RegisterResourceIndexList

// @f4 0x14035dcd0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2313
namespace ns_BGSCombinedCellGeometryDB_InitSDM {
// Initialises the geometry databases' single instances and points the
// model database at the resource root location.

extern void *BSResource_GetLocationRoot(void **locationOut, bool useOverride);
extern void *BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_ctor(void *buffer);
extern void *BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ctor(void *buffer);
extern void *BGSCombinedCellGeometryDB_CDX_ctor(void *buffer);
extern void *BGSCombinedCellGeometryDB_Unpacker_ctor(void *buffer);

extern void *BSTSingletonSDMBase_pinstanceS_ModelDB;      // model database instance
extern void *BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;      // resource index list instance
extern void *BSTSingletonSDMBase_pinstanceS_CDX;      // cell data extractor instance
extern void *BSTSingletonSDMBase_pinstanceS_Unpacker;      // unpacker instance
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ModelDB[];  // model database static buffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_EntryDB_BGSCombinedCellGeometryDB[];  // resource index list static buffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_CDX[];  // cell data extractor static buffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_Unpacker[];  // unpacker static buffer

// Entry database of the combined cell geometry model; only the root
// location belongs to this function.  // src: PDB 1.10.155
struct CombinedCellGeometryModelDB {
  unsigned char unk000[0x100];
  void *pRootLocation;
};

void BGSCombinedCellGeometryDB_InitSDM(void) {
  void *proot;  // filled in by GetLocationRoot

  BSResource_GetLocationRoot(&proot, false);

  CombinedCellGeometryModelDB *pModelDB =
      (CombinedCellGeometryModelDB *)BSTSingletonSDMBase_pinstanceS_ModelDB;
  if (!pModelDB) {
    pModelDB = (CombinedCellGeometryModelDB *)BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ModelDB);
    BSTSingletonSDMBase_pinstanceS_ModelDB = pModelDB;
  }
  pModelDB->pRootLocation = proot;

  if (!BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB)
    BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB = BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_EntryDB_BGSCombinedCellGeometryDB);
  if (!BSTSingletonSDMBase_pinstanceS_CDX)
    BSTSingletonSDMBase_pinstanceS_CDX = BGSCombinedCellGeometryDB_CDX_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_CDX);
  if (!BSTSingletonSDMBase_pinstanceS_Unpacker)
    BSTSingletonSDMBase_pinstanceS_Unpacker = BGSCombinedCellGeometryDB_Unpacker_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_Unpacker);
}
}   // namespace ns_BGSCombinedCellGeometryDB_InitSDM

// @f4 0x14035dd70  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2350
namespace ns_BGSCombinedCellGeometryDB_KillSDM {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class PreloadTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_4b {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_31 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BGSCombinedCellGeometryDB_Unpacker_dtor(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_Unpacker;
extern uint64_t BSTSingletonSDMBase_pinstanceS_ModelDB;
extern uint64_t BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
extern uint64_t BGSCombinedCellGeometryDB_spPreloadTaskInstance;

void BGSCombinedCellGeometryDB_KillSDM()
{
    const uint64_t value61 = BSTSingletonSDMBase_pinstanceS_Unpacker;
    if (!(value61 == 0)) {
        BGSCombinedCellGeometryDB_Unpacker_dtor(value61);
        BSTSingletonSDMBase_pinstanceS_Unpacker = static_cast<uint64_t>(0);
    }
    const uint64_t value321 = BSTSingletonSDMBase_pinstanceS_ModelDB;
    if (!(value321 == 0)) {
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value321);
        reinterpret_cast<DispatchInterface_31*>(value321)->Invoke(0);
        BSTSingletonSDMBase_pinstanceS_ModelDB = static_cast<uint64_t>(0);
    }
    const uint64_t value581 = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
    if (!(value581 == 0)) {
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value581);
        reinterpret_cast<DispatchInterface_4b*>(value581)->Invoke(0);
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB = static_cast<uint64_t>(0);
    }
    const uint64_t value841 = BGSCombinedCellGeometryDB_spPreloadTaskInstance;
    if (!(value841 == 0)) {
        BGSCombinedCellGeometryDB_spPreloadTaskInstance = static_cast<uint64_t>(0);
        const uint32_t atomicValue1031 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value841)->value));
        if (!(atomicValue1031 != 0)) {
            const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(value841);
            reinterpret_cast<PreloadTask*>(value841)->Invoke(1);
        }
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_KillSDM

// @f4 0x14035de00  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:3022
// Does nothing (an empty override or callback).
void BGSCombinedCellGeometryDB_SetThreadAffinityEnabled()
{
}

// @f4 0x14035de10  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2447
struct Localm28;

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
};


extern char BSPackedCombinedGeomDataExtra_TagS[];
void NiAVObject_Update(unsigned __int64, void*);
void NiObjectNET_RemoveExtraData(unsigned __int64, void*);

void BGSCombinedCellGeometryDB_PostBuildTriShape(BSTriShape* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm28 kLocalm28;
	kLocalm28.u8 = 0;
	kLocalm28.u10 = 0;
	kLocalm28.u18 = 0;
	kLocalm28.f0 = 0.0f;
	NiAVObject_Update(auiArg2, &kLocalm28);
	apThis->UpdateWorldData(0);
	NiObjectNET_RemoveExtraData(auiArg1, BSPackedCombinedGeomDataExtra_TagS);
}

// @f4 0x14035e010  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1336
namespace ns_BGSCombinedCellGeometryDB_CDX_QueueVisibility {
// src: PC_PDB_2019 0x14035e010

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    namespace Archive2
    {
        struct ClearRegistryEvent;
    }

    enum ErrorCode
    {
        ERROR_FLAG_NONE = 0
    };

    struct FileID
    {
        unsigned int uiFile;    // 0x0
        unsigned int uiExt;     // 0x4

        FileID() : uiFile(0), uiExt(0) {}
        FileID(unsigned int auiFile, unsigned int auiExt);
        // Q14: 64-bit conversion/assignment reproduces the engine's compose-and-split FileID copy.
        operator unsigned long long() const { return ((unsigned long long)uiExt << 32) | uiFile; }
        FileID& operator=(unsigned long long auiRaw)
        {
            uiFile = (unsigned int)auiRaw;
            uiExt = (unsigned int)(auiRaw >> 32);
            return *this;
        }
        FileID& operator=(const FileID& aRhs) { return *this = (unsigned long long)aRhs; }
    };

    struct ID : public FileID
    {
        unsigned int uiDir;     // 0x8

        ID() : FileID(), uiDir(0) {}
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt)
            : FileID(auiFile, auiExt), uiDir(auiDir) {}
    };

    template <class T0> class EntryDB;
    template <class T0, class T1> struct EntryDBTraits { struct CArgs; };
    template <class T0, class T1> class Entry;
    template <class T0, class T1> class RHandleType { public: void* pEntry; };
}

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;

    namespace BSVisDB
    {
        struct DBTraits;

        BSResource::ErrorCode Request(const BSResource::ID& aID,
            BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >& arHandle,
            unsigned int auiPriority);
    }

    typedef BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSVisDB::DBTraits, BSResource::EntryDB<BSVisDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSVisDB::DBTraits> > CellVisibilityHandle;
}

namespace BSBTreeFile
{
    template <class Key, class Value, unsigned int PageSize>
    struct PGFSEDL
    {
        typedef Key KeyType;

        struct LeafNode
        {
            union
            {
                Key Entries[PageSize / sizeof(Key)];   // 0x0
                struct
                {
                    Key unkEntries[PageSize / sizeof(Key) - 1];
                    unsigned long long unk0FF0;        // 0xFF0
                    unsigned int unk0FF8;              // 0xFF8
                    unsigned int uiCount;              // 0xFFC, bit 31 marks a leaf
                };
            };

            unsigned int QCount() const { return uiCount & 0x7FFFFFFF; }
            Key QEntry(unsigned int auiIndex) const { return Entries[auiIndex]; }
        };
    };

    template <class Pager, class Format, unsigned int Depth>
    class BPTree
    {
    public:
        typedef typename Format::LeafNode LeafNode;

        struct PageEntry
        {
            typename Format::LeafNode* pPage;   // 0x0
            unsigned long long uiPageID;        // 0x8
        };

        struct Cursor
        {
            PageEntry PageA[Depth];             // 0x0
            unsigned int uiPosA[Depth];         // 0x30
            unsigned int uiDepth;               // 0x3c
        };

        void* pPager;                           // 0x0
        typename Format::LeafNode* pRoot;       // 0x8
        unsigned long long uiRootPageID;        // 0x10
        unsigned int unk18;                     // 0x18
        unsigned int uiDepth;                   // 0x1c

        bool CursorGoto(Cursor& aCursor, const typename Format::KeyType& aKey) const;

        // Q14: early-return helper with out-params reproduces the inlined cursor validity check (setb/test/je and register order).
        bool QCursorLeafPos(const Cursor& aCursor, const LeafNode*& apLeaf, unsigned int& auiPos) const
        {
            if (aCursor.uiDepth != uiDepth)
                return false;
            apLeaf = aCursor.PageA[uiDepth - 1].pPage;
            auiPos = aCursor.uiPosA[uiDepth - 1];
            return auiPos < apLeaf->QCount();
        }
    };
}

namespace BGSCombinedCellGeometryDB
{
    class CDXInfoKey
    {
    public:
        unsigned long long HighBits;            // 0x0
        unsigned long long LowBits;             // 0x8

        static unsigned int TypeToExt(unsigned int auiType);
    };

    class LoadTask
    {
    public:
        void* pTaskVTable;                      // 0x0
        union                                   // 0x8: task key with IO priority in the top byte
        {
            unsigned long long uiTaskKey;
            struct
            {
                unsigned long long uiKey : 56;
                unsigned long long uiPriority : 8;
            };
        };
        unsigned char unk010[0x110];            // 0x10
        BSPrecomputedVisibility::CellVisibilityHandle hVis;   // 0x120
    };

    class CDX :
        public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
        public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        class Pager;

        BSReadWriteLock RWLock;                 // 0xc
        unsigned int Pg;                        // 0x14
        BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tr;   // 0x18

    private:
        void QueueVisibility(BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3>::Cursor& aCursor, const CDXInfoKey& aCellKey, LoadTask* apLoadTask);
    };

    typedef BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096> CDXFormat;

    void CDX::QueueVisibility(BSBTreeFile::BPTree<CDX::Pager, CDXFormat, 3>::Cursor& aCursor, const CDXInfoKey& aCellKey, LoadTask* apLoadTask)
    {
        // Q14: hold HighBits in a local scalar so it stays in a register across CursorGoto (whose body is out of line here).
        const unsigned long long uiStartHighBits = (aCellKey.HighBits & ~0x7F) | 7;
        {
            const CDXInfoKey startVisKey = { uiStartHighBits, 0 };
            Tr.CursorGoto(aCursor, startVisKey);
        }

        const CDXFormat::LeafNode* pLeaf;
        unsigned int uiPos;
        if (Tr.QCursorLeafPos(aCursor, pLeaf, uiPos))
        {
            // Q14: binding to a by-value QEntry result loads both 64-bit fields before the key compare.
            const CDXInfoKey& key = pLeaf->QEntry(uiPos);
            if (key.HighBits == uiStartHighBits)
            {
                BSResource::ID id;
                id = BSResource::ID((unsigned int)(key.LowBits >> 32), (unsigned int)key.LowBits, CDXInfoKey::TypeToExt((unsigned int)key.HighBits & 0x7F));
                BSPrecomputedVisibility::BSVisDB::Request(id, apLoadTask->hVis, (unsigned int)apLoadTask->uiPriority);
            }
        }
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_QueueVisibility

// @f4 0x14035ee40  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:907
extern "C" {
    void* BGSCombinedCellGeometryDB_LoadTask_CreateData(void* param);
}

void BGSCombinedCellGeometryDB_lambda_8624987c_operator_call(void** param_ptr, void* value) {
    void* target = *param_ptr;
    void* result = BGSCombinedCellGeometryDB_LoadTask_CreateData(target);
    *(void**)value = result;
}

// @f4 0x14035ee70  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:957
namespace ns_BGSCombinedCellGeometryDB_lambda_1fdfd578_operator_call {
extern "C" void BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape(void* self, void* arg);

struct VTable {
    uint64_t unk_field_1[10];
    void* (__fastcall* getValue)(void* self);
};

struct Obj {
    uint64_t unk_field_2[6];
    uint32_t unk_field_3;
    uint32_t state;
};

extern "C" uint32_t BGSCombinedCellGeometryDB_lambda_1fdfd578_operator_call(Obj** self, void* apGeom)
{
    Obj* target = *self;
    uint32_t result = 0;
    if (target->state != 6) {
        VTable* vtbl = *reinterpret_cast<VTable**>(apGeom);
        void* value = vtbl->getValue(apGeom);
        if (value != nullptr) {
            BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape(target, value);
        }
    }
    if (target->state == 6) {
        result = 1;
    }
    return result;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_1fdfd578_operator_call

// @f4 0x14035eed0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1263
extern "C" {
    void* BGSCombinedCellGeometryDB_LoadTask_CreateData(void* param);
}

void BGSCombinedCellGeometryDB_lambda_58464e6e_operator_call(void** param_ptr, void* value) {
    void* target = *param_ptr;
    void* result = BGSCombinedCellGeometryDB_LoadTask_CreateData(target);
    *(void**)value = result;
}

// @f4 0x14035ef10  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1574
namespace ns_BGSCombinedCellGeometryDB_lambda_c1dcb444_operator_call {
// src: RTTI
// src: RTTI
class TESBoundObject;
// src: symbol map


// src: PC_PDB_2019 0x140152c90
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiID);  // src: PC_PDB_2019 0x140152c90
};

// src: PC_PDB_2019 0x140362930
template <class T>
class BSTScrapSet
{
public:
    // src: symbol map
    struct Entry;
};

// src: PC_PDB_2019 0x140370a10
template <class K, class V, class E, class A, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
    // src: PC_PDB_2019 0x140370a10
    bool SetAtIfNotPresentImpl(const K& arKey, const K& arValue);

    bool Insert(K aKey)
    {
        return SetAtIfNotPresentImpl(aKey, aKey);
    }
};

typedef BSTBTreePolicy<TESBoundObject*, TESBoundObject*, BSTScrapSet<TESBoundObject*>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> BoundObjectSet;

// Reference view: base object at 0xe0, model lookup in vtable slot 144.
class TESObjectREFR
{
public:
    virtual void unk00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void unk28(); virtual void unk30(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void unk190();
    virtual TESObjectREFR* unk198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void unk260(); virtual void unk268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void unk380(); virtual void unk388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void unk458();
    virtual void unk460(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual TESModel* GetTESModel() const;

    uint8_t pad08[0xe0 - 0x08];
    TESBoundObject* data_pObjectReference;
};

// Captured state: queued file (by reference), visited set, queue flags.
struct Captures
{
    QueuedFile** ppFile;
    BoundObjectSet* pVisited;
    uint32_t uiFlags;
};

// Queues the model of each newly seen base object for the given form id.
// src: PC_PDB_2019 0x14035ef10
int BGSCombinedCellGeometryDB_lambda_c1dcb444_operator_call(const Captures* self, uint32_t aID, void* __formal)
{
    TESObjectREFR* form = (TESObjectREFR*)TESForm::GetFormByNumericID(aID);
    if (form)
    {
        TESObjectREFR* ref = form->unk198();
        if (ref)
        {
            if (self->pVisited->Insert(ref->data_pObjectReference))
            {
                if (const TESModel* model = ref->GetTESModel())
                    model->QueueChildData(*self->ppFile, self->uiFlags);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_c1dcb444_operator_call

// @f4 0x14035efc0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:2555
namespace ns_BGSCombinedCellGeometryDB_lambda_f7517336_operator_call {
struct Registry;
struct RegisteredItem;

extern Registry* BSTSingletonSDMBase_pinstanceS_CDX;

void BGSCombinedCellGeometryDB_CDX_Register(Registry* registry, RegisteredItem* item, uint64_t id);

// Hands out ids from a shared counter.
struct IdAssigner
{
    uint64_t* nextId;

    void BGSCombinedCellGeometryDB_lambda_f7517336_operator_call(RegisteredItem* item);
};

// Registers the item under the next id, then advances the counter.
void IdAssigner::BGSCombinedCellGeometryDB_lambda_f7517336_operator_call(RegisteredItem* apNameText)
{
    BGSCombinedCellGeometryDB_CDX_Register(BSTSingletonSDMBase_pinstanceS_CDX, apNameText, *nextId);
    ++*nextId;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_f7517336_operator_call

// @f4 0x14035f000  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCombinedCellGeometryDB_lambda_4a8ba2ae_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCombinedCellGeometryDB_lambda_4a8ba2ae_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_4a8ba2ae_operator_call

// @f4 0x14035f080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCombinedCellGeometryDB_lambda_f095721b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCombinedCellGeometryDB_lambda_f095721b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_f095721b_operator_call

// @f4 0x14035f100  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCombinedCellGeometryDB_lambda_9cd72009_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCombinedCellGeometryDB_lambda_9cd72009_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_9cd72009_operator_call

// @f4 0x14035f190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombinedCellGeometryDB_lambda_8c482efd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSCombinedCellGeometryDB_lambda_8c482efd_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_8c482efd_operator_call

// @f4 0x14035f1b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombinedCellGeometryDB_lambda_8c482efd_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSCombinedCellGeometryDB_lambda_8c482efd_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_8c482efd_helper_func_cdecl

// @f4 0x14035f200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombinedCellGeometryDB_lambda_b6433731_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(DispatchSink* sink, Record* record);

bool BGSCombinedCellGeometryDB_lambda_b6433731_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_ModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_b6433731_operator_call

// @f4 0x14035f250  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCombinedCellGeometryDB_lambda_b6433731_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14035f360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombinedCellGeometryDB_lambda_239a8b1b_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSCombinedCellGeometryDB_lambda_239a8b1b_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_239a8b1b_operator_call

// @f4 0x14035f3b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCombinedCellGeometryDB_lambda_239a8b1b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCombinedCellGeometryDB_lambda_239a8b1b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSCombinedCellGeometryDB_lambda_239a8b1b_helper_func_cdecl

// @f4 0x14035f430  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct LocalID : public FileID {
    uint32_t uiDir;
};

struct Entry {
    LocalID id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_Data;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_Data(void* self, const BSResource::LocalID& arID);
extern void BSResource_REntryCache_RemoveTombstones_Data(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_Data(void* self, const BSResource::LocalID& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor_BSResourceEntryDB(void* entry, const BSResource::LocalID& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const LocalID& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14035f430
Entry* REntryCache::Acquire(const LocalID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppSlot = BSResource_REntryCache_Search_Data(this, arID, &BSResource_REntryCache_deadbeef_Data);
        if (ppSlot) {
            Entry* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_Data);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_Data(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_Data(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry* e = pTable[i];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_Data) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Entry* e = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Entry), 0, false);
            if (e) {
                BSResource_EntryBase_ctor_BSResourceEntryDB(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data

// @f4 0x14035f7c0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_ModelDB_StorageType {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct LocalID : public FileID {
    uint32_t uiDir;
};

struct Entry {
    LocalID id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    void* pData28;
    uint32_t uiFlags30;
    uint32_t pad34;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_ModelDB;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_ModelDB(void* self, const BSResource::LocalID& arID);
extern void BSResource_REntryCache_RemoveTombstones_ModelDB(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_ModelDB(void* self, const BSResource::LocalID& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor_BSResourceEntryDB(void* entry, const BSResource::LocalID& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const LocalID& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14035f7c0
Entry* REntryCache::Acquire(const LocalID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppSlot = BSResource_REntryCache_Search_ModelDB(this, arID, &BSResource_REntryCache_deadbeef_ModelDB);
        if (ppSlot) {
            Entry* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_ModelDB);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_ModelDB(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_ModelDB(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry* e = pTable[i];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_ModelDB) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Entry* e = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Entry), 0, false);
            if (e) {
                BSResource_EntryBase_ctor_BSResourceEntryDB(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->pData28 = 0;
                e->uiFlags30 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_ModelDB_StorageType

// @f4 0x14035fb50  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_34deed59 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BGSCombinedCellGeometryDB {
class LoadTask;
namespace ModelDB {
struct DBTraits {
  struct StorageType {
    NiPointer<NiNode> spNode;
    NiPointer<LoadTask> spOwner;
  };
};
} // namespace ModelDB
} // namespace BGSCombinedCellGeometryDB
namespace BSResource {
typedef EntryCacheTraits<
    BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
    EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,
                  EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_ModelDB;
ResourceEntry **BSResource_REntryCache_Search_ModelDB(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_ModelDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_ModelDB(Cache *);

// src: PC_PDB_2019 0x14035fb50
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_ModelDB(this, arID, &BSResource_REntryCache_deadbeef_ModelDB);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_ModelDB;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_ModelDB(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_ModelDB(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_ModelDB)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_34deed59

// @f4 0x14035ff00  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_c19c35a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BGSCombinedCellGeometryDB {
struct DBTraits;
struct Data;
} // namespace BGSCombinedCellGeometryDB
namespace BSResource {
typedef EntryCacheTraits<
    BGSCombinedCellGeometryDB::Data *,
    EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                  EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_Data;
ResourceEntry **BSResource_REntryCache_Search_Data(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_Data(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_Data(Cache *);

// src: PC_PDB_2019 0x14035ff00
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_Data(this, arID, &BSResource_REntryCache_deadbeef_Data);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_Data;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_Data(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_Data(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_Data)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_c19c35a0

// @f4 0x1403602b0  bscore/BSTObjectArena.h:207
// addr: 0x1403602b0
// src: reasoned; arena add of a key and a counted task pointer, inferred from the access pattern

class LoadTask1403602b0
{
public:
    virtual ~LoadTask1403602b0();
    char unk08[0x30 - 0x08];
    volatile long refCount;   // 30
};

class KeyInfo1403602b0
{
public:
    KeyInfo1403602b0(const KeyInfo1403602b0& o) : a(o.a), b(o.b) {}
    uint64_t a;
    uint64_t b;
};

class TaskPtr1403602b0
{
public:
    TaskPtr1403602b0(LoadTask1403602b0* p) : m_pObject(p)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->refCount);
    }
    TaskPtr1403602b0(const TaskPtr1403602b0& o) : m_pObject(o.m_pObject)
    {
        if (o.m_pObject)
            _InterlockedIncrement(&o.m_pObject->refCount);
        m_pObject = o.m_pObject;
    }
    ~TaskPtr1403602b0()
    {
        if (m_pObject) {
            if (_InterlockedDecrement(&m_pObject->refCount) == 0)
                delete m_pObject;
        }
    }
    LoadTask1403602b0* m_pObject;
};

struct Tuple1403602b0
{
    Tuple1403602b0(const KeyInfo1403602b0& a, const TaskPtr1403602b0& b) : key(a), task(b) {}
    KeyInfo1403602b0 key;
    TaskPtr1403602b0 task;
};

struct Arena1403602b0
{
    unsigned int BSTObjectArena_Add_CDXInfoKey(KeyInfo1403602b0 k, LoadTask1403602b0* t);
    void* BSTObjectArena_Reserve_CDXInfoKey();
    char unk00[0x38];
    unsigned int count;   // 38
};

unsigned int Arena1403602b0::BSTObjectArena_Add_CDXInfoKey(KeyInfo1403602b0 k, LoadTask1403602b0* t)
{
    void* p;
    (p = BSTObjectArena_Reserve_CDXInfoKey()) ? new (p) Tuple1403602b0(k, t) : 0;
    return count - 1;
}

// @f4 0x140360390  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSGeometry_BGSCombinedCellGeometryDB: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSGeometry_BGSCombinedCellGeometryDB(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1403603b0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSGeometry_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSGeometry_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSGeometry_BSIntToType

// @f4 0x1403603e0  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_TESBoundObject {
// A node in the B-tree policy.  // src: PDB 1.10.155
struct BTreePolicyNode
{
    void* Entries[6];
    BTreePolicyNode* pNodes[7];
    unsigned int uiUsedEntries;
};

// BSTBTreePolicy<TESBoundObject*,TESBoundObject*,BSTScrapSet<TESBoundObject*>::Entry,BSTObjectArenaScrapAlloc,128,0>.  // src: PDB 1.10.155
struct BTreePolicy
{
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    BTreePolicyNode* pRoot;
    BTreePolicyNode* pAvailNodes;
};


void BSTBTreePolicy_ClearNode_TESBoundObject(BTreePolicy*, BTreePolicyNode**, NoOpFunctor*, bool);
void BSTObjectArenaScrapAlloc_Deallocate(BTreePolicy*, void*);

// BSTBTreePolicy<...>::ClearEachImpl<NoOpFunctor>  // src: PDB 1.10.155
void BSTBTreePolicy_ClearEachImpl_TESBoundObject(BTreePolicy* policy, NoOpFunctor* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_TESBoundObject(policy, &policy->pRoot, arFunctor, abFreeMemory);
    if (abFreeMemory)
    {
        BTreePolicyNode* pAvailNodes = policy->pAvailNodes;
        while (pAvailNodes)
        {
            BTreePolicyNode* node = pAvailNodes;
            pAvailNodes = pAvailNodes->pNodes[0];
            BSTObjectArenaScrapAlloc_Deallocate(policy, node);
        }
    }
    policy->uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_TESBoundObject

// @f4 0x140360440  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_TESBoundObject {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_TESBoundObject(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_TESBoundObject(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_TESBoundObject(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_TESBoundObject

// @f4 0x140360520  bssystem/BSTBTreeFile.h:1129
namespace ns_BSBTreeFile_BPTree_CursorClearEach_BGSCombinedCellGeometryDB {
// src: PC_PDB_2019 0x140360520

namespace BSBTreeFile {

class MemoryPager {
public:
    void DeallocatePage(void* page);
};

template <class Value, class Key, int PageSize>
struct PGFSEDL {};

template <class FilePolicy, class Layout, int MaxDepth>
class BPTree : public Layout {

    struct Record {
        unsigned __int64 uiKey;
        unsigned __int64 uiValue;
    };

    struct Page {
        union {
            unsigned char records[255 * sizeof(Record)];
            struct {
                unsigned char keys[0xaa0];
                Page* children[171];
            } branch;
        } data;
        unsigned pageState;
        unsigned countFlags;

        Page* AsBranch()
        {
            return countFlags & 0x80000000u ? 0 : this;
        }

        void ClearLeaf()
        {
            const unsigned count = countFlags & 0x7fffffffu;
            Record* records = reinterpret_cast<Record*>(data.records);
            for (unsigned i = 0; i < count; ++i)
                records[i].~Record();
            countFlags = 0x80000000u;
        }
    };

    typedef Page* PagePtr;
    FilePolicy* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;

public:
    struct Cursor {
        struct PageEntry {
            PagePtr page;
            unsigned __int64 pageIndex;

            void Assign(PagePtr const& child)
            {
                page = child;
                pageIndex = reinterpret_cast<unsigned __int64>(child);
            }

            void Clear()
            {
                page = 0;
                pageIndex = 0;
            }
        };

        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    struct NOOPFunctor {};

    template <class Functor>
    void CursorClearEach(Cursor& arCursor, Functor& arFunctor);
};

}

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey;

namespace CDX {
class Pager : public BSBTreeFile::MemoryPager {};
}

}

typedef BSBTreeFile::BPTree<
    BGSCombinedCellGeometryDB::CDX::Pager,
    BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>,
    3> CDXTree;


template <>
template <>
void CDXTree::CursorClearEach<CDXTree::NOOPFunctor>(Cursor& arCursor, NOOPFunctor&)
{
    static_assert(sizeof(Page) == 4096, "page size");
    static_assert(offsetof(Page, data.branch.children) == 0xaa0, "children");
    static_assert(offsetof(Page, countFlags) == 0xffc, "count");
    static_assert(offsetof(Cursor, uiDepth) == 0x3c, "cursor depth");
    static_assert(offsetof(CDXTree, pRoot) == 8, "root");
    static_assert(offsetof(CDXTree, uiRootPageIndex) == 0x10, "root index");
    static_assert(offsetof(CDXTree, uiDepth) == 0x1c, "tree depth");
    if (uiDepth > 1) {
        unsigned level = 0;
        if (arCursor.PageA[0].page != pRoot) {
            arCursor.PageA[0].page = pRoot;
            arCursor.PageA[0].pageIndex = uiRootPageIndex;
        }

        do {
            Page* branch = arCursor.PageA[level].page->AsBranch();
            if (branch) {
                arCursor.uiPosA[level] = 0;
                ++level;
                if (arCursor.PageA[level].pageIndex != reinterpret_cast<unsigned __int64>(branch->data.branch.children[0])) {
                    arCursor.PageA[level].page = branch->data.branch.children[0];
                    arCursor.PageA[level].pageIndex = reinterpret_cast<unsigned __int64>(branch->data.branch.children[0]);
                }
            } else {
                arCursor.uiPosA[level] = 0;
                ++level;
            }
        } while (level < uiDepth);
        --level;

        bool finished = false;
        while (!finished) {
            Cursor::PageEntry& leaf = arCursor.PageA[level];
            leaf.page->ClearLeaf();
            pFPol->DeallocatePage(leaf.page);
            leaf.Clear();

            bool descended = false;
            --level;
            do {
                unsigned next = arCursor.uiPosA[level] + 1;
                Page* page = arCursor.PageA[level].page;
                if (next <= page->countFlags) {
                    Page* branch = page->AsBranch();
                    unsigned depth = level;
                    do {
                        arCursor.uiPosA[depth] = next;
                        ++depth;
                        arCursor.PageA[depth].Assign(branch->data.branch.children[next]);
                        branch = arCursor.PageA[depth].page->AsBranch();
                        next = 0;
                    } while (branch);
                    level = depth;
                    descended = true;
                } else {
                    if (level == 0) {
                        finished = true;
                        break;
                    }
                    Cursor::PageEntry& parent = arCursor.PageA[level];
                    page->countFlags = 0;
                    pFPol->DeallocatePage(parent.page);
                    parent.Clear();
                    --level;
                }
            } while (!descended);
        }

        unsigned i = 1;
        do {
            arCursor.PageA[i].pageIndex = 0;
            arCursor.uiPosA[i] = 0;
        } while (++i < uiDepth);
    } else {
        pRoot->ClearLeaf();
    }

    pRoot->countFlags = 0x80000000u;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorClearEach_BGSCombinedCellGeometryDB

// @f4 0x1403606e0  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_58464e6e {
extern "C" int BSResource_EntryDBBaseUtil_DemandUserCreateAction(void* self);
extern "C" void* BGSCombinedCellGeometryDB_LoadTask_CreateData(void* self);
extern "C" void BSResource_EntryDBBaseUtil_PostDemandEntryAction(void* self);

struct Cls_1403606e0 {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" bool BSResource_EntryDB_DemandUserCreate_lambda_58464e6e(void* a, Cls_1403606e0** arHandle, void** arCreate)
{
    void* p = *arHandle;
    if (p != nullptr && BSResource_EntryDBBaseUtil_DemandUserCreateAction(p) == 1) {
        void* r = BGSCombinedCellGeometryDB_LoadTask_CreateData(*arCreate);
        (*arHandle)->unk20 = r;
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(*arHandle);
        return true;
    }
    return false;
}
}   // namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_58464e6e

// @f4 0x140360740  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_8624987c {
struct SourceObject;

// Object that caches a resolved pointer at +0x20.
struct CachedTarget
{
    uint8_t header[0x20];
    void* resolved;  // 0x20
};

int BSResource_EntryDBBaseUtil_DemandUserCreateAction(CachedTarget* target);
void* BGSCombinedCellGeometryDB_LoadTask_CreateData(SourceObject* source);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(CachedTarget* target);

struct TargetResolver
{
    bool BSResource_EntryDB_DemandUserCreate_lambda_8624987c(CachedTarget** target, SourceObject** source);
};

// When the target is in state 1, stores the value resolved from the source in it and finishes it.
bool TargetResolver::BSResource_EntryDB_DemandUserCreate_lambda_8624987c(CachedTarget** arHandle, SourceObject** arCreate)
{
    if (*arHandle && BSResource_EntryDBBaseUtil_DemandUserCreateAction(*arHandle) == 1)
    {
        (*arHandle)->resolved = BGSCombinedCellGeometryDB_LoadTask_CreateData(*arCreate);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(*arHandle);
        return true;
    }
    return false;
}
}   // namespace ns_BSResource_EntryDB_DemandUserCreate_lambda_8624987c

// @f4 0x1403608a0  bscore/bstbtree.h:531
struct ScrapKey;
namespace PointerScrapSet {
typedef ScrapKey *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight_TESBoundObject(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode_TESBoundObject(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESBoundObject(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode_TESBoundObject();
  bool BSTBTreePolicy_InsertEntry_TESBoundObject_PreviousValueInvokedDetect(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry_TESBoundObject_PreviousValueInvokedDetect(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry_TESBoundObject_PreviousValueInvokedDetect(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->BSTBTreePolicy_ShiftRight_TESBoundObject(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode_TESBoundObject();
  if (hi < 3) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESBoundObject(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESBoundObject(node, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_TESBoundObject(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode_TESBoundObject(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace PointerScrapSet

// @f4 0x140360b80  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_TESBoundObject_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node140360b80 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node140360b80* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls140360b80 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node140360b80* f18;   // +0x18
};

struct A140360b80 {
    void* f0;
    void* f8;
};

struct S140360b80 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_TESBoundObject_PreviousValueInvokedDetect(Cls140360b80*, Node140360b80*, int*, A140360b80*, void*, void*, S140360b80*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls140360b80*, int);

bool BSTBTreePolicy_InsertEntry_TESBoundObject_BSTScrapSet(Cls140360b80* self, Node140360b80** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node140360b80* cur = *arpNode;
    A140360b80 accum;
    accum.f8 = 0;
    int status = 0;
    S140360b80 pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_TESBoundObject_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (status != 0) {
        Node140360b80* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node140360b80*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = accum.f0;
        n->f38 = accum.f8;
        *arpNode = n;
    }
    self->f8 += pvhid.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_TESBoundObject_BSTScrapSet

// @f4 0x140360c60  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_TESBoundObject {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_TESBoundObject_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_TESBoundObject(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_TESBoundObject_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_TESBoundObject

// @f4 0x140360d00  bscore/bstintrusiverbtree.h:45
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x140360d70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiPointer_NiNode {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_140360d70()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}


// A counted pointer that releases its object when destroyed.
struct RefPointer_140360d70
{
	NiNode* m_object;

	~RefPointer_140360d70()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_140360d70
{
	void* m_key;                        // 00
	RefPointer_140360d70 m_value;       // 08
	HashMapEntry_140360d70* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_140360d70
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_140360d70* m_entries;  // 20

	void BSTScatterTableBase_KillTable_NiPointer_NiNode(void (*a_visit)(HashMapEntry_140360d70*, RefPointer_140360d70*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_140360d70::BSTScatterTableBase_KillTable_NiPointer_NiNode(void (*aFunctor)(HashMapEntry_140360d70*, RefPointer_140360d70*), bool abFreeMemory)
{
	if (m_entries)
	{
		HashMapEntry_140360d70* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				aFunctor(entry, &entry->m_value);
				NiNode* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (abFreeMemory)
		{
			HashMapEntry_140360d70* entries = m_entries;
			GetMemoryManager_140360d70().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiPointer_NiNode

// @f4 0x140360e40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFadeNode {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_140360e40()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}


// A counted pointer that releases its object when destroyed.
struct RefPointer_140360e40
{
	BSFadeNode* m_object;

	~RefPointer_140360e40()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_140360e40
{
	void* m_key;                        // 00
	RefPointer_140360e40 m_value;       // 08
	HashMapEntry_140360e40* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_140360e40
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_140360e40* m_entries;  // 20

	void BSTScatterTableBase_KillTable_BSFadeNode(void (*a_visit)(HashMapEntry_140360e40*, RefPointer_140360e40*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_140360e40::BSTScatterTableBase_KillTable_BSFadeNode(void (*aFunctor)(HashMapEntry_140360e40*, RefPointer_140360e40*), bool abFreeMemory)
{
	if (m_entries)
	{
		HashMapEntry_140360e40* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				aFunctor(entry, &entry->m_value);
				BSFadeNode* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (abFreeMemory)
		{
			HashMapEntry_140360e40* entries = m_entries;
			GetMemoryManager_140360e40().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFadeNode

// @f4 0x140360f10  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_ModelDB {
extern "C" __declspec(dllimport) void Sleep(unsigned long);

struct Node_140360f10
{
    char pad[0x18];
    Node_140360f10* next;               // 0x18
};

struct Bucket_140360f10
{
    volatile long lock;                 // 0x00
    Node_140360f10* head;               // 0x08
    Node_140360f10** tail;              // 0x10
};

struct Queue_140360f10
{
    Bucket_140360f10 buckets[4];        // 0x00
    volatile long cursor;               // 0x60
};

struct Target_140360f10
{
    void* object;
};

void BSResource_EntryDBBase_ReleaseEntry_ModelDB(void* object, Node_140360f10* node, uint32_t index) throw();

void BSResource_EntryBucketQueue_Process_ModelDB(Queue_140360f10* queue, Target_140360f10* aFunctor)
{
    uint32_t index;
    do
    {
        index = (uint32_t)queue->cursor;
    } while (_InterlockedCompareExchange(&queue->cursor, (index + 1) & 3, index) != index);

    Bucket_140360f10* bucket = &queue->buckets[index];
    Node_140360f10* node = 0;
    bool more;
    do
    {
        unsigned spins = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
        Node_140360f10* first = bucket->head;
        if (first)
        {
            node = first;
            bucket->head = first->next;
            first->next = 0;
            more = true;
            if (bucket->head == 0)
                bucket->tail = &bucket->head;
        }
        else
            more = false;
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);
        if (more)
            BSResource_EntryDBBase_ReleaseEntry_ModelDB(aFunctor->object, node, index);
    } while (more);
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_ModelDB

// @f4 0x140361000  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_Data {
// An intrusive work item queued on a per-bucket list.  src: reasoned name (the
// list unlinks an item whose forward link lives at offset 0x18).
struct TaskItem {
    uint8_t reserved[0x18];
    TaskItem* next;
};

// One of the 128 locked buckets in the dispatch table.
struct TaskBucket {
    volatile long lock;
    uint32_t reserved;
    TaskItem* head;
    TaskItem** tail;
};

// The dispatch table: buckets followed by the round-robin bucket selector.
struct TaskQueue {
    TaskBucket buckets[128];
    volatile long selector;
};

// First field of the completion context is the object handed to the callback.
struct TaskContext {
    void* receiver;
};

extern "C" void BSResource_EntryDBBase_ReleaseEntry_Data(void* receiver, TaskItem* item, uint32_t index);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern "C" void BSResource_EntryBucketQueue_Process_Data(TaskQueue* queue, TaskContext* aFunctor)
{
    uint32_t index;
    do {
        index = (uint32_t)queue->selector;
    } while (_InterlockedCompareExchange(&queue->selector, (long)((index + 1) & 0x7f), (long)index) != (long)index);

    TaskBucket* bucket = &queue->buckets[index];
    TaskItem* item = nullptr;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0) {
            if (spins < 10000u) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }

        _mm_mfence();
        TaskItem* current = bucket->head;
        uint8_t found = (uint8_t)(uintptr_t)current;
        if (current != nullptr) {
            bucket->head = current->next;
            current->next = nullptr;
            item = current;
            found = 1;
            if (bucket->head == nullptr) {
                bucket->tail = &bucket->head;
            }
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);

        if (found == 0) {
            break;
        }
        BSResource_EntryDBBase_ReleaseEntry_Data(aFunctor->receiver, item, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_Data

// @f4 0x140361190  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_b6433731 {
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

extern char* BSTSingletonSDMBase_pinstanceS_ModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_lambda_b6433731(SlotTable* table)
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
                    char* owner = BSTSingletonSDMBase_pinstanceS_ModelDB;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(owner + 0x100, target);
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
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_b6433731

// @f4 0x140361290  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_f095721b {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_f095721b(Group* self, uint32_t* aFunctor)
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
                    BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB((char*)BSTSingletonSDMBase_pinstanceS_ModelDB + 0x200, item2, *aFunctor);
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
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_f095721b

// @f4 0x140361420  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_LeftRight {
extern void BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_RightLeft(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_LeftRight(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_LeftRight(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_RightLeft(arpTreeRoot, sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_LeftRight(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_LeftRight

// @f4 0x140361560  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_RightLeft {
extern void BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_LeftRight(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_RightLeft(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_RightLeft(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_LeftRight(arpTreeRoot, sibling);
            sibling = (*arpParent)->left;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_RightLeft(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_RightLeft

// @f4 0x1403616a0  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSCombinedCellGeometryDB_Data_2_LeftRight(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1403617f0  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSCombinedCellGeometryDB_Data_2_RightLeft(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x140361940  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_LeftRight {
struct TreeNode
{
    uintptr_t key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    void* payload;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct RedBlackTree
{
    TreeNode* root;
};

void BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_LeftRight(RedBlackTree* arpTreeRoot, TreeNode* apNode)
{
    TreeNode* pivot = apNode->right;
    TreeNode* parent = apNode->Parent();
    TreeNode* innerChild = pivot->left;
    pivot->left = apNode;
    apNode->SetParent(pivot);
    apNode->right = innerChild;
    if (innerChild)
    {
        innerChild->SetParent(apNode);
    }
    if (!parent)
    {
        arpTreeRoot->root = pivot;
    }
    else if (parent->left == apNode)
    {
        parent->left = pivot;
    }
    else
    {
        parent->right = pivot;
    }
    pivot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSCombinedCellGeometryDB_Data_2_LeftRight

// @f4 0x1403619b0  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}

// @f4 0x140361a20  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_NiNode_NoOpPreviousValueFunctor {

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_NiNode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x140361a20
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiPointer_NiNode(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_NiNode_NoOpPreviousValueFunctor

// @f4 0x140361bf0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_NoOpPreviousValueFunctor {

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFadeNode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x140361bf0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFadeNode(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_NoOpPreviousValueFunctor

// @f4 0x140361dc0  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_TESBoundObject_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_TESBoundObject(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_TESBoundObject_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_TESBoundObject(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_TESBoundObject_NoOpFunctor

// @f4 0x140361de0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_NiNode_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_NiPointer_NiNode_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_NiPointer_NiNode(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_NiPointer_NiNode_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_NiPointer_NiNode_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_NiPointer_NiNode(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_NiNode_BSTScatterTableKernel

// @f4 0x140361e70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSFadeNode(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFadeNode(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableKernel

// @f4 0x140361f20  bsresource/bsresourceutil.h:156
namespace ns_BSResource_TraverseNameTextList_lambda_f7517336 {
extern void* BSTSingletonSDMBase_pinstanceS_CDX;
void BGSCombinedCellGeometryDB_CDX_Register(void* owner, const char* token, uint64_t value);

enum ListState {
    SkipBlanks,
    CopyName,
    Finished
};

// Splits a comma-separated list of names, skipping leading blanks and tabs, and reports each name.
void BSResource_TraverseNameTextList_lambda_f7517336(const char* apNameTextList, uint64_t** arFunctor)
{
    char name[260];
    char* out = 0;
    int c = 0;
    int state = SkipBlanks;

    while (state != Finished) {
        switch (state) {
        case SkipBlanks:
            c = *apNameTextList++;
            if (c == 0) {
                state = Finished;
                break;
            }
            if (c == '\t' || c == ' ')
                break;
            state = CopyName;
            out = name;
            break;
        case CopyName:
            if (c == 0) {
                *out = 0;
                BGSCombinedCellGeometryDB_CDX_Register(BSTSingletonSDMBase_pinstanceS_CDX, name, **arFunctor);
                ++**arFunctor;
                state = Finished;
                break;
            }
            if (c != ',') {
                *out++ = static_cast<char>(c);
                c = *apNameTextList++;
                break;
            }
            *out = 0;
            BGSCombinedCellGeometryDB_CDX_Register(BSTSingletonSDMBase_pinstanceS_CDX, name, **arFunctor);
            ++**arFunctor;
            state = SkipBlanks;
            break;
        }
    }
}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_f7517336

// @f4 0x140361ff0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1fdfd578 {
// BSVisit::TraverseScenegraphGeometries<<lambda_1fdfd57842a6e6bc8ee9d2d490e05701> >
// src: PC_PDB_2019 0x140361ff0
class NiNode;

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void vf09();
    virtual BSTriShape* IsTriShape();  // slot 10
};


template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};


class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};

namespace BGSCombinedCellGeometryDB {
class LoadTask
{
public:
    void ProcessTriShape(BSTriShape* apTriShape);
    char pad00[0x34];
    int iState; // +0x34
};
}

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

struct Lambda
{
    BGSCombinedCellGeometryDB::LoadTask* pTask_;
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        BGSCombinedCellGeometryDB::LoadTask* pTask = pTask_;
        if (pTask->iState != 6)
        {
            BSTriShape* pTriShape = apGeometry->IsTriShape();
            if (pTriShape)
                pTask->ProcessTriShape(pTriShape);
        }
        BSVisit::BSVisitControl eResult = BSVisit::kContinue;
        if (pTask->iState == 6)
            eResult = BSVisit::kStop;
        return eResult;
    }
};

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<Lambda>(NiAVObject*, Lambda&);
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_1fdfd578

// @f4 0x140362150  bssystem/BSTBTreeFile.h:784
namespace ns_BSBTreeFile_BPTree_ctor_BGSCombinedCellGeometryDB {
// src: reasoned name
struct Owner;

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool BSBTreeFile_MemoryPager_AcquireRoot(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState {
    Block* block;
    void* cursor;
    WalkState() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker {
    Owner* owner;
    WalkState state;
    uint32_t index;
    uint32_t count;

    BlockWalker(Owner* owner);
};

BlockWalker::BlockWalker(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t uifresh = 0;
    bool found = BSBTreeFile_MemoryPager_AcquireRoot(this->owner, &first, &state.cursor, &uifresh);
    state.block = first;
    if (uifresh)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace ns_BSBTreeFile_BPTree_ctor_BGSCombinedCellGeometryDB

// @f4 0x1403621c0  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_ctor_BGSCombinedCellGeometryDB {
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BGSCombinedCellGeometryDB_ModelDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BGSCombinedCellGeometryDB_ModelDB_IEntryDB[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>
BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB* ConstructBSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB(BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB* collection)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(collection);
    collection->vtable = BSQueuedResourceCollection_vftable_BGSCombinedCellGeometryDB_ModelDB_QueuedFile;
    collection->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BGSCombinedCellGeometryDB_ModelDB_IEntryDB;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace ns_BSQueuedResourceCollection_ctor_BGSCombinedCellGeometryDB

// @f4 0x140362210  bscore/BSTArray.inl:102
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown;

void BSTArrayHeapAllocator_ctor(Unknown* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown {
public:
    Unknown(const Unknown& other);

    Unknown_Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown_Iterator<const uint32_t>(first);
    }
    Unknown_Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown_Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Push(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown::Unknown(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&base);
    Reserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Push(item);
    }
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB

// @f4 0x140362300  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSCombinedCellGeometryDB {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_BGSCombinedCellGeometryDB(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_ctor_BGSCombinedCellGeometryDB

// @f4 0x140362350  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_TESBoundObject {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_TESBoundObject(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_TESBoundObject

// @f4 0x1403623a0  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_TESBoundObject {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_TESBoundObject(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_TESBoundObject

// @f4 0x1403623f0  bssystem/BSTMessageQueue.h:237
namespace ns_BSTCommonStaticMessageQueue_ctor_PreloadTask {
extern "C" void* BSTCommonStaticMessageQueue_vftable_PreloadTask;
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_PreloadTask(void* self);

struct BSTCommonStaticMessageQueue {
    void* vtable;
    uint8_t unk08[0xe478];
    void* fieldE480;
};

extern "C" BSTCommonStaticMessageQueue* BSTCommonStaticMessageQueue_ctor_PreloadTask(BSTCommonStaticMessageQueue* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* sub = p + 0x80;
    self->vtable = &BSTCommonStaticMessageQueue_vftable_PreloadTask;
    if (sub != nullptr) {
        BSTLocklessQueue_ObjQueueBase_ctor_PreloadTask(sub);
        self->fieldE480 = sub;
    } else {
        self->fieldE480 = nullptr;
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_ctor_PreloadTask

// @f4 0x140362450  bssystem/BSTMessageQueue.h:237
namespace ns_BSTCommonStaticMessageQueue_ctor_ModelDB {
uint64_t BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(uint64_t);

extern unsigned char BSTCommonStaticMessageQueue_vftable_ModelDB[];

uint64_t BSTCommonStaticMessageQueue_ctor_ModelDB(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTCommonStaticMessageQueue_vftable_ModelDB);
    if (!(self + 0x80 == 0)) {
        BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(self + 0x80);
        *reinterpret_cast<uint64_t*>(self + 0x60480) = self + 0x80;
        return self;
    }
    *reinterpret_cast<uint64_t*>(self + 0x60480) = 0;
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_ctor_ModelDB

// @f4 0x1403624b0  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_unsigned_int_NiPointer_NiNode_ctor {
void BSTScatterTableBase_ctor_NiPointer_NiNode(void* apThis);

void* BSTDefaultScatterTable_unsigned_int_NiPointer_NiNode_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_NiPointer_NiNode(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_unsigned_int_NiPointer_NiNode_ctor

// @f4 0x1403624f0  bscore/bsthashmap.h:455
void BSTScatterTableBase_ctor_NiPointer_NiNode(void*);

void* BSTHashMap_unsigned_int_NiPointer_NiNode_BSTDefaultScatterTable_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiPointer_NiNode(ptr);
    return apArg1;
}

// @f4 0x140362530  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_NiPointer_NiNode_BSTDefaultScatterTable {
void BSTScatterTableBase_ctor_NiPointer_NiNode(void*);

void* BSTHashMapBase_ctor_NiPointer_NiNode_BSTDefaultScatterTable(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiPointer_NiNode(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_NiPointer_NiNode_BSTDefaultScatterTable

// @f4 0x140362570  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_TESBoundObject {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_TESBoundObject(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_TESBoundObject

// @f4 0x1403625e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_Data {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_Data(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_Data

// @f4 0x140362620  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_ModelDB {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_ModelDB(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_ModelDB

// @f4 0x140362660  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_CDXInfoKey {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_CDXInfoKey(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_CDXInfoKey

// @f4 0x1403626a0  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_NiPointer_NiNode {
void BSTScatterTableBase_ctor_NiPointer_NiNode(void* apThis);

void* BSTScatterTable_ctor_NiPointer_NiNode(void* apThis)
{
	BSTScatterTableBase_ctor_NiPointer_NiNode(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_NiPointer_NiNode

// @f4 0x1403626e0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_NiPointer_NiNode {
extern char BSTScatterTableKernel_deadbeef_NiPointer_NiNode;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_NiPointer_NiNode(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_NiPointer_NiNode;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_NiPointer_NiNode

// @f4 0x140362930  bscore/bstscrapset.h:49
namespace ns_BSTScrapSet_TESBoundObject_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_TESBoundObject_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_TESBoundObject_ctor

// @f4 0x140362b10  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BGSCombinedCellGeometryDB {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor_BGSCombinedCellGeometryDB(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTSmallArray_ctor_BGSCombinedCellGeometryDB

// @f4 0x140362b90  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_Data {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_Data(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_Data

// @f4 0x140362bc0  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_ModelDB {
struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};
void BSResource_EntryBase_ctor_BSResourceEntryDB(Object* apThis);

Object* BSResource_Entry_ctor_ModelDB(Object* apThis)
{
	BSResource_EntryBase_ctor_BSResourceEntryDB(apThis);
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace ns_BSResource_Entry_ctor_ModelDB

// @f4 0x140362c70  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_ctor {
extern "C" void BSResource_IEntryDB_ctor(void* self);
extern "C" void BSResource_EntryDBBase_ctor_BGSCombinedCellGeometryDB(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
extern "C" void* BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_vftable;

struct EntryDB_BGSCombinedCellGeometryDB {
    void* vtable;
    uint8_t unk08[0xF8];
    uint8_t unk100[0x1500];
    uint8_t unk1600;
};

extern "C" EntryDB_BGSCombinedCellGeometryDB* BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_ctor(EntryDB_BGSCombinedCellGeometryDB* self)
{
    BSResource_IEntryDB_ctor(self);
    BSResource_EntryDBBase_ctor_BGSCombinedCellGeometryDB(&self->unk100[0]);
    uint8_t* p = &self->unk1600;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB = p - 0x1600;
    } else {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB = nullptr;
    }
    self->vtable = &BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_vftable;
    return self;
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_ctor

// @f4 0x140362ce0  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_ModelDB(void* p);
extern "C" uint8_t BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_ModelDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x90680];
    Base1() { BSResource_EntryDBBase_ctor_ModelDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x90780);
    BSTSingletonSDMBase_pinstanceS_ModelDB = b ? (Derived*)((char*)b - 0x90780) : 0;
    vtbl = BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ctor

// @f4 0x140362d50  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BGSCombinedCellGeometryDB {
void* BSResource_DAP_Allocate(uint32_t size);

struct Atomic32
{
    volatile uint32_t v;
    Atomic32& operator=(const Atomic32& o) { v = o.v; return *this; }
};

struct Cell
{
    Cell() throw() : tag(0), next(0), self(&next) {}
    uint32_t tag;
    uint64_t next;
    void* self;
};

struct Sub_BSResource_Streamer_ctor_BGSCombinedCellGeometryDB
{
    Sub_BSResource_Streamer_ctor_BGSCombinedCellGeometryDB() throw();
    char storage[0x780];
};

struct CellArray
{
    CellArray() throw() {}
    Cell cells[128];
};

#pragma pack(push, 4)
struct Pool
{
    Pool* BSResource_EntryDBBase_ctor_BGSCombinedCellGeometryDB();

    void* head;                     // 0x00
    uint32_t v8;                    // 0x08
    uint8_t flag;                   // 0x0c
    char pad0d[0x80 - 0xd];
    Atomic32 lock;        // 0x80
    char pad84[4];
    void* buffer;                   // 0x88
    uint64_t cap90;                 // 0x90
    uint32_t v98;                   // 0x98
    uint64_t v9c;                   // 0x9c
    char padA4[0x100 - 0xa4];
    Sub_BSResource_Streamer_ctor_BGSCombinedCellGeometryDB sub;        // 0x100
    CellArray cells;      // 0x880
    uint32_t tail;                  // 0x1480
};
#pragma pack(pop)

Pool* Pool::BSResource_EntryDBBase_ctor_BGSCombinedCellGeometryDB()
{
    v8 = 8;
    head = 0;
    flag = 0;
    Atomic32 zeroLock; zeroLock.v = 0;
    lock = zeroLock;
    void* mem = BSResource_DAP_Allocate(0x200);
    cap90 = 0x40;
    v98 = 0;
    buffer = mem;
    v9c = 0x10;
    memset(mem, 0, 0x200);
    sub.Sub_BSResource_Streamer_ctor_BGSCombinedCellGeometryDB::Sub_BSResource_Streamer_ctor_BGSCombinedCellGeometryDB();
    cells.CellArray::CellArray();
    tail = 0;
    return this;
}
}   // namespace ns_BSResource_EntryDBBase_ctor_BGSCombinedCellGeometryDB

// @f4 0x140362e10  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_ModelDB {
// src: PC_PDB_2019 0x140362e10
// BSResource::EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, ...> >::EntryDBBase()
// (Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp): builds the entry cache, the streamer and the release queue.

// The cache lock: one volatile 4-byte word, zero when free (reasoned name).
class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock(volatile uint32_t init = 0) : lock(init) {}
    volatile uint32_t lock;
};

namespace BGSCombinedCellGeometryDB {
namespace ModelDB {
struct DBTraits {
    struct StorageType {
    };
};
}
}

namespace BSResource {

struct DAP {
    static void* Allocate(uint32_t size);
};

struct EntryDBBaseUtil {
    EntryDBBaseUtil(bool abStopped) : head(0), maxQueued(8), stopped(abStopped) {}
    void* head;           // +0x00
    uint32_t maxQueued;   // +0x08
    bool stopped;         // +0x0c
};

template <class Traits> class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class T, class CArgs>
class Entry {
};

template <class EntryT, class DB>
class RHandleType {
};

template <class HandleT, uint32_t SIZE>
class Streamer {
public:
    Streamer();
    char storage[0x90500];
};

template <class T, class CArgs, class Allocator, uint32_t SIZE>
struct EntryCacheTraits {
};

template <class Traits>
class REntryCache;

template <class T, class CArgs, class Allocator, uint32_t SIZE>
class REntryCache<EntryCacheTraits<T, CArgs, Allocator, SIZE> > {
public:
    REntryCache() : table(static_cast<void**>(Allocator::Allocate(SIZE * sizeof(void*)))), capacity(SIZE), mask(0), count(0), loadFactor(16), used(0)
    {
        memset(table, 0, SIZE * sizeof(void*));
    }
    BSNonReentrantSpinLock lock;   // +0x00
    void** table;                  // +0x08
    uint32_t capacity;             // +0x10
    uint32_t mask;                 // +0x14
    uint32_t count;                // +0x18
    uint32_t loadFactor;           // +0x1c
    uint32_t used;                 // +0x20
};

template <class EntryT, uint32_t SIZE>
class EntryBucketQueue {
public:
    struct Bucket {
        void Clear() { count = 0; tail = &head; *tail = 0; }
        uint32_t count;
        EntryT* head;
        EntryT** tail;
    };
    EntryBucketQueue()
    {
        for (uint32_t i = 0; i < SIZE; ++i)
            buckets[i].Clear();
        current = 0;
    }
    Bucket buckets[SIZE];
    uint32_t current;
};

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::ModelDB::DBTraits {
public:
    typedef typename Traits::CArgs CArgs;
    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs> EntryType;
protected:
    EntryDBBase();
public:
    __declspec(align(128)) REntryCache<EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs, DAP, 64> > ECache;
    __declspec(align(128)) Streamer<RHandleType<EntryType, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >, 4096> EStreamer;
    __declspec(align(128)) EntryBucketQueue<EntryType, 4> ReleaseQueue;
};

template <class Traits>
EntryDBBase<Traits>::EntryDBBase() : EntryDBBaseUtil(true)
{
}

template class EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >;

}
}   // namespace ns_BSResource_EntryDBBase_ctor_ModelDB

// @f4 0x140362fd0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_PreloadTask {
void BSTLocklessQueue_ObjQueueBase_ctor_PreloadTask(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_PreloadTask(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_PreloadTask(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_PreloadTask

// @f4 0x140362ff0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_ModelDB_StorageType_8192 {
void BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_ModelDB_StorageType_8192(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_ModelDB_StorageType_8192

// @f4 0x140363010
void BSTLocklessQueue_ObjQueueBase_ctor_Data(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_Data(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_Data(apThis);
	return apThis;
}

// @f4 0x140363030
void BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_ModelDB_StorageType_4096(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(apThis);
	return apThis;
}

// @f4 0x140363050  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_PreloadTask {
namespace BGSCombinedCellGeometryDB {
class LoadTask;
struct CDXInfoKey {
    uint64_t uiKeyA;
    uint64_t uiKeyB;
};
class PreloadTask {
public:
    struct PreloadRequest {
        PreloadRequest() {
            CellKey.uiKeyA = 0;
            CellKey.uiKeyB = 0;
            spLoadTask = 0;
        }
        CDXInfoKey CellKey;
        LoadTask* spLoadTask;
    };
};
}  // namespace BGSCombinedCellGeometryDB
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140363050
template <>
ObjQueueBase<
    PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest, 2048, 0>,
    BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,
    1024,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 1024; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_PreloadTask

// @f4 0x140363210  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384 {
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BGSCombinedCellGeometryDB {
class LoadTask;
namespace ModelDB {
struct DBTraits {
    struct StorageType {
        NiPointer<NiNode> spNode;
        NiPointer<LoadTask> spOwner;
    };
};
}  // namespace ModelDB
}  // namespace BGSCombinedCellGeometryDB
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140363210
template <>
ObjQueueBase<
    PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, 16384, 0>,
    BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
    8192,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 8192; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384

// @f4 0x1403633d0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_Data {
struct StreamRequest {
    uint64_t keyHigh, keyLow;
    StreamRequest* left;
    StreamRequest* right;
    StreamRequest** root;
    uintptr_t parentAndBlack;
    StreamRequest** tableSlot;
    void* entry;

    StreamRequest() : keyHigh(~uint64_t(0)), keyLow(~uint64_t(0)), left(0), right(0),
                      root(0), parentAndBlack(0), tableSlot(0), entry(0) {}
};

// Each cursor occupies a separate 128-byte region.
struct PointerQueue {
    __declspec(align(64)) StreamRequest* slots[4];
    char slotIsolation[96];
    volatile unsigned start;
    char startIsolation[124];
    volatile unsigned fetched;
    char fetchedIsolation[124];
    volatile unsigned end;
    char endIsolation[124];
    volatile unsigned allocated;
    char allocatedIsolation[124];

    PointerQueue& reset() {
        memset(slots, 0, sizeof(slots));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
        return *this;
    }
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add_Data(PointerQueue*, StreamRequest*);

struct StreamRequestPool {
    StreamRequest items[2];
    PointerQueue queued, free;
    StreamRequestPool();
};

// src: reasoned from the resource streamer and its free request queue.
StreamRequestPool::StreamRequestPool() {
    queued.reset();
    free.reset();
    for (unsigned i = 0; i < 2; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_Data(&free, &items[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_Data

// @f4 0x1403635f0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096 {
struct Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct Ring {
    void* buf[8192];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(Ring* r, Entry* e);

struct LockFreeEntryMap {
    Entry entries[4096];
    Ring ring1;
    Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 4096 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 4096; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096

// @f4 0x1403637e0  bscore/bstlocklessqueue.h:193
// src: REASONED clears the ring storage and resets its indices.
uint32_t* ClearRingStorage4000And4Indices(uint32_t* fields) {
    memset(fields, 0, 0x4000);
    fields[4096] = 0;
    fields[4160] = 0;
    fields[4128] = 0;
    fields[4192] = 0;
    return fields;
}

// @f4 0x140363820  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x20000];
    uint32_t count20000;
    char unknown20004[0x7c];
    uint32_t count20080;
    char unknown20084[0x7c];
    uint32_t count20100;
    char unknown20104[0x7c];
    uint32_t count20180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384()
{
    memset(data, 0, sizeof(data));
    count20000 = 0;
    count20100 = 0;
    count20080 = 0;
    count20180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384

// @f4 0x140363890  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x10000];
    uint32_t count10000;
    char unknown10004[0x7c];
    uint32_t count10080;
    char unknown10084[0x7c];
    uint32_t count10100;
    char unknown10104[0x7c];
    uint32_t count10180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096()
{
    memset(data, 0, sizeof(data));
    count10000 = 0;
    count10100 = 0;
    count10080 = 0;
    count10180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096

// @f4 0x1403638d0  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_Data {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable();
};

SlotTable::SlotTable()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace ns_BSResource_REntryCache_ctor_Data

// @f4 0x140363930  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_ModelDB {
void* BSResource_DAP_Allocate(uint32_t size);

// A 32-bit value shared between threads; assignment hands back the stored value.
struct AtomicValue {
    volatile uint32_t value;

    AtomicValue(uint32_t initial) : value(initial) {}
    uint32_t operator=(const AtomicValue& other)
    {
        value = other.value;
        return value;
    }
};

struct BucketTable {
    AtomicValue lock;
    void** buckets;
    uint32_t bucketCount;
    uint32_t count;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;

    BucketTable* BSResource_REntryCache_ctor_BGSCombinedCellGeometryDB();
};

// Sets up an empty table of 64 cleared buckets.
BucketTable* BucketTable::BSResource_REntryCache_ctor_BGSCombinedCellGeometryDB()
{
    lock = AtomicValue(0);
    buckets = static_cast<void**>(BSResource_DAP_Allocate(0x200));
    bucketCount = 0x40;
    count = 0;
    unk18 = 0;
    unk1C = 0x10;
    unk20 = 0;
    memset(buckets, 0, 0x200);
    return this;
}
}   // namespace ns_BSResource_REntryCache_ctor_ModelDB

// @f4 0x140363a10  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_Data {
class BSFixedString {public:const char* pData;BSFixedString();};
class BGSCombinedCellGeometryDB {public:class Data;struct DBTraits {struct ArgsType {};};};
template<class T>struct BSTAtomicValue {T Value;BSTAtomicValue(T value):Value(value){}operator T()const{return Value;}};
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSTLocklessQueue {
template<class T,unsigned int N,unsigned int Flag>class __declspec(align(128)) PtrMultiProdCons {
 T* QueueA[N];
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueStart;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueFetched;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueEnd;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueAlloced;
};
template<class Queue,class T,unsigned int N,unsigned int Flag>class ObjQueueBase {T ObjectA[N];Queue Queued,Free;ObjQueueBase();template<class,unsigned int,unsigned int>friend class ObjMultiProdCons;};
template<class T,unsigned int N,unsigned int Flag>class ObjMultiProdCons:public ObjQueueBase<PtrMultiProdCons<T,N*2,Flag>,T,N,Flag> {};
}
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T>class EntryDB;
template<class T,class DB>struct EntryDBTraits {struct CArgs {typename T::ArgsType UserArgs;BSFixedString NameText;CArgs():UserArgs(),NameText(){}};};
template<class T,class Args>class Entry;
template<class E,class DB>class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count>struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits>class __declspec(align(128)) REntryCache {
public:
 // bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type.
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0){ppTable=(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N>struct StreamerTraits;
template<class T,class Args,class DB,unsigned int N>struct StreamerTraits<RHandleType<Entry<T,Args>,DB>,N> {
 struct StreamRequest {unsigned __int64 KeyHigh,KeyLow;StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;unsigned __int64 ParentAndBlack;StreamRequest** ppTableSlot;Entry<T,Args>* pEntry;StreamRequest():KeyHigh(~0ull),KeyLow(~0ull),pLeft(0),pRight(0),ppRoot(0),ParentAndBlack(0),ppTableSlot(0),pEntry(0){}};
};
template<class Handle,unsigned int N>class Streamer;
template<class T,class Args,class DB,unsigned int N>class __declspec(align(128)) Streamer<RHandleType<Entry<T,Args>,DB>,N> {
 typedef typename StreamerTraits<RHandleType<Entry<T,Args>,DB>,N>::StreamRequest Request;
 Request* pTableA[N*2];
 BSTLocklessQueue::ObjMultiProdCons<Request,N,0> Queue;
 Args CArgsA[N];
 __declspec(align(128)) BSNonReentrantSpinLock SchedProtect;
 __declspec(align(64)) Request RescheduleSearchRequest;
 __declspec(align(128)) BSTAtomicValue<unsigned int> IDGen;
 Request* pRoot;Request* pLowest;Request* pTombstone;unsigned int TableActive;
public:Streamer();
};
extern unsigned char BSResource_Streamer_deadbeef_Data;
// src: PC_PDB_2019 0x140363a10
template<>
Streamer<RHandleType<Entry<BGSCombinedCellGeometryDB::Data*,EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs>,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>,2>::Streamer():IDGen(0),pRoot(0),pLowest(0),pTombstone(reinterpret_cast<Request*>(&BSResource_Streamer_deadbeef_Data)),TableActive(0) {
 RescheduleSearchRequest.KeyHigh=0;
 RescheduleSearchRequest.KeyLow=0;
 std::memset(pTableA,0,sizeof(pTableA));
}
static_assert(sizeof(Streamer<RHandleType<Entry<BGSCombinedCellGeometryDB::Data*,EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs>,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>,2>)==1920,"Combined streamer layout");
}
}   // namespace ns_BSResource_Streamer_ctor_Data

// @f4 0x140363c00  bscore/BSSemaphore.h:61
// Reference: saved FNV semaphore creation wrapper; target IAT identifies CreateSemaphoreA.
struct Semaphore {HANDLE handle;Semaphore* BSSemaphore_ctor_int(long,long);};
Semaphore* Semaphore::BSSemaphore_ctor_int(long initialCount,long maximumCount){handle=CreateSemaphoreA(0,initialCount,maximumCount,0);return this;}

// @f4 0x140363c20  bsresource/BSResourceEntryDB.h:432
extern void BSFixedString_ctor(void *);

uint8_t * BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB(uint8_t *self)
{
  memset(self, 0, sizeof(uint8_t));
  BSFixedString_ctor(self + 8);
  return self;
}

// @f4 0x140363c40  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_ModelDB_ArgsType {
uint64_t BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_2(uint64_t, uint64_t);
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_ModelDB_ArgsType(uint64_t self, uint64_t aNameText, uint64_t arUserArgs)
{
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_2(self, arUserArgs);
    BSFixedString_ctor_2(self + 0x18, aNameText);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_ModelDB_ArgsType

// @f4 0x140363c80  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_ModelDB_BGSCombinedCellGeometryDB {
uint64_t BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_2();
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_ModelDB(uint64_t self, uint64_t arRhs)
{
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_2();
    BSFixedString_ctor_2(self + 0x18, arRhs + 0x18);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSCombinedCellGeometryDB_ModelDB_BGSCombinedCellGeometryDB

// @f4 0x140363cb0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:541
namespace ns_BGSCombinedCellGeometryDB_CDX_ctor {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BGSCombinedCellGeometryDB::CDX here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// src: RTTI — the vftables stamped into the object identify the CDX view of
// BGSCombinedCellGeometryDB, built over a BSTEventSink<ClearRegistryEvent>.
extern "C" char BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable[];
extern "C" char BGSCombinedCellGeometryDB_CDX_vftable[];
extern "C" void* BSTSingletonSDMBase_pinstanceS_CDX;
extern "C" void* BSReadWriteLock_ctor(void* self);
extern "C" void BSBTreeFile_MemoryPager_ctor(void* self, uint32_t count, uint32_t itemSize);
extern "C" uint8_t BSBTreeFile_MemoryPager_AcquireRoot(void* data, void** out, void* field28, uint32_t* flag);

typedef void* volatile observed_ptr;

struct CombinedCellGeometryView {
    void* vtable;           // 0x00
    uint32_t unk08;         // 0x08
    uint32_t unk0c;         // 0x0c
    uint32_t unk10;         // 0x10
    uint32_t unk14;         // 0x14
    void* volatile field18; // 0x18
    void* volatile field20; // 0x20
    void* field28;          // 0x28
    PairOfUInt32 lock30;      // 0x30
};

void* ConstructCombinedCellGeometryView(CombinedCellGeometryView* self)
{
    self->vtable = &BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;

    void* base = &self->unk08;
    BSTSingletonSDMBase_pinstanceS_CDX = base ? (char*)base - 8 : 0;

    self->vtable = &BGSCombinedCellGeometryDB_CDX_vftable;
    void* made = BSReadWriteLock_ctor(&self->unk0c);
    void* store = &self->unk14;
    void* observed = *(observed_ptr*)made;
    (void)observed;
    BSBTreeFile_MemoryPager_ctor(store, 1, 0x1000);

    self->field18 = store;
    self->field20 = 0;
    self->lock30.first = 0;
    self->lock30.second = 0;
    void* out;
    uint32_t flag;
    out = 0;
    self->field28 = 0;
    flag = 0;
    uint8_t added = BSBTreeFile_MemoryPager_AcquireRoot(self->field18, &out, &self->field28, &flag);

    self->field20 = out;
    if (flag)
        ((uint32_t*)out)[0x3ff] = 0x80000000u;
    self->lock30.second += added;
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_ctor

// @f4 0x140363db0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:294
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ctor_BSResource {
extern int BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(uint32_t value);

struct CDXInfoKey {
    uint64_t lo;
    uint64_t hi;
};

struct ID {
    uint32_t lo;
    uint32_t mid;
    uint32_t hi;
};

CDXInfoKey *BGSCombinedCellGeometryDB_CDXInfoKey_ctor_BSResource(CDXInfoKey *out, const uint64_t *aCellKey, const ID *aResourceID)
{
    out->lo = (uint64_t)(int64_t)BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(aResourceID->mid) | (*aCellKey & 0xffffffffffffff80ULL);
    out->hi = (uint64_t)aResourceID->lo | ((uint64_t)aResourceID->hi << 32);
    return out;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ctor_BSResource

// @f4 0x140363e40  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:299
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ctor_TESObjectCELL {
extern "C" uint32_t TESObjectCELL_GetDataX(void* self);
extern "C" uint32_t TESObjectCELL_GetDataY(void* self);

struct CDXInfoKey {
    uint64_t value;
    uint64_t unk08;
};

struct TESObjectCELL {
    uint8_t unk00[0x14];
    uint32_t iFormID;
    uint8_t unk18[0x28];
    uint8_t flags40;
    uint8_t unk41[0x87];
    void* pWorldSpace;
};

extern "C" CDXInfoKey* BGSCombinedCellGeometryDB_CDXInfoKey_ctor_TESObjectCELL(CDXInfoKey* self, TESObjectCELL* aCell)
{
    self->unk08 = 0;
    if (aCell->flags40 & 1) {
        uint64_t v = static_cast<uint64_t>(aCell->iFormID) << 32;
        v |= 0x80ULL;
        self->value = v;
        return self;
    }
    void* p = aCell->pWorldSpace;
    if (p != nullptr) {
        uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x14);
        uint32_t a = TESObjectCELL_GetDataX(aCell);
        uint64_t rdi = (static_cast<uint64_t>(ebx) << 12) | (a & 0xfffU);
        rdi <<= 12;
        uint32_t b = TESObjectCELL_GetDataY(aCell);
        uint64_t r = (rdi) | (b & 0xfffU);
        self->value = r << 8;
        return self;
    }
    self->value = 0;
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ctor_TESObjectCELL

// @f4 0x140363fb0  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BGSCombinedCellGeometryDB_ModelDB {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_3(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor_BGSCombinedCellGeometryDB_ModelDB(Object* destination, Object* aRhs)
{
    destination->unknown000 = aRhs->unknown000;
    aRhs->unknown000 = 0;
    BSFixedString_ctor_3(destination->unknown008, aRhs->unknown008);
    destination->unknown010 = aRhs->unknown010;
    aRhs->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BGSCombinedCellGeometryDB_ModelDB

// @f4 0x140364000  bsmain/BSQueuedResourceCollection.h:104
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_StorageType {
void BSFixedString_ctor_3(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_StorageType(void** apThis, void** amHandle, void* amName)
{
	apThis[0] = *amHandle;
	*amHandle = 0;
	BSFixedString_ctor_3(apThis + 1, amName);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_StorageType

// @f4 0x140364390  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:423
namespace ns_BGSCombinedCellGeometryDB_CDX_Pager_ctor {
void BSBTreeFile_MemoryPager_ctor(void*, void*, int);

void* BGSCombinedCellGeometryDB_CDX_Pager_ctor(void* apArg1, void* aPageCount)
{
    BSBTreeFile_MemoryPager_ctor(apArg1, aPageCount, 0x1000);
    return apArg1;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_Pager_ctor

// @f4 0x140364430  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1652
namespace ns_BGSCombinedCellGeometryDB_PreloadTask_ctor {
uint64_t IOSystemTask_ctor();
uint64_t BSTLocklessQueue_ObjQueueBase_ctor_PreloadTask(uint64_t);

extern unsigned char BGSCombinedCellGeometryDB_PreloadTask_vftable[];
extern unsigned char BSTCommonStaticMessageQueue_vftable_PreloadTask[];

uint64_t BGSCombinedCellGeometryDB_PreloadTask_ctor(uint64_t self)
{
    IOSystemTask_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSCombinedCellGeometryDB_PreloadTask_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x80) = reinterpret_cast<uintptr_t>(BSTCommonStaticMessageQueue_vftable_PreloadTask);
    if (!(self + 0x100 == 0)) {
        BSTLocklessQueue_ObjQueueBase_ctor_PreloadTask(self + 0x100);
        *reinterpret_cast<uint64_t*>(self + 0xe500) = self + 0x100;
        return self;
    }
    *reinterpret_cast<uint64_t*>(self + 0xe500) = 0;
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_PreloadTask_ctor

// @f4 0x1403644a0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:447
namespace ns_BGSCombinedCellGeometryDB_CDX_PsgBatchIter_ctor {
extern uint32_t BSStaticTriShapeDB_ExtC;
extern uint32_t BSStaticTriShapeDB_ExtC_uiExt;
extern uint32_t BSStaticTriShapeDB_ExtC_uiDir;

int32_t BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(uint32_t a);
bool BSResource_EnableSignalOnPrefetch(bool a);
void BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(void* a, void* b, void* c);

struct Pair {
    uint64_t a;
    uint32_t lo;
    uint32_t hi;
};

namespace BGSCombinedCellGeometryDB {
namespace CDX {

class PsgBatchIter {
public:
    virtual void Dummy();
    PsgBatchIter(const Pair* src, void* p1, void* p2);

    Pair first;
    Pair second;
    void* ptr1;
    void* ptr2;
    bool flag;
};

static inline void InitPair(Pair* p, const Pair* src)
{
    p->a = (src->a & ~0x7fULL) | BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(BSStaticTriShapeDB_ExtC_uiExt);
    *(uint64_t*)((uint8_t*)p + 8) = ((uint64_t)BSStaticTriShapeDB_ExtC_uiDir << 32) | BSStaticTriShapeDB_ExtC;
}

static inline void CopyPair(Pair* dst, const Pair* src)
{
    dst->a = src->a;
    *(uint64_t*)((uint8_t*)dst + 8) = *(const uint64_t*)((const uint8_t*)src + 8);
}

PsgBatchIter::PsgBatchIter(const Pair* aCellKey, void* apTr, void* apCursor)
{
    InitPair(&first, aCellKey);
    CopyPair(&second, &first);
    ptr1 = apTr;
    ptr2 = apCursor;
    flag = BSResource_EnableSignalOnPrefetch(true);
    BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(ptr1, ptr2, &first);
}

}
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_PsgBatchIter_ctor

// @f4 0x140364580  bsmain/BSTextureDB.h:47
namespace ns_BSTextureDB_TextureIDs_ctor {
extern "C" void BSResource_ID_ctor_char_BSResourceID(void* self, const char* str);
extern "C" char str_empty;

struct TextureIDs {
    uint8_t unk00[0xc];
    uint8_t unk0c[0xc];
    uint8_t unk18[0xc];
    uint8_t unk24[0xc];
};

extern "C" TextureIDs* BSTextureDB_TextureIDs_ctor(TextureIDs* self)
{
    BSResource_ID_ctor_char_BSResourceID(self, ".dds");
    BSResource_ID_ctor_char_BSResourceID(self->unk0c, ".ddx");
    BSResource_ID_ctor_char_BSResourceID(self->unk18, ".btx");
    BSResource_ID_ctor_char_BSResourceID(self->unk24, &str_empty);
    return self;
}
}   // namespace ns_BSTextureDB_TextureIDs_ctor

// @f4 0x1403645d0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1818
extern const void* const BGSCombinedCellGeometryDB_Unpacker_Thread_vftable[];
extern uint8_t* BSThread_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBGSCombinedCellGeometryDBUnpackerThread(uint8_t* fields) {
    BSThread_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = BGSCombinedCellGeometryDB_Unpacker_Thread_vftable;
    *reinterpret_cast<uint64_t*>(fields + 0x50) = 0;
    return fields;
}

// @f4 0x140364710  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1893
namespace ns_BGSCombinedCellGeometryDB_Unpacker_ctor {
extern "C" void BSThread_ctor(void* self);
extern "C" void BGSCombinedCellGeometryDB_Unpacker_ThreadData_ctor(void* self);
extern "C" void BSThread_Initialize(void* self, uint32_t a, const char* name);
extern "C" void BSThread_SetThreadPriority(void* self, uint32_t a);
extern "C" void* BSTSingletonSDMBase_pinstanceS_Unpacker;
extern "C" void* BGSCombinedCellGeometryDB_Unpacker_Thread_vftable;

struct Unpacker {
    uint8_t unk00[8];
    uint8_t unk08[0x78];
    uint8_t unk80[0x58];
};

extern "C" Unpacker* BGSCombinedCellGeometryDB_Unpacker_ctor(Unpacker* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    BSTSingletonSDMBase_pinstanceS_Unpacker = self;
    BSThread_ctor(rbx);
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 0x80;
    *reinterpret_cast<void**>(rbx) = &BGSCombinedCellGeometryDB_Unpacker_Thread_vftable;
    *reinterpret_cast<void**>(rbx + 0x50) = nullptr;
    BGSCombinedCellGeometryDB_Unpacker_ThreadData_ctor(rsi);
    uint8_t* rbp = rbx + 0x58;
    if (rbx != rbp) {
        do {
            *reinterpret_cast<void**>(rbx + 0x50) = rsi;
            BSThread_Initialize(rbx, 0x10000, "UnpackTrishapeThread");
            BSThread_SetThreadPriority(rbx, 0);
            rbx += 0x58;
        } while (rbx != rbp);
    }
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_ctor

// @f4 0x1403647d0
namespace ns_BSQueuedResourceCollection_dtor_BGSCombinedCellGeometryDB {
void QueuedFile_dtor(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by BSResource_IEntryDB_PostFlushNotify_dtor.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by BSTArray_Clear_BGSCombinedCellGeometryDB.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown BSTArrayBase_dtor does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void BSTArray_Clear_BGSCombinedCellGeometryDB(QueuedFileMember88* a_member, bool a_release);
void BSTArrayBase_dtor(QueuedFileMemberC0* a_member);
void BSResource_IEntryDB_PostFlushNotify_dtor(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		BSTArray_Clear_BGSCombinedCellGeometryDB(&m_member88, true);
		BSTArrayBase_dtor(&m_memberC0);
		BSResource_IEntryDB_PostFlushNotify_dtor(&m_member60);
	}
};

class LocalQueuedFile : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void BSQueuedResourceCollection_dtor_BGSCombinedCellGeometryDB();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void LocalQueuedFile::BSQueuedResourceCollection_dtor_BGSCombinedCellGeometryDB()
{
	m_parts.Teardown();
	QueuedFile_dtor(this);
}
}   // namespace ns_BSQueuedResourceCollection_dtor_BGSCombinedCellGeometryDB

// @f4 0x140364820  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSCombinedCellGeometryDB {
void BSTArray_Clear_BGSCombinedCellGeometryDB(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BGSCombinedCellGeometryDB(void* apArg1)
{
    BSTArray_Clear_BGSCombinedCellGeometryDB(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTArray_dtor_BGSCombinedCellGeometryDB

// @f4 0x140364870  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_TESBoundObject {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_TESBoundObject(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_TESBoundObject();
};

void Tree::BSTBTreePolicy_dtor_TESBoundObject() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_TESBoundObject(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_TESBoundObject(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_TESBoundObject

// @f4 0x140364a00  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_Data {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_Data(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_Data

// @f4 0x140364b20  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_ModelDB {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_ModelDB(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_ModelDB

// @f4 0x140364c40  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_CDXInfoKey {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);
struct IOTask {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long iRefCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&iRefCount);
        if (r == 0) ReleaseThis(1);
        return r;
    }
};
struct SmartPtr {
    IOTask* ptr;
    ~SmartPtr() { if (ptr) ptr->DecRef(); }
};
struct Item {
    uint64_t pad00[2];
    SmartPtr obj;
};
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFront() {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head); head = next;
    }
    ~ChunkQueue();
};

// Releases remaining queued smart-pointer items and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_CDXInfoKey

// @f4 0x140364d90  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiPointer_NiNode {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj
{
public:
    virtual ~RefObj();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry
{
    void* key;
    RefObj* value;
    Entry* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry* pTable;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode(Entry* apEntry, RefObj** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_NiPointer_NiNode(Table* apThis)
{
    if (apThis->pTable)
    {
        Entry* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode(pEntry, &pEntry->value);
                RefObj* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiPointer_NiNode

// @f4 0x140364e60  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFadeNode {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj
{
public:
    virtual ~RefObj();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry
{
    void* key;
    RefObj* value;
    Entry* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry* pTable;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_BSFadeNode(Entry* apEntry, RefObj** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_BSFadeNode(Table* apThis)
{
    if (apThis->pTable)
    {
        Entry* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFadeNode(pEntry, &pEntry->value);
                RefObj* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFadeNode

// @f4 0x1403650e0
namespace ns_BSTSmallArray_dtor_BGSCombinedCellGeometryDB {
void BSTArray_Clear_BGSCombinedCellGeometryDB(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BGSCombinedCellGeometryDB(void* apArg1)
{
    BSTArray_Clear_BGSCombinedCellGeometryDB(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTSmallArray_dtor_BGSCombinedCellGeometryDB

// @f4 0x140365160  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x880];
    unsigned char m880;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x698];
    unsigned char m728;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
extern unsigned char BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_vftable[];
void BSResource_EntryBucketQueue_Process_Data(void*, void*);
void BSResource_REntryCache_Clear_Data(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_BGSCombinedCellGeometryDB(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_dtor(Object* apArg1)
{
    apArg1->m0 = BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_vftable;
    BSResource_EntryDBBase_EmptyLoadQueue_BGSCombinedCellGeometryDB(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x80;
        do
        {
            Object2* sub = (Object2*)sub2;
            BSResource_EntryBucketQueue_Process_Data(&sub->m880, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB = cur;
    int cur3 = (int)cur + 1;
    Object4* cur2 = (Object4*)&sub2->m728;
    do
    {
        --cur2;
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_Data(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_dtor

// @f4 0x140365220  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_dtor {
// The derived entry-database vtable.  src: RTTI
extern "C" uint8_t BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_vftable[];
// The process-wide entry-database pointer cleared on teardown.  src: reasoned name
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_ModelDB;

// Releases the payload's member object at +0.  src: traced callee
extern "C" void BSResource_EntryDBBase_EmptyLoadQueue_ModelDB(void* object);
// Flushes one of the payload's four streams.  src: traced callee
extern "C" void BSResource_EntryBucketQueue_Process_ModelDB(void* stream, void** cursor);
// Releases the payload's string table.  src: traced callee
extern "C" void BSResource_EntryDBBase_dtor_ModelDB(void* object);
// Sets the base entry-database vtable (the base destructor).  src: traced callee
extern "C" void BSResource_IEntryDB_dtor(void* object);

// The entry-database payload at +0x100 of the store.
// src: reasoned name
struct EntryDBPayload
{
    uint8_t m_kMember00[0x90600];  // 0x00000
    uint8_t m_kStreams[1];         // 0x90600
};

// The combined-cell-geometry store.  src: RTTI (class key
// ??_7?$EntryDB@UDBTraits@BGSCombinedCellGeometryDB@@@BSResource@@6B@)
struct CombinedEntryDB
{
    void* m_pVtable;             // 0x0000
    uint8_t m_auGap0008[0xF8];   // 0x0008
    EntryDBPayload m_kPayload;   // 0x0100
};

// src: reasoned name — releases the store's streams, member and string table.
void BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_dtor(CombinedEntryDB* self)
{
    self->m_pVtable = BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_vftable;

    EntryDBPayload* base = &self->m_kPayload;

    BSResource_EntryDBBase_EmptyLoadQueue_ModelDB(base->m_kMember00);

    {
        void* cursor = base;
        for (uint32_t i = 0; i < 4; ++i)
            BSResource_EntryBucketQueue_Process_ModelDB(base->m_kStreams, &cursor);
    }

    BSTSingletonSDMBase_pinstanceS_ModelDB = 0;

    BSResource_EntryDBBase_dtor_ModelDB(base);

    return BSResource_IEntryDB_dtor(self);
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_dtor

// @f4 0x1403652b0  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BGSCombinedCellGeometryDB {
// Releases the two 16-byte entries at +0x708 (last first), then the member at +0x80 and the pointer at +0x88.

struct Entry16
{
	void BSFixedString_dtor();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct Member80
{
	void BSResource_REntryCache_Clear_Data();

	uint64_t unk00;  // 00
};

void BSResource_DAP_Deallocate(void* a_ptr);

struct Object
{
	void BSResource_EntryDBBase_dtor_BGSCombinedCellGeometryDB();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	Member80 unk80;     // 080
	void* unk88;        // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint64_t unk510;  // 510
	uint64_t unk518;  // 518
	uint64_t unk520;  // 520
	uint64_t unk528;  // 528
	uint64_t unk530;  // 530
	uint64_t unk538;  // 538
	uint64_t unk540;  // 540
	uint64_t unk548;  // 548
	uint64_t unk550;  // 550
	uint64_t unk558;  // 558
	uint64_t unk560;  // 560
	uint64_t unk568;  // 568
	uint64_t unk570;  // 570
	uint64_t unk578;  // 578
	uint64_t unk580;  // 580
	uint64_t unk588;  // 588
	uint64_t unk590;  // 590
	uint64_t unk598;  // 598
	uint64_t unk5A0;  // 5A0
	uint64_t unk5A8;  // 5A8
	uint64_t unk5B0;  // 5B0
	uint64_t unk5B8;  // 5B8
	uint64_t unk5C0;  // 5C0
	uint64_t unk5C8;  // 5C8
	uint64_t unk5D0;  // 5D0
	uint64_t unk5D8;  // 5D8
	uint64_t unk5E0;  // 5E0
	uint64_t unk5E8;  // 5E8
	uint64_t unk5F0;  // 5F0
	uint64_t unk5F8;  // 5F8
	uint64_t unk600;  // 600
	uint64_t unk608;  // 608
	uint64_t unk610;  // 610
	uint64_t unk618;  // 618
	uint64_t unk620;  // 620
	uint64_t unk628;  // 628
	uint64_t unk630;  // 630
	uint64_t unk638;  // 638
	uint64_t unk640;  // 640
	uint64_t unk648;  // 648
	uint64_t unk650;  // 650
	uint64_t unk658;  // 658
	uint64_t unk660;  // 660
	uint64_t unk668;  // 668
	uint64_t unk670;  // 670
	uint64_t unk678;  // 678
	uint64_t unk680;  // 680
	uint64_t unk688;  // 688
	uint64_t unk690;  // 690
	uint64_t unk698;  // 698
	uint64_t unk6A0;  // 6A0
	uint64_t unk6A8;  // 6A8
	uint64_t unk6B0;  // 6B0
	uint64_t unk6B8;  // 6B8
	uint64_t unk6C0;  // 6C0
	uint64_t unk6C8;  // 6C8
	uint64_t unk6D0;  // 6D0
	uint64_t unk6D8;  // 6D8
	uint64_t unk6E0;  // 6E0
	uint64_t unk6E8;  // 6E8
	uint64_t unk6F0;  // 6F0
	uint64_t unk6F8;  // 6F8
	uint64_t unk700;  // 700
	Entry16 unk708[2];  // 708
};

void Object::BSResource_EntryDBBase_dtor_BGSCombinedCellGeometryDB()
{
	int32_t i = 1;
	Entry16* entry = unk708 + 2;
	for (; i >= 0; --i) {
		--entry;
		entry->BSFixedString_dtor();
	}
	unk80.BSResource_REntryCache_Clear_Data();
	BSResource_DAP_Deallocate(unk88);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BGSCombinedCellGeometryDB

// @f4 0x140365310  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_ModelDB {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSResource_REntryCache_Clear_ModelDB(void* member) throw();
void BSResource_DAP_Deallocate(void* value) throw();

class IOTask
{
public:
    virtual ~IOTask() throw();
    char pad08[0x28];
    volatile long refCount;     // 0x30
};

struct Ref
{
    ~Ref() throw()
    {
        IOTask* p = ptr;
        if (p && AtomicDecrement(&p->refCount) == 0)
            delete p;
    }

    IOTask* ptr;
};

struct Slot
{
    Ref ref;              // 0x00
    BSFixedString name;             // 0x08
    char pad10[0x10];
};

class Cache
{
public:
    ~Cache() throw();

    char pad00[0x80];
    char member80[8];               // 0x80
    void* value88;                  // 0x88
    char pad90[0x70510 - 0x90];
    char slotStorage[sizeof(Slot) * 0x1000];   // 0x70510
};

Cache::~Cache() throw()
{
    int i = 0xfff;
    Slot* slot = (Slot*)slotStorage + 0x1000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~Slot();
    }
    BSResource_REntryCache_Clear_ModelDB(member80);
    BSResource_DAP_Deallocate(value88);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_ModelDB

// @f4 0x140365400
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_PreloadTask {
struct IOTask {
    virtual void Destroy(unsigned flags);
    char pad8[0x28];
    volatile long refCount;
};

struct Slot {
    IOTask* object;
    char pad[0x10];
};

struct SlotTable {
    char header[0x10];
    Slot slots[0x400];
};

void BSTLocklessQueue_ObjQueueBase_dtor_PreloadTask(SlotTable* self) {
    int i = 0x3ff;
    Slot* slot = self->slots + 0x400;
    for (; i >= 0; i--) {
        --slot;
        IOTask* object = slot->object;
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                object->Destroy(1);
        }
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_PreloadTask

// @f4 0x140365450
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_ModelDB {
// Destructor of a table of 0x2000 entries (class name unknown). Each entry holds a Gamebryo NiPointer and a
// counted pointer to an object with its own reference count at +0x30 (deleted through its virtual destructor).

// src: Gamebryo (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class IOTask
{
public:
    virtual ~IOTask();

    char unk08[0x30 - 0x08];
    volatile long refCount;   // 30
};

// src: Gamebryo (NiPointer<T>)
template <class T>
class LocalNiPointer
{
public:
    ~LocalNiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

template <class T>
class CountedPtr
{
public:
    ~CountedPtr() throw()
    {
        T* p = object;
        if (p) {
            uint32_t n = _InterlockedDecrement(&p->refCount);
            if (n == 0)
                delete p;
        }
    }

    T* object;
};

struct Entry
{
    LocalNiPointer<NiRefObject> node;      // 00
    CountedPtr<IOTask> data;   // 08
};

struct Table
{
    void BSTLocklessQueue_ObjQueueBase_dtor_ModelDB();

    char entries[0x2000 * sizeof(Entry)];
};

// addr: 0x140365450
// src: reasoned; Gamebryo-style reference-counted table, inferred from the access pattern
// The entries live in raw storage and are destroyed explicitly, last first.
void Table::BSTLocklessQueue_ObjQueueBase_dtor_ModelDB()
{
    Entry* entry = (Entry*)entries + 0x2000;
    for (int i = 0x1fff; i >= 0; --i) {
        --entry;
        entry->~Entry();
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_ModelDB

// @f4 0x1403654d0  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_Data {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_Data(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_Data(NiAVObject* object)
{
    BSResource_REntryCache_Clear_Data(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_Data

// @f4 0x1403654f0  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_ModelDB {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_ModelDB(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_ModelDB(NiAVObject* object)
{
    BSResource_REntryCache_Clear_ModelDB(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_ModelDB

// @f4 0x140365510  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_Data {
// src: PC_PDB_2019 0x140365510

struct Item;
struct RingSlot { char unknown000[0x18]; };
struct RingOwner {
    char unknown000[0x980];
    RingSlot slots[0x80];
    volatile uint32_t index;
};
struct ItemHolder { Item* item; };

extern RingOwner* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Item* item);
void BSResource_EntryQueue_Push_Data(RingSlot* slot, Item* item);

void BSResource_RHandleType_dtor_Data(ItemHolder* holder) {
    Item* item = holder->item;
    if (item) {
        RingOwner* owner = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(item)) {
            uint32_t idx = owner->index + 0x7f;
            idx &= 0x7f;
            BSResource_EntryQueue_Push_Data(&owner->slots[idx], item);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_Data

// @f4 0x140365570  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_BSPrecomputedVisibility {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSPrecomputedVisibility(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSPrecomputedVisibility(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[1248];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BSVisDB;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x140365570
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BSVisDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BSPrecomputedVisibility

// @f4 0x1403655d0  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_Data {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSResource_Streamer_dtor_Data(void* self)
{
    int32_t count = 1;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x628;
    do {
        p -= 0x10;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_Data

// @f4 0x140365680  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:543
namespace ns_BGSCombinedCellGeometryDB_CDX_dtor {
struct Object;

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xc];
	Member14_Object k14;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CDX;
extern void* BGSCombinedCellGeometryDB_CDX_vftable[];
extern void* BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable[];
void BSBTreeFile_MemoryPager_dtor(void*);

void BGSCombinedCellGeometryDB_CDX_dtor(Object* apThis)
{
	apThis->pVtable = BGSCombinedCellGeometryDB_CDX_vftable;
	BSBTreeFile_MemoryPager_dtor(&apThis->k14);
	BSTSingletonSDMBase_pinstanceS_CDX = 0;
	apThis->pVtable = BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_dtor

// @f4 0x140365700  bsmain/BSQueuedResourceCollection.h:117
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BGSCombinedCellGeometryDB {
// addr: 0x140365700
// src: reasoned name

// src: reasoned name
struct Item {
    char unknown000[1];
};

// One slot of the deferred ring.  src: reasoned name
struct RingSlot {
    char unknown000[0x18];
};

// A manager with a ring of 4 deferred slots and the current slot index.  src: reasoned name
struct RingOwner {
    char unknown000[0x90700];
    RingSlot slots[4];
    volatile uint32_t index;
};

// An object holding an item, then a part at +0x8.  src: reasoned name
struct ItemHolder {
    Item* item;
    Part part;

    void BSQueuedResourceCollection_HandleEntry_dtor_BGSCombinedCellGeometryDB();
};

extern RingOwner* BSTSingletonSDMBase_pinstanceS_ModelDB;
void BSFixedString_dtor(Part* part);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Item* item);
void BSResource_EntryQueue_Push_ModelDB(RingSlot* slot, Item* item);

// Tears the part down, then queues the item into the previous ring slot when requested.
void ItemHolder::BSQueuedResourceCollection_HandleEntry_dtor_BGSCombinedCellGeometryDB()
{
    BSFixedString_dtor(&part);
    Item* held = item;
    if (held) {
        RingOwner* owner = BSTSingletonSDMBase_pinstanceS_ModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(held)) {
            uint32_t prev = owner->index + 3;
            BSResource_EntryQueue_Push_ModelDB(&owner->slots[prev & 3], held);
        }
    }
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BGSCombinedCellGeometryDB

// @f4 0x1403659e0  bsmain/BSTextureDB.h:48
// Does nothing (an empty override or callback).
void BSTextureDB_TextureIDs_dtor()
{
}

// @f4 0x1403659f0
namespace ns_BGSCombinedCellGeometryDB_Unpacker_Thread_dtor {
void BSThread_dtor();

void BGSCombinedCellGeometryDB_Unpacker_Thread_dtor(void)
{
    BSThread_dtor();
    return;
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_Thread_dtor

// @f4 0x140365a00
namespace ns_BGSCombinedCellGeometryDB_Unpacker_ThreadData_dtor {

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct BGSCombinedCellGeometryDB
{
    struct ModelDB
    {
        struct DBTraits
        {
            struct StorageType;
        };
    };
};

// Queue of messages of one type.
template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}
};

typedef BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType StorageType;

// Fixed-size message queue with its own events and lock.
class ThreadData : public BSTMessageQueue<StorageType>
{
public:
    void BGSCombinedCellGeometryDB_Unpacker_ThreadData_dtor();

    uint8_t storage[0x60478];
    void* Queue_pLLQueue;          // 0x60480
    uint8_t pad60488[0x78];
    void* events[4];        // 0x60500
    CriticalSection lock;   // 0x60520
};

// Destructor: releases the lock and the four event handles, then tears down to the queue base.
void ThreadData::BGSCombinedCellGeometryDB_Unpacker_ThreadData_dtor()
{
    DeleteCriticalSection(&lock);
    CloseHandle(events[3]);
    CloseHandle(events[2]);
    CloseHandle(events[1]);
    CloseHandle(events[0]);
    Queue_pLLQueue = 0;
    this->BSTMessageQueue<StorageType>::~BSTMessageQueue();
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_ThreadData_dtor

// @f4 0x140365a70  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1915
namespace ns_BGSCombinedCellGeometryDB_Unpacker_dtor {
typedef void* Handle;


extern "C" __declspec(dllimport) int ReleaseSemaphore(Handle semaphore, long releaseCount, long* previousCount);
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

struct Thread
{
    void* vtable;
    CriticalSection handleLock;
    Handle threadHandle;
    uint32_t threadId;
    uint32_t affinityMask;
    const char* name;
    bool bThreadIsActive;
};

struct ThreadData
{
    void* vtable;
    unsigned char messageStorage[0x604f8];
    Handle messageSemaphore;
    Handle writeEvent;
    Handle idleEvent;
    Handle stopEvent;
    CriticalSection queueLock;
};

struct Unpacker
{
    void* vtable;
    Thread thread;
    uint8_t threadNameStorage[0x28];
    ThreadData queue;
    volatile uint32_t running;
    uint32_t pendingCount;
    uint32_t wakeCount;
    bool acceptingMessages;
    volatile bool stopping;
};

extern Unpacker* BSTSingletonSDMBase_pinstanceS_Unpacker;

void BGSCombinedCellGeometryDB_Unpacker_ThreadData_dtor(ThreadData* queue);
void BSThread_dtor(Thread* thread);

void BGSCombinedCellGeometryDB_Unpacker_dtor(Unpacker* worker)
{
    worker->stopping = true;
    ReleaseSemaphore(worker->queue.messageSemaphore, 1, 0);
    uint32_t yieldCount = 0;
    while (worker->running)
    {
        if (yieldCount < 10000)
        {
            ++yieldCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    BGSCombinedCellGeometryDB_Unpacker_ThreadData_dtor(&worker->queue);
    BSThread_dtor(&worker->thread);
    BSTSingletonSDMBase_pinstanceS_Unpacker = 0;
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_dtor

// @f4 0x140365b00  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSCombinedCellGeometryDB {
// src: reasoned name. Reference-counted object with a virtual destructor first in its
// vtable and an interlocked reference count right after the vtable pointer.
class PreloadTask
{
public:
    virtual ~PreloadTask();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    volatile long refCount;  // 08
};

// src: reasoned name. Intrusive smart pointer holding a RefCountedObject.
class RefCountedObjectPtr
{
public:
    RefCountedObjectPtr& operator=(PreloadTask* object);

    PreloadTask* ptr;  // 00
};

RefCountedObjectPtr& RefCountedObjectPtr::operator=(PreloadTask* object)
{
    PreloadTask* old = ptr;
    if (object != old)
    {
        if (object)
            object->IncRef();
        ptr = object;
        if (old)
            old->DecRef();
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSCombinedCellGeometryDB

// @f4 0x140365b40  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSFadeNode_operator_assign_BGSCombinedCellGeometryDB(OwnedRef** destination, OwnedRef* const* source) {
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

// @f4 0x140365b80  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BGSCombinedCellGeometryDB_LoadTask_operator_assign {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_BGSCombinedCellGeometryDB_LoadTask_operator_assign(IOTask** apThis, IOTask* const* arPtr)
{
	IOTask* pNew = *arPtr;
	IOTask* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_BGSCombinedCellGeometryDB_LoadTask_operator_assign

// @f4 0x140365bc0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BGSCombinedCellGeometryDB_LoadTask_operator_assign_2 {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_BGSCombinedCellGeometryDB_LoadTask_operator_assign_2(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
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
}   // namespace ns_NiPointer_BGSCombinedCellGeometryDB_LoadTask_operator_assign_2

// @f4 0x140365c10  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_Data {
struct Item;

// One 0x18-byte ring entry.  src: reasoned name
struct RingSlot {
    char unknown000[0x18];
};

// A manager holding a ring of 128 entries and its write index.  src: reasoned name
struct RingOwner {
    char unknown000[0x980];
    RingSlot slots[0x80];
    volatile uint32_t index;
};

extern RingOwner* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Item* item);
void BSResource_EntryQueue_Push_Data(RingSlot* slot, Item* item);

// A pointer that hands its old item to the ring when replaced.  src: reasoned name
struct ItemPtr {
    Item* item;

    ItemPtr& BSResource_RHandleType_operator_assign_Data(Item* other);
};

// Replaces the item, recording the old one in the most recent ring entry.
ItemPtr& ItemPtr::BSResource_RHandleType_operator_assign_Data(Item* apRhs)
{
    Item* old = item;
    if (apRhs != old) {
        item = apRhs;
        if (old) {
            RingOwner* owner = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old)) {
                uint32_t idx = owner->index + 0x7f;
                idx &= 0x7f;
                BSResource_EntryQueue_Push_Data(&owner->slots[idx], old);
            }
        }
    }
    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_Data

// @f4 0x140365c90  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_ModelDB {
// src: PC_PDB_2019 0x140365c90

namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType {}; }; } }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[36960];
    EntryBucketQueue<EntryType, 4> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_ModelDB;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
    EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>
>& RHandleType<
    Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
    EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>
>::operator=(Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_ModelDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_ModelDB

// @f4 0x140365d10  bsresource/BSResourceEntryDB.h:444
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSCombinedCellGeometryDB {
void BSFixedString_operator_assign(void*, void*);

void* BSResource_EntryDBTraits_CArgs_operator_assign_BGSCombinedCellGeometryDB(void* apArg1, void* arRhs)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(arRhs) + 8;
    BSFixedString_operator_assign(ptr1, ptr2);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSCombinedCellGeometryDB

// @f4 0x140365dd0
namespace ns_BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest_operator_assign {
struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCounted {
    virtual void BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest_operator_assign_vt0(uint32_t flags);
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" Cls* BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest_operator_assign(Cls* self, Cls* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    void* oldPtr = self->unk10;
    void* newPtr = src->unk10;
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted*>(newPtr)->refCount);
        }
        self->unk10 = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&static_cast<RefCounted*>(oldPtr)->refCount) == 0) {
                delete reinterpret_cast<IOTask*>(oldPtr);
            }
        }
    }
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest_operator_assign

// @f4 0x140366410
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BGSCombinedCellGeometryDB {
// src: PC_PDB_2019 0x140366410
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BGSCombinedCellGeometryDB(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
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

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear_BGSCombinedCellGeometryDB(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x140366410
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BGSCombinedCellGeometryDB(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BGSCombinedCellGeometryDB

// @f4 0x1403664a0
namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_PreloadTask {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTMessageQueue_vftable_PreloadTask[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_dtor_PreloadTask(void** self, uint32_t flags) {
    self[7312] = nullptr;
    self[0] = BSTMessageQueue_vftable_PreloadTask;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_PreloadTask

// @f4 0x140366500
namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_ModelDB {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTMessageQueue_vftable_ModelDB[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_dtor_ModelDB(void** self, uint32_t flags) {
    self[49296] = nullptr;
    self[0] = BSTMessageQueue_vftable_ModelDB;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_ModelDB

// @f4 0x140366560
namespace ns_BSTMessageQueue_scalar_deleting_dtor_PreloadTask {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTMessageQueue_vftable_PreloadTask;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_scalar_deleting_dtor_PreloadTask(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTMessageQueue_vftable_PreloadTask;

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
}   // namespace ns_BSTMessageQueue_scalar_deleting_dtor_PreloadTask

// @f4 0x1403665b0
namespace ns_BSTMessageQueue_scalar_deleting_dtor_ModelDB {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTMessageQueue_vftable_ModelDB;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_scalar_deleting_dtor_ModelDB(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTMessageQueue_vftable_ModelDB;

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
}   // namespace ns_BSTMessageQueue_scalar_deleting_dtor_ModelDB

// @f4 0x140366600
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_NiNode_BSTScatterTableDefaultKVStorage {
// Deleting destructor: clears +0x10, releases the intrusive reference at +0x08 and, when bit 0 of the flags is set,
// frees the object to the game heap; returns the object.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

class BSIntrusiveRefCounted
{
public:
	virtual void Unk00();
	virtual void DeleteThis();  // 08

	long refCount;  // 08
};

struct Holder
{
	Holder* BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_NiNode_BSTScatterTableDefaultKVStorage(uint32_t a_flags);

	uint64_t unk00;                // 00
	BSIntrusiveRefCounted* object; // 08
	void* unk10;                   // 10
};

Holder* Holder::BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_NiNode_BSTScatterTableDefaultKVStorage(uint32_t a_flags)
{
	unk10 = 0;
	BSIntrusiveRefCounted* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis();
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_NiNode_BSTScatterTableDefaultKVStorage

// @f4 0x140366670
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFadeNode {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFadeNode(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(ref + 1)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFadeNode

// @f4 0x1403666e0
namespace ns_BSTTuple_scalar_deleting_dtor_BGSCombinedCellGeometryDB {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* a);
extern "C" void MemoryManager_Deallocate(void* memoryManager, void* ptr, bool flag);
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

struct RefCounted {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted* ptr;
};

extern "C" Object* BSTTuple_scalar_deleting_dtor_BGSCombinedCellGeometryDB(Object* self, uint32_t flags)
{
    RefCounted* obj = self->ptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFunc)(RefCounted*, int);
            DtorFunc dtor = reinterpret_cast<DtorFunc>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BGSCombinedCellGeometryDB

// @f4 0x140366750
namespace ns_BSResource_EntryDB_scalar_deleting_dtor_BGSCombinedCellGeometryDB {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_scalar_deleting_dtor_BGSCombinedCellGeometryDB(void* object, uint32_t flags)
{
    BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSResource_EntryDB_scalar_deleting_dtor_BGSCombinedCellGeometryDB

// @f4 0x1403667b0
namespace ns_BSResource_EntryDB_scalar_deleting_dtor_ModelDB {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_scalar_deleting_dtor_ModelDB(void* object, uint32_t flags)
{
    BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSResource_EntryDB_scalar_deleting_dtor_ModelDB

// @f4 0x140366810
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSCombinedCellGeometryDB {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSCombinedCellGeometryDB(void* apArg1, int apArg2)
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
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSCombinedCellGeometryDB

// @f4 0x140366870
namespace ns_BGSCombinedCellGeometryDB_CDX_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSResource
{
    namespace Archive2
    {
        struct ClearRegistryEvent;
    }
}

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct Member
{
    void BSBTreeFile_MemoryPager_dtor(); // destructor
};

class BGSCombinedCellGeometryDB
{
public:
    class CDX;
};

extern BGSCombinedCellGeometryDB::CDX* BSTSingletonSDMBase_pinstanceS_CDX; // the singleton

// src: RTTI
class BGSCombinedCellGeometryDB::CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
{
public:
    CDX() {}
    virtual ~CDX() {}

    CDX* BGSCombinedCellGeometryDB_CDX_scalar_deleting_dtor(uint32_t flags);

    uint8_t          unk08[0xC];
    Member member; // 0x14
};

// Deleting destructor: destroys the member, clears the singleton, runs the sink destructor and frees when bit 0 is set.
BGSCombinedCellGeometryDB::CDX* BGSCombinedCellGeometryDB::CDX::BGSCombinedCellGeometryDB_CDX_scalar_deleting_dtor(uint32_t flags)
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->CDX::CDX();
    member.BSBTreeFile_MemoryPager_dtor();
    BSTSingletonSDMBase_pinstanceS_CDX = NULL;
    this->BSTEventSink<BSResource::Archive2::ClearRegistryEvent>::~BSTEventSink();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_scalar_deleting_dtor

// @f4 0x1403668f0
namespace ns_BGSCombinedCellGeometryDB_Data_scalar_deleting_dtor {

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

// Intrusively counted object; DeleteThis runs on the last release.
class NiNode
{
public:
    virtual ~NiNode();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// Object with two owned containers and a counted reference.
struct Data
{
    void* vtable;
    uint8_t first[0x30];   // 0x08
    uint8_t second[0x28];  // 0x38
    NiNode* PhysicsNode;  // 0x60

    Data* BGSCombinedCellGeometryDB_Data_scalar_deleting_dtor(uint32_t flags);
};

void BSTScatterTableBase_dtor_NiPointer_NiNode(void* list);
void BSTScatterTableBase_dtor_BSFadeNode(void* list);

// Deleting destructor: drops the reference, destroys both containers and frees the object when asked to.
Data* Data::BGSCombinedCellGeometryDB_Data_scalar_deleting_dtor(uint32_t flags)
{
    NiNode* object = PhysicsNode;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    BSTScatterTableBase_dtor_NiPointer_NiNode(second);
    BSTScatterTableBase_dtor_BSFadeNode(first);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_scalar_deleting_dtor

// @f4 0x140366970
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_TESBoundObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_TESBoundObject(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_TESBoundObject

// @f4 0x1403669c0
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BGSCombinedCellGeometryDB {
struct Bucket {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Registry {
    uint8_t unk00[0x90700];
    Bucket buckets[4];
    volatile uint32_t nextIndex;
};

extern Registry* BSTSingletonSDMBase_pinstanceS_ModelDB;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

extern "C" void BSFixedString_dtor(void* apString);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apObject);
extern "C" void BSResource_EntryQueue_Push_ModelDB(void* apBucket, void* apObject);
extern "C" void MemoryManager_UpdateInitState(uint64_t* apBuffer, int* apFence);
extern "C" void MemoryManager_Deallocate(uint64_t* apBuffer, void* apObject, bool abFlag);

struct NativeClosure {
    void* data;
    uint64_t name;

    void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BGSCombinedCellGeometryDB(uint32_t flags);
};

void* NativeClosure::BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BGSCombinedCellGeometryDB(uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(this) + 8);

    void* object = data;
    if (object != 0) {
        Registry* registry = BSTSingletonSDMBase_pinstanceS_ModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(object)) {
            uint32_t index = registry->nextIndex + 3;
            index &= 3;
            BSResource_EntryQueue_Push_ModelDB(&registry->buckets[index], object);
        }
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BGSCombinedCellGeometryDB

// @f4 0x140366a70
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSCombinedCellGeometryDB_LoadTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSCombinedCellGeometryDB_LoadTask_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSCombinedCellGeometryDB_LoadTask_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140366ad0
namespace ns_BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest_scalar_deleting_dtor {
struct MemoryManager;
struct LoadTask;

struct SharedResourceVTable
{
    void (*Destroy)(LoadTask* resource, uint32_t flags);
};

struct LoadTask
{
    const SharedResourceVTable* vtable;
    uint64_t resourceState[5];
    long referenceCount;
};

struct PreloadRequest
{
    void* vtable;
    void* owner;
    LoadTask* resource;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

PreloadRequest* BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest_scalar_deleting_dtor(PreloadRequest* owner, uint32_t flags)
{
    LoadTask* resource = owner->resource;
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
    {
        resource->vtable->Destroy(resource, 1);
    }

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BGSCombinedCellGeometryDB_PreloadTask_PreloadRequest_scalar_deleting_dtor

// @f4 0x140366b40
namespace ns_BGSCombinedCellGeometryDB_PreloadTask_scalar_deleting_dtor {
// BGSCombinedCellGeometryDB_PreloadTask_scalar_deleting_dtor: BGSCombinedCellGeometryDB::PreloadTask, virtual function slot 0 (the deleting
// destructor). Drops the pending request, tears down the request queue and the BSTask base, then
// returns the object to its pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}

    unsigned char pad08[0xe478];
};

namespace BGSCombinedCellGeometryDB
{
    class PreloadTask;
}

void IOSystemTask_dtor(BGSCombinedCellGeometryDB::PreloadTask* a_task);

namespace BGSCombinedCellGeometryDB
{
    class PreloadTask
    {
    public:
        struct PreloadRequest
        {
            void* unk00;
        };

        virtual ~PreloadTask() {}

        PreloadTask* BGSCombinedCellGeometryDB_PreloadTask_scalar_deleting_dtor(unsigned int a_flags);

        unsigned char pad08[0x78];
        BSTMessageQueue<PreloadRequest> requests;
        void* pending;
    };
}

BGSCombinedCellGeometryDB::PreloadTask* BGSCombinedCellGeometryDB::PreloadTask::BGSCombinedCellGeometryDB_PreloadTask_scalar_deleting_dtor(unsigned int a_flags)
{
    this->PreloadTask::~PreloadTask();
    pending = 0;
    requests.BSTMessageQueue<PreloadRequest>::~BSTMessageQueue();
    IOSystemTask_dtor(this);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BGSCombinedCellGeometryDB_PreloadTask_scalar_deleting_dtor

// @f4 0x140366bc0
namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_scalar_deleting_dtor {
// The queue's vtables (primary, then the notify base's).  src: RTTI BGSCombinedCellGeometryDB::ModelDB::QueuedHandles
extern void* BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_vftable_QueuedFile[];
extern void* BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BGSCombinedCellGeometryDB(HandleArray* array, bool freeMemory) throw();   // BSTArray<...>::Clear
void BSTArrayBase_dtor(ArrayBase* base) throw();


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: RTTI BSResource::IEntryDB<PostFlushNotify>
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BGSCombinedCellGeometryDB(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BGSCombinedCellGeometryDB::ModelDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_vftable_BSResource;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_scalar_deleting_dtor(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_scalar_deleting_dtor

// @f4 0x140366c70
namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_scalar_deleting_dtor {
struct Object;
struct IOTask;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
    IOTask* m8; // +0x8
};

struct IOTask
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        IOTask* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->iRefCount);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        NiRefObject* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m_uiRefCount) == 0)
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
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_scalar_deleting_dtor

// @f4 0x140366d00
namespace ns_BGSCombinedCellGeometryDB_Unpacker_Thread_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSThread_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSCombinedCellGeometryDB_Unpacker_Thread_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSThread_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_Thread_scalar_deleting_dtor

// @f4 0x140366d60
namespace ns_BGSCombinedCellGeometryDB_Unpacker_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSCombinedCellGeometryDB_Unpacker_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSCombinedCellGeometryDB_Unpacker_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSCombinedCellGeometryDB_Unpacker_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_scalar_deleting_dtor

// @f4 0x140366e30  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_Data {
extern "C" void BSFixedString_operator_assign(void* a, void* b);

extern "C" void* BSResource_Streamer_AcquireEntry_Data(void* self, void* apReq, void* arArgs)
{
    uint8_t* p2 = static_cast<uint8_t*>(apReq);
    void* saved = *reinterpret_cast<void**>(p2 + 0x38);
    uint8_t* slot = p2 + 0x38;
    uint8_t* p1 = static_cast<uint8_t*>(self);
    int64_t diff = static_cast<int64_t>(reinterpret_cast<uintptr_t>(apReq) - reinterpret_cast<uintptr_t>(self));
    diff += -0x80;
    diff >>= 6;
    uint32_t idx = static_cast<uint32_t>(diff);
    uint8_t* dst = p1 + 0x608 + static_cast<uint64_t>(idx) * 0x10;
    BSFixedString_operator_assign(reinterpret_cast<uint8_t*>(arArgs) + 8, dst);
    *reinterpret_cast<void**>(slot) = nullptr;
    return saved;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_Data

// @f4 0x140366e80  bsresource/bsresourceentrycache.h:534
namespace ns_BSResource_REntryCache_AcquireIfAvail_BGSCombinedCellGeometryDB {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void* __fastcall BSResource_REntryCache_AcquireIfAvailImpl_BGSCombinedCellGeometryDB(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvail_BGSCombinedCellGeometryDB@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailImpl_BGSCombinedCellGeometryDB(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl_BGSCombinedCellGeometryDB(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvail_BGSCombinedCellGeometryDB

// @f4 0x140366f30  bsresource/bsresourceentrycache.h:254
namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_BGSCombinedCellGeometryDB {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_Data[];
Key** BSResource_REntryCache_Search_Data(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailable_BGSCombinedCellGeometryDB(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailable_BGSCombinedCellGeometryDB(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailImpl_BGSCombinedCellGeometryDB@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_Data(self, key, BSResource_REntryCache_deadbeef_Data);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_Data) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable_BGSCombinedCellGeometryDB(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_BGSCombinedCellGeometryDB

// @f4 0x140366fb0  bsresource/bsresourceentrycache.h:548
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
#ifdef __clang__
    void* __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BGSCombinedCellGeometryDB(Lock* self, void* arg);
#else
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BGSCombinedCellGeometryDB(Lock* self, void* arg);
#endif
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BGSCombinedCellGeometryDB(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BGSCombinedCellGeometryDB(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB

// @f4 0x140367060  bsresource/bsresourceentrycache.h:275
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BGSCombinedCellGeometryDB {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_Data[];
Key** BSResource_REntryCache_Search_Data(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailableOrBusy_BGSCombinedCellGeometryDB(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy_BGSCombinedCellGeometryDB(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BGSCombinedCellGeometryDB@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_Data(self, key, BSResource_REntryCache_deadbeef_Data);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_Data) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy_BGSCombinedCellGeometryDB(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BGSCombinedCellGeometryDB

// @f4 0x1403670e0  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_Data {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_Data(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_Data(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_Data

// @f4 0x140367190  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_ModelDB {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_ModelDB(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_ModelDB(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_ModelDB

// @f4 0x140367240  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_Data {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_Data;

Entry** BSResource_REntryCache_Search_Data(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_Data(void* a_map, const Key* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_Data(a_map, arID, &BSResource_REntryCache_deadbeef_Data);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_Data && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_Data

// @f4 0x1403672c0  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_ModelDB {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_ModelDB;

Entry** BSResource_REntryCache_Search_ModelDB(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_ModelDB(void* a_map, const Key* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_ModelDB(a_map, arID, &BSResource_REntryCache_deadbeef_ModelDB);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_ModelDB && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_ModelDB

// @f4 0x140367340  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_Data {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_Data(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleeper.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_Data

// @f4 0x1403673d0  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_ModelDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_ModelDB(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleeper.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_ModelDB

// @f4 0x140367460  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1950
namespace ns_BGSCombinedCellGeometryDB_Unpacker_AcquireUpdate {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);

struct CritSecGuard
{
    CRITICAL_SECTION_X* cs;
    CritSecGuard(CRITICAL_SECTION_X* c) : cs(c) { EnterCriticalSection(cs); }
    ~CritSecGuard() { if (cs) LeaveCriticalSection(cs); }
};

namespace BGSCombinedCellGeometryDB {
class Unpacker
{
public:
    void AcquireUpdate();

    unsigned char pad0[0x60580];
    void* hSemaphore;
    unsigned char pad1[0x60590 - 0x60588];
    void* hWaitEvent;
    void* hResetEvent;
    CRITICAL_SECTION_X lock;
    void* pad2;
    volatile long count;
    volatile bool flag;  // cross-thread "update pending" flag, cleared by the worker in ReleaseUpdate (0x14036e840)
};

// src: PC_PDB_2019 0x140367460
void Unpacker::AcquireUpdate()
{
    {
        CritSecGuard guard(&lock);
        if (!flag)
        {
            ResetEvent(hResetEvent);
            flag = true;
            ReleaseSemaphore(hSemaphore, 1, 0);
        }
    }
    _InterlockedIncrement(&count);
    WaitForSingleObjectEx(hWaitEvent, 0xFFFFFFFF, 0);
}
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_AcquireUpdate

// @f4 0x1403674f0  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_Data {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_Data(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_Data

// @f4 0x140367570  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_ModelDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_ModelDB(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_ModelDB

// @f4 0x1403676f0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BGSCombinedCellGeometryDB {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

struct Unknown_Field {
    void* unk00;
};

void BSFixedString_ctor_3(Unknown_Field* field, Unknown_Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown_Item {
    Unknown_Item(Unknown_Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_3(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown_Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }

    uint32_t BSTArray_Add_BGSCombinedCellGeometryDB(Unknown_Item& item);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown::BSTArray_Add_BGSCombinedCellGeometryDB(Unknown_Item& amValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (Data() + index) Unknown_Item(static_cast<Unknown_Item&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_BGSCombinedCellGeometryDB

// @f4 0x1403677a0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_Data {
void** BSTObjectArena_Reserve_Data(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_Data(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_Data(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_Data

// @f4 0x1403677d0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_ModelDB {
void** BSTObjectArena_Reserve_ModelDB(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_ModelDB(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_ModelDB(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_ModelDB

// @f4 0x140367800  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_PreloadTask {
struct LockFreeQueue {
    void* items[0x800];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_PreloadTask(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_PreloadTask(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7ff] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7ff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_PreloadTask

// @f4 0x1403678d0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueEntry;

struct QueueCursor
{
    __declspec(align(128)) volatile long position;
};

struct WorkQueue
{
    enum { capacity = 0x4000, indexMask = capacity - 1 };

    QueueEntry* entries[capacity];
    QueueCursor reservedRead;
    QueueCursor committedRead;
    QueueCursor committedWrite;
    QueueCursor reservedWrite;
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(WorkQueue* queue, QueueEntry* apElement)
{
    long write = queue->reservedWrite.position;
    for (;;)
    {
        const long nextWrite = static_cast<long>(static_cast<uint32_t>(write) + 1);
        if (((queue->committedRead.position ^ nextWrite) & WorkQueue::indexMask) == 0)
            Sleep(0);
        else if (_InterlockedCompareExchange(&queue->reservedWrite.position, nextWrite, write) == write)
            break;
        write = queue->reservedWrite.position;
    }

    queue->entries[write & WorkQueue::indexMask] = apElement;
    long committed = queue->committedWrite.position;
    while (queue->entries[committed & WorkQueue::indexMask] &&
           queue->committedWrite.position != queue->reservedWrite.position &&
           _InterlockedCompareExchange(&queue->committedWrite.position,
               static_cast<long>(static_cast<uint32_t>(committed) + 1), committed) == committed)
    {
        committed = queue->committedWrite.position;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384

// @f4 0x1403679a0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_Data {
struct LockFreeQueue {
    void* items[0x4];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    uint64_t gap0_08;
    uint64_t gap0_09;
    uint64_t gap0_10;
    uint64_t gap0_11;
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_Data(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_Data(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3] = apElement;
    long tail = writeTail;
    if (items[tail & 0x3]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_Data

// @f4 0x140367a70  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1669
namespace ns_BGSCombinedCellGeometryDB_PreloadTask_AddRequest {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IOManager {
public:
	void ForceSignal();
};

extern IOManager* pIOManager_2;

struct SpinWait {
	SpinWait() : uiCount(0) {}
	void Wait()
	{
		if (uiCount < 10000) {
			++uiCount;
			Sleep(0);
		} else {
			Sleep(1);
		}
	}
	unsigned int uiCount;
};

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey {
public:
	unsigned __int64 HighBits;
	unsigned __int64 LowBits;
};

class LoadTask {
public:
	virtual void DeleteThis(unsigned int auiFlags);
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	volatile long lRefCount;
};

class PreloadTask {
public:
	struct PreloadRequest {
		CDXInfoKey Key;
		LoadTask* pTask;
	};

	class RequestQueue {
	public:
		virtual void Unk00();
		virtual void Unk08();
		virtual bool TryPush(PreloadRequest* apRequest);
	};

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
	uint64_t unk78;
	RequestQueue Queue;

	void AddRequest(const CDXInfoKey& aCellKey, LoadTask* apLoadTask);
};

// src: PC_PDB_2019 0x140367a70
void PreloadTask::AddRequest(const CDXInfoKey& aCellKey, LoadTask* apLoadTask)
{
	LoadTask* pPending = apLoadTask;
	SpinWait kWait;

	for (;;) {
		PreloadRequest kRequest;
		kRequest.pTask = pPending;
		kRequest.Key = aCellKey;

		if (pPending)
			_InterlockedIncrement(&pPending->lRefCount);

		bool bFailed = !Queue.TryPush(&kRequest);

		LoadTask* pReleased = kRequest.pTask;
		if (pReleased) {
			long lRemaining = _InterlockedDecrement(&pReleased->lRefCount);
			if (lRemaining == 0)
				pReleased->DeleteThis(1);
		}

		pIOManager_2->ForceSignal();

		if (!bFailed)
			return;

		kWait.Wait();
	}
}

}
}   // namespace ns_BGSCombinedCellGeometryDB_PreloadTask_AddRequest

// @f4 0x140367b30  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1940
namespace ns_BGSCombinedCellGeometryDB_Unpacker_AddTask {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* a_handle, unsigned long a_milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* a_semaphore, long a_releaseCount, long* a_previousCount);

// BGSCombinedCellGeometryDB_Unpacker_AddTask: blocking push. Waits on the free-slot semaphore until the queue accepts
// a_item, then signals the item semaphore once.

struct PreloadRequest
{
    void* unk00;
};

class RequestQueue
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual bool TryPush(const PreloadRequest& a_item);
};

struct RequestQueueOwner
{
    void BGSCombinedCellGeometryDB_Unpacker_AddTask(const PreloadRequest& a_item);

    unsigned char pad00000[0x80];
    RequestQueue queue;
    unsigned char pad00088[0x604f8];
    void* itemSemaphore;
    void* freeSemaphore;
};

void RequestQueueOwner::BGSCombinedCellGeometryDB_Unpacker_AddTask(const PreloadRequest& arStorage)
{
    do {
        WaitForSingleObject(freeSemaphore, 0xffffffff);
    } while (!queue.TryPush(arStorage));
    ReleaseSemaphore(itemSemaphore, 1, 0);
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_AddTask

// @f4 0x140367c20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSCombinedCellGeometryDB {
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
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BGSCombinedCellGeometryDB();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BGSCombinedCellGeometryDB()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSCombinedCellGeometryDB

// @f4 0x140367c60  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESBoundObject {
// Copies the indexed 8-byte slot of the source table and the entry after it into the destination pair.
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESBoundObject(void* dest, void* apNode, uint32_t auiIndex)
{
    memcpy_s(dest, 8, (char*)apNode + (uint64_t)auiIndex * 8, 8);
    uint64_t value = *(uint64_t*)((char*)apNode + 0x30 + (uint64_t)(auiIndex + 1) * 8);
    *(uint64_t*)((char*)dest + 8) = value;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESBoundObject

// @f4 0x140367ce0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPointer_NiNode_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTScatterTableEntry<uint, NiPointer<NiNode>>: one slot of the hash table.
struct UintNiPointerNiNodeEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, NiPointer<NiNode>>>
struct UintNiPointerNiNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_NiPointer_NiNode_BSTScatterTableDefaultKVStorage(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintNiPointerNiNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_NiPointer_NiNode_BSTScatterTableDefaultKVStorage(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(UintNiPointerNiNodeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPointer_NiNode_BSTScatterTableDefaultKVStorage

// @f4 0x140367d30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFadeNode {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>: one slot of the hash table.
struct BSGeometryNiPointerBSFadeNodeEntry {
    void* key;
    void* value;
    BSGeometryNiPointerBSFadeNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>>
struct BSGeometryNiPointerBSFadeNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSFadeNode(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSGeometryNiPointerBSFadeNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSFadeNode(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSGeometryNiPointerBSFadeNodeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFadeNode

// @f4 0x140367d80  bssystem/BSTBTreeFile.h:1894
namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BGSCombinedCellGeometryDB {
struct LeafEntry {
    unsigned __int64 first;
    unsigned __int64 second;
    LeafEntry(const LeafEntry& other) : first(other.first), second(other.second) {}
};

struct TreeLeaf {
    enum { capacity = 254 };
    LeafEntry entries[capacity];
    unsigned char pageMetadata[28];
    unsigned countAndType;

    unsigned count() const { return countAndType & 0x7fffffff; }
    void setCount(unsigned size) { countAndType = 0x80000000u | size; }

    void copy(unsigned dest, const TreeLeaf& source, unsigned first, unsigned count) {
        if (count != 0) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memcpy_s(entries + dest, bytes, source.entries + first, bytes);
        }
    }

    void openSlot(unsigned index, unsigned count) {
        if (count) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memmove_s(entries + index + 1, bytes, entries + index, bytes);
        }
    }

    void move(unsigned dest, unsigned first, unsigned count) {
        if (first != dest && count) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memmove_s(entries + dest, bytes, entries + first, bytes);
        }
    }
};

struct LeafSplit {
    unsigned middle;
    unsigned transfer;
};

struct InteriorPage {
    LeafEntry keys[170];
};

enum RebalancedSide { Neither, MovedLeft, MovedRight };

bool BSBTreeFile_PGFSEDL_BalancedInsert(TreeLeaf* apLeft, TreeLeaf* apRight, TreeLeaf* apNode, const LeafEntry& arEntry,
                   unsigned auiPos, InteriorPage* apParent, unsigned auiParentPos, RebalancedSide& aruiDirtyFlags)
{
    const unsigned capacity = TreeLeaf::capacity;
    enum { leftSibling, rightSibling };
    unsigned sizes[2];
    const unsigned leftSize = apLeft ? apLeft->count() : capacity;
    sizes[leftSibling] = leftSize;
    sizes[rightSibling] = apRight ? apRight->count() : capacity;

    bool success;
    if (sizes[rightSibling] < capacity) {
        LeafSplit split;
        split.middle = (sizes[rightSibling] + capacity) / 2;
        split.transfer = capacity - split.middle;
        apRight->move(split.transfer, 0, sizes[rightSibling]);
        if (auiPos <= split.middle) {
            apRight->copy(0, *apNode, split.middle, split.transfer);
            apNode->openSlot(auiPos, split.middle - auiPos);
            new (apNode->entries + auiPos) LeafEntry(arEntry);
        } else {
            unsigned suffixStart = auiPos - split.middle;
            unsigned rightIndex = suffixStart - 1;
            apRight->copy(0, *apNode, split.middle + 1, rightIndex);
            new (apRight->entries + rightIndex) LeafEntry(arEntry);
            apRight->copy(suffixStart, *apNode, auiPos, capacity - auiPos);
        }
        unsigned siblingSize = sizes[rightSibling] + split.transfer;
        apNode->setCount(split.middle + 1);
        apRight->setCount(siblingSize);
        apParent->keys[auiParentPos] = apNode->entries[split.middle];
        aruiDirtyFlags = MovedRight;
        success = true;
    } else if (sizes[leftSibling] < sizes[rightSibling]) {
        LeafSplit split;
        split.middle = (sizes[leftSibling] + capacity) / 2;
        split.transfer = capacity - split.middle;
        if (split.transfer <= auiPos) {
            apLeft->copy(sizes[leftSibling], *apNode, 0, split.transfer);
            unsigned dest = auiPos - split.transfer;
            apNode->move(0, split.transfer, dest);
            new (apNode->entries + auiPos - split.transfer) LeafEntry(arEntry);
            apNode->move(dest + 1, auiPos, capacity - auiPos);
        } else {
            apLeft->copy(sizes[leftSibling], *apNode, 0, auiPos);
            unsigned remaining = split.transfer - auiPos;
            unsigned dest = sizes[leftSibling] + auiPos;
            new (apLeft->entries + dest) LeafEntry(arEntry);
            --remaining;
            apLeft->copy(dest + 1, *apNode, auiPos, remaining);
            apNode->move(0, remaining + auiPos, split.middle + 1);
        }
        unsigned siblingSize = sizes[leftSibling] + split.transfer;
        apNode->setCount(split.middle + 1);
        apLeft->setCount(siblingSize);
        apParent->keys[auiParentPos - 1] = apLeft->entries[siblingSize - 1];
        aruiDirtyFlags = MovedLeft;
        success = true;
    } else {
        success = false;
        aruiDirtyFlags = Neither;
    }
    return success;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BGSCombinedCellGeometryDB

// @f4 0x140368150  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_Data {
struct StorageBlock
{
    uint8_t data[0x400];
    uint8_t* continuation;
};

struct Cursor
{
    const uint8_t* position;
    const StorageBlock* block;

    explicit Cursor(const uint8_t* end) : position(end), block(nullptr) {}
    Cursor(const uint8_t* begin, const StorageBlock* storage)
        : position(storage ? begin : nullptr), block(storage) {}
};

struct SegmentedStorage
{
    void* allocator;
    StorageBlock* firstBlock;
    StorageBlock* writeBlock;
    StorageBlock* lastBlock;
    size_t size;
    uint8_t* end;
    uint8_t* begin;

    Cursor BSTObjectArena_Begin_Data() const;
};

inline const uint8_t* EndPosition(const StorageBlock* block, const uint8_t* position)
{
    if (block && position >= block->data + sizeof(block->data))
    {
        const uint8_t* continuation = block->continuation;
        if (continuation)
            position = continuation;
    }
    return position;
}

Cursor SegmentedStorage::BSTObjectArena_Begin_Data() const
{
    const uint8_t* first = begin;
    const uint8_t* last = end;
    return first == last ? Cursor(EndPosition(lastBlock, last)) : Cursor(first, firstBlock);
}
}   // namespace ns_BSTObjectArena_Begin_Data

// @f4 0x1403681c0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_ModelDB {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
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
Cursor* BSTObjectArena_Begin_ModelDB(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_ModelDB

// @f4 0x140368230  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_CDXInfoKey {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_CDXInfoKey

// @f4 0x1403682e0  bsresource/BSResourceEntryDB.h:1664
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_CachedGetAt {
struct Geometry;
struct GeometryTask;
struct GeometryHandle
{
    Geometry* geometry;
};
struct GeometryQueue
{
    uint32_t state;
};
struct GeometryWorker
{
    uint8_t workerState[0x180];
    GeometryQueue queue;
};

Geometry* BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB(GeometryQueue* queue, GeometryTask* task);
Geometry* BSResource_REntryCache_AcquireIfAvail_BGSCombinedCellGeometryDB(GeometryQueue* queue, GeometryTask* task);
void BSResource_RHandleType_operator_assign_Data(GeometryHandle* handle, Geometry* geometry);

bool BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_CachedGetAt(GeometryWorker* worker, GeometryTask* arNameID, GeometryHandle* arResult, bool abAllowFoundIfBusy)
{
    GeometryQueue* queue = &worker->queue;
    Geometry* geometry = abAllowFoundIfBusy ? BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB(queue, arNameID) : BSResource_REntryCache_AcquireIfAvail_BGSCombinedCellGeometryDB(queue, arNameID);
    const bool found = geometry != 0;
    if (arResult->geometry == geometry)
    {
        BSResource_RHandleType_operator_assign_Data(arResult, 0);
    }
    BSResource_RHandleType_operator_assign_Data(arResult, geometry);
    return found;
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_CachedGetAt

// @f4 0x140368350  bsresource/BSResourceEntryDB.h:830
namespace ns_BSResource_EntryDBBase_CachedGetAt_BGSCombinedCellGeometryDB {
// BSResource_EntryDBBase_CachedGetAt_BGSCombinedCellGeometryDB: finds the object for a key in the owner's table (BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB or, when the flag is clear,
// BSResource_REntryCache_AcquireIfAvail_BGSCombinedCellGeometryDB), stores it through the given pointer and returns whether there is one. The owner, its table and the
// object are private stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB(void* key);
    FoundObject* BSResource_REntryCache_AcquireIfAvail_BGSCombinedCellGeometryDB(void* key);

    uint8_t unknown000[0x8];
};

struct TableOwner
{
    bool BSResource_EntryDBBase_CachedGetAt_BGSCombinedCellGeometryDB(void* key, FoundObject*& found, bool second);

    uint8_t unknown000[0x80];
    ObjectTable table;
};

bool TableOwner::BSResource_EntryDBBase_CachedGetAt_BGSCombinedCellGeometryDB(void* arNameID, FoundObject*& arpEntry, bool abAllowFoundIfBusy)
{
    arpEntry = abAllowFoundIfBusy ? table.BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB(arNameID) : table.BSResource_REntryCache_AcquireIfAvail_BGSCombinedCellGeometryDB(arNameID);
    return arpEntry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_CachedGetAt_BGSCombinedCellGeometryDB

// @f4 0x1403683c0  bsresource/BSResourceEntryDB.h:1744
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_Cancel {
struct RHandle {
    EntryNode* pEntry;
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_Data(void* apQueue, EntryNode* apEntry);
extern "C" void BSResource_RHandleType_operator_assign_Data(RHandle* apHandle, EntryNode* apVal);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_Data(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDB {
    uint64_t aHeader[304];
    BucketQueue CancelQueue;

    void Cancel(RHandle& arHandle);
};

// src: PC_PDB_2019 0x1403683c0
void EntryDB::Cancel(RHandle& arHandle) {
    EntryNode* pEntry = arHandle.pEntry;
    if (pEntry) {
        if (BSResource_EntryDBBaseUtil_TryFailEntryAction(pEntry) == 1) {
            CancelQueue.Push(pEntry);
        }
        BSResource_RHandleType_operator_assign_Data(&arHandle, 0);
    }
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_Cancel

// @f4 0x140368430  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_Data {
namespace BSResource
{
    struct EntryBase
    {
        char pad00[0x10];
    };

    class EntryDBBaseUtil
    {
    public:
        enum TryFailAction
        {
            TFA_NONE = 0,
            TFA_RELEASE = 1
        };

        static TryFailAction TryFailEntryAction(EntryBase* apEntry);

        char pad00[0x10];
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        E* pHead;
        E* pTail;
        uint32_t uiCount;
    };

    template <class E, int N>
    class EntryBucketQueue
    {
    public:
        void PushPrevious(E* apEntry)
        {
            uint32_t uiBucket = uiCurrentBucket + N - 1;
            uiBucket %= N;
            Buckets[uiBucket].Push(apEntry);
        }

        EntryQueue<E> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };
}

struct BGSCombinedCellGeometryDB
{
    class Data;
    struct DBTraits
    {
        char pad00[0x70];
    };
};

namespace BSResource
{
    template <class Traits>
    struct EntryDBBase;
}

namespace BSResource
{
    typedef EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> > CCGTraits;
    typedef Entry<BGSCombinedCellGeometryDB::Data*, CCGTraits::CArgs> CCGEntry;

    template <>
    struct EntryDBBase<CCGTraits> : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::DBTraits
    {
        void CancelEntry(CCGEntry* apEntry);

        char pad80[0x800];                              // 0x080 ECache, EStreamer
        EntryBucketQueue<CCGEntry, 128> ReleaseQueue;   // 0x880
    };
}

// src: PC_PDB_2019 0x140368430
void BSResource::EntryDBBase<BSResource::CCGTraits>::CancelEntry(CCGEntry* apEntry)
{
    if (TryFailEntryAction(apEntry) == TFA_RELEASE)
        ReleaseQueue.PushPrevious(apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_Data

// @f4 0x140368480  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_ModelDB {
struct QueuedTask
{
    int BSResource_EntryDBBaseUtil_TryFailEntryAction();
};

// One frame's queue of pending tasks (lock word first).
struct FrameTaskQueue
{
    uint32_t lock;
    uint32_t unk04;
    void* unk08;
    void* unk10;

    void BSResource_EntryQueue_Push_ModelDB(QueuedTask* task);
};

// The four per-frame task queues and the current frame's index.
struct FrameTaskQueues
{
    FrameTaskQueue queues[4];
    uint32_t frame;
};

struct TaskQueueOwner
{
    FrameTaskQueues& GetFrameQueues()
    {
        return *reinterpret_cast<FrameTaskQueues*>(reinterpret_cast<uint8_t*>(this) + 0x90600);
    }

    void BSResource_EntryDBBase_CancelEntry_BGSCombinedCellGeometryDB(QueuedTask* task);
};

// Queues the task on the previous frame's queue once it reports state 1.
void TaskQueueOwner::BSResource_EntryDBBase_CancelEntry_BGSCombinedCellGeometryDB(QueuedTask* apEntry)
{
    if (apEntry->BSResource_EntryDBBaseUtil_TryFailEntryAction() == 1)
    {
        FrameTaskQueues& frames = GetFrameQueues();
        unsigned int previous = frames.frame + 3;
        const unsigned int* index = &previous;
        frames.queues[*index & 3].BSResource_EntryQueue_Push_ModelDB(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_ModelDB

// @f4 0x1403684d0  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BGSCombinedCellGeometryDB(void*);

void BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BGSCombinedCellGeometryDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_CancelLoads

// @f4 0x1403684e0  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_ModelDB(void*);

void BSResource_EntryDB_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_ModelDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_CancelLoads

// @f4 0x1403684f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSCombinedCellGeometryDB {
// addr: 0x1403684f0
// src: PC_PDB_2019 0x1403684f0
// src: public symbol name, PC_PDB_2019 0x1403684f0

// BSFixedString
struct LocalBSFixedString
{
    const char* pData;

    ~LocalBSFixedString() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_ModelDB(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for combined cell geometry models
struct LocalEntryDB
{
    uint8_t pad00000[0x90700];
    LocalEntryQueue queues[4];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_ModelDB;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    ~RHandle()
    {
        LocalEntryBase* pOld = pEntry;
        if (pOld)
        {
            LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_ModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 3;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~3u);
                ((LocalEntryQueue*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_ModelDB(pOld);
            }
        }
    }
};

// BSQueuedResourceCollection::HandleEntry
struct LocalHandleEntry
{
    RHandle hHandle;
    LocalBSFixedString name;
    uint64_t uiState;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    // Deallocate
    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    union
    {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    // Clear
    void BSTArray_Clear_BGSCombinedCellGeometryDB(bool abFreeMemory);

    uint32_t uiSize;
};

template <class T, class Allocator>
void BSTArray<T, Allocator>::BSTArray_Clear_BGSCombinedCellGeometryDB(bool abFreeMemory)
{
    if (this->bLocal ? (void*)this->Local : this->pHeap)
    {
        uint32_t uiCount = uiSize;
        T* pItems = (T*)(this->bLocal ? (void*)this->Local : this->pHeap);
        for (uint32_t i = 0; i < uiCount; ++i)
            pItems[i].~T();
        if (abFreeMemory)
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
        uiSize = 0;
    }
}

template class BSTArray<LocalHandleEntry, BSTSmallArrayHeapAllocator<48> >;
}   // namespace ns_BSTArray_Clear_BGSCombinedCellGeometryDB

// @f4 0x1403685c0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_Data {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_Data(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Data

// @f4 0x140368710  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_ModelDB {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_ModelDB(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_ModelDB

// @f4 0x140368860  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_CDXInfoKey {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj {
    virtual ~RefObj();
    uint8_t pad08[0x28];
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            delete this;
        }
        return r;
    }
};

struct Item {
    uint64_t unk00[2];
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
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

// Destroys remaining smart-pointer items and clears or frees backing queue pages.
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
}   // namespace ns_BSTObjectArena_Clear_CDXInfoKey

// @f4 0x1403689d0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_PreloadTask {
// BSTLocklessQueue_PtrMultiProdCons_Clear_PreloadTask: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_PreloadTask();

    uint64_t       table[0x800];  // 0
    Bucket buckets[4];    // 4000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_PreloadTask()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_PreloadTask

// @f4 0x140368a10  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384: clears the object's 0x20000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384();

    uint64_t       table[0x4000];  // 0
    Bucket buckets[4];    // 20000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384

// @f4 0x140368a80  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096: clears the object's 0x10000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096();

    uint64_t       table[0x2000];  // 0
    Bucket buckets[4];    // 10000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096

// @f4 0x140368ac0  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_Data {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_Data(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_Data

// @f4 0x140368b80  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_ModelDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock word value while a writer holds the lock.
const long kWriteLocked = static_cast<long>(0x80000000u);

// Interlocked helpers on a 32-bit lock word; both operands are read back from memory.
inline long AtomicCompareExchange(volatile long* target, volatile long comparand, volatile long value)
{
    return _InterlockedCompareExchange(target, value, comparand);
}

inline long AtomicExchange(volatile long* target, volatile long value)
{
    return _InterlockedExchange(target, value);
}

// Back-off for a contended lock: yields the time slice 10000 times, then sleeps 1 ms per retry.
struct SpinWait {
    uint32_t count;

    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

// Write-locked slot table: lock word, slot array, slot count and two counters.
struct LockedSlotTable {
    volatile long lock; // +0x00
    uint64_t* slots;    // +0x08
    uint32_t slotCount; // +0x10
    uint32_t unk14;     // +0x14
    uint32_t unk18;     // +0x18

    void BSResource_REntryCache_Clear_ModelDB();
};

// Takes the write lock, zeroes every slot and both counters, then releases the lock.
void LockedSlotTable::BSResource_REntryCache_Clear_ModelDB()
{
    SpinWait spin = { 0 };
    if (AtomicCompareExchange(&lock, 0, kWriteLocked) != 0) {
        do {
            spin.Wait();
        } while (AtomicCompareExchange(&lock, 0, kWriteLocked) != 0);
    }
    _mm_mfence();
    for (uint32_t i = 0; i < slotCount; ++i) {
        slots[i] = 0;
    }
    unk14 = 0;
    unk18 = 0;
    _mm_mfence();
    AtomicExchange(&lock, 0);
}
}   // namespace ns_BSResource_REntryCache_Clear_ModelDB

// @f4 0x140368c40  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_Data {
// BSTObjectArena_ClearFront_Data: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotPool
{
    void BSTObjectArena_ClearFront_Data(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_Data(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_Data

// @f4 0x140368cd0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_ModelDB {
// BSTObjectArena_ClearFront_ModelDB: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotPool
{
    void BSTObjectArena_ClearFront_ModelDB(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_ModelDB(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_ModelDB

// @f4 0x140368d60  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_CDXInfoKey {
uint64_t BSTObjectArena_RemoveHeadPage_CDXInfoKey(uint64_t, uint32_t);
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface_2b {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSTObjectArena_ClearFront_CDXInfoKey(uint64_t arg1, uint8_t abFreeMemory)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101 + 0x10);
    if (!(value201 == 0)) {
        const uint32_t atomicValue291 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value201)->value));
        if (!(atomicValue291 != 0)) {
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface_2b*>(value201)->Invoke(1);
        }
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0x18);
    const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value601 < (value451 + 0x300)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return (value451 + 0x300);
    } else {
        const uint64_t callResult731 = BSTObjectArena_RemoveHeadPage_CDXInfoKey(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return callResult731;
    }
}
}   // namespace ns_BSTObjectArena_ClearFront_CDXInfoKey

// @f4 0x140368dc0  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_TESBoundObject {
extern void BSTBTreePolicy_ClearNode_TESBoundObject(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_TESBoundObject(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_TESBoundObject(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_TESBoundObject

// @f4 0x140369050  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_Data {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_Data(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_Data

// @f4 0x1403690d0  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_ModelDB {
struct Result1;

struct Result1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryBase_ctor_BSResourceEntryDB(Result1*, unsigned __int64);

Result1* BSResource_REntryCache_Create_ModelDB(void*, unsigned __int64 arID)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	BSResource_EntryBase_ctor_BSResourceEntryDB(r1, arID);
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSResource_REntryCache_Create_ModelDB

// @f4 0x1403693c0  bssystem/BSTBTreeFile.h:1271
namespace ns_BSBTreeFile_BPTree_CursorBalancedInsert_BGSCombinedCellGeometryDB {
bool BSBTreeFile_BPTree_CursorTrySiblingOverflow_BGSCombinedCellGeometryDB(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BGSCombinedCellGeometryDB(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void BSBTreeFile_BPTree_CursorBalancedInsert_BGSCombinedCellGeometryDB(uint64_t object, uint64_t arCursor, uint64_t apLeaf, uint64_t arEntry, uint32_t auiLeafPos, uint32_t auiParentIndex)
{
    if (!BSBTreeFile_BPTree_CursorTrySiblingOverflow_BGSCombinedCellGeometryDB(object, arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex))
        BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BGSCombinedCellGeometryDB(object, arCursor, apLeaf, arEntry, auiLeafPos, auiParentIndex);
}
}   // namespace ns_BSBTreeFile_BPTree_CursorBalancedInsert_BGSCombinedCellGeometryDB

// @f4 0x1403694a0  bssystem/BSTBTreeFile.h:809
namespace ns_BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB {
// src: PC_PDB_2019 0x1403694a0

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;

    bool operator==(const CDXInfoKey& o) const { return (HighBits == o.HighBits) & (LowBits == o.LowBits); }
    bool operator<(const CDXInfoKey& o) const { return ((LowBits < o.LowBits) & (HighBits == o.HighBits)) | (HighBits < o.HighBits); }
};
namespace CDX {
class Pager;
}
}

// The tree, its pages and cursor are private stand-ins for the templated game types.
struct CellPage {
    BGSCombinedCellGeometryDB::CDXInfoKey keys[170];
    unsigned __int64 children[170];
    unsigned uiPad[3];
    unsigned uiCount;
};

struct CellLeafNode;

bool BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB(const CellLeafNode* apLeaf, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey, unsigned& auiPosOut);

struct CellPageEntry {
    CellPage* pPage;
    unsigned __int64 uiPageIndex;
};

struct CellCursor {
    CellPageEntry PageA[3];
    unsigned uiPosA[3];
    unsigned uiDepth;
};

struct CellBPTree {
    void* pFPol;
    CellPage* pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

bool BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(const CellBPTree* self, CellCursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey)
{
    unsigned i = 0;
    bool found = false;
    if (arCursor.PageA[0].pPage != self->pRoot) {
        arCursor.PageA[0].pPage = self->pRoot;
        arCursor.PageA[0].uiPageIndex = self->uiRootPageIndex;
    }
    do {
        CellPage* pPage = arCursor.PageA[i].pPage;
        CellPage* pNode = (pPage->uiCount & 0x80000000) ? 0 : pPage;
        if (pNode) {
            unsigned lo = 0;
            unsigned hi = pNode->uiCount;
            while (lo < hi) {
                unsigned mid = (lo + hi) >> 1;
                const BGSCombinedCellGeometryDB::CDXInfoKey& k = pNode->keys[mid];
                if (arKey == k) {
                    hi = mid;
                    break;
                }
                if (arKey < k) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            arCursor.uiPosA[i] = hi;
            ++i;
            const unsigned __int64& child = pNode->children[hi];
            if (arCursor.PageA[i].uiPageIndex != child) {
                arCursor.PageA[i].pPage = (CellPage*)child;
                arCursor.PageA[i].uiPageIndex = child;
            }
        } else {
            found = BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB((const CellLeafNode*)pPage, arKey, arCursor.uiPosA[i]);
            ++i;
        }
    } while (i < self->uiDepth);
    arCursor.uiDepth = i;
    return found;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB

// @f4 0x140369600  bssystem/BSTBTreeFile.h:1012
namespace ns_BSBTreeFile_BPTree_CursorInsertAt_BGSCombinedCellGeometryDB {
// Source: disassembly of 0x140369600 + library pdb_class (BPTree<...,3>, Cursor, Cursor::PageEntry, PagePtr, CDXInfoKey, PGFSEDL::LeafNode, PageBasics::InteriorNode, MemoryPager, CDX::Pager, BSIntToType<1>) + pdb_function 0x140369600 (params arCursor/arEntry/arPrevious/abKeyFound, locals uinewPage/keysplit) + map callee names

// bscoretypes.h
template <int N>
struct BSIntToType {
};

// Layouts below: PC_PDB_2019 class layouts (bgscombinedcellgeometrydb.cpp, bstbtreefile.h)
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    CDXInfoKey() : HighBits(0), LowBits(0) {}
    // src: reasoned (member-wise copy as the disasm of 0x140369600 shows; Q14: a user copy-assign keeps the game's register seats)
    CDXInfoKey& operator=(const CDXInfoKey& arKey)
    {
        HighBits = arKey.HighBits;
        LowBits = arKey.LowBits;
        return *this;
    }

    uint64_t HighBits;   // 0x00
    uint64_t LowBits;    // 0x08
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);

    uint32_t uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode;
};

template <class Key, class Value, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Value EntryA[PageSize / 16 - 2];   // 0x000 (4064 bytes)
    };

    static bool TryInsertAt(LeafNode* apNode, const Key& arEntry, uint32_t auiPos);
    static void InsertSplit(LeafNode* __restrict apNewNode, LeafNode* __restrict apNode, const Key& arEntry, uint32_t auiPos, Key& akeysplit);
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];     // 0x00
        uint32_t uiPosA[Depth];     // 0x30
        uint32_t uiDepth;           // 0x3c
    };

    bool CursorInsertAt(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, BGSCombinedCellGeometryDB::CDXInfoKey& arPrevious, bool abKeyFound);

private:
    bool CursorBalancedInsert(Cursor& arCursor, typename Policy::LeafNode* apNode, const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, uint32_t auiPos, uint32_t auiLevel, BSIntToType<1>);
    void NewRoot(const BGSCombinedCellGeometryDB::CDXInfoKey& akeysplit, uint64_t auiPageIndex);

    Pager* pFPol;                 // 0x00
    PagePtr pRoot;                // 0x08
    uint64_t uiRootPageIndex;     // 0x10
    uint32_t uiActive;            // 0x18
    uint32_t uiDepth;             // 0x1c
};
}

namespace BGSCombinedCellGeometryDB {
class CDX {
public:
    class Pager : public BSBTreeFile::MemoryPager {
    };
};
}

// src: reasoned (alias for the PDB class BPTree<CDX::Pager, PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3>)
typedef BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> CDXTree;

// src: PC_PDB_2019 0x140369600
template <>
bool CDXTree::CursorInsertAt(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, BGSCombinedCellGeometryDB::CDXInfoKey& arPrevious, bool abKeyFound)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        uint32_t uiLevel = arCursor.uiDepth - 1;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        uint32_t uiPos = arCursor.uiPosA[uiLevel];
        if (abKeyFound) {
            arPrevious = pPage.pLN->EntryA[uiPos];
            pPage.pLN->EntryA[uiPos] = arEntry;
            bResult = true;
        } else {
            bResult = TryInsertAt(pPage.pLN, arEntry, uiPos);
            if (!bResult) {
                if (uiLevel) {
                    bResult = CursorBalancedInsert(arCursor, pPage.pLN, arEntry, uiPos, uiLevel - 1, BSIntToType<1>());
                } else {
                    BGSCombinedCellGeometryDB::CDXInfoKey keysplit;
                    uint64_t uinewPage = 0;
                    void* pNewPage = 0;
                    if (pFPol->AllocatePage(pNewPage, uinewPage)) {
                        InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, arEntry, uiPos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        bResult = true;
                    }
                }
            }
            if (bResult)
                ++uiActive;
        }
    }
    return bResult;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertAt_BGSCombinedCellGeometryDB

// @f4 0x140369780  bssystem/BSTBTreeFile.h:1339
namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BGSCombinedCellGeometryDB {
struct TreeKey {
  unsigned __int64 first, second;
  TreeKey() : first(0), second(0) {}
  TreeKey(const TreeKey &k) : first(k.first), second(k.second) {}
};

struct InteriorPage;
typedef InteriorPage *PageLink;
struct InteriorPage {
  TreeKey keys[170];
  PageLink children[171];
  unsigned pageMetadata;
  unsigned count;
  void shiftRight(unsigned index, unsigned end) {
    unsigned moved = end - index;
    if (moved) {
      unsigned keyBytes = moved * sizeof(TreeKey),
               childBytes = moved * sizeof(PageLink);
      memmove_s(keys + index + 1, keyBytes, keys + index, keyBytes);
      memmove_s(children + index + 2, childBytes, children + index + 1,
                childBytes);
    }
  }
  bool insert(const TreeKey &key, PageLink child, unsigned index) {
    unsigned size = count;
    bool fits = size < 170;
    if (fits) {
      shiftRight(index, size);
      new (keys + index) TreeKey(key);
      children[index + 1] = child;
      count = size + 1;
    }
    return fits;
  }
};
typedef InteriorPage TreePage;

struct PageHandle {
  TreePage *page;
  unsigned __int64 pageIndex;
};
struct TreePath {
  PageHandle nodes[3];
  unsigned slots[3];
  unsigned depth;
};
struct PagePtr {
  TreePage *page;
  operator TreePage *() const { return page; }
  TreePage *operator->() const { return page; }
};
struct ChildIndex {
  unsigned __int64 index;
  operator PageLink() const { return (PageLink)index; }
};
struct PageAllocator;
struct Leaf;
struct LeafRecord;
struct ResourceTree {
  PageAllocator *allocator;
  TreePage *root;
  unsigned __int64 rootIndex;
  unsigned records, height;
};
extern bool BSBTreeFile_MemoryPager_AllocatePage(PageAllocator *, TreePage *&, PageLink &);
extern void BSBTreeFile_PGFSEDL_InsertSplit(TreePage *, Leaf *, const LeafRecord &, unsigned,
                          TreeKey &);
extern bool BSBTreeFile_PageBasics_TryOverflowRight(PageLink, TreePage *, const TreeKey &, PageLink,
                          unsigned, TreePage *, unsigned);
extern bool BSBTreeFile_PageBasics_TryOverflowLeft(PageLink, TreePage *, const TreeKey &, PageLink,
                          unsigned, TreePage *, unsigned);
extern void BSBTreeFile_PageBasics_InsertSplit(TreePage *, TreePage *, TreeKey &, PageLink,
                          unsigned);
namespace BGSCombinedCellGeometryDB
{
    class CDXInfoKey
    {
    public:
        unsigned __int64 first, second;
        CDXInfoKey() : first(0), second(0) {}
        CDXInfoKey(const CDXInfoKey& k) : first(k.first), second(k.second) {}
    };

    namespace CDX
    {
        class Pager
        {
        public:
            char pad00[8];
        };
    }
}

namespace BSBTreeFile
{
    template <class TKey, class TValue, int N>
    struct PGFSEDL
    {
        struct LeafNode;

        BGSCombinedCellGeometryDB::CDX::Pager* allocator;
        PagePtr root;
        unsigned __int64 rootIndex;
        unsigned records, height;
    };

    template <class TPager, class TTree, int N>
    class BPTree : public TTree
    {
    public:
        struct Cursor
        {
            PageHandle nodes[3];
            unsigned slots[3];
            unsigned depth;
        };

    private:
        bool CursorInsertSplitNonRoot(Cursor& arCursor, typename TTree::LeafNode* apLeaf,
            const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry,
            unsigned int auiLeafPos, unsigned int auiParentIndex);
    };
}

// src: PC_PDB_2019 0x140369780
bool BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::CursorInsertSplitNonRoot(
    Cursor& arCursor, PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>::LeafNode* apLeaf,
    const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, unsigned int auiLeafPos, unsigned int auiParentIndex) {
  auto *self = this;
  PageLink uinewPage = 0;
  TreePage *newPage = 0;
  bool success = BSBTreeFile_MemoryPager_AllocatePage((PageAllocator*)self->allocator, newPage, uinewPage);
  if (success) {
    BGSCombinedCellGeometryDB::CDXInfoKey keysplit;
    unsigned pending = 1;
    unsigned remainingLevels = auiParentIndex + 1;
    PageLink child = uinewPage;
    BSBTreeFile_PGFSEDL_InsertSplit(newPage, (Leaf*)apLeaf, (const LeafRecord&)arEntry, auiLeafPos, (TreeKey&)keysplit);
    do {
      TreePage *page = arCursor.nodes[auiParentIndex].page;
      unsigned index = arCursor.slots[auiParentIndex];
      if (page->insert((const TreeKey&)keysplit, child, index))
        pending = false;
      else {
        if (auiParentIndex) {
          unsigned parentLevel = auiParentIndex - 1;
          TreePage *parent = arCursor.nodes[parentLevel].page;
          unsigned branch = arCursor.slots[parentLevel];
          if (branch + 1 <= parent->count &&
              BSBTreeFile_PageBasics_TryOverflowRight(parent->children[branch + 1], page, (const TreeKey&)keysplit, child,
                            index, parent, branch))
            pending = false;
          if (pending && branch &&
              BSBTreeFile_PageBasics_TryOverflowLeft(parent->children[branch - 1], page, (const TreeKey&)keysplit, child,
                            index, parent, branch))
            pending = false;
        }
        if (pending) {
          TreePage *right = 0;
          if (BSBTreeFile_MemoryPager_AllocatePage((PageAllocator*)self->allocator, right, uinewPage)) {
            BSBTreeFile_PageBasics_InsertSplit(right, page, (TreeKey&)keysplit, child, index);
            child = uinewPage;
            remainingLevels = auiParentIndex--;
          }
        }
      }
      if (!remainingLevels) {
        if (pending) {
          PageLink left = 0;
          TreePage *copy = 0;
          if (BSBTreeFile_MemoryPager_AllocatePage((PageAllocator*)self->allocator, copy, left)) {
            memcpy_s(copy, sizeof(TreePage), self->root, sizeof(TreePage));
            PagePtr root = self->root;
            ChildIndex leftChild = { (unsigned __int64)left };
            new (root->keys) TreeKey((const TreeKey&)keysplit);
            root->children[0] = leftChild;
            root->children[1] = child;
            root->count = 1;
            ++self->height;
          }
        }
        return true;
      }
    } while (pending);
    return true;
  }
  return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorInsertSplitNonRoot_BGSCombinedCellGeometryDB

// @f4 0x140369ab0  bssystem/BSTBTreeFile.h:871
namespace ns_BSBTreeFile_BPTree_CursorNext_BGSCombinedCellGeometryDB {
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;
};
class CDX {
public:
    class Pager;
};
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    static const unsigned* QFlagsAddr(const void* page) {
        return static_cast<const unsigned*>(page) + PageSize / sizeof(unsigned) - 1;
    }

    struct InteriorNode {
        Key KeyA[170];
        unsigned __int64 uiPageIndexA[171];
    };

    static const InteriorNode* QInteriorNode(const void* page) {
        return (*QFlagsAddr(page) & 0x80000000) ? 0 : static_cast<const InteriorNode*>(page);
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Entry EntryA[254];
    };

    static bool GetAt(LeafNode* node, unsigned pos, Entry& entry) {
        bool valid = pos < (*PageBasics<Key, PageSize>::QFlagsAddr(node) & 0x7fffffff);
        if (valid)
            entry = node->EntryA[pos];
        return valid;
    }
};

template<class Pager, class Policy, int MaxDepth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        operator typename Policy::LeafNode*() const { return pLN; }
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    bool CursorGetAt(const Cursor& cursor, BGSCombinedCellGeometryDB::CDXInfoKey& entry) const {
        return cursor.uiDepth == uiDepth &&
               Policy::GetAt(cursor.PageA[uiDepth - 1].pPage, cursor.uiPosA[uiDepth - 1], entry);
    }

    bool CursorNext(Cursor& arCursor, BGSCombinedCellGeometryDB::CDXInfoKey& arEntry) const;

    Pager* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

typedef BGSCombinedCellGeometryDB::CDXInfoKey Key;
typedef PGFSEDL<Key, Key, 4096> Policy;
typedef BPTree<BGSCombinedCellGeometryDB::CDX::Pager, Policy, 3> Tree;

// src: PC_PDB_2019 0x140369ab0
template<> bool Tree::CursorNext(Cursor& arCursor, Key& arEntry) const
{
    bool found = GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);

    if (found) {
        ++arCursor.uiPosA[arCursor.uiDepth - 1];
    } else if (uiDepth > 1) {
        unsigned level = arCursor.uiDepth - 2;
        for (;;) {
            unsigned next = arCursor.uiPosA[level] + 1;
            PagePtr page = arCursor.PageA[level].pPage;
            if (next <= *QFlagsAddr(arCursor.PageA[level].pPage.pIN)) {
                const Policy::InteriorNode* node = QInteriorNode(page.pV);
                do {
                    arCursor.uiPosA[level++] = next;
                    page.pV = reinterpret_cast<void*>(node->uiPageIndexA[next]);
                    arCursor.PageA[level].pPage = page;
                    arCursor.PageA[level].uiPageIndex = node->uiPageIndexA[next];
                    node = QInteriorNode(page.pV);
                    next = 0;
                } while (node);

                arCursor.uiPosA[level] = 0;
                found = CursorGetAt(arCursor, arEntry);
                ++arCursor.uiPosA[level];
                if (found)
                    break;
            } else if (level) {
                --level;
                continue;
            } else {
                break;
            }
        }
    }
    return found;
}
}
}   // namespace ns_BSBTreeFile_BPTree_CursorNext_BGSCombinedCellGeometryDB

// @f4 0x140369c60  bssystem/BSTBTreeFile.h:1296
namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_BGSCombinedCellGeometryDB {
namespace BGSCombinedCellGeometryDB
{
    class CDXInfoKey
    {
    public:
        uint64_t first;
        uint64_t second;
    };
    namespace CDX
    {
        class Pager;
    }
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[170];
            void* ChildA[171];
            uint32_t uiReserved;
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x140369c60
template <>
bool BSBTreeFile::BPTree<
    BGSCombinedCellGeometryDB::CDX::Pager,
    BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>,
    3>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiParentPos != 0)
        ? (kLeft.pPage = pParent->ChildA[uiParentPos - 1], true)
        : false;
    uiSiblings += (uiParentPos + 1 <= pParent->uiKeyCount)
        ? (kRight.pPage = pParent->ChildA[uiParentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pParent,
            uiParentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace ns_BSBTreeFile_BPTree_CursorTrySiblingOverflow_BGSCombinedCellGeometryDB

// @f4 0x140369d10  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_NiPointer_NiNode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_NiPointer_NiNode(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_NiPointer_NiNode

// @f4 0x140369d50  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFadeNode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFadeNode(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFadeNode

// @f4 0x140369da0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_TESBoundObject {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_TESBoundObject(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apNode + 0x68)) = 0;
        *((void**)((uintptr_t)apNode + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_TESBoundObject

// @f4 0x140369e50  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BGSCombinedCellGeometryDB {
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_ModelDB;

extern "C" void BSResource_EntryQueue_Push_ModelDB(void* bucket, void* entry);  // EntryQueue::Push  // src: PDB 1.10.155
extern "C" void BSFixedString_dtor(void* string);               // BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);                // ReleaseEntryAction  // src: PDB 1.10.155

// A handle kept in the queued resource collection.  // src: PDB 1.10.155
struct ResourceHandle
{
    void* pExternal;  // +0x00
    void* name;       // +0x08  (BSFixedString)
    void* unk;        // +0x10
};

// Storage of a BSTArray with a small inline buffer.  // src: PDB 1.10.155
struct SmallArrayStorage
{
    uint32_t uiCapacity : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        void* pExternal;
        char internalBuffer[48];
    } Buffer;
};

// One bucket of the release queue.  // src: PDB 1.10.155
struct ReleaseBucket
{
    void* first;
    char pad[16];
};

// Singleton database that owns the release queue.  // src: PDB 1.10.155
struct EntryDb
{
    char pad[0x90700];
    ReleaseBucket releaseQueue[4];  // +0x90700
    volatile uint32_t uiStep;       // +0x90760
};

// BSTArray<BSQueuedResourceCollection<...>::HandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems
// src: PDB 1.10.155
void BSTArray_DestructItems_BSQueuedResourceCollection(SmallArrayStorage* pArray, unsigned int aiStartIndex, unsigned int aiCount)
{
    void* pStorage = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    ResourceHandle* pItems = (ResourceHandle*)pStorage;

    ResourceHandle* pItem = pItems + aiStartIndex;
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            BSFixedString_dtor(&pItem->name);
            void* pExternal = pItem->pExternal;
            if (pExternal != nullptr)
            {
                EntryDb* pDb = (EntryDb*)BSTSingletonSDMBase_pinstanceS_ModelDB;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pExternal))
                {
                    unsigned int uiIndex = pDb->uiStep + 3;
                    uiIndex &= 3;
                    BSResource_EntryQueue_Push_ModelDB(&pDb->releaseQueue[uiIndex], pExternal);
                }
            }
            ++pItem;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_BGSCombinedCellGeometryDB

// @f4 0x140369ef0  bsmain/BSQueuedResourceCollection.h:237
namespace ns_BSQueuedResourceCollection_DoClearHandles_BGSCombinedCellGeometryDB {
void BSTArray_Clear_BGSCombinedCellGeometryDB(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BGSCombinedCellGeometryDB(void* apArg1)
{
    BSTArray_Clear_BGSCombinedCellGeometryDB((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace ns_BSQueuedResourceCollection_DoClearHandles_BGSCombinedCellGeometryDB

// @f4 0x14036a000  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BGSCombinedCellGeometryDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_b6433731(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BGSCombinedCellGeometryDB(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_b6433731(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BGSCombinedCellGeometryDB

// @f4 0x14036a020  bsmain/BSQueuedResourceCollection.h:234
namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BGSCombinedCellGeometryDB {
struct UnkTarget
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot
{
    UnkTarget* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray
{
    unsigned int capacity;  // 0x00
    UnkSlot* heapSlots;     // 0x08

    UnkSlot* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount_BGSCombinedCellGeometryDB(UnkSlotList* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BGSCombinedCellGeometryDB

// @f4 0x14036a0c0  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_DoLoadIfSameOrBetter_BGSCombinedCellGeometryDB {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BGSCombinedCellGeometryDB(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter_BGSCombinedCellGeometryDB(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_BGSCombinedCellGeometryDB(self + 0x100, aPriority, 1); }
}   // namespace ns_BSResource_EntryDB_DoLoadIfSameOrBetter_BGSCombinedCellGeometryDB

// @f4 0x14036a0d0  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_DoLoadIfSameOrBetter_ModelDB {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_ModelDB(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter_ModelDB(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_ModelDB(self + 0x100, aPriority, 1); }
}   // namespace ns_BSResource_EntryDB_DoLoadIfSameOrBetter_ModelDB

// @f4 0x14036a0e0  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_Data(void*);

void BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_Data(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x14036a0f0  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_DoMergeLoadsFromTo_BGSCombinedCellGeometryDB {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_ModelDB(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo_BGSCombinedCellGeometryDB(Object* apArg1)
{
    BSResource_Streamer_Reschedule_ModelDB(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_DoMergeLoadsFromTo_BGSCombinedCellGeometryDB

// @f4 0x14036a100  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1036
namespace ns_BGSCombinedCellGeometryDB_LoadTask_DoOnCanceled {
namespace BGSCombinedCellGeometryDB{class Data;struct DBTraits;}
namespace BSResource{
struct EntryBase{};
class EntryDBBaseUtil{public:enum TryFailAction{QueueFailure=1};static TryFailAction TryFailEntryAction(EntryBase*);};
template<class T>class EntryDB;
template<class T,class DB>struct EntryDBTraits{struct CArgs;};
template<class T,class A>class Entry:public EntryBase{};
template<class T,class DB>class RHandleType{public:T* pEntry;RHandleType& operator=(T*);};
template<class T>class EntryQueue{public:unsigned char queueState[24];void Push(T*);};
template<class T,unsigned int N>struct EntryBucketQueue{EntryQueue<T> Buckets[N];volatile unsigned int uiStep;void Push(T* entry){unsigned int index=uiStep+N-1;index&=N-1;Buckets[index].Push(entry);}};
}
typedef BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> CombinedDB;
typedef BSResource::Entry<BGSCombinedCellGeometryDB::Data*,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,CombinedDB>::CArgs> CombinedEntry;
struct CombinedDBABI{unsigned char priorDatabaseState[0x980];BSResource::EntryBucketQueue<CombinedEntry,128> FailureQueue;};
extern CombinedDBABI* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
template<class T>class BSTAtomicValue{public:T Value;};
namespace BGSCombinedCellGeometryDB{
class LoadTask{protected:virtual void DoOnCanceled();
 BSResource::RHandleType<CombinedEntry,CombinedDB>& DataHandle(){return *reinterpret_cast<BSResource::RHandleType<CombinedEntry,CombinedDB>*>(reinterpret_cast<char*>(this)+280);}
 const BSTAtomicValue<unsigned int>& QueuedTasks()const{return *reinterpret_cast<const BSTAtomicValue<unsigned int>*>(reinterpret_cast<const char*>(this)+300);}
};
// src: PC_PDB_2019 0x14036a100
void LoadTask::DoOnCanceled(){CombinedEntry* entry=DataHandle().pEntry;CombinedDBABI* database=BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
 if(entry){if(BSResource::EntryDBBaseUtil::TryFailEntryAction(entry)==BSResource::EntryDBBaseUtil::QueueFailure)database->FailureQueue.Push(entry);DataHandle()=0;}
 unsigned int spins=0;while(QueuedTasks().Value!=0){if(spins<10000){++spins;Sleep(0);}else Sleep(1);}
}
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_DoOnCanceled

// @f4 0x14036a1b0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1022
namespace ns_BGSCombinedCellGeometryDB_LoadTask_DoOnCollectionFinished {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xc0];
	unsigned int uc0;
	char padc4[0x54];
	Member118_Object k118;
};

extern unsigned __int64 pIOManager_2;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
void IOManager_AddPostProcessTask(unsigned __int64, Object*);
void BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_Cancel(unsigned __int64, void*);

void BGSCombinedCellGeometryDB_LoadTask_DoOnCollectionFinished(Object* apThis)
{
	if (apThis->uc0)
	{
	unsigned __int64 v0 = pIOManager_2;
	IOManager_AddPostProcessTask(v0, apThis);
	return;
	}
	BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_Cancel(BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB, &apThis->k118);
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_DoOnCollectionFinished

// @f4 0x14036a1e0  bsmain/BSQueuedResourceCollection.h:213
namespace ns_BSQueuedResourceCollection_DoOnRequeue_BGSCombinedCellGeometryDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_f095721b(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue_BGSCombinedCellGeometryDB(void* apThis, void* aeOldPriority, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_f095721b(apThis, &iValue);
}
}   // namespace ns_BSQueuedResourceCollection_DoOnRequeue_BGSCombinedCellGeometryDB

// @f4 0x14036a200  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BGSCombinedCellGeometryDB {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush_BGSCombinedCellGeometryDB(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_ModelDB, field, object->unknown00f);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BGSCombinedCellGeometryDB

// @f4 0x14036a220  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:970
namespace ns_BGSCombinedCellGeometryDB_LoadTask_DoRequestHandles {
// A plugin file; its name follows the header data.
struct TESFile
{
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    char fileName[0x104];
};

struct TESDataHandler
{
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unk0C0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t unk0DC;
    uint32_t unk0E0;
    uint32_t unk0E4;
    uint32_t unk0E8;
    uint32_t unk0EC;
    uint32_t unk0F0;
    uint32_t unk0F4;
    uint32_t unk0F8;
    uint32_t unk0FC;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10C;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13C;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14C;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15C;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16C;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17C;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18C;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19C;
    uint32_t unk1A0;
    uint32_t unk1A4;
    uint32_t unk1A8;
    uint32_t unk1AC;
    uint32_t unk1B0;
    uint32_t unk1B4;
    uint32_t unk1B8;
    uint32_t unk1BC;
    uint32_t unk1C0;
    uint32_t unk1C4;
    uint32_t unk1C8;
    uint32_t unk1CC;
    uint32_t unk1D0;
    uint32_t unk1D4;
    uint32_t unk1D8;
    uint32_t unk1DC;
    uint32_t unk1E0;
    uint32_t unk1E4;
    uint32_t unk1E8;
    uint32_t unk1EC;
    uint32_t unk1F0;
    uint32_t unk1F4;
    uint32_t unk1F8;
    uint32_t unk1FC;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20C;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21C;
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22C;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23C;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24C;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25C;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26C;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27C;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28C;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29C;
    uint32_t unk2A0;
    uint32_t unk2A4;
    uint32_t unk2A8;
    uint32_t unk2AC;
    uint32_t unk2B0;
    uint32_t unk2B4;
    uint32_t unk2B8;
    uint32_t unk2BC;
    uint32_t unk2C0;
    uint32_t unk2C4;
    uint32_t unk2C8;
    uint32_t unk2CC;
    uint32_t unk2D0;
    uint32_t unk2D4;
    uint32_t unk2D8;
    uint32_t unk2DC;
    uint32_t unk2E0;
    uint32_t unk2E4;
    uint32_t unk2E8;
    uint32_t unk2EC;
    uint32_t unk2F0;
    uint32_t unk2F4;
    uint32_t unk2F8;
    uint32_t unk2FC;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30C;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31C;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32C;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33C;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34C;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35C;
    uint32_t unk360;
    uint32_t unk364;
    uint32_t unk368;
    uint32_t unk36C;
    uint32_t unk370;
    uint32_t unk374;
    uint32_t unk378;
    uint32_t unk37C;
    uint32_t unk380;
    uint32_t unk384;
    uint32_t unk388;
    uint32_t unk38C;
    uint32_t unk390;
    uint32_t unk394;
    uint32_t unk398;
    uint32_t unk39C;
    uint32_t unk3A0;
    uint32_t unk3A4;
    uint32_t unk3A8;
    uint32_t unk3AC;
    uint32_t unk3B0;
    uint32_t unk3B4;
    uint32_t unk3B8;
    uint32_t unk3BC;
    uint32_t unk3C0;
    uint32_t unk3C4;
    uint32_t unk3C8;
    uint32_t unk3CC;
    uint32_t unk3D0;
    uint32_t unk3D4;
    uint32_t unk3D8;
    uint32_t unk3DC;
    uint32_t unk3E0;
    uint32_t unk3E4;
    uint32_t unk3E8;
    uint32_t unk3EC;
    uint32_t unk3F0;
    uint32_t unk3F4;
    uint32_t unk3F8;
    uint32_t unk3FC;
    uint32_t unk400;
    uint32_t unk404;
    uint32_t unk408;
    uint32_t unk40C;
    uint32_t unk410;
    uint32_t unk414;
    uint32_t unk418;
    uint32_t unk41C;
    uint32_t unk420;
    uint32_t unk424;
    uint32_t unk428;
    uint32_t unk42C;
    uint32_t unk430;
    uint32_t unk434;
    uint32_t unk438;
    uint32_t unk43C;
    uint32_t unk440;
    uint32_t unk444;
    uint32_t unk448;
    uint32_t unk44C;
    uint32_t unk450;
    uint32_t unk454;
    uint32_t unk458;
    uint32_t unk45C;
    uint32_t unk460;
    uint32_t unk464;
    uint32_t unk468;
    uint32_t unk46C;
    uint32_t unk470;
    uint32_t unk474;
    uint32_t unk478;
    uint32_t unk47C;
    uint32_t unk480;
    uint32_t unk484;
    uint32_t unk488;
    uint32_t unk48C;
    uint32_t unk490;
    uint32_t unk494;
    uint32_t unk498;
    uint32_t unk49C;
    uint32_t unk4A0;
    uint32_t unk4A4;
    uint32_t unk4A8;
    uint32_t unk4AC;
    uint32_t unk4B0;
    uint32_t unk4B4;
    uint32_t unk4B8;
    uint32_t unk4BC;
    uint32_t unk4C0;
    uint32_t unk4C4;
    uint32_t unk4C8;
    uint32_t unk4CC;
    uint32_t unk4D0;
    uint32_t unk4D4;
    uint32_t unk4D8;
    uint32_t unk4DC;
    uint32_t unk4E0;
    uint32_t unk4E4;
    uint32_t unk4E8;
    uint32_t unk4EC;
    uint32_t unk4F0;
    uint32_t unk4F4;
    uint32_t unk4F8;
    uint32_t unk4FC;
    uint32_t unk500;
    uint32_t unk504;
    uint32_t unk508;
    uint32_t unk50C;
    uint32_t unk510;
    uint32_t unk514;
    uint32_t unk518;
    uint32_t unk51C;
    uint32_t unk520;
    uint32_t unk524;
    uint32_t unk528;
    uint32_t unk52C;
    uint32_t unk530;
    uint32_t unk534;
    uint32_t unk538;
    uint32_t unk53C;
    uint32_t unk540;
    uint32_t unk544;
    uint32_t unk548;
    uint32_t unk54C;
    uint32_t unk550;
    uint32_t unk554;
    uint32_t unk558;
    uint32_t unk55C;
    uint32_t unk560;
    uint32_t unk564;
    uint32_t unk568;
    uint32_t unk56C;
    uint32_t unk570;
    uint32_t unk574;
    uint32_t unk578;
    uint32_t unk57C;
    uint32_t unk580;
    uint32_t unk584;
    uint32_t unk588;
    uint32_t unk58C;
    uint32_t unk590;
    uint32_t unk594;
    uint32_t unk598;
    uint32_t unk59C;
    uint32_t unk5A0;
    uint32_t unk5A4;
    uint32_t unk5A8;
    uint32_t unk5AC;
    uint32_t unk5B0;
    uint32_t unk5B4;
    uint32_t unk5B8;
    uint32_t unk5BC;
    uint32_t unk5C0;
    uint32_t unk5C4;
    uint32_t unk5C8;
    uint32_t unk5CC;
    uint32_t unk5D0;
    uint32_t unk5D4;
    uint32_t unk5D8;
    uint32_t unk5DC;
    uint32_t unk5E0;
    uint32_t unk5E4;
    uint32_t unk5E8;
    uint32_t unk5EC;
    uint32_t unk5F0;
    uint32_t unk5F4;
    uint32_t unk5F8;
    uint32_t unk5FC;
    uint32_t unk600;
    uint32_t unk604;
    uint32_t unk608;
    uint32_t unk60C;
    uint32_t unk610;
    uint32_t unk614;
    uint32_t unk618;
    uint32_t unk61C;
    uint32_t unk620;
    uint32_t unk624;
    uint32_t unk628;
    uint32_t unk62C;
    uint32_t unk630;
    uint32_t unk634;
    uint32_t unk638;
    uint32_t unk63C;
    uint32_t unk640;
    uint32_t unk644;
    uint32_t unk648;
    uint32_t unk64C;
    uint32_t unk650;
    uint32_t unk654;
    uint32_t unk658;
    uint32_t unk65C;
    uint32_t unk660;
    uint32_t unk664;
    uint32_t unk668;
    uint32_t unk66C;
    uint32_t unk670;
    uint32_t unk674;
    uint32_t unk678;
    uint32_t unk67C;
    uint32_t unk680;
    uint32_t unk684;
    uint32_t unk688;
    uint32_t unk68C;
    uint32_t unk690;
    uint32_t unk694;
    uint32_t unk698;
    uint32_t unk69C;
    uint32_t unk6A0;
    uint32_t unk6A4;
    uint32_t unk6A8;
    uint32_t unk6AC;
    uint32_t unk6B0;
    uint32_t unk6B4;
    uint32_t unk6B8;
    uint32_t unk6BC;
    uint32_t unk6C0;
    uint32_t unk6C4;
    uint32_t unk6C8;
    uint32_t unk6CC;
    uint32_t unk6D0;
    uint32_t unk6D4;
    uint32_t unk6D8;
    uint32_t unk6DC;
    uint32_t unk6E0;
    uint32_t unk6E4;
    uint32_t unk6E8;
    uint32_t unk6EC;
    uint32_t unk6F0;
    uint32_t unk6F4;
    uint32_t unk6F8;
    uint32_t unk6FC;
    uint32_t unk700;
    uint32_t unk704;
    uint32_t unk708;
    uint32_t unk70C;
    uint32_t unk710;
    uint32_t unk714;
    uint32_t unk718;
    uint32_t unk71C;
    uint32_t unk720;
    uint32_t unk724;
    uint32_t unk728;
    uint32_t unk72C;
    uint32_t unk730;
    uint32_t unk734;
    uint32_t unk738;
    uint32_t unk73C;
    uint32_t unk740;
    uint32_t unk744;
    uint32_t unk748;
    uint32_t unk74C;
    uint32_t unk750;
    uint32_t unk754;
    uint32_t unk758;
    uint32_t unk75C;
    uint32_t unk760;
    uint32_t unk764;
    uint32_t unk768;
    uint32_t unk76C;
    uint32_t unk770;
    uint32_t unk774;
    uint32_t unk778;
    uint32_t unk77C;
    uint32_t unk780;
    uint32_t unk784;
    uint32_t unk788;
    uint32_t unk78C;
    uint32_t unk790;
    uint32_t unk794;
    uint32_t unk798;
    uint32_t unk79C;
    uint32_t unk7A0;
    uint32_t unk7A4;
    uint32_t unk7A8;
    uint32_t unk7AC;
    uint32_t unk7B0;
    uint32_t unk7B4;
    uint32_t unk7B8;
    uint32_t unk7BC;
    uint32_t unk7C0;
    uint32_t unk7C4;
    uint32_t unk7C8;
    uint32_t unk7CC;
    uint32_t unk7D0;
    uint32_t unk7D4;
    uint32_t unk7D8;
    uint32_t unk7DC;
    uint32_t unk7E0;
    uint32_t unk7E4;
    uint32_t unk7E8;
    uint32_t unk7EC;
    uint32_t unk7F0;
    uint32_t unk7F4;
    uint32_t unk7F8;
    uint32_t unk7FC;
    uint32_t unk800;
    uint32_t unk804;
    uint32_t unk808;
    uint32_t unk80C;
    uint32_t unk810;
    uint32_t unk814;
    uint32_t unk818;
    uint32_t unk81C;
    uint32_t unk820;
    uint32_t unk824;
    uint32_t unk828;
    uint32_t unk82C;
    uint32_t unk830;
    uint32_t unk834;
    uint32_t unk838;
    uint32_t unk83C;
    uint32_t unk840;
    uint32_t unk844;
    uint32_t unk848;
    uint32_t unk84C;
    uint32_t unk850;
    uint32_t unk854;
    uint32_t unk858;
    uint32_t unk85C;
    uint32_t unk860;
    uint32_t unk864;
    uint32_t unk868;
    uint32_t unk86C;
    uint32_t unk870;
    uint32_t unk874;
    uint32_t unk878;
    uint32_t unk87C;
    uint32_t unk880;
    uint32_t unk884;
    uint32_t unk888;
    uint32_t unk88C;
    uint32_t unk890;
    uint32_t unk894;
    uint32_t unk898;
    uint32_t unk89C;
    uint32_t unk8A0;
    uint32_t unk8A4;
    uint32_t unk8A8;
    uint32_t unk8AC;
    uint32_t unk8B0;
    uint32_t unk8B4;
    uint32_t unk8B8;
    uint32_t unk8BC;
    uint32_t unk8C0;
    uint32_t unk8C4;
    uint32_t unk8C8;
    uint32_t unk8CC;
    uint32_t unk8D0;
    uint32_t unk8D4;
    uint32_t unk8D8;
    uint32_t unk8DC;
    uint32_t unk8E0;
    uint32_t unk8E4;
    uint32_t unk8E8;
    uint32_t unk8EC;
    uint32_t unk8F0;
    uint32_t unk8F4;
    uint32_t unk8F8;
    uint32_t unk8FC;
    uint32_t unk900;
    uint32_t unk904;
    uint32_t unk908;
    uint32_t unk90C;
    uint32_t unk910;
    uint32_t unk914;
    uint32_t unk918;
    uint32_t unk91C;
    uint32_t unk920;
    uint32_t unk924;
    uint32_t unk928;
    uint32_t unk92C;
    uint32_t unk930;
    uint32_t unk934;
    uint32_t unk938;
    uint32_t unk93C;
    uint32_t unk940;
    uint32_t unk944;
    uint32_t unk948;
    uint32_t unk94C;
    uint32_t unk950;
    uint32_t unk954;
    uint32_t unk958;
    uint32_t unk95C;
    uint32_t unk960;
    uint32_t unk964;
    uint32_t unk968;
    uint32_t unk96C;
    uint32_t unk970;
    uint32_t unk974;
    uint32_t unk978;
    uint32_t unk97C;
    uint32_t unk980;
    uint32_t unk984;
    uint32_t unk988;
    uint32_t unk98C;
    uint32_t unk990;
    uint32_t unk994;
    uint32_t unk998;
    uint32_t unk99C;
    uint32_t unk9A0;
    uint32_t unk9A4;
    uint32_t unk9A8;
    uint32_t unk9AC;
    uint32_t unk9B0;
    uint32_t unk9B4;
    uint32_t unk9B8;
    uint32_t unk9BC;
    uint32_t unk9C0;
    uint32_t unk9C4;
    uint32_t unk9C8;
    uint32_t unk9CC;
    uint32_t unk9D0;
    uint32_t unk9D4;
    uint32_t unk9D8;
    uint32_t unk9DC;
    uint32_t unk9E0;
    uint32_t unk9E4;
    uint32_t unk9E8;
    uint32_t unk9EC;
    uint32_t unk9F0;
    uint32_t unk9F4;
    uint32_t unk9F8;
    uint32_t unk9FC;
    uint32_t unkA00;
    uint32_t unkA04;
    uint32_t unkA08;
    uint32_t unkA0C;
    uint32_t unkA10;
    uint32_t unkA14;
    uint32_t unkA18;
    uint32_t unkA1C;
    uint32_t unkA20;
    uint32_t unkA24;
    uint32_t unkA28;
    uint32_t unkA2C;
    uint32_t unkA30;
    uint32_t unkA34;
    uint32_t unkA38;
    uint32_t unkA3C;
    uint32_t unkA40;
    uint32_t unkA44;
    uint32_t unkA48;
    uint32_t unkA4C;
    uint32_t unkA50;
    uint32_t unkA54;
    uint32_t unkA58;
    uint32_t unkA5C;
    uint32_t unkA60;
    uint32_t unkA64;
    uint32_t unkA68;
    uint32_t unkA6C;
    uint32_t unkA70;
    uint32_t unkA74;
    uint32_t unkA78;
    uint32_t unkA7C;
    uint32_t unkA80;
    uint32_t unkA84;
    uint32_t unkA88;
    uint32_t unkA8C;
    uint32_t unkA90;
    uint32_t unkA94;
    uint32_t unkA98;
    uint32_t unkA9C;
    uint32_t unkAA0;
    uint32_t unkAA4;
    uint32_t unkAA8;
    uint32_t unkAAC;
    uint32_t unkAB0;
    uint32_t unkAB4;
    uint32_t unkAB8;
    uint32_t unkABC;
    uint32_t unkAC0;
    uint32_t unkAC4;
    uint32_t unkAC8;
    uint32_t unkACC;
    uint32_t unkAD0;
    uint32_t unkAD4;
    uint32_t unkAD8;
    uint32_t unkADC;
    uint32_t unkAE0;
    uint32_t unkAE4;
    uint32_t unkAE8;
    uint32_t unkAEC;
    uint32_t unkAF0;
    uint32_t unkAF4;
    uint32_t unkAF8;
    uint32_t unkAFC;
    uint32_t unkB00;
    uint32_t unkB04;
    uint32_t unkB08;
    uint32_t unkB0C;
    uint32_t unkB10;
    uint32_t unkB14;
    uint32_t unkB18;
    uint32_t unkB1C;
    uint32_t unkB20;
    uint32_t unkB24;
    uint32_t unkB28;
    uint32_t unkB2C;
    uint32_t unkB30;
    uint32_t unkB34;
    uint32_t unkB38;
    uint32_t unkB3C;
    uint32_t unkB40;
    uint32_t unkB44;
    uint32_t unkB48;
    uint32_t unkB4C;
    uint32_t unkB50;
    uint32_t unkB54;
    uint32_t unkB58;
    uint32_t unkB5C;
    uint32_t unkB60;
    uint32_t unkB64;
    uint32_t unkB68;
    uint32_t unkB6C;
    uint32_t unkB70;
    uint32_t unkB74;
    uint32_t unkB78;
    uint32_t unkB7C;
    uint32_t unkB80;
    uint32_t unkB84;
    uint32_t unkB88;
    uint32_t unkB8C;
    uint32_t unkB90;
    uint32_t unkB94;
    uint32_t unkB98;
    uint32_t unkB9C;
    uint32_t unkBA0;
    uint32_t unkBA4;
    uint32_t unkBA8;
    uint32_t unkBAC;
    uint32_t unkBB0;
    uint32_t unkBB4;
    uint32_t unkBB8;
    uint32_t unkBBC;
    uint32_t unkBC0;
    uint32_t unkBC4;
    uint32_t unkBC8;
    uint32_t unkBCC;
    uint32_t unkBD0;
    uint32_t unkBD4;
    uint32_t unkBD8;
    uint32_t unkBDC;
    uint32_t unkBE0;
    uint32_t unkBE4;
    uint32_t unkBE8;
    uint32_t unkBEC;
    uint32_t unkBF0;
    uint32_t unkBF4;
    uint32_t unkBF8;
    uint32_t unkBFC;
    uint32_t unkC00;
    uint32_t unkC04;
    uint32_t unkC08;
    uint32_t unkC0C;
    uint32_t unkC10;
    uint32_t unkC14;
    uint32_t unkC18;
    uint32_t unkC1C;
    uint32_t unkC20;
    uint32_t unkC24;
    uint32_t unkC28;
    uint32_t unkC2C;
    uint32_t unkC30;
    uint32_t unkC34;
    uint32_t unkC38;
    uint32_t unkC3C;
    uint32_t unkC40;
    uint32_t unkC44;
    uint32_t unkC48;
    uint32_t unkC4C;
    uint32_t unkC50;
    uint32_t unkC54;
    uint32_t unkC58;
    uint32_t unkC5C;
    uint32_t unkC60;
    uint32_t unkC64;
    uint32_t unkC68;
    uint32_t unkC6C;
    uint32_t unkC70;
    uint32_t unkC74;
    uint32_t unkC78;
    uint32_t unkC7C;
    uint32_t unkC80;
    uint32_t unkC84;
    uint32_t unkC88;
    uint32_t unkC8C;
    uint32_t unkC90;
    uint32_t unkC94;
    uint32_t unkC98;
    uint32_t unkC9C;
    uint32_t unkCA0;
    uint32_t unkCA4;
    uint32_t unkCA8;
    uint32_t unkCAC;
    uint32_t unkCB0;
    uint32_t unkCB4;
    uint32_t unkCB8;
    uint32_t unkCBC;
    uint32_t unkCC0;
    uint32_t unkCC4;
    uint32_t unkCC8;
    uint32_t unkCCC;
    uint32_t unkCD0;
    uint32_t unkCD4;
    uint32_t unkCD8;
    uint32_t unkCDC;
    uint32_t unkCE0;
    uint32_t unkCE4;
    uint32_t unkCE8;
    uint32_t unkCEC;
    uint32_t unkCF0;
    uint32_t unkCF4;
    uint32_t unkCF8;
    uint32_t unkCFC;
    uint32_t unkD00;
    uint32_t unkD04;
    uint32_t unkD08;
    uint32_t unkD0C;
    uint32_t unkD10;
    uint32_t unkD14;
    uint32_t unkD18;
    uint32_t unkD1C;
    uint32_t unkD20;
    uint32_t unkD24;
    uint32_t unkD28;
    uint32_t unkD2C;
    uint32_t unkD30;
    uint32_t unkD34;
    uint32_t unkD38;
    uint32_t unkD3C;
    uint32_t unkD40;
    uint32_t unkD44;
    uint32_t unkD48;
    uint32_t unkD4C;
    uint32_t unkD50;
    uint32_t unkD54;
    uint32_t unkD58;
    uint32_t unkD5C;
    uint32_t unkD60;
    uint32_t unkD64;
    uint32_t unkD68;
    uint32_t unkD6C;
    uint32_t unkD70;
    uint32_t unkD74;
    uint32_t unkD78;
    uint32_t unkD7C;
    uint32_t unkD80;
    uint32_t unkD84;
    uint32_t unkD88;
    uint32_t unkD8C;
    uint32_t unkD90;
    uint32_t unkD94;
    uint32_t unkD98;
    uint32_t unkD9C;
    uint32_t unkDA0;
    uint32_t unkDA4;
    uint32_t unkDA8;
    uint32_t unkDAC;
    uint32_t unkDB0;
    uint32_t unkDB4;
    uint32_t unkDB8;
    uint32_t unkDBC;
    uint32_t unkDC0;
    uint32_t unkDC4;
    uint32_t unkDC8;
    uint32_t unkDCC;
    uint32_t unkDD0;
    uint32_t unkDD4;
    uint32_t unkDD8;
    uint32_t unkDDC;
    uint32_t unkDE0;
    uint32_t unkDE4;
    uint32_t unkDE8;
    uint32_t unkDEC;
    uint32_t unkDF0;
    uint32_t unkDF4;
    uint32_t unkDF8;
    uint32_t unkDFC;
    uint32_t unkE00;
    uint32_t unkE04;
    uint32_t unkE08;
    uint32_t unkE0C;
    uint32_t unkE10;
    uint32_t unkE14;
    uint32_t unkE18;
    uint32_t unkE1C;
    uint32_t unkE20;
    uint32_t unkE24;
    uint32_t unkE28;
    uint32_t unkE2C;
    uint32_t unkE30;
    uint32_t unkE34;
    uint32_t unkE38;
    uint32_t unkE3C;
    uint32_t unkE40;
    uint32_t unkE44;
    uint32_t unkE48;
    uint32_t unkE4C;
    uint32_t unkE50;
    uint32_t unkE54;
    uint32_t unkE58;
    uint32_t unkE5C;
    uint32_t unkE60;
    uint32_t unkE64;
    uint32_t unkE68;
    uint32_t unkE6C;
    uint32_t unkE70;
    uint32_t unkE74;
    uint32_t unkE78;
    uint32_t unkE7C;
    uint32_t unkE80;
    uint32_t unkE84;
    uint32_t unkE88;
    uint32_t unkE8C;
    uint32_t unkE90;
    uint32_t unkE94;
    uint32_t unkE98;
    uint32_t unkE9C;
    uint32_t unkEA0;
    uint32_t unkEA4;
    uint32_t unkEA8;
    uint32_t unkEAC;
    uint32_t unkEB0;
    uint32_t unkEB4;
    uint32_t unkEB8;
    uint32_t unkEBC;
    uint32_t unkEC0;
    uint32_t unkEC4;
    uint32_t unkEC8;
    uint32_t unkECC;
    uint32_t unkED0;
    uint32_t unkED4;
    uint32_t unkED8;
    uint32_t unkEDC;
    uint32_t unkEE0;
    uint32_t unkEE4;
    uint32_t unkEE8;
    uint32_t unkEEC;
    uint32_t unkEF0;
    uint32_t unkEF4;
    uint32_t unkEF8;
    uint32_t unkEFC;
    uint32_t unkF00;
    uint32_t unkF04;
    uint32_t unkF08;
    uint32_t unkF0C;
    uint32_t unkF10;
    uint32_t unkF14;
    uint32_t unkF18;
    uint32_t unkF1C;
    uint32_t unkF20;
    uint32_t unkF24;
    uint32_t unkF28;
    uint32_t unkF2C;
    uint32_t unkF30;
    uint32_t unkF34;
    uint32_t unkF38;
    uint32_t unkF3C;
    uint32_t unkF40;
    uint32_t unkF44;
    uint32_t unkF48;
    uint32_t unkF4C;
    uint32_t unkF50;
    uint32_t unkF54;
    uint32_t unkF58;
    uint32_t unkF5C;
    uint32_t unkF60;
    uint32_t unkF64;
    uint32_t unkF68;
    uint32_t unkF6C;
    uint32_t unkF70;
    uint32_t unkF74;
    uint32_t unkF78;
    uint32_t unkF7C;
    uint32_t unkF80;
    uint32_t unkF84;
    uint32_t unkF88;
    uint32_t unkF8C;
    uint32_t unkF90;
    uint32_t unkF94;
    uint32_t unkF98;
    uint32_t unkF9C;
    uint32_t unkFA0;
    uint32_t unkFA4;
    uint32_t unkFA8;
    uint32_t unkFAC;
    uint32_t unkFB0;
    uint32_t unkFB4;
    uint32_t unkFB8;
    uint32_t unkFBC;
    TESFile** files;
    uint64_t fileCapacity;
    uint32_t fileCount;
    uint32_t unkFD4;
    TESFile** smallFiles;
    uint64_t smallFileCapacity;
    uint32_t smallFileCount;

    // The plugin a form identifier belongs to, or null.
    TESFile* GetFile(uint32_t formID)
    {
        uint32_t fileIndex = formID >> 24;
        if (fileIndex == 0xfe)
        {
            uint32_t smallIndex = (formID >> 12) & 0xfff;
            if (smallIndex < smallFileCount)
                return smallFiles[smallIndex];
        }
        else if (fileIndex < fileCount)
        {
            return files[fileIndex];
        }
        return 0;
    }
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const char str_empty_3[]; // path separator

int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);

// Identifiers of the combined meshes of a cell.
struct CombinedIdList
{
    uint32_t* entries;
    uint64_t capacity;
    uint32_t count;

    // Walks the identifiers in order.
    struct Iterator
    {
        uint32_t* position;

        explicit Iterator(uint32_t* start) : position(start) {}
        Iterator(const Iterator& other) : position(other.position) {}
        uint32_t& operator*() const { return *position; }
        Iterator& operator++()
        {
            ++position;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return position != other.position; }
    };

    Iterator begin()
    {
        uint32_t* start = 0;
        if (count)
            start = entries;
        return Iterator(start);
    }
    Iterator end() { return Iterator(count ? entries + count : 0); }

    // Calls the function on every identifier from the given position to the end.
    template <class Function> void ForEachFrom(Iterator first, Function function)
    {
        for (Iterator last = end(); first != last; ++first)
            function(*first);
    }
};

struct PrecombinedCell;

// Options passed with every mesh request; holds a counted reference to the cell.
struct MeshRequest
{
    uint32_t unk00;
    uint32_t priority;
    uint8_t queued : 1;
    uint8_t blocking : 1;
    uint8_t keepLoaded : 1;
    uint8_t precombined : 1;
    uint8_t physicsOnly : 1;
    uint8_t notify : 1;
    PrecombinedCell* cell;
};

struct PrecombinedCell
{
    // Destroys the cell, freeing its memory when asked.
    virtual void Destroy(uint32_t flags);

    uint32_t unk008;

    uint32_t unk00C;

    uint32_t unk010;

    uint32_t unk014;

    uint32_t unk018;

    uint32_t unk01C;

    uint32_t unk020;

    uint32_t unk024;

    uint32_t unk028;

    uint32_t unk02C;
    volatile long referenceCount;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unkC0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t unk0DC;
    uint32_t unk0E0;
    uint32_t unk0E4;
    uint32_t unk0E8;
    uint32_t unk0EC;
    uint32_t unk0F0;
    uint32_t unk0F4;
    uint32_t unk0F8;
    uint32_t unk0FC;
    CombinedIdList combinedIds;
    uint32_t unk118;
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t formID;
    int32_t pendingMeshes;

    void BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_AddRequest(const char* path, MeshRequest* request);
    void BGSCombinedCellGeometryDB_LoadTask_DoRequestHandles();
};

// Requests every precombined mesh of the cell and its physics mesh.
void PrecombinedCell::BGSCombinedCellGeometryDB_LoadTask_DoRequestHandles()
{
    uint32_t objectID = formID;
    char ppath[0x104];
    BSsprintf_char_uint64(ppath, sizeof(ppath), "PreCombined");
    if (formID & 0xff000000)
    {
        TESDataHandler* dataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
        objectID &= 0xffffff;
        TESFile* file = dataHandler->GetFile(formID);
        if (file)
        {
            strcat_s(ppath, sizeof(ppath), str_empty_3);
            strcat_s(ppath, sizeof(ppath), file->fileName);
        }
    }

    MeshRequest args;
    args.unk00 = 0;
    args.queued = 1;
    args.blocking = 0;
    args.keepLoaded = 1;
    args.precombined = 1;
    args.physicsOnly = 0;
    args.notify = 1;
    _InterlockedIncrement(&referenceCount);
    args.cell = this;
    args.priority = 2;

    char pname[0x104];
    combinedIds.ForEachFrom(combinedIds.begin(), [&, objectID](uint32_t id)
    {
        BSsprintf_char_uint64(pname, sizeof(pname), "%s\\%08X_%08X_OC.NIF", ppath, objectID, id);
        BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_AddRequest(pname, &args);
    });
    BSsprintf_char_uint64(pname, sizeof(pname), "%s\\%08X_Physics.NIF", ppath, objectID);
    BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_AddRequest(pname, &args);

    pendingMeshes = unkC0 - 1;

    if (args.cell && _InterlockedDecrement(&args.cell->referenceCount) == 0)
        args.cell->Destroy(1);
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_DoRequestHandles

// @f4 0x14036a690  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:180
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType {
extern uint32_t BSMaterialDB_MaterialIDBGSM_uiExt;
extern uint32_t BSMaterialDB_MaterialIDBGEM_uiExt;
extern uint32_t BSModelDB_NifExt_uiExt;
extern uint32_t BSStaticTriShapeDB_ExtC_uiExt;
extern uint32_t BSPrecomputedVisibility_BSVisDB_VisID_uiExt;

// Stand-in (Q5 flagged until include/ has the class).
struct LocalRt {
    uint32_t f00;        // +0x00
    uint32_t f04;        // +0x04
};

extern LocalRt* BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance();

int BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(int aExt)
{
    int r = 8;
    LocalRt* t = BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance();
    if (aExt == (int)t->f04) {
        return r - 5;
    }
    if (aExt == (int)BSMaterialDB_MaterialIDBGSM_uiExt) {
        return 1;
    }
    if (aExt == (int)BSMaterialDB_MaterialIDBGEM_uiExt) {
        return 2;
    }
    if (aExt == (int)BSModelDB_NifExt_uiExt) {
        return 5;
    }
    if (aExt == (int)BSStaticTriShapeDB_ExtC_uiExt) {
        return 0;
    }
    if (aExt == (int)BSPrecomputedVisibility_BSVisDB_VisID_uiExt) {
        r = 7;
    }
    return r;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType

// @f4 0x14036a740  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BGSCombinedCellGeometryDB {
extern "C" void BSResource_EntryBucketQueue_Process_Data(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_BGSCombinedCellGeometryDB(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_Data((uint8_t*)self + 0x880, &ptr);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BGSCombinedCellGeometryDB

// @f4 0x14036a760  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_ModelDB {
extern "C" void BSResource_EntryBucketQueue_Process_ModelDB(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_ModelDB(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_ModelDB((uint8_t*)self + 0x90600, &ptr);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_ModelDB

// @f4 0x14036a780  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_Data(void* target, void** pptr);

struct Inner {
    uint8_t arr[0x880];
    uint64_t target;
};

struct Obj {
    uint8_t pad00[0x100];
    Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange(Obj* self, bool abFullQueue) {
    if (abFullQueue) {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process_Data(&p->target, &ptr);
        }
    } else {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_Data(&p->target, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_FlushReleases_bool

// @f4 0x14036a800  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_FlushReleases {
// BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_FlushReleases: BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>, virtual function
// slot 2. Posts the database's worker pool to the pool's own request queue.

struct RequestQueue
{
    void BSResource_EntryBucketQueue_Process_Data(void** a_item);
};

struct WorkerPool
{
    unsigned char pad000[0x880];
    RequestQueue queue;
};

struct CellGeometryEntryDB
{
    virtual void Unk_00();

    void BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_FlushReleases();

    unsigned char pad008[0xf8];
    WorkerPool pool;
};

void CellGeometryEntryDB::BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_FlushReleases()
{
    WorkerPool* workers = &pool;
    void* item = workers;
    workers->queue.BSResource_EntryBucketQueue_Process_Data(&item);
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_FlushReleases

// @f4 0x14036a830  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_bool {
// src: reasoned name (texture/render-target stream flush helper).

extern "C" void BSResource_EntryBucketQueue_Process_ModelDB(void* stream, void** cursor);

void BSResource_EntryDB_FlushReleases_bool(uint8_t* self, bool abFullQueue)
{
    if (abFullQueue)
    {
        uint8_t* cursor = self + 0x100;
        uint8_t* stream = cursor + 0x90600;
        for (int i = 0; i < 4; i++)
            BSResource_EntryBucketQueue_Process_ModelDB(stream, (void**)&cursor);
    }
    else
    {
        uint8_t* cursor = self + 0x100;
        BSResource_EntryBucketQueue_Process_ModelDB(cursor + 0x90600, (void**)&cursor);
    }
}
}   // namespace ns_BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_bool

// @f4 0x14036a8b0  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB {
struct BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_Other
{
    uint8_t data[8];
};
struct BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_Part
{
    uint8_t             data[0x90600];
    BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_Other other; // +0x90600
};
void BSResource_EntryBucketQueue_Process_ModelDB(BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_Other* other, BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_Part** part);

// Reasoned: hands a pointer to the big part (0x100) to the part that follows it.
struct BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_Object
{
    void BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB();

    uint8_t             unk00[0x100];
    BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_Part  part;  // 0x100
};

void BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_Object::BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB()
{
    BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB_ModelDB_Part* p = &part;
    BSResource_EntryBucketQueue_Process_ModelDB(&p->other, &p);
}
}   // namespace ns_BSResource_EntryDB_FlushReleases_BGSCombinedCellGeometryDB

// @f4 0x14036a8e0  bsmain/BSQueuedResourceCollection.h:249
namespace ns_BSQueuedResourceCollection_ForceLoad_BGSCombinedCellGeometryDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_b6433731(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad_BGSCombinedCellGeometryDB(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_b6433731(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_ForceLoad_BGSCombinedCellGeometryDB

// @f4 0x14036a900  bsresource/BSResourceEntryDB.h:1737
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Forget {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void BSResource_REntryCache_Remove_BGSCombinedCellGeometryDB(unsigned __int64, unsigned __int64);
void BSResource_RHandleType_operator_assign_ModelDB(Arg1*, unsigned int);

void BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Forget(unsigned __int64 auiArg0, Arg1* arHandle)
{
	unsigned __int64 v0 = arHandle->u0;
	BSResource_REntryCache_Remove_BGSCombinedCellGeometryDB(auiArg0 + 0x180, v0);
	BSResource_RHandleType_operator_assign_ModelDB(arHandle, 0);
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Forget

// @f4 0x14036a960  bsmain/BSQueuedResourceCollection.h:182
namespace ns_BSQueuedResourceCollection_GenerateKey_BGSCombinedCellGeometryDB {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits; } }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x14036a960
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BGSCombinedCellGeometryDB

// @f4 0x14036a9b0  bscore/bscoremath.h:160
namespace ns_BSTAtomicValue_unsigned_int_Get {
// Stand-in for the object this getter reads; only its first field is known.
struct Unk14036A9B0 {
    int unk00;
};

// Returns the first field of the object.
int BSTAtomicValue_unsigned_int_Get(Unk14036A9B0* obj) {
    return obj->unk00;
}
}   // namespace ns_BSTAtomicValue_unsigned_int_Get

// @f4 0x14036a9c0  bssystem/BSTBTreeFile.h:1798
namespace ns_BSBTreeFile_PGFSEDL_GetAt_BGSCombinedCellGeometryDB {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Container
{
    Entry unknown000[255];
    uint8_t unknownff0[0xc];
    uint32_t unknownffc;
};

bool BSBTreeFile_PGFSEDL_GetAt_BGSCombinedCellGeometryDB(Container* apNode, uint32_t auiPos, Entry* arEntry)
{
    bool valid = auiPos < (apNode->unknownffc & 0x7FFFFFFFu);
    if (valid)
    {
        *arEntry = apNode->unknown000[auiPos];
    }
    return valid;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_GetAt_BGSCombinedCellGeometryDB

// @f4 0x14036a9f0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:856
namespace ns_BGSCombinedCellGeometryDB_LoadTask_GetDataReady {
// BGSCombinedCellGeometryDB_LoadTask_GetDataReady: whether the 32-bit value at +0x12C is zero.
// src: reasoned (name unknown)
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
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint32_t unk128;  // 128
    uint32_t value;  // 12C

    bool BGSCombinedCellGeometryDB_LoadTask_GetDataReady();
};

bool Object::BGSCombinedCellGeometryDB_LoadTask_GetDataReady()
{
    return value == 0;
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_GetDataReady

// @f4 0x14036aa00  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1285
namespace ns_BGSCombinedCellGeometryDB_LoadTask_GetDescription {
extern int FormatTextBuffer(char *destination, uint64_t capacity,
                            const char *format, ...);
// src: STRING CombineObjectLoadTask; reasoned load-task diagnostic name.
bool FormatCombinedGeometryLoadTaskName(const void *task, char *apDescription,
                                        uint32_t aiSize) {
  const uint8_t *data = static_cast<const uint8_t *>(task);
  FormatTextBuffer(apDescription, aiSize, "CombineObjectLoadTask(%08X)-%u NIFs",
      *reinterpret_cast<const uint32_t *>(data + 0x134),
      *reinterpret_cast<const uint32_t *>(data + 0x110));
  return true;
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_GetDescription

// @f4 0x14036aa40  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_Data {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_Data();
extern void* BSResource_REntryCache_AcquireIfExist_Data(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_c19c35a0(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_Data(Owner* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_Data);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_Data(&owner->table, arNameID);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, arNameID)) {
                Handle* createStream = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_c19c35a0(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_Data

// @f4 0x14036aaf0  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_ModelDB {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_ModelDB_StorageType(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_ModelDB();
extern void* BSResource_REntryCache_AcquireIfExist_ModelDB(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_34deed59(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_ModelDB(Owner* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_ModelDB_StorageType(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_ModelDB);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_ModelDB(&owner->table, arNameID);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, arNameID)) {
                Handle* createStream = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_34deed59(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_ModelDB

// @f4 0x14036acd0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_NiNode {
// BSTScatterTableEntry<uint, NiPointer<NiNode>>: one slot of the hash table.
struct UintNiPointerNiNodeEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiNodeEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<NiNode>: the counts of a hash table.
struct UintNiPointerNiNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerNiNodeEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_NiNode(UintNiPointerNiNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerNiNodeEntry* UintNiPointerNiNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_NiPointer_NiNode(UintNiPointerNiNodeEntry* apTable)
{
    UintNiPointerNiNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_NiNode

// @f4 0x14036ad30  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFadeNode {
// BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>: one slot of the hash table.
struct BSGeometryNiPointerBSFadeNodeEntry {
    void* key;
    void* value;
    BSGeometryNiPointerBSFadeNodeEntry* next;
};

// BSTScatterTableKernel for keys BSGeometry* and values NiPointer<BSFadeNode>: the counts of a hash table.
struct BSGeometryNiPointerBSFadeNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSGeometryNiPointerBSFadeNodeEntry* BSTScatterTableKernel_GetNewEntry_BSFadeNode(BSGeometryNiPointerBSFadeNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSGeometryNiPointerBSFadeNodeEntry* BSGeometryNiPointerBSFadeNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_BSFadeNode(BSGeometryNiPointerBSFadeNodeEntry* apTable)
{
    BSGeometryNiPointerBSFadeNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFadeNode

// @f4 0x14036ae00  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:371
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_GetResourceID {
// addr: 0x14036ae00
// src: reasoned name

// A packed pair of 32-bit halves with trailing storage in the return slot.
struct Res {
    uint32_t lo : 32;
    uint32_t hi : 32;
    uint32_t reserved0;
    uint32_t reserved1;
};

// The two halves of the stored id.
struct LocalId {
    uint32_t lo : 32;
    uint32_t hi : 32;
};

// Source object: flags at the front and a 64-bit id at +0x8.
struct LocalSource {
    uint32_t flags;
    uint32_t unk04;
    uint64_t id;
};

// Destination object: the id first, then an auxiliary value.
struct Key {
    LocalId id;
    uint32_t extra;
};

uint32_t BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt(uint32_t);
void BSResource_FileID_ctor_uint(Res*, uint32_t, uint32_t);

// Builds the destination key from the source id and its flags.
void BGSCombinedCellGeometryDB_CDXInfoKey_GetResourceID(LocalSource* src, Key* aOutResourceID) {
    uint32_t type = BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt(src->flags & 0x7f);
    uint32_t high = (uint32_t)(src->id >> 32);
    Res res;
    BSResource_FileID_ctor_uint(&res, (uint32_t)src->id, type);

    aOutResourceID->extra = high;
    uint64_t combined = ((uint64_t)res.hi << 32) | (uint32_t)res.lo;
    aOutResourceID->id.lo = (uint32_t)combined;
    aOutResourceID->id.hi = (uint32_t)(combined >> 32);
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_GetResourceID

// @f4 0x14036aef0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSGeometry_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSGeometry_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSGeometry_Hash

// @f4 0x14036af80  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_EntryDB_BGSCombinedCellGeometryDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_EntryDB_BGSCombinedCellGeometryDB;
Singleton* BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_EntryDB_BGSCombinedCellGeometryDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB)
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB = BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_EntryDB_BGSCombinedCellGeometryDB);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_EntryDB_BGSCombinedCellGeometryDB

// @f4 0x14036afb0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_ModelDB {
// Looks up and caches the shared entry from the registry the first time it is needed.

struct Registry
{
	void* BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ctor();
};

extern Registry BSTSingletonSDMOpStaticBuffer_cBuffer_ModelDB;
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;  // cached entry

void BSTSingletonSDM_InitSDM_ModelDB()
{
	if (!BSTSingletonSDMBase_pinstanceS_ModelDB)
		BSTSingletonSDMBase_pinstanceS_ModelDB = BSTSingletonSDMOpStaticBuffer_cBuffer_ModelDB.BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ctor();
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ModelDB

// @f4 0x14036afe0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_CDX {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CDX;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_CDX;
Singleton* BGSCombinedCellGeometryDB_CDX_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_CDX()
{
    if (!BSTSingletonSDMBase_pinstanceS_CDX)
        BSTSingletonSDMBase_pinstanceS_CDX = BGSCombinedCellGeometryDB_CDX_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_CDX);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_CDX

// @f4 0x14036b010  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_Unpacker {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Unpacker;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_Unpacker;
Singleton* BGSCombinedCellGeometryDB_Unpacker_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Unpacker()
{
    if (!BSTSingletonSDMBase_pinstanceS_Unpacker)
        BSTSingletonSDMBase_pinstanceS_Unpacker = BGSCombinedCellGeometryDB_Unpacker_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_Unpacker);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Unpacker

// @f4 0x14036b040  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_EntryDB_BGSCombinedCellGeometryDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_EntryDB_BGSCombinedCellGeometryDB;
Singleton* BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_EntryDB_BGSCombinedCellGeometryDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB)
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB = BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_EntryDB_BGSCombinedCellGeometryDB);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EntryDB_BGSCombinedCellGeometryDB

// @f4 0x14036b070  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ModelDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ModelDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_ModelDB;
Singleton* BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_ModelDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_ModelDB)
        BSTSingletonSDMBase_pinstanceS_ModelDB = BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ModelDB);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ModelDB

// @f4 0x14036b0a0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CDX {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CDX;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_CDX;
Singleton* BGSCombinedCellGeometryDB_CDX_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_CDX()
{
    if (!BSTSingletonSDMBase_pinstanceS_CDX)
        BSTSingletonSDMBase_pinstanceS_CDX = BGSCombinedCellGeometryDB_CDX_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_CDX);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CDX

// @f4 0x14036b0d0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_Unpacker {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Unpacker;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_Unpacker;
Singleton* BGSCombinedCellGeometryDB_Unpacker_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Unpacker()
{
    if (!BSTSingletonSDMBase_pinstanceS_Unpacker)
        BSTSingletonSDMBase_pinstanceS_Unpacker = BGSCombinedCellGeometryDB_Unpacker_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_Unpacker);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Unpacker

// @f4 0x14036b170  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_Data {
namespace BGSCombinedCellGeometryDB { class Data; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSCombinedCellGeometryDB::Data*,
            BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >,
    2> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_Data;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_Data);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x14036b170
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_Data

// @f4 0x14036b360  bssystem/BSTBTreeFile.h:1857
namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BGSCombinedCellGeometryDB {
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
    uint64_t HighBits, LowBits;
public:
    CDXInfoKey(const CDXInfoKey& key) : HighBits(key.HighBits), LowBits(key.LowBits) {}
    CDXInfoKey& operator=(const CDXInfoKey& key) {
        HighBits = key.HighBits;
        LowBits = key.LowBits;
        return *this;
    }
};
}

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BGSCombinedCellGeometryDB::CDXInfoKey CDXKey;
// src: PC_PDB_2019 0x14036b360
template<>
void PGFSEDL<CDXKey, CDXKey, 4096>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const CDXKey& entry, unsigned pos, CDXKey& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(CDXKey));
            CDXKey* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) CDXKey(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split = src->EntryA[Half];
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) CDXKey(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(CDXKey));
            const CDXKey* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split = src->EntryA[Half - 1];
    }
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BGSCombinedCellGeometryDB

// @f4 0x14036b4c0  bssystem/BSTBTreeFile.h:422
namespace ns_BSBTreeFile_PageBasics_InsertSplit {
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
	unsigned __int64 HighBits;
	unsigned __int64 LowBits;
	CDXInfoKey(const CDXInfoKey& key) : HighBits(key.HighBits), LowBits(key.LowBits) {}
	CDXInfoKey& operator=(const CDXInfoKey& key) {
		HighBits = key.HighBits;
		LowBits = key.LowBits;
		return *this;
	}
};
}

namespace BSBTreeFile {
template <class K, unsigned int PageSize>
struct PageBasics {
	struct InteriorNode {
		K KeyA[170];
		unsigned __int64 uiPageIndexA[171];
		unsigned int uiFlags;
		unsigned int uiCount;
	};
	static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDest, InteriorNode* __restrict apSrc, unsigned int auiSrc, unsigned int auiCount);
	static void ShiftRight(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount);
	static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, K& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos);
};

// src: PC_PDB_2019 0x14036b4c0
template <>
void PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey, 4096>::InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, BGSCombinedCellGeometryDB::CDXInfoKey& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos)
{
	typedef BGSCombinedCellGeometryDB::CDXInfoKey Key;
	unsigned __int64 firstIndex = auiPageIndex;
	if (auiPos < 85) {
		Key key = arKeySplit;
		arKeySplit = apSrc->KeyA[84];
		firstIndex = apSrc->uiPageIndexA[85];
		memcpy_s(apDest->KeyA, 0x550, &apSrc->KeyA[85], 0x550);
		memcpy_s(&apDest->uiPageIndexA[1], 0x2a8, &apSrc->uiPageIndexA[86], 0x2a8);
		ShiftRight(apSrc, auiPos, 84);
		new (&apSrc->KeyA[auiPos]) Key(key);
		apSrc->uiPageIndexA[auiPos + 1] = auiPageIndex;
		} else {
		unsigned int idx = 0;
		auiPos -= 85;
		if (auiPos != 0) {
			Key key = arKeySplit;
			arKeySplit = apSrc->KeyA[85];
			firstIndex = apSrc->uiPageIndexA[86];
			unsigned int n = auiPos - 1;
			MoveToNode(apDest, idx, apSrc, idx + 86, n);
			new (&apDest->KeyA[n]) Key(key);
			apDest->uiPageIndexA[n + 1] = auiPageIndex;
			idx = auiPos;
		}
		if (idx < 85)
			MoveToNode(apDest, idx, apSrc, idx + 85, 85 - idx);
	}
	apDest->uiCount = 85;
	apDest->uiPageIndexA[0] = firstIndex;
	apSrc->uiCount = 85;
}
}
}   // namespace ns_BSBTreeFile_PageBasics_InsertSplit

// @f4 0x14036b660  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_EntryDB_BGSCombinedCellGeometryDB {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB_global) {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB_global->~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_EntryDB_BGSCombinedCellGeometryDB

// @f4 0x14036b690  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_ModelDB {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits* BSTSingletonSDMBase_pinstanceS_ModelDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ModelDB_global) {
        BSTSingletonSDMBase_pinstanceS_ModelDB_global->~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_ModelDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ModelDB

// @f4 0x14036b6c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_Unpacker {
extern void* BSTSingletonSDMBase_pinstanceS_Unpacker;
void BGSCombinedCellGeometryDB_Unpacker_dtor(void*);

void BSTSingletonSDM_KillSDM_BGSCombinedCellGeometryDB()
{
    if (BSTSingletonSDMBase_pinstanceS_Unpacker != 0)
    {
        BGSCombinedCellGeometryDB_Unpacker_dtor(BSTSingletonSDMBase_pinstanceS_Unpacker);
        BSTSingletonSDMBase_pinstanceS_Unpacker = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Unpacker

// @f4 0x14036b6f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EntryDB_BGSCombinedCellGeometryDB {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>>>>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB_global) {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB_global->~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EntryDB_BGSCombinedCellGeometryDB

// @f4 0x14036b720  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ModelDB {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits* BSTSingletonSDMBase_pinstanceS_ModelDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>>>>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ModelDB_global) {
        BSTSingletonSDMBase_pinstanceS_ModelDB_global->~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_ModelDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ModelDB

// @f4 0x14036b750  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_Unpacker {
extern void* BSTSingletonSDMBase_pinstanceS_Unpacker;
void BGSCombinedCellGeometryDB_Unpacker_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BGSCombinedCellGeometryDB()
{
    if (BSTSingletonSDMBase_pinstanceS_Unpacker != 0)
    {
        BGSCombinedCellGeometryDB_Unpacker_dtor(BSTSingletonSDMBase_pinstanceS_Unpacker);
        BSTSingletonSDMBase_pinstanceS_Unpacker = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Unpacker

// @f4 0x14036ba40  bssystem/BSTBTreeFile.h:345
namespace ns_BSBTreeFile_PageBasics_MoveRight {
// BSBTreeFile_PageBasics_MoveRight: shifts two parallel element arrays when an entry moves index.
void BSBTreeFile_PageBasics_MoveRight(char* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount)
{
    if (auiDest == auiStart)
        return;
    if (auiCount == 0)
        return;

    uint32_t count16 = auiCount * 16;
    uint32_t count8 = auiCount * 8;
    memmove_s(apNode + (size_t)auiDest * 16, count16, apNode + (size_t)auiStart * 16, count16);
    memmove_s(apNode + (size_t)auiDest * 8 + 0xaa8, count8, apNode + (size_t)auiStart * 8 + 0xaa8, count8);
}
}   // namespace ns_BSBTreeFile_PageBasics_MoveRight

// @f4 0x14036bae0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_TESBoundObject {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_TESBoundObject(uint64_t* apDestNode, uint32_t auiDestIndex, const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0) {
        size_t bytes = auiCount * sizeof(uint64_t);
        size_t to = auiDestIndex;
        size_t from = auiSourceIndex;
        memcpy_s(&apDestNode[to], bytes, &apSourceNode[from], bytes);
        memcpy_s(&apDestNode[to + 7], bytes, &apSourceNode[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_TESBoundObject

// @f4 0x14036bb60  bssystem/BSTBTreeFile.h:2088
namespace ns_BSBTreeFile_PGFSEDL_MoveToNode_BGSCombinedCellGeometryDB {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSBTreeFile_PGFSEDL_MoveToNode_BGSCombinedCellGeometryDB(void* apDest, uint32_t auiDestPos, const void* apSrc, uint32_t auiSrcPos, uint32_t auiCount)
{
    if (auiCount == 0) {
        return;
    }
    uint32_t bytes = auiCount << 4;
    memcpy_s(static_cast<uint8_t*>(apDest) + (static_cast<uint64_t>(auiDestPos) << 4), bytes,
             static_cast<const uint8_t*>(apSrc) + (static_cast<uint64_t>(auiSrcPos) << 4), bytes);
}
}   // namespace ns_BSBTreeFile_PGFSEDL_MoveToNode_BGSCombinedCellGeometryDB

// @f4 0x14036bbb0  bssystem/BSTBTreeFile.h:304
namespace ns_BSBTreeFile_PageBasics_MoveToNode {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSBTreeFile_PageBasics_MoveToNode(void* apDest, uint32_t auiDestPos, void* apSrc, uint32_t auiSourcePos, uint32_t auiCount)
{
    if (auiCount == 0) {
        return;
    }
    uint32_t eax = auiCount << 4;
    uint32_t ebx = auiSourcePos;
    uint32_t edi = auiDestPos;
    uint32_t r8d = auiSourcePos;
    uint32_t ecx = edi;
    uint32_t edx = eax;
    uint64_t rcx = static_cast<uint64_t>(ecx) << 4;
    uint64_t r8 = static_cast<uint64_t>(r8d) << 4;
    uint32_t r9d = eax;
    rcx += reinterpret_cast<uint64_t>(apDest);
    r8 += reinterpret_cast<uint64_t>(apSrc);
    uint32_t esi = auiCount * 8;
    memcpy_s(reinterpret_cast<void*>(rcx), edx, reinterpret_cast<void*>(r8), r9d);
    uint64_t rdi = static_cast<uint64_t>(edi) + 0x155;
    uint64_t r8b = static_cast<uint64_t>(ebx) * 8 + 0xaa8;
    uint64_t rcx2 = reinterpret_cast<uint64_t>(apDest) + rdi * 8;
    uint32_t edx2 = esi;
    uint32_t r9d2 = esi;
    r8b += reinterpret_cast<uint64_t>(apSrc);
    memcpy_s(reinterpret_cast<void*>(rcx2), edx2, reinterpret_cast<void*>(r8b), r9d2);
}
}   // namespace ns_BSBTreeFile_PageBasics_MoveToNode

// @f4 0x14036bc50  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_TESBoundObject {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_TESBoundObject(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_TESBoundObject

// @f4 0x14036bca0  bssystem/BSTBTreeFile.h:1619
namespace ns_BSBTreeFile_BPTree_NewPage_BGSCombinedCellGeometryDB {
uint64_t BSBTreeFile_MemoryPager_AllocatePage(uint64_t, uint64_t);

uint64_t BSBTreeFile_BPTree_NewPage_BGSCombinedCellGeometryDB(uint64_t arg1, uint64_t arResult)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = BSBTreeFile_MemoryPager_AllocatePage(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arResult) = value4;
    return callResult1;
}
}   // namespace ns_BSBTreeFile_BPTree_NewPage_BGSCombinedCellGeometryDB

// @f4 0x14036bcd0  bssystem/BSTBTreeFile.h:1633
namespace ns_BSBTreeFile_BPTree_NewRoot_BGSCombinedCellGeometryDB {
struct Object;
struct Local20;
struct Local8;
struct Arg1;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Type4_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	char pad10[0xa90];
	unsigned __int64 uaa0;
	unsigned __int64 uaa8;
	char padab0[0x54c];
	unsigned int uffc;
};

unsigned char BSBTreeFile_MemoryPager_AllocatePage(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSBTreeFile_BPTree_NewRoot_BGSCombinedCellGeometryDB(Object* apThis, Arg1* arKey, unsigned __int64 auiRight)
{
	Local8 kLocal8;
	Local20 uinewPage;
	unsigned __int64 v0 = apThis->u0;
	uinewPage.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char r0 = BSBTreeFile_MemoryPager_AllocatePage(v0, &kLocal8, &uinewPage);
	if ((unsigned char)r0)
	{
	memcpy_s((void*)kLocal8.u0, 0x1000, apThis->p8, 0x1000);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = uinewPage.u0;
	if (v1)
	{
	v1->u0 = arKey->u0;
	unsigned __int64 v3 = arKey->u8;
	v1->u8 = v3;
	}
	v1->uaa0 = v2;
	v1->uaa8 = auiRight;
	v1->uffc = 1;
	++apThis->u1c;
	}
}
}   // namespace ns_BSBTreeFile_BPTree_NewRoot_BGSCombinedCellGeometryDB

// @f4 0x14036bd70  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_PreloadTask {
struct RingQueueCursor {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor readClaimed;
    RingQueueCursor readCompleted;
    RingQueueCursor writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue(PointerRingQueue* queue)
{
    const uint32_t slotMask = PointerRingQueue::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_PreloadTask

// @f4 0x14036be30  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384 {
struct LockFreeQueue {
    void* items[0x4000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x3fff];
            items[head & 0x3fff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x3fff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x3fff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384

// @f4 0x14036bef0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_Data {
struct QueueEntry;

struct ConcurrentQueue
{
    QueueEntry* entries[4];
    __declspec(align(128)) volatile long readIndex;
    __declspec(align(128)) volatile long retireIndex;
    __declspec(align(128)) volatile long publishIndex;
};

QueueEntry* BSTLocklessQueue_PtrMultiProdCons_Next_Data(ConcurrentQueue* queue)
{
    long readIndex = queue->readIndex;
    while (readIndex != queue->publishIndex)
    {
        if (_InterlockedCompareExchange(&queue->readIndex, static_cast<long>(static_cast<unsigned long>(readIndex) + 1), readIndex) == readIndex)
        {
            goto claimed;
        }
        readIndex = queue->readIndex;
    }
    return 0;

claimed:

    size_t slot = static_cast<unsigned long>(readIndex) & 3;
    QueueEntry* entry = queue->entries[slot];
    queue->entries[slot] = 0;

    long retireIndex = queue->retireIndex;
    while (!queue->entries[static_cast<unsigned long>(queue->retireIndex) & 3])
    {
        if (queue->retireIndex == queue->readIndex)
        {
            break;
        }
        if (_InterlockedCompareExchange(&queue->retireIndex, static_cast<long>(static_cast<unsigned long>(retireIndex) + 1), retireIndex) != retireIndex)
        {
            break;
        }
        retireIndex = queue->retireIndex;
    }
    return entry;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_Data

// @f4 0x14036bfa0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:464
namespace ns_BGSCombinedCellGeometryDB_CDX_PsgBatchIter_Next {
// addr: 0x14036bfa0
// src: reasoned name

struct FileId
{
    unsigned int uiFile;  // 00
    unsigned int uiExt;   // 04

    FileId& operator=(const FileId& o)
    {
        unsigned __int64 q = ((unsigned __int64)o.uiExt << 32) | o.uiFile;
        uiFile = (unsigned int)q;
        uiExt = (unsigned int)(q >> 32);
        return *this;
    }
};

struct OutId : public FileId
{
    unsigned int uiDir;   // 08
};

struct Key
{
    unsigned __int64 HighBits;  // 00
    unsigned __int64 LowBits;   // 08
};

struct Iter
{
    void* vtbl;                 // 00
    Key StartKey;      // 08
    Key WorkingKey;    // 18
    void* pTr;                  // 28
    void* pCursor;              // 30
};

extern "C" bool BSBTreeFile_BPTree_CursorNext_BGSCombinedCellGeometryDB(void* tree, void* cursor, Key* key);
extern "C" unsigned int BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt(unsigned int type);
extern "C" void BSResource_FileID_ctor_uint(FileId* self, unsigned int file, unsigned int ext);

bool BGSCombinedCellGeometryDB_CDX_PsgBatchIter_Next(Iter* self, OutId* aOutID)
{
    Key& key = self->WorkingKey;
    bool bResult = false;
    if (BSBTreeFile_BPTree_CursorNext_BGSCombinedCellGeometryDB(self->pTr, self->pCursor, &key) && key.HighBits == self->StartKey.HighBits) {
        unsigned int uiExt = BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt((unsigned int)key.HighBits & 0x7F);
        unsigned int uiDir = (unsigned int)(key.LowBits >> 32);
        OutId tmp;
        BSResource_FileID_ctor_uint(&tmp, (unsigned int)key.LowBits, uiExt);
        tmp.uiDir = uiDir;
        bResult = true;
        aOutID->uiDir = tmp.uiDir;
        aOutID->FileId::operator=(tmp);
    }
    return bResult;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_PsgBatchIter_Next

// @f4 0x14036c040  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_NiNode

// @f4 0x14036c050  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFadeNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFadeNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFadeNode

// @f4 0x14036c060  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_Data {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_Data()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_Data

// @f4 0x14036c070  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_ModelDB {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_ModelDB()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_ModelDB

// @f4 0x14036c080  bsmain/BSQueuedResourceCollection.h:244
namespace ns_BSQueuedResourceCollection_OnErrorImpl_BGSCombinedCellGeometryDB {
class QueuedCombinedCellModelCollection
{
public:
    void BSQueuedResourceCollection_OnErrorImpl_BGSCombinedCellGeometryDB();
};

void QueuedCombinedCellModelCollection::BSQueuedResourceCollection_OnErrorImpl_BGSCombinedCellGeometryDB()
{
}
}   // namespace ns_BSQueuedResourceCollection_OnErrorImpl_BGSCombinedCellGeometryDB

// @f4 0x14036c090  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1051
namespace ns_BGSCombinedCellGeometryDB_LoadTask_OnUnpackComplete {
// Reasoned: moves one job from pending (0x12c) to done (0x130), after a full fence.
struct BGSCombinedCellGeometryDB_LoadTask_OnUnpackComplete_Counters
{
    void BGSCombinedCellGeometryDB_LoadTask_OnUnpackComplete();

    uint8_t       unk000[0x12c];
    volatile long pending; // 0x12c
    volatile long done;    // 0x130
};

void BGSCombinedCellGeometryDB_LoadTask_OnUnpackComplete_Counters::BGSCombinedCellGeometryDB_LoadTask_OnUnpackComplete()
{
    _mm_mfence();
    _InterlockedIncrement(&done);
    _InterlockedDecrement(&pending);
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_OnUnpackComplete

// @f4 0x14036c0b0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:965
namespace ns_BGSCombinedCellGeometryDB_LoadTask_OnUnpackTaskAdd {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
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
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned int unk128;
    long referenceCount;
};

void BGSCombinedCellGeometryDB_LoadTask_OnUnpackTaskAdd(Record* record)
{
    _InterlockedIncrement(&record->referenceCount);
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_OnUnpackTaskAdd

// @f4 0x14036c0c0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_Data {
void* BSTObjectArena_PageEnd_Data(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEnd_Data

// @f4 0x14036c0d0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_ModelDB {
void* BSTObjectArena_PageEnd_ModelDB(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEnd_ModelDB

// @f4 0x14036c0e0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_CDXInfoKey {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_CDXInfoKey(Obj* apPage) { return (Obj*)(apPage + 0x300); }
}   // namespace ns_BSTObjectArena_PageEnd_CDXInfoKey

// @f4 0x14036c0f0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_Data {
void* BSTObjectArena_PageEndT_Data(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEndT_Data

// @f4 0x14036c100  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_ModelDB {
void* BSTObjectArena_PageEndT_ModelDB(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEndT_ModelDB

// @f4 0x14036c110  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_CDXInfoKey {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_CDXInfoKey(Obj* apPage) { return (Obj*)(apPage + 0x300); }
}   // namespace ns_BSTObjectArena_PageEndT_CDXInfoKey

// @f4 0x14036c120  bssystem/BSTMessageQueue.h:298
namespace ns_BSTCommonStaticMessageQueue_Pop_PreloadTask {
void BSTCommonStaticMessageQueue_TryPop_PreloadTask();

void BSTCommonStaticMessageQueue_Pop_PreloadTask(void)
{
    BSTCommonStaticMessageQueue_TryPop_PreloadTask();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_Pop_PreloadTask

// @f4 0x14036c130  bssystem/BSTMessageQueue.h:298
namespace ns_BSTCommonStaticMessageQueue_Pop_ModelDB {
void BSTCommonStaticMessageQueue_TryPop_ModelDB();

void BSTCommonStaticMessageQueue_Pop_ModelDB(void)
{
    BSTCommonStaticMessageQueue_TryPop_ModelDB();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_Pop_ModelDB

// @f4 0x14036c140  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_Data {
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
bool BSResource_EntryQueue_Pop_Data(LockedQueue* queue, QueueNode** arpEntry)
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
        *arpEntry = node;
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
}   // namespace ns_BSResource_EntryQueue_Pop_Data

// @f4 0x14036c1e0  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_ModelDB {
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
bool BSResource_EntryQueue_Pop_ModelDB(LockedQueue* queue, QueueNode** arpEntry)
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
        *arpEntry = node;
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
}   // namespace ns_BSResource_EntryQueue_Pop_ModelDB

// @f4 0x14036cb80  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:925
namespace ns_BGSCombinedCellGeometryDB_LoadTask_PostProcess {
extern void* pIOManager_2;

uint8_t BGSCombinedCellGeometryDB_LoadTask_TryFinish(void*);
void IOManager_AddPostProcessTask(void*, void*);

void BGSCombinedCellGeometryDB_LoadTask_PostProcess(void* object)
{
    if (BGSCombinedCellGeometryDB_LoadTask_TryFinish(object) == 0) {
        IOManager_AddPostProcessTask(pIOManager_2, object);
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_PostProcess

// @f4 0x14036cbb0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:657
namespace ns_BGSCombinedCellGeometryDB_CDX_ProcessEvent {
void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock) throw();
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock) throw();

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) throw() : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock() throw() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
    BSReadWriteLock* pLock;
};

struct CursorLevel
{
    void* pPage;
    uint64_t uiIndex;

    CursorLevel() throw() : pPage(0), uiIndex(0) {}
};

struct Cursor
{
    CursorLevel aLevels[3];
    uint32_t aIndices[3];
    uint32_t uiDepth;

    Cursor() throw() : uiDepth(0)
    {
        memset(aIndices, 0, sizeof(aIndices));
    }

    ~Cursor() throw()
    {
        if (uiDepth) {
            uint32_t i = uiDepth - 1;
            for (;;) {
                aLevels[i].uiIndex = 0;
                aIndices[i] = 0;
                uint32_t uiIdx = i;
                --i;
                if (uiIdx == 0)
                    break;
            }
        }
    }
};

struct NOOPFunctor
{
    char pad;
};

struct BPTree
{
    char pad[0x20];
};

void BSBTreeFile_BPTree_CursorClearEach_BGSCombinedCellGeometryDB(BPTree* apTree, Cursor* apCursor, NOOPFunctor* apFunctor) throw();

namespace BSResource {
    namespace Archive2 {
        struct ClearRegistryEvent;
    }
}

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0
};

namespace BGSCombinedCellGeometryDB {
    class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent& arEvent, BSTEventSource<BSResource::Archive2::ClearRegistryEvent>* apSource);

        unsigned int uiPad08;    // 0x8
        BSReadWriteLock RWLock;  // 0xc
        unsigned int uiPager;    // 0x14
        BPTree Tr;               // 0x18
    };
}

// src: PC_PDB_2019 0x14036cbb0
BSEventNotifyControl BGSCombinedCellGeometryDB::CDX::ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*)
{
    BSAutoWriteLock lock(RWLock);
    {
        Cursor cursor;
        NOOPFunctor functor;
        BSBTreeFile_BPTree_CursorClearEach_BGSCombinedCellGeometryDB(&Tr, &cursor, &functor);
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_ProcessEvent

// @f4 0x14036cfb0  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_Data {
// StreamRequest node in the RB tree // src: PDB 1.10.155
struct StreamRequest {
    void            *pad_0;          // offset 0x00
    void            *pad_1;          // offset 0x08
    StreamRequest   *pLeft;          // offset 0x10
    StreamRequest   *pRight;         // offset 0x18
    void            *pad_2;          // offset 0x20
    __int64         ParentAndBlack;  // offset 0x28
    void            **ppTableSlot;   // offset 0x30
    void            *pEntry;         // offset 0x38
};

// Ctrl structure inside Entry // src: PDB 1.10.155
struct Ctrl {
    unsigned int Value;          // offset 0x0c within Entry
};

struct Entry {
    char         pad_0[0xc];
    Ctrl         Ctrl;
};

// The Streamer class (template instantiation) // src: PDB 1.10.155
struct Streamer {
    char         pad_0[0x710];
    StreamRequest *pLowest;      // offset 0x710
    void         *pTombstone;    // offset 0x718
    int          TableActive;    // offset 0x720
};

// BSTIntrusiveRBTree::Remove // src: PDB 1.10.155
void BSTIntrusiveRBTree_Remove_Data(StreamRequest *node);

// PruneHeadProcessed: remove processed entries from the head of the priority queue // src: PDB 1.10.155
StreamRequest *BSResource_Streamer_PruneHeadProcessed_Data(Streamer *pStreamer, StreamRequest **appDeadHead) {
    StreamRequest *pLowest = pStreamer->pLowest;
    StreamRequest *successor = nullptr;
    if (pLowest != nullptr) {
        do {
            Entry *pEntry = (Entry *)pLowest->pEntry;
            if (pEntry != nullptr) {
                unsigned int v6 = pEntry->Ctrl.Value & 0x70000000u;
                if (((v6 - 0x30000000) & 0xCFFFFFFFu) != 0 || v6 == 0x60000000u) {
                    break;
                }
            }
            StreamRequest *pRight = pLowest->pRight;
            __int64 pLowestAddr = (__int64)pLowest;
            successor = nullptr;
            if (pRight != nullptr) {
                successor = pLowest->pRight;
                for (StreamRequest *i = pRight->pLeft; i != nullptr; i = i->pLeft) {
                    successor = i;
                }
            } else {
                __int64 v11 = pLowest->ParentAndBlack & 0xFFFFFFFFFFFFFFFE;
                while (v11 != 0) {
                    if (successor != nullptr) {
                        break;
                    }
                    StreamRequest *pNode = (StreamRequest *)v11;
                    if (pNode->pLeft == (StreamRequest *)pLowestAddr) {
                        successor = pNode;
                    } else {
                        pLowestAddr = v11;
                        v11 = pNode->ParentAndBlack & 0xFFFFFFFFFFFFFFFE;
                    }
                }
            }
            if (pLowest == pStreamer->pLowest) {
                pStreamer->pLowest = successor;
            }
            BSTIntrusiveRBTree_Remove_Data(pLowest);
            *pLowest->ppTableSlot = pStreamer->pTombstone;
            pLowest->ppTableSlot = nullptr;
            --pStreamer->TableActive;
            pLowest->pRight = *appDeadHead;
            *appDeadHead = pLowest;
            pLowest = successor;
        } while (successor != nullptr);
    }
    return pLowest;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_Data

// @f4 0x14036d0e0  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_ModelDB {
struct TreeNode;

// The object a node refers to; bits 28-30 of its flags give its load state.
struct NodeTarget
{
    char unk00[0xc];
    uint32_t flags;
};

// Node of the pending tree; the parent link keeps a tag in its lowest bit.
struct TreeNode
{
    char unk00[0x10];
    TreeNode* sibling;
    TreeNode* child;
    void* unk20;
    uintptr_t parentAndTag;
    TreeNode** owner;
    NodeTarget* target;

    TreeNode* Parent() { return reinterpret_cast<TreeNode*>(parentAndTag & ~static_cast<uintptr_t>(1)); }

    void BSTIntrusiveRBTree_Remove_ModelDB();
};

struct NodeQueue
{
    char unk00000[0x90490];
    TreeNode* current;
    TreeNode* releasedOwnerValue;
    int32_t nodeCount;

    TreeNode* BSResource_Streamer_PruneHeadProcessed_ModelDB(TreeNode** freeList);
};

// Releases nodes from the current one onward while their targets are in a finished state, pushing them on the
// free list; returns the first node that must stay.
TreeNode* NodeQueue::BSResource_Streamer_PruneHeadProcessed_ModelDB(TreeNode** appDeadHead)
{
    TreeNode* node = current;
    while (node)
    {
        NodeTarget* target = node->target;
        if (target)
        {
            uint32_t state = target->flags & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000)
                break;
        }

        TreeNode* previous = node;
        TreeNode* next = 0;
        TreeNode* child = node->child;
        if (child)
        {
            next = child;
            for (child = child->sibling; child; child = child->sibling)
                next = child;
        }
        else
        {
            TreeNode* parent = node->Parent();
            while (parent && !next)
            {
                if (parent->sibling == previous)
                {
                    next = parent;
                }
                else
                {
                    previous = parent;
                    parent = parent->Parent();
                }
            }
        }

        if (node == current)
            current = next;
        node->BSTIntrusiveRBTree_Remove_ModelDB();
        *node->owner = releasedOwnerValue;
        node->owner = 0;
        --nodeCount;
        node->child = *appDeadHead;
        *appDeadHead = node;
        node = next;
    }
    return node;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_ModelDB

// @f4 0x14036d210  bssystem/BSTMessageQueue.h:270
namespace ns_BSTCommonStaticMessageQueue_Push_PreloadTask {
void BSTCommonStaticMessageQueue_TryPush_PreloadTask();

void BSTCommonStaticMessageQueue_Push_PreloadTask(void)
{
    BSTCommonStaticMessageQueue_TryPush_PreloadTask();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_Push_PreloadTask

// @f4 0x14036d220  bssystem/BSTMessageQueue.h:270
namespace ns_BSTCommonStaticMessageQueue_Push_ModelDB {
void BSTCommonStaticMessageQueue_TryPush_ModelDB();

class CombinedCellModelMessageQueue
{
public:
    void BSTCommonStaticMessageQueue_Push_ModelDB();
};

void CombinedCellModelMessageQueue::BSTCommonStaticMessageQueue_Push_ModelDB()
{
    BSTCommonStaticMessageQueue_TryPush_ModelDB();
}
}   // namespace ns_BSTCommonStaticMessageQueue_Push_ModelDB

// @f4 0x14036d230  bsresource/bsresourceentryqueue.h:266
namespace ns_BSResource_EntryBucketQueue_Push_BGSCombinedCellGeometryDB {
struct Entry;

struct EntryQueue {
    uint64_t data[3];
};

extern "C" void BSResource_EntryQueue_Push_Data(EntryQueue*, Entry*);

struct EntryBucketQueue {
    EntryQueue Buckets[128];
    volatile uint32_t uiStep;

    void Push(Entry* apEntry, uint32_t auiStepDelay);
};

void EntryBucketQueue::Push(Entry* apEntry, uint32_t auiStepDelay)
{
    uint32_t uiBucket = auiStepDelay;
    uiBucket += uiStep;
    uiBucket &= 0x7f;
    BSResource_EntryQueue_Push_Data(&Buckets[uiBucket], apEntry);
}
}   // namespace ns_BSResource_EntryBucketQueue_Push_BGSCombinedCellGeometryDB

// @f4 0x14036d250  bsresource/bsresourceentryqueue.h:266
namespace ns_BSResource_EntryBucketQueue_Push_BSTSmartPointer {
extern "C" void BSResource_EntryQueue_Push_BSPrecomputedVisibility(void*, void*);

struct Entry;

struct EntryQueue {
    uint64_t data[3];
};

struct EntryBucketQueue {
    EntryQueue Buckets[32];
    volatile uint32_t uiStep;

    void Push(Entry* apEntry, uint32_t auiStepDelay);
};

void EntryBucketQueue::Push(Entry* apEntry, uint32_t auiStepDelay)
{
    uint32_t uiBucket = auiStepDelay;
    uiBucket += uiStep;
    uiBucket &= 0x1f;
    BSResource_EntryQueue_Push_BSPrecomputedVisibility(&Buckets[uiBucket], apEntry);
}
}   // namespace ns_BSResource_EntryBucketQueue_Push_BSTSmartPointer

// @f4 0x14036d270  bssystem/BSTBTreeFile.h:1748
namespace ns_BSBTreeFile_PGFSEDL_QActiveCount {
// Reasoned: the word at 0xffc without its top (flag) bit.
struct BSBTreeFile_PGFSEDL_QActiveCount_Object
{
    uint32_t BSBTreeFile_PGFSEDL_QActiveCount() const;

    uint8_t  unk000[0xffc];
    uint32_t value; // 0xffc
};

uint32_t BSBTreeFile_PGFSEDL_QActiveCount_Object::BSBTreeFile_PGFSEDL_QActiveCount() const
{
    return value & 0x7FFFFFFF;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_QActiveCount

// @f4 0x14036d280  bssystem/BSTBTreeFile.h:256
namespace ns_BSBTreeFile_PageBasics_QActiveCount {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    long long unka08;
    long long unka10;
    long long unka18;
    long long unka20;
    long long unka28;
    long long unka30;
    long long unka38;
    long long unka40;
    long long unka48;
    long long unka50;
    long long unka58;
    long long unka60;
    long long unka68;
    long long unka70;
    long long unka78;
    long long unka80;
    long long unka88;
    long long unka90;
    long long unka98;
    long long unkaa0;
    long long unkaa8;
    long long unkab0;
    long long unkab8;
    long long unkac0;
    long long unkac8;
    long long unkad0;
    long long unkad8;
    long long unkae0;
    long long unkae8;
    long long unkaf0;
    long long unkaf8;
    long long unkb00;
    long long unkb08;
    long long unkb10;
    long long unkb18;
    long long unkb20;
    long long unkb28;
    long long unkb30;
    long long unkb38;
    long long unkb40;
    long long unkb48;
    long long unkb50;
    long long unkb58;
    long long unkb60;
    long long unkb68;
    long long unkb70;
    long long unkb78;
    long long unkb80;
    long long unkb88;
    long long unkb90;
    long long unkb98;
    long long unkba0;
    long long unkba8;
    long long unkbb0;
    long long unkbb8;
    long long unkbc0;
    long long unkbc8;
    long long unkbd0;
    long long unkbd8;
    long long unkbe0;
    long long unkbe8;
    long long unkbf0;
    long long unkbf8;
    long long unkc00;
    long long unkc08;
    long long unkc10;
    long long unkc18;
    long long unkc20;
    long long unkc28;
    long long unkc30;
    long long unkc38;
    long long unkc40;
    long long unkc48;
    long long unkc50;
    long long unkc58;
    long long unkc60;
    long long unkc68;
    long long unkc70;
    long long unkc78;
    long long unkc80;
    long long unkc88;
    long long unkc90;
    long long unkc98;
    long long unkca0;
    long long unkca8;
    long long unkcb0;
    long long unkcb8;
    long long unkcc0;
    long long unkcc8;
    long long unkcd0;
    long long unkcd8;
    long long unkce0;
    long long unkce8;
    long long unkcf0;
    long long unkcf8;
    long long unkd00;
    long long unkd08;
    long long unkd10;
    long long unkd18;
    long long unkd20;
    long long unkd28;
    long long unkd30;
    long long unkd38;
    long long unkd40;
    long long unkd48;
    long long unkd50;
    long long unkd58;
    long long unkd60;
    long long unkd68;
    long long unkd70;
    long long unkd78;
    long long unkd80;
    long long unkd88;
    long long unkd90;
    long long unkd98;
    long long unkda0;
    long long unkda8;
    long long unkdb0;
    long long unkdb8;
    long long unkdc0;
    long long unkdc8;
    long long unkdd0;
    long long unkdd8;
    long long unkde0;
    long long unkde8;
    long long unkdf0;
    long long unkdf8;
    long long unke00;
    long long unke08;
    long long unke10;
    long long unke18;
    long long unke20;
    long long unke28;
    long long unke30;
    long long unke38;
    long long unke40;
    long long unke48;
    long long unke50;
    long long unke58;
    long long unke60;
    long long unke68;
    long long unke70;
    long long unke78;
    long long unke80;
    long long unke88;
    long long unke90;
    long long unke98;
    long long unkea0;
    long long unkea8;
    long long unkeb0;
    long long unkeb8;
    long long unkec0;
    long long unkec8;
    long long unked0;
    long long unked8;
    long long unkee0;
    long long unkee8;
    long long unkef0;
    long long unkef8;
    long long unkf00;
    long long unkf08;
    long long unkf10;
    long long unkf18;
    long long unkf20;
    long long unkf28;
    long long unkf30;
    long long unkf38;
    long long unkf40;
    long long unkf48;
    long long unkf50;
    long long unkf58;
    long long unkf60;
    long long unkf68;
    long long unkf70;
    long long unkf78;
    long long unkf80;
    long long unkf88;
    long long unkf90;
    long long unkf98;
    long long unkfa0;
    long long unkfa8;
    long long unkfb0;
    long long unkfb8;
    long long unkfc0;
    long long unkfc8;
    long long unkfd0;
    long long unkfd8;
    long long unkfe0;
    long long unkfe8;
    long long unkff0;
    unsigned char padff8;
    unsigned char padff9;
    unsigned char padffa;
    unsigned char padffb;
    unsigned int unkffc;
};

unsigned int BSBTreeFile_PageBasics_QActiveCount(C* apNode)
{
    return apNode->unkffc;
}
}   // namespace ns_BSBTreeFile_PageBasics_QActiveCount

// @f4 0x14036d290  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_QBuffer_BSResource_EntryDB {
// src: reasoned name

extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_EntryDB_BGSCombinedCellGeometryDB[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer_BSResource_EntryDB()
{
    return BSTSingletonSDMOpStaticBuffer_cBuffer_EntryDB_BGSCombinedCellGeometryDB;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_QBuffer_BSResource_EntryDB

// @f4 0x14036d2a0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_QBuffer_ModelDB {
// src: reasoned name

extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ModelDB[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer_ModelDB()
{
    return BSTSingletonSDMOpStaticBuffer_cBuffer_ModelDB;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_QBuffer_ModelDB

// @f4 0x14036d2b0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSCombinedCellGeometryDB_CDX_QBuffer {
// src: reasoned name

extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_CDX[];

void* BSTSingletonSDMOpStaticBuffer_BGSCombinedCellGeometryDB_CDX_QBuffer()
{
    return BSTSingletonSDMOpStaticBuffer_cBuffer_CDX;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSCombinedCellGeometryDB_CDX_QBuffer

// @f4 0x14036d2c0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSCombinedCellGeometryDB_Unpacker_QBuffer {
// src: reasoned name

extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_Unpacker[];

void* BSTSingletonSDMOpStaticBuffer_BGSCombinedCellGeometryDB_Unpacker_QBuffer()
{
    return BSTSingletonSDMOpStaticBuffer_cBuffer_Unpacker;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSCombinedCellGeometryDB_Unpacker_QBuffer

// @f4 0x14036d2d0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:366
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch {
// Reasoned: whether two 64-bit keys match apart from their low 7 bits.
struct BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch_Key
{
    uint64_t value;
    bool BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch(const BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch_Key* other) const;
};

bool BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch_Key::BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch(const BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch_Key* aRhs) const
{
    return ((aRhs->value ^ value) & ~(uint64_t)0x7F) == 0;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch

// @f4 0x14036d2e0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:362
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QCellXYInterior {
// Reasoned: the first word with its low 7 bits cleared.
struct BGSCombinedCellGeometryDB_CDXInfoKey_QCellXYInterior_Object
{
    uint64_t BGSCombinedCellGeometryDB_CDXInfoKey_QCellXYInterior() const;

    uint32_t value; // 0x00
};

uint64_t BGSCombinedCellGeometryDB_CDXInfoKey_QCellXYInterior_Object::BGSCombinedCellGeometryDB_CDXInfoKey_QCellXYInterior() const
{
    return value & 0xFFFFFF80u;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QCellXYInterior

// @f4 0x14036d2f0  bsresource/bsresourceentry.h:151
namespace ns_BSResource_Entry_QData_BGSCombinedCellGeometryDB {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSResource_Entry_QData_BGSCombinedCellGeometryDB(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_BSResource_Entry_QData_BGSCombinedCellGeometryDB

// @f4 0x14036d300  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:399
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QDir {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t ShiftRightQwordAt8By20(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[1]) >> 0x20;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QDir

// @f4 0x14036d310  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_Data {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_Data();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_Data()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_Data

// @f4 0x14036d320  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_ModelDB {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_ModelDB();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_ModelDB()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_ModelDB

// @f4 0x14036d330  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_CDXInfoKey {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_CDXInfoKey();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_CDXInfoKey()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_CDXInfoKey

// @f4 0x14036d340  shared/tesforms/world/TESObjectCELL.h:1503
namespace ns_TESObjectCELL_QExtra {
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
    void* unk48;
};

void* TESObjectCELL_QExtra(UnkObject* self) {
    return self->unk48;
}
}   // namespace ns_TESObjectCELL_QExtra

// @f4 0x14036d350  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:397
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QFile {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BGSCombinedCellGeometryDB_CDXInfoKey_QFile(Owner* p) { return p->value; }
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QFile

// @f4 0x14036d360  bssystem/BSTBTreeFile.h:241
namespace ns_BSBTreeFile_PageBasics_QFlagsAddr_BGSCombinedCellGeometryDB {
struct Obj { char m_pad[1]; };
Obj* BSBTreeFile_PageBasics_QFlagsAddr_BGSCombinedCellGeometryDB(Obj* apPage) { return (Obj*)(apPage + 0xffc); }
}   // namespace ns_BSBTreeFile_PageBasics_QFlagsAddr_BGSCombinedCellGeometryDB

// @f4 0x14036d370  bssystem/BSTBTreeFile.h:235
namespace ns_BSBTreeFile_PageBasics_QFlagsAddr_BGSCombinedCellGeometryDB_2 {
struct Obj { char m_pad[1]; };
Obj* BSBTreeFile_PageBasics_QFlagsAddr_BGSCombinedCellGeometryDB_2(Obj* apPage) { return (Obj*)(apPage + 0xffc); }
}   // namespace ns_BSBTreeFile_PageBasics_QFlagsAddr_BGSCombinedCellGeometryDB_2

// @f4 0x14036d380  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:360
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QFormID {
// src: REASONED returns the upper 32 bits of the referenced 64-bit value.
uint64_t GetUpperDword(const uint64_t* value) {
    return *value >> 32;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QFormID

// @f4 0x14036d390  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:378
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QHighMatch {
class NiObject {
public:
    bool BGSCombinedCellGeometryDB_CDXInfoKey_QHighMatch(const NiObject* other);

    void* vtable;
};

bool NiObject::BGSCombinedCellGeometryDB_CDXInfoKey_QHighMatch(const NiObject* aRhs)
{
    return vtable == aRhs->vtable;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_QHighMatch

// @f4 0x14036d3a0  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_BSResource_EntryDB {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;

bool BSTSingletonSDMBase_QInitialized_BSResource_EntryDB()
{
    return BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_BSResource_EntryDB

// @f4 0x14036d3b0  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_ModelDB {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

bool BSTSingletonSDMBase_QInitialized_ModelDB()
{
    return BSTSingletonSDMBase_pinstanceS_ModelDB != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_ModelDB

// @f4 0x14036d3c0  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_CDX {
extern void *BSTSingletonSDMBase_pinstanceS_CDX;

bool BSTSingletonSDMBase_QInitialized_CDX() { return BSTSingletonSDMBase_pinstanceS_CDX != nullptr; }
}   // namespace ns_BSTSingletonSDMBase_QInitialized_CDX

// @f4 0x14036d3d0  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_Unpacker {
extern void* BSTSingletonSDMBase_pinstanceS_Unpacker;

bool BSTSingletonSDMBase_QInitialized_Unpacker()
{
    return BSTSingletonSDMBase_pinstanceS_Unpacker != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_Unpacker

// @f4 0x14036d3e0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance {
namespace BSResource {
class ID {
public:
    ID(const char*) throw();
private:
    uint32_t hashParts[3];
};
}

namespace BSTextureDB {
class TextureIDs {
public:
    BSResource::ID dds, ddx, btx, empty;
};
}

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern volatile long BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_initBarrier;
extern unsigned BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_local_static_guard;
extern BSTextureDB::TextureIDs BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_instance;
extern const char str_empty[];
extern void atexit_BSTSingletonImplicit_instance_BSTextureDB();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" int atexit(void (*)());

template <>
// src: PC_PDB_2019 0x14036d3e0
BSTextureDB::TextureIDs& BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance()
{
    long state = BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_initBarrier;
    if (state != 2) {
        const long initializing = 1;
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_initBarrier, initializing, 0);
        if (state == initializing) {
            unsigned spins = 0;
            do {
                unsigned long delay;
                if (spins < 10000) {
                    ++spins;
                    delay = 0;
                } else {
                    delay = initializing;
                }
                Sleep(delay);
                state = BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_initBarrier;
            } while (state == initializing);
        }
    }

    const unsigned flags = BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_local_static_guard;
    BSTextureDB::TextureIDs& ids = BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_instance;
    if ((flags & 1) == 0) {
        BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_local_static_guard = flags | 1;
        new (&ids.dds) BSResource::ID(".dds");
        new (&ids.ddx) BSResource::ID(".ddx");
        new (&ids.btx) BSResource::ID(".btx");
        new (&ids.empty) BSResource::ID(str_empty);
        atexit(atexit_BSTSingletonImplicit_instance_BSTextureDB);
    }

    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_initBarrier = 2;
    }
    return ids;
}
}   // namespace ns_BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance

// @f4 0x14036d6e0  bssystem/BSTBTreeFile.h:362
namespace ns_BSBTreeFile_PageBasics_QPosForKey {
struct Key
{
    uint64_t high;
    uint64_t low;

    bool operator==(const Key& other) const
    {
        return (high == other.high) & (low == other.low);
    }

    bool operator<(const Key& other) const
    {
        return (high < other.high) | ((high == other.high) & (low < other.low));
    }
};

struct KeyPage
{
    Key keys[255];
    uint32_t parentPage;
    uint32_t previousPage;
    uint32_t nextPage;
    uint32_t count;
};

uint32_t BSBTreeFile_PageBasics_QPosForKey(const KeyPage* apNode, const Key& arKey)
{
    uint32_t lower = 0;
    uint32_t upper = apNode->count;
    if (lower < upper)
    {
        do
        {
            uint32_t middle = (upper + lower) >> 1;
            const Key& entry = apNode->keys[middle];
            if (arKey == entry)
                return middle;
            if (arKey < entry)
                upper = middle;
            else
                lower = middle + 1;
        }
        while (lower < upper);
        return upper;
    }
    return upper;
}
}   // namespace ns_BSBTreeFile_PageBasics_QPosForKey

// @f4 0x14036dbd0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:516
namespace ns_BGSCombinedCellGeometryDB_CDX_QueueTextures {
enum IO_TASK_PRIORITY {};
namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
  FileID() : uiFile(0), uiExt(0) {}
  FileID(unsigned, unsigned);
  FileID &operator=(const FileID &rhs) {
    const uint64_t key = rhs.Key();
    uiFile = unsigned(key);
    uiExt = unsigned(key >> 32);
    return *this;
  }
  uint64_t Key() const { return uiFile | (uint64_t(uiExt) << 32); }
};
struct ID : public FileID {
  unsigned uiDir;
  ID() : uiDir(0) {}
  ID(unsigned dir, unsigned file, unsigned ext)
      : FileID(file, ext), uiDir(dir) {}
  ID &operator=(const ID &rhs) {
    uiDir = rhs.uiDir;
    FileID::operator=(rhs);
    return *this;
  }
};

} // namespace BSResource
class QueuedFile {
public:
  virtual ~QueuedFile();
  unsigned char schedulingData[0x28];
  volatile long iRefCount;
  void QueueMe();
};
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {
public:
  unsigned char requestData[0xd0 - 0x38];
  void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  QueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
  void AddRequest(const BSResource::ID &, bool, bool, unsigned, bool, bool,
                  bool);
};
} // namespace BSTextureDB
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : m_pObject(0) {}
  ~BSTSmartPointer() {
    if (m_pObject && !_InterlockedDecrement(&m_pObject->iRefCount))
      delete m_pObject;
  }
  BSTSmartPointer &operator=(T *rhs) {
    if (rhs != m_pObject) {
      T *old = m_pObject;
      if (rhs)
        _InterlockedIncrement(&rhs->iRefCount);
      m_pObject = rhs;
      if (old && !_InterlockedDecrement(&old->iRefCount))
        delete old;
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};
template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(QueuedFile *parent, IO_TASK_PRIORITY priority)
      : pParent(parent), ePriority(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.m_pObject)
      spCollection.m_pObject->QueueMe();
  }
  const BSTSmartPointer<T> &operator->() {
    if (!spCollection.m_pObject)
      spCollection = new T(ePriority, pParent);
    return spCollection;
  }
  BSTSmartPointer<T> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};
namespace BSTextureDB {
struct TextureIDs {
  BSResource::FileID id;
};
} // namespace BSTextureDB
extern BSTextureDB::TextureIDs &BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance();
extern unsigned BSMaterialDB_MaterialIDBGSM_uiExt, BSMaterialDB_MaterialIDBGEM_uiExt, BSModelDB_NifExt_uiExt, BSStaticTriShapeDB_ExtC_uiExt,
    BSPrecomputedVisibility_BSVisDB_VisID_uiExt;
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
  uint64_t HighBits, LowBits;
  CDXInfoKey() : HighBits(0), LowBits(0) {}
  CDXInfoKey(const CDXInfoKey &cell, int type)
      : HighBits((cell.HighBits & ~uint64_t(127)) | type), LowBits(0) {}
  static unsigned TypeToExt(unsigned type) {
    unsigned ext = 0;
    switch (type) {
    case 3:
    case 4:
      ext = BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance().id.uiExt;
      break;
    case 1:
      ext = BSMaterialDB_MaterialIDBGSM_uiExt;
      break;
    case 2:
      ext = BSMaterialDB_MaterialIDBGEM_uiExt;
      break;
    case 5:
      ext = BSModelDB_NifExt_uiExt;
      break;
    case 0:
      ext = BSStaticTriShapeDB_ExtC_uiExt;
      break;
    case 7:
      ext = BSPrecomputedVisibility_BSVisDB_VisID_uiExt;
      break;
    }
    return ext;
  }
  void GetResourceID(BSResource::ID &id) {
    unsigned ext = TypeToExt(unsigned(HighBits & 127));
    const uint64_t file = LowBits;
    id = BSResource::ID(unsigned(file >> 32), unsigned(file), ext);
  }
};
} // namespace BGSCombinedCellGeometryDB
namespace BSBTreeFile {
template <class KEY, unsigned PAGE_SIZE> struct PageBasics {
  enum { LEAF = 0x80000000, MAX_KEYS = (PAGE_SIZE - 4) / (sizeof(KEY) + 8) };
  struct InteriorNode {
    KEY Keys[MAX_KEYS];
    unsigned __int64 Children[MAX_KEYS + 1];
    unsigned char pad[PAGE_SIZE - 4 - MAX_KEYS * (sizeof(KEY) + 8) - 8];
    unsigned uiCount;
  };
};

template <class T, class KEY, unsigned PAGE_SIZE>
struct PGFSEDL : PageBasics<KEY, PAGE_SIZE> {
  enum { MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(T) };

  struct LeafNode {
    T Entries[MAX_ENTRIES];
    unsigned char pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(T)];
    unsigned uiCount;
  };
  static bool Search(const LeafNode *leaf, const KEY &key, unsigned &position) {
    unsigned count = leaf->uiCount & 0x7fffffff;
    unsigned lo = 0, hi = count;
    while (lo < hi) {
      unsigned mid = (lo + hi) >> 1;
      const KEY &entry = leaf->Entries[mid];
      if ((key.HighBits > entry.HighBits) |
          ((key.HighBits == entry.HighBits) & (key.LowBits > entry.LowBits)))
        lo = mid + 1;
      else
        hi = mid;
    }
    position = hi;
    return hi < count && ((leaf->Entries[hi].HighBits == key.HighBits) &
                          (leaf->Entries[hi].LowBits == key.LowBits));
  }
};

template <class PAGER, class IMPL, unsigned MAX_DEPTH>
class BPTree : public IMPL {
public:
  typedef typename IMPL::InteriorNode InteriorNode;
  typedef typename IMPL::LeafNode LeafNode;
  struct PagePtr {
    void *pPage;
    unsigned __int64 uiIndex;
  };
  struct Cursor {
    PagePtr Pages[MAX_DEPTH];
    unsigned Positions[MAX_DEPTH];
    unsigned uiDepth;
  };

  static InteriorNode *AsInterior(void *apPage) {
    InteriorNode *pNode = static_cast<InteriorNode *>(apPage);
    return (pNode->uiCount & IMPL::LEAF) ? 0 : pNode;
  }
  bool CursorGoto(Cursor &cursor,
                  const BGSCombinedCellGeometryDB::CDXInfoKey &key) const {
    bool found = false;
    if (cursor.Pages[0].pPage != pRoot) {
      cursor.Pages[0].pPage = pRoot;
      cursor.Pages[0].uiIndex = uiRootPageIndex;
    }
    unsigned depth = 0;
    do {
      unsigned level = depth++;
      void *page = cursor.Pages[level].pPage;
      InteriorNode *node = AsInterior(page);
      if (node) {
        unsigned begin = 0, end = node->uiCount;
        while (begin < end) {
          unsigned mid = (end + begin) >> 1;
          const BGSCombinedCellGeometryDB::CDXInfoKey &entry = node->Keys[mid];
          bool sameHigh = key.HighBits == entry.HighBits;
          if (sameHigh & (key.LowBits == entry.LowBits)) {
            end = mid;
            break;
          }
          if ((sameHigh & (key.LowBits < entry.LowBits)) |
              (key.HighBits < entry.HighBits))
            end = mid;
          else
            begin = mid + 1;
        }
        cursor.Positions[level] = end;
        if (cursor.Pages[depth].uiIndex != node->Children[end]) {
          cursor.Pages[depth].pPage =
              reinterpret_cast<void *>(node->Children[end]);
          cursor.Pages[depth].uiIndex = node->Children[end];
        }
      } else {
        found = IMPL::Search(static_cast<LeafNode *>(page), key,
                             cursor.Positions[level]);
      }
    } while (depth < uiDepth);
    cursor.uiDepth = depth;
    return found;
  }
  bool CursorNext(Cursor &arCursor,
                  BGSCombinedCellGeometryDB::CDXInfoKey &arEntry) const;

  PAGER *pFPol;
  void *pRoot;
  unsigned __int64 uiRootPageIndex;
  unsigned uiActive;
  unsigned uiDepth;
};

} // namespace BSBTreeFile
namespace BGSCombinedCellGeometryDB {
class CDX {
public:
  class Pager;
  typedef BSBTreeFile::BPTree<
      Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3>
      Tree;
  unsigned char registryState[0xc];
  unsigned RWLock[2];
  unsigned char Pg;
  Tree Tr;
  void QueueTextures(Tree::Cursor &, const CDXInfoKey &, unsigned,
                     IO_TASK_PRIORITY, QueuedFile *) throw();
};

// src: PC_PDB_2019 0x14036dbd0
void CDX::QueueTextures(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey,
                        unsigned aLoadLevel, IO_TASK_PRIORITY aePriority,
                        QueuedFile *apParent) throw() {
  CDXInfoKey workingKey;
  BSResource::ID workingID;
  BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> task(apParent,
                                                                  aePriority);
  {
    enum TextureType { FirstTexture = 3, LastTexture = 4 };
    for (TextureType type = FirstTexture; unsigned(type) <= LastTexture;
         type = TextureType(type + 1)) {
      const CDXInfoKey startKey(aCellKey, type);

      bool isSRGB = type == LastTexture;
      Tr.CursorGoto(aCursor, startKey);
      while (Tr.CursorNext(aCursor, workingKey) &&
             workingKey.HighBits == startKey.HighBits) {
        workingKey.GetResourceID(workingID);
        task->AddRequest(workingID, false, false, aLoadLevel, false, isSRGB,
                         true);
      }
    }
  }
}
} // namespace BGSCombinedCellGeometryDB
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_QueueTextures

// @f4 0x14036de30  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSCombinedCellGeometryDB {
struct RefObj {
    virtual void Destroy(int flag);
    uint8_t pad8[0x28];
    long refs;
};

struct CArgs {
    uint8_t handleInfo[0x10];
    RefObj* obj;
    void* name;
};

struct Entry {
    uint8_t pad0[0xc];
    uint32_t flags;
};

bool BSResource_EntryDBBase_LoadEntryFromQueue_BGSCombinedCellGeometryDB(void* db, Entry* apEntry, CArgs* cargs, bool flag);
void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_2(void* dst, const void* src);
bool BSResource_EntryDBBase_PopIfSameOrBetter_ModelDB(void* db, unsigned int priority, bool flag);
bool BSResource_Streamer_Request_BGSCombinedCellGeometryDB(void* streamer, Entry* apEntry, unsigned int priority, const CArgs* cargs);
void* BSFixedString_ctor_char(void* dst, const char* str);
void BSFixedString_ctor_2(void* dst, const void* src);
void BSFixedString_dtor(void* str);

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t EStreamer;

    uint32_t QueueToStreamer(const char* apNameText, Entry* apEntry, unsigned int aPriority, const void* arUserArgs);
};

uint32_t EntryDBBase::QueueToStreamer(const char* apNameText, Entry* apEntry, unsigned int aPriority, const void* arUserArgs)
{
    void* tmpName;
    CArgs cargs;
    void* pName = BSFixedString_ctor_char(&tmpName, apNameText);
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_2(&cargs, arUserArgs);
    BSFixedString_ctor_2(&cargs.name, pName);
    BSFixedString_dtor(&tmpName);

    unsigned int popPriority = (aPriority != 0) ? (aPriority - 1) : 0;
    uint32_t result = 6;
    while (!BSResource_Streamer_Request_BGSCombinedCellGeometryDB(&EStreamer, apEntry, aPriority, &cargs)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_ModelDB(this, popPriority, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue_BGSCombinedCellGeometryDB(this, apEntry, &cargs, false);
            result = ((apEntry->flags & 0x70000000) != 0x30000000);
            break;
        }
    }

    BSFixedString_dtor(&cargs.name);
    RefObj* obj = cargs.obj;
    if (obj) {
        long n = _InterlockedDecrement(&obj->refs);
        if (n == 0) {
            obj->Destroy(1);
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSCombinedCellGeometryDB

// @f4 0x14036e290  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_NiPointer_NiNode {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_NiPointer_NiNode_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_NiPointer_NiNode(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                BSTScatterTableKernel_SetAt_NiPointer_NiNode_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiPointer_NiNode
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14036e3a0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSFadeNode {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSFadeNode(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFadeNode
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14036e4d0  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_Data {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<
//     BGSCombinedCellGeometryDB::DBTraits,
//     BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::Release
// src: PC_PDB_2019 0x14036e4d0
//
// Pushes an entry onto the tail of the release queue: the bucket is chosen by the current
// queue count, so the queue keeps filling in a ring. Each bucket is 24 bytes and the queue
// holds 128 of them, with the live count immediately after the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_Data(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];        // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x880];
    EntryBucketQueue ReleaseQueue;      // +0x0880

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    BSResource_EntryQueue_Push_Data(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_Release_Data

// @f4 0x14036e520  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_BSPrecomputedVisibility {
struct Entry_VisDB; // src: PDB 1.10.155

struct BucketEntry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct ReleaseQueue {
    BucketEntry Buckets[32]; // 32 buckets, 24 bytes each (0x300 total)
    volatile unsigned int uiStep; // src: PDB 1.10.155, offset 0x300 within ReleaseQueue
};

struct EntryDBBase_VisDB { // src: PDB 1.10.155
    char pad_0000[0x2600];
    ReleaseQueue ReleaseQueue;
};

extern "C" {
char BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry_VisDB* apEntry); // src: PDB 1.10.155 (ReleaseEntryAction)
void BSResource_EntryQueue_Push_BSPrecomputedVisibility(void* pBucket, Entry_VisDB* apEntry); // src: PDB 1.10.155 (EntryQueue::Push)
}

void BSResource_EntryDBBase_Release_BSPrecomputedVisibility(EntryDBBase_VisDB* thisPtr, Entry_VisDB* apEntry) // src: PDB 1.10.155 (Release)
{
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        ReleaseQueue* pQueue = &thisPtr->ReleaseQueue;
        unsigned int uiIndex = pQueue->uiStep + 31;
        uiIndex &= 31;
        BSResource_EntryQueue_Push_BSPrecomputedVisibility(&pQueue->Buckets[uiIndex], apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_Release_BSPrecomputedVisibility

// @f4 0x14036e5b0  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_Data {
// addr: 0x14036e5b0
// src: reasoned

struct Entry {
    uint8_t pad[0x30];
};

struct EntryQueue {
    uint8_t pad[0x18];
};

struct LocalDB {
    uint8_t pad0[0x980];
    EntryQueue queues[128];
    uint32_t counter;
};

extern LocalDB* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry* pEntry);
void BSResource_EntryQueue_Push_Data(EntryQueue* queue, Entry* pEntry);

void BSResource_RHandleType_Release_BGSCombinedCellGeometryDB(Entry* apEntry)
{
    if (apEntry) {
        LocalDB* db = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            uint32_t idx = db->counter + 0x7f;
            idx = ((idx & 0x7f) ? idx : idx) & 0x7f;
            BSResource_EntryQueue_Push_Data(&db->queues[idx], apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_Data

// @f4 0x14036e610  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_BSPrecomputedVisibility {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSPrecomputedVisibility(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSPrecomputedVisibility(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[1248];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BSVisDB;

// src: PC_PDB_2019 0x14036e610
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BSVisDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BSPrecomputedVisibility

// @f4 0x14036e840  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1979
namespace ns_BGSCombinedCellGeometryDB_Unpacker_ReleaseUpdate {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);

struct CritSecGuard
{
    CRITICAL_SECTION_X* cs;
    CritSecGuard(CRITICAL_SECTION_X* c) : cs(c) { EnterCriticalSection(cs); }
    ~CritSecGuard() { if (cs) LeaveCriticalSection(cs); }
};

struct Pool
{
    unsigned char pad0[0x60580];
    void* hSemaphore;
    unsigned char pad1[0x60590 - 0x60588];
    void* hResetEvent;
    void* hEvent;
    CRITICAL_SECTION_X lock;
    void* pad2;
    volatile long count;
    unsigned char flag;

};

void BGSCombinedCellGeometryDB_Unpacker_ReleaseUpdate(Pool* self)
{
    if (_InterlockedDecrement(&self->count) == 0)
    {
        CritSecGuard guard(&self->lock);
        ResetEvent(self->hResetEvent);
        self->flag = 0;
        SetEvent(self->hEvent);
        ReleaseSemaphore(self->hSemaphore, 1, 0);
    }
    else
    {
        WaitForSingleObjectEx(self->hEvent, 0xFFFFFFFF, 0);
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_ReleaseUpdate

// @f4 0x14036e8d0  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_Data {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_LeftRight(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_RightLeft(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* pparent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_LeftRight(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BGSCombinedCellGeometryDB_Data_2_RightLeft(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_Data

// @f4 0x14036ea70  bsresource/bsresourceentrycache.h:725
namespace ns_BSResource_REntryCache_Remove_BGSCombinedCellGeometryDB {
// addr: 0x14036ea70
// src: PC_PDB_2019 0x14036ea70
// src: public symbol name, PC_PDB_2019 0x14036ea70

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct LocalID;
struct Entry;

extern Entry BSResource_REntryCache_deadbeef_ModelDB;

// BSSafeSleep
struct SafeSleep
{
    SafeSleep() : uiCount(0) {}

    void Wait()
    {
        if (uiCount < 10000)
        {
            ++uiCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

// BSTAtomicValue
template <class T>
struct AtomicValue
{
    T CompareExchange(T aOld, T aNew) { return _InterlockedCompareExchange((long*)&value, (long)aNew, (long)aOld); }
    T Exchange(T aNew) { return _InterlockedExchange((long*)&value, (long)aNew); }

    T value;
};

// BSResource::REntryCache
class LocalREntryCache
{
public:
    void BSResource_REntryCache_Remove_BGSCombinedCellGeometryDB(Entry* apEntry);

private:
    void BSResource_REntryCache_RemoveTombstones_ModelDB();
    Entry** BSResource_REntryCache_Search_ModelDB(const LocalID& aId, const Entry* const apTombstone) const;

    AtomicValue<volatile uint32_t> Lock;     // 0x00
    Entry** pTable;       // 0x08
    uint32_t TableSize;             // 0x10
    uint32_t TombstoneCount;        // 0x14
    uint32_t Active;                // 0x18
    uint32_t MaxActive;             // 0x1c
    uint32_t Misses;                // 0x20
};

void LocalREntryCache::BSResource_REntryCache_Remove_BGSCombinedCellGeometryDB(Entry* apEntryArg)
{
    Entry* apEntry = apEntryArg;
    SafeSleep sleeper;
    while (Lock.CompareExchange(0, 0x80000000) != 0)
        sleeper.Wait();
    _mm_mfence();

    Entry** ppSlot = BSResource_REntryCache_Search_ModelDB(*(const LocalID*)apEntry, &BSResource_REntryCache_deadbeef_ModelDB);
    if (ppSlot && apEntry == *ppSlot)
    {
        *ppSlot = &BSResource_REntryCache_deadbeef_ModelDB;
        ++TombstoneCount;
        --Active;
        if (TableSize > 32 && TombstoneCount > TableSize / 2)
            BSResource_REntryCache_RemoveTombstones_ModelDB();
    }

    _mm_mfence();
    Lock.Exchange(0);
}
}   // namespace ns_BSResource_REntryCache_Remove_BGSCombinedCellGeometryDB

// @f4 0x14036eb40  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_Data {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_Data(List* list, bool abFreeMemory)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Data

// @f4 0x14036ebc0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_ModelDB {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_ModelDB(List* list, bool abFreeMemory)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ModelDB

// @f4 0x14036ec40  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_CDXInfoKey {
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

void BSTObjectArena_RemoveHeadPage_CDXInfoKey(Object* object, bool abFreeMemory)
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CDXInfoKey

// @f4 0x14036ecc0  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_Data {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_Data(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_Data;

struct Entry {
    uint32_t hash;
};

struct Table {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t unk00;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_Data(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void Table::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_Data) {
                Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = queue.Begin();
        Iter end = queue.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_Data

// @f4 0x14036ef30  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_ModelDB {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_ModelDB(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_ModelDB;

struct Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t unk00;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_ModelDB(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_ModelDB) {
                Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = queue.Begin();
        Iter end = queue.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_ModelDB

// @f4 0x14036f1c0  bsresource/bsresourceentry.h:207
namespace ns_BSResource_Entry_ReplicateIfAvailable_BGSCombinedCellGeometryDB {
class NiTexture;

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture* BSResource_Entry_ReplicateIfAvailable_BGSCombinedCellGeometryDB();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x14036f1c0
EntryTexture* EntryTexture::BSResource_Entry_ReplicateIfAvailable_BGSCombinedCellGeometryDB()
{
    EntryTexture* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailable_BGSCombinedCellGeometryDB

// @f4 0x14036f210  bsresource/bsresourceentry.h:223
namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_BGSCombinedCellGeometryDB {
namespace BGSCombinedCellGeometryDB {
    class Data;
    struct DBTraits;
}

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x14036f210
template <>
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>*
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_BGSCombinedCellGeometryDB

// @f4 0x14036f260  bsresource/BSResourceEntryDB.h:1429
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Request {
struct Inner { char data[8]; };

int BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_char(Inner* self, void* unused, void* a, void* b, bool flag, int count, void* extra);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

struct Owner
{
    char pad[0x100];
    Inner inner;

    int BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Request(void* a, void* b, bool flag, int count, void* extra);
};

int Owner::BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Request(void* arNameID, void* arResult, bool abCreateIfNotExist, int aPriority, void* aArgs)
{
    int result = BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_char(&inner, 0, arNameID, arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_Request

// @f4 0x14036f2b0  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_char {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_ModelDB_StorageType(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_34deed59(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_ModelDB(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_ModelDB(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BGSCombinedCellGeometryDB(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_ModelDB();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_char(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_ModelDB_StorageType(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_ModelDB);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_ModelDB(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_34deed59(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return ::BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_ModelDB(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_BGSCombinedCellGeometryDB(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_char

// @f4 0x14036f3b0  bsresource/BSResourceEntryDB.h:1001
namespace ns_BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_ID {
void BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_char(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_ID(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned int aPriority, unsigned __int64 arUserArgs)
{
	BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_char(auiArg0, 0, arNameID, arResult, (unsigned char)abCreateIfNotExist, (unsigned int)aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSCombinedCellGeometryDB_ModelDB_ID

// @f4 0x14036f3e0  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_BGSCombinedCellGeometryDB {
extern "C" void BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_2(void* dst, const void* src);
extern "C" void BSFixedString_ctor_2(void* dst, const void* src);

namespace LocalSr {

struct StreamVtbl {
    uint64_t f00[3];
    uint64_t (*GetHash)(void* self);
};
struct Stream {
    StreamVtbl* vtbl;
};
struct Entry {
    uint64_t f00[2];
    Stream* f10;
};
struct Req {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    Entry* f38;
};
struct NameArg { uint64_t f00[3]; uint64_t f18; };
struct Slot {
    uint64_t f00[3];
    uint64_t f18;
    Slot(const NameArg& n) { BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_ctor_2(this, &n); BSFixedString_ctor_2(&f18, &n.f18); }
};

} // namespace LocalSr

extern "C" LocalSr::Req* BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(void* pool);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(void* q, LocalSr::Req* req);

namespace LocalSr {

struct Streamer {
    uint64_t fHead[8192];
    Req reqs[4096];
    uint64_t fSched[8256];
    uint64_t fAlloc[8256];
    Slot slots[4096];
    uint64_t fSeqGap[16];
    volatile long seqCounter;

    Req* AllocReq() { return BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(fAlloc); }
    void Schedule(Req* r) { BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(fSched, r); }
};

} // namespace LocalSr

extern "C" bool BSResource_Streamer_Request_BGSCombinedCellGeometryDB(LocalSr::Streamer* self, LocalSr::Entry* apEntry, uint32_t aPriority, const LocalSr::NameArg* arArgs) {
    using namespace LocalSr;
    Req* req = self->AllocReq();
    if (!req) {
        return false;
    }
    uint32_t idx = static_cast<uint32_t>(req - self->reqs);
    Slot* slot = &self->slots[idx];
    if (slot) {
        ::new (slot) Slot(*arArgs);
    }
    uint32_t seq = static_cast<uint32_t>(_InterlockedIncrement(&self->seqCounter));
    uint64_t hash = apEntry->f10 ? apEntry->f10->vtbl->GetHash(apEntry->f10) : 0;
    req->f38 = apEntry;
    req->f30 = 0;
    req->f00 = (static_cast<uint64_t>(aPriority) << 32) | (hash >> 32);
    req->f08 = (hash << 32) | seq;
    self->Schedule(req);
    return true;
}
}   // namespace ns_BSResource_Streamer_Request_BGSCombinedCellGeometryDB

// @f4 0x14036f4e0  bsresource/BSResourceEntryDB.h:696
namespace ns_BSResource_EntryDBBase_RequestEntry_BGSCombinedCellGeometryDB {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_ModelDB(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_BGSCombinedCellGeometryDB(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_BGSCombinedCellGeometryDB(void* object, void* apNameText, uint64_t apEntry, void* arResult, int aPriority, void* arUserArgs) {
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, apEntry, &eaction, aPriority);
    BSResource_RHandleType_operator_assign_ModelDB(arResult, apEntry);
    if (eaction == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_BGSCombinedCellGeometryDB(object, apNameText, apEntry, aPriority, arUserArgs);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_BGSCombinedCellGeometryDB

// @f4 0x14036f570  bsresource/BSResourceEntryDB.h:1483
namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_RequestUserCreate {
// BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_RequestUserCreate: finds the object for a key in the owner's table (BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data with the matcher BSResource_REntryCache_NoOpFunctor_Data) and
// hands it to the given holder (BSResource_RHandleType_operator_assign_Data); when the holder already holds that object it is cleared first. Returns
// BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB's answer for the object, or 8 when there is none. The owner, its table, the holder and the object are
// private stand-ins in own words.

struct FoundObject;
struct ObjectTable;

typedef void (*Matcher)(void* item);

void BSResource_REntryCache_NoOpFunctor_Data(void* item);   // the matcher
FoundObject* BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(ObjectTable* table, void* key, Matcher matcher);
uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(FoundObject* object);

struct ObjectHolder
{
    void BSResource_RHandleType_operator_assign_Data(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct ObjectTable
{
    uint8_t unknown000[0x8];
};

struct TableOwner
{
    uint32_t BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_RequestUserCreate(void* key, ObjectHolder& holder);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

uint32_t TableOwner::BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_RequestUserCreate(void* arID, ObjectHolder& arResult)
{
    uint32_t result = 8;
    FoundObject* found = BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(&table, arID, BSResource_REntryCache_NoOpFunctor_Data);
    if (found)
    {
        if (arResult.object == found)
            arResult.BSResource_RHandleType_operator_assign_Data(0);
        result = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(found);
    }
    arResult.BSResource_RHandleType_operator_assign_Data(found);
    return result;
}
}   // namespace ns_BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_RequestUserCreate

// @f4 0x14036f5e0  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_Data {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace CombinedCellGeometryStreaming {

enum { RequestCapacity = 2, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_Data;
extern StreamRequest* BSTIntrusiveRBTree_Search_Data(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_Data(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_Data(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_Data(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_Data(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    __declspec(align(128)) StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    __declspec(align(128)) BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_Data);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_Data(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSCombinedCellGeometryDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_Data(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_Data(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_Data(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_Data(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_Data(queue, &discard.head);
}

} // namespace CombinedCellGeometryStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_Data

// @f4 0x14036f9c0  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_ModelDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType; }; } }
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template<class Payload, class Args> class Entry;
template<class T, class DB> class RHandleType;
template<class Handle, unsigned Capacity> class Streamer;
typedef EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> ModelDBType;
typedef EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, ModelDBType>::CArgs ModelArgs;
typedef RHandleType<Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, ModelArgs>, ModelDBType> ModelHandle;
typedef Streamer<ModelHandle, 4096> ModelStreamer;


enum { RequestCapacity = 4096, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};

extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_ModelDB;
extern StreamRequest* BSTIntrusiveRBTree_Search_ModelDB(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_ModelDB(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_ModelDB(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_ModelDB(ModelStreamer*, StreamRequest**);

template<> class Streamer<ModelHandle, 4096> {
public:
    void Reschedule(unsigned aOld, unsigned aNew);
    StreamRequest* pTableA[TableCapacity];
    struct {
        StreamRequest requestPool[RequestCapacity];
        IncomingQueue incoming, freeRequests;
    } Queue;
    unsigned char CArgsA[RequestCapacity][32];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    unsigned IDGen;
    StreamRequest *pRoot, *pLowest, *pTombstone;
    unsigned TableActive;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_ModelDB);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(pLowest)) {
            pLowest = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_ModelDB(&pRoot, item, &result);
    }
    void retire(StreamRequest* item, RequestList& pdead) {
        StreamRequest* const& tombstone = pTombstone;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = pdead.head;
        item->slot = 0;
        --TableActive;
        pdead.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!pTableA[probe] || pTableA[probe] == pTombstone) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &pTableA[slot];
        *item->slot = item;
        ++TableActive;
    }
};

// src: PC_PDB_2019 0x14036f9c0
void ModelStreamer::Reschedule(unsigned aOld, unsigned aNew) {
    RequestList pdead;
    {
        QueueGuard guard(SchedProtect);
        RescheduleSearchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequestKey keyAtNewPriority(&RescheduleSearchRequest);
        StreamRequest* item = BSTIntrusiveRBTree_Search_ModelDB(pRoot, keyAtNewPriority);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == pLowest) {
                pLowest = next;
            }
            BSTIntrusiveRBTree_Remove_ModelDB(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                retire(item, pdead);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_4096(&Queue.incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                insert(entry);
                indexRequest(entry);
            } else {
                pdead.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_ModelDB(this, &pdead.head);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_Reschedule_ModelDB

// @f4 0x14036fdb0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_Data {
// One 0x408-byte pool block: 0x400 bytes of payload followed by the next link.  src: reasoned name
struct Chunk {
    char payload[0x400];
    Chunk* next;  // 0x400
};

// A bump allocator over a chain of pool blocks.  src: reasoned name
struct ChunkPool {
    void* allocator;    // 0x00
    char pad08[8];
    Chunk** tail;       // 0x10
    Chunk* block;       // 0x18
    Chunk* freeBlocks;  // 0x20
    char* bump;         // 0x28
    Chunk* first;       // 0x30
    uint32_t count;     // 0x38
};

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* owner, uint32_t size);

// Returns the next 8-byte slot, adding a pool block when the current one is exhausted.  src: reasoned name
void* ChunkPool_Allocate(ChunkPool* self)
{
    if (self->block == NULL || self->bump == (char*)self->block + 0x400) {
        Chunk* chunk = self->freeBlocks;
        if (chunk != NULL)
            self->freeBlocks = chunk->next;
        else
            chunk = (Chunk*)BSTObjectArenaScrapAlloc_Allocate(self, 0x408);

        if (chunk != NULL) {
            chunk->next = NULL;
            *self->tail = chunk;
            self->tail = &chunk->next;
        }
        self->block = chunk;
        self->bump = (char*)chunk;
        if (self->first == NULL)
            self->first = chunk;
    }

    void** slot = (void**)self->bump;
    ++self->count;
    self->bump = (char*)(slot + 1);
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_Data

// @f4 0x14036fe40  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_ModelDB {
struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_ModelDB(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_ModelDB

// @f4 0x14036fed0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_CDXInfoKey {
struct BlockAllocator;
typedef std::aligned_storage<24, 8>::type PoolSlot;

struct PoolBlock
{
    static const size_t slotCapacity = 32;
    PoolSlot slots[slotCapacity];
    PoolBlock* next;
};

struct SlotPool
{
    BlockAllocator* allocator;
    PoolBlock* firstBlock;
    PoolBlock** appendLink;
    PoolBlock* currentBlock;
    PoolBlock* freeBlocks;
    PoolSlot* nextSlot;
    PoolSlot* firstSlot;
    uint32_t slotCount;
};

PoolBlock* BSTObjectArenaScrapAlloc_Allocate(SlotPool* pool, uint32_t size);

PoolSlot* BSTObjectArena_Reserve_CDXInfoKey(SlotPool* pool)
{
    if (!pool->currentBlock || pool->nextSlot == pool->currentBlock->slots + PoolBlock::slotCapacity)
    {
        PoolBlock* block = pool->freeBlocks;
        if (block)
        {
            pool->freeBlocks = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }

        if (block)
        {
            block->next = 0;
            *pool->appendLink = block;
            pool->appendLink = &block->next;
        }

        pool->currentBlock = block;
        pool->nextSlot = block ? block->slots : 0;
        if (!pool->firstSlot)
            pool->firstSlot = pool->nextSlot;
    }

    PoolSlot* slot = pool->nextSlot;
    ++pool->slotCount;
    pool->nextSlot = reinterpret_cast<PoolSlot*>(reinterpret_cast<uintptr_t>(slot) + sizeof(PoolSlot));
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_CDXInfoKey

// @f4 0x14036ffa0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1657
namespace ns_BGSCombinedCellGeometryDB_PreloadTask_Run {
// src: PC_PDB_2019 0x14036ffa0

extern "C" void BGSCombinedCellGeometryDB_CDX_BatchRequest(void* cdx, const void* key, uint32_t priority, void* task);
extern "C" void QueuedFile_QueueMe(void* file);
extern "C" void* BSTSingletonSDMBase_pinstanceS_CDX;

struct CDXInfoKey {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct QueuedFile {
    void** vtable;
    char pad[0x28];
    std::atomic<long> refCount;
};

bool BGSCombinedCellGeometryDB_PreloadTask_Run(char* self)
{
    CDXInfoKey req = {};
    char* q = self + 0x80;

    while (true)
    {
        void** vt = *(void***)q;
        bool more = ((bool(*)(void*, CDXInfoKey*))vt[4])(q, &req);
        if (!more) break;

        BGSCombinedCellGeometryDB_CDX_BatchRequest(BSTSingletonSDMBase_pinstanceS_CDX, &req, *(uint8_t*)(req.c + 0xf), (void*)req.c);
        QueuedFile_QueueMe((void*)req.c);
    }

    QueuedFile* file = (QueuedFile*)req.c;
    if (file == nullptr) return false;

    long prev = file->refCount.fetch_sub(1) - 1;
    if (prev == 0)
    {
        void** vt = file->vtable;
        ((void(*)(QueuedFile*, int))vt[0])(file, 1);
    }
    return false;
}
}   // namespace ns_BGSCombinedCellGeometryDB_PreloadTask_Run

// @f4 0x140370030  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_Data {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_Data;

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_Data(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x708];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_Data);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_Data(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_Data(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_Data(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_Data

// @f4 0x1403700c0  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_Data {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_Data;
extern "C" void BSTIntrusiveRBTree_Insert_Data(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x708];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x708)
void SpliceListToTree(Owner* owner, TreeNode** listHead) {
    TreeNode* node = *listHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_Data);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_Data(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_Data

// @f4 0x140370180  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_ModelDB {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_ModelDB;
extern "C" void BSTIntrusiveRBTree_Insert_ModelDB(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x90488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x90488)
void SpliceListToTree(Owner* owner, TreeNode** listHead) {
    TreeNode* node = *listHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_ModelDB);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_ModelDB(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_ModelDB

// @f4 0x140370240  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_Data {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_Data;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_Data(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_Data);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_Data);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_Data

// @f4 0x140370370  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_ModelDB {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_ModelDB;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_ModelDB(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_ModelDB);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_ModelDB);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_ModelDB

// @f4 0x1403704a0  bssystem/BSTBTreeFile.h:1770
namespace ns_BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB {
struct SortKey
{
    uint64_t primary;
    uint64_t secondary;

    bool GreaterThan(const SortKey& other) const
    {
        const bool greaterSecondary = secondary > other.secondary;
        const bool equalPrimary = primary == other.primary;
        const bool greaterPrimary = primary > other.primary;
        return (greaterSecondary & equalPrimary) | greaterPrimary;
    }

    bool Equals(const SortKey& other) const
    {
        const bool equalSecondary = secondary == other.secondary;
        const bool equalPrimary = primary == other.primary;
        return equalSecondary & equalPrimary;
    }
};

struct SortedKeyTable
{
    SortKey entries[255];
    uint32_t parentPage;
    uint32_t previousPage;
    uint32_t nextPage;
    uint32_t countAndFlags;

    uint32_t LowerBound(const SortKey& key, uint32_t count) const;
    bool BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB(const SortKey& key, uint32_t& position) const;
};

inline uint32_t SortedKeyTable::LowerBound(const SortKey& key, uint32_t count) const
{
    uint32_t lower = 0;
    uint32_t upper = count;
    if (lower < upper)
    {
        do
        {
            const uint32_t middle = (lower + upper) / 2;
            if (!key.GreaterThan(entries[middle]))
                upper = middle;
            else
                lower = middle + 1;
        } while (lower < upper);
    }

    return upper;
}

bool SortedKeyTable::BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB(const SortKey& arKey, uint32_t& aruiPos) const
{
    const uint32_t count = countAndFlags & 0x7fffffffu;
    const uint32_t upper = LowerBound(arKey, count);
    aruiPos = upper;
    if (upper < count && entries[upper].Equals(arKey))
        return true;
    return false;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB

// @f4 0x140370560  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_Data {
namespace BGSCombinedCellGeometryDB
{
    struct Data;
    struct DBTraits;
}

namespace BSResource
{
    // A lookup key: two words compared as one 64-bit value plus a third word compared on its own.
    struct ID
    {
        uint32_t id;
        uint32_t group;
        uint32_t variant;

        uint64_t GroupAndId() const
        {
            return (static_cast<uint64_t>(group) << 32) | id;
        }

        bool operator==(const ID& other) const
        {
            return (GroupAndId() == other.GroupAndId()) & (variant == other.variant);
        }
    };

    struct DAP;

    template <class TDB>
    struct EntryDB;

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class TData, class TArgs>
    struct Entry : public ID
    {
    };

    template <class TData, class TArgs, class TPolicy, int N>
    struct EntryCacheTraits
    {
    };

    template <class TTraits>
    struct REntryCache;

    typedef EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> > CellGeometryDBTraits;
    typedef Entry<BGSCombinedCellGeometryDB::Data*, CellGeometryDBTraits::CArgs> CellGeometryEntry;

    // An open-addressed table of entries: the bucket array, its power-of-two capacity and an entry count.
    // An empty bucket holds null; a removed entry is left behind as the tombstone the caller passes in.
    template <>
    struct REntryCache<EntryCacheTraits<BGSCombinedCellGeometryDB::Data*, CellGeometryDBTraits::CArgs, DAP, 64> >
    {
        uint64_t entryCount;
        CellGeometryEntry** buckets;
        uint32_t capacity;

    private:
        CellGeometryEntry** Search(const ID& arID, CellGeometryEntry* const apTombstone) const;
    };
}

typedef BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data*, BSResource::CellGeometryDBTraits::CArgs, BSResource::DAP, 64> > CellGeometryCache;

// src: PC_PDB_2019 0x140370560
// Probes the table for the ID and returns the bucket that holds it, or, when there is none, the bucket where the
// key should be inserted: the first empty or tombstone bucket met on the way. The probe sequence advances as
// index * 5 + 1 masked to the capacity, and at most capacity buckets are visited.
BSResource::CellGeometryEntry** CellGeometryCache::Search(const BSResource::ID& arID, BSResource::CellGeometryEntry* const apTombstone) const
{
    uint32_t remaining = capacity;
    const uint32_t hash = arID.id;
    const uint32_t mask = remaining - 1;
    BSResource::CellGeometryEntry** result = 0;
    uint32_t index = hash & mask;
    do
    {
        BSResource::CellGeometryEntry* entry = buckets[index];
        if (!entry)
        {
            if (!result)
                result = &buckets[index];
            remaining = 1;
        }
        else if (entry == apTombstone)
        {
            if (!result)
                result = &buckets[index];
            index = (index * 5 + 1) & mask;
        }
        else if (*entry == arID)
        {
            result = &buckets[index];
            remaining = 1;
        }
        else
        {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_Data

// @f4 0x140370620  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_ModelDB {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_ModelDB(HashTable* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->entries[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_ModelDB
