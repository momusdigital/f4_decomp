// src/f4staging/f4blk_141b80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141b8b030
namespace f4m_141b8b030 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141b8b030(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141b8b030

// @f4 0x141b8b050
namespace f4m_141b8b050 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b8b050: construct the array allocator and base, then return it.
void* FUN_141b8b050(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b8b050

// @f4 0x141b8b0d0
namespace f4m_141b8b0d0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B8B0D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B8B0D0();
};

// Starts unlocked with empty lists.
LockedLists141B8B0D0::LockedLists141B8B0D0() : flag(false)
{
}
}   // namespace f4m_141b8b0d0

// @f4 0x141b8b280
namespace f4m_141b8b280 {
namespace BSResource {
namespace CacheDrive {
struct CacheContext;
class Task;
}
}
uint8_t * FUN_141b8b280(uint8_t *self,uint8_t *a1,uint32_t *a2, uint8_t *a3, uint32_t a4,uint32_t *a5);
namespace BSResource {
namespace CacheDrive {
class Task {
public:
    void Cache(BSResource::CacheDrive::CacheContext &);
};
}
}

extern int DAT_145c08c80;
extern int DAT_145c08c84;
extern uint8_t DAT_145c08c88;

extern "C" __declspec(dllimport) uint8_t * __stdcall CreateEventA(uint8_t *, int, int, char *);
extern "C" __declspec(dllimport) uint8_t * __stdcall CreateMutexA(uint8_t *, int, char *);
extern "C" __declspec(dllimport) uint8_t * __stdcall OpenEventA(uint32_t, int, char *);
extern "C" __declspec(dllimport) uint8_t * __stdcall OpenMutexA(uint32_t, int, char *);
extern "C" __declspec(dllimport) uint8_t * __stdcall VirtualAlloc(uint8_t *, uint64_t, uint32_t, uint32_t);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(uint8_t *, uint32_t);

uint8_t * FUN_141b8b280(uint8_t *self,uint8_t *a1,uint32_t *a2, uint8_t *a3, uint32_t a4,uint32_t *a5)
{
    int *v1;
    uint32_t v2;
    uint8_t * v3;
    uint8_t * v4;

    *(uint8_t **)self = a1;
    *(uint64_t *)(self + 0x10) = 0;
    v2 = 0x40000;
    *(uint32_t *)(self + 0x18) = (0x40000 < *(uint32_t *)(*(int64_t *)a3 + 0x34) ? *(uint32_t *)(*(int64_t *)a3 + 0x34) : v2);
    *(uint64_t *)(self + 0x20) = *(uint64_t *)a3;
    if (*(int64_t *)a3 != 0) {
        v1 = (int *)(*(int64_t *)a3 + 8);
        _InterlockedIncrement((long *)&*v1);
    }
    *(uint32_t *)(self + 0x28) = a4;
    *(uint32_t **)(self + 0x30) = a5;
    if (DAT_145c08c80 == 0) {
        v3 = CreateEventA((uint8_t *)0x0,0,0,"CachePause");
    }
    else {
        v3 = OpenEventA(0,0,"CachePause");
    }
    *(uint8_t * *)(self + 0x38) = v3;
    DAT_145c08c80 = DAT_145c08c80 + 1;
    if (DAT_145c08c84 == 0) {
        v3 = CreateMutexA((uint8_t *)0x0,0,"CacheBlock");
    }
    else {
        v3 = OpenMutexA(0,0,"CacheBlock");
    }
    *(uint8_t * *)(self + 0x40) = v3;
    DAT_145c08c84 = DAT_145c08c84 + 1;
    *(uint32_t **)(self + 0x48) = a2;
    WaitForSingleObject(*(uint8_t * *)(self + 0x40),0xffffffff);
    ((BSFixedString *)((uint8_t *)&DAT_145c08c88))->QString();
    v4 = VirtualAlloc((uint8_t *)0x0,(uint64_t)*(uint32_t *)(self + 0x18),0x2000,4);
    *(uint8_t * *)(self + 0x10) = v4;
    if (v4 != (uint8_t *)0x0) {
        ((BSFixedString *)((uint8_t *)&DAT_145c08c88))->QString();
        v4 = VirtualAlloc(*(uint8_t * *)(self + 0x10),(uint64_t)*(uint32_t *)(self + 0x18),0x1000,4);
        if (v4 != (uint8_t *)0x0) {
            ((BSResource::CacheDrive::Task *)(*(uint8_t **)(self + 0x20)))->Cache(*(BSResource::CacheDrive::CacheContext *)(self));
        }
    }
    return self;
}
}   // namespace f4m_141b8b280

// @f4 0x141b8b3e0
namespace f4m_141b8b3e0 {
// The named Win32 event that pauses the background cache.  src: reasoned name
// (the event name is the string "CachePause")
struct CachePauseEvent {
    void* handle;  // 0x00
};

// Number of live handles; the first one creates the event, the rest open it.
// src: reasoned name (the counter guarding CreateEventA/OpenEventA)
extern "C" int DAT_145c08c80;

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset,
                                                               int initialState, const char* name);
extern "C" __declspec(dllimport) void* __stdcall OpenEventA(unsigned long desiredAccess, int inheritHandle,
                                                             const char* name);

// Creates the shared pause event on first use and opens it afterwards, then
// counts the handle.  src: reasoned name (string "CachePause")
CachePauseEvent* CachePauseEvent_Construct(CachePauseEvent* self)
{
    if (DAT_145c08c80 == 0)
        self->handle = CreateEventA(0, 0, 0, "CachePause");
    else
        self->handle = OpenEventA(0, 0, "CachePause");

    ++DAT_145c08c80;
    return self;
}
}   // namespace f4m_141b8b3e0

// @f4 0x141b8b470
namespace f4m_141b8b470 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x48];
    int m50;
    uint8_t pad54[0x4];
    void* m58;
    void* m60;
    void* m68;
    int m70;
    int m74;
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    int m90;
    unsigned char m94;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

extern int DAT_145c08c80;
extern int DAT_145c08c84;
extern unsigned char DAT_142e13de0[];
extern void* FUN_141b15980(Object*, void*, void*, int);
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void*, int, int, void*);
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, void*);
extern "C" __declspec(dllimport) void* __stdcall OpenEventA(int, int, void*);
extern "C" __declspec(dllimport) void* __stdcall CreateMutexA(void*, int, void*);
extern "C" __declspec(dllimport) void* __stdcall OpenMutexA(int, int, void*);

void* FUN_141b8b470(Object* apArg1, void* apArg2, Object2* apArg3, int apArg4)
{
    apArg1->m50 = 0;
    FUN_141b15980(apArg1, apArg2, apArg3, apArg4);
    apArg1->m0 = DAT_142e13de0;
    apArg1->m58 = apArg2;
    apArg1->m60 = CreateSemaphoreA(0, 0, 0 + 1, 0);
    apArg1->m68 = apArg3->m0;
    if (apArg3->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg3->m0->m8);
    }
    apArg1->m70 = 0;
    apArg1->m74 = apArg4;
    apArg1->m78 = 0;
    void* value6;
    if (DAT_145c08c80 == 0)
    {
        value6 = CreateEventA(0, 0, 0, "CachePause");
    }
    else
    {
        value6 = OpenEventA(0, 0, "CachePause");
    }
    apArg1->m80 = value6;
    ++DAT_145c08c80;
    void* value9;
    if (DAT_145c08c84 == 0)
    {
        value9 = CreateMutexA(0, 0, "CacheBlock");
    }
    else
    {
        value9 = OpenMutexA(0, 0, "CacheBlock");
    }
    apArg1->m88 = value9;
    ++DAT_145c08c84;
    apArg1->m90 = 0;
    apArg1->m94 = 0;
    return apArg1;
}
}   // namespace f4m_141b8b470

// @f4 0x141b8b580
namespace f4m_141b8b580 {
extern "C" __declspec(dllimport) void* __stdcall CreateMutexA(void* lpMutexAttributes, int bInitialOwner, const char* lpName);
extern "C" __declspec(dllimport) void* __stdcall OpenMutexA(uint32_t dwDesiredAccess, int bInheritHandle, const char* lpName);
extern "C" int DAT_145c08c84;

struct Cls_141b8b580 {
    void* handle;
};

extern "C" Cls_141b8b580* FUN_141b8b580(Cls_141b8b580* self)
{
    if (DAT_145c08c84 == 0) {
        self->handle = CreateMutexA(nullptr, 0, "CacheBlock");
    } else {
        self->handle = OpenMutexA(0, 0, "CacheBlock");
    }
    ++DAT_145c08c84;
    return self;
}
}   // namespace f4m_141b8b580

// @f4 0x141b8b620
namespace f4m_141b8b620 {
uint64_t FUN_141b88c00(uint64_t, uint64_t);

uint64_t FUN_141b8b620(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(static_cast<uint32_t>(arg4));
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg3);
    FUN_141b88c00(value6, arg1 + 0x28);
    return arg1;
}
}   // namespace f4m_141b8b620

// @f4 0x141b8b660
namespace f4m_141b8b660 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b8b660();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_CacheEventPtrArray::FUN_141b8b660()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b8b660

// @f4 0x141b8b6a0
namespace f4m_141b8b6a0 {
// A counted reference whose first virtual slot destroys it.  src: RTTI (vtable)
struct RefObj {
    virtual void Release(int freeMemory) = 0;
    volatile long refCount;                       // +0x08
};

// Holder of an array of counted references, beginning with its heap allocator.  src: RTTI
struct Target : BSTArrayHeapAllocator {
    uint32_t size;                                // +0x10
    uint32_t reserved;                            // +0x14
};

void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

// Destroys the held references and frees the backing block.  src: RTTI
void FUN_141b8b6a0(Target* self) {
    RefObj** items = (RefObj**)self->data;
    if (items) {
        uint32_t n = self->size;
        if (n) {
            RefObj** p = items;
            for (size_t i = 0; i < n; ++i) {
                RefObj* obj = *p;
                if (obj && _InterlockedDecrement(&obj->refCount) == 0)
                    obj->Release(1);
                ++p;
            }
        }
        self->Deallocate();
        self->size = 0;
    }
    FUN_141b10fc0(&self->size);
    FUN_141b11250(self);
}
}   // namespace f4m_141b8b6a0

// @f4 0x141b8b760
namespace f4m_141b8b760 {
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

// A BSTArray<T, BSTArrayHeapAllocator> as its destructor sees it.  src: reasoned name (BSTArray layout from BSTArray.h)
struct HeapArray {
    ~HeapArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A static object holding three heap arrays; its exit-time destructor calls this.  src: reasoned name
struct HeapArrayTriple {
    ~HeapArrayTriple();

    void* owner;
    HeapArray first;
    HeapArray second;
    HeapArray third;
};

// src: reasoned name (destroys the three arrays in reverse order)
HeapArrayTriple::~HeapArrayTriple()
{
}
}   // namespace f4m_141b8b760

// @f4 0x141b8b8e0
namespace f4m_141b8b8e0 {
// Windows imports from kernel32; the unpacked SDK has no Windows.h.
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, unsigned long freeType);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// Live-object counters.  src: reasoned
extern volatile long DAT_145c08c84;
extern volatile long DAT_145c08c80;

// Pointee with its vtable pointer at +0 and an atomic reference count at +8.
// src: reasoned
class RefObject {
public:
    virtual ~RefObject();
    volatile long refCount;   // +0x08
};

// Stand-in for the resource being torn down.  src: reasoned
class Resource {
public:
    uint64_t    unk00;     // +0x00
    uint64_t    unk08;     // +0x08
    void*       mapped;    // +0x10
    uint64_t    unk18;     // +0x18
    RefObject*  object;    // +0x20
    uint64_t    unk28;     // +0x28
    uint64_t    unk30;     // +0x30
    void*       handle38;  // +0x38
    void*       handle40;  // +0x40
};

void FUN_141b8b8e0(Resource* self)
{
    if (self->mapped != nullptr) {
        VirtualFree(self->mapped, 0, 0x8000);
    }
    --DAT_145c08c84;
    CloseHandle(self->handle40);
    --DAT_145c08c80;
    CloseHandle(self->handle38);
    RefObject* obj = self->object;
    if (obj != nullptr && _InterlockedDecrement(&obj->refCount) == 0) {
        delete obj;
    }
}
}   // namespace f4m_141b8b8e0

// @f4 0x141b8b970
namespace f4m_141b8b970 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct CacheDriveDispatch;
extern const CacheDriveDispatch DAT_142e13de0;
extern uint32_t DAT_145c08c80;
extern uint32_t DAT_145c08c84;

struct CacheResource
{
    virtual ~CacheResource();
    volatile long references;
};

struct CacheDrive
{
    const CacheDriveDispatch* dispatch;
    uint8_t threadState[0x58];
    void* threadHandle;
    CacheResource* resource;
    uintptr_t queueState;
    uintptr_t ioState;
    void* readyEvent;
    void* completionEvent;
};

void FUN_141b159c0(CacheDrive* drive);

void FUN_141b8b970(CacheDrive* drive)
{
    drive->dispatch = &DAT_142e13de0;
    --DAT_145c08c84;
    CloseHandle(drive->completionEvent);
    --DAT_145c08c80;
    CloseHandle(drive->readyEvent);

    CacheResource* resource = drive->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        delete resource;

    CloseHandle(drive->threadHandle);
    FUN_141b159c0(drive);
}
}   // namespace f4m_141b8b970

// @f4 0x141b8ba60
namespace f4m_141b8ba60 {
// A reference-counted object with a virtual destructor; the count lives at +0x50.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x48];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_141b8ba60(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_141b8ba60(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_141b8ba60

// @f4 0x141b8baa0
namespace f4m_141b8baa0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_141b8baa0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_141b8baa0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_141b8baa0

// @f4 0x141b8bba0
namespace f4m_141b8bba0 {
// One element of the container.
struct Element
{
    void* vtable;             // 0x00
    unsigned char pad08[0x18];
};

// The container of elements.
struct Container
{
    unsigned char pad20[0x20];
    Element* data;            // 0x20
    uint32_t count;           // 0x28
};

// The object that holds the container pointer.
struct Holder
{
    Container* container;     // 0x00
};

// Calls the element method for each element.
extern "C" void FUN_141b8bba0(Holder* holder, void* argument)
{
    uint32_t count = holder->container->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        Container* container = holder->container;
        Element* element = (i < container->count) ? &container->data[i] : 0;
        void** vtable = *(void***)element;
        reinterpret_cast<void(__fastcall*)(Element*, void*)>(vtable[8])(element, argument);
    }
}
}   // namespace f4m_141b8bba0

// @f4 0x141b8bc30
namespace f4m_141b8bc30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b8bc30(void** self, uint32_t flags) {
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
}   // namespace f4m_141b8bc30

// @f4 0x141b8bca0
namespace f4m_141b8bca0 {
struct CacheDriveState_141b8bca0;

extern "C" {
extern const void* const DAT_142e13d48[];
extern const void* const DAT_142c5bb68[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void (*DAT_142c5bb78)(CacheDriveState_141b8bca0* object);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, CacheDriveState_141b8bca0* object, int mode);
}

struct DeletingHandle_141b8bca0
{
    virtual ~DeletingHandle_141b8bca0();

    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    uint64_t unk48;             
    long refCount;              
};

struct CacheDriveState_141b8bca0
{
    const void* const* vtable;                   
    bool flag;                                   
    DeletingHandle_141b8bca0* handle;            
};

void* FUN_141b8bca0(CacheDriveState_141b8bca0* object, uint32_t flags)
{
    object->vtable = DAT_142e13d48;

    DeletingHandle_141b8bca0* handle = object->handle;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        delete handle;

    bool flag = object->flag;
    object->vtable = DAT_142c5bb68;
    if (flag)
        DAT_142c5bb78(object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141b8bca0

// @f4 0x141b8bd30
namespace f4m_141b8bd30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVICacheDriveOp@BSResource@@)
namespace BSResource {
    class ICacheDriveOp : public BSIntrusiveRefCounted {
    public:
        virtual ~ICacheDriveOp() {}
    };
}

// src: RTTI (slot 0 of BSResource::ICacheDriveOp's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::ICacheDriveOp* object, unsigned int flags)
{
    object->BSResource::ICacheDriveOp::~ICacheDriveOp();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b8bd30

// @f4 0x141b8bd80
namespace f4m_141b8bd80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b8b970(void*, int);

void* FUN_141b8bd80(void* apArg1, int apArg2)
{
    FUN_141b8b970(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b8bd80

// @f4 0x141b8bde0
namespace f4m_141b8bde0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e13cf8[];
void FUN_141b8b6a0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b8bde0(void** self, uint32_t flags) {
    self[0] = DAT_142e13cf8;
    FUN_141b8b6a0(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b8bde0

// @f4 0x141b8be60
namespace f4m_141b8be60 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_141b8be60(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_141b8be60

// @f4 0x141b8bed0
namespace f4m_141b8bed0 {
struct BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141b8bed0

// @f4 0x141b8bf10
namespace f4m_141b8bf10 {
namespace BSResource {
	class LooseFileLocation;
	class CacheDrive;

	class CacheDrive {
	public:
		struct ValidateContext {
			unsigned __int64 uiPartitionFreeSpace[2];
			LooseFileLocation* pPartitionsA[2];
			CacheDrive& rCacheDrive;
			unsigned __int64 uiTotalSize;
			unsigned __int64 uiInitialTargetPriority;
			bool bFullyCached;
			unsigned int uiNumPartitions;

			LooseFileLocation* AllocatePartition(unsigned __int64 auiSize);
		};
	};

	// src: PC_PDB_2019 0x141b8bf10
	LooseFileLocation* CacheDrive::ValidateContext::AllocatePartition(unsigned __int64 auiSize)
	{
		unsigned __int64 uiBestSize = (unsigned __int64)-1;
		unsigned __int64 uiBestIndex = (unsigned __int64)-1;
		LooseFileLocation* pResult = 0;
		for (unsigned int i = 0; i < uiNumPartitions; ++i) {
			if (uiPartitionFreeSpace[i] >= auiSize && uiPartitionFreeSpace[i] < uiBestSize) {
				uiBestSize = uiPartitionFreeSpace[i];
				uiBestIndex = i;
			}
		}
		if (uiBestIndex != (unsigned __int64)-1) {
			uiPartitionFreeSpace[uiBestIndex] -= auiSize;
			pResult = pPartitionsA[uiBestIndex];
		}
		return pResult;
	}
}
}   // namespace f4m_141b8bf10

// @f4 0x141b8bff0
namespace f4m_141b8bff0 {
extern "C" void FUN_141b15a30(void* self, uint32_t size, const char* name);

struct FUN_141b8bff0_Struct {
    uint64_t unk00[13];
    void* unk68;
    uint32_t unk70;
    uint32_t unk74;
    uint64_t unk78;
};

extern "C" void FUN_141b8bff0(FUN_141b8bff0_Struct* self)
{
    FUN_141b15a30(self, 0x4000, "BSResource::CacheDrive thread");
    uint32_t id = self->unk74;
    if (id != 0xFFFFFFFF) {
        void* obj = self->unk68;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t, void*);
        Func fn = reinterpret_cast<Func>(vtable[1]);
        fn(obj, id, &self->unk78);
    }
}
}   // namespace f4m_141b8bff0
