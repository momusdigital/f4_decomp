// Functions of bnet/SuspendFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>
#include <intrin.h>
#include <algorithm>
#include "BSSpinLock.h"

// @f4 0x1425fbde0
namespace ns_bnet_SuspendFlow_ctor {
// src: RTTI — bnet::SuspendFlow constructor (vtable symbols in binary).
extern "C" void bnet_SuspendFlow_PushSuspendSteps(void* self, void* arg1) throw(...);
extern "C" long _InterlockedExchange(volatile long* target, long value);

struct ResultSlot {
    void* pad00;
    void* field_08;
};

struct Result148 {
    ResultSlot* ptr;
    void (*del)(void*);
    ~Result148() throw(...);
};

struct Arg3 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual Result148 f4();
};

namespace bnet {
namespace ta {
    struct NonThreadSafe {};
    struct ErrorPropagation {};
}
struct Job {
    char pad08[0x10];
    virtual void j0() = 0;
};
struct IJobCollection {
    virtual void c0() = 0;
};
namespace _impl {
    class AsyncOperation {
        virtual ~AsyncOperation() throw(...) {}
    };
    template<class T, class E>
    struct Observable {
        Observable() throw(...);
        virtual ~Observable() throw(...);
        void* field_08;
        char pad10[0x18];
    };
}
enum BNetError {};
}

namespace bnet_Composite_bnet_ta_NonThreadSafe_ctor {
struct Composite : bnet::Job, bnet::IJobCollection {
    char pad_rest[0x100];
    Composite();
    virtual ~Composite() throw(...);
};
}

namespace bnet {
template<class T, class E>
struct Sequence : bnet_Composite_bnet_ta_NonThreadSafe_ctor::Composite {
    virtual ~Sequence() throw(...);
};

struct SuspendFlow
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>
    , _impl::Observable<_impl::AsyncOperation, BNetError>
{
    Result148 result_148;
    void* src_158;
    unsigned long long scale_160;
    long flags_168;
    SuspendFlow(void* arg1, void** arg2, Arg3* arg3);
};

SuspendFlow::SuspendFlow(void* arg1, void** arg2, Arg3* arg3)
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>()
    , _impl::Observable<_impl::AsyncOperation, BNetError>()
    , result_148(arg3->f4())
{
    src_158 = *arg2;
    scale_160 = 0;
    _InterlockedExchange(&flags_168, 0);
    void* srcField = field_08;
    ResultSlot* dst = result_148.ptr;
    dst->field_08 = srcField;
    bnet_SuspendFlow_PushSuspendSteps(this, arg1);
}
}
}   // namespace ns_bnet_SuspendFlow_ctor

// @f4 0x1425fc610
// A polymorphic object whose fifth virtual function takes one 64-bit argument.
struct VirtualTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint64_t arg);
};

// bnet_SuspendFlow_Cancel: forwards to the object that contains this sub-object, 0x120 bytes before it.  src: reasoned name (placeholder kept)
void bnet_SuspendFlow_Cancel(char* self)
{
    VirtualTarget* owner = (VirtualTarget*)(self - 0x120);
    owner->unk20(0x3000000000008ULL);
}

// @f4 0x1425fc6f0
extern "C" {
    bool bnet_detail_Composite_DoIsCompleted(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_148;
};

bool bnet_SuspendFlow_DoIsCompleted(TargetObject* self) {
    if (bnet_detail_Composite_DoIsCompleted(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}

// @f4 0x1425fc7e0
namespace ns_bnet_SuspendFlow_DoPump {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet {

struct LogoutResult {
    virtual void VFunc0();
    virtual void Release();
    virtual void VFunc2();
    virtual uint64_t GetResult();

    uint64_t pad08;
    uint64_t pad10;
    uint64_t m_status;
};

struct LogoutGuard {
    LogoutResult* m_ptr;
    void (*m_dtor)(LogoutResult*);

    ~LogoutGuard() {
        if (m_dtor) {
            m_dtor(m_ptr);
        }
    }
};

struct LogoutHandler {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void OnComplete(const LogoutGuard& guard);
};

extern "C" void bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(void* self);
LogoutGuard bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(LogoutResult** ppResult);

class LogoutFlow {
public:
    virtual ~LogoutFlow();
    virtual void VFunc1();
    virtual void Update();

    __forceinline void Dispatch(const LogoutGuard& guard) {
        if (m_handler != nullptr) {
            m_handler->OnComplete(guard);
        } else {
            guard.m_ptr->Release();
        }
    }

    std::atomic<uint64_t> m_state;
    uint8_t pad10[0x130];
    uint64_t m_result;
    LogoutResult* m_logoutResult;
    uint64_t pad150;
    LogoutHandler* m_handler;
    uint64_t pad160;
    std::atomic<uint32_t> m_completed;
};

// src: reasoned name 0x142614f10
void LogoutFlow::Update() {
    bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(this);
    if (m_completed.load() == 0 && m_logoutResult != nullptr) {
        if (m_state.load() == 0x3000000000008ULL) {
            m_logoutResult->m_status = 0x3000000000008ULL;
        }
        m_result = m_logoutResult->GetResult();
        Dispatch(bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(&m_logoutResult));
    }
}

} // namespace bnet
}   // namespace ns_bnet_SuspendFlow_DoPump

// @f4 0x1425fcaa0
extern "C" float real_3f7d70a4;
extern "C" float real_3f800000;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" float bnet_SuspendFlow_GetProgress(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = real_3f7d70a4;

    if (val > threshold)
    {
        return real_3f800000;
    }

    return val;
}
