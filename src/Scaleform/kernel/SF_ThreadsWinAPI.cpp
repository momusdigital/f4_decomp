// Functions of Scaleform/kernel/SF_ThreadsWinAPI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <string.h>
#include "shared/AllocInfo.h"

// @f4 0x14203e6d0  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_Thread {
namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SPInt;

    class Thread;

    template <class T, int StatId>
    struct AllocatorGH
    {
    };

    class ThreadList
    {
    public:
        // Hashes a thread pointer by folding its high bits into the low ones.
        struct ThreadHashOp
        {
            UPInt operator()(const Thread* thread) const
            {
                UPInt bits = reinterpret_cast<UPInt>(thread);
                return (bits >> 6) ^ bits;
            }
        };
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        UPInt GetCachedHash(UPInt) const { return HashValue; }
        void Clear() { NextInChain = -2; }
        void CopyFrom(const HashsetCachedEntry& other)
        {
            NextInChain = other.NextInChain;
            HashValue = other.HashValue;
            Value = other.Value;
        }
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        TableType* pTable;

        Entry& E(UPInt index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

        template <class K>
        void RemoveAlt(const K& key);
    };

    typedef HashSetBase<Thread*, ThreadList::ThreadHashOp, ThreadList::ThreadHashOp, AllocatorGH<Thread*, 2>,
                        HashsetCachedEntry<Thread*, ThreadList::ThreadHashOp> >
        ThreadHashSet;

    // Removes the entry holding key from its collision chain, keeping the chain head at its natural slot.
    // src: PC_PDB_2019 0x14203e6d0
    template <>
    template <>
    void ThreadHashSet::RemoveAlt<Thread*>(Thread* const& key)
    {
        if (pTable == 0)
            return;

        UPInt hashValue = ThreadList::ThreadHashOp()(key);
        SPInt index = hashValue & pTable->SizeMask;

        HashsetCachedEntry<Thread*, ThreadList::ThreadHashOp>* e = &E(index);

        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != static_cast<UPInt>(index))
            return;

        SPInt naturalIndex = index;
        SPInt prevIndex = -1;

        while (e->GetCachedHash(pTable->SizeMask) != static_cast<UPInt>(naturalIndex) || !(e->Value == key))
        {
            prevIndex = index;
            index = e->NextInChain;
            if (index == -1)
                return;
            e = &E(index);
        }

        if (naturalIndex == index)
        {
            if (!e->IsEndOfChain())
            {
                HashsetCachedEntry<Thread*, ThreadList::ThreadHashOp>* next = &E(e->NextInChain);
                e->Clear();
                e->CopyFrom(*next);
                e = next;
            }
        }
        else
        {
            E(prevIndex).NextInChain = e->NextInChain;
        }

        e->Clear();
        pTable->EntryCount--;
    }
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Thread

// @f4 0x14203e7b0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_Thread {
// src: PC_PDB_2019 0x14203e7b0

extern void Scaleform_HashSetBase_setRawCapacity_Thread(void* self, void* out, unsigned long long newCap);

struct Bucket {
    unsigned long long next;
    unsigned long long key;
    unsigned long long val;
};

struct Table {
    unsigned long long count;
    unsigned long long mask;
    Bucket buckets[1];
};

struct Hash {
    Table* tab;
};

void LocalFn(Hash* self, void* pmemAddr, unsigned long long* val, unsigned long long hashValue) {
    Table* t = self->tab;
    if (!t) {
        Scaleform_HashSetBase_setRawCapacity_Thread(self, pmemAddr, 8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        Scaleform_HashSetBase_setRawCapacity_Thread(self, pmemAddr, t->mask * 2 + 2);
    }
    t = self->tab;
    hashValue &= t->mask;
    self->tab->count++;
    t = self->tab;
    Bucket* b = &t->buckets[hashValue];
    unsigned long long next = b->next;
    unsigned long long v;
    if (next == (unsigned long long)-2) {
        b->next = (unsigned long long)-1;
        v = *val;
    } else {
        unsigned long long mask = t->mask;
        unsigned long long idx = hashValue;
        do {
            idx = (idx + 1) & mask;
        } while (t->buckets[idx].next != (unsigned long long)-2);
        Bucket* freeB = &t->buckets[idx];
        if (b->key == hashValue) {
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            v = *val;
            b->next = idx;
        } else {
            unsigned long long prev = b->key;
            Bucket* p = &t->buckets[prev];
            while (p->next != hashValue) {
                prev = p->next;
                p = &t->buckets[prev];
            }
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            p->next = idx;
            v = *val;
            b->next = (unsigned long long)-1;
        }
    }
    b->key = hashValue;
    b->val = v;
}
}   // namespace ns_Scaleform_HashSetBase_add_Thread

// @f4 0x14203e9b0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:209
namespace ns_Scaleform_Mutex_ctor {
// Scaleform::Mutex::Mutex  // src: PC_PDB_2019 0x14203e9b0

extern "C" void Scaleform_Waitable_ctor(void* self, bool multiWait);  // Scaleform::Waitable::Waitable  // src: PDB 1.10.155

// The engine's global heap object (Scaleform::Memory::pGlobalHeap).
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

// `vftable' of the Scaleform::Mutex / Scaleform::AcquireInterface subobject
extern const unsigned char Scaleform_Mutex_vftable_Waitable[];
extern const unsigned char Scaleform_Mutex_vftable_AcquireInterface[];

// `vftable' of Scaleform::Mutex_AreadyLockedAcquireInterface
extern const unsigned char Scaleform_Mutex_AreadyLockedAcquireInterface_vftable[];

extern "C" __declspec(dllimport) void* __stdcall CreateMutexA(void* mutexAttributes, int initialOwner, const char* name);
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* semaphoreAttributes, long initialCount, long maximumCount, const char* name);

namespace Scaleform {

class Mutex;
class HandlerArray;

// The engine's global heap (Scaleform::Memory::pGlobalHeap); Alloc() is vtable slot 10 (offset 0x50).
class MemoryHeap
{
public:
    void** vtable;
};

// Two-stage resource acquisition interface.  // src: PDB 1.10.155
class AcquireInterface
{
public:
    AcquireInterface() {}
    // Q14: stands in for the `vftable' pointer the constructor of a class with virtual functions stores for its own class.
    explicit AcquireInterface(const void* vftable) : __vftable(vftable) {}
    const void* __vftable; // 0x00
};

// Acquisition interface of a mutex that the acquiring thread already holds.  // src: PDB 1.10.155
class Mutex_AreadyLockedAcquireInterface : public AcquireInterface
{
public:
    Mutex_AreadyLockedAcquireInterface() : AcquireInterface(Scaleform_Mutex_AreadyLockedAcquireInterface_vftable), pMutex(0) {}
    Mutex* pMutex; // 0x08
};

// Base of an object other threads wait on.  // src: PDB 1.10.155
class Waitable
{
public:
    const void* __vftable;  // 0x00
    volatile long RefCount; // 0x08
    int pad0C;              // 0x0C
    HandlerArray* pHandlers; // 0x10
};

// Win32 handle behind a mutex, with its always-taken acquisition interface.  // src: PDB 1.10.155
struct MutexImpl
{
    void* hMutexOrSemaphore;                                        // 0x00
    bool Recursive;                                                 // 0x08
    volatile unsigned int LockCount;                                // 0x0C
    Mutex_AreadyLockedAcquireInterface AreadyLockedAcquireInterface; // 0x10

    // Scaleform's heap allocation: the global heap's Alloc(size, 0); it hands out null when out of memory.
    void* operator new(size_t size)
    {
        MemoryHeap* heap = *(MemoryHeap**)&Scaleform_Memory_pGlobalHeap;
        return ((void* (__fastcall*)(MemoryHeap*, size_t, void*))heap->vtable[10])(heap, size, 0);
    }

    MutexImpl(Mutex* pmutex, bool recursive)
    {
        Recursive = recursive;
        AreadyLockedAcquireInterface.pMutex = pmutex;
        LockCount = 0;
        if (Recursive)
            hMutexOrSemaphore = CreateMutexA(0, 0, 0);
        else
            hMutexOrSemaphore = CreateSemaphoreA(0, 1, 1, 0);
    }
};

// Recursive mutex or semaphore.  // src: PDB 1.10.155
class Mutex : public Waitable, public AcquireInterface
{
public:
    Mutex(bool recursive, bool multiWait);
private:
    MutexImpl* pImpl; // 0x20
};

Mutex::Mutex(bool recursive, bool multiWait)
{
    Scaleform_Waitable_ctor(this, multiWait);
    // Q14: the two `vftable' pointers the constructor stores (for Scaleform::Mutex and for its AcquireInterface base).
    this->Waitable::__vftable = Scaleform_Mutex_vftable_Waitable;
    this->AcquireInterface::__vftable = Scaleform_Mutex_vftable_AcquireInterface;
    pImpl = new MutexImpl(this, recursive);
}

}
}   // namespace ns_Scaleform_Mutex_ctor

// @f4 0x14203ea90  Scaleform/kernel/SF_ThreadsWinAPI.cpp:119
namespace ns_Scaleform_MutexImpl_ctor {
// src: PC_PDB_2019 0x14203ea90 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_Mutex_AreadyLockedAcquireInterface_vftable[];
extern "C" __declspec(dllimport) uint64_t __stdcall CreateMutexA(uint32_t, uint32_t, uint32_t);
extern "C" __declspec(dllimport) uint64_t __stdcall CreateSemaphoreA(uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t Scaleform_MutexImpl_ctor(uint8_t* self, uint64_t pmutex, bool recursive)
{
    uint64_t r0;
    uint64_t r1;
    *(uint64_t*)(self + 0x10) = (uint64_t)Scaleform_Mutex_AreadyLockedAcquireInterface_vftable;
    ((uint8_t*)(self + 0x8))[0] = recursive;
    *(uint64_t*)(self + 0x18) = pmutex;
    ((uint16_t*)((uint8_t*)(self + 0xc) + 2))[0] = (uint16_t)0x0; ((uint16_t*)(self + 0xc))[0] = (uint16_t)0x0;
    if ((*(uint8_t*)(self + 0x8) != (uint8_t)0x0)) {
        r0 = CreateMutexA(0, 0, 0);
        *(uint64_t*)(self) = r0;
        return (uint64_t)self;
    } else {
        r1 = CreateSemaphoreA(0, 1, 1, 0);
        *(uint64_t*)(self) = r1;
        return (uint64_t)self;
    }
}
}   // namespace ns_Scaleform_MutexImpl_ctor

// @f4 0x14203eb20  Scaleform/kernel/SF_ThreadsWinAPI.cpp:632
namespace ns_Scaleform_Thread_ctor_CreateParams {
extern "C" {
    extern uint8_t Scaleform_Thread_vftable_Waitable[];
    extern uint8_t Scaleform_Thread_vftable_AcquireInterface[];
}

struct Thread;

typedef void (*Callback)(Thread*, uint32_t);

struct Thread
{
    uint8_t* vptr;
    uint8_t unk08[0x10];
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile uint32_t unk30;
    volatile uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
};

struct CreateParams
{
    uint64_t threadFunction;
    uint64_t userHandle;
    uint64_t stackSize;
    uint32_t processor;
    uint32_t initialState;
    uint32_t priority;
};

extern "C" void Scaleform_Waitable_ctor(Thread* object, bool flag);

Thread* Scaleform_Thread_ctor_CreateParams(Thread* object, const CreateParams* params)
{
    Scaleform_Waitable_ctor(object, true);
    object->vptr = Scaleform_Thread_vftable_Waitable;
    object->unk18 = Scaleform_Thread_vftable_AcquireInterface;
    object->unk30;
    object->unk30;
    object->unk34;
    object->unk34;
    object->unk30 = 0;
    object->unk48 = 0;
    object->unk50 = 0;
    object->unk58 = 0;
    object->unk34 = 0;
    object->unk38 = params->stackSize;
    object->unk40 = params->processor;
    object->unk44 = params->priority;
    object->unk20 = params->threadFunction;
    object->unk28 = params->userHandle;
    uint32_t flags = params->initialState;
    if (flags)
    {
        Callback callback = *(Callback*)(object->vptr + 0x28);
        callback(object, flags);
    }
    return object;
}
}   // namespace ns_Scaleform_Thread_ctor_CreateParams

// @f4 0x14203ec60  Scaleform/kernel/SF_ThreadsWinAPI.cpp:615
namespace ns_Scaleform_Thread_ctor_uint64_int {
extern uint8_t Scaleform_Thread_vftable_Waitable[];
extern uint8_t Scaleform_Thread_vftable_AcquireInterface[];

void Scaleform_Waitable_ctor(void* object, bool immediate, int kind);

struct Thread
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    const void* secondaryVtable;
    uint64_t unk20;
    uint64_t unk28;
    volatile uint32_t flags;
    volatile uint32_t suspendCount;
    void* source;
    int kind;
    int priority;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
};

Thread* Scaleform_Thread_ctor_uint64(Thread* object, void* stackSize, int processor)
{
    Scaleform_Waitable_ctor(object, true, processor);
    object->vtable = Scaleform_Thread_vftable_Waitable;
    object->secondaryVtable = Scaleform_Thread_vftable_AcquireInterface;
    object->flags;
    object->flags;
    object->suspendCount;
    object->suspendCount;
    object->flags = 0;
    object->unk48 = 0;
    object->unk50 = 0;
    (&object->unk58)[0] = 0;
    object->suspendCount = 0;
    object->unk20 = 0;
    object->unk28 = 0;
    object->source = stackSize;
    object->kind = processor;
    object->priority = 3;
    return object;
}
}   // namespace ns_Scaleform_Thread_ctor_uint64_int

// @f4 0x14203ece0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:744
namespace ns_Scaleform_ThreadList_ctor {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId(void);
extern void Scaleform_Mutex_ctor(uint64_t, uint8_t, uint64_t);
extern void Scaleform_WaitCondition_ctor(uint64_t);

uint64_t * Scaleform_ThreadList_ctor(uint64_t *self)
{
  uint32_t value1;

  *self = 0;
  Scaleform_Mutex_ctor((uint64_t)(self + 1), (uint8_t)(1), (uint64_t)(0));
  Scaleform_WaitCondition_ctor((uint64_t)(self + 6));
  value1 = GetCurrentThreadId();
  self[7] = (uint64_t)value1;
  return self;
}
}   // namespace ns_Scaleform_ThreadList_ctor

// @f4 0x14203ed20  Scaleform/kernel/SF_ThreadsWinAPI.cpp:573
namespace ns_Scaleform_WaitCondition_ctor {
struct Manager;

struct MemoryHeap {
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void* Allocate(uint32_t size, uint32_t alignment);
};

struct Object {
    uint8_t unk00[0x28];
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_Lock_ctor(Object* object, int arg);

Object** Scaleform_WaitCondition_ctor(Object** out)
{
    Object* object = (Object*)(*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Allocate(0x40, 0);
    if (object != 0)
    {
        Scaleform_Lock_ctor(object, 0);
        object->unk28 = 0;
        object->unk38 = 0;
        object->unk30 = 0;
        *out = object;
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace ns_Scaleform_WaitCondition_ctor

// @f4 0x14203ed90  Scaleform/kernel/SF_ThreadsWinAPI.cpp:317
namespace ns_Scaleform_WaitConditionImpl_ctor {
struct WaitConditionImpl;

struct WaitConditionImpl
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

void Scaleform_Lock_ctor(void*, int);

void* Scaleform_WaitConditionImpl_ctor(WaitConditionImpl* apArg1)
{
    Scaleform_Lock_ctor(apArg1, 0);
    apArg1->m28 = 0;
    apArg1->m38 = 0;
    apArg1->m30 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_WaitConditionImpl_ctor

// @f4 0x14203edc0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_Thread {
struct Manager;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor_Thread(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2)
                slot.key = -2;
        }
        Table* block = *self;
        if (block)
            (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->Free(block);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_Thread

// @f4 0x14203ee20  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_Thread {
struct Element
{
    int64_t unknown000;
    uint8_t CreateArena[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_Thread(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->Free(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_Thread

// @f4 0x14203ee80  Scaleform/kernel/SF_ThreadsWinAPI.cpp:214
namespace ns_Scaleform_Mutex_dtor {
extern "C" __declspec(dllimport) int CloseHandle(void *hObject);

extern const unsigned char Scaleform_Mutex_vftable_Waitable[];
extern const unsigned char Scaleform_Mutex_vftable_AcquireInterface[];
extern const unsigned char Scaleform_AcquireInterface_vftable[];
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

struct Scaleform__Waitable
{
    void *vftable;
};

struct Scaleform__AcquireInterface
{
    void *pVtbl;
};

struct MutexImpl
{
    void *hHandle;
    char pad_8[8];
    void *pVtbl;
};

struct MemoryHeap
{
    virtual void Slot00() {}
    virtual void CreateArena() {}
    virtual void DestroyArena() {}
    virtual void ArenaIsEmpty() {}
    virtual void CreateHeap() {}
    virtual void SetLimitHandler() {}
    virtual void SetLimit() {}
    virtual void AddRef() {}
    virtual void Release() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Realloc() {}
    virtual void Free(void *block) {}
};

struct Mutex : Scaleform__Waitable
{
    char pad_8[16];
    Scaleform__AcquireInterface AcquireInterface;
    MutexImpl *pImpl;
};

void Scaleform_Waitable_dtor(Scaleform__Waitable *pThis);

void Scaleform__Mutex__dtor(Mutex *pThis) // src: PC_PDB_2019 0x14203ee80
{
    MutexImpl *pImpl = pThis->pImpl;
    pThis->vftable = (void *)Scaleform_Mutex_vftable_Waitable;
    pThis->AcquireInterface.pVtbl = (void *)Scaleform_Mutex_vftable_AcquireInterface;
    if (pImpl != nullptr)
    {
        CloseHandle(pImpl->hHandle);
        pImpl->pVtbl = (void *)Scaleform_AcquireInterface_vftable;
        ((MemoryHeap *)Scaleform_Memory_pGlobalHeap)->Free(pImpl);
    }
    pThis->AcquireInterface.pVtbl = (void *)Scaleform_AcquireInterface_vftable;
    Scaleform_Waitable_dtor(pThis);
}
}   // namespace ns_Scaleform_Mutex_dtor

// @f4 0x14203eef0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:126
namespace ns_Scaleform_MutexImpl_dtor {
extern uint8_t Scaleform_AcquireInterface_vftable[];
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

void Scaleform_MutexImpl_dtor(uint64_t *self)
{
  CloseHandle((void *)(*self));
  self[2] = reinterpret_cast<uint64_t>(Scaleform_AcquireInterface_vftable);
  return;
}
}   // namespace ns_Scaleform_MutexImpl_dtor

// @f4 0x14203ef30  Scaleform/kernel/SF_ThreadsWinAPI.cpp:656
namespace ns_Scaleform_Thread_dtor {
extern void* Scaleform_Thread_vftable_Waitable;
extern void* Scaleform_Thread_vftable_AcquireInterface;
extern void* Scaleform_AcquireInterface_vftable;
extern void* imp_CloseHandle;
void Scaleform_Waitable_dtor(void* object);

struct Thread {
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    void* vftable18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HANDLE handle;
};

void Scaleform_Thread_dtor(Thread* object)
{
    object->vftable = &Scaleform_Thread_vftable_Waitable;
    object->vftable18 = &Scaleform_Thread_vftable_AcquireInterface;

    HANDLE handle = object->handle;
    if (handle != 0) {
        ((void (__stdcall*)(HANDLE))imp_CloseHandle)(handle);
        object->handle = 0;
    }

    object->handle = 0;
    object->vftable18 = &Scaleform_AcquireInterface_vftable;
    Scaleform_Waitable_dtor(object);
}
}   // namespace ns_Scaleform_Thread_dtor

// @f4 0x14203f030  Scaleform/kernel/SF_ThreadsWinAPI.cpp:577
namespace ns_Scaleform_WaitCondition_dtor {
struct Object;

void Scaleform_WaitConditionImpl_dtor(Object* object);

struct WaitCondition {
    Object* object;
};

struct MemoryHeap {
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(Object* object);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_WaitCondition_dtor(WaitCondition* holder) {
    Object* object = holder->object;
    if (object != 0) {
        Scaleform_WaitConditionImpl_dtor(object);
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
}
}   // namespace ns_Scaleform_WaitCondition_dtor

// @f4 0x14203f070  Scaleform/kernel/SF_ThreadsWinAPI.cpp:324
namespace ns_Scaleform_WaitConditionImpl_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

class MemoryHeap
{
public:
    virtual void v00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void v09();
    virtual void v0a();
    virtual void Realloc();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
inline MemoryHeap& GetAllocator() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform {

class Lock
{
public:
    ~Lock() throw();

    char pad00[0x28];
};

class WaitConditionImpl
{
public:
    struct EventPoolEntry
    {
        void* hEvent;               // 0x00
        EventPoolEntry* pNext;      // 0x08
    };

    ~WaitConditionImpl() throw();

    Lock WaitQueueLoc;                  // 0x00
    EventPoolEntry* pFreeEventList;     // 0x28
    EventPoolEntry* pQueueHead;         // 0x30
    EventPoolEntry* pQueueTail;         // 0x38
};

// src: PC_PDB_2019 0x14203f070
WaitConditionImpl::~WaitConditionImpl() throw()
{
    EventPoolEntry* entry = pFreeEventList;
    while (entry)
    {
        EventPoolEntry* current = entry;
        entry = entry->pNext;
        CloseHandle(current->hEvent);
        GetAllocator().Free(current);
    }
    pFreeEventList = 0;
    pQueueTail = 0;
    pQueueHead = 0;
}

}
}   // namespace ns_Scaleform_WaitConditionImpl_dtor

// @f4 0x14203f1a0
namespace ns_Scaleform_Mutex_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Mutex_dtor(void*, int);

void* Scaleform_Mutex_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Mutex_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Mutex_scalar_deleting_dtor

// @f4 0x14203f1e0
namespace ns_Scaleform_MutexImpl_scalar_deleting_dtor {
struct Manager;

extern Manager* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_AcquireInterface_vftable;

struct MutexImpl
{
    HANDLE handle;
    uint64_t unk08;
    void* vtable;
};

MutexImpl* Scaleform_MutexImpl_scalar_deleting_dtor(MutexImpl* self, int flags)
{
    CloseHandle(self->handle);
    self->vtable = &Scaleform_AcquireInterface_vftable;

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)manager;
        ((void (*)(void*, MutexImpl*))vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace ns_Scaleform_MutexImpl_scalar_deleting_dtor

// @f4 0x14203f230
namespace ns_Scaleform_Mutex_AreadyLockedAcquireInterface_scalar_deleting_dtor {
struct Mutex_AreadyLockedAcquireInterface;

struct Mutex_AreadyLockedAcquireInterface
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_AcquireInterface_vftable[];
void operator_delete_BGSAIWorldLocation(Mutex_AreadyLockedAcquireInterface*, unsigned char);

void* Scaleform_Mutex_AreadyLockedAcquireInterface_scalar_deleting_dtor(Mutex_AreadyLockedAcquireInterface* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_AcquireInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Mutex_AreadyLockedAcquireInterface_scalar_deleting_dtor

// @f4 0x14203f260
namespace ns_Scaleform_Thread_scalar_deleting_dtor {
struct Thread;
struct MemoryHeap;

struct Thread
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x28];
    void* m48; // +0x48
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_AcquireInterface_vftable[];
extern unsigned char Scaleform_Thread_vftable_Waitable[];
extern unsigned char Scaleform_Thread_vftable_AcquireInterface[];
extern "C" __declspec(dllimport) void __stdcall CloseHandle(void*, int);
void Scaleform_Waitable_dtor(void*);

void* Scaleform_Thread_scalar_deleting_dtor(Thread* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Thread_vftable_Waitable;
    apArg1->m18 = Scaleform_Thread_vftable_AcquireInterface;
    if (apArg1->m48 != 0)
    {
        CloseHandle(apArg1->m48, apArg2);
        apArg1->m48 = 0;
    }
    apArg1->m48 = 0;
    apArg1->m18 = Scaleform_AcquireInterface_vftable;
    Scaleform_Waitable_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Thread_scalar_deleting_dtor

// @f4 0x14203f2e0
namespace ns_Scaleform_ThreadList_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ThreadList_dtor(void*, int);

void* Scaleform_ThreadList_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_ThreadList_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_ThreadList_scalar_deleting_dtor

// @f4 0x14203f320
namespace ns_Scaleform_WaitConditionImpl_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_WaitConditionImpl_dtor(void*, int);

void* Scaleform_WaitConditionImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_WaitConditionImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_WaitConditionImpl_scalar_deleting_dtor

// @f4 0x14203f360  Scaleform/kernel/SF_ThreadsWinAPI.cpp:58
// Empty stub: returns immediately without touching any state.
void Scaleform_Mutex_AreadyLockedAcquireInterface_AddRef() {
}

// @f4 0x14203f460  Scaleform/kernel/SF_ThreadsWinAPI.cpp:64
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Mutex_AreadyLockedAcquireInterface_CanAcquire()
{
    return true;
}

// @f4 0x14203f470  Scaleform/kernel/SF_Threads.h:871
typedef void (*Callback1V)(uint64_t);

void Scaleform_Thread_CanAcquire(int64_t self)
{
                     ((Callback1V)(*(uint64_t *)(*(int64_t *)(self + -0x18) + 8)))((uint64_t)(self + -0x18));
  return;
}

// @f4 0x14203f480  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_Thread {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_Thread(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_Thread(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_Thread(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_Thread(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_Thread

// @f4 0x14203f4d0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:1021
namespace ns_Scaleform_Thread_CleanupSystemThread {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
class Thread
{
public:
    uint8_t unknown000[0x48];
    void* ThreadHandle;

    void CleanupSystemThread();
};
}

void Scaleform::Thread::CleanupSystemThread()
{
    void* handle = this->ThreadHandle;
    if (handle)
    {
        CloseHandle(handle);
        this->ThreadHandle = 0;
    }
}
}   // namespace ns_Scaleform_Thread_CleanupSystemThread

// @f4 0x14203f500  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_Thread {
struct Element
{
    int64_t unknown000;
    uint8_t CreateArena[0x10];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear_Thread(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->Free(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_Thread

// @f4 0x14203f5b0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:220
namespace ns_Scaleform_Mutex_DoLock {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void *, uint32_t);

void Scaleform_Mutex_DoLock(int64_t self)
{
  int *value1;
  uint64_t *value2;
  int value3;

  value2 = *(uint64_t **)(self + 0x20);
  value3 = WaitForSingleObject((void *)(*value2), (uint32_t)(0xffffffff));
  if (value3 == 0) {
    value1 = (int *)((int64_t)value2 + 0xc);
    *value1 = *value1 + 1;
  }
  return;
}
}   // namespace ns_Scaleform_Mutex_DoLock

// @f4 0x14203f5e0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:133
namespace ns_Scaleform_MutexImpl_DoLock {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void *, uint32_t);

void Scaleform_MutexImpl_DoLock(uint64_t *self)
{
  int value1;

  value1 = WaitForSingleObject((void *)(*self), (uint32_t)(0xffffffff));
  if (value1 == 0) {
    *(int *)((int64_t)self + 0xc) = *(int *)((int64_t)self + 0xc) + 1;
  }
  return;
}
}   // namespace ns_Scaleform_MutexImpl_DoLock

// @f4 0x14203f650  Scaleform/kernel/SF_ThreadsWinAPI.cpp:999
namespace ns_Scaleform_Thread_Exit {
struct Thread;

struct Thread
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int);
};

extern void* Scaleform_ThreadList_pRunningThreads;
void Scaleform_Thread_FinishAndRelease(Thread*);
void Scaleform_ThreadList_removeThread(void*, Thread*);
void endthreadex(int);

void Scaleform_Thread_Exit(Thread* apArg1, int exitCode)
{
    apArg1->vf4(exitCode);
    Scaleform_Thread_FinishAndRelease(apArg1);
    Scaleform_ThreadList_removeThread(Scaleform_ThreadList_pRunningThreads, apArg1);
    endthreadex(exitCode);
}
}   // namespace ns_Scaleform_Thread_Exit

// @f4 0x14203f690  Scaleform/kernel/SF_ThreadsWinAPI.cpp:789
void Scaleform_ThreadList_FinishAllThreads();

void Scaleform_Thread_FinishAllThreads(void)
{
    Scaleform_ThreadList_FinishAllThreads();
    return;
}

// @f4 0x14203f6a0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:772
namespace ns_Scaleform_ThreadList_FinishAllThreads {
namespace Scaleform {

// Stand-in for the engine allocator; Free occupies vtable slot 12 (offset 0x60).
struct Allocator {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void Free(void* p) = 0;
};

struct ThreadList {
    void* ThreadSet;
    void* ThreadMutex;
    unsigned char padding[40];
    void* ThreadsEmpty;
    void* RootThreadId;

private:
    void finishAllThreads();

public:
    ~ThreadList();
    static void FinishAllThreads();  // src: PC_PDB_2019 0x14203f6a0
};

typedef ThreadList* volatile VolatileListPtr;

} // namespace Scaleform

extern "C" Scaleform::ThreadList* volatile Scaleform_ThreadList_pRunningThreads;
extern "C" Scaleform::Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform::ThreadList::FinishAllThreads()
{
    if (Scaleform_ThreadList_pRunningThreads)
    {
        Scaleform_ThreadList_pRunningThreads->finishAllThreads();
        VolatileListPtr p = Scaleform_ThreadList_pRunningThreads;
        VolatileListPtr q = p;
        if (q)
        {
            ThreadList* r = q;
            r->~ThreadList();
            Scaleform_Memory_pGlobalHeap->Free(r);
        }
        Scaleform_ThreadList_pRunningThreads = 0;
    }
}
}   // namespace ns_Scaleform_ThreadList_FinishAllThreads

// @f4 0x14203f7c0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:241
namespace ns_Scaleform_Mutex_GetAcquireInterface {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* h, unsigned long ms);

namespace Scaleform {

class Mutex;

class AcquireInterface
{
public:
    virtual void Dummy0();
};

class Mutex_AreadyLockedAcquireInterface : public AcquireInterface
{
public:
    virtual void Dummy0();
};

class MutexImpl
{
public:
    AcquireInterface* GetAcquireInterface(Mutex* pmutex);
    void Unlock(Mutex* pmutex) throw();

    void* hMutexOrSemaphore;
    bool Recursive;
    volatile unsigned int LockCount;
    Mutex_AreadyLockedAcquireInterface AreadyLockedAcquire;
};

class Waitable
{
public:
    virtual AcquireInterface* GetAcquireInterface();
    char pad[16];
};

class Mutex : public Waitable, public AcquireInterface
{
public:
    virtual AcquireInterface* GetAcquireInterface();
    MutexImpl* pImpl;
};

AcquireInterface* MutexImpl::GetAcquireInterface(Mutex* pmutex)
{
    if (LockCount != 0)
    {
        bool acquired = true;
        if (LockCount != 0)
        {
            if (WaitForSingleObject(hMutexOrSemaphore, 0) == 0)
            {
                LockCount++;
                Unlock(pmutex);
            }
            else
                acquired = false;
        }
        if (acquired)
            return &AreadyLockedAcquire;
    }
    return pmutex ? pmutex : 0;
}

// src: PC_PDB_2019 0x14203f7c0
AcquireInterface* Mutex::GetAcquireInterface()
{
    return pImpl->GetAcquireInterface(this);
}

}
}   // namespace ns_Scaleform_Mutex_GetAcquireInterface

// @f4 0x14203f820  Scaleform/kernel/SF_ThreadsWinAPI.cpp:195
namespace ns_Scaleform_MutexImpl_GetAcquireInterface {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* h, unsigned long ms);

namespace Scaleform {

class Mutex;

class AcquireInterface
{
public:
    virtual void Dummy0();
};

class Mutex_AreadyLockedAcquireInterface : public AcquireInterface
{
public:
    virtual void Dummy0();
};

class Waitable
{
public:
    virtual void WDummy0();
    char pad[16];
};

class Mutex : public Waitable, public AcquireInterface
{
public:
    virtual void Dummy0();
    void* pImpl;
};

class MutexImpl
{
public:
    AcquireInterface* GetAcquireInterface(Mutex* pmutex);
    void Unlock(Mutex* pmutex) throw();

    void* hMutexOrSemaphore;
    bool Recursive;
    volatile unsigned int LockCount;
    Mutex_AreadyLockedAcquireInterface AreadyLockedAcquire;
};

// src: PC_PDB_2019 0x14203f820
AcquireInterface* MutexImpl::GetAcquireInterface(Mutex* pmutex)
{
    if (LockCount != 0)
    {
        bool acquired = true;
        if (LockCount != 0)
        {
            if (WaitForSingleObject(hMutexOrSemaphore, 0) == 0)
            {
                LockCount++;
                Unlock(pmutex);
            }
            else
                acquired = false;
        }
        if (acquired)
            return &AreadyLockedAcquire;
    }
    return pmutex ? pmutex : 0;
}

}
}   // namespace ns_Scaleform_MutexImpl_GetAcquireInterface

// @f4 0x14203f890  Scaleform/kernel/SF_Threads.h:868
namespace ns_Scaleform_Thread_GetAcquireInterface {
struct Thread;

struct Thread
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* Scaleform_Thread_GetAcquireInterface(Thread* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace ns_Scaleform_Thread_GetAcquireInterface

// @f4 0x14203f8a0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:1084
namespace ns_Scaleform_Thread_GetCPUCount {
namespace Scaleform
{

class Thread
{
public:
    static int GetCPUCount();
};

// src: PC_PDB_2019 0x14203f8a0
int Thread::GetCPUCount()
{
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    return static_cast<int>(sysInfo.dwNumberOfProcessors);
}

}
}   // namespace ns_Scaleform_Thread_GetCPUCount

// @f4 0x14203f8d0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:1101
namespace ns_Scaleform_GetCurrentThreadId {
// src: PC_PDB_2019 0x14203f8d0
// Scaleform::GetCurrentThreadId

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

namespace Scaleform {

void* GetCurrentThreadId();

} // namespace Scaleform

void* Scaleform::GetCurrentThreadId()
{
    return reinterpret_cast<void*>(static_cast<uintptr_t>(::GetCurrentThreadId()));
}
}   // namespace ns_Scaleform_GetCurrentThreadId

// @f4 0x14203f900  Scaleform/kernel/SF_ThreadsWinAPI.cpp:349
namespace ns_Scaleform_WaitConditionImpl_GetNewEvent {
struct Manager;

struct EventPoolEntry
{
    HANDLE event;
    EventPoolEntry* next;
    uint64_t unk10;
};

struct WaitConditionImpl
{
    uint8_t unk00[0x28];
    EventPoolEntry* freeList;
    EventPoolEntry* GetNewEvent();
};

extern Manager* Scaleform_Memory_pGlobalHeap;

EventPoolEntry* WaitConditionImpl::GetNewEvent()
{
    EventPoolEntry* node = freeList;
    if (node != 0)
    {
        freeList = node->next;
        return node;
    }

    void* allocator = Scaleform_Memory_pGlobalHeap;
    void** vtable = *(void***)allocator;
    typedef void* (*AllocFn)(void*, size_t, int);
    node = (EventPoolEntry*)((AllocFn)vtable[10])(allocator, 0x18, 0);

    node->next = 0;
    node->unk10 = 0;
    node->event = CreateEventA(0, 1, 0, 0);

    return node;
}
}   // namespace ns_Scaleform_WaitConditionImpl_GetNewEvent

// @f4 0x14203fa80  Scaleform/kernel/SF_ThreadsWinAPI.cpp:232
namespace ns_Scaleform_Mutex_IsLockedByAnotherThread {
extern unsigned long (__stdcall* imp_WaitForSingleObject)(void* hHandle, unsigned long dwMilliseconds);   // __imp_WaitForSingleObject

namespace Scaleform {
class Mutex;
class MutexImpl {
public:
    bool TryLock() {
        if (imp_WaitForSingleObject(hMutexOrSemaphore, 0) != 0)
            return false;
        LockCount++;
        return true;
    }
    bool IsLockedByAnotherThread(Mutex* pmutex) {
        if (LockCount == 0)
            return false;
        if (!TryLock())
            return true;
        Unlock(pmutex);
        return false;
    }
    void Unlock(Mutex* pmutex);
    void* hMutexOrSemaphore;   // 00
    bool Recursive;            // 08
    volatile unsigned LockCount;   // 0c
};
class Mutex {
public:
    bool IsLockedByAnotherThread();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    MutexImpl* pImpl;   // 20
};
}

// src: PC_PDB_2019 0x14203fa80
bool Scaleform::Mutex::IsLockedByAnotherThread() {
    return pImpl->IsLockedByAnotherThread(this);
}
}   // namespace ns_Scaleform_Mutex_IsLockedByAnotherThread

// @f4 0x14203fad0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:175
namespace ns_Scaleform_MutexImpl_IsLockedByAnotherThread {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* a_handle, unsigned long a_timeout);

struct MutexImpl
{
	void* m_handle;                       // 00
	bool m_recursive;                     // 08
	volatile unsigned int m_lockCount;    // 0c
};

struct Mutex
{
	void* m_base00;              // 00
	void* m_base08;              // 08
	void* m_base10;              // 10
	void* m_base18;              // 18
	MutexImpl* m_pImpl;      // 20
};

void Scaleform_MutexImpl_Unlock(MutexImpl* a_this, Mutex* a_mutex);

// src: PC_PDB_2019 0x14203fad0
bool IsLockedByAnotherThread(MutexImpl* a_this, Mutex* pmutex)
{
	if (a_this->m_lockCount != 0)
	{
		if (WaitForSingleObject(a_this->m_handle, 0) == 0)
		{
			++a_this->m_lockCount;
			Scaleform_MutexImpl_Unlock(a_this, pmutex);
		}
		else
			return true;
	}
	return false;
}
}   // namespace ns_Scaleform_MutexImpl_IsLockedByAnotherThread

// @f4 0x14203fb20  Scaleform/kernel/SF_ThreadsWinAPI.cpp:236
namespace ns_Scaleform_Mutex_IsSignaled {
namespace Scaleform {

// The platform mutex behind the kernel object: the handle and its lock count.
class MutexImpl
{
public:
    uint8_t Header[0x0c];       // 0x00 the handle and the owning thread
    volatile int Count;         // 0x0c how often the mutex is held
};

// Something that can be waited on.
class Waitable
{
public:
    virtual ~Waitable();

private:
    uint8_t State[0x10];        // 0x08
};

// The interface a lockable object implements.
class AcquireInterface
{
public:
    virtual ~AcquireInterface();
};

// A mutual-exclusion lock; it is signaled while nobody holds it.
class Mutex : public Waitable, public AcquireInterface
{
public:
    virtual bool IsSignaled() const;

private:
    MutexImpl* pImpl;           // 0x20
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14203fb20
bool Scaleform::Mutex::IsSignaled() const
{
    return pImpl->Count == 0;
}
}   // namespace ns_Scaleform_Mutex_IsSignaled

// @f4 0x14203fb30  Scaleform/kernel/SF_ThreadsWinAPI.cpp:186
namespace ns_Scaleform_MutexImpl_IsSignaled {
namespace Scaleform
{
// Word the engine updates from several threads.
template <class T>
class AtomicInt
{
public:
    T Get() const
    {
        return Value;
    }

private:
    volatile T Value;
};

// A thread of the task manager: suspended means it is not running.
class Thread
{
public:
    bool Scaleform_MutexImpl_IsSignaled() const;
};
}

// src: PC_PDB_2019 0x14203fb30
bool Scaleform::Thread::Scaleform_MutexImpl_IsSignaled() const
{
    // The suspension word is the atom at 0x0c of the thread object; its layout
    // is not part of this unit.
    return ((const Scaleform::AtomicInt<long>*)(this + 0xc))->Get() == 0;
}
}   // namespace ns_Scaleform_MutexImpl_IsSignaled

// @f4 0x14203fb40  Scaleform/kernel/SF_Threads.h:864
namespace ns_Scaleform_Thread_IsSignaled {
struct Thread {
    uint8_t unk00[0x30];
    uint32_t flags;
};

uint32_t Scaleform_Thread_IsSignaled(Thread* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace ns_Scaleform_Thread_IsSignaled

// @f4 0x14203fb50  Scaleform/kernel/SF_ThreadsWinAPI.cpp:852
namespace ns_Scaleform_Thread_IsSuspended {
// src: PC_PDB_2019 0x14203fb50

namespace Scaleform
{
class Waitable
{
public:
    virtual ~Waitable();

private:
    void* m_handle;
    unsigned __int64 m_state;
};

class AcquireInterface
{
public:
    virtual ~AcquireInterface();
};

template <typename T>
class AtomicInt
{
public:
    operator T() const { return m_value; }

    volatile T m_value;
};

class Thread : public Waitable, public AcquireInterface
{
public:
    bool IsSuspended() const;

private:
    void* ThreadFunction;
    void* UserHandle;
    AtomicInt<unsigned long> ThreadFlags;
    AtomicInt<long> SuspendCount;
    unsigned __int64 StackSize;
    int Processor;
    int Priority;
    void* ThreadHandle;
    void* IdValue;
    int ExitCode;
};

bool Thread::IsSuspended() const
{
    return SuspendCount > 0;
}
}
}   // namespace ns_Scaleform_Thread_IsSuspended

// @f4 0x14203fb60  Scaleform/kernel/SF_ThreadsWinAPI.cpp:1038
namespace ns_Scaleform_Thread_MSleep {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

namespace Thread {

bool MSleep(unsigned int milliseconds);

}

}

bool Scaleform_Thread_MSleep(unsigned int msecs)
{
    Sleep(msecs);
    return true;
}
}   // namespace ns_Scaleform_Thread_MSleep

// @f4 0x14203fb80  Scaleform/kernel/SF_ThreadsWinAPI.cpp:588
namespace ns_Scaleform_WaitCondition_Notify {
// The Windows SDK headers are not available here, so the kernel32 entry points
// used by the Scaleform thread primitives are declared by hand.
struct CRITICAL_SECTION
{
    void*   DebugBody;
    long    LockCount;
    long    RecursionCount;
    void*   OwningThread;
    void*   LockingThread;
    void*   LockEvent;
};

extern "C"
{
__declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) int  SetEvent(void* hEvent);
}

namespace Scaleform
{

// Lock is the simplest mutual-exclusion lock; unlike Mutex it cannot be waited on.
class Lock
{
    CRITICAL_SECTION cs;

public:
    Lock(unsigned spinCount = 0);
    ~Lock();

    // Locking functions.
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    // Locker class, used for automatic locking
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

// Win32 wait condition implementation: a queue of event entries, one per waiter.
class WaitConditionImpl
{
    // Event pool entries for extra events
    struct EventPoolEntry
    {
        void*           hEvent;
        EventPoolEntry* pNext;
        EventPoolEntry* pPrev;
    };

    Lock                WaitQueueLoc;
    // Stores free events that can be used later
    EventPoolEntry*     pFreeEventList;
    // A queue of waiting objects to be signaled
    EventPoolEntry*     pQueueHead;
    EventPoolEntry*     pQueueTail;

    // Queue operations
    EventPoolEntry* QueuePop()
    {
        EventPoolEntry* pentry = pQueueHead;

        // No items, null pointer
        if (pentry)
        {
            // More items after this one? just grab the first item
            if (pQueueHead->pNext)
            {
                pQueueHead        = pentry->pNext;
                pQueueHead->pPrev = 0;
            }
            else
            {
                // Last item left
                pQueueTail    =
                pQueueHead    = 0;
            }
        }
        return pentry;
    }

public:
    WaitConditionImpl();
    ~WaitConditionImpl();

    // Notify a condition, releasing at most one object waiting
    void Notify()
    {
        Lock::Locker lock(&WaitQueueLoc);

        // Pop last entry & signal it
        EventPoolEntry* pentry = QueuePop();
        if (pentry)
            SetEvent(pentry->hEvent);
    }
};

class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    // Notification
    void Notify();
};

// src: PC_PDB_2019 0x14203fb80
void WaitCondition::Notify()
{
    pImpl->Notify();
}

}
}   // namespace ns_Scaleform_WaitCondition_Notify

// @f4 0x14203fbe0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:544
namespace ns_Scaleform_WaitConditionImpl_Notify {
struct WaitConditionImpl;
struct EventPoolEntry;
struct Object3;
struct Object4;

struct WaitConditionImpl
{
    int8_t pad0[0x30];
    EventPoolEntry* m30; // +0x30
    void* m38; // +0x38
    void Scaleform_WaitConditionImpl_Notify();
};

struct EventPoolEntry
{
    bool pad0[0x8u];
    Object3* m8; // +0x8
};

struct Object3
{
    char pad0[0x10];
    void* m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall SetEvent(void*);

void WaitConditionImpl::Scaleform_WaitConditionImpl_Notify()
{
    EnterCriticalSection(this);
    EventPoolEntry* hoist0 = this->m30;
    if (0 != hoist0)
    {
        Object4* value4;
        if ((&hoist0->m8)[0] != 0) {
            Object3* __restrict hoist1 = this->m30->m8;
            this->m30 = (EventPoolEntry*)hoist1;
            hoist1->m10 = 0;
        } else {
            this->m30 = 0;
            this->m38 = 0;
            value4 = (Object4*)(((&this->m30)[0]));
        }
        value4 = (Object4*)(hoist0);
        auto t1 = value4->m0;
        SetEvent(t1);
    }
    LeaveCriticalSection(this);
}
}   // namespace ns_Scaleform_WaitConditionImpl_Notify

// @f4 0x14203fc30  Scaleform/kernel/SF_ThreadsWinAPI.cpp:592
namespace ns_Scaleform_WaitCondition_NotifyAll {
struct WaitCondition;

struct WaitCondition
{
    void* pImpl; // +0x0
    void NotifyAll();
};

void Scaleform_WaitConditionImpl_NotifyAll(void*);

void WaitCondition::NotifyAll()
{
    Scaleform_WaitConditionImpl_NotifyAll(pImpl);
}
}   // namespace ns_Scaleform_WaitCondition_NotifyAll

// @f4 0x14203fc40  Scaleform/kernel/SF_ThreadsWinAPI.cpp:555
namespace ns_Scaleform_WaitConditionImpl_NotifyAll {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        UPInt GetSize() const { return pTable ? pTable->EntryCount : 0; }

        template <class K>
        __declspec(noalias) void RemoveAlt(const K& key);

        TableType* pTable;
    };

    class Mutex;
    class Thread;

    class MutexImpl
    {
    public:
        void DoLock()
        {
            if (::WaitForSingleObject(hMutexOrSemaphore, INFINITE) != WAIT_OBJECT_0)
                return;
            LockCount++;
        }
        void Unlock(Mutex* pmutex);

        HANDLE hMutexOrSemaphore;
        bool Recursive;
        unsigned LockCount;
    };

    // stand-in: only the implementation pointer is reached here
    class Mutex
    {
    public:
        class Locker
        {
        public:
            Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };

        void DoLock() { pImpl->DoLock(); }
        void Unlock() { pImpl->Unlock(this); }

        void* unk00[4];
        MutexImpl* pImpl;
    };

    class WaitConditionImpl
    {
    public:
        struct EventPoolEntry
        {
            HANDLE hEvent;
            EventPoolEntry* pNext;
            EventPoolEntry* pPrev;
        };

        EventPoolEntry* PopHead()
        {
            EventPoolEntry* pentry = pQueueHead;
            if (pentry)
            {
                if (pQueueHead->pNext)
                {
                    pQueueHead = pentry->pNext;
                    pQueueHead->pPrev = 0;
                }
                else
                {
                    pQueueHead = 0;
                    pQueueTail = 0;
                }
            }
            return pentry;
        }
        void NotifyAll();
        void Notify()
        {
            ::EnterCriticalSection(&WaitQueueLoc);
            EventPoolEntry* pentry = pQueueHead;
            if (pentry)
            {
                if (pQueueHead->pNext)
                {
                    pQueueHead = pentry->pNext;
                    pQueueHead->pPrev = 0;
                }
                else
                {
                    pQueueHead = 0;
                    pQueueTail = 0;
                }
                ::SetEvent(pentry->hEvent);
            }
            ::LeaveCriticalSection(&WaitQueueLoc);
        }

        CRITICAL_SECTION WaitQueueLoc;
        char unk28[8];
        EventPoolEntry* pQueueHead;
        EventPoolEntry* pQueueTail;
    };

    class WaitCondition
    {
    public:
        void Notify() { pImpl->Notify(); }

        WaitConditionImpl* pImpl;
    };

    class ThreadList
    {
    public:
        struct ThreadHashOp
        {
            UPInt operator()(const Thread* ptr) const { return (UPInt)ptr; }
        };

    private:
        void removeThread(Thread* pthread);

        HashSetBase<Thread*, ThreadHashOp, ThreadHashOp, AllocatorGH<Thread*, 2>, HashsetCachedEntry<Thread*, ThreadHashOp> > ThreadSet;
        Mutex ThreadMutex;
        WaitCondition ThreadsEmpty;
    };

    // src: PC_PDB_2019 0x14203fc40
    void WaitConditionImpl::NotifyAll()
    {
        ::EnterCriticalSection(&WaitQueueLoc);
        EventPoolEntry* pentry = PopHead();
        while (pentry)
        {
            ::SetEvent(pentry->hEvent);
            pentry = PopHead();
        }
        ::LeaveCriticalSection(&WaitQueueLoc);
    }
}
}   // namespace ns_Scaleform_WaitConditionImpl_NotifyAll

// @f4 0x14203fcd0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:676
// Empty stub: returns immediately without touching any state.
void Scaleform_Thread_OnExit() {
}

// @f4 0x14203fce0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:797
namespace ns_Scaleform_Thread_PRun {
extern "C" __declspec(dllimport) unsigned long __stdcall SuspendThread(void* hThread);

namespace Scaleform {

template <class T>
struct AtomicInt
{
    volatile T Value;

    T ExchangeAdd_Sync(T val) { return (T)_InterlockedExchangeAdd((long*)&Value, (long)val); }
    void And_Sync(T val)
    {
        T oldValue;
        do { oldValue = Value; } while (_InterlockedCompareExchange((long*)&Value, (long)(oldValue & val), (long)oldValue) != (long)oldValue);
    }
    operator T() const { return Value; }
};

class Waitable
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual int Run();
    char pad08[0x30 - 0x8];
};

class Thread : public Waitable
{
public:
    AtomicInt<unsigned long> ThreadFlags;   // 0x30
    AtomicInt<long> SuspendCount;           // 0x34
    unsigned __int64 StackSize;             // 0x38
    int Processor;                          // 0x40
    int Priority;                           // 0x44
    void* ThreadHandle;                     // 0x48
    void* IdValue;                          // 0x50
    int ExitCode;                           // 0x58

    int PRun();
};

// src: PC_PDB_2019 0x14203fce0
int Thread::PRun()
{
    if (ThreadFlags & 8)
    {
        if (ThreadFlags & 1)
        {
            if (SuspendThread(ThreadHandle) != (unsigned long)-1)
                SuspendCount.ExchangeAdd_Sync(1);
        }
        ThreadFlags.And_Sync(~8u);
    }
    ExitCode = Run();
    return ExitCode;
}

}
}   // namespace ns_Scaleform_Thread_PRun

// @f4 0x14203fe10  Scaleform/kernel/SF_ThreadsWinAPI.cpp:59
// Empty stub: returns immediately without touching any state.
void Scaleform_Mutex_AreadyLockedAcquireInterface_Release() {
}

// @f4 0x14203fe20  Scaleform/kernel/SF_ThreadsWinAPI.cpp:372
namespace ns_Scaleform_WaitConditionImpl_ReleaseEvent {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void *);

void Scaleform_WaitConditionImpl_ReleaseEvent(int64_t self,uint64_t *pevent)
{
  uint64_t value1;

  ResetEvent((void *)(*pevent));
  value1 = *(uint64_t *)(self + 0x28);
  pevent[2] = 0;
  pevent[1] = value1;
  *(uint64_t **)(self + 0x28) = pevent;
  return;
}
}   // namespace ns_Scaleform_WaitConditionImpl_ReleaseEvent

// @f4 0x14203fe70  Scaleform/kernel/SF_ThreadsWinAPI.cpp:972
namespace ns_Scaleform_Thread_Resume {
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void* hThread);

namespace Scaleform {

typedef int32_t SInt32;
typedef uint32_t UInt32;

template <class T>
class AtomicInt {
public:
    operator T() const { return Value; }
    T ExchangeAdd_Sync(T delta) { return _InterlockedExchangeAdd(&Value, delta); }

    volatile T Value;
};

class Waitable {
public:
    virtual ~Waitable();

    void* pHandlers;
    void* pHandlersLock;
};

class AcquireInterface {
public:
    virtual ~AcquireInterface();
};

class Thread : public Waitable, public AcquireInterface {
public:
    enum {
        SF_THREAD_STARTED = 0x01
    };

    bool Resume();

    void* ThreadFunction;
    void* UserHandle;
    AtomicInt<unsigned long> ThreadFlags;
    AtomicInt<long> SuspendCount;
    size_t StackSize;
    int Processor;
    int Priority;
    void* ThreadHandle;
    void* IdValue;
    int ExitCode;
};

// src: PC_PDB_2019 0x14203fe70
bool Thread::Resume() {
    if ((ThreadFlags & SF_THREAD_STARTED) == 0) {
        return 0;
    }
    SInt32 oldCount = SuspendCount.ExchangeAdd_Sync(-1);
    if (oldCount >= 1) {
        if (oldCount == 1) {
            if (::ResumeThread(ThreadHandle) != 0xFFFFFFFF) {
                return 1;
            }
        } else {
            return 1;
        }
    }
    return 0;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_Thread_Resume

// @f4 0x14203feb0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:671
struct CallbackHolder
{
    uint8_t unk00[0x20];
    void (*callback)(void* self, void* context);
    void* context;
};

void Scaleform_Thread_Run(CallbackHolder* holder)
{
    void (*callback)(void*, void*) = holder->callback;
    if (callback == 0)
        return;
    callback(holder, holder->context);
}

// @f4 0x14203fed0  Scaleform/kernel/sf_hash.h:163
namespace ns_Scaleform_HashsetCachedEntry_SetCachedHash {
// src: PC_PDB_2019 0x14203fed0

namespace Scaleform
{
class Thread;

namespace ThreadList
{
struct ThreadHashOp;
}

template <class Entry, class HashOp>
class HashsetCachedEntry
{
    void* m_pEntry;                 // entry storage
    unsigned __int64 m_CachedHash;  // cached hash of the entry

public:
    void SetCachedHash(unsigned __int64 hashValue)
    {
        m_CachedHash = hashValue;
    }
};
} // namespace Scaleform

template class Scaleform::HashsetCachedEntry<Scaleform::Thread*, Scaleform::ThreadList::ThreadHashOp>;
}   // namespace ns_Scaleform_HashsetCachedEntry_SetCachedHash

// @f4 0x14203fee0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:836
namespace ns_Scaleform_Thread_SetExitFlag {
namespace Scaleform {

struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    struct FullSync { };

    static bool CompareAndSet_NoSync(volatile T* p, T c, T val)
    {
        return _InterlockedCompareExchange(p, val, c) == c;
    }
};

template <class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::FullSync O_FullSync;

    static bool CompareAndSet_Sync(volatile O_T* p, O_T c, O_T val)
    {
        O_FullSync sync;
        (void)sync;
        return O::CompareAndSet_NoSync(p, c, val);
    }
};

template <int size> struct AtomicOpsRaw;
template <> struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl> { };

template <class C>
struct AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;

    union C2T_union { C c; T t; };

    static bool CompareAndSet_Sync(volatile C* p, C c, C val)
    {
        C2T_union u, cu;
        u.c = val;
        cu.c = c;
        return Ops::CompareAndSet_Sync((T*)p, cu.t, u.t);
    }
};

template <class C>
class AtomicValueBase
{
protected:
    typedef AtomicOps<C> Ops;

public:
    volatile C Value;

    bool CompareAndSet_Sync(C c, C val) { return Ops::CompareAndSet_Sync(&Value, c, val); }
};

template <class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    T operator&=(T arg)
    {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp & arg;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
    T operator|=(T arg)
    {
        T comp, newVal;
        do {
            comp = this->Value;
            newVal = comp | arg;
        } while (!this->CompareAndSet_Sync(comp, newVal));
        return newVal;
    }
};

class Waitable
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    char pad08[0x30 - 0x8];
};

class Thread : public Waitable
{
public:
    AtomicInt<unsigned long> ThreadFlags;   // 0x30
    void SetExitFlag(bool exitFlag);
};

// src: PC_PDB_2019 0x14203fee0
void Thread::SetExitFlag(bool exitFlag)
{
    if (exitFlag)
        ThreadFlags |= 0x10;
    else
        ThreadFlags &= (unsigned long)~0x10;
}

}
}   // namespace ns_Scaleform_Thread_SetExitFlag

// @f4 0x14203ff20  Scaleform/kernel/SF_ThreadsWinAPI.cpp:1048
// Empty stub: returns immediately without touching any state.
void Scaleform_Thread_SetThreadName() {
}

// @f4 0x14203ff30  Scaleform/kernel/SF_ThreadsWinAPI.cpp:1032
namespace ns_Scaleform_Thread_Sleep {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);

uint8_t Scaleform_Thread_Sleep(unsigned int secs)
{
  Sleep((uint32_t)(secs * 1000));
  return 1;
}
}   // namespace ns_Scaleform_Thread_Sleep

// @f4 0x14203ff50  Scaleform/kernel/SF_ThreadsWinAPI.cpp:919
namespace ns_Scaleform_Thread_Start {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" uintptr_t __cdecl _beginthreadex(void* security, unsigned stackSize, unsigned (__stdcall* start)(void*), void* arg, unsigned flags, unsigned* threadId);
extern "C" bool Scaleform_Waitable_Wait(void* self, unsigned delay);
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_ThreadList_AddRunningThread(void* thread);
extern "C" void Scaleform_ThreadList_removeThread(void* list, void* thread);
extern unsigned __int64 Scaleform_ThreadList_pRunningThreads;

namespace Scaleform {

unsigned int Thread_Win32StartFn(void* thread);

class __declspec(novtable) Thread {
public:
    enum ThreadState {
        NotRunning = 0,
        Running = 1,
        Suspended = 8
    };

    // src: PC_PDB_2019 0x14203ff50
    virtual bool Start(ThreadState initialState);
};

typedef volatile int32_t AtomicS32;
typedef volatile uint32_t AtomicU32;

static inline void* FieldPtr(void* base, uintptr_t offset)
{
    return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(base) + offset);
}

static inline uint32_t Load32(void* base, uintptr_t offset)
{
    return *reinterpret_cast<AtomicU32*>(FieldPtr(base, offset));
}

static inline int32_t LoadS32(void* base, uintptr_t offset)
{
    return *reinterpret_cast<AtomicS32*>(FieldPtr(base, offset));
}

static inline void* LoadPtr(void* base, uintptr_t offset)
{
    return *reinterpret_cast<void**>(FieldPtr(base, offset));
}

static inline void Store32(void* base, uintptr_t offset, uint32_t value)
{
    *reinterpret_cast<uint32_t*>(FieldPtr(base, offset)) = value;
}

static inline void StoreAtomic(void* base, uintptr_t offset, uint32_t value)
{
    *reinterpret_cast<AtomicU32*>(FieldPtr(base, offset)) = value;
}

static inline void StorePtr(void* base, uintptr_t offset, void* value)
{
    *reinterpret_cast<void**>(FieldPtr(base, offset)) = value;
}

// src: PC_PDB_2019 0x14203ff50
bool Thread::Start(ThreadState initialState)
{
    void* self = this;

    if (initialState == NotRunning)
        return false;

    if (LoadS32(self, 0x34) > 0 || (Load32(self, 0x30) & 1) != 0) {
        if (!Scaleform_Waitable_Wait(self, 0xFFFFFFFFu))
            return false;
    }

    void* handle = LoadPtr(self, 0x48);
    if (handle) {
        CloseHandle(handle);
        StorePtr(self, 0x48, nullptr);
    }

    Scaleform_RefCountImpl_AddRef(self);
    Scaleform_ThreadList_AddRunningThread(self);

    Store32(self, 0x58, 0);
    StoreAtomic(self, 0x34, 0);
    StoreAtomic(self, 0x30, initialState == Running ? 1u : 8u);

    void* newHandle = reinterpret_cast<void*>(_beginthreadex(
        0, Load32(self, 0x38), Thread_Win32StartFn,
        self, 0, reinterpret_cast<unsigned*>(FieldPtr(self, 0x50))));
    StorePtr(self, 0x48, newHandle);

    if (!newHandle) {
        StoreAtomic(self, 0x30, 0);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        Scaleform_RefCountImpl_Release(self);
        Scaleform_ThreadList_removeThread(reinterpret_cast<void*>(Scaleform_ThreadList_pRunningThreads), self);
        return false;
    }

    return true;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_Thread_Start

// @f4 0x142040090  Scaleform/kernel/SF_ThreadsWinAPI.cpp:955
namespace ns_Scaleform_Thread_Suspend {
extern "C" __declspec(dllimport) unsigned long __stdcall SuspendThread(void* hThread);

namespace Scaleform {

typedef int32_t SInt32;
typedef uint32_t UInt32;

template <class T>
class AtomicInt {
public:
    operator T() const { return Value; }
    T ExchangeAdd_Sync(T delta) { return _InterlockedExchangeAdd(&Value, delta); }

    volatile T Value;
};

class Waitable {
public:
    virtual ~Waitable();

    void* pHandlers;
    void* pHandlersLock;
};

class AcquireInterface {
public:
    virtual ~AcquireInterface();
};

class Thread : public Waitable, public AcquireInterface {
public:
    enum {
        SF_THREAD_STARTED = 0x01
    };

    bool Suspend();

    void* ThreadFunction;
    void* UserHandle;
    AtomicInt<unsigned long> ThreadFlags;
    AtomicInt<long> SuspendCount;
    size_t StackSize;
    int Processor;
    int Priority;
    void* ThreadHandle;
    void* IdValue;
    int ExitCode;
};

// src: PC_PDB_2019 0x142040090
bool Thread::Suspend() {
    if ((ThreadFlags & SF_THREAD_STARTED) == 0) {
        return 0;
    }
    if (::SuspendThread(ThreadHandle) != 0xFFFFFFFF) {
        SuspendCount.ExchangeAdd_Sync(1);
        return 1;
    }
    return 0;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_Thread_Suspend

// @f4 0x142040200  Scaleform/kernel/SF_ThreadsWinAPI.cpp:251
namespace ns_Scaleform_Mutex_TryAcquire {
struct LockObject
{
    HANDLE handle;
    uint32_t unk08;
    uint32_t count;
};

struct Mutex
{
    void* unk00;
    LockObject* lock;
};

bool Scaleform_Mutex_TryAcquire(Mutex* holder)
{
    LockObject* lock = holder->lock;
    if (WaitForSingleObject(lock->handle, 0) != WAIT_OBJECT_0)
        return false;
    ++lock->count;
    return true;
}
}   // namespace ns_Scaleform_Mutex_TryAcquire

// @f4 0x142040230  Scaleform/kernel/SF_ThreadsWinAPI.cpp:65
namespace ns_Scaleform_Mutex_AreadyLockedAcquireInterface_TryAcquire {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class AcquireInterface
{
public:
    virtual void* unknown000(unsigned int) { return 0; }
    virtual bool unknown008() { return false; }
    virtual bool unknown010() { return false; }
    virtual bool unknown018() { return false; }
    virtual bool unknown020() { return false; }
    virtual void unknown028() { }
    virtual void unknown030(unsigned int) { }
};

class Mutex
{
public:
    uint8_t unknown000[0x18];
    AcquireInterface unknown018;
};

class Mutex_AreadyLockedAcquireInterface
{
public:
    uint8_t unknown000[8];
    Mutex* pMutex;
};

}

bool Scaleform_Mutex_AreadyLockedAcquireInterface_TryAcquire(Scaleform::Mutex_AreadyLockedAcquireInterface* object)
{
    return object->pMutex->unknown018.unknown010();
}
}   // namespace ns_Scaleform_Mutex_AreadyLockedAcquireInterface_TryAcquire

// @f4 0x142040240  Scaleform/kernel/SF_Threads.h:872
namespace ns_Scaleform_Thread_TryAcquire {
// addr: 0x142040240
// src: reasoned

namespace Scaleform {

struct VTable {
    void* m_slots[2];
};

struct Base {
    VTable* m_vptr;
    unsigned char m_pad[0x10];
};

}  // namespace Scaleform

using Scaleform::Base;

bool Scaleform_Thread_TryAcquire(Base* self)
{
    Base* base = (Base*)((char*)self - 0x18);
    return ((bool (*)(Base*))base->m_vptr->m_slots[1])(base);
}
}   // namespace ns_Scaleform_Thread_TryAcquire

// @f4 0x142040250  Scaleform/kernel/SF_ThreadsWinAPI.cpp:260
extern void Scaleform_MutexImpl_Unlock(uint64_t, uint64_t);

uint8_t Scaleform_Mutex_TryAcquireCancel(int64_t self)
{
  Scaleform_MutexImpl_Unlock((uint64_t)(*(uint64_t *)(self + 8)), (uint64_t)(self + -0x18));
  return 1;
}

// @f4 0x142040270  Scaleform/kernel/SF_ThreadsWinAPI.cpp:67
namespace ns_Scaleform_Mutex_AreadyLockedAcquireInterface_TryAcquireCancel {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{

struct Mutex;

class Mutex_AreadyLockedAcquireInterface
{
public:
    virtual void unknown000();
    virtual bool unknown008();
    virtual bool unknown010();
    virtual bool unknown018();
    virtual bool unknown020();
    virtual void unknown028();
    virtual void unknown030();
    Mutex* pMutex;
};

struct Mutex
{
    uint8_t unknown000[0x18];
    Mutex_AreadyLockedAcquireInterface acquireInterface;
};

}

bool Scaleform_Mutex_AreadyLockedAcquireInterface_TryAcquireCancel(Scaleform::Mutex_AreadyLockedAcquireInterface* object)
{
    Scaleform::Mutex* mutex = object->pMutex;
    return mutex->acquireInterface.unknown020();
}
}   // namespace ns_Scaleform_Mutex_AreadyLockedAcquireInterface_TryAcquireCancel

// @f4 0x142040280  Scaleform/kernel/SF_ThreadsWinAPI.cpp:255
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Mutex_TryAcquireCommit()
{
    return true;
}

// @f4 0x142040290  Scaleform/kernel/SF_ThreadsWinAPI.cpp:66
namespace ns_Scaleform_Mutex_AreadyLockedAcquireInterface_TryAcquireCommit {
struct VTable {
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* VTMethods_Data_Policy_Capacity;
};

struct Mutex {
    void* unk00;
    void* unk08;
    void* unk10;
    VTable* vtable;
};

struct Mutex_AreadyLockedAcquireInterface {
    void* unk00;
    Mutex* pMutex;
};

void Scaleform_Mutex_AreadyLockedAcquireInterface_TryAcquireCommit(Mutex_AreadyLockedAcquireInterface* self)
{
    Mutex* inner = self->pMutex;
    VTable* vtable = inner->vtable;
    typedef void (*VirtualMethod)(VTable**);
    reinterpret_cast<VirtualMethod>(vtable->VTMethods_Data_Policy_Capacity)(&inner->vtable);
}
}   // namespace ns_Scaleform_Mutex_AreadyLockedAcquireInterface_TryAcquireCommit

// @f4 0x1420402a0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:224
namespace ns_Scaleform_Mutex_TryLock {
struct MutexImpl
{
    HANDLE handle;
    uint32_t unk08;
    uint32_t count;
};

struct Mutex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    MutexImpl* lock;
    bool TryLock();
};

bool Mutex::TryLock()
{
    MutexImpl* lock = this->lock;
    if (WaitForSingleObject(lock->handle, 0) != WAIT_OBJECT_0)
        return false;
    ++lock->count;
    return true;
}
}   // namespace ns_Scaleform_Mutex_TryLock

// @f4 0x1420402d0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:140
namespace ns_Scaleform_MutexImpl_TryLock {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
namespace Scaleform {
class MutexImpl {
public:
    bool TryLock();
    void* hMutexOrSemaphore;   // 00
    bool Recursive;            // 08
    unsigned LockCount;        // 0c
};
}

// src: PC_PDB_2019 0x1420402d0
bool Scaleform::MutexImpl::TryLock() {
    if (WaitForSingleObject(hMutexOrSemaphore, 0) != 0)
        return false;
    LockCount++;
    return true;
}
}   // namespace ns_Scaleform_MutexImpl_TryLock

// @f4 0x142040300  Scaleform/kernel/SF_ThreadsWinAPI.cpp:228
namespace ns_Scaleform_Mutex_Unlock {
struct Mutex;

struct Mutex
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void Unlock();
};

void Scaleform_MutexImpl_Unlock(void*, void*);

void Mutex::Unlock()
{
    Scaleform_MutexImpl_Unlock(m20, this);
}
}   // namespace ns_Scaleform_Mutex_Unlock

// @f4 0x142040390  Scaleform/kernel/sf_alg.h:726
namespace ns_Scaleform_Alg_UpperBit {
// src: PC_PDB_2019 0x142040390
extern "C" const unsigned char Scaleform_Alg_UpperBitTable[256];

namespace Scaleform { namespace Alg {

unsigned char UpperBit(unsigned __int64 val)
{
    if (val & 0xFFFFFFFF00000000ULL)
    {
        if (val & 0xFFFF000000000000ULL)
        {
            return (val & 0xFF00000000000000ULL) ?
                Scaleform_Alg_UpperBitTable[(val >> 56)] + 56 :
                Scaleform_Alg_UpperBitTable[(val >> 48) & 0xFF] + 48;
        }
        return (val & 0xFF0000000000ULL) ?
            Scaleform_Alg_UpperBitTable[(val >> 40) & 0xFF] + 40 :
            Scaleform_Alg_UpperBitTable[(val >> 32) & 0xFF] + 32;
    }
    else
    {
        if (val & 0xFFFF0000ULL)
        {
            return (val & 0xFF000000ULL) ?
                Scaleform_Alg_UpperBitTable[(val >> 24)] + 24 :
                Scaleform_Alg_UpperBitTable[(val >> 16) & 0xFF] + 16;
        }
        return (val & 0xFF00ULL) ?
            Scaleform_Alg_UpperBitTable[(val >> 8) & 0xFF] + 8 :
            Scaleform_Alg_UpperBitTable[(val) & 0xFF];
    }
}

}}
}   // namespace ns_Scaleform_Alg_UpperBit

// @f4 0x142040470  Scaleform/kernel/SF_ThreadsWinAPI.cpp:583
namespace ns_Scaleform_WaitCondition_Wait {
struct WaitCondition;

struct WaitCondition
{
    void* m0; // +0x0
    void Wait();
};

void Scaleform_WaitConditionImpl_Wait(void*);

void WaitCondition::Wait()
{
    Scaleform_WaitConditionImpl_Wait(m0);
}
}   // namespace ns_Scaleform_WaitCondition_Wait

// @f4 0x142040480  Scaleform/kernel/SF_ThreadsWinAPI.cpp:458
namespace ns_Scaleform_WaitConditionImpl_Wait {
namespace Scaleform {

class Lock
{
public:
    CRITICAL_SECTION cs;

    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
};

class MutexImpl
{
public:
    HANDLE            hHandle;     // a mutex when Recursive, else a semaphore
    bool              Recursive;
    volatile unsigned LockCount;

    void DoLock()
    {
        if (WaitForSingleObject(hHandle, INFINITE) != WAIT_OBJECT_0)
            return;
        LockCount++;
    }
};

class Waitable
{
public:
    virtual ~Waitable();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown

    void CallWaitHandlers();
};

class AcquireInterface
{
public:
    virtual ~AcquireInterface();
};

class Mutex : public Waitable, public AcquireInterface
{
public:
    MutexImpl* pImpl;

    void DoLock() { pImpl->DoLock(); }
};

class WaitConditionImpl
{
public:
    struct EventPoolEntry
    {
        HANDLE          hEvent;
        EventPoolEntry* pNext;
        EventPoolEntry* pPrev;
    };

    Lock            WaitQueueLoc;
    EventPoolEntry* pFreeEventList;
    EventPoolEntry* pQueueHead;
    EventPoolEntry* pQueueTail;

    bool Wait(Mutex* pmutex, unsigned int delay);

private:
    EventPoolEntry* GetNewEvent();

    void ReleaseEvent(EventPoolEntry* pevent)   // reasoned name: undoes GetNewEvent
    {
        ResetEvent(pevent->hEvent);
        pevent->pNext = pFreeEventList;
        pevent->pPrev = 0;
        pFreeEventList = pevent;
    }
};

// src: PC_PDB_2019 0x142040480
bool WaitConditionImpl::Wait(Mutex* pmutex, unsigned int delay)
{
    bool result = false;
    unsigned lockCount = pmutex->pImpl->LockCount;

    if (lockCount == 0)
        return false;

    WaitQueueLoc.DoLock();
    EventPoolEntry* pentry = GetNewEvent();

    // Append the event to the end of the wait queue.
    if (pQueueTail)
    {
        pentry->pPrev = pQueueTail;
        pQueueTail->pNext = pentry;
        pentry->pNext = 0;
    }
    else
    {
        pentry->pPrev = 0;
        pentry->pNext = 0;
        pQueueHead = pentry;
    }
    pQueueTail = pentry;
    WaitQueueLoc.Unlock();

    // Fully release the mutex so others can take it while we wait.
    MutexImpl* pimpl = pmutex->pImpl;
    pimpl->LockCount = 0;
    if (pimpl->Recursive)
    {
        for (unsigned i = 0; i < lockCount; i++)
            ReleaseMutex(pmutex->pImpl->hHandle);
    }
    else
    {
        ReleaseSemaphore(pmutex->pImpl->hHandle, 1, 0);
    }
    pmutex->CallWaitHandlers();

    DWORD waitResult = WaitForSingleObject(pentry->hEvent, (delay == INFINITE) ? INFINITE : delay);

    WaitQueueLoc.DoLock();
    if (waitResult == WAIT_OBJECT_0 || waitResult == WAIT_ABANDONED)
    {
        result = true;
    }
    else
    {
        // Timed out: take the event out of the queue if it is still there.
        EventPoolEntry* p = pQueueHead;
        while (p)
        {
            if (p == pentry)
            {
                if (pentry->pPrev)
                    pentry->pPrev->pNext = pentry->pNext;
                else
                    pQueueHead = pentry->pNext;
                if (pentry->pNext)
                    pentry->pNext->pPrev = pentry->pPrev;
                else
                    pQueueTail = pentry->pPrev;
                break;
            }
            p = p->pNext;
        }
    }
    ReleaseEvent(pentry);
    WaitQueueLoc.Unlock();

    // Take the mutex back as many times as it was held.
    for (unsigned i = 0; i < lockCount; i++)
        pmutex->DoLock();

    return result;
}

}
}   // namespace ns_Scaleform_WaitConditionImpl_Wait

// @f4 0x142040640  Scaleform/kernel/SF_ThreadsWinAPI.cpp:722
namespace ns_Scaleform_ThreadList_addThread {
namespace Scaleform {

class Thread;
class Mutex;

class MutexImpl {
public:
    void* hMutexOrSemaphore;   // 0x00
    int Recursive;             // 0x08
    volatile unsigned int LockCount;    // 0x0c

    __forceinline void DoLock()
    {
        if (WaitForSingleObject(hMutexOrSemaphore, INFINITE) == WAIT_OBJECT_0)
            LockCount++;
    }
    void Scaleform_MutexImpl_Unlock(Mutex* pmutex) throw();   // MutexImpl::Unlock
};

class Mutex {
public:
    __int64 unk00[4];
    MutexImpl* pImpl;          // 0x20

    __forceinline void DoLock() { pImpl->DoLock(); }
    __forceinline void Unlock() { pImpl->Scaleform_MutexImpl_Unlock(this); }

    class Locker {
    public:
        Mutex* pMutex;
        __forceinline Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        __forceinline ~Locker() { pMutex->Unlock(); }
    };
};

// ThreadList::ThreadSet; add() only reads the key passed by reference (noalias)
class ThreadSet_t {
public:
    void* pTable;
    __declspec(noalias) void Scaleform_HashSetBase_add_Thread(void* pmemAddr, Thread* const& key, unsigned __int64 hashValue) throw();
};

// src: PC_PDB_2019 (layout)
class ThreadList {
public:
    ThreadSet_t ThreadSet;     // 0x00
    Mutex ThreadMutex;         // 0x08

    void addThread(Thread* pthread);
};

// src: PC_PDB_2019 0x142040640
void ThreadList::addThread(Thread* pthread)
{
    Mutex::Locker lock(&ThreadMutex);
    ThreadSet.Scaleform_HashSetBase_add_Thread(&ThreadSet, pthread, (reinterpret_cast<unsigned __int64>(pthread) >> 6) ^ reinterpret_cast<unsigned __int64>(pthread));
}

}
}   // namespace ns_Scaleform_ThreadList_addThread

// @f4 0x1420406c0  Scaleform/kernel/SF_ThreadsWinAPI.cpp:736
namespace ns_Scaleform_ThreadList_finishAllThreads {
namespace Scaleform {

class Mutex;

class MutexImpl {
public:
    void* hMutex;
    bool Recursive;
    unsigned int LockCount;

    __forceinline void DoLock() {
        if (WaitForSingleObject(hMutex, 0xFFFFFFFF) == 0) {
            LockCount++;
        }
    }

    void Unlock(Mutex* pmutex);
};

class WaitConditionImpl {
public:
    bool Wait(Mutex* pmutex, unsigned int delay) throw();
};

class Mutex {
public:
    char pad[0x20];
    MutexImpl* pImpl;

    __forceinline void DoLock() {
        pImpl->DoLock();
    }

    __forceinline void Unlock() {
        pImpl->Unlock(this);
    }

    class Locker {
    public:
        Mutex* pMutex;
        __forceinline Locker(Mutex* pmutex) : pMutex(pmutex) {
            pMutex->DoLock();
        }
        __forceinline ~Locker() {
            pMutex->Unlock();
        }
    };
};

class WaitCondition {
public:
    WaitConditionImpl* pImpl;

    __forceinline bool Wait(Mutex* pmutex, unsigned int delay = 0xFFFFFFFF) {
        return pImpl->Wait(pmutex, delay);
    }
};

template <int N>
class NewOverrideBase {
};

typedef struct {
    size_t EntryCount;
    size_t SizeMask;
} TableType;

template <class T>
class HashSet {
public:
    TableType* pTable;

    __forceinline size_t GetSize() const {
        return pTable ? pTable->EntryCount : 0;
    }
};

class Thread;

class ThreadList : public NewOverrideBase<2> {
public:
    HashSet<Thread*> ThreadSet; // 0x00
    Mutex ThreadMutex;          // 0x08
    WaitCondition ThreadsEmpty; // 0x30
    void* RootThreadId;         // 0x38

private:
// src: PC_PDB_2019 0x1420406c0
    void finishAllThreads();
};

void ThreadList::finishAllThreads() {
    Mutex::Locker lock(&ThreadMutex);
    while (ThreadSet.GetSize()) {
        ThreadsEmpty.Wait(&ThreadMutex);
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_ThreadList_finishAllThreads

// @f4 0x1420407e0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_Thread {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual void ContainsBlockImpl() = 0;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl() = 0;
    virtual void TryAllocateImpl() = 0;
    virtual void GetName() = 0;
    virtual void Allocate() = 0;
    virtual void Deallocate() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void TotalSize() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void ShouldTrySmallBlockPools() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

class Thread {};
class ThreadList {
public:
    struct ThreadHashOp {
        __forceinline uint64_t operator()(Thread* const& p) const {
            uint64_t v = reinterpret_cast<uint64_t>(p);
            return (v >> 6) ^ v;
        }
    };
};

typedef Thread* ValT;
typedef ThreadList::ThreadHashOp HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1420407e0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Thread
