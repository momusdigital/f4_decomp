// Functions of bnet/RetrieveExternalAccountJob in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include <atomic>
#include <new>

// @f4 0x142661e30
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_BaseCallbackJob_dtor(void*);
struct RootStorage {  unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; ~RootStorage(){bnet_BaseCallbackJob_dtor(this);} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(this); }
};
class bnet_RetrieveExternalAccountJob_dtor:public RootStorage { public: ObservableStorage operation; ~bnet_RetrieveExternalAccountJob_dtor(); };
// src: RTTI Observable<AsyncOperation,BNetError> base cleanup at +0x198, 0x142661e30
bnet_RetrieveExternalAccountJob_dtor::~bnet_RetrieveExternalAccountJob_dtor(){}

// @f4 0x1426621e0
// The record that holds this part at 0x198 (virtual 0x20).
class bnet_RetrieveExternalAccountJob_Cancel_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct bnet_RetrieveExternalAccountJob_Cancel_Inner
{
    void bnet_RetrieveExternalAccountJob_Cancel();
};

// Sends message 0x3000000000008 to the record.
void bnet_RetrieveExternalAccountJob_Cancel_Inner::bnet_RetrieveExternalAccountJob_Cancel()
{
    reinterpret_cast<bnet_RetrieveExternalAccountJob_Cancel_Outer*>(reinterpret_cast<char*>(this) - 0x198)->Send(0x3000000000008ull);
}

// @f4 0x142662470
extern "C" float real_3f800000;

struct VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool (*func28)(void*);
};

extern "C" float bnet_RetrieveExternalAccountJob_GetProgress(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self) - 0x198;
    VTable* vtbl = *reinterpret_cast<VTable**>(base);
    if (vtbl->func28(base)) {
        return real_3f800000;
    }
    return 0.0f;
}

// @f4 0x142662620
namespace ns_bnet_RetrieveExternalAccountJob_OnError {
extern "C" bool bnet_Job_SetIfNoError(void* self);
extern "C" void bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x188];
    void* unk188;
};

extern "C" void bnet_RetrieveExternalAccountJob_OnError(Cls* self, void* arg, void* arg3)
{
    if (bnet_Job_SetIfNoError(self)) {
        void* p = self->unk188;
        if (p != nullptr) {
            bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo(p, arg3);
        }
    }
}
}   // namespace ns_bnet_RetrieveExternalAccountJob_OnError

// @f4 0x142662660
namespace ns_bnet_RetrieveExternalAccountJob_OnExternalAccountRetrieved {
struct Task;
struct TaskKey;
struct TaskOptions;
struct TaskResult;

struct TaskCallback
{
    Task* task;
    void (*release)(Task* task);
};

struct TaskState
{
    void* dispatch;
    TaskResult* result;
    bool hasCallback;
    TaskCallback callback;
};

struct TaskOwner
{
    long& Pending()
    {
        return *reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x17c);
    }

    TaskState* State()
    {
        return *reinterpret_cast<TaskState**>(reinterpret_cast<uint8_t*>(this) + 0x188);
    }
};

bool bnet_Job_SetIfNoError(TaskOwner* owner, const TaskKey* key);
void bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo(TaskState* state, const TaskOptions* options);

void bnet_RetrieveExternalAccountJob_OnExternalAccountRetrieved(TaskOwner* owner, const void* reserved, TaskCallback* callback,
                   const TaskKey* key, const TaskOptions* options)
{
    TaskState* preparedState = 0;
    if (key)
    {
        if (bnet_Job_SetIfNoError(owner, key))
            preparedState = owner->State();
    }
    else
    {
        preparedState = owner->State();
    }
    if (preparedState)
        bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo(preparedState, options);
    TaskState* state = owner->State();
    if (state)
    {
        bool& hasCallback = state->hasCallback;
        hasCallback = true;
        const auto incomingRelease = callback->release;
        const auto previousRelease = state->callback.release;
        state->callback.release = incomingRelease;
        callback->release = previousRelease;

        Task* incomingTask = callback->task;
        Task* previousTask = state->callback.task;
        state->callback.task = incomingTask;
        callback->task = previousTask;

        if (callback->release)
            callback->release(previousTask);
        callback->task = 0;
    }
    _InterlockedExchange(&owner->Pending(), 1);
}
}   // namespace ns_bnet_RetrieveExternalAccountJob_OnExternalAccountRetrieved
