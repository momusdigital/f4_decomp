// Functions of bnet/Job in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"
#include <stdio.h>
#include <stdarg.h>
#include <cassert>

// @f4 0x1425ecce0
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void bnet_Job_IsCompleted(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}

// @f4 0x1425eccf0
namespace ns_bnet_Job_IsLaunched {
struct Object {
    uint8_t pad0[0x10];
    long value;
};

bool bnet_Job_IsLaunched(Object* obj)
{
    return _InterlockedOr(&obj->value, 0) != 0;
}
}   // namespace ns_bnet_Job_IsLaunched

// @f4 0x1425fca60
namespace ns_bnet_Job_GetErrorCode {
struct Object {
    uint8_t pad0[0x8];
    int64_t value;
};

int64_t bnet_Job_GetErrorCode(Object* obj)
{
    return _InterlockedOr64(&obj->value, 0);
}
}   // namespace ns_bnet_Job_GetErrorCode

// @f4 0x142642770
namespace ns_bnet_Job_ctor {
extern const void* bnet_Job_vftable[];

namespace bnet
{
    // src: RTTI (the vtable stored is bnet::Job's)
    class Job
    {
    public:
        const void* const* vtable;
        long long next;
        long state;
        long result;

        Job* bnet_Job_ctor();
    };

    // Sets the vtable and clears the shared fields with atomic stores.
    Job* Job::bnet_Job_ctor()
    {
        vtable = bnet_Job_vftable;
        _InterlockedExchange64(&next, 0);
        _InterlockedExchange(&state, 0);
        _InterlockedExchange(&result, 0);
        return this;
    }
}
}   // namespace ns_bnet_Job_ctor

// @f4 0x142642790
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_Job_vftable[];
}

void bnet_Job_dtor(void* self)
{
    *(void**)self = bnet_Job_vftable;
}

// @f4 0x1426427e0
// Reasoned: runs the start (virtual 0x18) only the first time.
class bnet_Job_Abort_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Start(); // 0x18

    void bnet_Job_Abort();

    uint32_t      unk08;
    uint32_t      unk0C;
    uint32_t      unk10;
    volatile long started; // 0x14
};

void bnet_Job_Abort_Object::bnet_Job_Abort()
{
    if (_InterlockedExchange(&started, 1) == 0)
        Start();
}

// @f4 0x142642800
// Does nothing (an empty override or callback).
void bnet_Job_DoAbort()
{
}

// @f4 0x142642810
namespace ns_bnet_Job_DoIsCompleted {
struct Tag {};

struct Object {
    uint8_t pad0[0x10];
    volatile long value1;
    volatile long value2;
};

bool bnet_Job_DoIsCompleted(Object* obj, Tag)
{
    if (_InterlockedOr(&obj->value1, 0) == 0 && _InterlockedOr(&obj->value2, 0) == 0) {
        return false;
    }
    return true;
}
}   // namespace ns_bnet_Job_DoIsCompleted

// @f4 0x142642850
// Does nothing (an empty override or callback).
void bnet_Job_DoPump()
{
}

// @f4 0x142642860
// Reasoned: claims the slot (0x08) for the owner once and starts (virtual at 0x18) if not already started (0x14).
class bnet_Job_DoSetError_Task
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Start(); // 0x18

    void bnet_Job_DoSetError(void* owner);

    void* volatile owner;   // 0x08
    uint32_t       unk10;
    volatile long  started; // 0x14
};

void bnet_Job_DoSetError_Task::bnet_Job_DoSetError(void* newOwner)
{
    if (_InterlockedCompareExchangePointer(&owner, newOwner, NULL) == NULL && _InterlockedExchange(&started, 1) == 0)
        Start();
}

// @f4 0x142642880
// Does nothing (an empty override or callback).
void bnet_Job_DoStart()
{
}

// @f4 0x142642890
namespace ns_bnet_Job_Pump {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4x();
    virtual unsigned char vf5();
    uint8_t pad8[0x8];
    long m10;
};

void bnet_Job_Pump(Object* apArg1)
{
    if (apArg1->vf5() == 0)
    {
        long oldVal = _InterlockedOr(&apArg1->m10, 0);
        if (oldVal == 0)
        {
            apArg1->vf1();
            _InterlockedExchange(&apArg1->m10, 1);
        }
        apArg1->vf2();
    }
    apArg1->vf5();
}
}   // namespace ns_bnet_Job_Pump

// @f4 0x1426428f0
class DispatchInterface_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t bnet_Job_SetIfNoError(uint64_t arg1, uint64_t arg2)
{
    uint64_t atomicValue1 = static_cast<uint64_t>(0);
    const bool atomicSuccess2 = reinterpret_cast<std::atomic<uint64_t>*>(arg1 + 0x8)->compare_exchange_strong(atomicValue1, arg2);
    if (!(!atomicSuccess2)) {
        const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1 + 0x14)->exchange(1));
        if (!(atomicValue3 != 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface_1d*>(arg1)->Invoke();
            return 1;
        }
        return 1;
    }
    return 0;
}
