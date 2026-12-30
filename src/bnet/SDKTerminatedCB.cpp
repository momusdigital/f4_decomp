// Functions of bnet/SDKTerminatedCB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include "shared/CallbackSlot.h"

// @f4 0x1425afc50
void bnet_SDKTerminatedCB_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425aff40
uint64_t bnet_InternalBNet_ShutdownQueueThreads(uint64_t);
uint64_t CryptLibrary_CryptLibrary_Shutdown();
uint64_t bnet_TomCryptLibrary_Terminate();
uint64_t bnet_Configuration_Terminate();
uint64_t bnet_Allocator_Reset(uint64_t);
uint64_t bnet_InternalBNet_dtor(uint64_t);
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);
class DispatchInterface_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
typedef uint64_t (*HelperCallback_3d)(uint64_t);

extern uint64_t bnet_g_bnet;
extern unsigned char bnet_impl_Memory_s_allocator[];
extern uint8_t bnet_impl_Memory_s_initialized;
extern uint8_t bnet_BNet_s_initialized;

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
};

uint64_t bnet_SDKTerminatedCB_Call(ObservedLayout1* typed1)
{
    const uint64_t value61 = typed1->field0;
    if (!(value61 == 0)) {
        *reinterpret_cast<uint64_t*>(value61 + 0x8) = 0xfffffffffffffffeULL;
        const uint64_t value251 = typed1->field0;
        *reinterpret_cast<uint8_t*>(value251 + 0x10) = 1;
        *reinterpret_cast<uint64_t*>(value251 + 0x18) = 0;
        const uint64_t value401 = typed1->field0;
        const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value401);
        reinterpret_cast<DispatchInterface_2e*>(value401)->Invoke();
        const uint64_t value491 = typed1->field8;
        if (!(value491 == 0)) {
            const uint64_t value581 = typed1->field0;
            reinterpret_cast<HelperCallback_3d>(value491)(value581);
        }
        typed1->field0 = 0;
    }
    const uint64_t value701 = bnet_g_bnet;
    bnet_InternalBNet_ShutdownQueueThreads(value701);
    const uint64_t value821 = bnet_g_bnet;
    if (!(value821 == 0)) {
        bnet_InternalBNet_dtor(value821);
        bnet_impl_detail_ToValue_ctor_helper_address(value821);
    }
    bnet_g_bnet = 0;
    CryptLibrary_CryptLibrary_Shutdown();
    bnet_TomCryptLibrary_Terminate();
    bnet_Configuration_Terminate();
    const uint64_t callResult1441 = bnet_Allocator_Reset(reinterpret_cast<uintptr_t>(bnet_impl_Memory_s_allocator));
    bnet_impl_Memory_s_initialized = 0;
    bnet_BNet_s_initialized = 0;
    return callResult1441;
}

// @f4 0x1425b0910
// bnet_SDKTerminatedCB_Set: takes the value the source object returns, swaps it into
// the holder, then releases the holder's previous value.
// Names are guesses; only the layout and vtable slot 4 are known.
struct Releaser {
    void* pData;
    void (*pfnRelease)(void*);

    ~Releaser() { if (pfnRelease) pfnRelease(pData); }
    void Take(Releaser&& akOther)
    {
        Swap(akOther);
        akOther.Reset();
    }
    void Swap(Releaser& akOther)
    {
        void (*pfnTemp)(void*) = pfnRelease;
        pfnRelease = akOther.pfnRelease;
        akOther.pfnRelease = pfnTemp;
        void* pTemp = pData;
        pData = akOther.pData;
        akOther.pData = pTemp;
    }
    void Reset()
    {
        if (pfnRelease)
            pfnRelease(pData);
        pData = 0;
    }
};

struct ReleaserSource {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Releaser Get();
};

void bnet_SDKTerminatedCB_Set(Releaser* apThis, ReleaserSource* apSource)
{
    apThis->Take(apSource->Get());
}
