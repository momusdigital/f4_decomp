// Functions of bshavok/bhkMultithreadedSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141db8ff0  bshavok/bhkMultithreadedSystem.cpp:284
uint64_t bhkMultithreadedSystem_QuitMTSystem();
uint64_t SettingT_INISettingCollection_InitCollection();
class DispatchInterface_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t Setting_dtor(uint64_t);

extern unsigned char SettingT_INISettingCollection_vftable[];
extern uint64_t SettingT_INISettingCollection_pCollection;
extern uint64_t BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;

uint64_t bhkMultithreadedSystem_dtor(uint64_t self)
{
    bhkMultithreadedSystem_QuitMTSystem();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value2)));
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(SettingT_INISettingCollection_vftable);
    SettingT_INISettingCollection_InitCollection();
    const uint64_t value6 = SettingT_INISettingCollection_pCollection;
    reinterpret_cast<DispatchInterface_36*>(value6)->Invoke(self + 0x8);
    const uint64_t callResult5 = Setting_dtor(self + 0x8);
    BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem = 0;
    return callResult5;
}

// @f4 0x141db9050  bshavok/bhkMultithreadedSystem.cpp:297
struct bhkMultithreadedSystem;
struct Local8;

struct bhkMultithreadedSystem
{
	char pad00[0x20];
	unsigned int uiMTResourceOwner;
    void AcquireMTResources(bool auiArg1);
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
void bhkMultithreadedSystem_InitMTSystem(bhkMultithreadedSystem*, void*, unsigned int);

void bhkMultithreadedSystem::AcquireMTResources(bool auiArg1)
{
	Local8 kLocal8;
	unsigned int r0 = (unsigned int)GetCurrentThreadId();
	kLocal8.u0 = (unsigned int)r0;
	if (!uiMTResourceOwner)
	{
	bhkMultithreadedSystem_InitMTSystem(this, &kLocal8, (unsigned char)((unsigned char)auiArg1));
	}
}

// @f4 0x141db90a0  bshavok/bhkMultithreadedSystem.cpp:403
int bhkMultithreadedSystem_QMaxNumHavokJobThreads(void* self) { return 6; }

// @f4 0x141db9460  Havok/common/base/thread/jobqueue/hkJobQueue.h:119
struct hkJobQueueCinfo
{
	char pad00[0x20];
	unsigned int m_maxNumJobTypes;
};
void hkJobQueueHwSetup_ctor(hkJobQueueCinfo* apThis);

hkJobQueueCinfo* hkJobQueueCinfo_ctor(hkJobQueueCinfo* apThis)
{
	hkJobQueueHwSetup_ctor(apThis);
	apThis->m_maxNumJobTypes = 0xf;
	return apThis;
}

// @f4 0x141db9500  Havok/common/base/thread/jobqueue/hkJobQueue.h:151
namespace ns_hkJobQueue_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkJobQueue_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x350);
}
}   // namespace ns_hkJobQueue_operator_new

// @f4 0x141db9530  Havok/common/base/thread/pool/hkThreadPool.h:23
namespace ns_hkThreadPool_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkThreadPool_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkThreadPool_operator_new

// @f4 0x141db9560  Havok/common/base/thread/jobqueue/hkJobQueue.h:151
namespace ns_hkJobQueue_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkJobQueue_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x350);
    }
}
}   // namespace ns_hkJobQueue_operator_delete

// @f4 0x141db95a0  Havok/common/base/thread/pool/hkThreadPool.h:23
namespace ns_hkThreadPool_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkThreadPool_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkThreadPool_operator_delete

// @f4 0x141db95f0
namespace ns_bhkThreadPool_scalar_deleting_dtor {
struct bhkThreadPool;
struct Result0;
class hkMemoryAllocator;

struct bhkThreadPool
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(bhkThreadPool*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

bhkThreadPool* bhkThreadPool_scalar_deleting_dtor(bhkThreadPool* apThis, unsigned char auiArg1)
{
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x38;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->blockFree(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_bhkThreadPool_scalar_deleting_dtor

// @f4 0x141db9650
namespace ns_hkJobQueue_scalar_deleting_dtor {
struct Result1;
class hkMemoryAllocator;

struct Result1
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkJobQueue_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkJobQueue_scalar_deleting_dtor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkJobQueue_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->blockFree(auiArg0, 0x350);
	}
	}
	return auiArg0;
}
}   // namespace ns_hkJobQueue_scalar_deleting_dtor

// @f4 0x141db96a0
namespace ns_hkThreadPool_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141db96a0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}



class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkThreadPool : public hkReferencedObject
{
public:
    virtual ~hkThreadPool() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkThreadPool) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkThreadPool_scalar_deleting_dtor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkThreadPool::hkThreadPool_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkThreadPool::~hkThreadPool();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkThreadPool_scalar_deleting_dtor

// @f4 0x141db9700  bshavok/bhkMultithreadedSystem.cpp:158
// Same code as 0x140390920 (matched). Original name unknown.
extern void hkJobQueue_processAllJobs(void* context, bool flag);
void bhkThreadPool_ProcessJobQueueFn(void* context)
{
    hkJobQueue_processAllJobs(context, true);
}

// @f4 0x141db9710  bshavok/bhkMultithreadedSystem.cpp:164
class hkTaskQueue { public: enum WaitingMode : int; void processTasks(WaitingMode); };
struct QueueOptions { hkTaskQueue* queue; hkTaskQueue::WaitingMode mode; };

void bhkThreadPool_ProcessTaskQueueFn(const QueueOptions* options)
{
    options->queue->processTasks(options->mode);
}

// @f4 0x141db9720  bshavok/bhkMultithreadedSystem.cpp:243
class bhkThreadPool;

// src: RTTI (slot 10 of bhkThreadPool's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkThreadPool_appendTimerData(bhkThreadPool* object)
{
}

// @f4 0x141db9730  bshavok/bhkMultithreadedSystem.cpp:247
class bhkThreadPool;

// src: RTTI (slot 11 of bhkThreadPool's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkThreadPool_clearTimerData(bhkThreadPool* object)
{
}

// @f4 0x141db9740  bshavok/bhkMultithreadedSystem.cpp:255
class bhkThreadPool;

// src: RTTI (slot 12 of bhkThreadPool's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkThreadPool_gcThreadMemoryOnNextCompletion(bhkThreadPool* object)
{
}

// @f4 0x141db9750  bshavok/bhkMultithreadedSystem.cpp:233
namespace ns_bhkThreadPool_getNumThreads {
struct bhkThreadPool
{
    int unk00;
    int unk04;
    int m_memSizeAndRefCount;
    int unk0c;
    int unk10;
    int unk14;
    int TaskQueueArgs_Second;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int JobListProtect;
    int uiNumThreads;
};
int bhkThreadPool_getNumThreads(const bhkThreadPool* record)
{
    return record->uiNumThreads;
}
}   // namespace ns_bhkThreadPool_getNumThreads

// @f4 0x141db9760  bshavok/bhkMultithreadedSystem.cpp:225
extern bool BSJobs_JobList_IsSubmitted(void* object);
extern bool BSJobs_JobList_TryWait(void* object);

// src: reasoned name; reports when either required child condition is not satisfied.
bool HasUnsatisfiedChildCondition(void* owner)
{
    void* child = *reinterpret_cast<void**>(static_cast<char*>(owner) + 0x20);
    if (BSJobs_JobList_IsSubmitted(child)) {
        child = *reinterpret_cast<void**>(static_cast<char*>(owner) + 0x20);
        if (BSJobs_JobList_TryWait(child))
            return false;
    }
    return true;
}

// @f4 0x141db97a0  bshavok/bhkMultithreadedSystem.cpp:190
namespace ns_bhkThreadPool_processJobQueue {
// src: PC_PDB_2019 0x141db97a0
// bhkThreadPool::processJobQueue(hkJobQueue* apJobQueue, hkJobType)

struct hkJobQueue;
enum hkJobType { HK_JOBTYPE_DUMMY = 0 };

namespace BSJobs {
struct JobList { bool IsSubmitted() const; };
}
extern "C" {
    void BSJobs_JobList_AddJob(BSJobs::JobList*, void (*)(void*), void*, const char*);
    void BSJobs_JobList_Submit(BSJobs::JobList*, hkJobQueue*, bool);
    void BSJobs_JobList_Wait(BSJobs::JobList*);
    void bhkThreadPool_ProcessJobQueueFn_address(void*);
}

struct BSNonReentrantSpinLock { volatile long m_lock; };

struct hkThreadPool {
    void* m_vtable;                          // +0x00
    void* m_taskQueueArgs[2];                // +0x08
    BSJobs::JobList* pJobList;               // +0x20
    void* pWaitJobListEventFlag;             // +0x28
    BSNonReentrantSpinLock JobListProtect;   // +0x30
    unsigned int uiNumThreads;               // +0x34
};

struct bhkThreadPool : hkThreadPool {
    virtual void processJobQueue(hkJobQueue*, hkJobType);
};

struct LockRef { BSNonReentrantSpinLock* p; };
struct Retry { unsigned int n; };

void bhkThreadPool::processJobQueue(hkJobQueue* apJobQueue, hkJobType) {
    LockRef lock = { &JobListProtect };
    Retry retry = { 0 };
    while (_InterlockedCompareExchange(&lock.p->m_lock, 1, 0) != 0) {
        if (retry.n < 10000) { ++retry.n; Sleep(0); }
        else Sleep(1);
    }
    _mm_mfence();

    if (pJobList->IsSubmitted())
        BSJobs_JobList_Wait(pJobList);

    for (unsigned int i = 0; i < uiNumThreads; ++i)
        BSJobs_JobList_AddJob(pJobList, &bhkThreadPool_ProcessJobQueueFn_address, apJobQueue, 0);
    BSJobs_JobList_Submit(pJobList, 0, false);

    if (lock.p) { _mm_mfence(); _InterlockedExchange(&lock.p->m_lock, 0); }
}
}   // namespace ns_bhkThreadPool_processJobQueue

// @f4 0x141db9870  bshavok/bhkMultithreadedSystem.cpp:208
namespace ns_bhkThreadPool_processTaskQueue {
extern unsigned char bhkThreadPool_ProcessTaskQueueFn_address[];
extern void (*imp_Sleep)(int);
void BSJobs_JobList_AddJob(__int64, __int64, __int64, int);
void BSJobs_JobList_Submit(__int64, int, int);
void BSJobs_JobList_Wait(__int64);
__int64 BSJobs_JobList_IsSubmitted(__int64);

struct SpLk46 { volatile long l; void Lock() throw() { unsigned int n = 0; while (_InterlockedCompareExchange(&l, 1, 0) != 0) { if (n < 10000) { ++n; imp_Sleep(0); } else { imp_Sleep(1); } } _mm_mfence(); } void Unlock() throw() { _mm_mfence(); _InterlockedExchange(&l, 0); } }; void bhkThreadPool_processTaskQueue(__int64 self, __int64 apTaskQueue, int aeWaitingMode)
{
    unsigned int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    struct { __int64 rz_v; } v1012;
    unsigned int v1013;
    ;
    unsigned int v1015;
    ;
    ;
    __int64 v1031;
    __int64 submitted;
    __int64 v1045;
    struct { unsigned int rz_v; } v1058;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    unsigned int v1062;
    __int64 v1076;
    unsigned int v1077;
    unsigned int v1078;
    int interlockedExchange;
    ;
    ;
    ;
    __int64 t26;
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (unsigned int)((unsigned int)(aeWaitingMode));
    v1010 = (__int64)((__int64)(apTaskQueue));
    v1011 = (__int64)((__int64)(self));
    v1012.rz_v = (__int64)((__int64)(self) + (__int64)48);
    v1013 = (unsigned int)((unsigned int)0);

    v1015 = (unsigned int)((int)1);

    ((SpLk46*)(v1012.rz_v))->Lock();

    v1031 = (__int64)(*(__int64*)((char*)(v1011) + 32));
    submitted = (__int64)BSJobs_JobList_IsSubmitted((__int64)(v1031));
    if ((unsigned char)(submitted) != (unsigned char)0) {
        v1045 = (__int64)(*(__int64*)((char*)(v1011) + 32));
        BSJobs_JobList_Wait((__int64)(v1045));
    }
    v1058.rz_v = (unsigned int)(v1008);
    *(__int64*)((char*)(v1011) + 16) = (__int64)(v1010);
    *(int*)((char*)(v1011) + 24) = (int)(v1009);
    if ((unsigned int)*(int*)((char*)(v1011) + 52) > v1058.rz_v) {
        do {
            v1059 = (__int64)(*(__int64*)((char*)(v1011) + 32));
            v1060 = (__int64)(v1011 + (__int64)16);
            v1061 = (__int64)((__int64)bhkThreadPool_ProcessTaskQueueFn_address);
            v1062 = (unsigned int)((unsigned int)0);
            BSJobs_JobList_AddJob((__int64)(v1059), (__int64)(v1061), (__int64)(v1060), (int)((int)(v1062)));
            v1058.rz_v = (unsigned int)(v1058.rz_v + (unsigned int)1);
        } while (v1058.rz_v < (unsigned int)*(int*)((char*)(v1011) + 52));
    }
    v1076 = (__int64)(*(__int64*)((char*)(v1011) + 32));
    v1077 = (unsigned int)((unsigned int)0);
    v1078 = (unsigned int)((unsigned int)0);
    BSJobs_JobList_Submit((__int64)(v1076), (int)((int)(v1078)), (int)((int)(v1077)));
    if (v1012.rz_v != (__int64)0) {
        _mm_mfence();
        t26 = (__int64)((__int64)&*(int*)((char*)(v1012.rz_v)));
        interlockedExchange = (int)_InterlockedExchange((long*)(t26), (long)((int)(v1008)));
    }
    return;
}
}   // namespace ns_bhkThreadPool_processTaskQueue

// @f4 0x141db9960  bshavok/bhkMultithreadedSystem.cpp:237
namespace ns_bhkThreadPool_setNumThreads {
struct bhkThreadPool
{
    int unk00;
    int unk04;
    int m_memSizeAndRefCount;
    int unk0c;
    int unk10;
    int unk14;
    int TaskQueueArgs_Second;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int JobListProtect;
    int uiNumThreads;
};
void bhkThreadPool_setNumThreads(bhkThreadPool* record, int numThreads)
{
    record->uiNumThreads = numThreads;
}
}   // namespace ns_bhkThreadPool_setNumThreads

// @f4 0x141db9970  bshavok/bhkMultithreadedSystem.cpp:229
class bhkThreadPool;

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

// src: RTTI (slot 7 of bhkThreadPool's vtable); the function's name is not known. Waits without a time limit on the
// pool's event (the handle its +0x28 record holds).
unsigned long bhkThreadPool_waitForCompletion(bhkThreadPool* object)
{
    void** event = *reinterpret_cast<void***>(reinterpret_cast<char*>(object) + 0x28);
    return WaitForSingleObjectEx(*event, 0xFFFFFFFF, 0);
}
