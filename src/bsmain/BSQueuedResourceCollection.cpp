// Functions of bsmain/BSQueuedResourceCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <emmintrin.h>
#include "enums/BS_TASK_STATE.h"
#include "enums/IO_TASK_PRIORITY.h"

// @f4 0x141ca8810  bsmain/BSQueuedResourceCollection.cpp:22
namespace ns_BSQueuedResourceCollectionBase_ctor {
extern "C" void QueuedFile_ctor(void* self, int a, int b, bool c);
extern "C" void BSResource_IEntryDB_PostFlushNotify_ctor(void* self);
extern "C" void* BSQueuedResourceCollectionBase_vftable_QueuedFile;
extern "C" void* BSQueuedResourceCollectionBase_vftable_BSResource;

struct BSQueuedResourceCollectionBase {
    void* vtable;
    uint8_t unk08[0x58];
    void* vtable60;
    uint8_t unk68[0x10];
    uint32_t uiBusyCount;
    uint32_t ePreviousPriority;
    uint8_t bWarnOnError;
};

extern "C" BSQueuedResourceCollectionBase* BSQueuedResourceCollectionBase_ctor(BSQueuedResourceCollectionBase* self)
{
    QueuedFile_ctor(self, IO_TASK_PRIORITY_VERY_LOW, 0, true);
    BSResource_IEntryDB_PostFlushNotify_ctor(&self->vtable60);
    self->vtable = &BSQueuedResourceCollectionBase_vftable_QueuedFile;
    self->uiBusyCount = 0;
    self->vtable60 = &BSQueuedResourceCollectionBase_vftable_BSResource;
    self->ePreviousPriority = IO_TASK_PRIORITY_VERY_LOW;
    self->bWarnOnError = 1;
    return self;
}
}   // namespace ns_BSQueuedResourceCollectionBase_ctor

// @f4 0x141ca8880  bsmain/BSQueuedResourceCollection.cpp:29
namespace ns_BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY {
extern "C" void QueuedFile_ctor(void* self);
extern "C" void BSResource_IEntryDB_PostFlushNotify_ctor(void* self);
extern "C" void QueuedFile_BeginQueuing(void* self);
extern "C" void* BSQueuedResourceCollectionBase_vftable_QueuedFile;
extern "C" void* BSQueuedResourceCollectionBase_vftable_BSResource;

struct BSQueuedResourceCollectionBase {
    void* vtable;
    uint8_t unk08[0x58];
    void* vtable60;
    uint8_t unk68[0x10];
    uint32_t uiBusyCount;
    uint32_t ePreviousPriority;
    uint8_t bWarnOnError;
};

extern "C" BSQueuedResourceCollectionBase* BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollectionBase* self)
{
    QueuedFile_ctor(self);
    BSResource_IEntryDB_PostFlushNotify_ctor(&self->vtable60);
    self->vtable = &BSQueuedResourceCollectionBase_vftable_QueuedFile;
    self->uiBusyCount = 0;
    self->ePreviousPriority = IO_TASK_PRIORITY_VERY_LOW;
    self->bWarnOnError = 1;
    self->vtable60 = &BSQueuedResourceCollectionBase_vftable_BSResource;
    QueuedFile_BeginQueuing(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY

// @f4 0x141ca88f0  bsmain/BSQueuedResourceCollection.cpp:39
extern "C" bool BSResource_IEntryDB_PostFlushNotify_TryAbort(void* self);
extern "C" void QueuedFile_Cancel(void* self, uint32_t a, void* b);
extern "C" void BSResource_IEntryDB_PostFlushNotify_Aborted(void* self);

struct Cls {
    uint8_t unk00[0x60];
    uint8_t unk60[0x10];
};

extern "C" void BSQueuedResourceCollectionBase_Cancel(Cls* self, uint32_t a, void* b)
{
    if (BSResource_IEntryDB_PostFlushNotify_TryAbort(&self->unk60)) {
        QueuedFile_Cancel(self, a, b);
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*)>(vtbl[0x11])(self);
        void** vtbl2 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*)>(vtbl2[0xd])(self);
        BSResource_IEntryDB_PostFlushNotify_Aborted(&self->unk60);
    }
}

// @f4 0x141ca8960  bsmain/BSQueuedResourceCollection.cpp:51
void QueuedFile_Requeue();

void BSQueuedResourceCollectionBase_Requeue(void)
{
    QueuedFile_Requeue();
    return;
}

// @f4 0x141ca8970  bsmain/BSQueuedResourceCollection.cpp:31
extern int (__cdecl* imp_strncpy_s)(char* destination, unsigned long long size, const char* source, unsigned long long count);  // the strncpy_s import slot

extern const char str_Queued_resource_collection[];  // "Queued resource collection"

// src: string in the image (the fixed name "Queued resource collection"); copies it into the buffer and returns false. Name unknown.
bool BSQueuedResourceCollectionBase_GetDescription(void* object, char* buffer, unsigned int size)
{
    imp_strncpy_s(buffer, (unsigned long long)size + 1, str_Queued_resource_collection, size);
    return false;
}

// @f4 0x141ca89a0  bsmain/BSQueuedResourceCollection.cpp:99
namespace ns_BSQueuedResourceCollectionBase_DoOnQueueMe {
extern "C" void IOManager_AddTask(void* manager, void* obj);
extern "C" void* pIOManager_2;

struct BSQueuedResourceCollectionBase {
    virtual void vfunc00();
    virtual void GetDescription();
    virtual void Run();
    virtual void Finish();
    virtual void Cancel();
    virtual void Process();
    virtual void PostProcess();
    virtual void Requeue();
    virtual void GenerateKey();
    virtual void TryCompleteTask();
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    virtual void DoOnCanceled();
    virtual void DoOnCollectionFinished();
    virtual void DoRequestHandles();
    virtual void DoRegisterPostFlush();
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    volatile long unk30;
    uint32_t eState;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent;
    uint64_t pChildren;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pNext;
    uint32_t uiBusyCount;
};

extern "C" void BSQueuedResourceCollectionBase_DoOnQueueMe(BSQueuedResourceCollectionBase* self)
{
    self->DoRequestHandles();
    if (self->uiBusyCount != 0) {
        _InterlockedIncrement(&self->unk30);
        IOManager_AddTask(pIOManager_2, self);
        self->DoRegisterPostFlush();
    } else {
        self->eState = BS_TASK_STATE_COMPLETED;
    }
}
}   // namespace ns_BSQueuedResourceCollectionBase_DoOnQueueMe

// @f4 0x141ca89f0  bsmain/BSQueuedResourceCollection.cpp:118
class BGSArtObjectCloneTask;

void BSQueuedResourceCollectionBase_DoOnCanceled(BGSArtObjectCloneTask*)
{
}

// @f4 0x141ca8a00  bsmain/BSQueuedResourceCollection.cpp:124
uint64_t IOManager_RemoveTask(uint64_t, uint64_t, uint32_t);

extern uint64_t pIOManager_2;

void BSQueuedResourceCollectionBase_DoOnChildrenFinished(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x34);
    if (!(value1 > 1)) {
        uint32_t atomicValue2 = value1;
        const bool atomicSuccess3 = reinterpret_cast<std::atomic<uint32_t>*>(self + 0x34)->compare_exchange_strong(atomicValue2, 3);
        if (!(!atomicSuccess3)) {
            _mm_mfence();
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self + 0x78);
            if (!(value5 != 0)) {
                *reinterpret_cast<uint32_t*>(self + 0x34) = 5;
                if (!(value1 != 1)) {
                    const uint64_t value7 = pIOManager_2;
                    IOManager_RemoveTask(value7, self, 3);
                    return;
                }
                return;
            }
            *reinterpret_cast<uint32_t*>(self + 0x34) = value1;
            return;
        }
        return;
    }
    return;
}

// @f4 0x141ca8a50  bsmain/BSQueuedResourceCollection.cpp:148
namespace ns_BSQueuedResourceCollectionBase_DoOnNotify {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class IOTask;

// InterlockedCompareExchange requires volatile long*; the state field itself is plain BS_TASK_STATE.
typedef volatile long VolatileLong;

enum IO_TASK_PRIORITY
{
};

enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_LOCKED = 3,
    BS_TASK_STATE_FINISHING = 4,
    BS_TASK_STATE_FINISHED = 5,
};

class IOManager
{
public:
    unsigned int GetThreadID() const;
    bool RemoveTask(IOTask* apTask);

    uint8_t unk0000[0x1420];
    unsigned int uiThreadID;
    uint8_t unk1424[0x1438 - 0x1424];
    bool bPaused;
};

// IOManager singleton pointer
extern IOManager* pIOManager_2;

class IOTask
{
public:
    virtual ~IOTask();
    virtual bool GetName(char* apBuffer, unsigned int auiBufferSize);
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE aeState, void* apArg);
    virtual void Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aePriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    uint64_t uiKey;
    IOTask* pLeft;
    IOTask* pRight;
    void* ppRoot;
    void* uiParentAndBlack;
    unsigned int uiRefCount;
    BS_TASK_STATE eTaskState;
    bool bRequiresMainThread;
};

class QueuedChildren;
class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();
    virtual void Cancel(BS_TASK_STATE aeState, void* apArg);
    virtual void Requeue(IO_TASK_PRIORITY aePriority);
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    virtual void Vf68();
    virtual void Vf70();
    virtual void Vf78();

    bool QQueueing() const;
    void CheckFinished();

    uint8_t unk40[0x48 - 0x40];
    QueuedFile* pParent;
    QueuedChildren* pChildren;
    long eQueueState;
    uint8_t unk5C[0x60 - 0x5C];
};

namespace BSResource {
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
            virtual bool DoOnNotify() = 0;
            virtual void DecRef() = 0;

            long eNotifyState;
            void* pNextNotify;
        };
    };
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    virtual void Vf80() = 0;
    virtual void Vf88() = 0;
    virtual unsigned int Vf90(IO_TASK_PRIORITY aePrevPriority, IO_TASK_PRIORITY aeNewPriority) = 0;
    virtual unsigned int DoGetBusyHandleCount() = 0;
    virtual void VfA0() = 0;

protected:
    virtual bool DoOnNotify();

    unsigned int uiBusyCount;
    IO_TASK_PRIORITY ePreviousPriority;
    bool bWarnOnError;
};

// src: PC_PDB_2019 0x141ca8a50
bool BSQueuedResourceCollectionBase::DoOnNotify()
{
    auto CanCompleteOnCurrentThread = [this]() -> bool {
        if (bRequiresMainThread) {
            unsigned long uiThreadID = GetCurrentThreadId();
            if (uiThreadID == pIOManager_2->GetThreadID() && pIOManager_2->bPaused)
                return false;
        }
        return true;
    };

    BS_TASK_STATE ePrevState = eTaskState;
    bool bKeepNotifying = QQueueing();
    if (!bKeepNotifying &&
        (ePrevState == BS_TASK_STATE_PENDING || ePrevState == BS_TASK_STATE_QUEUED) &&
        _InterlockedCompareExchange((VolatileLong*)&eTaskState, BS_TASK_STATE_LOCKED, ePrevState) == ePrevState) {
        _mm_mfence();
        if (DoGetBusyHandleCount() == 0 && CanCompleteOnCurrentThread()) {
            uiBusyCount = 0;
            eTaskState = BS_TASK_STATE_FINISHING;
            CheckFinished();
            eTaskState = BS_TASK_STATE_FINISHED;
            if (ePrevState == BS_TASK_STATE_QUEUED)
                pIOManager_2->RemoveTask(this);
        } else {
            eTaskState = ePrevState;
            bKeepNotifying = true;
        }
    }
    return bKeepNotifying;
}
}   // namespace ns_BSQueuedResourceCollectionBase_DoOnNotify

// @f4 0x141ca8b50  bsmain/BSQueuedResourceCollection.cpp:185
struct RefCounted {
    void** vtable;
    uint8_t unk08[0x28];
    long refCount;
};


extern "C" void BSQueuedResourceCollectionBase_DoOnFinalize(void* rcx)
{
    RefCounted* self = (RefCounted*)rcx;
    RefCounted* obj = (RefCounted*)((uintptr_t)self - 0x60);

    if (_InterlockedDecrement(&obj->refCount) == 0)
    {
        if (obj != nullptr)
        {
            void** vtable = obj->vtable;
            void (*dtor)(RefCounted*, int) = (void (*)(RefCounted*, int))vtable[0];
            dtor(obj, 1);
        }
    }
}

// @f4 0x141ca8b80  bsmain/BSQueuedResourceCollection.cpp:190
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
};


void BSQueuedResourceCollectionBase_DoOnTaskFinished(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s14();
    return;
}

// @f4 0x141ca8b90  bsmain/BSQueuedResourceCollection.cpp:197
class BGSQueuedGrassModelHandles;

void BSQueuedResourceCollectionBase_DoOnCollectionFinished(BGSQueuedGrassModelHandles*)
{
}

// @f4 0x141ca8ba0  bsmain/BSQueuedResourceCollection.cpp:194
class BGSQueuedGrassModelHandles;

void BSQueuedResourceCollectionBase_DoRequestHandles(BGSQueuedGrassModelHandles*)
{
}

// @f4 0x141ca8bb0  bsmain/BSQueuedResourceCollection.cpp:57
class LODController {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual int32_t Decrease(int32_t from, int32_t to);
    virtual int32_t Refresh(int32_t level);

    bool BSQueuedResourceCollectionBase_RunRequeueOrPoll();

    uint8_t unk08[7];
    uint8_t targetLevel;
    uint8_t unk10[0x68];
    int32_t result;
    int32_t currentLevel;
};

// Moves toward the target level; returns whether it succeeded.
bool LODController::BSQueuedResourceCollectionBase_RunRequeueOrPoll() {
    int32_t target = targetLevel;
    int32_t current = currentLevel;
    if (target < current) {
        result = Decrease(current, target);
        currentLevel = target;
    } else {
        result = Refresh(current);
    }
    return result == 0;
}

// @f4 0x141ca8c00  bsmain/BSQueuedResourceCollection.cpp:75
namespace ns_BSQueuedResourceCollectionBase_RunRequeueOrForce {
struct BSQueuedResourceCollectionBaseVtbl
{
    uint8_t pad00[0x90];
    uint32_t (*fn90)(void* self, uint32_t old, uint32_t arg);
    uint8_t pad98[8];
    void (*fnA0)(void* self);
};

class BSQueuedResourceCollectionBase
{
public:
    BSQueuedResourceCollectionBaseVtbl* vtbl;
    uint8_t pad08[7];
    uint8_t field0F;
    uint8_t pad10[0x68];
    uint32_t uiBusyCount;
    uint32_t ePreviousPriority;

    bool RunRequeueOrForce();
};

// src: PC_PDB_2019 0x141ca8c00
bool BSQueuedResourceCollectionBase::RunRequeueOrForce()
{
    uint32_t value = (uint32_t)field0F;
    uint32_t old = ePreviousPriority;
    if ((int)value < (int)old)
    {
        uint32_t result = vtbl->fn90(this, old, value);
        ePreviousPriority = value;
        uiBusyCount = result;
    }
    else
    {
        vtbl->fnA0(this);
    }
    return uiBusyCount == 0;
}
}   // namespace ns_BSQueuedResourceCollectionBase_RunRequeueOrForce

// @f4 0x141ca8c60  bsmain/BSQueuedResourceCollection.cpp:93
namespace ns_BSQueuedResourceCollectionBase_TryCompleteTask {
// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0
};

// src: PC_PDB_2019 (QueuedFile, reduced to the slots and fields used here)
class QueuedFile
{
public:
    virtual ~QueuedFile();                  // 00
    virtual void GetDescription();
    virtual void Run();
    virtual void Finish();
    virtual void Cancel();
    virtual void Process();
    virtual void PostProcess();
    virtual void Requeue();
    virtual void GenerateKey();
    virtual bool TryCompleteTask();         // 09
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    virtual void DoOnCanceled();
    virtual void DoOnCollectionFinished();
    virtual void DoRequestHandles();
    virtual void DoRegisterPostFlush();
    virtual void DoClearHandles();
    virtual unsigned int UpdatePriority(IO_TASK_PRIORITY aeOld, IO_TASK_PRIORITY aeNew);   // 12
    virtual void DoGetBusyHandleCount();
    virtual void ProcessCompletedTasks();   // 14

    volatile long uiRefCount;               // 08
    char cState[3];                         // 0c
    unsigned char cPriority;                // 0f
};

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase, reduced)
class BSQueuedResourceCollectionBase : public QueuedFile
{
public:
    virtual bool TryCompleteTask();

    char m_queuedFileData[0x78 - 0x10];
    unsigned int uiBusyCount;               // 78
    IO_TASK_PRIORITY ePreviousPriority;     // 7c
    bool bWarnOnError;                      // 80
};

// src: PC_PDB_2019 0x141ca8c60
// When the task's priority rose, re-queues the busy entries at the new priority; otherwise finishes completed
// entries. Done once nothing is busy.
bool BSQueuedResourceCollectionBase::TryCompleteTask()
{
    IO_TASK_PRIORITY ePriority = (IO_TASK_PRIORITY)cPriority;
    if (ePriority < ePreviousPriority) {
        uiBusyCount = UpdatePriority(ePreviousPriority, ePriority);
        ePreviousPriority = ePriority;
    } else {
        ProcessCompletedTasks();
    }
    return uiBusyCount == 0;
}
}   // namespace ns_BSQueuedResourceCollectionBase_TryCompleteTask

// @f4 0x141ca8cd0  bsmain/BSQueuedResourceCollection.cpp:152
namespace ns_BSQueuedResourceCollection_lambda_4ac561ea_operator_call {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned (the renderer: a busy flag at 0x1438)
struct IOManager
{
    uint8_t unk0000[0x1438];
    bool    bTasksPaused; // 0x1438
};

extern IOManager* pIOManager_2;

unsigned long IOManager_GetThreadID(IOManager* renderer); // the render thread's id

// src: reasoned
struct Settings
{
    uint8_t unk00[0x38];
    bool    deferred; // 0x38
};

// src: reasoned
struct Owner
{
    bool BSQueuedResourceCollection_lambda_4ac561ea_operator_call() const;

    Settings* settings; // 0x00
};

// Whether the work may run now: not when deferring on the render thread while the renderer is busy.
bool Owner::BSQueuedResourceCollection_lambda_4ac561ea_operator_call() const
{
    if (settings->deferred)
    {
        unsigned long thread = GetCurrentThreadId();
        if (thread == IOManager_GetThreadID(pIOManager_2) && pIOManager_2->bTasksPaused)
            return false;
    }
    return true;
}
}   // namespace ns_BSQueuedResourceCollection_lambda_4ac561ea_operator_call

// @f4 0x141ca8d30
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSResource_IEntryDB_PostFlushNotify_dtor(void* ptr);
void QueuedFile_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSQueuedResourceCollectionBase_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSResource_IEntryDB_PostFlushNotify_dtor(self + 96);
    QueuedFile_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
