// Functions of bnet/AuthenticationFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <vector>
#include <stdint.h>
#include <new>
#include "shared/QueueEntry.h"

// @f4 0x1426befa0
namespace ns_bnet_AuthenticationFlow_dtor {
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_ProducerConsumerQueue_QueueInternal_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08,field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; };
struct JobBase_bnet_detail_Composite_dtor : JobStorage, JobCollectionStorage { virtual ~JobBase_bnet_detail_Composite_dtor(); };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){eh_vector_destructor_iterator(entries,sizeof(QueueEntry),2,bnet_ProducerConsumerQueue_QueueInternal_dtor);} };
// Never final classes, so they have no tables of their own.
struct __declspec(novtable) FlowStorage : JobBase_bnet_detail_Composite_dtor { virtual ~FlowStorage() {} };
struct __declspec(novtable) ImplStorage : FlowStorage { Queue queue; virtual ~ImplStorage() {} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(this); }
};
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class bnet_AuthenticationFlow_dtor : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~bnet_AuthenticationFlow_dtor(); };
// src: RTTI AuthenticationFlow destructor and its Job, IJobCollection and operation vtables, 0x1426befa0
bnet_AuthenticationFlow_dtor::~bnet_AuthenticationFlow_dtor(){bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace ns_bnet_AuthenticationFlow_dtor

// @f4 0x1426bf970
namespace ns_bnet_AuthenticationFlow_AssignSystem {
extern "C" void bnet_impl_detail_FixedString_Append_char_256(void* self, void* src);

struct Cls {
    uint8_t unk00[8];
    void* field08;
    uint8_t unk10[4];
    uint32_t field14;
    uint8_t unk18[0x18];
    uint8_t field30[0x108];
    uint8_t field138[0x28];
};

extern "C" void bnet_AuthenticationFlow_AssignSystem(Cls* self, void* a2, uint8_t* a3)
{
    self->field08 = a2;
    self->field14 = *reinterpret_cast<uint32_t*>(a3 + 4);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = *reinterpret_cast<uint32_t*>(a3);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x18;
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    p[0x20] = 0;
    *reinterpret_cast<uint64_t*>(p + 8) = *reinterpret_cast<uint64_t*>(p);
    bnet_impl_detail_FixedString_Append_char_256(p, a3 + 0x18);
    uint8_t* q = reinterpret_cast<uint8_t*>(self) + 0x138;
    *reinterpret_cast<uint64_t*>(q + 0x18) = 0;
    q[0x20] = 0;
    *reinterpret_cast<uint64_t*>(q + 8) = *reinterpret_cast<uint64_t*>(q);
    bnet_impl_detail_FixedString_Append_char_256(q, a3 + 0x228);
}
}   // namespace ns_bnet_AuthenticationFlow_AssignSystem

// @f4 0x1426bfa00
namespace ns_bnet_AuthenticationFlow_AssignSystem_Status {
struct Object {
    uint32_t id;
};
void bnet_AuthenticationFlow_AssignSystem(Object* object, void* a, void* b);

// Builds the object through bnet_AuthenticationFlow_AssignSystem and stores the id.
void bnet_AuthenticationFlow_AssignSystem_Status(Object* object, uint32_t id, void* a, void* b)
{
    bnet_AuthenticationFlow_AssignSystem(object, a, b);
    object->id = id;
}
}   // namespace ns_bnet_AuthenticationFlow_AssignSystem_Status

// @f4 0x1426bfc90
// Stand-in for the object whose byte at +0x50 is set.
struct FlagTarget {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    uint8_t flag50; // +0x50
};

void bnet_AuthenticationFlow_Cancel(FlagTarget* self)
{
    self->flag50 = 1;
}

// @f4 0x1426bfe20
// src: reasoned 0x1426bfe20, bnet::AccountQuickCreateFlow tick (virtual function slot 2)
struct ChildObj
{
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual void UnknownVirtual18();
	virtual void UnknownVirtual20();
	virtual long long GetValue();
};

struct SubObject
{
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual ChildObj* GetResult();
	uint64_t uiUnknown08;
	uint64_t uiUnknown10;
	uint64_t uiUnknown18;
	uint64_t uiUnknown20;
	uint64_t uiFlags;
};

struct ResultInner
{
	virtual void UnknownVirtual00();
	virtual void Finish();
};

struct Handler;

// Holds a result object and its release function; built by bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountResult_AccountAuthenticationStatus.
struct PendingCall
{
	~PendingCall() { if (pFunc) pFunc(pInner); }
	ResultInner* pInner;
	void (*pFunc)(void*);
	void Dispatch(Handler* apHandler);   // name is a guess
};

struct Handler
{
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual void Handle(PendingCall* apResult);
};

class Task
{
public:
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual void UnknownVirtual18();
	virtual void UnknownVirtual20();
	virtual void UnknownVirtual28();
	virtual void UnknownVirtual30();
	virtual ChildObj* GetChild();
	uint64_t uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
	long long iOffset;
	uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
	uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
	uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8;
	uint64_t uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138;
	ChildObj* pResult;
	SubObject* pSub;
	uint64_t uiUnknown150, uiUnknown158;
	Handler* pHandler;
	uint64_t uiUnknown168;
	uint8_t bFlag;
};

inline void PendingCall::Dispatch(Handler* apHandler)
{
	if (apHandler)
		apHandler->Handle(this);
	else
		pInner->Finish();
}

void bnet_Job_Abort(Task* apTask);
void bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(Task* apTask);
PendingCall bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountResult_AccountAuthenticationStatus(SubObject** appSub);

void bnet_AuthenticationFlow_DoPump(Task* apTask)
{
	if (apTask->bFlag)
		bnet_Job_Abort(apTask);
	bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(apTask);
	ChildObj* pChild = apTask->GetChild();
	long long iOffset = apTask->iOffset;
	if (pChild->GetValue() + iOffset == 0) {
		if (apTask->bFlag)
			apTask->pSub->uiFlags = 0x3000000000008;
		apTask->pResult = apTask->pSub->GetResult();
		bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountResult_AccountAuthenticationStatus(&apTask->pSub).Dispatch(apTask->pHandler);
	}
}

// @f4 0x1426bfef0
namespace ns_bnet_AuthenticationFlow_DoSetError {
namespace bnet
{
// Shared state the flow reports its result into.
struct FlowState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* result;
};

class AuthenticationFlow {
public:
    void bnet_Job_DoSetError(void* result);
    void DoSetError(void* result);

    // Atomic read of the completion value (an interlocked OR with zero).
    int64_t GetCompletion() { return _InterlockedOr64(&completion, 0); }

    FlowState* GetState() { return *reinterpret_cast<FlowState**>(reinterpret_cast<uint8_t*>(this) + 0x148); }

    const void* const* vtable;
    int64_t completion;
};
}

// Completes the flow with the given result unless it has already completed.
void bnet::AuthenticationFlow::DoSetError(void* result)
{
    if (!GetCompletion()) {
        GetState()->result = result;
        bnet_Job_DoSetError(result);
    }
}
}   // namespace ns_bnet_AuthenticationFlow_DoSetError

// @f4 0x1426c0000
extern float real_3f800000;
extern float real_3f7d70a4;
class Base {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsFull();  // slot 5
};

// 1 when the owning object (0x120 before this part) reports full (slot 5), else the value at +0x54 capped at the limit at 0x142c5bf74.
float bnet_AuthenticationFlow_GetProgress(char* part)
{
    Base* owner = reinterpret_cast<Base*>(part - 0x120);
    if (owner->IsFull()) {
        return real_3f800000;
    }
    float value = *reinterpret_cast<float*>(part + 0x54);
    if (value > real_3f7d70a4) {
        value = real_3f7d70a4;
    }
    return value;
}

// @f4 0x1426c13b0
namespace ns_bnet_AuthenticationFlow_OnSessionLegalListed {
extern "C" void bnet_AuthenticationFlow_AssignSystem(void* p, void* arg, void* stackArg);

// src: reasoned from the byte pattern; mgr->m_node is an intrusive list head.
struct ListNode {
    void* m_prev;
    void* m_next;
};

struct OtherNode {
    char pad[0x10];
    void* m_a;
    void* m_b;
};

struct Mgr {
    char pad0[0x18];
    OtherNode* m_node;
    char pad1[8];
    void* m_flags;
    char pad2[0x288 - 0x30];
    int m_state;
};

struct Self {
    char pad0[0x148];
    Mgr* m_mgr;
    char pad1[0x174 - 0x150];
    float m_f174;
    float m_f178;
};

__forceinline void swapPtr(void** a, void** b) { void* t = *a; *a = *b; *b = t; }

// src: unknown symbol, bnet_AuthenticationFlow_OnSessionLegalListed (flagged Q9)
void bnet_AuthenticationFlow_OnSessionLegalListed(Self* self, void*, ListNode* list, void* arg, void* stackArg) {
    Mgr* mgr = self->m_mgr;
    int* state = &mgr->m_state;
    if (!arg) {
        self->m_mgr->m_flags = (void*)0x4000000000001ULL;
        OtherNode* node = self->m_mgr->m_node;
        void** pa = &node->m_b;
        void** pb = &list->m_next;
        void** pc = &node->m_a;
        void** pd = &list->m_prev;
        void* tmp = *pa;
        *pa = *pb;
        void* t3 = *pd;
        *pb = tmp;
        void* t4 = *pc;
        *pc = t3;
        void* t5 = *pb;
        *pd = t4;
        if (t5) ((void (*)())t5)();
        list->m_prev = 0;
    } else {
        bnet_AuthenticationFlow_AssignSystem(state, arg, stackArg);
        *state = 1;
        self->m_mgr->m_flags = arg;
    }
    self->m_f174 = self->m_f178 + self->m_f174;
}
}   // namespace ns_bnet_AuthenticationFlow_OnSessionLegalListed

// @f4 0x1426c1480
// bnet_AuthenticationFlow_OnSessionResumeToken: 151 bytes.
// Read it with `python3 f4check.py --disasm 0x1426c1480` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

class DynFixedString;
void bnet_impl_detail_FixedString_Append_40_uint64(DynFixedString* apThis, const char* apText, size_t auiLength);   // Append

// src: reasoned name, after its Append (bnet_impl_detail_FixedString_Append_40_uint64): text kept in a 40-byte buffer that moves to a heap vector
// once it outgrows it
class DynFixedString
{
public:
    DynFixedString& operator=(const DynFixedString& arRhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        size_t uiRhsLength = arRhs.uiLength;
        bnet_impl_detail_FixedString_Append_40_uint64(this, arRhs.GetString(), uiRhsLength);
        return *this;
    }

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00
    size_t uiLength;          // +18
    char cBuffer[40];         // +20
};

// Reasoned names: the result record a bnet request fills in, held through a unique pointer.
struct RequestResult
{
    char cHeader[0x15e0];
    DynFixedString kBody;   // +15E0
};

struct ResultHolder
{
    RequestResult* pResult;
};

class RequestState
{
public:
    virtual ~RequestState();
    virtual void Unk01();
    virtual void Unk02();
    virtual void* GetError();         // slot 3

    char cUnk08[0x18 - 0x08];
    ResultHolder** ppHolder; // +18
    char cUnk20[0x28 - 0x20];
    void* pError;                      // +28
};

class RequestTask
{
public:
    // reasoned name: stores the response body, or the error if none is recorded yet, then advances the timer
    void bnet_AuthenticationFlow_OnSessionResumeToken(void* apUnused, const DynFixedString& arBody, void* apError);

    char cUnk000[0x148];
    RequestState* pState;   // +148
    char cUnk150[0x174 - 0x150];
    float fElapsed;                   // +174
    float fStep;                      // +178
};

// reasoned purpose: response handler of a bnet request task
void RequestTask::bnet_AuthenticationFlow_OnSessionResumeToken(void* apUnused, const DynFixedString& arBody, void* apError)
{
    if (!apError)
    {
        (*pState->ppHolder)->pResult->kBody = arBody;
    }
    else if (!pState->GetError())
    {
        pState->pError = apError;
    }
    fElapsed += fStep;
}
