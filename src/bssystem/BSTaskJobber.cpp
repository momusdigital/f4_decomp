// Functions of bssystem/BSTaskJobber in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <memory>
#include "shared/ListNode.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x141b60b10  bssystem/BSTaskJobber.cpp:26
namespace ns_BSTaskJobber_Task_ctor {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7Task@BSTaskJobber@@6B@. Explicit ABI storage view.
extern const unsigned char BSTaskJobber_Task_vftable[];
struct Fields {void* first;void* second;};
namespace BSTaskJobber {
struct Task {const void* vtable;Fields fields;Task* BSTaskJobber_Task_ctor();};
Task* Task::BSTaskJobber_Task_ctor(){vtable=BSTaskJobber_Task_vftable;memset(&fields,0,sizeof(fields));return this;}
}
}   // namespace ns_BSTaskJobber_Task_ctor

// @f4 0x141b60b30  bssystem/BSTaskJobber.cpp:30
namespace ns_BSTaskJobber_Task_dtor {
// The destructor of BSTaskJobber::Task: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSTaskJobber {
// src: RTTI
class Task {
public:
    virtual ~Task();
};
}

BSTaskJobber::Task::~Task()
{
}
}   // namespace ns_BSTaskJobber_Task_dtor

// @f4 0x141b60b50  bssystem/BSTaskJobber.cpp:34
namespace ns_BSTaskJobber_Task_TaskYield {
void* BSTaskJobber_YieldTask(void* owner, void* task);

struct Task {
    void* unk00;   // 00
    void* unk08;   // 08
    void* owner;   // 10
    void* TaskYield();
};

// src: reasoned; BSTaskJobber_YieldTask on the task owner with the task. Name unknown.
void* Task::TaskYield()
{
    return BSTaskJobber_YieldTask(owner, this);
}
}   // namespace ns_BSTaskJobber_Task_TaskYield

// @f4 0x141b60b70  bssystem/BSTaskJobber.cpp:55
namespace ns_BSTaskJobber_ctor {
// src: PC_PDB_2019 0x141b60b70

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned* apInitFence);
};

namespace BSJobs {
    class JobList;
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : uiLock(0) {}
    uint64_t uiLock;
};

class BSTaskJobber {
public:
    struct Task;

    BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs);
    virtual ~BSTaskJobber();

    BSJobs::JobList* pJobListA[2];
    Task** pJobListAddingHeads;
    Task*** ppJobListAddingTails;
    Task* pYieldingTaskHead;
    Task** ppYieldingTaskTail;
    unsigned int uiMaxJobs;
    unsigned int uiWhichJoblistAdding;
    unsigned int uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    bool bSharedSlots;
};

BSTaskJobber::BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs)
    : pJobListAddingHeads(0)
    , ppJobListAddingTails(0)
    , pYieldingTaskHead(0)
    , ppYieldingTaskTail(&pYieldingTaskHead)
    , uiMaxJobs(auiMaxJobs)
    , uiWhichJoblistAdding(0)
    , kListProtect()
    , bSharedSlots(abSharedSlots)
{
    pJobListA[1] = 0;
    pJobListA[0] = 0;
    uiAddedCount[0] = 0;
    uiAddedCount[1] = 0;

    if (abSharedSlots) {
        size_t uiSize = static_cast<size_t>(auiMaxJobs) * 16;
        void* pMem = MemoryManager::GetSingleton()->Allocate(uiSize, 0, false);
        pJobListAddingHeads = static_cast<Task**>(pMem);
        ppJobListAddingTails = reinterpret_cast<Task***>(static_cast<Task**>(pMem) + uiMaxJobs);
        memset(pMem, 0, uiSize);
    }
}
}   // namespace ns_BSTaskJobber_ctor

// @f4 0x141b60c30  bssystem/BSTaskJobber.cpp:70
extern "C" void* BSTaskJobber_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void BSTaskJobber_dtor(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    *reinterpret_cast<void**>(self) = &BSTaskJobber_vftable;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}

// @f4 0x141b60de0  bssystem/BSTaskJobber.cpp:130
namespace ns_BSTaskJobber_Shutdown {
extern "C" void BSTaskJobber_Reset(void* self);
extern "C" void BSJobs_JobList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSTaskJobber {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTaskJobber_Shutdown(BSTaskJobber* self)
{
    BSTaskJobber_Reset(self);

    void* p1 = self->unk08;
    if (p1 != nullptr) {
        BSJobs_JobList_dtor(p1);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p1, false);
    }

    void* p2 = self->unk10;
    if (p2 != nullptr) {
        BSJobs_JobList_dtor(p2);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p2, false);
    }
}
}   // namespace ns_BSTaskJobber_Shutdown

// @f4 0x141b60e90  bssystem/BSTaskJobber.cpp:240
namespace ns_BSTaskJobber_AttachTask {
// The intrusive list node.  src: reasoned name
struct Task {
    void* m_pField0;    // +0x00
    void* m_pField8;    // +0x08
    void* m_pField10;   // +0x10
};

// The lock owner.  src: reasoned name
struct BSTaskJobber {
    uint8_t m_pad000[0x30];
    Task* m_pField30;    // +0x30
    uint8_t m_pad038[0x10];
    volatile long m_lLock48; // +0x48
    bool AttachTask(Task* node);
};

// Pushes the node under the spin lock.  src: reasoned name
bool BSTaskJobber::AttachTask(Task* apTask)
{
    bool acquired = _InterlockedCompareExchange(&m_lLock48, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();

        apTask->m_pField10 = this;
        apTask->m_pField8 = 0;

        Task* pOld = m_pField30;
        pOld->m_pField0 = apTask;
        m_pField30 = (Task*)((char*)apTask + 8);

        _mm_mfence();
        _InterlockedExchange(&m_lLock48, 0);
    }

    return acquired;
}
}   // namespace ns_BSTaskJobber_AttachTask

// @f4 0x141b60ee0  bssystem/BSTaskJobber.cpp:253
namespace ns_BSTaskJobber_ForceProcess {
struct BSNonReentrantSpinLock
{
    volatile long lLock;
    bool TryLock() { bool ok = _InterlockedCompareExchange(&lLock, 1, 0) == 0; if (ok) _mm_mfence(); return ok; }
    void Unlock() { _mm_mfence(); _InterlockedExchange(&lLock, 0); }
};

struct BSPrecisionTimer { static long long GetTimer(); };
extern const float BSPrecisionTimer_fFrequencyMS;

class BSTaskJobber
{
public:
    struct Task { virtual ~Task(); virtual void Run(); Task* pNext; };
    void Flush();
    void ForceProcess(float afUpdateBudgetMS);

    virtual ~BSTaskJobber();
    char pad08[0x20];
    Task* pYieldingTaskHead;                // 0x28
    Task** ppYieldingTaskTail;              // 0x30
    char pad38[0x10];
    BSNonReentrantSpinLock kListProtect;    // 0x48
};

// src: PC_PDB_2019 0x141b60ee0
void BSTaskJobber::ForceProcess(float afUpdateBudgetMS)
{
    long long start = BSPrecisionTimer::GetTimer();
    long long budget = (long long)(BSPrecisionTimer_fFrequencyMS * afUpdateBudgetMS);
    do {
        Flush();
        if (kListProtect.TryLock()) {
            Task* t = pYieldingTaskHead;
            if (t) {
                pYieldingTaskHead = t->pNext;
                if (!pYieldingTaskHead)
                    ppYieldingTaskTail = &pYieldingTaskHead;
                t->pNext = 0;
                kListProtect.Unlock();
                t->Run();
            } else {
                kListProtect.Unlock();
                return;
            }
        }
    } while (BSPrecisionTimer::GetTimer() - start <= budget);
}
}   // namespace ns_BSTaskJobber_ForceProcess

// @f4 0x141b60fb0  bssystem/BSTaskJobber.cpp:282
namespace ns_BSTaskJobber_YieldTask {

struct BSTaskJobber {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ListNode** tail;
    uint64_t unk38;
    uint64_t unk40;
    BSSpinLock lock;
    void YieldTask(ListNode* node, void* data);
};

void BSTaskJobber::YieldTask(ListNode* apTask, void* data)
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&lock.owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    apTask->next = 0;
    ListNode** tailSlot = tail;
    *tailSlot = apTask;
    tail = &apTask->next;

    if (&lock != 0) {
        _mm_mfence();
        _InterlockedExchange((long*)&lock.owningThread, 0);
    }
}
}   // namespace ns_BSTaskJobber_YieldTask

// @f4 0x141b61050  bssystem/BSTaskJobber.cpp:291
namespace ns_BSTaskJobber_Flush {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
    unsigned int uiCount;
    SpinWait() : uiCount(0) {}
    void Wait() {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    volatile long lLock;
    void Lock();
    void Acquire() {
        SpinWait kSpin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            kSpin.Wait();
        _mm_mfence();
    }
    bool TryLock() {
        bool bLocked = _InterlockedCompareExchange(&lLock, 1, 0) == 0;
        if (bLocked)
            _mm_mfence();
        return bLocked;
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

struct BSNonReentrantAutoLock {
    BSNonReentrantSpinLock *pLock;
    BSNonReentrantAutoLock(BSNonReentrantSpinLock &arLock) : pLock(&arLock) { pLock->Acquire(); }
    ~BSNonReentrantAutoLock() {
        if (pLock)
            pLock->Unlock();
    }
};

namespace BSJobs {
class JobList {
public:
    void Submit(JobList *apWaitForJobList, bool abSingleThreaded);
};
}

class BSTaskJobber {
public:
    class Task {
    public:
        virtual ~Task();
        Task *pNext;
    };

    void *pVTable;
    BSJobs::JobList *pJobListA[2];
    Task **pJobListAddingHeads;
    Task ***ppJobListAddingTails;
    Task *pYieldingTaskHead;
    Task **ppYieldingTaskTail;
    unsigned int uiMaxJobs;
    unsigned int uiWhichJoblistAdding;
    unsigned int uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    BSNonReentrantSpinLock kAddProtect;
    bool bSharedSlots;

    void Flush();

private:
    bool GetJobListAvailable();
    bool AddTaskJob(Task *apTask);
    void SubmitJobList() {
        if (uiAddedCount[uiWhichJoblistAdding]) {
            pJobListA[uiWhichJoblistAdding]->Submit(0, false);
            uiWhichJoblistAdding ^= 1;
            uiAddedCount[uiWhichJoblistAdding] = 0;
        }
    }
};

// src: PC_PDB_2019 0x141b61050
void BSTaskJobber::Flush()
{
    if (!kAddProtect.TryLock())
        return;
    if (GetJobListAvailable()) {
        kListProtect.Lock();
        Task *pTask = pYieldingTaskHead;
        Task **ppOldTail = ppYieldingTaskTail;
        ppYieldingTaskTail = &pYieldingTaskHead;
        pYieldingTaskHead = 0;
        kListProtect.Unlock();
        if (pTask) {
            Task *pNext = pTask->pNext;
            bool bAdded;
            for (;;) {
                bAdded = AddTaskJob(pTask);
                if (!bAdded) {
                    SubmitJobList();
                    if (!GetJobListAvailable())
                        break;
                    bAdded = AddTaskJob(pTask);
                }
                if (bAdded != true)
                    break;
                if (!pNext)
                    break;
                pTask = pNext;
                pNext = pNext->pNext;
            }
            if (!bAdded) {
                BSNonReentrantAutoLock kLock(kListProtect);
                *ppYieldingTaskTail = pTask;
                ppYieldingTaskTail = ppOldTail;
            }
            SubmitJobList();
        }
    }
    kAddProtect.Unlock();
}
}   // namespace ns_BSTaskJobber_Flush

// @f4 0x141b611e0  bssystem/BSTaskJobber.cpp:106
namespace ns_BSTaskJobber_Reset {
bool BSJobs_JobList_IsSubmitted(void* object);
void BSJobs_JobList_Wait(void* object);

struct BSTaskJobber
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t lock2;
    uint32_t lock1;
    void Reset();
};

static inline void Lock(uint32_t* lock, uint32_t one, uint32_t zero)
{
    uint32_t spin = zero;
    while (_InterlockedCompareExchange(lock, (long)one, (long)zero) != (long)zero) {
        if (spin < 10000) {
            ++spin;
            Sleep(0);
        } else {
            Sleep(one);
        }
    }
    _mm_mfence();
}

static inline void Unlock(uint32_t* lock, uint32_t zero)
{
    if (lock != 0) {
        _mm_mfence();
        _InterlockedExchange(lock, (long)zero);
    }
}

void BSTaskJobber::Reset()
{
    uint32_t* firstLock = &lock1;
    Lock(firstLock, 1, 0);

    if (BSJobs_JobList_IsSubmitted(unk08))
        BSJobs_JobList_Wait(unk08);

    if (BSJobs_JobList_IsSubmitted(unk10))
        BSJobs_JobList_Wait(unk10);

    unk3c = 0;
    unk40 = 0;
    unk44 = 0;

    uint32_t* secondLock = &lock2;
    Lock(secondLock, 1, 0);

    unk30 = &unk28;
    unk28 = 0;

    Unlock(secondLock, 0);
    Unlock(firstLock, 0);
}
}   // namespace ns_BSTaskJobber_Reset

// @f4 0x141b612f0  bssystem/BSTaskJobber.cpp:351
struct Node {
    void* vtable;
    Node* next;
};

extern "C" void BSTaskJobber_JobFn(Node* self)
{
    Node* node = self;
    do {
        Node* next = node->next;
        void** vtable = reinterpret_cast<void**>(node->vtable);
        node->next = nullptr;
        reinterpret_cast<void(*)(Node*)>(vtable[1])(node);
        node = next;
    } while (node != nullptr);
}

// @f4 0x141b61340  bssystem/BSTaskJobber.cpp:309
namespace ns_BSTaskJobber_lambda_224d95ed_operator_call {
namespace BSJobs {
class JobList {
public:
    void Submit(JobList* apDependentList, bool abWait);
};
}

class BSTaskJobber {
public:
    class Task;

    uint8_t pad00[0x08];
    BSJobs::JobList* jobLists[2];
    uint8_t pad18[0x24];
    uint32_t activeListIndex;
    uint32_t listCounts[2];

private:
    bool AddTaskJob(Task* apTask);
    bool GetJobListAvailable();

    friend bool BSTaskJobber_lambda_224d95ed_operator_call(const struct TaskJobberLambda* self, Task* apTask);
};

struct TaskJobberLambda {
    BSTaskJobber* jobber;
};

// src: PC_PDB_2019 0x141b61340
bool BSTaskJobber_lambda_224d95ed_operator_call(const TaskJobberLambda* self, BSTaskJobber::Task* apTask) {
    bool added = self->jobber->AddTaskJob(apTask);
    if (!added) {
        BSTaskJobber* jobber = self->jobber;
        uint32_t idx = jobber->activeListIndex;
        if (jobber->listCounts[idx] != 0) {
            jobber->jobLists[idx]->Submit(0, false);
            jobber->activeListIndex ^= 1;
            jobber->listCounts[jobber->activeListIndex] = 0;
        }
        if (self->jobber->GetJobListAvailable()) {
            return self->jobber->AddTaskJob(apTask);
        }
    }
    return added;
}
}   // namespace ns_BSTaskJobber_lambda_224d95ed_operator_call

// @f4 0x141b613e0
namespace ns_BSTaskJobber_scalar_deleting_dtor {
struct BSTaskJobber;

struct BSTaskJobber
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTaskJobber_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

BSTaskJobber* BSTaskJobber_scalar_deleting_dtor(BSTaskJobber* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = BSTaskJobber_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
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
}   // namespace ns_BSTaskJobber_scalar_deleting_dtor

// @f4 0x141b61480
namespace ns_BSTaskJobber_Task_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVTask@BSTaskJobber@@)
class BSTaskJobber {
public:
    class Task {
    public:
        virtual ~Task() {}
    };
};

// src: RTTI (slot 0 of BSTaskJobber::Task's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTaskJobber::Task* object, unsigned int flags)
{
    object->BSTaskJobber::Task::~Task();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTaskJobber_Task_scalar_deleting_dtor

// @f4 0x141b614d0  bssystem/BSTaskJobber.cpp:178
#pragma push_macro("_VARIADIC_MAX")
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x141b614d0
//
// BSTaskJobber::AddTaskJob queues a task on the current job list and threads it into the
// shared add-list; once the list has reached its job limit the task joins the hash bucket
// chain of the shared list instead, and the jobber refuses the task when it does not share
// its slots.

namespace BSJobs
{
class JobList;
}

void BSJobs_JobList_AddJob(BSJobs::JobList* apList, void (*apCallback)(void*), void* apData, const char* apName);


class BSTaskJobber
{
public:
	class Task
	{
	public:
		virtual void Unk00();

		Task* pNext;          // 0x08
		BSTaskJobber* pOwner; // 0x10
	};

	virtual void Unk01();

private:
	BSJobs::JobList* pJobListA[2];       // 0x08
	Task** pJobListAddingHeads;          // 0x18
	Task*** ppJobListAddingTails;        // 0x20
	Task* pYieldingTaskHead;             // 0x28
	Task** ppYieldingTaskTail;           // 0x30
	unsigned int uiMaxJobs;              // 0x38
	unsigned int uiWhichJoblistAdding;   // 0x3c
	unsigned int uiAddedCount[2];        // 0x40
	BSNonReentrantSpinLock kListProtect; // 0x48
	BSNonReentrantSpinLock kAddProtect;  // 0x4c
	bool bSharedSlots;                   // 0x50

	static void JobFn(void* apData);

	bool AddTaskJob(Task* apTask);
};

bool BSTaskJobber::AddTaskJob(Task* apTask)
{
	unsigned int uiJobList = uiWhichJoblistAdding;
	unsigned int uiAdded = uiAddedCount[uiJobList];
	if (uiAdded < uiMaxJobs)
	{
		BSJobs_JobList_AddJob(pJobListA[uiJobList], JobFn, apTask, 0);
		uiAddedCount[uiWhichJoblistAdding] = uiAdded + 1;
		apTask->pOwner = this;
		apTask->pNext = 0;
		if (bSharedSlots)
		{
			pJobListAddingHeads[uiAdded] = apTask;
			ppJobListAddingTails[uiAdded] = &apTask->pNext;
		}
		return true;
	}

	if (bSharedSlots)
	{
		unsigned int uiBucket = (uiMaxJobs - 1) & uiAdded;
		Task** ppTail = ppJobListAddingTails[uiBucket];
		*ppTail = apTask;
		ppJobListAddingTails[uiBucket] = &apTask->pNext;
		uiAddedCount[uiWhichJoblistAdding] = uiAdded + 1;
		apTask->pNext = 0;
		apTask->pOwner = this;
		return true;
	}
	return false;
}
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x141b615c0  bssystem/BSTaskJobber.cpp:145
namespace ns_BSTaskJobber_GetJobListAvailable {
extern "C" bool BSJobs_JobList_IsSubmitted(void* ptr);
extern "C" bool BSJobs_JobList_TryWait(void* ptr);

struct BSTaskJobber {
    void* pad0;
    void* slots[2];
    uint8_t unk18[0x24];
    uint32_t uiWhichJoblistAdding;
    uint32_t unk40[2];
};

extern "C" bool BSTaskJobber_GetJobListAvailable(BSTaskJobber* self)
{
    uint32_t edi = self->uiWhichJoblistAdding;
    BSTaskJobber* rbx = self;
    void** rsi = &self->pad0 + edi;
    if (BSJobs_JobList_IsSubmitted(self->slots[edi])) {
        if (!BSJobs_JobList_TryWait(rsi[1])) {
            edi ^= 1;
            if (BSJobs_JobList_IsSubmitted(rbx->slots[edi])) {
                if (!BSJobs_JobList_TryWait(rbx->slots[edi])) {
                    return false;
                }
            }
            rbx->unk40[edi] = 0;
            rbx->uiWhichJoblistAdding = edi;
        }
    }
    return true;
}
}   // namespace ns_BSTaskJobber_GetJobListAvailable

// @f4 0x141b61690  bssystem/BSTaskJobber.cpp:164
uint64_t BSJobs_JobList_Submit(uint64_t, uint32_t, uint32_t);

void BSTaskJobber_SubmitCurrentJobListAndSwap(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x3c);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + (static_cast<uint64_t>(value1) * 4) + 0x40);
    if (value2 == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + (static_cast<uint64_t>(value1) * 8) + 0x8);
    BSJobs_JobList_Submit(value3, 0, 0);
    *reinterpret_cast<uint32_t*>(self + 0x3c) = (*reinterpret_cast<const uint32_t*>(self + 0x3c) ^ 1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(self + 0x3c);
    *reinterpret_cast<uint32_t*>(self + (static_cast<uint64_t>(value6) * 4) + 0x40) = 0;
    return;
}
