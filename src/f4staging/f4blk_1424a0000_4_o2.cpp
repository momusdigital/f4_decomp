// src/f4staging/f4blk_1424a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x1424a4170
namespace f4m_1424a4170 {
struct Item48 {
    uint8_t unk00[0x48];
};

struct Arg2 {
    uint8_t unk00[0x08];
    Item48* items;
    uint8_t unk10[0x08];
    uint32_t count;
};

struct Obj {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4(uint32_t n) = 0;
};

extern void FUN_1424caee0(Item48* it, Obj* obj);

// src: reasoned from disassembly
bool FUN_1424a4170(Obj* obj, Arg2* a2) {
    uint32_t n = a2->count;
    obj->vfn4(n);
    for (uint32_t i = 0; i < n; ++i) {
        FUN_1424caee0(&a2->items[i], obj);
    }
    return true;
}
}   // namespace f4m_1424a4170

// @f4 0x1424a41d0
namespace f4m_1424a41d0 {
// Output stream; slot 4 writes a 32-bit count.
struct OutputStream
{
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void WriteCount(uint32_t count);
};

// One 0x48-byte record.
struct Record
{
    uint8_t data[0x48];
};

void FUN_1424caee0(Record* record, OutputStream* stream);

struct RecordArray
{
    Record* items;   // 0x00
    uint8_t pad08[8];
    uint32_t count;  // 0x10
};

// Writes the record count followed by every record.
bool FUN_1424a41d0(OutputStream* stream, RecordArray* records)
{
    uint32_t count = records->count;
    stream->WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_1424caee0(&records->items[i], stream);
    return true;
}
}   // namespace f4m_1424a41d0

// @f4 0x1424a4230
namespace f4m_1424a4230 {
class BSFixedString;
class BSPathingStreamWrite {
public:
    // The count overload writes four bytes in PathingStreamSaveGame (0x140f400d0).
    virtual bool DoWrite(uint32_t value) = 0;
    virtual bool DoWrite(int64_t value) = 0;
    virtual bool DoWrite(uint64_t value) = 0;
    virtual bool DoWrite(float value) = 0;
    virtual bool DoWrite(const BSFixedString& value) = 0;
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
    uint32_t capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
protected:
    const void* Data() const {
        return capacityAndLocalFlag & 0x80000000u ? local : heap;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](size_t index) const {
        return static_cast<const T*>(this->Data())[index];
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
};

class MovementMessage;
class BSVirtualPathingNode {
    // The copy constructor at 0x1424fb530 copies the location, then retains the message.
    BSPathingLocation location;
    BSTSmartPointer<MovementMessage> message;
public:
    void Write(BSPathingStreamWrite& stream) const;
};

namespace BSPathingStream {
    template <class T> struct Trait;
    template <class T, class Allocator> struct Trait<BSTArray<T, Allocator> > {
        static bool Write(BSPathingStreamWrite& stream, const BSTArray<T, Allocator>& array);
    };
}

typedef BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualNodes;

// src: PC_PDB_2019 0x1424a4230
template <>
bool BSPathingStream::Trait<VirtualNodes>::Write(BSPathingStreamWrite& stream, const VirtualNodes& nodes)
{
    const uint32_t count = nodes.size;
    stream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i)
        nodes[i].Write(stream);
    return true;
}
}   // namespace f4m_1424a4230

// @f4 0x1424a42c0
namespace f4m_1424a42c0 {
// src: reasoned name

void FUN_1424caee0(void*, void*);

bool FUN_1424a42c0(char* rcx, char* rdx)
{
    FUN_1424caee0(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424a42c0

// @f4 0x1424a42e0
namespace f4m_1424a42e0 {
// src: reasoned name

void FUN_1424fb880(void*, void*);

bool FUN_1424a42e0(char* rcx, char* rdx)
{
    FUN_1424fb880(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424a42e0

// @f4 0x1424a4370
namespace f4m_1424a4370 {
extern "C" int atexit(void (*)(void));
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern void* DAT_1458cd0a8;
extern void* DAT_1458cd0b0;
extern void* DAT_1458cd0b8;
extern uint8_t DAT_1458cd0c1;
extern uint32_t DAT_1458cd0c8;
extern void DAT_142b51850();

struct BSPathManagerTaskletThreadInfo
{
    uint8_t pad0[0x40];
    uint32_t threadId;
};

static bool QTaskletThreadIdMatches(uint32_t threadId)
{
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        DAT_1458cd0b0 = nullptr;
        DAT_1458cd0b8 = nullptr;
        DAT_1458cd0c1 = 0;
        DAT_1458cd0a8 = nullptr;
        atexit(&DAT_142b51850);
    }
    return threadId == ((BSPathManagerTaskletThreadInfo*)DAT_1458cd0a8)->threadId;
}

namespace BSPathManagerUtils {
    bool QIsTaskletThread();
}

// src: PC_PDB_2019 0x1424a4370
bool BSPathManagerUtils::QIsTaskletThread()
{
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        DAT_1458cd0b0 = nullptr;
        DAT_1458cd0b8 = nullptr;
        DAT_1458cd0c1 = 0;
        DAT_1458cd0a8 = nullptr;
        atexit(&DAT_142b51850);
    }
    return DAT_1458cd0a8 != nullptr && QTaskletThreadIdMatches(GetCurrentThreadId());
}
}   // namespace f4m_1424a4370

// @f4 0x1424a4430
namespace f4m_1424a4430 {
struct TargetStruct
{
    int32_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1424a4430(TargetStruct* self)
{
    self->unk00 = -1;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1424a4430

// @f4 0x1424a4450
namespace f4m_1424a4450 {
extern "C" long _InterlockedIncrement(long* addend);

struct RefCountedFirst
{
    uint8_t unknown000[8];
    long unknown008;
};

struct RefCountedSecond
{
    long unknown000;
};

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    RefCountedFirst* unknown008;
    RefCountedSecond* unknown010;
};

Object* FUN_1424a4450(Object* object, uint32_t value, RefCountedFirst** first, RefCountedSecond** second)
{
    object->unknown000 = value;
    object->unknown008 = *first;
    RefCountedFirst* firstRef = *first;
    if (firstRef != NULL)
        _InterlockedIncrement(&firstRef->unknown008);
    object->unknown010 = *second;
    RefCountedSecond* secondRef = *second;
    if (secondRef != NULL)
        _InterlockedIncrement(&secondRef->unknown000);
    return object;
}
}   // namespace f4m_1424a4450

// @f4 0x1424a4490
namespace f4m_1424a4490 {
struct RefCountedA_1424a4490
{
    void* vtable;
    long refCount;
};

struct RefCountedB_1424a4490
{
    long refCount;
};

struct SourceData_1424a4490
{
    uint32_t value;          
    RefCountedA_1424a4490* first;      
    RefCountedB_1424a4490* second;     
};

struct DestData_1424a4490
{
    uint32_t value;          
    RefCountedA_1424a4490* first;      
    RefCountedB_1424a4490* second;     
};

DestData_1424a4490* FUN_1424a4490(DestData_1424a4490* dest, const SourceData_1424a4490* src)
{
    dest->value = src->value;
    dest->first = src->first;
    RefCountedA_1424a4490* first = src->first;
    if (first)
        _InterlockedIncrement(&first->refCount);
    dest->second = src->second;
    RefCountedB_1424a4490* second = src->second;
    if (second)
        _InterlockedIncrement(&second->refCount);
    return dest;
}
}   // namespace f4m_1424a4490

// @f4 0x1424a44d0
namespace f4m_1424a44d0 {
extern "C" void FUN_14000d7d0(void* a, void* b);

struct RefCounted_1424a44d0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1424a44d0 {
    uint32_t unk00;
    uint32_t pad04;
    RefCounted_1424a44d0* ptr08;
    uint8_t unk10[0x10];
};

extern "C" Cls_1424a44d0* FUN_1424a44d0(Cls_1424a44d0* self, Cls_1424a44d0* other)
{
    self->unk00 = other->unk00;
    RefCounted_1424a44d0* src = other->ptr08;
    RefCounted_1424a44d0* dst = self->ptr08;
    if (src != dst) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (dst != nullptr) {
            if (_InterlockedDecrement(&dst->refCount) == 0) {
                void** vt = dst->vtable;
                typedef void (*DtorFn)(RefCounted_1424a44d0*, int);
                reinterpret_cast<DtorFn>(vt[0])(dst, 1);
            }
        }
    }
    FUN_14000d7d0(&self->unk10, &other->unk10);
    return self;
}
}   // namespace f4m_1424a44d0

// @f4 0x1424a4540
namespace f4m_1424a4540 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1424a4540 {
    uint8_t unk00[8];
    uint8_t sub8[0x28];
    BSSpinLock lock;
};

extern "C" void FUN_1424aa720(void* sub, void* arg);

bool FUN_1424a4540(Obj_1424a4540* self, void* arg) {
    LockGuard guard(&self->lock);
    FUN_1424aa720(self->sub8, arg);
    return true;
}
}   // namespace f4m_1424a4540

// @f4 0x1424a45c0
namespace f4m_1424a45c0 {
// src: reasoned name unknown; kept as the placeholder.
// Runs FUN_1424aa720 on the inner object only if the spin lock can be taken without waiting; returns whether it ran.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

inline bool TryLock1424a45c0(BSSpinLock& lock)
{
    uint32_t thread = GetCurrentThreadId();
    bool locked;
    if (lock.owningThread == thread)
    {
        _InterlockedIncrement((long*)&lock.lockCount);
        locked = true;
    }
    else
    {
        locked = _InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) == 0;
        if (locked)
        {
            lock.owningThread = thread;
            _mm_mfence();
        }
    }
    return locked;
}

inline void Unlock1424a45c0(BSSpinLock& lock)
{
    uint32_t count = lock.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

struct Inner1424a45c0
{
    void FUN_1424aa720(void* argument);
};

struct Owner1424a45c0
{
    void* unk00;
    Inner1424a45c0 inner;
    uint8_t unk09[0x30 - 0x09];
    BSSpinLock lock;

    bool FUN_1424a45c0(void* argument);
};

bool Owner1424a45c0::FUN_1424a45c0(void* argument)
{
    bool locked = TryLock1424a45c0(lock);
    if (locked)
    {
        inner.FUN_1424aa720(argument);
        Unlock1424a45c0(lock);
    }
    return locked;
}
}   // namespace f4m_1424a45c0

// @f4 0x1424a4830
namespace f4m_1424a4830 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields8And10And19And0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    fields[25] = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    return fields;
}
}   // namespace f4m_1424a4830

// @f4 0x1424a49e0
namespace f4m_1424a49e0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

void FUN_141b0f450(void* manager, int* state) throw();

struct ScopedMemoryContext_1424a49e0
{
    explicit ScopedMemoryContext_1424a49e0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1424a49e0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// worker thread object (dtor at 0x1424a6cd0)
class Worker_FUN_1424a6cd0
{
public:
    ~Worker_FUN_1424a6cd0() throw();

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    char pad00[0x60];
    void* wakeEvent;    // 0x60
    void* thread;       // 0x68
    char pad70[4];
    bool running;       // 0x74
    bool quit;          // 0x75
};

struct WorkerHolder_1424a49e0
{
    Worker_FUN_1424a6cd0* worker;

    void FUN_1424a49e0();
};

// Stops the worker thread, waits for it to exit and frees it.
void WorkerHolder_1424a49e0::FUN_1424a49e0()
{
    ScopedMemoryContext_1424a49e0 context(0x4a);
    Worker_FUN_1424a6cd0* w = worker;
    w->running = false;
    SetEvent(w->wakeEvent);
    w->quit = true;
    SetEvent(w->wakeEvent);
    WaitForSingleObjectEx(w->thread, 0xffffffff, 0);
    delete worker;
    worker = 0;
}
}   // namespace f4m_1424a49e0

// @f4 0x1424a4e90
namespace f4m_1424a4e90 {
// Under memory context 8, hands the block to one of the owner's two allocators (+0x100 when the flag is set,
// +0x2e00 otherwise) through its virtual slot 1; always returns true. Real name unknown.

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void Release(void* block);

    void ReleaseBlock(void* block) throw() { Release(block); }
};

struct AllocatorPair
{
    char unk0000[0x100];
    BlockAllocator first;                     // 0100
    char unk0108[0x2e00 - 0x108];
    BlockAllocator second;                    // 2e00
};

struct AllocatorOwner
{
    bool FUN_1424a4e90(void* block, bool useFirst);

    AllocatorPair* allocators;
};

bool AllocatorOwner::FUN_1424a4e90(void* block, bool useFirst)
{
    MemoryContextScope scope(8);
    BlockAllocator& allocator = useFirst ? allocators->first : allocators->second;
    allocator.ReleaseBlock(block);
    return true;
}
}   // namespace f4m_1424a4e90

// @f4 0x1424a4f00
namespace f4m_1424a4f00 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext
{
    uint32_t value;
};

struct Pool
{
    virtual ~Pool();
    virtual void Unk01(void* block);
};

struct PoolSet
{
    uint8_t unk0000[0x100];
    Pool primary;
    uint8_t unk0108[0x2cf8];
    Pool secondary;
};

struct PoolOwner
{
    PoolSet* pools;

    bool FUN_1424a4f00(void* block, bool usePrimary);
};

bool PoolOwner::FUN_1424a4f00(void* block, bool usePrimary)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 8;
    Pool* pool = usePrimary ? &pools->primary : &pools->secondary;
    pool->Unk01(block);
    DAT_146a8c9c0 = saved.value;
    return true;
}
}   // namespace f4m_1424a4f00

// @f4 0x1424a4f70
namespace f4m_1424a4f70 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1424a75f0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1424a4f70(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x4a;
	FUN_1424a75f0(apThis->u0, auiArg1, auiArg2, auiArg3, auiArg4);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_1424a4f70

// @f4 0x1424a4fd0
namespace f4m_1424a4fd0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1424a7730(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void FUN_1424a4fd0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned char auiArg5)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x4a;
	FUN_1424a7730(apThis->u0, auiArg1, auiArg2, auiArg3, auiArg4, (unsigned char)((unsigned char)auiArg5));
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_1424a4fd0
