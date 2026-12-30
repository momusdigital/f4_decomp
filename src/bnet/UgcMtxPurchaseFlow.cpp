// Functions of bnet/UgcMtxPurchaseFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <xutility>

// @f4 0x142688dc0
// bnet_UgcMtxPurchaseFlow_dtor: destructor of bnet::UgcMtxPurchaseFlow.
// src: RTTI ??_R0?AVUgcMtxPurchaseFlow@bnet@@@8 0x1438bb588 (vtables bound in the symbol map)

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void* pObj);
void bnet_impl_FixedVector_ClearStaticBuffer_32_0(void* pObj);
void std_vector_clear_32_0(void* pObj);
void std_vector_Tidy_32_0(void* pObj);
void eh_vector_destructor_iterator(void* pArray, size_t uiSize, int iCount, void (*pDtor)(void*));
void bnet_ProducerConsumerQueue_QueueInternal_dtor(void* pItem);

struct RefCountedObject
{
    virtual void Unk0();
    virtual void DeleteThis();
    uint32_t uiUnk08;
    long lRefCount;

    long DecRefCount()
    {
        long lNew = _InterlockedDecrement(&lRefCount);
        if (lNew == 0)
            DeleteThis();
        return lNew;
    }
};

struct RefPtr
{
    RefCountedObject* p;
    ~RefPtr()
    {
        if (p)
            p->DecRefCount();
    }
};

struct CallbackSlot
{
    void* pArg;
    void (*pFunc)(void*);
    ~CallbackSlot()
    {
        if (pFunc)
            pFunc(pArg);
        pArg = 0;
    }
};

struct PtrVector
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    uint64_t uiUnk18;
    ~PtrVector()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        uiUnk18 = 0;
        if (pBegin) {
            bnet_impl_detail_ToValue_ctor_helper_address(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
};

struct SlotStorage
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    ~SlotStorage() { std_vector_Tidy_32_0(this); }
};

struct SlotVector : SlotStorage
{
    uint64_t uiCount;
    ~SlotVector()
    {
        if (pBegin == pEnd)
            bnet_impl_FixedVector_ClearStaticBuffer_32_0(this);
        else
            std_vector_clear_32_0(this);
        uiCount = 0;
    }
};

namespace bnet
{
    enum BNetError { BNetError_None };

    class Job
    {
    public:
        virtual void unk0();
        int64_t iUnk08;
        uint64_t uiUnk10;
    };

    struct IJobCollection { virtual void unk0(); };

    namespace _detail
    {
        struct Composite : Job, IJobCollection
        {
            virtual ~Composite();
            uint64_t uiUnk20;
            uint64_t uiUnk28;
            uint64_t uiUnk30;
            uint64_t uiUnk38;
            uint64_t uiUnk40;
            uint64_t uiUnk48;
            uint64_t uiUnk50;
            uint64_t uiUnk58;
            uint64_t uiUnk60;
            uint64_t uiUnk68;
            uint64_t uiUnk70;
            uint64_t uiUnk78;
            uint64_t uiUnk80;
            uint64_t uiUnk88;
            uint64_t uiUnk90;
            uint64_t uiUnk98;
            uint64_t uiUnkA0;
            uint64_t uiUnkA8;
            uint64_t uiUnkB0;
            uint64_t uiUnkB8;
            uint64_t uiUnkC0;
            uint64_t uiUnkC8;
            uint64_t uiUnkD0;
            uint64_t uiUnkD8;
        };
    }

    template <class T> class UniquePtr { };

    struct QueueSlots
    {
        uint64_t uiSlot00;
        uint64_t uiSlot08;
        uint64_t uiSlot10;
        uint64_t uiSlot18;
        uint64_t uiSlot20;
        uint64_t uiSlot28;
        ~QueueSlots() { eh_vector_destructor_iterator(this, 0x18, 2, bnet_ProducerConsumerQueue_QueueInternal_dtor); }
    };

    template <class T> struct IProducerConsumerQueue
    {
        virtual void unk0();
        uint64_t uiUnk08;
        ~IProducerConsumerQueue() {}
    };

    struct __declspec(novtable) JobQueue : IProducerConsumerQueue<UniquePtr<Job> >
    {
        QueueSlots m_slots;
    };

    struct __declspec(novtable) JobBase : _detail::Composite
    {
        JobQueue m_queue;
    };

    namespace _impl
    {
        class AsyncOperation
        {
        public:
            virtual ~AsyncOperation() {}
            uint64_t uiUnk08;
        };

        template <class T, class E> struct Observable : T
        {
            virtual ~Observable() { bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(this); }
            uint64_t uiUnk10;
            uint64_t uiUnk18;
        };
    }

    struct UgcMtxPurchaseFlow : JobBase, _impl::Observable<_impl::AsyncOperation, BNetError>
    {
        virtual ~UgcMtxPurchaseFlow();
        int64_t iSnapshot140;
        uint64_t uiUnk148;
        CallbackSlot m_callback;
        uint64_t uiUnk160;
        RefPtr m_ref;
        uint64_t uiUnk170;
        SlotVector m_slots;
        uint64_t uiUnk198;
        uint64_t uiUnk1A0;
        uint64_t uiUnk1A8;
        uint64_t uiUnk1B0;
        uint64_t uiUnk1B8;
        uint64_t uiUnk1C0;
        uint64_t uiUnk1C8;
        uint64_t uiUnk1D0;
        uint64_t uiUnk1D8;
        uint64_t uiUnk1E0;
        uint64_t uiUnk1E8;
        uint64_t uiUnk1F0;
        uint64_t uiUnk1F8;
        uint64_t uiUnk200;
        uint64_t uiUnk208;
        uint64_t uiUnk210;
        uint64_t uiUnk218;
        uint64_t uiUnk220;
        uint64_t uiUnk228;
        uint64_t uiUnk230;
        uint64_t uiUnk238;
        uint64_t uiUnk240;
        uint64_t uiUnk248;
        uint64_t uiUnk250;
        uint64_t uiUnk258;
        uint64_t uiUnk260;
        uint64_t uiUnk268;
        uint64_t uiUnk270;
        uint64_t uiUnk278;
        uint64_t uiUnk280;
        uint64_t uiUnk288;
        uint64_t uiUnk290;
        PtrVector m_vec;
    };

    UgcMtxPurchaseFlow::~UgcMtxPurchaseFlow()
    {
        iSnapshot140 = _InterlockedOr64(&iUnk08, 0);
        bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<_impl::Observable<_impl::AsyncOperation, BNetError>*>(this));
    }
}

// @f4 0x142689470
// src: REASONED sets the field to the observed constant.
void SetByteAt1B8To1(uint8_t* fields) {
    fields[440] = 0x1;
}

// @f4 0x1426896a0
struct Object {
    char pad00[0x2d8];
    bool loaded;  // 2D8
};
void bnet_Job_Abort(Object* object);
void bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(Object* object);

// Runs bnet_Job_Abort when loaded, then bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump.
void bnet_UgcMtxPurchaseFlow_DoPump(Object* object)
{
    if (object->loaded) {
        bnet_Job_Abort(object);
    }
    bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(object);
}

// @f4 0x1426896d0
extern float real_3f800000;
class Base {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsFull();  // slot 5
};

// 1 when the owning object (0x120 before this part) reports full (slot 5), else the value at +0x1bc.
float bnet_UgcMtxPurchaseFlow_GetProgress(char* part)
{
    Base* owner = reinterpret_cast<Base*>(part - 0x120);
    if (owner->IsFull()) {
        return real_3f800000;
    }
    return *reinterpret_cast<float*>(part + 0x1bc);
}

// @f4 0x142689850
namespace ns_bnet_UgcMtxPurchaseFlow_OnCompletion {
struct VObj {
    virtual void v0();
    virtual void v1();
};

struct CG {
    VObj* pObj;
    void (*pFn)(VObj*);
    ~CG()
    {
        if (pFn != 0)
            pFn(pObj);
    }
};

struct Owner {
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3(CG* arg);
};

extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void* bnet_Logger_s_logFct;

void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int32_t level, const char* text);
CG bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_PurchaseResult(void* extra);

// The callback goes to the owner, or is told off directly when there is none.
static __forceinline void Dispatch(__int64 a0, const CG& cb)
{
    Owner* owner = *(Owner**)(a0 + 0x148);
    if (owner != 0) {
        owner->o3(const_cast<CG*>(&cb));
    } else {
        cb.pObj->v1();
    }
}

void bnet_UgcMtxPurchaseFlow_OnCompletion(__int64 a0)
{
    void* cbptr = *(void**)(a0 + 0x150);
    if (cbptr == 0) {
        if (bnet_Logger_s_logFct != cbptr && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkNetworkLogT_char((int)((uintptr_t)cbptr + 5),
                "Call to OnCompletion with m_callback null, likely caused by concurrent callback from multiple threads\n");
        }
        return;
    }
    if (*(uint8_t*)(a0 + 0x2d8) != 0) {
        *(uint64_t*)((uint8_t*)cbptr + 0x28) = 0x3000000000008ULL;
    }
    Dispatch(a0, bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_PurchaseResult((void*)(a0 + 0x150)));
}
}   // namespace ns_bnet_UgcMtxPurchaseFlow_OnCompletion

// @f4 0x142689b80
struct FixedStr {
    void* vt; unsigned __int64 length; char buf[0x200];
    void bnet_impl_detail_FixedString_Append_char_512_0_uint64(const char* s, unsigned __int64 n);
    void Assign(const FixedStr& o) { length = 0; buf[0] = 0; bnet_impl_detail_FixedString_Append_char_512_0_uint64(o.buf, o.length); }
};
struct Params { unsigned int a, b; FixedStr name; FixedStr path; };
struct State { char pad[0x28]; void* user; unsigned int a, b; FixedStr name; FixedStr path; };
struct Loader {
    char pad[0x150]; State* state;
    void bnet_UgcMtxPurchaseFlow_OnCompletion();
    void bnet_UgcMtxPurchaseFlow_OnUgcRefreshCompleted(void* x, void* y, void* user, const Params& p);
};
void Loader::bnet_UgcMtxPurchaseFlow_OnUgcRefreshCompleted(void* x, void* y, void* user, const Params& p) {
    state->user = user;
    State* s = state;
    s->a = p.a;
    s->b = p.b;
    s->name.Assign(p.name);
    s->path.Assign(p.path);
    bnet_UgcMtxPurchaseFlow_OnCompletion();
}
