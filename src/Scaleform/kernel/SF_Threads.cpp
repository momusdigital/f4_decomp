// Functions of Scaleform/kernel/SF_Threads in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/ArrData.h"

// @f4 0x14203af50  Scaleform/kernel/sf_array.h:806
namespace ns_Scaleform_Array_ctor_Waitable {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append_Waitable(Object*, void*, void*);

void* Scaleform_Array_ctor_Waitable(Object* apArg1, Object2* a)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append_Waitable(apArg1, a->m0, a->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_Array_ctor_Waitable

// @f4 0x14203afa0  Scaleform/kernel/sf_array.h:434
namespace ns_Scaleform_ArrayBase_ctor_Waitable {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append_Waitable(Object*, void*, void*);

void* Scaleform_ArrayBase_ctor_Waitable(Object* apArg1, Object2* a)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append_Waitable(apArg1, a->m0, a->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_Waitable

// @f4 0x14203b010  Scaleform/kernel/sf_array.h:225
namespace ns_Scaleform_ArrayData_ctor_Waitable {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_ArrayData_Append_Waitable(Object*, void*, void*);

void* Scaleform_ArrayData_ctor_Waitable(Object* apArg1, Object2* a)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    Scaleform_ArrayData_Append_Waitable(apArg1, a->m0, a->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayData_ctor_Waitable

// @f4 0x14203b120  Scaleform/kernel/SF_Threads.cpp:286
namespace ns_Scaleform_AcquireInterface_AcquireList_ctor {
namespace Scaleform
{
	typedef size_t UPInt;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
	};

	extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

	class AcquireInterface;

	class Waitable
	{
	public:
		virtual ~Waitable();
		virtual bool IsSignaled() const;
		virtual AcquireInterface* GetAcquireInterface();
	};

	class AcquireInterface_AcquireList
	{
	public:
		AcquireInterface_AcquireList(Waitable** pwaitList, unsigned waitCount);

		AcquireInterface** pList;
		AcquireInterface* StaticList[32];
	};

	// src: PC_PDB_2019 0x14203b120
	AcquireInterface_AcquireList::AcquireInterface_AcquireList(Waitable** pwaitList, unsigned waitCount)
	{
		pList = (waitCount > 32) ? (AcquireInterface**)Scaleform_Memory_pGlobalHeap->Alloc(sizeof(AcquireInterface*) * waitCount) : StaticList;
		for (unsigned i = 0; i < waitCount; i++)
			pList[i] = pwaitList[i]->GetAcquireInterface();
	}
}
}   // namespace ns_Scaleform_AcquireInterface_AcquireList_ctor

// @f4 0x14203b1e0  Scaleform/kernel/SF_Threads.cpp:529
namespace ns_Scaleform_Event_ctor {
struct Event;

struct Event
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x6];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

extern unsigned char Scaleform_Event_vftable_Waitable[];
extern unsigned char Scaleform_Event_vftable_AcquireInterface[];
void Scaleform_Waitable_ctor(void*, int, unsigned char);
void Scaleform_Mutex_ctor(void*, unsigned char, int);
void Scaleform_WaitCondition_ctor(void*);

void* Scaleform_Event_ctor(Event* apArg1, bool setInitially, bool multiWait)
{
    Scaleform_Waitable_ctor(apArg1, multiWait, multiWait);
    apArg1->m0 = Scaleform_Event_vftable_Waitable;
    apArg1->m18 = Scaleform_Event_vftable_AcquireInterface;
    Scaleform_Mutex_ctor(&apArg1->m28, 1, 0);
    Scaleform_WaitCondition_ctor(&apArg1->m50);
    apArg1->m20 = setInitially;
    apArg1->m21 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Event_ctor

// @f4 0x14203b250  Scaleform/kernel/SF_Threads.h:366
namespace ns_Scaleform_Waitable_HandlerArray_ctor {
// addr: 0x14203b250
// src: reasoned lock initialization

struct HandlerArray {
    volatile unsigned int state;
    unsigned int unk04;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
};

extern "C" void Scaleform_Lock_ctor(void *data, unsigned int value);

HandlerArray* Scaleform_Waitable_HandlerArray_ctor(HandlerArray *object) {
    object->state;
    object->state;
    object->unk08 = 0;
    object->unk10 = 0;
    (object ? object : object)->unk18 = 0;
    Scaleform_Lock_ctor(&object->unk20, 0);
    object->state = 1;
    return object;
}
}   // namespace ns_Scaleform_Waitable_HandlerArray_ctor

// @f4 0x14203b2d0  Scaleform/kernel/SF_Threads.h:482
namespace ns_Scaleform_Mutex_Locker_ctor {
struct Locker;

struct Locker
{
    void* m0; // +0x0
};

void Scaleform_Mutex_DoLock(void*, void*);

void* Scaleform_Mutex_Locker_ctor(Locker* apArg1, void* pmutex)
{
    apArg1->m0 = pmutex;
    Scaleform_Mutex_DoLock(pmutex, pmutex);
    return apArg1;
}
}   // namespace ns_Scaleform_Mutex_Locker_ctor

// @f4 0x14203b2f0  Scaleform/kernel/SF_Threads.cpp:653
namespace ns_Scaleform_Semaphore_ctor {
struct Semaphore;

struct Semaphore
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

extern unsigned char Scaleform_Semaphore_vftable_Waitable[];
extern unsigned char Scaleform_Semaphore_vftable_AcquireInterface[];
void Scaleform_Waitable_ctor(void*, int, unsigned char);
void Scaleform_Mutex_ctor(void*, unsigned char, int);
void Scaleform_WaitCondition_ctor(void*);

void* Scaleform_Semaphore_ctor(Semaphore* apArg1, int maxValue, bool multiWait)
{
    Scaleform_Waitable_ctor(apArg1, multiWait, multiWait);
    apArg1->m0 = Scaleform_Semaphore_vftable_Waitable;
    apArg1->m18 = Scaleform_Semaphore_vftable_AcquireInterface;
    Scaleform_Mutex_ctor(&apArg1->m28, 1, 0);
    Scaleform_WaitCondition_ctor(&apArg1->m50);
    apArg1->m20 = maxValue;
    apArg1->m24 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Semaphore_ctor

// @f4 0x14203b350  Scaleform/kernel/SF_Threads.cpp:881
namespace ns_Scaleform_SemaphoreWaitableIncrement_ctor {
struct Semaphore;

struct WaitBlock {
    volatile int refCount;
    void* p8;
    void* p10;
    void* p18;
    unsigned char lockbody[0x20];
};

struct MemoryHeap {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* alloc(int size, int flags);
};

struct SemaphoreWaitableIncrement {
    volatile void* vfptr;
    volatile int refCount;
    WaitBlock* pLock;
    void* acquireVtbl;
    Semaphore* pSemaphore;
    int Count;
};

extern unsigned char Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler_address[];
extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Waitable_vftable[];
extern unsigned char Scaleform_SemaphoreWaitableIncrement_vftable_Waitable[];
extern unsigned char Scaleform_SemaphoreWaitableIncrement_vftable_AcquireInterface[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Waitable_AddWaitHandler(void*, void*, void*);
void Scaleform_Lock_ctor(void*, int);

SemaphoreWaitableIncrement* Scaleform_SemaphoreWaitableIncrement_ctor(SemaphoreWaitableIncrement* self, Semaphore* psemaphore, int count)
{
    self->vfptr = Scaleform_RefCountImplCore_vftable;
    self->refCount = 1;
    self->vfptr = Scaleform_Waitable_vftable;

    MemoryHeap* heap = Scaleform_Memory_pGlobalHeap;
    void* raw = heap->alloc(0x48, 0);
    WaitBlock* lk = (WaitBlock*)raw;
    if (raw != 0) {
        (void)lk->refCount;
        (void)lk->refCount;
        lk->p8 = 0;
        (&lk->p10)[0] = 0;
        lk->p18 = 0;
        Scaleform_Lock_ctor(lk->lockbody, 0);
        lk->refCount = 1;
    } else {
        lk = (WaitBlock*)raw;
    }

    self->vfptr = Scaleform_SemaphoreWaitableIncrement_vftable_Waitable;
    self->pLock = lk;
    self->pSemaphore = psemaphore;
    self->Count = count;
    self->acquireVtbl = Scaleform_SemaphoreWaitableIncrement_vftable_AcquireInterface;
    Scaleform_Waitable_AddWaitHandler(psemaphore, Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler_address, self);
    return self;
}
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_ctor

// @f4 0x14203b420  Scaleform/kernel/SF_Threads.cpp:32
namespace ns_Scaleform_Waitable_ctor {
struct Object;
struct MemoryHeap;
struct HandlerArray;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual HandlerArray* vf10(int size, int param);
};

struct HandlerArray
{
    volatile uint32_t m0;
    uint8_t pad4[0x4];
    uint64_t m8;
    uint64_t m10;
    uint64_t m18;
    unsigned char m20;
};

struct Waitable
{
    void* volatile vtable;
    uint32_t volatile refCount;
    uint8_t padc[0x4];
    HandlerArray* pHandlers;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Waitable_vftable[];
extern "C" void Scaleform_Lock_ctor(void*, int);

extern "C" Waitable* Scaleform_Waitable_ctor(Waitable* p, bool enable);

Waitable* Scaleform_Waitable_ctor(Waitable* p, bool enable)
{
    p->vtable = Scaleform_RefCountImplCore_vftable;
    p->refCount = 1;
    p->vtable = Scaleform_Waitable_vftable;
    if (enable)
    {
        HandlerArray* handlers = Scaleform_Memory_pGlobalHeap->vf10(0x48, 0);
        if (handlers)
        {
            handlers->m0;
            handlers->m0;
            handlers->m8 = 0;
            handlers->m10 = 0;
            handlers->m18 = 0;
            Scaleform_Lock_ctor(&handlers->m20, 0);
            handlers->m0 = 1;
            p->pHandlers = handlers;
            return p;
        }
        p->pHandlers = 0;
        return p;
    }
    p->pHandlers = 0;
    return p;
}
}   // namespace ns_Scaleform_Waitable_ctor

// @f4 0x14203b560  Scaleform/kernel/SF_RefCount.h:422
namespace ns_Scaleform_Ptr_Scaleform_Waitable_HandlerArray_dtor {
struct Object;
struct HandlerArray;
struct MemoryHeap;

struct Object
{
    HandlerArray* m0; // +0x0
};

struct HandlerArray
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* Handlers_Data_Data; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Lock_dtor(void*);

void Scaleform_Ptr_Scaleform_Waitable_HandlerArray_dtor(Object* apArg1)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        HandlerArray* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0 && value != 0)
        {
            Scaleform_Lock_dtor(&value->m20);
            if (value->Handlers_Data_Data != 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value->Handlers_Data_Data);
            }
            Scaleform_Memory_pGlobalHeap->vf12(value);
            return;
        }
        value4 = value;
    }
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Waitable_HandlerArray_dtor

// @f4 0x14203b5f0
namespace ns_Scaleform_Waitable_CallableHandlers_dtor {
struct CallableHandlers;
struct HandlerArray;
struct MemoryHeap;

struct CallableHandlers
{
    HandlerArray* m0; // +0x0
};

struct HandlerArray
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Lock_dtor(void*);

void Scaleform_Waitable_CallableHandlers_dtor(CallableHandlers* apArg1)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        HandlerArray* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0 && value != 0)
        {
            Scaleform_Lock_dtor(&value->m20);
            if (value->m8 != 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value->m8);
            }
            Scaleform_Memory_pGlobalHeap->vf12(value);
            return;
        }
        value4 = value;
    }
}
}   // namespace ns_Scaleform_Waitable_CallableHandlers_dtor

// @f4 0x14203b650  Scaleform/kernel/SF_Threads.cpp:536
namespace ns_Scaleform_Event_dtor {
struct Holder;

extern uint8_t Scaleform_Event_vftable_Waitable;
extern uint8_t Scaleform_Event_vftable_AcquireInterface;
extern void* Scaleform_AcquireInterface_vftable;
void Scaleform_WaitCondition_dtor(Holder*);
void Scaleform_Mutex_dtor(void* p);
void Scaleform_Waitable_dtor(void* p);

struct Event {
    uint8_t unk00[0x18];
    void* vtable18;
    uint8_t unk20[0x08];
    uint8_t unk28[0x28];
};

void Scaleform_Event_dtor(Event* obj)
{
    uint8_t* base = (uint8_t*)obj;
    *(void**)(base + 0x00) = &Scaleform_Event_vftable_Waitable;
    *(void**)(base + 0x18) = &Scaleform_Event_vftable_AcquireInterface;
    Scaleform_WaitCondition_dtor(reinterpret_cast<Holder*>(base + 0x50));
    Scaleform_Mutex_dtor(base + 0x28);
    *(void**)(base + 0x18) = &Scaleform_AcquireInterface_vftable;
    Scaleform_Waitable_dtor(obj);
}
}   // namespace ns_Scaleform_Event_dtor

// @f4 0x14203b6a0
namespace ns_Scaleform_Waitable_HandlerArray_dtor {
struct HandlerArray
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Lock_dtor(void* ptr);

void Scaleform_Waitable_HandlerArray_dtor(HandlerArray* object)
{
    Scaleform_Lock_dtor((char*)object + 0x20);

    void* ptr = object->unk08;
    if (ptr != 0)
        Scaleform_Memory_pGlobalHeap->unk60(ptr);
}
}   // namespace ns_Scaleform_Waitable_HandlerArray_dtor

// @f4 0x14203b6f0  Scaleform/kernel/SF_Threads.cpp:660
namespace ns_Scaleform_Semaphore_dtor {
struct Holder;

extern uint8_t Scaleform_Semaphore_vftable_Waitable;
extern uint8_t Scaleform_Semaphore_vftable_AcquireInterface;
extern void* Scaleform_AcquireInterface_vftable;
void Scaleform_WaitCondition_dtor(Holder*);
void Scaleform_Mutex_dtor(void* p);
void Scaleform_Waitable_dtor(void* p);

struct Semaphore {
    uint8_t unk00[0x18];
    void* vtable18;
    uint8_t unk20[0x08];
    uint8_t unk28[0x28];
};

void Scaleform_Semaphore_dtor(Semaphore* obj)
{
    uint8_t* base = (uint8_t*)obj;
    *(void**)(base + 0x00) = &Scaleform_Semaphore_vftable_Waitable;
    *(void**)(base + 0x18) = &Scaleform_Semaphore_vftable_AcquireInterface;
    Scaleform_WaitCondition_dtor(reinterpret_cast<Holder*>(base + 0x50));
    Scaleform_Mutex_dtor(base + 0x28);
    *(void**)(base + 0x18) = &Scaleform_AcquireInterface_vftable;
    Scaleform_Waitable_dtor(obj);
}
}   // namespace ns_Scaleform_Semaphore_dtor

// @f4 0x14203b740  Scaleform/kernel/SF_Threads.cpp:888
namespace ns_Scaleform_SemaphoreWaitableIncrement_dtor {
struct SemaphoreWaitableIncrement;

struct SemaphoreWaitableIncrement
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char Scaleform_AcquireInterface_vftable[];
extern unsigned char Scaleform_SemaphoreWaitableIncrement_vftable_Waitable[];
extern unsigned char Scaleform_SemaphoreWaitableIncrement_vftable_AcquireInterface[];
void Scaleform_Waitable_dtor(void*);
void Scaleform_Waitable_RemoveWaitHandler(void*, void (*)(), void*);
void Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler();

void Scaleform_SemaphoreWaitableIncrement_dtor(SemaphoreWaitableIncrement* apArg1)
{
    apArg1->m0 = Scaleform_SemaphoreWaitableIncrement_vftable_Waitable;
    apArg1->m18 = Scaleform_SemaphoreWaitableIncrement_vftable_AcquireInterface;
    Scaleform_Waitable_RemoveWaitHandler(apArg1->m20, Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler, apArg1);
    apArg1->m18 = Scaleform_AcquireInterface_vftable;
    Scaleform_Waitable_dtor(apArg1);
}
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_dtor

// @f4 0x14203b790  Scaleform/kernel/SF_Threads.cpp:41
namespace ns_Scaleform_Waitable_dtor {
extern "C" const unsigned char Scaleform_Waitable_vftable[];
extern "C" unsigned __int64 Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_Lock_dtor(void* lock);
extern "C" void Scaleform_RefCountImplCore_dtor(void* obj);

struct HandlerArray
{
    long refCount;
    unsigned int pad04;
    void* handlers;
    unsigned __int64 pad10;
    unsigned __int64 pad18;
    unsigned char lock[0x20];
};

struct MemoryHeap
{
    void** vtable;
};

namespace Scaleform
{
    class Waitable
    {
    public:
        virtual ~Waitable();

    private:
        unsigned __int64 refCountBase; // src: PDB 1.10.155 (RefCountBase<Waitable,2>)
        HandlerArray* handlers; // src: PDB 1.10.155
    };
}

// src: PC_PDB_2019 0x14203b790
Scaleform::Waitable::~Waitable()
{
    HandlerArray* handlersToRelease = handlers;
    *(const void**)this = Scaleform_Waitable_vftable;
    if (handlersToRelease && _InterlockedDecrement(&handlersToRelease->refCount) == 0)
    {
        if ((unsigned __int64)handlersToRelease > 0)
        {
            Scaleform_Lock_dtor(&handlersToRelease->lock);
            if (handlersToRelease->handlers)
            {
                MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
                ((void (__fastcall*)(MemoryHeap*, void*))heap->vtable[0x60 / 8])(heap, handlersToRelease->handlers);
            }
            MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
            ((void (__fastcall*)(MemoryHeap*, void*))heap->vtable[0x60 / 8])(heap, handlersToRelease);
        }
    }
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Waitable_dtor

// @f4 0x14203bbd0
namespace ns_Scaleform_RefCountBase_Scaleform_Waitable_2_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_Waitable_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_Waitable_2_scalar_deleting_dtor

// @f4 0x14203bc10
namespace ns_Scaleform_AcquireInterface_scalar_deleting_dtor {
struct AcquireInterface;

struct AcquireInterface
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_AcquireInterface_vftable[];
void operator_delete_BGSAIWorldLocation(AcquireInterface*, unsigned char);

void* Scaleform_AcquireInterface_scalar_deleting_dtor(AcquireInterface* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_AcquireInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_AcquireInterface_scalar_deleting_dtor

// @f4 0x14203bc40
namespace ns_Scaleform_DefaultAcquireInterface_scalar_deleting_dtor {
struct DefaultAcquireInterface;

struct DefaultAcquireInterface
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_AcquireInterface_vftable[];
void operator_delete_BGSAIWorldLocation(DefaultAcquireInterface*, unsigned char);

void* Scaleform_DefaultAcquireInterface_scalar_deleting_dtor(DefaultAcquireInterface* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_AcquireInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_DefaultAcquireInterface_scalar_deleting_dtor

// @f4 0x14203bc70
namespace ns_Scaleform_Event_scalar_deleting_dtor {
struct Event;
struct MemoryHeap;

struct Event
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_AcquireInterface_vftable[];
extern unsigned char Scaleform_Event_vftable_Waitable[];
extern unsigned char Scaleform_Event_vftable_AcquireInterface[];
void* Scaleform_Waitable_dtor(void*);
void* Scaleform_Mutex_dtor(void*);
void* Scaleform_WaitCondition_dtor(void*, int);

void* Scaleform_Event_scalar_deleting_dtor(Event* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Event_vftable_Waitable;
    apArg1->m18 = Scaleform_Event_vftable_AcquireInterface;
    Scaleform_WaitCondition_dtor(&apArg1->m50, apArg2);
    Scaleform_Mutex_dtor(&apArg1->m28);
    apArg1->m18 = Scaleform_AcquireInterface_vftable;
    Scaleform_Waitable_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Event_scalar_deleting_dtor

// @f4 0x14203bce0
namespace ns_Scaleform_Waitable_HandlerArray_scalar_deleting_dtor {
struct HandlerArray;
struct MemoryHeap;

struct HandlerArray
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Lock_dtor(void*, int);

void* Scaleform_Waitable_HandlerArray_scalar_deleting_dtor(HandlerArray* apArg1, int apArg2)
{
    Scaleform_Lock_dtor(&apArg1->m20, apArg2);
    if (apArg1->m8 != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m8);
    }
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Waitable_HandlerArray_scalar_deleting_dtor

// @f4 0x14203bd40
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountImplCore_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x14203bd70
namespace ns_Scaleform_Semaphore_scalar_deleting_dtor {
struct Semaphore;
struct MemoryHeap;

struct Semaphore
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_AcquireInterface_vftable[];
extern unsigned char Scaleform_Semaphore_vftable_Waitable[];
extern unsigned char Scaleform_Semaphore_vftable_AcquireInterface[];
void Scaleform_Waitable_dtor(void*);
void Scaleform_Mutex_dtor(void*);
void Scaleform_WaitCondition_dtor(void*, int);

void* Scaleform_Semaphore_scalar_deleting_dtor(Semaphore* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Semaphore_vftable_Waitable;
    apArg1->m18 = Scaleform_Semaphore_vftable_AcquireInterface;
    Scaleform_WaitCondition_dtor(&apArg1->m50, apArg2);
    Scaleform_Mutex_dtor(&apArg1->m28);
    apArg1->m18 = Scaleform_AcquireInterface_vftable;
    Scaleform_Waitable_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Semaphore_scalar_deleting_dtor

// @f4 0x14203bde0
namespace ns_Scaleform_SemaphoreWaitableIncrement_scalar_deleting_dtor {
struct SemaphoreWaitableIncrement;
struct MemoryHeap;

struct SemaphoreWaitableIncrement
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_AcquireInterface_vftable[];
extern unsigned char Scaleform_SemaphoreWaitableIncrement_vftable_Waitable[];
extern unsigned char Scaleform_SemaphoreWaitableIncrement_vftable_AcquireInterface[];
void Scaleform_Waitable_dtor(void*);
void Scaleform_Waitable_RemoveWaitHandler(void*, void (*)(), void*);
void Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler();

void* Scaleform_SemaphoreWaitableIncrement_scalar_deleting_dtor(SemaphoreWaitableIncrement* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_SemaphoreWaitableIncrement_vftable_Waitable;
    apArg1->m18 = Scaleform_SemaphoreWaitableIncrement_vftable_AcquireInterface;
    Scaleform_Waitable_RemoveWaitHandler(apArg1->m20, Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler, apArg1);
    apArg1->m18 = Scaleform_AcquireInterface_vftable;
    Scaleform_Waitable_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_scalar_deleting_dtor

// @f4 0x14203be50
namespace ns_Scaleform_Waitable_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Waitable_dtor(void*, int);

void* Scaleform_Waitable_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Waitable_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Waitable_scalar_deleting_dtor

// @f4 0x14203c640  Scaleform/kernel/SF_Threads.cpp:341
namespace ns_Scaleform_AcquireInterface_TryAcquireAll {
namespace Scaleform {

class AcquireInterface
{
public:
    virtual ~AcquireInterface();
    virtual void Slot1();
    virtual bool CanAcquire();      // 0x10
    virtual void Acquire();         // 0x18
    virtual void CancelAcquire();   // 0x20
};

// src: PC_PDB_2019 0x14203c640
bool AcquireInterface_TryAcquireAll(AcquireInterface** pacquireList, unsigned int waitCount)
{
    unsigned int i = 0;
    for (; i < waitCount; i++)
    {
        if (!pacquireList[i]->CanAcquire())
            break;
    }
    if (i == waitCount)
    {
        for (i = 0; i < waitCount; i++)
            pacquireList[i]->Acquire();
        return true;
    }
    while (i > 0)
    {
        i--;
        pacquireList[i]->CancelAcquire();
    }
    return false;
}

}
}   // namespace ns_Scaleform_AcquireInterface_TryAcquireAll

// @f4 0x14203c6f0  Scaleform/kernel/SF_Threads.cpp:444
namespace ns_Scaleform_AcquireInterface_TryAcquireOne {
// src: PC_PDB_2019 0x14203c6f0
// Attempts to acquire the first ready Waitable in pwaitList and returns its index, or -1 if none.

namespace Scaleform
{
    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
        virtual void OnReserved();
        virtual bool CanAcquire();
        virtual bool TryAcquire();
    };

    class Waitable
    {
    public:
        virtual ~Waitable();
        virtual void OnReserved();
        virtual AcquireInterface* GetAcquireInterface();
    };

    int AcquireInterface_TryAcquireOne(Waitable** pwaitList, unsigned int waitCount)
    {
        for (unsigned int i = 0; i < waitCount; ++i)
        {
            AcquireInterface* pi = pwaitList[i]->GetAcquireInterface();
            if (pi->CanAcquire())
            {
                pi->TryAcquire();
                return static_cast<int>(i);
            }
        }
        return -1;
    }
}
}   // namespace ns_Scaleform_AcquireInterface_TryAcquireOne

// @f4 0x14203d0b0  Scaleform/kernel/SF_Threads.cpp:305
namespace ns_Scaleform_AcquireInterface_AcquireDesc_AddHandlers {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203d0b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
public:
    typedef void (*WaitHandler)(void* pdata);
protected:
    class   HandlerStruct
    {
    };
public:
     bool          AddWaitHandler(WaitHandler handler, void*  pdata);
     bool          RemoveWaitHandler(WaitHandler handler, void*  pdata);
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform {
struct AcquireInterface_AcquireDesc
{
    Waitable**              pWaitList;
    unsigned                WaitCount;
    bool    AddHandlers(Waitable::WaitHandler handler);
};
bool    AcquireInterface_AcquireDesc::AddHandlers(Waitable::WaitHandler handler)
{
    for(unsigned i=0; i<WaitCount; i++)
    {
        if (!pWaitList[i]->AddWaitHandler(handler, this))
        {
            while(i > 0)
                pWaitList[--i]->RemoveWaitHandler(handler, this);
            return 0;
        }
    }
    return 1;
}
}
}   // namespace ns_Scaleform_AcquireInterface_AcquireDesc_AddHandlers

// @f4 0x14203d160  Scaleform/kernel/SF_Threads.cpp:868
// Empty stub: returns immediately without touching any state.
void Scaleform_SemaphoreWaitableIncrement_AddRef() {
}

// @f4 0x14203d230  Scaleform/kernel/sf_allocator.h:242
namespace ns_Scaleform_AllocatorBaseGH_2_Alloc {
// src: PC_PDB_2019 0x14203d230
// Scaleform::AllocatorBaseGH<2>::Alloc
// Routes the allocation through the global allocator with this class's flag value.

namespace Scaleform
{

// The allocator interface the flag value is handed to.
class Allocator
{
public:
	virtual void* s0();
	virtual void* s1();
	virtual void* s2();
	virtual void* s3();
	virtual void* s4();
	virtual void* s5();
	virtual void* s6();
	virtual void* s7();
	virtual void* s8();
	virtual void* s9();
	virtual void* Alloc(unsigned __int64 size, int* pFlags, unsigned int line);   // 0x50
};

// The global allocator instance.
extern Allocator* Scaleform_Memory_pGlobalHeap;

template <unsigned int N>
class AllocatorBaseGH
{
public:
	static void* Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);
};

template <unsigned int N>
void* AllocatorBaseGH<N>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line)
{
	int flags = N;
	return Scaleform_Memory_pGlobalHeap->Alloc(size, &flags, line);
}

}   // namespace Scaleform

template void* Scaleform::AllocatorBaseGH<2>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);
}   // namespace ns_Scaleform_AllocatorBaseGH_2_Alloc

// @f4 0x14203d280  Scaleform/kernel/sf_array.h:256
namespace ns_Scaleform_ArrayData_Append_Waitable {
namespace Scaleform {

template<class T, int N> struct AllocatorGH {};

template <int MinCap, int Gran, int NoShrink>
struct ArrayConstPolicy
{
    uint64_t Capacity;
    uint64_t GetMinCapacity() const { return MinCap; }
    uint64_t GetCapacity() const { return Capacity; }
};

class Waitable
{
public:
    class HandlerStruct
    {
    public:
        void* Handler;
        void* pUserData;
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
    };
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, class A, class P>
struct ArrayData : ArrayDataBase<T, A, P>
{
    typedef ArrayDataBase<T, A, P> Base;

    void Append(const T* const other, uint64_t count);
};

// src: PC_PDB_2019 0x14203d280
template <>
void ArrayData<Waitable::HandlerStruct, AllocatorGH<Waitable::HandlerStruct, 2>, ArrayConstPolicy<0, 16, 1> >::Append(const Waitable::HandlerStruct* const other, uint64_t count)
{
    if (count == 0)
        return;
    uint64_t oldSize = Size;
    uint64_t newSize = oldSize + count;
    if (newSize < oldSize)
    {
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(this, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(this, newSize + (newSize >> 2));
    }
    Size = newSize;
    Waitable::HandlerStruct* p = Data + oldSize;
    const Waitable::HandlerStruct* src = other;
    for (uint64_t i = 0; i < count; ++i, ++src, ++p)
        new (p) Waitable::HandlerStruct(*src);
}

}
}   // namespace ns_Scaleform_ArrayData_Append_Waitable

// @f4 0x14203d400  Scaleform/kernel/SF_Threads.cpp:120
namespace ns_Scaleform_Waitable_CallWaitHandlers {
struct Waitable {
    char pad00[0x10];
    void* pTarget;
    void CallWaitHandlers();
};

void Scaleform_Waitable_HandlerArray_CallWaitHandlers(void* target);

void Waitable::CallWaitHandlers()
{
    void* target = pTarget;
    if (target != 0)
        Scaleform_Waitable_HandlerArray_CallWaitHandlers(target);
}
}   // namespace ns_Scaleform_Waitable_CallWaitHandlers

// @f4 0x14203d410  Scaleform/kernel/SF_Threads.cpp:232
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_CanAcquire()
{
    return true;
}

// @f4 0x14203d420  Scaleform/kernel/SF_Threads.cpp:625
typedef void (*Callback1V)(uint64_t);

void Scaleform_Event_CanAcquire(int64_t self)
{
                     ((Callback1V)(*(uint64_t *)(*(int64_t *)(self + -0x18) + 8)))((uint64_t)(self + -0x18));
  return;
}

// @f4 0x14203d430  Scaleform/kernel/SF_Threads.cpp:824
namespace ns_Scaleform_Semaphore_CanAcquire {
namespace Scaleform
{

class Semaphore
{
public:
    virtual bool CanAcquire();

private:
    int m_iMax;             // +0x08
    volatile int m_iValue;  // +0x0C
};

bool Semaphore::CanAcquire()
{
    if (m_iMax - m_iValue > 0)
        return true;

    return false;
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_Semaphore_CanAcquire

// @f4 0x14203d440  Scaleform/kernel/SF_Threads.cpp:894
namespace ns_Scaleform_SemaphoreWaitableIncrement_CanAcquire {
namespace Scaleform {

class Semaphore
{
public:
    char pad[0x20];
    int MaxValue;
    volatile int Value;
    int GetAvailable() const { return MaxValue - Value; }
};

class AcquireInterface
{
public:
    virtual bool CanAcquire() = 0;
};

class SemaphoreWaitableIncrement : public AcquireInterface
{
public:
    virtual bool CanAcquire();
    Semaphore* pSemaphore;
    int Count;
};

// src: PC_PDB_2019 0x14203d440
bool SemaphoreWaitableIncrement::CanAcquire()
{
    if (!pSemaphore) return false;
    return pSemaphore->GetAvailable() >= Count;
}

}
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_CanAcquire

// @f4 0x14203d470  Scaleform/kernel/sf_array.h:457
// Resizes an ArrayData to the given number of elements.
void Scaleform_ArrayData_Resize_Waitable(void* arrayData, size_t count);

// Empties the array by resizing its data to zero elements.
void Scaleform_ArrayBase_Clear_Waitable(void* self)
{
    Scaleform_ArrayData_Resize_Waitable(self, 0);
}

// @f4 0x14203d480  Scaleform/kernel/sf_allocator.h:321
void Scaleform_ConstructorMov_Scaleform_Waitable_HandlerStruct_Construct_SF_Threads(uint64_t* object)
{
    if (object != nullptr)
    {
        object[0] = 0;
        object[1] = 0;
    }
}

// @f4 0x14203d490  Scaleform/kernel/sf_allocator.h:326
void Scaleform_ConstructorMov_Scaleform_Waitable_HandlerStruct_Construct_SF_Threads_2(uint64_t *p,uint64_t *source)
{
  if (p != (uint64_t *)0x0) {
    *p = *source;
    p[1] = source[1];
  }
  return;
}

// @f4 0x14203d4b0  Scaleform/kernel/sf_allocator.h:338
void Scaleform_ConstructorMov_Scaleform_Waitable_HandlerStruct_ConstructArray(uint64_t *p,int64_t count)
{
  for (; count != 0; count = count + -1) {
    if (p != (uint64_t *)0x0) {
      *p = 0;
      p[1] = 0;
    }
    p = p + 2;
  }
  return;
}

// @f4 0x14203d4d0  Scaleform/kernel/sf_allocator.h:352
namespace ns_Scaleform_ConstructorMov_Scaleform_Waitable_HandlerStruct_ConstructArray_SF_Threads_2 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template<class T>
    struct ConstructorMov
    {
        // src: PC_PDB_2019 0x14203d4d0
        static void ConstructArray(void* p, UPInt count, const T* psource)
        {
            T* pdata = (T*)p;
            for (UPInt i = 0; i < count; ++i)
                Construct<T>(pdata + i, psource[i]);
        }
    };

    class Waitable
    {
    public:
        typedef void (*WaitHandler)(void* pdata);

        class HandlerStruct
        {
        public:
            WaitHandler Handler;
            void*       pUserData;
        };
    };

    template struct ConstructorMov<Waitable::HandlerStruct>;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Waitable_HandlerStruct_ConstructArray_SF_Threads_2

// @f4 0x14203d500  Scaleform/kernel/sf_allocator.h:372
void memmove_2(void* dest, const void* src, size_t count);

void Scaleform_ConstructorMov_CopyArrayForward_Waitable(void* dest, const void* src, size_t count)
{
    memmove_2(dest, src, count << 4);
}

// @f4 0x14203d510  Scaleform/kernel/SF_Threads.cpp:927
namespace ns_Scaleform_Semaphore_CreateWaitableIncrement {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_SemaphoreWaitableIncrement_ctor(void*, void*, int);

void* Scaleform_Semaphore_CreateWaitableIncrement(void* apArg1, int count)
{
    void* result = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x30, 0);
    if (result != 0)
    {
        return Scaleform_SemaphoreWaitableIncrement_ctor(result, apArg1, count);
    }
    return result;
}
}   // namespace ns_Scaleform_Semaphore_CreateWaitableIncrement

// @f4 0x14203d5c0  Scaleform/kernel/SF_Threads.cpp:619
namespace ns_Scaleform_Event_GetAcquireInterface {
struct Event;

struct Event
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* Scaleform_Event_GetAcquireInterface(Event* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace ns_Scaleform_Event_GetAcquireInterface

// @f4 0x14203d5d0  Scaleform/kernel/SF_Threads.cpp:837
namespace ns_Scaleform_Semaphore_GetAcquireInterface {
struct Semaphore;

struct Semaphore
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* Scaleform_Semaphore_GetAcquireInterface(Semaphore* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace ns_Scaleform_Semaphore_GetAcquireInterface

// @f4 0x14203d5e0  Scaleform/kernel/SF_Threads.cpp:919
namespace ns_Scaleform_SemaphoreWaitableIncrement_GetAcquireInterface {
struct SemaphoreWaitableIncrement;

struct SemaphoreWaitableIncrement
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};


void* Scaleform_SemaphoreWaitableIncrement_GetAcquireInterface(SemaphoreWaitableIncrement* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m18;
    }
    return 0;
}
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_GetAcquireInterface

// @f4 0x14203d5f0  Scaleform/kernel/SF_Threads.cpp:215
extern int S1_SF_Threads;
extern unsigned char Scaleform_DefaultAcquireInterface_vftable[];
extern void* di_SF_Threads;
void atexit_atonexit(void (*)());
void atexit_Scaleform_DefaultAcquireInterface_GetDefaultAcquireInterface_di();

void* Scaleform_Waitable_GetAcquireInterface()
{
    if ((S1_SF_Threads & 1) == 0)
    {
        S1_SF_Threads = S1_SF_Threads | 1;
        di_SF_Threads = Scaleform_DefaultAcquireInterface_vftable;
        atexit_atonexit(atexit_Scaleform_DefaultAcquireInterface_GetDefaultAcquireInterface_di);
    }
    return &di_SF_Threads;
}

// @f4 0x14203d640  Scaleform/kernel/SF_Threads.h:408
namespace ns_Scaleform_Waitable_GetCallableHandlers {
struct Waitable;
struct HandlerArray;
struct CallableHandlers;
struct Object4;
struct MemoryHeap;

struct Waitable
{
    uint8_t pad0[0x10];
    HandlerArray* m10; // +0x10
    void GetCallableHandlers(CallableHandlers* apArg2);
};

struct HandlerArray
{
    int m0; // +0x0
};

struct CallableHandlers
{
    Object4* m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Lock_dtor(void*, CallableHandlers*);

void Waitable::GetCallableHandlers(CallableHandlers* ph)
{
    void* value8 = m10;
    if (m10 != 0)
    {
        void* value = m10;
        _InterlockedExchangeAdd((long*)&m10->m0, 1);
        void* value7 = ph->m0;
        if (ph->m0 != 0)
        {
            Object4* value3 = ph->m0;
            if (_InterlockedDecrement((long*)&ph->m0->m0) == 0 && value3 != 0)
            {
                Scaleform_Lock_dtor(&value3->m20, ph);
                if (value3->m8 != 0)
                {
                    Scaleform_Memory_pGlobalHeap->vf12(value3->m8);
                }
                Scaleform_Memory_pGlobalHeap->vf12(value3);
            }
            value7 = value3;
        }
        ph->m0 = (Object4*)value;
        value8 = value;
    }
}
}   // namespace ns_Scaleform_Waitable_GetCallableHandlers

// @f4 0x14203d6e0  Scaleform/kernel/SF_Threads.cpp:225
extern int S1_SF_Threads;
extern unsigned char Scaleform_DefaultAcquireInterface_vftable[];
extern void* di_SF_Threads;
void atexit_atonexit(void (*)());
void atexit_Scaleform_DefaultAcquireInterface_GetDefaultAcquireInterface_di();

void* Scaleform_DefaultAcquireInterface_GetDefaultAcquireInterface()
{
    if ((S1_SF_Threads & 1) == 0)
    {
        S1_SF_Threads = S1_SF_Threads | 1;
        di_SF_Threads = Scaleform_DefaultAcquireInterface_vftable;
        atexit_atonexit(atexit_Scaleform_DefaultAcquireInterface_GetDefaultAcquireInterface_di);
    }
    return &di_SF_Threads;
}

// @f4 0x14203d780  Scaleform/kernel/SF_Threads.cpp:613
namespace ns_Scaleform_Event_IsSignaled {
namespace Scaleform {
class Event {
public:
    virtual bool IsSignaled() const;
};
}

bool Scaleform::Event::IsSignaled() const
{
    return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace ns_Scaleform_Event_IsSignaled

// @f4 0x14203d790  Scaleform/kernel/SF_Threads.cpp:835
namespace ns_Scaleform_Semaphore_IsSignaled {
// src: PC_PDB_2019 0x14203d790

namespace Scaleform
{
class Semaphore
{
public:
    virtual bool IsSignaled() const;

private:
    // The queue header is not described by the shared headers; the counters the
    // state is derived from sit behind it. They are read by other threads.
    unsigned char m_queueHeader[0x18];
    volatile int m_count;
    volatile int m_limit;
};
}

bool Scaleform::Semaphore::IsSignaled() const
{
    return m_count - m_limit > 0;
}
}   // namespace ns_Scaleform_Semaphore_IsSignaled

// @f4 0x14203d7a0  Scaleform/kernel/SF_Threads.cpp:916
namespace ns_Scaleform_SemaphoreWaitableIncrement_IsSignaled {
namespace Scaleform
{

// Stand-ins for the Scaleform::Kernel types that are not in the shared headers
// (Q5 debt).  The sizes follow the 2019-10-20 symbols: Waitable occupies 24
// bytes and AcquireInterface 8, so the derived fields land at 0x20 and 0x28.
class AcquireInterface
{
public:
    virtual ~AcquireInterface();
};

class Waitable
{
public:
    virtual ~Waitable();

    // Returns 1 if the object is currently signaled.
    virtual bool IsSignaled() const;

protected:
    void* pHandlers;      // HandlerArray*, only allocated for multi-wait objects
    int   aiWaitState[2]; // wait bookkeeping the symbols do not name
};

class Semaphore : public Waitable, public AcquireInterface
{
protected:
    int MaxValue;
    volatile int Value;
    // the value mutex and wait condition follow, not read here

public:
    int GetMaxValue() const;
    int GetValue() const;
    int GetAvailable() const { return MaxValue - Value; }
};

// Waitable increment semaphore acquire interface: can be used to acquire
// multiple values of a semaphore at the same time.
class SemaphoreWaitableIncrement : public Waitable, public AcquireInterface
{
    Semaphore* pSemaphore;
    int Count;

public:
    // Acquire interface implementation
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Waitable implementation
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

// src: PC_PDB_2019 0x14203d7a0
bool SemaphoreWaitableIncrement::IsSignaled() const
{
    if (!pSemaphore) {
        return 0;
    }

    return pSemaphore->GetAvailable() >= Count;
}

}
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_IsSignaled

// @f4 0x14203d7d0  Scaleform/kernel/SF_Threads.cpp:209
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Waitable_IsSignaled()
{
    return true;
}

// @f4 0x14203d7e0  Scaleform/kernel/sf_array.h:66
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ArrayConstPolicy_0_16_1_NeverShrinking()
{
    return true;
}

// @f4 0x14203d9b0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Waitable {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

class function;

namespace Scaleform {
class Waitable
{
public:
    class HandlerStruct
    {
    public:
        function* Handler;
        void* pUserData;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14203d9b0
template <>
void ArrayData<Scaleform::Waitable::HandlerStruct, AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, ArrayConstPolicy<0, 16, true>>::PushBack(Scaleform::Waitable::HandlerStruct const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Waitable

// @f4 0x14203da70  Scaleform/kernel/SF_Threads.cpp:89
namespace ns_Scaleform_Waitable_HandlerArray_Release {
struct Manager;

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_Lock_dtor(void* object);

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

struct HandlerArray
{
    long refCount;
    void* next;
    void Release();
};

void HandlerArray::Release()
{
    if (_InterlockedDecrement(&refCount) != 0 || this == 0)
        return;

    Scaleform_Lock_dtor((uint8_t*)this + 0x20);

    void* next = this->next;
    if (next != 0)
    {
        MemoryHeap* recycler = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
        recycler->unk60(next);
    }

    MemoryHeap* recycler = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
    recycler->unk60(this);
}
}   // namespace ns_Scaleform_Waitable_HandlerArray_Release

// @f4 0x14203dac0  Scaleform/kernel/SF_Threads.cpp:869
// Empty stub: returns immediately without touching any state.
void Scaleform_SemaphoreWaitableIncrement_Release() {
}

// @f4 0x14203dbb0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_Waitable {
namespace Scaleform {
namespace Waitable {
struct HandlerStruct_03dbb0 {
    uint8_t data[16];
};
}

template <class T, int N>
struct AllocatorGH_03dbb0 {
};

template <uint32_t A, uint32_t B, bool C>
struct ArrayConstPolicy_03dbb0 {
};

template <class T, class A, class P>
struct ArrayData_03dbb0 {
    T* data;
    uint64_t size;
};

template <class D>
struct ArrayBase {
    D Data;

    void RemoveAt(unsigned __int64 index);
};
}

void Scaleform_ArrayData_Resize_Waitable(Scaleform::ArrayData_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, Scaleform::AllocatorGH_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, 2>, Scaleform::ArrayConstPolicy_03dbb0<0, 16, true> >* data, uint64_t count);
void memmove_2(void* dest, const void* src, size_t count);

// src: PC_PDB_2019 0x14203dbb0
void Scaleform::ArrayBase<Scaleform::ArrayData_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, Scaleform::AllocatorGH_03dbb0<Scaleform::Waitable::HandlerStruct_03dbb0, 2>, Scaleform::ArrayConstPolicy_03dbb0<0, 16, true> > >::RemoveAt(unsigned __int64 index)
{
    uint64_t remaining = Data.size;
    if (remaining == 1) {
        Scaleform_ArrayData_Resize_Waitable(&Data, 0);
        return;
    }
    uint8_t* dest = reinterpret_cast<uint8_t*>(Data.data) + (index << 4);
    remaining = remaining - index - 1;
    memmove_2(dest, dest + 16, remaining << 4);
    --Data.size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_Waitable

// @f4 0x14203dd20  Scaleform/kernel/SF_Threads.cpp:68
namespace ns_Scaleform_Waitable_RemoveWaitHandler {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

// In-image C runtime memmove.
extern "C" void* memmove_2(void* destination, const void* source, size_t byteCount);

namespace Scaleform
{
class Waitable;
}
extern "C" void Scaleform_ArrayData_Resize_Waitable(void* handlerArrayData, uint64_t newSize);

namespace Scaleform
{
class Lock
{
public:
    void* pDebugInfo;
    int32_t iLockCount;
    int32_t iRecursionCount;
    void* hOwningThread;
    void* hLockSemaphore;
    uint64_t uiSpinCount;

    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }

    class Locker
    {
    public:
        Lock* pLock;

        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

class Waitable
{
public:
    typedef void (*WaitHandler)(void*);

    struct HandlerStruct
    {
        WaitHandler Handler;
        void* pUserData;

        bool Matches(WaitHandler handler, void* pdata) const { return Handler == handler && pUserData == pdata; }
    };

    struct HandlerArrayData
    {
        HandlerStruct* Data;
        uint64_t Size;
        uint64_t Capacity;

        uint64_t GetSize() const { return Size; }
        void RemoveAt(uint64_t index)
        {
            if (Size == 1)
            {
                Scaleform_ArrayData_Resize_Waitable(this, 0);
            }
            else
            {
                memmove_2(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(HandlerStruct));
                --Size;
            }
        }
    };

    struct HandlerArray
    {
        void* pVtable;
        HandlerArrayData Handlers;
        Lock HandlersLock;
    };

    void* pVtable;
    int32_t iRefCount;
    HandlerArray* pHandlers;

    bool RemoveWaitHandler(WaitHandler handler, void* pdata);
};
}

// src: PC_PDB_2019 0x14203dd20
bool Scaleform::Waitable::RemoveWaitHandler(WaitHandler handler, void* pdata)
{
    if (!pHandlers)
        return false;

    bool removed = false;
    Lock::Locker locker(&pHandlers->HandlersLock);

    for (uint32_t i = 0; i < pHandlers->Handlers.GetSize(); i++)
    {
        if (pHandlers->Handlers.Data[i].Matches(handler, pdata))
        {
            pHandlers->Handlers.RemoveAt(i);
            removed = true;
            break;
        }
    }
    return removed;
}
}   // namespace ns_Scaleform_Waitable_RemoveWaitHandler

// @f4 0x14203de00  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Waitable {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

class function;

namespace Scaleform {
class Waitable
{
public:
    class HandlerStruct
    {
    public:
        function* Handler;
        void* pUserData;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14203de00
template <>
void ArrayDataBase<Scaleform::Waitable::HandlerStruct, AllocatorGH<Scaleform::Waitable::HandlerStruct, 2>, ArrayConstPolicy<0, 16, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Waitable::HandlerStruct, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Waitable::HandlerStruct*)Allocator::Realloc(Data, sizeof(Scaleform::Waitable::HandlerStruct) * newCapacity);
        } else {
            Data = (Scaleform::Waitable::HandlerStruct*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Waitable::HandlerStruct) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Waitable

// @f4 0x14203deb0  Scaleform/kernel/SF_Threads.cpp:589
namespace ns_Scaleform_Event_ResetEvent {
struct Event;

struct Event
{
    bool pad0[0x20];
    volatile bool State;
    volatile bool Temporary;
    bool pad22[0x6];
    unsigned char m28;
    void ResetEvent();
};

extern "C" void Scaleform_Mutex_DoLock(void*);
extern "C" void Scaleform_Mutex_Unlock(void*);

void Event::ResetEvent()
{
    Scaleform_Mutex_DoLock((uint8_t*)this + 0x28);
    State = false;
    Temporary = false;
    Scaleform_Mutex_Unlock((uint8_t*)this + 0x28);
}
}   // namespace ns_Scaleform_Event_ResetEvent

// @f4 0x14203def0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Waitable {
struct HandlerStruct {
    uint64_t Handler;
    uint64_t pUserData;
};

struct Object {
    HandlerStruct* data;
    uint64_t size;
    uint64_t capacity;
};

void Scaleform_ArrayDataBase_Reserve_Waitable(Object* array, Object* context, uint64_t capacity);

void Scaleform_ArrayData_Resize_Waitable(Object* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;

    if (newSize < oldSize)
    {
        if (newSize < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_Waitable(array, array, newSize);
    }
    else
    {
        if (newSize > array->capacity)
            Scaleform_ArrayDataBase_Reserve_Waitable(array, array, newSize + newSize / 4);
    }

    array->size = newSize;

    if (newSize > oldSize)
    {
        HandlerStruct* element = array->data + oldSize;
        uint64_t count = newSize - oldSize;
        for (; count != 0; --count)
        {
            if (element)
            {
                element->Handler = 0;
                element->pUserData = 0;
            }
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Waitable

// @f4 0x14203df80  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_Waitable(ArrData* self, void* heap, uint64_t newCap);

// src: PC_PDB_2019 0x14203df80
void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Waitable(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Waitable(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x14203dfe0  Scaleform/kernel/SF_Threads.cpp:874
// Same code as 0x142730650 (matched). Original name unknown.

void Scaleform_Waitable_HandlerArray_CallWaitHandlers(void* apObject);

void Scaleform_SemaphoreWaitableIncrement_SemaphoreWaitHandler(char* apThis)
{
	void* pObject = *reinterpret_cast<void**>(apThis + 0x10);
	if (pObject)
		Scaleform_Waitable_HandlerArray_CallWaitHandlers(pObject);
}

// @f4 0x14203e0b0  Scaleform/kernel/SF_Threads.cpp:239
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_TryAcquire()
{
    return true;
}

// @f4 0x14203e0c0  Scaleform/kernel/SF_Threads.cpp:629
// Scaleform::Event::TryAcquire  // src: PC_PDB_2019 0x14203e0c0
// Event inherits from Waitable (offset 0) and AcquireInterface (offset 24).
// This function dispatches to the AcquireInterface base's TryAcquire virtual.
bool __fastcall Scaleform_Event_TryAcquire(void* thisPtr)
{
    void* vtbl = *(void**)((char*)thisPtr - 24);
    return ((bool(*)(void*))((void**)vtbl)[1])((char*)thisPtr - 24);
}

// @f4 0x14203e1b0  Scaleform/kernel/SF_Threads.cpp:250
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_TryAcquireCancel()
{
    return true;
}

// @f4 0x14203e1c0  Scaleform/kernel/SF_Threads.cpp:643
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Event_TryAcquireCancel()
{
    return true;
}

// @f4 0x14203e290  Scaleform/kernel/SF_Threads.cpp:909
namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquireCancel {
// src: PC_PDB_2019 0x14203e290
// Scaleform::SemaphoreWaitableIncrement::TryAcquireCancel

namespace Scaleform {

class Semaphore
{
public:
    bool ReleaseSemaphore(int count);
};

class SemaphoreWaitableIncrement
{
public:
    virtual void reservedSlot();
    virtual bool TryAcquireCancel();

private:
    Semaphore* m_pSemaphore;    // 0x08
    int m_count;                // 0x10
};

bool SemaphoreWaitableIncrement::TryAcquireCancel()
{
    if (!m_pSemaphore)
        return false;
    return m_pSemaphore->ReleaseSemaphore(m_count);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquireCancel

// @f4 0x14203e2b0  Scaleform/kernel/SF_Threads.cpp:245
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_TryAcquireCommit()
{
    return true;
}

// @f4 0x14203e2c0  Scaleform/kernel/SF_Threads.cpp:633
namespace ns_Scaleform_Event_TryAcquireCommit {
namespace Scaleform
{

// Reference-counted base of the Scaleform waitable objects.
class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

class HandlerArray;

// Two-stage acquisition interface shared by the waitable objects.
class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }

    // Test if an object can be acquired
    virtual bool CanAcquire();
    // Capture the resource; TryAcquireCommit confirms the ownership
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array, only allocated if multiWait was requested
    HandlerArray* pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

class MutexImpl;

class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl* pImpl;

public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();

    void DoLock();
    bool TryLock();
    void Unlock();
    bool IsLockedByAnotherThread();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Locker class: used for automatic locking of a mutex
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

class WaitConditionImpl;

class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    bool Wait(Mutex* pmutex, unsigned delay);
    void Notify();
    void NotifyAll();
};

// An event is signaled once it is set; the wait condition is notified under
// the state mutex.
class Event : public Waitable, public AcquireInterface
{
    // Event state, its mutex and the wait condition
    volatile bool   State;
    volatile bool   Temporary;
    mutable Mutex   StateMutex;
    WaitCondition   StateWaitCondition;

public:
    Event(bool setInitially = 0, bool multiWait = 0);
    ~Event();

    bool Wait(unsigned delay);
    void SetEvent();
    void ResetEvent();
    void PulseEvent();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: PC_PDB_2019 0x14203e2c0
bool Event::TryAcquireCommit()
{
    Mutex::Locker lock(&StateMutex);
    if (Temporary)
    {
        Temporary   = 0;
        State       = 0;
    }
    return 1;
}

}
}   // namespace ns_Scaleform_Event_TryAcquireCommit

// @f4 0x14203e300  Scaleform/kernel/SF_Threads.cpp:828
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Semaphore_TryAcquireCommit()
{
    return true;
}

// @f4 0x14203e310  Scaleform/kernel/SF_Threads.cpp:904
namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquireCommit {
namespace Scaleform
{
    class Semaphore;
    class HandlerArray;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Waitable : public RefCountImplCore
    {
    public:
        HandlerArray* pHandlers;
    };

    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
        virtual bool CanAcquire();
        virtual bool TryAcquire();
        virtual bool TryAcquireCommit();
        virtual bool TryAcquireCancel();
    };

    class SemaphoreWaitableIncrement : public Waitable, public AcquireInterface
    {
    public:
        virtual bool TryAcquireCommit();

        Semaphore* pSemaphore;
        int        Count;
    };

    // src: PC_PDB_2019 0x14203e310
    bool SemaphoreWaitableIncrement::TryAcquireCommit()
    {
        return pSemaphore ? true : false;
    }
}
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquireCommit

// @f4 0x14203e660  Scaleform/kernel/SF_Threads.cpp:145
struct Inner
{
    virtual void unk00();
    virtual bool unk08();
};

struct Outer
{
    Inner* inner;
    void* other;
};

void Scaleform_Event_PulseEvent(void* other);

void Scaleform_Waitable_SingleWaitHandler(Outer* self)
{
    if (self->inner->unk08())
        Scaleform_Event_PulseEvent(self->other);
}

// @f4 0x142c00ac0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_AcquireInterface_vftable;
extern void* di_SF_Threads;

void atexit_Scaleform_DefaultAcquireInterface_GetDefaultAcquireInterface_di()
{
    di_SF_Threads = &Scaleform_AcquireInterface_vftable;
}
