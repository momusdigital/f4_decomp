// Functions of bnet/Memory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <algorithm>
#include <utility>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <bitset>
#include <memory>
#include <assert.h>
#include <type_traits>
#include <atomic>
#include <chrono>
#include <vector>
#include <string.h>
#include <xutility>
#include <stdarg.h>
#include <cstdint>
#include <cstdarg>
#include <xmmintrin.h>
#include <cstring>
#include <winhttp.h>
#include <stdexcept>
#include <Windows.h>
#include "shared/MovePair.h"
#include "shared/Tail.h"

// @f4 0x1425a80c0
namespace ns_bnet_impl_Memory_PlacementNew_StringCountryPair {
// A two-word value.
struct WordPair
{
    uint64_t first;
    uint64_t second;  // 0x08

    WordPair(const WordPair& other) : first(other.first), second(other.second) {}
};

// Copy-constructs a pair in place (null storage yields null).
WordPair* bnet_impl_Memory_PlacementNew_StringCountryPair(void* storage, const WordPair& value)
{
    return new (storage) WordPair(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_StringCountryPair

// @f4 0x1425ad2b0
namespace ns_bnet_impl_Memory_PlacementNew_ServerInfo_Protocol {
// A 32-bit value.
struct Value
{
	unsigned int m_value;  // 00

	Value(const Value& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value* bnet_impl_Memory_PlacementNew_ServerInfo_Protocol(void* a_where, const Value& a_value)
{
	return new (a_where) Value(a_value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_ServerInfo_Protocol

// @f4 0x1425ad2c0
namespace ns_bnet_impl_Memory_PlacementNew_ServerInfo_Protocol_2 {
// A 32-bit value.
struct Value
{
	unsigned int m_value;  // 00

	Value(const Value& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value* bnet_impl_Memory_PlacementNew_ServerInfo_Protocol_2(void* a_where, const Value& a_value)
{
	return new (a_where) Value(a_value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_ServerInfo_Protocol_2

// @f4 0x1425aed90
namespace ns_bnet_impl_Memory_Delete_BNetError_HttpResponseInfo {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_BNetError_HttpResponseInfo(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_BNetError_HttpResponseInfo

// @f4 0x1425aedc0
namespace ns_bnet_impl_Memory_Delete_bnet_EmptyTerminationCB {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_EmptyTerminationCB(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_EmptyTerminationCB

// @f4 0x1425aedf0
namespace ns_bnet_impl_Memory_Delete_bnet_InternalBNet {
void bnet_InternalBNet_dtor(void* object);

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_Memory_Delete_bnet_InternalBNet(void* object)
{
    if (object == NULL)
        return;
    bnet_InternalBNet_dtor(object);
    bnet_impl_detail_ToValue_ctor_helper(object);
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_InternalBNet

// @f4 0x1425aee20
namespace ns_bnet_impl_Memory_Delete_bnet_Job {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_Job(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_Job

// @f4 0x1425aee50
namespace ns_bnet_impl_Memory_Deleter_BNetError_HttpResponseInfo {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_BNetError_HttpResponseInfo(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_BNetError_HttpResponseInfo

// @f4 0x1425aee80
namespace ns_bnet_impl_Memory_Deleter_bnet_EmptyTerminationCB {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_EmptyTerminationCB(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_EmptyTerminationCB

// @f4 0x1425aeeb0
namespace ns_bnet_impl_Memory_Deleter_bnet_Job {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_Job(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_Job

// @f4 0x1425aeee0
namespace ns_bnet_impl_Memory_New_bnet_EmptyTerminationCB_bnet_EmptyTerminationCB {
// bnet's allocation hooks
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 uiSize);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* pMemory);

namespace bnet
{
    enum BNetError
    {
        BNET_ERROR_NONE = 0
    };

    template <unsigned N>
    struct TextBuffer
    {
        TextBuffer() : uiLength(0) { cBuffer[0] = 0; }

        unsigned __int64 uiLength;
        char cBuffer[N];
    };

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo() : iStatus(-1) {}

        __int64 iStatus;
        __int64 iUnk08;
        TextBuffer<0x208> kHeaders;
        TextBuffer<0x200> kBody;
    };

    class __declspec(novtable) CallbackBase
    {
    public:
        CallbackBase() {}
        virtual ~CallbackBase();

        static void* operator new(unsigned __int64 uiSize) { return bnet_impl_Memory_s_allocator(uiSize); }
        static void operator delete(void* pMemory) { bnet_impl_detail_ToValue_ctor_helper(pMemory); }
    };

    struct CallbackTarget
    {
        CallbackTarget(const CallbackTarget& rhs) : pOwner(rhs.pOwner), bActive(rhs.bActive) {}

        void* pOwner;
        bool bActive;
    };

    template <class Result, class Response>
    class Callback : public CallbackBase
    {
    public:
        // copies only the target; the result and reply start empty
        Callback(const Callback& rhs) : kTarget(rhs.kTarget) {}
        virtual Callback* Clone() const;

        CallbackTarget kTarget;
        Result kResult;

        // the request's reply: a copy starts with none
        struct Reply
        {
            Reply() : pUserData(0) {}

            void* pUserData;
            Response kResponse;
        } kReply;
    };

    class EmptyTerminationCB : public Callback<BNetError, HttpResponseInfo>
    {
    public:
        virtual Callback<BNetError, HttpResponseInfo>* Clone() const;
    };

    // 0x1425aeee0
    Callback<BNetError, HttpResponseInfo>* EmptyTerminationCB::Clone() const
    {
        return new EmptyTerminationCB(*this);
    }
}
}   // namespace ns_bnet_impl_Memory_New_bnet_EmptyTerminationCB_bnet_EmptyTerminationCB

// @f4 0x1425aef50
namespace ns_bnet_impl_Memory_New_bnet_EmptyTerminationCB_bnet_EmptyTerminationCB_2 {
// bnet's allocation hooks
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 uiSize);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* pMemory);

namespace bnet
{
    enum BNetError
    {
        BNET_ERROR_NONE = 0
    };

    template <unsigned N>
    struct TextBuffer
    {
        TextBuffer() : uiLength(0) { cBuffer[0] = 0; }

        unsigned __int64 uiLength;
        char cBuffer[N];
    };

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo() : iStatus(-1) {}

        __int64 iStatus;
        __int64 iUnk08;
        TextBuffer<0x208> kHeaders;
        TextBuffer<0x200> kBody;
    };

    class __declspec(novtable) CallbackBase
    {
    public:
        CallbackBase() {}
        virtual ~CallbackBase();

        static void* operator new(unsigned __int64 uiSize) { return bnet_impl_Memory_s_allocator(uiSize); }
        static void operator delete(void* pMemory) { bnet_impl_detail_ToValue_ctor_helper(pMemory); }
    };

    struct CallbackTarget
    {
        CallbackTarget(const CallbackTarget& rhs) : pOwner(rhs.pOwner), bActive(rhs.bActive) {}

        void* pOwner;
        bool bActive;
    };

    template <class Result, class Response>
    class Callback : public CallbackBase
    {
    public:
        // copies only the target; the result and reply start empty
        Callback(const Callback& rhs) : kTarget(rhs.kTarget) {}
        virtual Callback* bnet_impl_Memory_New_bnet_EmptyTerminationCB_bnet_EmptyTerminationCB() const;

        CallbackTarget kTarget;
        Result kResult;

        // the request's reply: a copy starts with none
        struct Reply
        {
            Reply() : pUserData(0) {}

            void* pUserData;
            Response kResponse;
        } kReply;
    };

    class EmptyTerminationCB : public Callback<BNetError, HttpResponseInfo>
    {
    public:
        virtual Callback<BNetError, HttpResponseInfo>* bnet_impl_Memory_New_bnet_EmptyTerminationCB_bnet_EmptyTerminationCB() const;
    };

    // 0x1425aef50
    Callback<BNetError, HttpResponseInfo>* EmptyTerminationCB::bnet_impl_Memory_New_bnet_EmptyTerminationCB_bnet_EmptyTerminationCB() const
    {
        return new EmptyTerminationCB(*this);
    }
}
}   // namespace ns_bnet_impl_Memory_New_bnet_EmptyTerminationCB_bnet_EmptyTerminationCB_2

// @f4 0x1425aefc0
namespace ns_bnet_impl_Memory_New_Product {
extern "C" { extern void* const bnet_impl_Memory_s_allocator; }

// src: placement-new with out-of-line throwing ctor (bnet_InternalBNet_ctor)
namespace bnet_InternalBNet_ctor {
struct Obj {
  Obj(void*, int, void*, void*, void*, void*, void*);
};
}

void* bnet_impl_Memory_New_Product(void* a1, int* a2, void* a3, void* a4, void* a5, void* a6, void** a7) {
  return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x1c820))
      bnet_InternalBNet_ctor::Obj(a1, *a2, a3, a4, a5, a6, *a7);
}
}   // namespace ns_bnet_impl_Memory_New_Product

// @f4 0x1425af060
namespace ns_bnet_impl_Memory_New_ResumeFlow {
struct ResumeFlowCallback;
class ResumeFlow {
public:
    ResumeFlow(void* session, const uint64_t& id, const ResumeFlowCallback& callback);
};
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the ResumeFlow constructor and allocator
ResumeFlow* CreateResumeFlow(void* session, const uint64_t& id, const ResumeFlowCallback& callback) {
    void* storage = bnet_impl_Memory_s_allocator(0x170);
    return new (storage) ResumeFlow(session, id, callback);
}
}   // namespace ns_bnet_impl_Memory_New_ResumeFlow

// @f4 0x1425af0d0
namespace ns_bnet_impl_Memory_New_SuspendFlow {
// Bethesda.net client: allocates a bnet::SuspendFlow job (constructor bound by its decorated name) with the
// bnet allocation hook. Real name unknown.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

struct Arg3;

namespace bnet
{
    class SuspendFlow
    {
    public:
        SuspendFlow(void* apOwner, void** appResult, Arg3* apArg);

        char unk00[0x170];
    };
}

bnet::SuspendFlow* bnet_impl_Memory_New_SuspendFlow(void* apOwner, void** appResult, Arg3* apArg)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet::SuspendFlow))) bnet::SuspendFlow(apOwner, appResult, apArg);
}
}   // namespace ns_bnet_impl_Memory_New_SuspendFlow

// @f4 0x1425af140
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_UniquePtr_bnet_Job {
void bnet_impl_Memory_PlacementDelete_bnet_UniquePtr_bnet_Job(void* self) {
    if (self != nullptr) {
        void* func_ptr = *(void**)((uint8_t*)self + 0x8);
        if (func_ptr != nullptr) {
            void* first_arg = *(void**)self;
            ((void (*)(void*))func_ptr)(first_arg);
        }
        *(void**)self = nullptr;
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_UniquePtr_bnet_Job

// @f4 0x1425b06f0
namespace ns_bnet_impl_Memory_Initialize {
extern unsigned char bnet_impl_Memory_s_initialized;
extern unsigned char bnet_impl_Memory_s_allocator[];
void bnet_Allocator_operator_assign(void*, void*);

int bnet_impl_Memory_Initialize(void* apArg1)
{
    if (bnet_impl_Memory_s_initialized != 0)
    {
        return 1;
    }
    bnet_Allocator_operator_assign(bnet_impl_Memory_s_allocator, apArg1);
    bnet_impl_Memory_s_initialized = 1;
    return 0;
}
}   // namespace ns_bnet_impl_Memory_Initialize

// @f4 0x1425b0bc0
namespace ns_bnet_impl_Memory_Terminate {
extern unsigned char bnet_impl_Memory_s_initialized;
extern unsigned char bnet_impl_Memory_s_allocator[];
void bnet_Allocator_Reset(void*);

void bnet_impl_Memory_Terminate()
{
    bnet_Allocator_Reset(bnet_impl_Memory_s_allocator);
    bnet_impl_Memory_s_initialized = 0;
}
}   // namespace ns_bnet_impl_Memory_Terminate

// @f4 0x1425de540
namespace ns_bnet_impl_Memory_Delete_lambda_bcae189c {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_bcae189c(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_bcae189c

// @f4 0x1425de570
namespace ns_bnet_impl_Memory_Delete_lambda_c211967a {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_c211967a(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_c211967a

// @f4 0x1425de5a0
namespace ns_bnet_impl_Memory_Delete_bnet_LogoutFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_LogoutFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_LogoutFlow

// @f4 0x1425de5d0
namespace ns_bnet_impl_Memory_Deleter_lambda_bcae189c {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_bcae189c(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_bcae189c

// @f4 0x1425de600
namespace ns_bnet_impl_Memory_Deleter_lambda_c211967a {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_c211967a(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_c211967a

// @f4 0x1425de630
namespace ns_bnet_impl_Memory_Deleter_bnet_LogoutFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_LogoutFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_LogoutFlow

// @f4 0x1425de700
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_bcae189c[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_bcae189c : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_bcae189c(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_lambda_bcae189c;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_bcae189c* CreateHttpResponseWrapper_bcae189c(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_bcae189c(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std

// @f4 0x1425de770
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_2 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_lambda_bcae189c[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_lambda_bcae189c; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_lambda_bcae189c() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_lambda_bcae189c() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_2

// @f4 0x1425de7f0
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_3 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_c211967a[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_c211967a : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_c211967a(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_lambda_c211967a;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_c211967a* CreateHttpResponseWrapper_c211967a(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_c211967a(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_3

// @f4 0x1425de860
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_4 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_lambda_c211967a[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_lambda_c211967a; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_lambda_c211967a() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_lambda_c211967a() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_4

// @f4 0x1425de8e0
namespace ns_bnet_impl_Memory_New_LogoutFlow_Network {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// src: reasoned (f4blk staging obj)
namespace bnet_LogoutFlow_ctor_User {
typedef struct { void* m_pad; void* m_payload; } ObjView;
struct Obj {
    Obj(void* a1, void* a2, void* a3, void* a4, void* a5);
};
}

void* bnet_impl_Memory_New_LogoutFlow_Network(void* a1, void* a2, void* a3, void* a4, void* a5)
{
    return new (bnet_impl_Memory_s_allocator(0x170)) bnet_LogoutFlow_ctor_User::Obj(
        a1, a2, a3 ? (void*)&((bnet_LogoutFlow_ctor_User::ObjView*)a3)->m_payload : 0, a4, a5);
}
}   // namespace ns_bnet_impl_Memory_New_LogoutFlow_Network

// @f4 0x1425de980
namespace ns_bnet_impl_Memory_New_LogoutFlow_OnOperationCompleted {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

class Object_bnet_LogoutFlow_ctor
{
public:
    Object_bnet_LogoutFlow_ctor(void* a, void* b);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char data[0x170];
};

Object_bnet_LogoutFlow_ctor* bnet_impl_Memory_New_LogoutFlow_OnOperationCompleted(void* a, void* b)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_LogoutFlow_ctor))) Object_bnet_LogoutFlow_ctor(a, b);
}
}   // namespace ns_bnet_impl_Memory_New_LogoutFlow_OnOperationCompleted

// @f4 0x1425e0740
namespace ns_bnet_impl_Memory_Delete_bnet_BaseHttpRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_BaseHttpRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_BaseHttpRequest

// @f4 0x1425e0770
namespace ns_bnet_impl_Memory_Deleter_bnet_BaseHttpRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_BaseHttpRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_BaseHttpRequest

// @f4 0x1425e07a0
namespace ns_bnet_impl_Memory_New_ChunkedUploadFlow_UgcChunkUploadResult {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct EmptyOptional {};
struct OptionalUnsigned {unsigned value;bool present;OptionalUnsigned(unsigned const& v):present(true){value=v;}};
class _bnet_ChunkedUploadFlow_ctor {public:_bnet_ChunkedUploadFlow_ctor(void*,void*,void*,OptionalUnsigned const&,void*,void*,void*,void*,void*,void*,void*);};
// src: allocation and constructor call, 0x1425e07a0
_bnet_ChunkedUploadFlow_ctor* bnet_impl_Memory_New_ChunkedUploadFlow_UgcChunkUploadResult(void* a,void* b,void* const& c,unsigned const& d,void* const& e,void* const& f,void* const& g,void* const& h,void* const& i,void* j,void* k){return new(bnet_impl_Memory_s_allocator(0x370)) _bnet_ChunkedUploadFlow_ctor(a,b,c,OptionalUnsigned(d),e,f,g,h,i,j,k);}
}   // namespace ns_bnet_impl_Memory_New_ChunkedUploadFlow_UgcChunkUploadResult

// @f4 0x1425e08a0
namespace ns_bnet_impl_Memory_New_NullOptT_UgcChunkUploadResult {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct EmptyOptional {};
struct OptionalUnsigned {unsigned value;bool present;OptionalUnsigned(EmptyOptional const&):present(false){}};
class _bnet_ChunkedUploadFlow_ctor {public:_bnet_ChunkedUploadFlow_ctor(void*,void*,void*,OptionalUnsigned const&,void*,void*,void*,void*,void*,void*,void*);};
// src: allocation and constructor call, 0x1425e08a0
_bnet_ChunkedUploadFlow_ctor* bnet_impl_Memory_New_NullOptT(void* a,void* b,void* const& c,EmptyOptional const& d,void* const& e,void* const& f,void* const& g,void* const& h,void* const& i,void* j,void* k){return new(bnet_impl_Memory_s_allocator(0x370)) _bnet_ChunkedUploadFlow_ctor(a,b,c,OptionalUnsigned(d),e,f,g,h,i,j,k);}
}   // namespace ns_bnet_impl_Memory_New_NullOptT_UgcChunkUploadResult

// @f4 0x1425e0990
namespace ns_bnet_impl_Memory_New_FixedWorkMemory {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct FirstInterface {virtual void First()=0;};
struct SecondInterface {virtual void Second()=0;};
struct DownloadSource:FirstInterface,SecondInterface {};
class _bnet_DownloadFlow_ctor {public:_bnet_DownloadFlow_ctor(void*,void*,SecondInterface*,void*,void*,unsigned,void*,void*,void*,void*,void*);};
// src: allocation and DownloadFlow constructor call, 0x1425e0990
_bnet_DownloadFlow_ctor* bnet_impl_Memory_New_FixedWorkMemory(void* a,void* const& b,DownloadSource* const& c,void* d,void* e,unsigned const& f,void* const& g,void* const& h,void* const& i,void* j,void* k){return new(bnet_impl_Memory_s_allocator(0x101940)) _bnet_DownloadFlow_ctor(a,b,c,d,e,f,g,h,i,j,k);}
}   // namespace ns_bnet_impl_Memory_New_FixedWorkMemory

// @f4 0x1425e0a90
namespace ns_bnet_impl_Memory_New_FileDownloader_char_uchar_uint64_Callback {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);                   // bnet free hook

namespace bnet
{
    // The 0x408-byte object this factory builds; its constructor is unnamed in the symbol map.
    namespace bnet_FileDownloader_ctor
    {
        struct Object
        {
            Object(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7);


            char data[0x408];
        };
    }
    using bnet_FileDownloader_ctor::Object;

    // Allocates the object through the bnet allocation hook and constructs it from the arguments. Real name unknown.
    Object* bnet_impl_Memory_New_FileDownloader_char_uchar_uint64_Callback(void* const& arArg1, void* const& arArg2, void* const& arArg3, void* const& arArg4,
                          void* apArg5, void* apArg6, void* apArg7)
    {
        Object* pObject = new (bnet_impl_Memory_s_allocator(sizeof(Object))) Object(arArg1, arArg2, arArg3, arArg4, apArg5, apArg6, apArg7);
        return pObject;
    }
}
}   // namespace ns_bnet_impl_Memory_New_FileDownloader_char_uchar_uint64_Callback

// @f4 0x1425e0b40
namespace ns_bnet_impl_Memory_New_ListPlatformsRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct Callback_bnet_Ugc_ListPlatformsRequest_ctor {
    Callback_bnet_Ugc_ListPlatformsRequest_ctor(void* a, void* b);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_bnet_Ugc_ListPlatformsRequest_ctor* bnet_impl_Memory_New_ListPlatformsRequest(void* a, void* b)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Callback_bnet_Ugc_ListPlatformsRequest_ctor))) Callback_bnet_Ugc_ListPlatformsRequest_ctor(a, b);
}
}   // namespace ns_bnet_impl_Memory_New_ListPlatformsRequest

// @f4 0x1425e0ba0
namespace ns_bnet_impl_Memory_New_ListProductsRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct Callback_bnet_Ugc_ListProductsRequest_ctor {
    Callback_bnet_Ugc_ListProductsRequest_ctor(void* a, void* b);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_bnet_Ugc_ListProductsRequest_ctor* bnet_impl_Memory_New_ListProductsRequest(void* a, void* b)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Callback_bnet_Ugc_ListProductsRequest_ctor))) Callback_bnet_Ugc_ListProductsRequest_ctor(a, b);
}
}   // namespace ns_bnet_impl_Memory_New_ListProductsRequest

// @f4 0x1425e0c00
namespace ns_bnet_impl_Memory_New_Ugc_RefreshEntitlementRequest_ArrayView {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);   // allocation hook

// Sixteen bytes of identifying data passed by value to the object's constructor.
struct ObjectKey
{
    uint64_t low;
    uint64_t high;
};

namespace bnet_Ugc_RefreshEntitlementRequest_ctor
{
    class LargeObject
    {
    public:

        LargeObject(void* owner, void* context, ObjectKey key, void* callback);

        unsigned char storage[0x22668];
    };
}

// Allocates and constructs the object through the allocation hooks.
bnet_Ugc_RefreshEntitlementRequest_ctor::LargeObject* bnet_impl_Memory_New_Ugc_RefreshEntitlementRequest_InternalUser_ArrayView(void* owner, void* context, const ObjectKey& key, void* callback)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet_Ugc_RefreshEntitlementRequest_ctor::LargeObject))) bnet_Ugc_RefreshEntitlementRequest_ctor::LargeObject(owner, context, key, callback);
}
}   // namespace ns_bnet_impl_Memory_New_Ugc_RefreshEntitlementRequest_ArrayView

// @f4 0x1425e0c80
namespace ns_bnet_impl_Memory_New_UgcAddReleaseNoteRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);  // src: reasoned, allocator pointer

namespace bnet {
enum Platform { PLATFORM_DUMMY };
class UgcAddReleaseNoteRequest {
public:
    uint8_t pad[0x22668];
    UgcAddReleaseNoteRequest(const void* a, void* b, const char* c, const char* d, Platform e, void* f);
    static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*) {}
    static void operator delete(void*, void*) {}
};
}

// src: reasoned
bnet::UgcAddReleaseNoteRequest* bnet_impl_Memory_New_UgcAddReleaseNoteRequest(const void* a, void* b, const char* const& c, const char* const& d, const bnet::Platform& e, void* f) {
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet::UgcAddReleaseNoteRequest))) bnet::UgcAddReleaseNoteRequest(a, b, c, d, e, f);
}
}   // namespace ns_bnet_impl_Memory_New_UgcAddReleaseNoteRequest

// @f4 0x1425e0d20
namespace ns_bnet_impl_Memory_New_UgcAddVideoRequest {
namespace bnet { class UgcAddVideoRequest {
public:
    UgcAddVideoRequest(void *, void *, void *, void *, void *);
}; }
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcAddVideoRequest constructor
bnet::UgcAddVideoRequest* CreateUgcAddVideoRequest(void * first, void * second, void * const& third, void * const& fourth, void * fifth) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcAddVideoRequest(first, second, third, fourth, fifth);
}
}   // namespace ns_bnet_impl_Memory_New_UgcAddVideoRequest

// @f4 0x1425e0db0
namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_20 {
// src: reasoned -- allocator + out-of-line constructor family
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* bnet_impl_Memory_New_UgcArgLessRequest_20(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (bnet_impl_Memory_s_allocator(0x22668))
        bnet_UgcArgLessRequest_ctor::Obj(p1, p2, *p3, p4, (unsigned int)*p5, p6);
}
}   // namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_20

// @f4 0x1425e0e40
namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_22 {
// src: reasoned -- placement-new + out-of-line throwing constructor family
// (byte-identical twins at 0x1425e0db0 and 0x1425e0ed0).
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* bnet_impl_Memory_New_UgcArgLessRequest_22(void* a, void* b, void** c, void* d, unsigned int* e, void* f)
{
    return new (bnet_impl_Memory_s_allocator(0x22668)) bnet_UgcArgLessRequest_ctor::Obj(a, b, *c, d, *e, f);
}
}   // namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_22

// @f4 0x1425e0ed0
namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_HttpMethod {
// src: reasoned -- allocator + out-of-line constructor family
// (byte-identical twin of 0x1425e0db0; same allocator/callee as 0x14264d850)
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, int e, void* f);
};
}

void* bnet_impl_Memory_New_UgcArgLessRequest_HttpMethod(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (bnet_impl_Memory_s_allocator(0x22668))
        bnet_UgcArgLessRequest_ctor::Obj(p1, p2, *p3, p4, *p5, p6);
}
}   // namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_HttpMethod

// @f4 0x1425e0f60
namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_30 {
// src: reasoned -- allocator + out-of-line constructor family
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* bnet_impl_Memory_New_UgcArgLessRequest_30(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (bnet_impl_Memory_s_allocator(0x22668))
        bnet_UgcArgLessRequest_ctor::Obj(p1, p2, *p3, p4, (unsigned int)*p5, p6);
}
}   // namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_30

// @f4 0x1425e0ff0
namespace ns_bnet_impl_Memory_New_UgcBrowseRequest_User_GlobalInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct Callback_bnet_UgcBrowseRequest_ctor_UgcBrowseInfo {
    Callback_bnet_UgcBrowseRequest_ctor_UgcBrowseInfo(void* a, void* b, void* c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_bnet_UgcBrowseRequest_ctor_UgcBrowseInfo* bnet_impl_Memory_New_UgcBrowseRequest_User_GlobalInfo(void* a, void* b, void* c, void* d, void* const& e, void* f)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Callback_bnet_UgcBrowseRequest_ctor_UgcBrowseInfo))) Callback_bnet_UgcBrowseRequest_ctor_UgcBrowseInfo(a, b, c, d, e, f);
}
}   // namespace ns_bnet_impl_Memory_New_UgcBrowseRequest_User_GlobalInfo

// @f4 0x1425e1090
namespace ns_bnet_impl_Memory_New_UgcBrowseRequest_User_GlobalInfo_2 {
// Builds a Bethesda.net UGC browse request (0x22668 bytes) in memory from the bnet allocation hook, forwarding the
// session, tag, path, owner interfaces and callback to its constructor. Real name unknown.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: symbol map (bnet::UgcBrowseRequest constructor)
    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    // The owner of a browse request: its listener and context interfaces sit at fixed offsets.
    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    UgcBrowseRequest* bnet_impl_Memory_New_UgcBrowseRequest_User_GlobalInfo_2(void* apSession, void* apTag, const char* apPath, Owner*& arpListener,
        void*& arpOwner, Owner*& arpContext, void* apCallback)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(UgcBrowseRequest))) UgcBrowseRequest(apSession, apTag, (void*)apPath,
            static_cast<OwnerListener*>(arpListener), arpOwner, static_cast<OwnerContext*>(arpContext), apCallback);
    }
}
}   // namespace ns_bnet_impl_Memory_New_UgcBrowseRequest_User_GlobalInfo_2

// @f4 0x1425e1160
namespace ns_bnet_impl_Memory_New_UgcBrowseSelfInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct Callback_bnet_UgcBrowseRequest_ctor_detail {
    Callback_bnet_UgcBrowseRequest_ctor_detail(void* a, void* b, void* c, void* d, void* e, void* f, void* g);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_bnet_UgcBrowseRequest_ctor_detail* bnet_impl_Memory_New_UgcBrowseSelfInfo(void* a, void* b, void* c, char* const* d, void* const* e, void* const* f, void* g)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Callback_bnet_UgcBrowseRequest_ctor_detail))) Callback_bnet_UgcBrowseRequest_ctor_detail(a, b, c, *d ? *d + 0x1258 : 0, *e, *f, g);
}
}   // namespace ns_bnet_impl_Memory_New_UgcBrowseSelfInfo

// @f4 0x1425e1220
namespace ns_bnet_impl_Memory_New_UgcBrowseRequest_27 {
// Builds a Bethesda.net UGC browse request (0x22668 bytes) in memory from the bnet allocation hook, forwarding the
// session, tag, path, owner interfaces and callback to its constructor. Real name unknown.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: symbol map (bnet::UgcBrowseRequest constructor)
    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    // The owner of a browse request: its listener and context interfaces sit at fixed offsets.
    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    UgcBrowseRequest* bnet_impl_Memory_New_UgcBrowseRequest_27(void* apSession, void* apTag, const char* apPath, Owner*& arpListener,
        void*& arpOwner, Owner*& arpContext, void* apCallback)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(UgcBrowseRequest))) UgcBrowseRequest(apSession, apTag, (void*)apPath,
            static_cast<OwnerListener*>(arpListener), arpOwner, static_cast<OwnerContext*>(arpContext), apCallback);
    }
}
}   // namespace ns_bnet_impl_Memory_New_UgcBrowseRequest_27

// @f4 0x1425e12f0
namespace ns_bnet_impl_Memory_New_UgcBrowseRequest_28 {
// Builds a Bethesda.net UGC browse request (0x22668 bytes) in memory from the bnet allocation hook, forwarding the
// session, tag, path, owner interfaces and callback to its constructor. Real name unknown.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: symbol map (bnet::UgcBrowseRequest constructor)
    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    // The owner of a browse request: its listener and context interfaces sit at fixed offsets.
    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    UgcBrowseRequest* bnet_impl_Memory_New_UgcBrowseRequest_28(void* apSession, void* apTag, const char* apPath, Owner*& arpListener,
        void*& arpOwner, Owner*& arpContext, void* apCallback)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(UgcBrowseRequest))) UgcBrowseRequest(apSession, apTag, (void*)apPath,
            static_cast<OwnerListener*>(arpListener), arpOwner, static_cast<OwnerContext*>(arpContext), apCallback);
    }
}
}   // namespace ns_bnet_impl_Memory_New_UgcBrowseRequest_28

// @f4 0x1425e13c0
namespace ns_bnet_impl_Memory_New_UgcCategoryCountRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct Callback_bnet_UgcCategoryCountRequest_ctor {
    Callback_bnet_UgcCategoryCountRequest_ctor(void* a, void* b, void* c);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_bnet_UgcCategoryCountRequest_ctor* bnet_impl_Memory_New_UgcCategoryCountRequest(void* a, void* b, void* c)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Callback_bnet_UgcCategoryCountRequest_ctor))) Callback_bnet_UgcCategoryCountRequest_ctor(a, b, c);
}
}   // namespace ns_bnet_impl_Memory_New_UgcCategoryCountRequest

// @f4 0x1425e1430
namespace ns_bnet_impl_Memory_New_UgcContentRequest {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcContentRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// bnet_impl_Memory_New_UgcContentRequest: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* bnet_impl_Memory_New_UgcContentRequest(void* a, void* b, void** c, void* d)
{
    return new (bnet_impl_Memory_s_allocator(0x22668)) bnet_UgcContentRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcContentRequest

// @f4 0x1425e14b0
namespace ns_bnet_impl_Memory_New_UgcContentUploadDetailsRequest {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcContentUploadDetailsRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// bnet_impl_Memory_New_UgcContentUploadDetailsRequest: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* bnet_impl_Memory_New_UgcContentUploadDetailsRequest(void* a, void* b, void** c, void* d)
{
    return new (bnet_impl_Memory_s_allocator(0x22668)) bnet_UgcContentUploadDetailsRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcContentUploadDetailsRequest

// @f4 0x1425e1530
namespace ns_bnet_impl_Memory_New_UgcContentUploadRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct Callback_bnet_UgcContentUploadRequest_ctor {
    Callback_bnet_UgcContentUploadRequest_ctor(void* a, void* b, void* c, void* d, void* e, void* f, void* g);
    static void* operator new(size_t, void* p) { return p; }
    char storage[0x22680];
};

Callback_bnet_UgcContentUploadRequest_ctor* bnet_impl_Memory_New_UgcContentUploadRequest(void* a, void* b, void* const& c, void* const& d, void* const& e, void* const& f, void* g)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Callback_bnet_UgcContentUploadRequest_ctor))) Callback_bnet_UgcContentUploadRequest_ctor(a, b, c, d, e, f, g);
}
}   // namespace ns_bnet_impl_Memory_New_UgcContentUploadRequest

// @f4 0x1425e15e0
namespace ns_bnet_impl_Memory_New_UgcCreationRequest {
extern "C" {
    extern void* const bnet_impl_Memory_s_allocator;
}

namespace bnet_UgcCreationRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcCreationRequest_ctor::Obj* bnet_impl_Memory_New_UgcCreationRequest(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x22668)) bnet_UgcCreationRequest_ctor::Obj(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcCreationRequest

// @f4 0x1425e1660
namespace ns_bnet_impl_Memory_New_UgcEditRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_UgcEditRequest_ctor { public: _bnet_UgcEditRequest_ctor(void*,void*,void*,void*,void*); };
_bnet_UgcEditRequest_ctor* bnet_impl_Memory_New_UgcEditRequest(void* first,void* second,void* const& third,void* fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_UgcEditRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_UgcEditRequest

// @f4 0x1425e16f0
namespace ns_bnet_impl_Memory_New_UgcFlagRequest {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn bnet_impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_UgcFlagRequest_ctor {
struct UgcFlagRequest {
    char storage[0x22668];
    UgcFlagRequest(__int64 user, __int64 info, char* contentId, char* message, int abuseType, __int64 callback);
};
}

// bnet::_impl::Memory::New<bnet::UgcFlagRequest, ...>  // src: PDB 1.10.155
__int64 bnet_impl_Memory_New_UgcFlagRequest(__int64 user, __int64 info, char** contentId, char** message, int* abuseType, __int64 callback)
{
    void* memory = (void*)bnet_impl_Memory_s_allocator(0x22668);
    return (__int64)new (memory) bnet_UgcFlagRequest_ctor::UgcFlagRequest(user, info, *contentId, *message, *abuseType, callback);
}
}   // namespace ns_bnet_impl_Memory_New_UgcFlagRequest

// @f4 0x1425e1790
namespace ns_bnet_impl_Memory_New_UgcImageUploadRequest_User_GlobalInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_UgcImageUploadRequest_ctor { public: _bnet_UgcImageUploadRequest_ctor(void*,void*,void*,void*,void*,void*,void*,void*); };
_bnet_UgcImageUploadRequest_ctor* bnet_impl_Memory_New_UgcImageUploadRequest_User_GlobalInfo(void* first,void* second,void* const& third,void* const& fourth,void* const& fifth,void* const& sixth,void* const& seventh,void* eighth) {
 return new(bnet_impl_Memory_s_allocator(0x22680)) _bnet_UgcImageUploadRequest_ctor(first,second,third,fourth,fifth,sixth,seventh,eighth);
}
}   // namespace ns_bnet_impl_Memory_New_UgcImageUploadRequest_User_GlobalInfo

// @f4 0x1425e1850
namespace ns_bnet_impl_Memory_New_UgcImageUploadRequest_User_GlobalInfo_2 {
extern "C" { extern void* const bnet_impl_Memory_s_allocator; }

// src: placement-new with out-of-line throwing ctor (bnet_UgcImageUploadRequest_ctor_2)
namespace bnet_UgcImageUploadRequest_ctor_2 {
struct Obj {
  Obj(void*, void*, void*, void*, void*, void*, void*);
};
}

void* bnet_impl_Memory_New_UgcImageUploadRequest_User_GlobalInfo_2(void* a1, void* a2, void** a3, void** a4,
                    void** a5, void** a6, void* a7) // src: reasoned
{
  return new (((void* (*)(unsigned long long))bnet_impl_Memory_s_allocator)(0x22680))
      bnet_UgcImageUploadRequest_ctor_2::Obj(a1, a2, *a3, *a4, *a5, *a6, a7);
}
}   // namespace ns_bnet_impl_Memory_New_UgcImageUploadRequest_User_GlobalInfo_2

// @f4 0x1425e1900
namespace ns_bnet_impl_Memory_New_UgcListBlacklistedRequest {
// Creates a bnet::UgcListBlacklistedRequest with the bnet allocator.
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size); // bnet allocate
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);                 // bnet free

namespace bnet {

class Session;
class BlacklistCallback;

class UgcListBlacklistedRequest
{
public:
    UgcListBlacklistedRequest(const Session* session, const BlacklistCallback& callback);
    char data[0x22668];
};

}

bnet::UgcListBlacklistedRequest* bnet_impl_Memory_New_UgcListBlacklistedRequest(const bnet::Session* session, const bnet::BlacklistCallback& callback)
{
    void* mem = bnet_impl_Memory_s_allocator(sizeof(bnet::UgcListBlacklistedRequest));
    return new (mem) bnet::UgcListBlacklistedRequest(session, callback);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListBlacklistedRequest

// @f4 0x1425e1960
namespace ns_bnet_impl_Memory_New_UgcListByEntitlementIdsRequest_User {
// src: reasoned. Bethesda.net job factory: allocates a 0x22668-byte request job through the library's allocation hook
// and constructs it from the five arguments (the third one a 16-byte value passed by reference). The job constructor is unnamed in the
// symbol map, so its class sits in a FUN_<address> namespace.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: reasoned (16-byte value the job copies)
    struct RequestKey
    {
        const void* pFirst;
        const void* pSecond;
    };

    namespace bnet_UgcListByEntitlementIdsRequest_ctor_User
    {
        // The request job; its constructor is unnamed in the symbol map.
        struct Job
        {
            Job(const void* apArg1, const void* apArg2, const RequestKey& arKey, const void* apArg4, const void* apArg5);

            char data[0x22668];
        };
    }
    using bnet_UgcListByEntitlementIdsRequest_ctor_User::Job;

    Job* bnet_impl_Memory_New_UgcListByEntitlementIdsRequest_User(const void* apArg1, const void* apArg2, const RequestKey& arKey, const void* apArg4, const void* apArg5)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(Job))) Job(apArg1, apArg2, arKey, apArg4, apArg5);
    }
}
}   // namespace ns_bnet_impl_Memory_New_UgcListByEntitlementIdsRequest_User

// @f4 0x1425e19f0
namespace ns_bnet_impl_Memory_New_UgcListByEntitlementIdsRequest_GlobalInfo {
extern "C" {
    extern void* const bnet_impl_Memory_s_allocator;
}

namespace bnet_UgcListByEntitlementIdsRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcListByEntitlementIdsRequest_ctor::Obj* bnet_impl_Memory_New_UgcListByEntitlementIdsRequest_GlobalInfo(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x22668)) bnet_UgcListByEntitlementIdsRequest_ctor::Obj(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListByEntitlementIdsRequest_GlobalInfo

// @f4 0x1425e1a70
namespace ns_bnet_impl_Memory_New_UgcListCategoriesRequest {
// src: REASONED (factory: allocate a fixed-size block through the game allocator and construct in place)

extern void* (*bnet_impl_Memory_s_allocator)(int numBytes);

// The request object lives at 0x22668 bytes and is constructed by 0x14262f850,
// which has no name of its own, so its class is named after that address and the
// construction call binds to it.
namespace bnet_UgcListCategoriesRequest_ctor
{
struct Object
{
    Object(void* arg1, unsigned char arg2, void* arg3);
    ~Object();
    static void* operator new(size_t numBytes, void* where) { return where; }
    static void operator delete(void* object, void* where) {}
    unsigned char storage[0x22668];
};
}

void* bnet_impl_Memory_New_UgcListCategoriesRequest(void* arg1, unsigned char* arg2, void* arg3)
{
    bnet_UgcListCategoriesRequest_ctor::Object* object = (bnet_UgcListCategoriesRequest_ctor::Object*)bnet_impl_Memory_s_allocator(0x22668);
    return new (object) bnet_UgcListCategoriesRequest_ctor::Object(arg1, *arg2, arg3);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListCategoriesRequest

// @f4 0x1425e1ae0
namespace ns_bnet_impl_Memory_New_UgcListContentRequest_21 {
extern "C" {
    extern void* const bnet_impl_Memory_s_allocator;
}

namespace bnet_UgcListContentRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcListContentRequest_ctor::Obj* bnet_impl_Memory_New_UgcListContentRequest_21(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x22668)) bnet_UgcListContentRequest_ctor::Obj(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListContentRequest_21

// @f4 0x1425e1b60
namespace ns_bnet_impl_Memory_New_UgcListContentRequest_27 {
extern "C" {
    extern void* const bnet_impl_Memory_s_allocator;
}

namespace bnet_UgcListContentRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcListContentRequest_ctor::Obj* bnet_impl_Memory_New_UgcListContentRequest_27(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x22668)) bnet_UgcListContentRequest_ctor::Obj(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListContentRequest_27

// @f4 0x1425e1be0
namespace ns_bnet_impl_Memory_New_UgcListContentRequest_28 {
extern "C" {
    extern void* const bnet_impl_Memory_s_allocator;
}

namespace bnet_UgcListContentRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, void*);
};
}

// src: reasoned -- placement-new factory; constructor binds by namespace name
bnet_UgcListContentRequest_ctor::Obj* bnet_impl_Memory_New_UgcListContentRequest_28(void* a, void* b, void* c, void* d)
{
    return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x22668)) bnet_UgcListContentRequest_ctor::Obj(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListContentRequest_28

// @f4 0x1425e1c60
namespace ns_bnet_impl_Memory_New_UgcListDlcRequest {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn bnet_impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_UgcListDlcRequest_ctor {
struct UgcListDlcRequest {
    char storage[0x22668];
    UgcListDlcRequest(void* globalInfo, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::UgcListDlcRequest>  // src: PDB 1.10.155
void* bnet_impl_Memory_New_UgcListDlcRequest(void* globalInfo, void* callback)
{
    void* memory = (void*)bnet_impl_Memory_s_allocator(0x22668);
    return new (memory) bnet_UgcListDlcRequest_ctor::UgcListDlcRequest(globalInfo, callback);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListDlcRequest

// @f4 0x1425e1cc0
namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_User_GlobalInfo_char_36_Ugc {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct bnet_UgcListFeaturedContentRequest_ctor_ {
    bnet_UgcListFeaturedContentRequest_ctor_(void* a, void* b, void* c, void* d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

bnet_UgcListFeaturedContentRequest_ctor_* bnet_impl_Memory_New_UgcListFeaturedContentRequest_36(void* a, void* b, void* c, void* d, void* e)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet_UgcListFeaturedContentRequest_ctor_))) bnet_UgcListFeaturedContentRequest_ctor_(a, b, c, d, e);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_User_GlobalInfo_char_36_Ugc

// @f4 0x1425e1d50
namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_User_GlobalInfo_char_36_Callback {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(char const *, bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
}; }
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(char const * first, bnet::Session const * second, char const * third, bnet::UgcContentListCallback const & fourth) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third, fourth);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_User_GlobalInfo_char_36_Callback

// @f4 0x1425e1dd0
namespace ns_bnet_impl_Memory_New_33_ListFeaturedParams {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet {
class Session;
struct UgcListFeaturedContentOptions;
class UgcContentListCallback;
class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(Session const*, char const*, UgcListFeaturedContentOptions const&, UgcContentListCallback const&);
};
}

// bnet_impl_Memory_New_UgcListFeaturedContentRequest_33: allocate a 0x22668-byte request and construct it in place.
// src: reasoned (same allocator/placement-new pattern as 0x1426587d0).
void* bnet_impl_Memory_New_UgcListFeaturedContentRequest_33(bnet::Session const* a1, char const* a2,
                    bnet::UgcListFeaturedContentOptions const& a3,
                    bnet::UgcContentListCallback const& a4)
{
    return new (bnet_impl_Memory_s_allocator(0x22668)) bnet::UgcListFeaturedContentRequest(a1, a2, a3, a4);
}
}   // namespace ns_bnet_impl_Memory_New_33_ListFeaturedParams

// @f4 0x1425e1e50
namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_33 {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
}; }
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_33

// @f4 0x1425e1ec0
namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_GlobalInfo_char_36_Ugc {
namespace bnet { class Session; }
namespace bnet { struct UgcListFeaturedContentOptions; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(bnet::Session const *, char const *, bnet::UgcListFeaturedContentOptions const &, bnet::UgcContentListCallback const &);
}; }
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(bnet::Session const * first, char const * second, bnet::UgcListFeaturedContentOptions const & third, bnet::UgcContentListCallback const & fourth) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third, fourth);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_GlobalInfo_char_36_Ugc

// @f4 0x1425e1f40
namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_GlobalInfo_char_36_Callback {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
namespace bnet { class UgcListFeaturedContentRequest {
public:
    UgcListFeaturedContentRequest(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
}; }
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UgcListFeaturedContentRequest constructor
bnet::UgcListFeaturedContentRequest* CreateUgcListFeaturedContentRequest(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) bnet::UgcListFeaturedContentRequest(first, second, third);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListFeaturedContentRequest_GlobalInfo_char_36_Callback

// @f4 0x1425e1fb0
namespace ns_bnet_impl_Memory_New_UgcListFollowedAuthorRequest {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
class Obj_bnet_UgcListFollowedAuthorRequest_ctor {
public:
    Obj_bnet_UgcListFollowedAuthorRequest_ctor(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
};
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// reasoned from the allocation and constructor
Obj_bnet_UgcListFollowedAuthorRequest_ctor* bnet_impl_Memory_New_UgcListFollowedAuthorRequest(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) Obj_bnet_UgcListFollowedAuthorRequest_ctor(first, second, third);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListFollowedAuthorRequest

// @f4 0x1425e2020
namespace ns_bnet_impl_Memory_New_UgcListNotificationRequest {
extern "C" {
    extern void* const bnet_impl_Memory_s_allocator;
}

namespace bnet_UgcListNotificationRequest_ctor {
struct Obj {
    Obj(void*, void*, int, void*);
};
}

// src: reasoned -- placement-new factory, same allocator/placement-new pattern
// as the siblings in f4blk_o2.cpp (0x1425e15e0, 0x1425e1dd0).
// The third argument is dereferenced as a 32-bit value for the constructor.
bnet_UgcListNotificationRequest_ctor::Obj* bnet_impl_Memory_New_UgcListNotificationRequest(void* a, void* b, int const* c, void* d)
{
    return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x22668)) bnet_UgcListNotificationRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcListNotificationRequest

// @f4 0x1425e20a0
namespace ns_bnet_impl_Memory_New_UgcNotificationAcknowledgeRequest {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcNotificationAcknowledgeRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// bnet_impl_Memory_New_UgcNotificationAcknowledgeRequest: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* bnet_impl_Memory_New_UgcNotificationAcknowledgeRequest(void* a, void* b, void** c, void* d)
{
    return new (bnet_impl_Memory_s_allocator(0x22668)) bnet_UgcNotificationAcknowledgeRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcNotificationAcknowledgeRequest

// @f4 0x1425e2120
namespace ns_bnet_impl_Memory_New_UgcPreviewUploadRequest {
void operator delete(void*, void*) throw();

extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

class Big_bnet_UgcPreviewUploadRequest_ctor
{
public:
    Big_bnet_UgcPreviewUploadRequest_ctor(void* a1, void* a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7);
    static void* operator new(size_t size, void* ptr) { return ptr; }
    char data[0x22680];
};

Big_bnet_UgcPreviewUploadRequest_ctor* bnet_impl_Memory_New_UgcPreviewUploadRequest(void* a1, void* a2, const uint64_t& a3, const uint64_t& a4, const uint64_t& a5, const uint64_t& a6, uint64_t a7)
{
    void* mem = bnet_impl_Memory_s_allocator(sizeof(Big_bnet_UgcPreviewUploadRequest_ctor));
    return new (mem) Big_bnet_UgcPreviewUploadRequest_ctor(a1, a2, a3, a4, a5, a6, a7);
}
}   // namespace ns_bnet_impl_Memory_New_UgcPreviewUploadRequest

// @f4 0x1425e21d0
namespace ns_bnet_impl_Memory_New_UgcQueryRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

class Object_bnet_UgcQueryRequest_ctor
{
public:
    Object_bnet_UgcQueryRequest_ctor(void* a, void* b, void* c, unsigned int d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_bnet_UgcQueryRequest_ctor* bnet_impl_Memory_New_UgcQueryRequest(void* a, void* b, void** c, unsigned int* d, void* e)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_UgcQueryRequest_ctor))) Object_bnet_UgcQueryRequest_ctor(a, b, *c, *d, e);
}
}   // namespace ns_bnet_impl_Memory_New_UgcQueryRequest

// @f4 0x1425e2260
namespace ns_bnet_impl_Memory_New_UgcRateRequest {
extern "C" {
    extern void* const bnet_impl_Memory_s_allocator;
}

namespace bnet_UgcRateRequest_ctor {
struct Obj {
    Obj(void*, void*, void*, int, void*);
};
}

// src: reasoned -- placement-new factory, same allocator/placement-new pattern
// as the siblings in f4blk_o2.cpp (0x1425e2020, 0x1425e15e0).
// The constructor's 4th argument is dereferenced as a qword, the 5th as a dword.
bnet_UgcRateRequest_ctor::Obj* bnet_impl_Memory_New_UgcRateRequest(void* a1, void* a2, void* const* a3, int const* a4, void* a5)
{
    return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x22668)) bnet_UgcRateRequest_ctor::Obj(a1, a2, *a3, *a4, a5);
}
}   // namespace ns_bnet_impl_Memory_New_UgcRateRequest

// @f4 0x1425e22f0
namespace ns_bnet_impl_Memory_New_UgcRemoveReleaseNoteRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

class Object_bnet_UgcRemoveReleaseNoteRequest_ctor
{
public:
    Object_bnet_UgcRemoveReleaseNoteRequest_ctor(void* a, void* b, void* c, void* d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_bnet_UgcRemoveReleaseNoteRequest_ctor* bnet_impl_Memory_New_UgcRemoveReleaseNoteRequest(void* a, void* b, void** c, void** d, void* e)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_UgcRemoveReleaseNoteRequest_ctor))) Object_bnet_UgcRemoveReleaseNoteRequest_ctor(a, b, *c, *d, e);
}
}   // namespace ns_bnet_impl_Memory_New_UgcRemoveReleaseNoteRequest

// @f4 0x1425e2380
namespace ns_bnet_impl_Memory_New_UgcUpdateReleaseNoteRequest_User {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);
namespace bnet_UgcUpdateReleaseNoteRequest_ctor {
struct Stack { void* value; unsigned char flag; };
struct Obj {
    Obj(void* a, void* b, void* c, void* d, void* e, Stack* s, void* g);
};
}
// bnet_impl_Memory_New_UgcUpdateReleaseNoteRequest: allocate a 0x22668-byte object and construct it in place. src: reasoned
void* bnet_impl_Memory_New_UgcUpdateReleaseNoteRequest(void* a1, void* a2, void** a3, void** a4, void** a5, void** a6, void* a7)
{
    bnet_UgcUpdateReleaseNoteRequest_ctor::Stack s;
    return new (bnet_impl_Memory_s_allocator(0x22668)) bnet_UgcUpdateReleaseNoteRequest_ctor::Obj(
        a1, a2, *a3, *a4, *a5, (s.flag = 1, s.value = *a6, &s), a7);
}
}   // namespace ns_bnet_impl_Memory_New_UgcUpdateReleaseNoteRequest_User

// @f4 0x1425e2440
namespace ns_bnet_impl_Memory_New_UgcUpdateReleaseNoteRequest_NullOptT {
void operator delete(void*, void*) throw();

extern "C" {
    extern void* (*bnet_impl_Memory_s_allocator)(size_t);
}

struct InitParam {
    uint64_t field0;
    bool flag;
    InitParam() : flag(false) {}
};

struct _bnet_UgcUpdateReleaseNoteRequest_ctor {
    uint8_t body[0x22668];

    static void* operator new(size_t, void* p) {
        return p;
    }

    _bnet_UgcUpdateReleaseNoteRequest_ctor(void* a1, void* a2, void* a3, void* a4, void* a5, const InitParam& a6, void* a7);
};

// src: reasoned name 0x1425e2440
_bnet_UgcUpdateReleaseNoteRequest_ctor* CreateAllocatedObject(void* a1, void* a2, void** a3, void** a4, void** a5, void* a6, void* a7) {
    (void)a6;
    void* mem = bnet_impl_Memory_s_allocator(sizeof(_bnet_UgcUpdateReleaseNoteRequest_ctor));
    return new (mem) _bnet_UgcUpdateReleaseNoteRequest_ctor(a1, a2, *a3, *a4, *a5, InitParam(), a7);
}
}   // namespace ns_bnet_impl_Memory_New_UgcUpdateReleaseNoteRequest_NullOptT

// @f4 0x1425e7680
namespace ns_bnet_impl_Memory_Delete_bnet_Configuration {
struct Object;
void bnet_Configuration_dtor(Object* object);

// The library's replaceable free routine.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// Destroys the object and frees its memory; a null pointer is ignored.
void bnet_impl_Memory_Delete_bnet_Configuration(Object* object)
{
    if (object) {
        bnet_Configuration_dtor(object);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_Configuration

// @f4 0x1425e76b0
namespace ns_bnet_impl_Memory_New_bnet_Configuration {
// The allocation hook installed by the online services library.
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction bnet_impl_Memory_s_allocator;

namespace bnet_Configuration_ctor {
    class ServiceState {
    public:
        ServiceState();

        uint8_t data[0xd520];
    };
}

bnet_Configuration_ctor::ServiceState* bnet_impl_Memory_New_bnet_Configuration()
{
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet_Configuration_ctor::ServiceState))) bnet_Configuration_ctor::ServiceState;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_Configuration

// @f4 0x1425e76f0
namespace ns_bnet_impl_Memory_New_bnet_impl_SharedMutex {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void FreeDefaultAlignedAllocation(void*);
extern void bnet_impl_Mutex_ctor(void*);
extern void bnet_impl_Mutex_dtor(void*);
namespace bnet { namespace _impl {
class RefCount {
public:
 long count; unsigned int reserved;
 RefCount(long initial) { _InterlockedExchange(&count,0); _InterlockedExchange(&count,initial); }
 virtual ~RefCount() { _InterlockedOr(&count,0); }
static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
};
class MutexStorage { public: unsigned __int64 fields[5]; MutexStorage(){bnet_impl_Mutex_ctor(this);} ~MutexStorage(){bnet_impl_Mutex_dtor(this);} };
class SharedMutex:public RefCount { public: MutexStorage mutex; SharedMutex():RefCount(1),mutex(){} virtual ~SharedMutex(){} };
}}
bnet::_impl::SharedMutex* bnet_impl_Memory_New_bnet_impl_SharedMutex() { return ::new(bnet_impl_Memory_s_allocator(sizeof(bnet::_impl::SharedMutex))) bnet::_impl::SharedMutex; }
}   // namespace ns_bnet_impl_Memory_New_bnet_impl_SharedMutex

// @f4 0x1425e77b0
namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryBoolean {
struct EntryRoot;
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(EntryRoot* root);

// src: RTTI ConfigurationEntryBoolean
extern void* bnet_ConfigurationEntryBoolean_vftable[];

// src: reasoned name
struct EntryRoot {
    void** vtable;
    char unknown008[0x78];
    EntryRoot() { bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(this); }
};

// src: reasoned name
struct ConfigurationEntry : EntryRoot {
    void* name;
    void* section;
    ConfigurationEntry(void* name, void* section) : name(name), section(section) {}
};

// src: RTTI ConfigurationEntryBoolean
struct BooleanHead : ConfigurationEntry {
    BooleanHead(void* name, void* section) : ConfigurationEntry(name, section)
    {
        vtable = bnet_ConfigurationEntryBoolean_vftable;
    }
};

// src: RTTI ConfigurationEntryBoolean
struct ConfigurationEntryBoolean : BooleanHead {
    bool value;
    ConfigurationEntryBoolean(void* name, bool value, void* section)
        : BooleanHead(name, section), value(value)
    {
    }
};

// Constructs a boolean entry in place.  src: reasoned name
ConfigurationEntryBoolean* bnet_impl_Memory_PlacementNew_ConfigurationEntryBoolean(void* memory, void* const& name, const bool& value,
                                         void* const& section)
{
    return new (memory) ConfigurationEntryBoolean(name, value, section);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryBoolean

// @f4 0x1425e7830
namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryFloat {
extern void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(void*);
namespace bnet {
class EntryAllocator { public: virtual void* Allocate(); };
class IDynamicVariableDeleter { public: virtual ~IDynamicVariableDeleter(); EntryAllocator allocator; };
class __declspec(novtable) ConfigurationEntryStorage { public:  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; ConfigurationEntryStorage(){bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(this);} virtual ~ConfigurationEntryStorage(); };
class __declspec(novtable) ConfigurationEntry:public ConfigurationEntryStorage { public: const char* name; IDynamicVariableDeleter* deleter; ConfigurationEntry(const char* n,IDynamicVariableDeleter* d):name(n),deleter(d){} virtual ~ConfigurationEntry(){} };
class ConfigurationEntryFloat:public ConfigurationEntry { public: float value; ConfigurationEntryFloat(const char* n,float v,IDynamicVariableDeleter* d):ConfigurationEntry(n,d),value(v){} virtual ~ConfigurationEntryFloat(){} };
}
bnet::ConfigurationEntryFloat* bnet_impl_Memory_PlacementNew_ConfigurationEntryFloat(bnet::ConfigurationEntryFloat* storage,const char* const& name,const float& value,bnet::IDynamicVariableDeleter* const& deleter) { return new(storage) bnet::ConfigurationEntryFloat(name,value,deleter); }
}   // namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryFloat

// @f4 0x1425e78b0
namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryInteger {
struct EntryRoot;
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(EntryRoot* root);

// src: RTTI ConfigurationEntryInteger
extern void* bnet_ConfigurationEntryInteger_vftable[];

// src: reasoned name
struct EntryRoot {
    void** vtable;
    char unknown008[0x78];
    EntryRoot() { bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(this); }
};

// src: reasoned name
struct ConfigurationEntry : EntryRoot {
    void* name;
    void* section;
    ConfigurationEntry(void* name, void* section) : name(name), section(section) {}
};

// src: RTTI ConfigurationEntryInteger
struct IntegerHead : ConfigurationEntry {
    IntegerHead(void* name, void* section) : ConfigurationEntry(name, section)
    {
        vtable = bnet_ConfigurationEntryInteger_vftable;
    }
};

// src: RTTI ConfigurationEntryInteger
struct ConfigurationEntryInteger : IntegerHead {
    int32_t value;
    ConfigurationEntryInteger(void* name, int32_t value, void* section)
        : IntegerHead(name, section), value(value)
    {
    }
};

// Constructs an integer entry in place.  src: reasoned name
ConfigurationEntryInteger* bnet_impl_Memory_PlacementNew_ConfigurationEntryInteger(void* memory, void* const& name, const int32_t& value,
                                         void* const& section)
{
    return new (memory) ConfigurationEntryInteger(name, value, section);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryInteger

// @f4 0x1425e7930
namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryLong {
struct EntryRoot;
void bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(EntryRoot* root);

// src: RTTI ConfigurationEntryLong
extern void* bnet_ConfigurationEntryLong_vftable[];

// src: reasoned name
struct EntryRoot {
    void** vtable;
    char unknown008[0x78];
    EntryRoot() { bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_ctor(this); }
};

// src: reasoned name
struct ConfigurationEntry : EntryRoot {
    void* name;
    void* section;
    ConfigurationEntry(void* name, void* section) : name(name), section(section) {}
};

// src: RTTI ConfigurationEntryLong
struct LongHead : ConfigurationEntry {
    LongHead(void* name, void* section) : ConfigurationEntry(name, section)
    {
        vtable = bnet_ConfigurationEntryLong_vftable;
    }
};

// src: RTTI ConfigurationEntryLong
struct ConfigurationEntryLong : LongHead {
    int64_t value;
    ConfigurationEntryLong(void* name, int64_t value, void* section)
        : LongHead(name, section), value(value)
    {
    }
};

// Constructs a 64-bit integer entry in place.  src: reasoned name
ConfigurationEntryLong* bnet_impl_Memory_PlacementNew_ConfigurationEntryLong(void* memory, void* const& name, const int64_t& value,
                                      void* const& section)
{
    return new (memory) ConfigurationEntryLong(name, value, section);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryLong

// @f4 0x1425e79b0
namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryString {
namespace bnet {
class IDynamicVariableDeleter;
class ConfigurationEntryString { public: ConfigurationEntryString(char*, const char*, IDynamicVariableDeleter*); };
}
bnet::ConfigurationEntryString* bnet_impl_Memory_PlacementNew_ConfigurationEntryString(bnet::ConfigurationEntryString* storage, char* const& name, const char* const& value, bnet::IDynamicVariableDeleter* const& deleter) {
 return new(storage) bnet::ConfigurationEntryString(name,value,deleter);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_ConfigurationEntryString

// @f4 0x1425ed7b0
namespace ns_bnet_impl_Memory_Delete_bnet_BaseCallback {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_BaseCallback(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_BaseCallback

// @f4 0x1425ee510
namespace ns_bnet_impl_Memory_Delete_lambda_9399aef1 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_9399aef1(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_9399aef1

// @f4 0x1425ee540
namespace ns_bnet_impl_Memory_Delete_lambda_d7c73fab {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_d7c73fab(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_d7c73fab

// @f4 0x1425ee570
namespace ns_bnet_impl_Memory_Deleter_lambda_9399aef1 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_9399aef1(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_9399aef1

// @f4 0x1425ee5a0
namespace ns_bnet_impl_Memory_Deleter_lambda_d7c73fab {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_d7c73fab(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_d7c73fab

// @f4 0x1425ee750
namespace ns_bnet_impl_Memory_New_HINSTANCE_HINSTANCE {
extern uint64_t (*bnet_impl_Memory_s_allocator)(uint32_t);

uint64_t bnet_impl_Memory_New_HINSTANCE_HINSTANCE(uint64_t arg1)
{
    const uint64_t callResult1 = bnet_impl_Memory_s_allocator(8);
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(callResult1) = value2;
        return callResult1;
    }
    return callResult1;
}
}   // namespace ns_bnet_impl_Memory_New_HINSTANCE_HINSTANCE

// @f4 0x1425ee780
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_5 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_9399aef1[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_9399aef1 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_9399aef1(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_lambda_9399aef1;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_9399aef1* CreateHttpResponseWrapper_9399aef1(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_9399aef1(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_5

// @f4 0x1425ee7f0
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_6 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_lambda_9399aef1[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_lambda_9399aef1; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_lambda_9399aef1() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_lambda_9399aef1() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_6

// @f4 0x1425ee870
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_7 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_d7c73fab[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_lambda_d7c73fab;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_7

// @f4 0x1425ee8e0
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_8 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_lambda_d7c73fab[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_lambda_d7c73fab; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_2() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_2() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_8

// @f4 0x1425ee960
namespace ns_bnet_impl_Memory_New_NetworkLoop {
namespace bnet {

class NetworkLoop;

template <class F, class A>
class Caller
{
public:
    Caller(F f, A a) throw() : func(f), arg(a) {}
    virtual void Call();

    F func;   // 0x08
    A arg;    // 0x10
};

template <class F, class A>
void Caller<F, A>::Call() {}

typedef Caller<void (*)(NetworkLoop*), NetworkLoop*> LoopCaller;
template class Caller<void (*)(NetworkLoop*), NetworkLoop*>;

}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

void* bnet_impl_Memory_New_NetworkLoop(void (**func)(bnet::NetworkLoop*), bnet::NetworkLoop** arg)
{
    void* mem = bnet_impl_Memory_s_allocator(sizeof(bnet::LoopCaller));
    return mem ? new (mem) bnet::LoopCaller(*func, *arg) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_NetworkLoop

// @f4 0x1425ee9c0
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_UniquePtr_bnet_BaseCallback {
void bnet_impl_Memory_PlacementDelete_bnet_UniquePtr_bnet_BaseCallback(void* self) {
    if (self != nullptr) {
        void* func_ptr = *(void**)((uint8_t*)self + 0x8);
        if (func_ptr != nullptr) {
            void* first_arg = *(void**)self;
            ((void (*)(void*))func_ptr)(first_arg);
        }
        *(void**)self = nullptr;
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_UniquePtr_bnet_BaseCallback

// @f4 0x1425eeaf0
namespace ns_bnet_impl_Memory_PlacementNew_bnet_BNetErrorResult_bnet_BNetErrorResult {
// src: reasoned name (no PDB entry). Copy-constructs a { 64-bit key, FixedString<char,256> } pair of the
// Bethesda.net library into raw storage (placement new) and returns it.

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    };

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString(const FixedString& other) : m_length(0)
        {
            m_buffer[0] = 0;
            Append(other.m_buffer, other.m_length);
        }

    private:
        void Append(const CharT* str, unsigned __int64 count);

        Alloc m_allocator;                // 00
        unsigned __int64 m_length;        // 08
        CharT m_buffer[N];                // 10
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > BnetFixedString256;

// src: reasoned (key/value pair holding a FixedString)
struct BnetKeyedString
{
    unsigned __int64 key;         // 00
    BnetFixedString256 value;     // 08
};

BnetKeyedString* bnet_impl_Memory_PlacementNew_bnet_BNetErrorResult_bnet_BNetErrorResult(void* apStorage, const BnetKeyedString& arSource)
{
    return new (apStorage) BnetKeyedString(arSource);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_BNetErrorResult_bnet_BNetErrorResult

// @f4 0x1425eeb50
namespace ns_bnet_impl_Memory_PlacementNew_bnet_BNetErrorResult_bnet_BNetErrorResult_2 {
namespace bnet { namespace _impl {

template <class T> class StdAllocator {};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString& other)
    {
        length = 0;
        buffer[0] = 0;
        Append(other.buffer, other.length);
        other.length = 0;
        other.buffer[0] = 0;
    }
private:
    void Append(const C* data, size_t count);
public:
    uint64_t field00;
    size_t length;          // 0x08
    C buffer[N];            // 0x10
};

} } }

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > Str;

struct Elem
{
    Elem(Elem& other) : key(other.key), str(other.str) {}
    uint64_t key;           // 0x00
    Str str;      // 0x08
};

Elem* bnet_impl_Memory_PlacementNew_bnet_BNetErrorResult_bnet_BNetErrorResult_2(Elem* dest, Elem* src)
{
    return new (dest) Elem(*src);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_bnet_BNetErrorResult_bnet_BNetErrorResult_2

// @f4 0x1425eebd0
namespace ns_bnet_impl_Memory_PlacementNew_ConnectionInfo {
class _bnet_NetworkLoop_ctor { public: _bnet_NetworkLoop_ctor(void*,unsigned int,void*,void*,void*,void*); };
_bnet_NetworkLoop_ctor* bnet_impl_Memory_PlacementNew_ConnectionInfo(_bnet_NetworkLoop_ctor* storage,void* first,const unsigned int& second,void* third,void* const& fourth,void* fifth,void* sixth) {
 return new(storage) _bnet_NetworkLoop_ctor(first,second,third,fourth,fifth,sixth);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_ConnectionInfo

// @f4 0x1425eec30
namespace ns_bnet_impl_Memory_PlacementNew_Thread {
namespace bnet_Thread_ctor_NetworkLoop {
    struct Object {
        Object(uint64_t, uint64_t, uint64_t, uint32_t);
    };
}

bnet_Thread_ctor_NetworkLoop::Object* bnet_impl_Memory_PlacementNew_Thread(void* storage, uint64_t* a, uint64_t* b, uint64_t* c, uint32_t* d) {
    return ::new (storage) bnet_Thread_ctor_NetworkLoop::Object(*a, *b, *c, *d);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_Thread

// @f4 0x1425f8d90
namespace ns_bnet_impl_Memory_Delete_lambda_ede56f28 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_ede56f28(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_ede56f28

// @f4 0x1425f8dc0
namespace ns_bnet_impl_Memory_Delete_bnet_UserProcessor {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_UserProcessor(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_UserProcessor

// @f4 0x1425f8df0
namespace ns_bnet_impl_Memory_Deleter_lambda_ede56f28 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_ede56f28(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_ede56f28

// @f4 0x1425f8e20
namespace ns_bnet_impl_Memory_Deleter_bnet_UserProcessor {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_UserProcessor(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_UserProcessor

// @f4 0x1425f8ea0
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_9 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_ede56f28[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_ede56f28 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_ede56f28(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_lambda_ede56f28;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_ede56f28* CreateHttpResponseWrapper_ede56f28(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_ede56f28(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_9

// @f4 0x1425f8f10
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_10 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_lambda_ede56f28[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_lambda_ede56f28; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_lambda_ede56f28() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_lambda_ede56f28() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_10

// @f4 0x1425f8f90
namespace ns_bnet_impl_Memory_New_Caller_InternalBNet {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) { return where; }

namespace bnet {

class InternalBNet;

class __declspec(novtable) CallerBase {
public:
    virtual void Invoke() = 0;
};

template <class Function, class Argument>
class Caller : public CallerBase {
public:
    Caller(Function function, Argument argument) : function(function), argument(argument) {}
    virtual void Invoke() { function(argument); }

    Function function;
    Argument argument;
};

}

typedef void (*BNetCallback)(bnet::InternalBNet*);

// Allocates a deferred call of callback(argument).
bnet::CallerBase* bnet_impl_Memory_New_Caller_InternalBNet(BNetCallback* callback, bnet::InternalBNet** argument) {
    void* memory = bnet_impl_Memory_s_allocator(0x18);
    return new (memory) bnet::Caller<BNetCallback, bnet::InternalBNet*>(*callback, *argument);
}
}   // namespace ns_bnet_impl_Memory_New_Caller_InternalBNet

// @f4 0x1425f8fe0
namespace ns_bnet_impl_Memory_New_bnet_UserProcessor_bnet_User_bnet_OnInternalError {
extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {
class UserProcessor {
public:
    unsigned char data[0x1b8];
    UserProcessor(void* user, void* const* err);
};
}

bnet::UserProcessor* bnet_impl_Memory_New_bnet_UserProcessor_bnet_User_bnet_OnInternalError(void** user, void* const* err) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(bnet::UserProcessor));
    return ::new (mem) bnet::UserProcessor(*user, err);
}
}   // namespace ns_bnet_impl_Memory_New_bnet_UserProcessor_bnet_User_bnet_OnInternalError

// @f4 0x1425fbb30
namespace ns_bnet_impl_Memory_Deleter_bnet_BaseCallback {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_BaseCallback

// @f4 0x1425fd770
namespace ns_bnet_impl_Memory_Delete_SessionAuthResult_HttpResponseInfo {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_SessionAuthResult_HttpResponseInfo(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_SessionAuthResult_HttpResponseInfo

// @f4 0x1425fd7a0
namespace ns_bnet_impl_Memory_Delete_lambda_4a6a5efa {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_4a6a5efa(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_4a6a5efa

// @f4 0x1425fd7d0
namespace ns_bnet_impl_Memory_Delete_lambda_934f5db8 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_934f5db8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_934f5db8

// @f4 0x1425fd800
namespace ns_bnet_impl_Memory_Delete_lambda_2a3d0974 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_2a3d0974(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_2a3d0974

// @f4 0x1425fd830
namespace ns_bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo

// @f4 0x1425fd860
namespace ns_bnet_impl_Memory_Deleter_lambda_4a6a5efa {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_4a6a5efa(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_4a6a5efa

// @f4 0x1425fd890
namespace ns_bnet_impl_Memory_Deleter_lambda_934f5db8 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_934f5db8(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_934f5db8

// @f4 0x1425fd8c0
namespace ns_bnet_impl_Memory_Deleter_lambda_2a3d0974 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_2a3d0974(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_2a3d0974

// @f4 0x1425fd9b0
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_11 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* bnet_CallbackWrapper_vftable_lambda_4a6a5efa[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(0) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = bnet_CallbackWrapper_vftable_lambda_4a6a5efa;
        lambda = other.lambda;
    }

    CallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_3() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_3() const
{
    return new (bnet_impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_11

// @f4 0x1425fda30
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_12 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* bnet_CallbackWrapper_vftable_lambda_4a6a5efa[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(other.request) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = bnet_CallbackWrapper_vftable_lambda_4a6a5efa;
        lambda = other.lambda;
    }

    CallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_4() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_4() const
{
    return new (bnet_impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_12

// @f4 0x1425fdac0
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_13 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* bnet_CallbackWrapper_vftable_lambda_934f5db8[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(0) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = bnet_CallbackWrapper_vftable_lambda_934f5db8;
        lambda = other.lambda;
    }

    CallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_5() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_5() const
{
    return new (bnet_impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_13

// @f4 0x1425fdb40
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_14 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* bnet_CallbackWrapper_vftable_lambda_934f5db8[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(other.request) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = bnet_CallbackWrapper_vftable_lambda_934f5db8;
        lambda = other.lambda;
    }

    CallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_6() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_6() const
{
    return new (bnet_impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_14

// @f4 0x1425fdbd0
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_SessionAuthResult {
extern void* (*bnet_impl_Memory_s_allocator)(uint32_t);

void bnet_CallbackWrapper_ctor_3(void* buffer, void* object);

void bnet_impl_Memory_New_CallbackWrapper_Callback_SessionAuthResult(void* object)
{
    void* buffer = bnet_impl_Memory_s_allocator(0xe88);
    if (buffer != NULL)
        bnet_CallbackWrapper_ctor_3(buffer, object);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_SessionAuthResult

// @f4 0x1425fdc00
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_SessionAuthResult_2 {
// bnet callback factory instance for CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>: heap-copies
// the wrapper. The lambda type cannot be named, so the instance is written as a plain function.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook
extern const void* const bnet_CallbackWrapper_vftable_lambda_2a3d0974[];               // ??_7?$CallbackWrapper@...<lambda_2a3d09749ab1a7a2d04ec09309520633>@@@bnet@@6B@

namespace bnet
{
    // Callback<SessionAuthResult, HttpResponseInfo>: vtable, context, result flag, result, response info.
    struct SessionAuthCallback
    {
        const void* const* m_vtable;        // 000
        void* m_context;                    // 008
        bool m_dataSet;                     // 010
        char m_payload[0xE70 - 0x18];       // 018
    };

    // Callback<SessionAuthResult, HttpResponseInfo> copy constructor
    SessionAuthCallback* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(SessionAuthCallback* apThis, const SessionAuthCallback* apOther);

    // The captures of the lambda.
    struct SessionAuthLambda
    {
        void* m_capture0;
        void* m_capture1;
        void* m_capture2;
    };

    struct SessionAuthCallbackWrapper : public SessionAuthCallback
    {
        SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
        {
            bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &other);
            m_vtable = bnet_CallbackWrapper_vftable_lambda_2a3d0974;
            m_lambda = other.m_lambda;
        }

        SessionAuthLambda m_lambda;         // E70
    };

    SessionAuthCallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_SessionAuthResult_2(const SessionAuthCallbackWrapper& arOther)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arOther);
    }
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_SessionAuthResult_2

// @f4 0x1426007c0
namespace ns_bnet_impl_Memory_New_AcceptLegalDocumentsRequest {
extern "C" {
    extern void* const bnet_impl_Memory_s_allocator;
}

namespace bnet_AcceptLegalDocumentsRequest_ctor {
struct Obj {
    Obj(void*, void*, int, void*);
};
}

// src: reasoned -- placement-new factory, same allocator/placement-new pattern
// as the siblings in f4blk_o2.cpp (0x1425e15e0, 0x1425e1dd0).
// The third argument is dereferenced as a 32-bit value for the constructor.
bnet_AcceptLegalDocumentsRequest_ctor::Obj* bnet_impl_Memory_New_AcceptLegalDocumentsRequest(void* a, void* b, int const* c, void* d)
{
    return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x22668)) bnet_AcceptLegalDocumentsRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace ns_bnet_impl_Memory_New_AcceptLegalDocumentsRequest

// @f4 0x142600840
namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_User_GlobalInfo_Country {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_ListLegalDocumentsFlow_ctor_User { public: _bnet_ListLegalDocumentsFlow_ctor_User(void*,void*,unsigned int,bool,void*,void*); };
_bnet_ListLegalDocumentsFlow_ctor_User* bnet_impl_Memory_New_ListLegalDocumentsFlow_User_GlobalInfo_Country(void* first,void* second,const unsigned int& third,const bool& fourth,void* fifth,void* sixth) {
 return new(bnet_impl_Memory_s_allocator(0x178)) _bnet_ListLegalDocumentsFlow_ctor_User(first,second,third,fourth,fifth,sixth);
}
}   // namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_User_GlobalInfo_Country

// @f4 0x1426008e0
namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_User_GlobalInfo_Language_Country {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_ListLegalDocumentsFlow_ctor_User_Language { public: _bnet_ListLegalDocumentsFlow_ctor_User_Language(void*,void*,unsigned int,unsigned int,bool,void*,void*); };
_bnet_ListLegalDocumentsFlow_ctor_User_Language* bnet_impl_Memory_New_ListLegalDocumentsFlow_User_GlobalInfo_Language_Country(void* first,void* second,const unsigned int& third,const unsigned int& fourth,const bool& fifth,void* sixth,void* seventh) {
 return new(bnet_impl_Memory_s_allocator(0x178)) _bnet_ListLegalDocumentsFlow_ctor_User_Language(first,second,third,fourth,fifth,sixth,seventh);
}
}   // namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_User_GlobalInfo_Language_Country

// @f4 0x142600990
namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_User_GlobalInfo_Language_Legal {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_ListLegalDocumentsFlow_ctor_User_Legal_DocumentFormat { public: _bnet_ListLegalDocumentsFlow_ctor_User_Legal_DocumentFormat(void*,void*,unsigned int,void*,unsigned int,bool,void*,void*); };
_bnet_ListLegalDocumentsFlow_ctor_User_Legal_DocumentFormat* bnet_impl_Memory_New_ListLegalDocumentsFlow_User_GlobalInfo_Language_Legal(void* first,void* second,const unsigned int& third,void* fourth,const unsigned int& fifth,const bool& sixth,void* seventh,void* eighth) {
 return new(bnet_impl_Memory_s_allocator(0x178)) _bnet_ListLegalDocumentsFlow_ctor_User_Legal_DocumentFormat(first,second,third,fourth,fifth,sixth,seventh,eighth);
}
}   // namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_User_GlobalInfo_Language_Legal

// @f4 0x142600a40
namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Country {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

class Object_bnet_ListLegalDocumentsFlow_ctor
{
public:
    Object_bnet_ListLegalDocumentsFlow_ctor(void* a, uint32_t b, uint8_t c, void* d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x178];
};

Object_bnet_ListLegalDocumentsFlow_ctor* bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Country(void* a, uint32_t* b, uint8_t* c, void* d, void* e)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_ListLegalDocumentsFlow_ctor))) Object_bnet_ListLegalDocumentsFlow_ctor(a, *b, *c, d, e);
}
}   // namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Country

// @f4 0x142600ad0
namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Language_Country {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Language_Country: allocate a 0x178-byte object and construct it in place.
// src: reasoned
namespace bnet_ListLegalDocumentsFlow_ctor_Language {
struct Obj {
    Obj(void* a, unsigned int b, unsigned int c, unsigned char d, void* e, void* f);
};
}

void* bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Language_Country(void* a, unsigned int* b, unsigned int* c, unsigned char* d, void* e, void* f)
{
    bnet_ListLegalDocumentsFlow_ctor_Language::Obj* o = new (bnet_impl_Memory_s_allocator(0x178))
        bnet_ListLegalDocumentsFlow_ctor_Language::Obj(a, *b, *c, *d, e, f);
    return o;
}
}   // namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Language_Country

// @f4 0x142600b70
namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Language_Legal {
// Allocate a 0x178-byte object through the game's global allocator and
// construct it in place.  src: reasoned from the disassembly (EH home-slot
// prologue + placement-new allocation saves).

extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_ListLegalDocumentsFlow_ctor_Language_Legal_DocumentFormat {
struct Obj {
    Obj(void* a, unsigned int b, void* c, unsigned int d,
        unsigned char e, void* f, void* g);
};
}

// bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Language_Legal: 162 bytes.
void* bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Language_Legal(void* p1, unsigned int* p2, void* p3,
                    unsigned int* p4, unsigned char* p5,
                    void* p6, void* p7)
{
    return new (bnet_impl_Memory_s_allocator(0x178)) bnet_ListLegalDocumentsFlow_ctor_Language_Legal_DocumentFormat::Obj(
        p1, *p2, p3, *p4, *p5, p6, p7);
}
}   // namespace ns_bnet_impl_Memory_New_ListLegalDocumentsFlow_GlobalInfo_Language_Legal

// @f4 0x1426018a0
namespace ns_bnet_impl_Memory_Delete_bnet_AnonymousAuthenticationFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_AnonymousAuthenticationFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_AnonymousAuthenticationFlow

// @f4 0x1426018d0
namespace ns_bnet_impl_Memory_Delete_bnet_ExternalServiceRetrieveAccountRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_ExternalServiceRetrieveAccountRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_ExternalServiceRetrieveAccountRequest

// @f4 0x142601900
namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountExternalLinkConflictResolveFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_GameAccountExternalLinkConflictResolveFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountExternalLinkConflictResolveFlow

// @f4 0x142601930
namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountExternalLinkFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_GameAccountExternalLinkFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountExternalLinkFlow

// @f4 0x142601960
namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountGameCodeAuthenticationFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_GameAccountGameCodeAuthenticationFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountGameCodeAuthenticationFlow

// @f4 0x142601990
namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountLinkConflictResolveFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_GameAccountLinkConflictResolveFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountLinkConflictResolveFlow

// @f4 0x1426019c0
namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountLinkFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_GameAccountLinkFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_GameAccountLinkFlow

// @f4 0x1426019f0
namespace ns_bnet_impl_Memory_Delete_bnet_GameCodeAuthenticationFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_GameCodeAuthenticationFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_GameCodeAuthenticationFlow

// @f4 0x142601a20
namespace ns_bnet_impl_Memory_Delete_bnet_RetrieveExternalAccountJob {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_RetrieveExternalAccountJob(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_RetrieveExternalAccountJob

// @f4 0x142601a50
namespace ns_bnet_impl_Memory_Delete_bnet_SessionValidateRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_SessionValidateRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_SessionValidateRequest

// @f4 0x142601a80
namespace ns_bnet_impl_Memory_Deleter_bnet_AnonymousAuthenticationFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_AnonymousAuthenticationFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_AnonymousAuthenticationFlow

// @f4 0x142601ab0
namespace ns_bnet_impl_Memory_Deleter_bnet_ExternalServiceRetrieveAccountRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_ExternalServiceRetrieveAccountRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_ExternalServiceRetrieveAccountRequest

// @f4 0x142601ae0
namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkConflictResolveFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkConflictResolveFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkConflictResolveFlow

// @f4 0x142601b10
namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkFlow

// @f4 0x142601b40
namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountGameCodeAuthenticationFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_GameAccountGameCodeAuthenticationFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountGameCodeAuthenticationFlow

// @f4 0x142601b70
namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountLinkConflictResolveFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_GameAccountLinkConflictResolveFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountLinkConflictResolveFlow

// @f4 0x142601ba0
namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountLinkFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_GameAccountLinkFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_GameAccountLinkFlow

// @f4 0x142601bd0
namespace ns_bnet_impl_Memory_Deleter_bnet_GameCodeAuthenticationFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_GameCodeAuthenticationFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_GameCodeAuthenticationFlow

// @f4 0x142601c00
namespace ns_bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountJob {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountJob(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountJob

// @f4 0x142601c30
namespace ns_bnet_impl_Memory_Deleter_bnet_SessionValidateRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_SessionValidateRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_SessionValidateRequest

// @f4 0x142601c60
namespace ns_bnet_impl_Memory_New_AccountDeletionRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_AccountDeletionRequest_ctor
struct Obj_bnet_AccountDeletionRequest_ctor {
	char data[0x22668];
	Obj_bnet_AccountDeletionRequest_ctor(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_bnet_AccountDeletionRequest_ctor* bnet_impl_Memory_New_AccountDeletionRequest(void* a, void* b, void* c)
{
	return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_AccountDeletionRequest_ctor))) Obj_bnet_AccountDeletionRequest_ctor(a, b, c);
}
}   // namespace ns_bnet_impl_Memory_New_AccountDeletionRequest

// @f4 0x142601cd0
namespace ns_bnet_impl_Memory_New_AccountInfoRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // allocator hook

struct Obj_bnet_AccountInfoRequest_ctor {
	char data[0x22668];
	Obj_bnet_AccountInfoRequest_ctor(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_bnet_AccountInfoRequest_ctor* bnet_impl_Memory_New_AccountInfoRequest(void* a, void* b, void* c)
{
	return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_AccountInfoRequest_ctor))) Obj_bnet_AccountInfoRequest_ctor(a, b, c);
}
}   // namespace ns_bnet_impl_Memory_New_AccountInfoRequest

// @f4 0x142601d40
namespace ns_bnet_impl_Memory_New_AccountLinkingRequest {
class Obj_bnet_AccountLinkingRequest_ctor
{
public:
    Obj_bnet_AccountLinkingRequest_ctor(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22668];
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

Obj_bnet_AccountLinkingRequest_ctor* bnet_impl_Memory_New_AccountLinkingRequest(void* a1, void* a2, void* a3, const uint32_t& a4, void* a5)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_AccountLinkingRequest_ctor))) Obj_bnet_AccountLinkingRequest_ctor(a1, a2, a3, a4, a5);
}
}   // namespace ns_bnet_impl_Memory_New_AccountLinkingRequest

// @f4 0x142601dd0
namespace ns_bnet_impl_Memory_New_AccountQuickCreateFlow_AccountQuickCreationInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _bnet_AccountQuickCreateFlow_ctor { public: _bnet_AccountQuickCreateFlow_ctor(void*,InterfaceA*,void*,unsigned int,InterfaceB*,void*,void*); };
_bnet_AccountQuickCreateFlow_ctor* bnet_impl_Memory_New_AccountQuickCreateFlow_AccountQuickCreationInfo(void* first,ContextA* const& second,void* third,const unsigned int& fourth,ContextB* fifth,void* sixth,void* seventh) {
 return new(bnet_impl_Memory_s_allocator(0x5c8)) _bnet_AccountQuickCreateFlow_ctor(first,second,third,fourth,fifth,sixth,seventh);
}
}   // namespace ns_bnet_impl_Memory_New_AccountQuickCreateFlow_AccountQuickCreationInfo

// @f4 0x142601e90
namespace ns_bnet_impl_Memory_New_AccountUpgradeAnonymousToQuickRequest {
// src: reasoned (Bethesda.net request factory: allocates a 0x22668-byte request with the
// bnet allocation function and constructs it from the four forwarded arguments)

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);   // the Bethesda.net allocation function

namespace bnet_AccountUpgradeAnonymousToQuickRequest_ctor
{
    class Request
    {
    public:
        Request(void* apSession, void* apArg1, void* apArg2, void* apArg3);
    };
}

bnet_AccountUpgradeAnonymousToQuickRequest_ctor::Request* bnet_impl_Memory_New_AccountUpgradeAnonymousToQuickRequest(void* apSession, void* apArg1, void* apArg2, void* apArg3)
{
    return new (bnet_impl_Memory_s_allocator(0x22668)) bnet_AccountUpgradeAnonymousToQuickRequest_ctor::Request(apSession, apArg1, apArg2, apArg3);
}
}   // namespace ns_bnet_impl_Memory_New_AccountUpgradeAnonymousToQuickRequest

// @f4 0x142601f10
namespace ns_bnet_impl_Memory_New_AddFingerprintRequest {
namespace bnet { class Session; }
namespace bnet { class UgcContentListCallback; }
class Obj_bnet_AddFingerprintRequest_ctor {
public:
    Obj_bnet_AddFingerprintRequest_ctor(bnet::Session const *, char const *, bnet::UgcContentListCallback const &);
};
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// reasoned from the allocation and constructor
Obj_bnet_AddFingerprintRequest_ctor* bnet_impl_Memory_New_AddFingerprintRequest(bnet::Session const * first, char const * second, bnet::UgcContentListCallback const & third) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) Obj_bnet_AddFingerprintRequest_ctor(first, second, third);
}
}   // namespace ns_bnet_impl_Memory_New_AddFingerprintRequest

// @f4 0x142601f80
namespace ns_bnet_impl_Memory_New_AnonymousAuthenticationFlow_Network {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction bnet_impl_Memory_s_allocator;   // the library's allocation hook

struct Context_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult;
struct Handle_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult;

struct HeadA_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult { uint64_t head; };
struct InterfaceA_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult { void* p; };
struct OwnerA_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult : HeadA_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult, InterfaceA_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult {};

struct HeadB_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult { uint64_t head[2]; };
struct InterfaceB_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult { void* p; };
struct OwnerB_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult : HeadB_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult, InterfaceB_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult {};

// A library object built through the library's allocation hook.
class Instance_bnet_AnonymousAuthenticationFlow_ctor {
public:
	Instance_bnet_AnonymousAuthenticationFlow_ctor(Context_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult* context, InterfaceA_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult* a, Handle_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult* handle, int id,
		InterfaceB_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult* b, void* user0, void* user1);

	uint8_t data[0x180];
};

// Creates an instance; null when the allocation fails.
Instance_bnet_AnonymousAuthenticationFlow_ctor* bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult(Context_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult* context, OwnerA_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult* const& owner, Handle_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult* const& handle,
	const int& id, OwnerB_bnet_impl_Memory_New_AnonymousAuthenticationFlow_AccountResult* other, void* user0, void* user1)
{
	return new (bnet_impl_Memory_s_allocator(sizeof(Instance_bnet_AnonymousAuthenticationFlow_ctor))) Instance_bnet_AnonymousAuthenticationFlow_ctor(context, owner, handle, id, other, user0, user1);
}
}   // namespace ns_bnet_impl_Memory_New_AnonymousAuthenticationFlow_Network

// @f4 0x142602040
namespace ns_bnet_impl_Memory_New_CheckEmailRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_CheckEmailRequest_ctor
struct Obj_bnet_CheckEmailRequest_ctor {
	char data[0x22668];
	Obj_bnet_CheckEmailRequest_ctor(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_bnet_CheckEmailRequest_ctor* bnet_impl_Memory_New_CheckEmailRequest(void* a, void** b, void* c)
{
	return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_CheckEmailRequest_ctor))) Obj_bnet_CheckEmailRequest_ctor(a, *b, c);
}
}   // namespace ns_bnet_impl_Memory_New_CheckEmailRequest

// @f4 0x1426020b0
namespace ns_bnet_impl_Memory_New_ExternalAuthenticationFlow_GlobalInfo_Network {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct HeadA { virtual ~HeadA(); };
struct HeadB { virtual ~HeadB(); };
struct Src1 : HeadA, HeadB {};

struct TailA { virtual ~TailA(); void* pad; };
struct TailB { virtual ~TailB(); };
struct Src2 : TailA, TailB {};
struct Src2_x : TailA {};

struct Obj_bnet_ExternalAuthenticationFlow_ctor_bool {
    char data[0x5b8];
    Obj_bnet_ExternalAuthenticationFlow_ctor_bool(void* a, HeadB* b, void* c, uint8_t d, uint32_t e, TailB* f, void* g, void* h);
    static void* operator new(size_t, void* p) { return p; }
};

Obj_bnet_ExternalAuthenticationFlow_ctor_bool* bnet_impl_Memory_New_ExternalAuthenticationFlow_GlobalInfo_Network(void* a, Src1** b, void* c, uint8_t* d, uint32_t* e, Src2* f, void* g, void* h)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_ExternalAuthenticationFlow_ctor_bool))) Obj_bnet_ExternalAuthenticationFlow_ctor_bool(a, *b, c, *d, *e, f, g, h);
}
}   // namespace ns_bnet_impl_Memory_New_ExternalAuthenticationFlow_GlobalInfo_Network

// @f4 0x142602180
namespace ns_bnet_impl_Memory_New_ExternalAuthenticationFlow_Network_ExternalAuthInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _bnet_ExternalAuthenticationFlow_ctor { public: _bnet_ExternalAuthenticationFlow_ctor(void*,InterfaceA*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_bnet_ExternalAuthenticationFlow_ctor* bnet_impl_Memory_New_ExternalAuthenticationFlow_ExternalAuthInfo_AccountResult(void* first,ContextA* const& second,void* third,void* fourth,const unsigned int& fifth,ContextB* sixth,void* seventh,void* eighth) {
 return new(bnet_impl_Memory_s_allocator(0x5b8)) _bnet_ExternalAuthenticationFlow_ctor(first,second,third,fourth,fifth,sixth,seventh,eighth);
}
}   // namespace ns_bnet_impl_Memory_New_ExternalAuthenticationFlow_Network_ExternalAuthInfo

// @f4 0x142602250
namespace ns_bnet_impl_Memory_New_ExternalAuthenticationFlow_GlobalInfo_Network_2 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct HeadA { virtual ~HeadA(); };
struct HeadB { virtual ~HeadB(); };
struct Src1 : HeadA, HeadB {};

struct TailA { virtual ~TailA(); void* pad; };
struct TailB { virtual ~TailB(); };
struct Src2 : TailA, TailB {};
struct Src2_x : TailA {};

struct Obj_bnet_ExternalAuthenticationFlow_ctor_bool {
    char data[0x5b8];
    Obj_bnet_ExternalAuthenticationFlow_ctor_bool(void* a, HeadB* b, void* c, uint8_t d, uint32_t e, TailB* f, void* g, void* h);
    static void* operator new(size_t, void* p) { return p; }
};

Obj_bnet_ExternalAuthenticationFlow_ctor_bool* bnet_impl_Memory_New_ExternalAuthenticationFlow_GlobalInfo_Network_2(void* a, Src1** b, void* c, uint8_t* d, uint32_t* e, Src2* f, void* g, void* h)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_ExternalAuthenticationFlow_ctor_bool))) Obj_bnet_ExternalAuthenticationFlow_ctor_bool(a, *b, c, *d, *e, f, g, h);
}
}   // namespace ns_bnet_impl_Memory_New_ExternalAuthenticationFlow_GlobalInfo_Network_2

// @f4 0x142602320
namespace ns_bnet_impl_Memory_New_ExternalServiceRetrieveAccountRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct Payload { unsigned __int64 low,high; };
class _bnet_ExternalServiceRetrieveAccountRequest_ctor { public: _bnet_ExternalServiceRetrieveAccountRequest_ctor(void*,void*,unsigned int,Payload,void*); };
_bnet_ExternalServiceRetrieveAccountRequest_ctor* bnet_impl_Memory_New_ExternalServiceRetrieveAccountRequest(void* first,void* const& second,const unsigned int& third,const Payload& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_ExternalServiceRetrieveAccountRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_ExternalServiceRetrieveAccountRequest

// @f4 0x1426023b0
namespace ns_bnet_impl_Memory_New_GameAccountExternalAuthenticationFlow_ExternalAuthInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _bnet_GameAccountExternalAuthenticationFlow_ctor { public: _bnet_GameAccountExternalAuthenticationFlow_ctor(void*,InterfaceA*,void*,unsigned int,InterfaceB*,void*,void*); };
_bnet_GameAccountExternalAuthenticationFlow_ctor* bnet_impl_Memory_New_GameAccountExternalAuthenticationFlow_ExternalAuthInfo(void* first,ContextA* const& second,void* third,const unsigned int& fourth,ContextB* fifth,void* sixth,void* seventh) {
 return new(bnet_impl_Memory_s_allocator(0x5b0)) _bnet_GameAccountExternalAuthenticationFlow_ctor(first,second,third,fourth,fifth,sixth,seventh);
}
}   // namespace ns_bnet_impl_Memory_New_GameAccountExternalAuthenticationFlow_ExternalAuthInfo

// @f4 0x142602470
namespace ns_bnet_impl_Memory_New_GameAccountExternalLinkConflictResolveFlow_Network {
extern "C" {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn bnet_impl_Memory_s_allocator;
}

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_GameAccountExternalLinkConflictResolveFlow_ctor {
// bnet::GameAccountExternalLinkFlow  // src: PDB 1.10.155
struct GameAccountExternalLinkFlow {
    char storage[0x180];
    GameAccountExternalLinkFlow(void* globalInfo, void* provider, void* user,
                                void* authInfo, int platform, void* network,
                                void* completion, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::GameAccountExternalLinkFlow, ...>  // src: PDB 1.10.155
void* bnet_impl_Memory_New_GameAccountExternalLinkConflictResolveFlow_AccountResult(void* globalInfo, void** providerRef, void* user,
                    void* authInfo, int* platformRef, void* network,
                    void* completion, void* callback)
{
    void* provider = nullptr;
    void* memory;
    memory = (void*)bnet_impl_Memory_s_allocator(0x180);
    return new (memory) bnet_GameAccountExternalLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow(
        globalInfo,
        *providerRef != nullptr ? (char*)*providerRef + 8 : provider,
        user, authInfo, *platformRef,
        network != nullptr ? (char*)network + 0x10 : provider,
        completion, callback);
}
}   // namespace ns_bnet_impl_Memory_New_GameAccountExternalLinkConflictResolveFlow_Network

// @f4 0x142602540
namespace ns_bnet_impl_Memory_New_GameAccountExternalLinkFlow_ExternalAuthInfo {
extern "C" {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn bnet_impl_Memory_s_allocator;
}

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_GameAccountExternalLinkFlow_ctor {
// bnet::GameAccountExternalLinkFlow  // src: PDB 1.10.155
struct GameAccountExternalLinkFlow {
    char storage[0x180];
    GameAccountExternalLinkFlow(void* globalInfo, void* provider, void* user,
                                void* authInfo, int platform, void* network,
                                void* completion, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::GameAccountExternalLinkFlow, ...>  // src: PDB 1.10.155
void* bnet_impl_Memory_New_GameAccountExternalLinkFlow_ExternalAuthInfo(void* globalInfo, void** providerRef, void* user,
                    void* authInfo, int* platformRef, void* network,
                    void* completion, void* callback)
{
    void* provider = nullptr;
    void* memory;
    memory = (void*)bnet_impl_Memory_s_allocator(0x180);
    return new (memory) bnet_GameAccountExternalLinkFlow_ctor::GameAccountExternalLinkFlow(
        globalInfo,
        *providerRef != nullptr ? (char*)*providerRef + 8 : provider,
        user, authInfo, *platformRef,
        network != nullptr ? (char*)network + 0x10 : provider,
        completion, callback);
}
}   // namespace ns_bnet_impl_Memory_New_GameAccountExternalLinkFlow_ExternalAuthInfo

// @f4 0x142602610
namespace ns_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_Network {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction bnet_impl_Memory_s_allocator;   // the library's allocation hook

struct Context_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult;
struct Handle_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult;

struct HeadA_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult { uint64_t head; };
struct InterfaceA_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult { void* p; };
struct OwnerA_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult : HeadA_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult, InterfaceA_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult {};

struct HeadB_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult { uint64_t head[2]; };
struct InterfaceB_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult { void* p; };
struct OwnerB_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult : HeadB_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult, InterfaceB_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult {};

// A library object built through the library's allocation hook.
class Instance_bnet_GameAccountGameCodeAuthenticationFlow_ctor {
public:
	Instance_bnet_GameAccountGameCodeAuthenticationFlow_ctor(Context_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult* context, InterfaceA_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult* a, Handle_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult* handle, int id,
		InterfaceB_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult* b, void* user0, void* user1);

	uint8_t data[0x180];
};

// Creates an instance; null when the allocation fails.
Instance_bnet_GameAccountGameCodeAuthenticationFlow_ctor* bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult(Context_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult* context, OwnerA_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult* const& owner, Handle_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult* const& handle,
	const int& id, OwnerB_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_AccountResult* other, void* user0, void* user1)
{
	return new (bnet_impl_Memory_s_allocator(sizeof(Instance_bnet_GameAccountGameCodeAuthenticationFlow_ctor))) Instance_bnet_GameAccountGameCodeAuthenticationFlow_ctor(context, owner, handle, id, other, user0, user1);
}
}   // namespace ns_bnet_impl_Memory_New_GameAccountGameCodeAuthenticationFlow_Network

// @f4 0x1426026d0
namespace ns_bnet_impl_Memory_New_GameAccountLinkConflictResolveFlow_Network {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// src: reasoned from f4blk_o2 staging obj (sibling 0x142602e50)
namespace bnet_GameAccountLinkConflictResolveFlow_ctor {
struct Obj {
    Obj(void* a1, void* p2, void* p3, void* p4, unsigned int p5, void* p6, void* p7, void* p8);
};
}

void* bnet_impl_Memory_New_GameAccountLinkConflictResolveFlow_AccountResult(void* a1, void** a2, void* a3, void* a4,
                    unsigned int* a5, void* a6, void* a7, void* a8)
{
    return new (bnet_impl_Memory_s_allocator(0x180)) bnet_GameAccountLinkConflictResolveFlow_ctor::Obj(
        a1,
        *a2 ? (char*)*a2 + 8 : 0,
        a3,
        a4,
        *a5,
        a6 ? (char*)a6 + 0x10 : 0,
        a7,
        a8);
}
}   // namespace ns_bnet_impl_Memory_New_GameAccountLinkConflictResolveFlow_Network

// @f4 0x1426027a0
namespace ns_bnet_impl_Memory_New_GameAccountLinkFlow_AuthScheme {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _bnet_GameAccountLinkFlow_ctor { public: _bnet_GameAccountLinkFlow_ctor(void*,InterfaceA*,void*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_bnet_GameAccountLinkFlow_ctor* bnet_impl_Memory_New_GameAccountLinkFlow_AuthScheme(void* first,ContextA* const& second,void* third,void* fourth,void* const& fifth,const unsigned int& sixth,ContextB* seventh,void* eighth,void* ninth) {
 return new(bnet_impl_Memory_s_allocator(0x180)) _bnet_GameAccountLinkFlow_ctor(first,second,third,fourth,fifth,sixth,seventh,eighth,ninth);
}
}   // namespace ns_bnet_impl_Memory_New_GameAccountLinkFlow_AuthScheme

// @f4 0x142602880
namespace ns_bnet_impl_Memory_New_GameAccountUserCredentialsAuthenticationFlow_Network {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _bnet_GameAccountUserCredentialsAuthenticationFlow_ctor { public: _bnet_GameAccountUserCredentialsAuthenticationFlow_ctor(void*,InterfaceA*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_bnet_GameAccountUserCredentialsAuthenticationFlow_ctor* bnet_impl_Memory_New_GameAccountUserCredentialsAuthenticationFlow_AccountResult(void* first,ContextA* const& second,void* const& third,void* const& fourth,const unsigned int& fifth,ContextB* sixth,void* seventh,void* eighth) {
 return new(bnet_impl_Memory_s_allocator(0x180)) _bnet_GameAccountUserCredentialsAuthenticationFlow_ctor(first,second,third,fourth,fifth,sixth,seventh,eighth);
}
}   // namespace ns_bnet_impl_Memory_New_GameAccountUserCredentialsAuthenticationFlow_Network

// @f4 0x142602950
namespace ns_bnet_impl_Memory_New_GameCodeAuthenticationFlow_Network {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction bnet_impl_Memory_s_allocator;   // the library's allocation hook

struct Context_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult;
struct Handle_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult;

struct HeadA_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult { uint64_t head; };
struct InterfaceA_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult { void* p; };
struct OwnerA_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult : HeadA_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult, InterfaceA_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult {};

struct HeadB_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult { uint64_t head[2]; };
struct InterfaceB_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult { void* p; };
struct OwnerB_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult : HeadB_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult, InterfaceB_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult {};

// A library object built through the library's allocation hook.
class Instance_bnet_GameCodeAuthenticationFlow_ctor {
public:
	Instance_bnet_GameCodeAuthenticationFlow_ctor(Context_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult* context, InterfaceA_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult* a, Handle_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult* handle, int id,
		InterfaceB_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult* b, void* user0, void* user1);

	uint8_t data[0x180];
};

// Creates an instance; null when the allocation fails.
Instance_bnet_GameCodeAuthenticationFlow_ctor* bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult(Context_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult* context, OwnerA_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult* const& owner, Handle_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult* const& handle,
	const int& id, OwnerB_bnet_impl_Memory_New_GameCodeAuthenticationFlow_AccountResult* other, void* user0, void* user1)
{
	return new (bnet_impl_Memory_s_allocator(sizeof(Instance_bnet_GameCodeAuthenticationFlow_ctor))) Instance_bnet_GameCodeAuthenticationFlow_ctor(context, owner, handle, id, other, user0, user1);
}
}   // namespace ns_bnet_impl_Memory_New_GameCodeAuthenticationFlow_Network

// @f4 0x142602a10
namespace ns_bnet_impl_Memory_New_IsAccountLinkableRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _bnet_IsAccountLinkableRequest_ctor { public: _bnet_IsAccountLinkableRequest_ctor(void*,void*,int,int,void*); };
_bnet_IsAccountLinkableRequest_ctor* bnet_impl_Memory_New_IsAccountLinkableRequest(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_IsAccountLinkableRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_IsAccountLinkableRequest

// @f4 0x142602aa0
namespace ns_bnet_impl_Memory_New_NewGameSessionFlow_OnOperationCompleted {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_NewGameSessionFlow_ctor { public: _bnet_NewGameSessionFlow_ctor(void*,void*,void*,void*); };
_bnet_NewGameSessionFlow_ctor* bnet_impl_Memory_New_NewGameSessionFlow_OnOperationCompleted(void* first,void* const& second,void* third,void* fourth) {
 return new(bnet_impl_Memory_s_allocator(0x168)) _bnet_NewGameSessionFlow_ctor(first,second,third,fourth);
}
}   // namespace ns_bnet_impl_Memory_New_NewGameSessionFlow_OnOperationCompleted

// @f4 0x142602b20
namespace ns_bnet_impl_Memory_New_RecoverPasswordRequest {
namespace bnet { class RecoverPasswordRequest {
public:
    RecoverPasswordRequest(char const *, char const *, char const *);
}; }
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and RecoverPasswordRequest constructor
bnet::RecoverPasswordRequest* CreateRecoverPasswordRequest(char const * first, char const * const& second, char const * third) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) bnet::RecoverPasswordRequest(first, second, third);
}
}   // namespace ns_bnet_impl_Memory_New_RecoverPasswordRequest

// @f4 0x142602b90
namespace ns_bnet_impl_Memory_New_RecoverUsernameRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_RecoverUsernameRequest_ctor
struct Obj_bnet_RecoverUsernameRequest_ctor {
	char data[0x22668];
	Obj_bnet_RecoverUsernameRequest_ctor(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_bnet_RecoverUsernameRequest_ctor* bnet_impl_Memory_New_RecoverUsernameRequest(void* a, void** b, void* c)
{
	return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_RecoverUsernameRequest_ctor))) Obj_bnet_RecoverUsernameRequest_ctor(a, *b, c);
}
}   // namespace ns_bnet_impl_Memory_New_RecoverUsernameRequest

// @f4 0x142602c00
namespace ns_bnet_impl_Memory_New_ResendVerificationRequest {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    class Session;
    class ResendVerificationCallback;

    // src: symbol map (bnet::ResendVerificationRequest constructor)
    class ResendVerificationRequest
    {
    public:
        ResendVerificationRequest(const Session* apSession, const char* apEmail, const ResendVerificationCallback& arCallback);

        char data[0x22668];
    };
}

// src: reasoned name, twin of CreateRecoverPasswordRequest (0x142602b20): allocates a Bethesda.net
// "resend verification e-mail" request through the bnet allocation hook.
bnet::ResendVerificationRequest* CreateResendVerificationRequest(const bnet::Session* apSession, const char* const& arEmail,
    const bnet::ResendVerificationCallback& arCallback)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet::ResendVerificationRequest)))
        bnet::ResendVerificationRequest(apSession, arEmail, arCallback);
}
}   // namespace ns_bnet_impl_Memory_New_ResendVerificationRequest

// @f4 0x142602c70
namespace ns_bnet_impl_Memory_New_RetrieveExternalAccountJob_ExternalAccountInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

class Obj_bnet_RetrieveExternalAccountJob_ctor
{
public:
    Obj_bnet_RetrieveExternalAccountJob_ctor(void* a, void* b, void* c, void* d);
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) throw() {}
    char pad[0x1c0];
};

Obj_bnet_RetrieveExternalAccountJob_ctor* bnet_impl_Memory_New_RetrieveExternalAccountJob_ExternalAccountInfo(void* a, void* b, void* c, void* d)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_RetrieveExternalAccountJob_ctor))) Obj_bnet_RetrieveExternalAccountJob_ctor(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_RetrieveExternalAccountJob_ExternalAccountInfo

// @f4 0x142602cf0
namespace ns_bnet_impl_Memory_New_SessionAnonymousCreateFlow_Network {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _bnet_SessionAnonymousCreateFlow_ctor { public: _bnet_SessionAnonymousCreateFlow_ctor(void*,InterfaceA*,InterfaceB*,void*,void*); };
_bnet_SessionAnonymousCreateFlow_ctor* bnet_impl_Memory_New_SessionAnonymousCreateFlow_AccountResult(void* first,ContextA* const& second,ContextB* third,void* fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x180)) _bnet_SessionAnonymousCreateFlow_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_SessionAnonymousCreateFlow_Network

// @f4 0x142602d90
namespace ns_bnet_impl_Memory_New_SessionQuickCreateFlow_AccountQuickCreationInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _bnet_SessionQuickCreateFlow_ctor { public: _bnet_SessionQuickCreateFlow_ctor(void*,InterfaceA*,void*,unsigned int,InterfaceB*,void*,void*); };
_bnet_SessionQuickCreateFlow_ctor* bnet_impl_Memory_New_SessionQuickCreateFlow_AccountQuickCreationInfo(void* first,ContextA* const& second,void* third,const unsigned int& fourth,ContextB* fifth,void* sixth,void* seventh) {
 return new(bnet_impl_Memory_s_allocator(0x180)) _bnet_SessionQuickCreateFlow_ctor(first,second,third,fourth,fifth,sixth,seventh);
}
}   // namespace ns_bnet_impl_Memory_New_SessionQuickCreateFlow_AccountQuickCreationInfo

// @f4 0x142602e50
namespace ns_bnet_impl_Memory_New_SessionResumeFlow_Network {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// src: reasoned from f4blk_o2 staging obj
namespace bnet_SessionResumeFlow_ctor {
struct Obj {
    Obj(void* a1, void* p2, void* p3, unsigned int v4, void* p5, void* a6, void* a7);
};
}

void* bnet_impl_Memory_New_SessionResumeFlow_AccountResult(void* a1, void** a2, void** a3, unsigned int* a4, void* a5, void* a6, void* a7)
{
    return new (bnet_impl_Memory_s_allocator(0x180)) bnet_SessionResumeFlow_ctor::Obj(
        a1,
        *a2 ? (char*)*a2 + 8 : 0,
        *a3,
        *a4,
        a5 ? (char*)a5 + 0x10 : 0,
        a6,
        a7);
}
}   // namespace ns_bnet_impl_Memory_New_SessionResumeFlow_Network

// @f4 0x142602f10
namespace ns_bnet_impl_Memory_New_SessionValidateRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _bnet_SessionValidateRequest_ctor { public: _bnet_SessionValidateRequest_ctor(void*,void*,void*); };
_bnet_SessionValidateRequest_ctor* bnet_impl_Memory_New_SessionValidateRequest(void* const& first,void* second,void* third) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_SessionValidateRequest_ctor(first,second,third);
}
}   // namespace ns_bnet_impl_Memory_New_SessionValidateRequest

// @f4 0x142602f80
namespace ns_bnet_impl_Memory_New_TwitchAccountInfoRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_TwitchAccountInfoRequest_ctor
struct Obj_bnet_TwitchAccountInfoRequest_ctor {
	char data[0x22668];
	Obj_bnet_TwitchAccountInfoRequest_ctor(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_bnet_TwitchAccountInfoRequest_ctor* bnet_impl_Memory_New_TwitchAccountInfoRequest(void* a, void* b, void* c)
{
	return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_TwitchAccountInfoRequest_ctor))) Obj_bnet_TwitchAccountInfoRequest_ctor(a, b, c);
}
}   // namespace ns_bnet_impl_Memory_New_TwitchAccountInfoRequest

// @f4 0x142602ff0
namespace ns_bnet_impl_Memory_New_UnlinkAccountFlow_AuthScheme {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

class Object_bnet_UnlinkAccountFlow_ctor
{
public:
    Object_bnet_UnlinkAccountFlow_ctor(void* a, void* b, void* c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x170];
};

Object_bnet_UnlinkAccountFlow_ctor* bnet_impl_Memory_New_UnlinkAccountFlow_AuthScheme(void* a, void* b, void* c, void** d, void* e, void* f)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_UnlinkAccountFlow_ctor))) Object_bnet_UnlinkAccountFlow_ctor(a, b, c, *d, e, f);
}
}   // namespace ns_bnet_impl_Memory_New_UnlinkAccountFlow_AuthScheme

// @f4 0x142603090
namespace ns_bnet_impl_Memory_New_SecretQuestion {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_UnlinkAccountFlow_ctor_SecretQuestion { public: _bnet_UnlinkAccountFlow_ctor_SecretQuestion(void*,void*,void*,unsigned int,void*,void*,void*); };
_bnet_UnlinkAccountFlow_ctor_SecretQuestion* bnet_impl_Memory_New_SecretQuestion(void* first,void* second,void* third,const unsigned int& fourth,void* const& fifth,void* sixth,void* seventh) {
 return new(bnet_impl_Memory_s_allocator(0x170)) _bnet_UnlinkAccountFlow_ctor_SecretQuestion(first,second,third,fourth,fifth,sixth,seventh);
}
}   // namespace ns_bnet_impl_Memory_New_SecretQuestion

// @f4 0x142603140
namespace ns_bnet_impl_Memory_New_UserCredentialsAuthenticationFlow_Network {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _bnet_UserCredentialsAuthenticationFlow_ctor { public: _bnet_UserCredentialsAuthenticationFlow_ctor(void*,InterfaceA*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_bnet_UserCredentialsAuthenticationFlow_ctor* bnet_impl_Memory_New_UserCredentialsAuthenticationFlow_AccountResult(void* first,ContextA* const& second,void* const& third,void* const& fourth,const unsigned int& fifth,ContextB* sixth,void* seventh,void* eighth) {
 return new(bnet_impl_Memory_s_allocator(0x180)) _bnet_UserCredentialsAuthenticationFlow_ctor(first,second,third,fourth,fifth,sixth,seventh,eighth);
}
}   // namespace ns_bnet_impl_Memory_New_UserCredentialsAuthenticationFlow_Network

// @f4 0x142603210
namespace ns_bnet_impl_Memory_New_UsernameValidationRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // allocator hook

// stand-in for the class constructed by bnet_UsernameValidationRequest_ctor
struct Obj_bnet_UsernameValidationRequest_ctor {
	char data[0x22668];
	Obj_bnet_UsernameValidationRequest_ctor(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_bnet_UsernameValidationRequest_ctor* bnet_impl_Memory_New_UsernameValidationRequest(void* a, void** b, void* c)
{
	return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_UsernameValidationRequest_ctor))) Obj_bnet_UsernameValidationRequest_ctor(a, *b, c);
}
}   // namespace ns_bnet_impl_Memory_New_UsernameValidationRequest

// @f4 0x142603280
namespace ns_bnet_impl_Memory_New_VerifyFingerprintRequest_GlobalInfo_User {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
void operator delete(void*, void*) {}

namespace bnet_VerifyFingerprintRequest_ctor {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }


    RequestObject(void* context, void* endpoint, void* firstHandle, void* secondHandle, void* userData);
};
}

bnet_VerifyFingerprintRequest_ctor::RequestObject* bnet_impl_Memory_New_VerifyFingerprintRequest_GlobalInfo_User(
    void* context,
    void* endpoint,
    void* const* firstHandle,
    void* const* secondHandle,
    void* userData) {
    void* memory = bnet_impl_Memory_s_allocator(sizeof(bnet_VerifyFingerprintRequest_ctor::RequestObject));
    return new (memory) bnet_VerifyFingerprintRequest_ctor::RequestObject(context, endpoint, *firstHandle, *secondHandle, userData);
}
}   // namespace ns_bnet_impl_Memory_New_VerifyFingerprintRequest_GlobalInfo_User

// @f4 0x142603310
namespace ns_bnet_impl_Memory_New_VerifyFingerprintRequest_GlobalInfo_User_2 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_VerifyFingerprintRequest_ctor_2 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// bnet_impl_Memory_New_VerifyFingerprintRequest_GlobalInfo_User_2: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* bnet_impl_Memory_New_VerifyFingerprintRequest_GlobalInfo_User_2(void* a, void* b, void** c, void* d)
{
    return new (bnet_impl_Memory_s_allocator(0x22668)) bnet_VerifyFingerprintRequest_ctor_2::Obj(a, b, *c, d);
}
}   // namespace ns_bnet_impl_Memory_New_VerifyFingerprintRequest_GlobalInfo_User_2

// @f4 0x142603390
namespace ns_bnet_impl_Memory_New_VerifyLinkRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

class Object_bnet_VerifyLinkRequest_ctor
{
public:
    Object_bnet_VerifyLinkRequest_ctor(void* a, void* b, void* c, void* d);

    char data[0x22670];
};

Object_bnet_VerifyLinkRequest_ctor* bnet_impl_Memory_New_VerifyLinkRequest(void* a, void* b, void* c, void* d)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_VerifyLinkRequest_ctor))) Object_bnet_VerifyLinkRequest_ctor(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_VerifyLinkRequest

// @f4 0x142606000
namespace ns_bnet_impl_Memory_New_ConsumeRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_Entitlements_ConsumeRequest_ctor { public: _bnet_Entitlements_ConsumeRequest_ctor(void*,void*,unsigned int,void*,void*); };
_bnet_Entitlements_ConsumeRequest_ctor* bnet_impl_Memory_New_ConsumeRequest(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_Entitlements_ConsumeRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_ConsumeRequest

// @f4 0x142606090
namespace ns_bnet_impl_Memory_New_ListRequest {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction bnet_impl_Memory_s_allocator;   // the library's allocation hook

struct Context_bnet_impl_Memory_New_ListRequest;
struct Settings_bnet_impl_Memory_New_ListRequest;
struct Listener_bnet_impl_Memory_New_ListRequest;

// A large object of the library, built through the library's allocation hooks.
class Instance_bnet_Entitlements_ListRequest_ctor {
public:
    Instance_bnet_Entitlements_ListRequest_ctor(Context_bnet_impl_Memory_New_ListRequest* context, Settings_bnet_impl_Memory_New_ListRequest* settings, int id, Listener_bnet_impl_Memory_New_ListRequest* listener);

    uint8_t data[0x22668];
};

// Creates an instance; null when the allocation fails.
Instance_bnet_Entitlements_ListRequest_ctor* bnet_impl_Memory_New_ListRequest(Context_bnet_impl_Memory_New_ListRequest* context, Settings_bnet_impl_Memory_New_ListRequest* settings, const int& id, Listener_bnet_impl_Memory_New_ListRequest* listener)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Instance_bnet_Entitlements_ListRequest_ctor))) Instance_bnet_Entitlements_ListRequest_ctor(context, settings, id, listener);
}
}   // namespace ns_bnet_impl_Memory_New_ListRequest

// @f4 0x142606110
namespace ns_bnet_impl_Memory_New_SearchRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

class Object_bnet_Entitlements_SearchRequest_ctor
{
public:
    Object_bnet_Entitlements_SearchRequest_ctor(void* a, void* b, void* c, void* d);

    char data[0x22668];
};

Object_bnet_Entitlements_SearchRequest_ctor* bnet_impl_Memory_New_SearchRequest(void* a, void* b, void* c, void* d)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_Entitlements_SearchRequest_ctor))) Object_bnet_Entitlements_SearchRequest_ctor(a, b, c, d);
}
}   // namespace ns_bnet_impl_Memory_New_SearchRequest

// @f4 0x142606c80
namespace ns_bnet_impl_Memory_New_EventLog_LogEventRequest_GlobalInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet { namespace EventLog {
struct EventTime {
    int64_t ticks;
};

struct bnet_EventLog_LogEventRequest_ctor_ {
    bnet_EventLog_LogEventRequest_ctor_(const void* context, uint64_t productId, const char* path,
                                 uint64_t eventType, uint64_t reason, EventTime timestamp,
                                 const char* persistentUuid, const char* buid, const void* callback);
};
} }

// src: REASONED Allocates and constructs bnet::EventLog::LogEventRequest.
bnet::EventLog::bnet_EventLog_LogEventRequest_ctor_* CreateLogEventRequest(
    const void* context, const uint64_t& productId, const char* const& path,
    const uint64_t& eventType, const uint64_t& reason, const bnet::EventLog::EventTime& timestamp,
    const char* const& persistentUuid, const char* const& buid, const void* callback)
{
    return new (bnet_impl_Memory_s_allocator(0x23628)) bnet::EventLog::bnet_EventLog_LogEventRequest_ctor_(
        context, productId, path, eventType, reason, timestamp, persistentUuid, buid, callback);
}
}   // namespace ns_bnet_impl_Memory_New_EventLog_LogEventRequest_GlobalInfo

// @f4 0x142608680
namespace ns_bnet_impl_Memory_Delete_lambda_761a9567 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_761a9567(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_761a9567

// @f4 0x1426086b0
namespace ns_bnet_impl_Memory_Delete_lambda_b03e91aa {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_b03e91aa(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_b03e91aa

// @f4 0x1426086e0
namespace ns_bnet_impl_Memory_Delete_lambda_cb01a838 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_cb01a838(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_cb01a838

// @f4 0x142608710
namespace ns_bnet_impl_Memory_Deleter_lambda_761a9567 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_761a9567(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_761a9567

// @f4 0x142608740
namespace ns_bnet_impl_Memory_Deleter_lambda_b03e91aa {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_b03e91aa(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_b03e91aa

// @f4 0x142608770
namespace ns_bnet_impl_Memory_Deleter_lambda_cb01a838 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_cb01a838(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_cb01a838

// @f4 0x142608c20
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_15 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_761a9567[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_761a9567 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_761a9567(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_lambda_761a9567;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_761a9567* CreateHttpResponseWrapper_761a9567(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_761a9567(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_15

// @f4 0x142608c90
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_16 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_lambda_761a9567[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_lambda_761a9567; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_lambda_761a9567() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_lambda_761a9567() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_16

// @f4 0x142608d10
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_17 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable;
extern const void* bnet_CallbackWrapper_vftable_lambda_b03e91aa;

// src: reasoned names for the callback allocation and its captured response state.
namespace bnet
{
    struct CallbackStringAllocator
    {
    };

    struct CallbackResponseString
    {
        CallbackStringAllocator allocator;
        size_t length;
        char text[512];

        void Clear()
        {
            length = 0;
            text[length] = '\0';
        }
    };

    struct CallbackResponseState
    {
        void* response;
        int64_t status;
        CallbackResponseString headers;
        CallbackResponseString body;
        void* context;

        void Reset()
        {
            memset(&response, 0, sizeof(response));
            status = -1;
            headers.Clear();
            body.Clear();
        }
    };

    // src: RTTI for the response callback and its wrapper.
    struct HttpResponseCallback
    {
        const void* vtable;
        void* target;
        bool ownsTarget;

        HttpResponseCallback(const HttpResponseCallback& callback)
            : vtable(&bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), target(callback.target), ownsTarget(callback.ownsTarget)
        {
        }
    };

    struct HttpResponseCallbackWrapper : HttpResponseCallback
    {
        CallbackResponseState responseState;

        static void* operator new(size_t size) throw()
        {
            return bnet_impl_Memory_s_allocator(size);
        }

        explicit HttpResponseCallbackWrapper(const HttpResponseCallback& callback)
            : HttpResponseCallback(callback)
        {
            responseState.Reset();
            vtable = &bnet_CallbackWrapper_vftable_lambda_b03e91aa;
        }
    };
}

// src: reasoned name for an allocating callback copy.
bnet::HttpResponseCallback* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_7(const bnet::HttpResponseCallback* callback)
{
    return new bnet::HttpResponseCallbackWrapper(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_17

// @f4 0x142608d80
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_18 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_lambda_b03e91aa[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_lambda_b03e91aa; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_8() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_8() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_18

// @f4 0x142608e00
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_19 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_cb01a838[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_cb01a838 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return bnet_impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_cb01a838(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = bnet_CallbackWrapper_vftable_lambda_cb01a838;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_cb01a838* CreateHttpResponseWrapper_cb01a838(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_cb01a838(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_19

// @f4 0x142608e70
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_20 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate bnet_impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* bnet_CallbackWrapper_vftable_lambda_cb01a838[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = bnet_CallbackWrapper_vftable_lambda_cb01a838; }

    ResponseCallbackWrapper* bnet_impl_Memory_New_lambda_cb01a838() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::bnet_impl_Memory_New_lambda_cb01a838() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_20

// @f4 0x142608ef0
namespace ns_bnet_impl_Memory_New_CollectErrorRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_EventLog_CollectErrorRequest_ctor { public: _bnet_EventLog_CollectErrorRequest_ctor(void*,void*,void*,void*,void*); };
_bnet_EventLog_CollectErrorRequest_ctor* bnet_impl_Memory_New_CollectErrorRequest(void* first,void* const& second,void* const& third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x23628)) _bnet_EventLog_CollectErrorRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_CollectErrorRequest

// @f4 0x142608f80
namespace ns_bnet_impl_Memory_New_CollectLogBatchRequest {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);
namespace bnet_EventLog_CollectLogBatchRequest_ctor {
struct Stack16 { __m128 m; };
struct Obj { Obj(void* a1, void* a2, void* a3, unsigned int a4, bnet_EventLog_CollectLogBatchRequest_ctor::Stack16* s, void* a6); };
}
// bnet_impl_Memory_New_CollectLogBatchRequest: allocate a 0x23628-byte object, copy a 16-byte stack record, construct in place. src: reasoned
void* bnet_impl_Memory_New_CollectLogBatchRequest(void* a1, void** a2, void** a3, unsigned int* a4, void const* a5, void* a6)
{
    bnet_EventLog_CollectLogBatchRequest_ctor::Stack16 s;
    return new (bnet_impl_Memory_s_allocator(0x23628)) bnet_EventLog_CollectLogBatchRequest_ctor::Obj(
        a1, *a2, *a3, *a4, (memcpy(&s, a5, 16), &s), a6);
}
}   // namespace ns_bnet_impl_Memory_New_CollectLogBatchRequest

// @f4 0x142609020
namespace ns_bnet_impl_Memory_New_CollectLogRequest {
extern "C" { extern void* const bnet_impl_Memory_s_allocator; }
namespace bnet_EventLog_CollectLogRequest_ctor_uint64 {
struct Obj { Obj(void*, void*, void*, void*, unsigned, void*, void*, void*); };
}
void* bnet_impl_Memory_New_CollectLogRequest(void* a1, void* a2, void* a3, void* a4,
                    void* a5, void* a6, void* a7, void* a8)
{
    void* mem = ((void* (*)(unsigned long long))bnet_impl_Memory_s_allocator)(0x23628);
    return ::new (mem) bnet_EventLog_CollectLogRequest_ctor_uint64::Obj(a1, *(void**)a2, *(void**)a3, *(void**)a4,
            *(unsigned*)a5, *(void**)a6, *(void**)a7, a8);
}
}   // namespace ns_bnet_impl_Memory_New_CollectLogRequest

// @f4 0x142609100
namespace ns_bnet_impl_Memory_PlacementDelete_HttpHeader {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// A begin/end/capacity buffer.
struct Buffer
{
    void* begin;
    void* end;
    void* capacityEnd;

    void Release()
    {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

// Two buffers, at 0x00 and 0x80.
struct BufferPair
{
    Buffer first;
    uint8_t unk18[0x68];
    Buffer second;  // 0x80
};

// Frees both buffers.
void bnet_impl_Memory_PlacementDelete_HttpHeader(BufferPair* pair)
{
    if (pair) {
        pair->second.Release();
        pair->first.Release();
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_HttpHeader

// @f4 0x1426091b0
namespace ns_bnet_impl_Memory_PlacementNew_HttpHeader {
void* operator new(size_t, void* p) throw() { return p; }
void operator delete(void*, void*) throw();

namespace bnet {

struct FixedStringW48
{
    uint64_t data[16];

    FixedStringW48(FixedStringW48&& source);
    ~FixedStringW48();
};

struct FixedStringW4048
{
    uint64_t data[16];

    FixedStringW4048(FixedStringW4048&& source);
    ~FixedStringW4048();
};

}

struct FieldA
{
    bnet::FixedStringW48 str;

    FieldA(FieldA&& source)
        : str(static_cast<bnet::FixedStringW48&&>(source.str))
    {
    }
};

struct FieldB
{
    bnet::FixedStringW4048 str;

    FieldB(FieldB&& source)
        : str(static_cast<bnet::FixedStringW4048&&>(source.str))
    {
    }
};

struct Object
{
    FieldA fieldA;
    FieldB fieldB;

    Object(Object&& source)
        : fieldA(static_cast<FieldA&&>(source.fieldA)),
          fieldB(static_cast<FieldB&&>(source.fieldB))
    {
    }
};

// src: PDB 1.10.155 bnet::_impl::Memory::PlacementNew<bnet::HttpHeader<...>, bnet::HttpHeader<...>>
Object* bnet_impl_Memory_PlacementNew_HttpHeader(Object* destination, Object* source)
{
    return new (destination) Object(static_cast<Object&&>(*source));
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_HttpHeader

// @f4 0x142610e40
namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Wallet_BalanceRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_VCCS_Wallet_BalanceRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Wallet_BalanceRequest

// @f4 0x142610e70
namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Wallet_PurchaseRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_VCCS_Wallet_PurchaseRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Wallet_PurchaseRequest

// @f4 0x142610ea0
namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_BalanceRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_BalanceRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_BalanceRequest

// @f4 0x142610ed0
namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseRequest

// @f4 0x142610f00
namespace ns_bnet_impl_Memory_New_BalanceRequest_Balance {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_VCCS_Wallet_BalanceRequest_ctor_char { public: _bnet_VCCS_Wallet_BalanceRequest_ctor_char(void*,void*,unsigned int,void*,void*); };
_bnet_VCCS_Wallet_BalanceRequest_ctor_char* bnet_impl_Memory_New_BalanceRequest_Balance(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_VCCS_Wallet_BalanceRequest_ctor_char(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_BalanceRequest_Balance

// @f4 0x142610f90
namespace ns_bnet_impl_Memory_New_Currency {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _bnet_VCCS_Wallet_BalanceRequest_ctor_Currency { public: _bnet_VCCS_Wallet_BalanceRequest_ctor_Currency(void*,void*,int,int,void*); };
_bnet_VCCS_Wallet_BalanceRequest_ctor_Currency* bnet_impl_Memory_New_Currency(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_VCCS_Wallet_BalanceRequest_ctor_Currency(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_Currency

// @f4 0x142611020
namespace ns_bnet_impl_Memory_New_VCCS_Wallet_PurchaseRequest_User_GlobalInfo_Price_Id_char {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_VCCS_Wallet_PurchaseRequest_ctor_char { public: _bnet_VCCS_Wallet_PurchaseRequest_ctor_char(void*,void*,unsigned int,void*,void*); };
_bnet_VCCS_Wallet_PurchaseRequest_ctor_char* bnet_impl_Memory_New_VCCS_Wallet_PurchaseRequest_User_GlobalInfo_Price_Id_char(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_VCCS_Wallet_PurchaseRequest_ctor_char(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_VCCS_Wallet_PurchaseRequest_User_GlobalInfo_Price_Id_char

// @f4 0x1426110b0
namespace ns_bnet_impl_Memory_New_VCCS_Wallet_PurchaseRequest_User_GlobalInfo_Price_Id_Callback {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// The constructor has no decorated name in the symbol map; putting the
// placeholder address in a namespace makes its mangled name bind to it.
namespace bnet_VCCS_Wallet_PurchaseRequest_ctor {
struct Obj {
    Obj(void* a1, void* a2, int value, void* a4);
};
}

// bnet_impl_Memory_New_VCCS_Wallet_PurchaseRequest_User_GlobalInfo_Price_Id_Callback: 116 bytes. Allocate a 0x22668-byte request and construct it.
// src: reasoned -- twin of 0x1425e1dd0 (identical allocation/EH frame); here
// the third parameter points to an int read into the constructor's 4th arg.
void* bnet_impl_Memory_New_VCCS_Wallet_PurchaseRequest_User_GlobalInfo_Price_Id_Callback(void* a1, void* a2, int const* a3, void* a4)
{
    return ::new (bnet_impl_Memory_s_allocator(0x22668)) bnet_VCCS_Wallet_PurchaseRequest_ctor::Obj(a1, a2, *a3, a4);
}
}   // namespace ns_bnet_impl_Memory_New_VCCS_Wallet_PurchaseRequest_User_GlobalInfo_Price_Id_Callback

// @f4 0x142611130
namespace ns_bnet_impl_Memory_New_Price_Id {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);
namespace bnet_UgcMtxPurchaseFlow_ctor {
struct Stack16 { __m128 m; };
struct Obj { Obj(void* a1, void* a2, unsigned int a3, bnet_UgcMtxPurchaseFlow_ctor::Stack16* s, void* a5, void* a6); };
}
// bnet_impl_Memory_New_Price_Id: allocate a 0x2e0-byte object, copy a 16-byte stack record, construct in place. src: reasoned
void* bnet_impl_Memory_New_Price_Id(void* a1, void* a2, unsigned int* a3, void const* a4, void* a5, void* a6)
{
    bnet_UgcMtxPurchaseFlow_ctor::Stack16 s;
    return new (bnet_impl_Memory_s_allocator(0x2e0)) bnet_UgcMtxPurchaseFlow_ctor::Obj(
        a1, a2, *a3, (s.m = _mm_loadu_ps((const float*)a4), &s), a5, a6);
}
}   // namespace ns_bnet_impl_Memory_New_Price_Id

// @f4 0x1426118b0
namespace ns_bnet_impl_Memory_Delete_Fulfillment {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_Fulfillment(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_Fulfillment

// @f4 0x1426118e0
namespace ns_bnet_impl_Memory_Deleter_Fulfillment {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_Fulfillment(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_Fulfillment

// @f4 0x142611910
namespace ns_bnet_impl_Memory_New_Fulfillment_UpdateFirstPartyEntitlementRequest_ExternalAuthInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

class Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_ExternalAuthInfo
{
public:
    Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_ExternalAuthInfo(void* a, void* b, uint32_t c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_ExternalAuthInfo* bnet_impl_Memory_New_Fulfillment_UpdateFirstPartyEntitlementRequest_ExternalAuthInfo(void** a, void* b, const uint32_t* c, void* d, void** e, void* f)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_ExternalAuthInfo))) Object_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_ExternalAuthInfo(*a, b, *c, d, *e, f);
}
}   // namespace ns_bnet_impl_Memory_New_Fulfillment_UpdateFirstPartyEntitlementRequest_ExternalAuthInfo

// @f4 0x1426119b0
namespace ns_bnet_impl_Memory_New_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor { public: _bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor(void*,void*,unsigned int,void*,void*); };
_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor* bnet_impl_Memory_New_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest(void* const& first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest

// @f4 0x142611a60
namespace ns_bnet_impl_Memory_PlacementNew_VCCS_Fulfillment_Entitlement {
namespace bnet_VCCS_Fulfillment_Entitlement_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Fulfillment_Entitlement_ctor::Entitlement* bnet_impl_Memory_PlacementNew_VCCS_Fulfillment_Entitlement(void* ptr, const bnet_VCCS_Fulfillment_Entitlement_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Fulfillment_Entitlement_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_VCCS_Fulfillment_Entitlement

// @f4 0x142611a90
namespace ns_bnet_impl_Memory_PlacementNew_VCCS_Fulfillment_Entitlement_2 {
struct Object_bnet_VCCS_Fulfillment_Entitlement_ctor
{
    Object_bnet_VCCS_Fulfillment_Entitlement_ctor(const Object_bnet_VCCS_Fulfillment_Entitlement_ctor& other);   // copy ctor (copies [rdx] first)
    char data[8];
};

Object_bnet_VCCS_Fulfillment_Entitlement_ctor* bnet_impl_Memory_PlacementNew_VCCS_Fulfillment_Entitlement_2(void* where, const Object_bnet_VCCS_Fulfillment_Entitlement_ctor& other)
{
    return new (where) Object_bnet_VCCS_Fulfillment_Entitlement_ctor(other);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_VCCS_Fulfillment_Entitlement_2

// @f4 0x142611ac0
namespace ns_bnet_impl_Memory_PlacementNew_VCCS_Currency_Info {
namespace bnet_VCCS_Currency_Info_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Currency_Info_ctor::Entitlement* bnet_impl_Memory_PlacementNew_VCCS_Currency_Info(void* ptr, const bnet_VCCS_Currency_Info_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Currency_Info_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_VCCS_Currency_Info

// @f4 0x142611af0
namespace ns_bnet_impl_Memory_PlacementNew_VCCS_Currency_Info_2 {
namespace bnet_VCCS_Currency_Info_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_VCCS_Currency_Info_ctor::Entitlement* bnet_impl_Memory_PlacementNew_VCCS_Currency_Info_2(void* ptr, const bnet_VCCS_Currency_Info_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_VCCS_Currency_Info_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_VCCS_Currency_Info_2

// @f4 0x142612cd0
namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Catalog_GetItemRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_VCCS_Catalog_GetItemRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper_address(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Catalog_GetItemRequest

// @f4 0x142612d00
namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Catalog_ListItemsRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_VCCS_Catalog_ListItemsRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper_address(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_VCCS_Catalog_ListItemsRequest

// @f4 0x142612d30
namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_GetItemRequest {
// Polymorphic object allocated through a replaceable free hook.
class HookedObject
{
public:
    virtual ~HookedObject();
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);

// Destroys the object and hands its memory to the free hook.
void bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_GetItemRequest(HookedObject* object)
{
    if (object)
    {
        object->~HookedObject();
        bnet_impl_detail_ToValue_ctor_helper_address(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_GetItemRequest

// @f4 0x142612d60
namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_ListItemsRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_ListItemsRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper_address(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_ListItemsRequest

// @f4 0x142612d90
namespace ns_bnet_impl_Memory_New_GetItemRequest_IncludeFulfillmentsT {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
// Opaque request type; its constructor is known by address and the caller supplies the full allocation extent.
class _bnet_VCCS_Catalog_GetItemRequest_ctor_char_IncludeFulfillmentsT { public: _bnet_VCCS_Catalog_GetItemRequest_ctor_char_IncludeFulfillmentsT(void*,void*,void*,bool,void*); };
_bnet_VCCS_Catalog_GetItemRequest_ctor_char_IncludeFulfillmentsT* bnet_impl_Memory_New_GetItemRequest_IncludeFulfillmentsT(void* first,void* const& second,void* const& third,const bool& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_VCCS_Catalog_GetItemRequest_ctor_char_IncludeFulfillmentsT(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_GetItemRequest_IncludeFulfillmentsT

// @f4 0x142612e20
namespace ns_bnet_impl_Memory_New_Catalog_GetItemRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_VCCS_Catalog_GetItemRequest_ctor_char { public: _bnet_VCCS_Catalog_GetItemRequest_ctor_char(void*,void*,void*,void*); };
_bnet_VCCS_Catalog_GetItemRequest_ctor_char* bnet_impl_Memory_New_Catalog_GetItemRequest(void* first,void* const& second,void* const& third,void* fourth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_VCCS_Catalog_GetItemRequest_ctor_char(first,second,third,fourth);
}
}   // namespace ns_bnet_impl_Memory_New_Catalog_GetItemRequest

// @f4 0x142612ea0
namespace ns_bnet_impl_Memory_New_CatalogId_IncludeFulfillmentsT {
// src: reasoned. Bethesda.net factory: allocates a VCCS catalog GetItem request job (0x22668 bytes) through the
// library's allocation hook and constructs it from the session, the item id, the count, the flag and the listener.
// The request's constructor is unnamed in the symbol map (its vtable is ??_7GetItemRequest@Catalog@VCCS@bnet@@6B@),
// so the class sits in a FUN_<address> namespace.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace bnet_VCCS_Catalog_GetItemRequest_ctor_CatalogId_IncludeFulfillmentsT
    {
        // The catalog GetItem request job; its constructor is unnamed in the symbol map.
        struct GetItemRequest
        {
            GetItemRequest(void* apSession, const char* apItemId, int aiCount, bool abFlag, void* apListener);

            char data[0x22668];
        };
    }
    using bnet_VCCS_Catalog_GetItemRequest_ctor_CatalogId_IncludeFulfillmentsT::GetItemRequest;

    GetItemRequest* bnet_impl_Memory_New_CatalogId_IncludeFulfillmentsT(void* apSession, const char* const& arItemId, const int& arCount, const bool& arFlag,
                                  void* apListener)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(GetItemRequest))) GetItemRequest(apSession, arItemId, arCount, arFlag, apListener);
    }
}
}   // namespace ns_bnet_impl_Memory_New_CatalogId_IncludeFulfillmentsT

// @f4 0x142612f30
namespace ns_bnet_impl_Memory_New_GetItemRequest_CatalogId {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned int);
struct _bnet_VCCS_Catalog_GetItemRequest_ctor_char_CatalogId
{
    char storage[0x22668];
    static void* operator new(unsigned __int64 n, void* p) { return p; }
    static void operator delete(void* p, void*) {}
    _bnet_VCCS_Catalog_GetItemRequest_ctor_char_CatalogId(void*, void*, unsigned int, void*);
};
_bnet_VCCS_Catalog_GetItemRequest_ctor_char_CatalogId* bnet_impl_Memory_New_GetItemRequest_CatalogId(void* a1, void** a2, unsigned int* a3, void* a4)
{
    return new (bnet_impl_Memory_s_allocator(0x22668u)) _bnet_VCCS_Catalog_GetItemRequest_ctor_char_CatalogId(a1, *a2, *a3, a4);
}
}   // namespace ns_bnet_impl_Memory_New_GetItemRequest_CatalogId

// @f4 0x142612fb0
namespace ns_bnet_impl_Memory_New_ItemId_IncludeFulfillmentsT {
// src: PC_PDB_2019 (custom allocator and construction helper)
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned int);

struct _bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId_IncludeFulfillmentsT
{
    char storage[0x22668];
    static void* operator new(unsigned __int64 n, void* p) { return p; }
    static void operator delete(void* p, void*) {}
    _bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId_IncludeFulfillmentsT(void*, unsigned int, unsigned char, void*);
};

// bnet_impl_Memory_New_ItemId_IncludeFulfillmentsT: real name unknown (flagged: Q9).
_bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId_IncludeFulfillmentsT* bnet_impl_Memory_New_ItemId_IncludeFulfillmentsT(void* a1, unsigned int* a2, unsigned char* a3, void* a4)
{
    return new (bnet_impl_Memory_s_allocator(0x22668u)) _bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId_IncludeFulfillmentsT(a1, *a2, *a3, a4);
}
}   // namespace ns_bnet_impl_Memory_New_ItemId_IncludeFulfillmentsT

// @f4 0x142613030
namespace ns_bnet_impl_Memory_New_GetItemRequest_ItemId {
// src: reasoned. Bethesda.net job factory: allocates a 0x22668-byte request job through the library's allocation hook
// and constructs it from three arguments (the second one an int passed by reference and copied). The job constructor is
// unnamed in the symbol map, so its class sits in a FUN_<address> namespace.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId
    {
        // The request job; its constructor is unnamed in the symbol map.
        struct Job
        {
            Job(const void* apArg1, int aiArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId::Job;

    Job* bnet_impl_Memory_New_GetItemRequest_ItemId(const void* apArg1, const int& arArg2, const void* apArg3)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(Job))) Job(apArg1, arArg2, apArg3);
    }
}
}   // namespace ns_bnet_impl_Memory_New_GetItemRequest_ItemId

// @f4 0x1426130a0
namespace ns_bnet_impl_Memory_New_ListItemsRequest_PageInfo_IncludeFulfillmentsT_ListItemsResult {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);   // allocator hook

// stand-in for the class constructed by bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT
class Object_bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT
{
public:
    Object_bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT(void* a, uint64_t b, void* c, uint8_t d, void* e);
    static void* operator new(size_t size, void* where) { return where; }
    static void operator delete(void* p, void* where) {}
    char data[0x22678];
};

Object_bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT* bnet_impl_Memory_New_ListItemsRequest_PageInfo_IncludeFulfillmentsT_ListItemsResult(void* a, uint64_t* b, void* c, uint8_t* d, void* e)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT))) Object_bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT(a, *b, c, *d, e);
}
}   // namespace ns_bnet_impl_Memory_New_ListItemsRequest_PageInfo_IncludeFulfillmentsT_ListItemsResult

// @f4 0x142613130
namespace ns_bnet_impl_Memory_New_Catalog_ListItemsRequest_PageInfo_ListItemsResult {
// Allocate the object through the global big-object allocator function pointer.
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// The constructor is a raw FUN_<address>; keep it in a namespace so its
// decorated name carries the placeholder address and binds at that address.
// src: reasoned from the allocator call and constructor forwarding sequence.
namespace bnet_VCCS_Catalog_ListItemsRequest_ctor_char {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

void* bnet_impl_Memory_New_Catalog_ListItemsRequest_PageInfo_ListItemsResult(void* a, void** b, void* c, void* d)
{
    bnet_VCCS_Catalog_ListItemsRequest_ctor_char::Obj* p = new (bnet_impl_Memory_s_allocator(0x22678))
        bnet_VCCS_Catalog_ListItemsRequest_ctor_char::Obj(a, *b, c, d);
    return p;
}
}   // namespace ns_bnet_impl_Memory_New_Catalog_ListItemsRequest_PageInfo_ListItemsResult

// @f4 0x1426131b0
namespace ns_bnet_impl_Memory_New_VCCS_Catalog_ListItemsRequest_GlobalInfo_CatalogId_PageInfo_IncludeFulfillmentsT {
struct GlobalInfo;
struct PageInfo;
struct Callback;

// bnet::VCCS::Catalog::ListItemsRequest: the catalog request object built below. Its constructor is
// bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId_IncludeFulfillmentsT (src: PDB 1.10.155), so the type keeps that address in its name.
struct bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId_IncludeFulfillmentsT_
{
    bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId_IncludeFulfillmentsT_(GlobalInfo* info, int catalogId, PageInfo* pageInfo, bool includeFulfillments,
                                   Callback* callback);
};

extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

// Allocates a ListItemsRequest (0x22678 bytes) and constructs it in place; a null allocation yields null.
// src: PDB 1.10.155  bnet::_impl::Memory::New<bnet::VCCS::Catalog::ListItemsRequest>
bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId_IncludeFulfillmentsT_* Memory_New_ListItemsRequest(GlobalInfo* info, int* catalogId, PageInfo* pageInfo,
                                                            bool* includeFulfillments, Callback* callback)
{
    void* memory = bnet_impl_Memory_s_allocator(0x22678);
    return new (memory) bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId_IncludeFulfillmentsT_(info, *catalogId, pageInfo, *includeFulfillments,
                                                      callback);
}
}   // namespace ns_bnet_impl_Memory_New_VCCS_Catalog_ListItemsRequest_GlobalInfo_CatalogId_PageInfo_IncludeFulfillmentsT

// @f4 0x142613240
namespace ns_bnet_impl_Memory_New_VCCS_Catalog_ListItemsRequest_GlobalInfo_CatalogId_PageInfo_Callback {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId { public: _bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId(void*,unsigned int,void*,void*); };
_bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId* bnet_impl_Memory_New_ListItemsRequest_CatalogId(void* first,const unsigned int& second,void* third,void* fourth) {
 return new(bnet_impl_Memory_s_allocator(0x22678)) _bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId(first,second,third,fourth);
}
}   // namespace ns_bnet_impl_Memory_New_VCCS_Catalog_ListItemsRequest_GlobalInfo_CatalogId_PageInfo_Callback

// @f4 0x142613de0
namespace ns_bnet_impl_Memory_New_ListMessagesRequest {
class CmsListMessagesRequest {
public:
    CmsListMessagesRequest(void *, int, int, int, void *);
};
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and CmsListMessagesRequest constructor
CmsListMessagesRequest* CreateCmsListMessagesRequest(void * first, int const& second, int const& third, int const& fourth, void * fifth) {
    void* storage = bnet_impl_Memory_s_allocator(140904);
    return new (storage) CmsListMessagesRequest(first, second, third, fourth, fifth);
}
}   // namespace ns_bnet_impl_Memory_New_ListMessagesRequest

// @f4 0x142614000
namespace ns_bnet_impl_Memory_Delete_bnet_Status_GetExtServerStatusRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_Status_GetExtServerStatusRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_Status_GetExtServerStatusRequest

// @f4 0x142614030
namespace ns_bnet_impl_Memory_Deleter_bnet_Status_GetExtServerStatusRequest {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_Status_GetExtServerStatusRequest(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_Status_GetExtServerStatusRequest

// @f4 0x142614060
namespace ns_bnet_impl_Memory_New_GetExtServerStatusRequest {
// src: RTTI (the constructor stores the bnet::Status::GetExtServerStatusRequest vftable); reasoned factory name
// bnet::CreateGetExtServerStatusRequest. Allocates the request job (0x22668 bytes) from the bnet allocation hook and
// constructs it. The constructor is unnamed in the symbol map, so its class sits in a FUN_<address> namespace.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace bnet_Status_GetExtServerStatusRequest_ctor
    {
        // bnet::Status::GetExtServerStatusRequest
        struct Request
        {
            Request(void* apSession, unsigned int auiId, void* apCallback);

            char data[0x22668];
        };
    }
    using bnet_Status_GetExtServerStatusRequest_ctor::Request;

    Request* CreateGetExtServerStatusRequest(void* apSession, const unsigned int& arId, void* apCallback)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(Request))) Request(apSession, arId, apCallback);
    }
}
}   // namespace ns_bnet_impl_Memory_New_GetExtServerStatusRequest

// @f4 0x1426145c0
namespace ns_bnet_impl_Memory_Delete_lambda_52f20290 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    virtual void Slot0(int);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(Cls*);

void bnet_impl_Memory_Delete_lambda_52f20290(Cls* p1)
{
    if (p1 == 0) {
        return;
    }
    p1->Slot0(0);
    bnet_impl_detail_ToValue_ctor_helper(p1);
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_52f20290

// @f4 0x1426145f0
namespace ns_bnet_impl_Memory_Deleter_lambda_52f20290 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_52f20290(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_52f20290

// @f4 0x142614670
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_21 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* bnet_CallbackWrapper_vftable_lambda_52f20290[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(0) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = bnet_CallbackWrapper_vftable_lambda_52f20290;
        lambda = other.lambda;
    }

    CallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_9() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_9() const
{
    return new (bnet_impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_21

// @f4 0x1426146f0
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_22 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* bnet_CallbackWrapper_vftable_lambda_52f20290[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(other.request) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = bnet_CallbackWrapper_vftable_lambda_52f20290;
        lambda = other.lambda;
    }

    CallbackWrapper* bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_10() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_10() const
{
    return new (bnet_impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_bnet_std_22

// @f4 0x142614780
namespace ns_bnet_impl_Memory_New_SessionLogoutRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_SessionLogoutRequest_ctor { public: _bnet_SessionLogoutRequest_ctor(void*,void*,unsigned int,void*,void*); };
_bnet_SessionLogoutRequest_ctor* bnet_impl_Memory_New_SessionLogoutRequest(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_SessionLogoutRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_SessionLogoutRequest

// @f4 0x142615650
namespace ns_bnet_impl_Memory_Delete_uint64_HttpResponseInfo {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_uint64_HttpResponseInfo(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_uint64_HttpResponseInfo

// @f4 0x142615680
namespace ns_bnet_impl_Memory_Delete_bnet_std_ChunkedUploadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_std_ChunkedUploadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_std_ChunkedUploadFlow

// @f4 0x1426156b0
namespace ns_bnet_impl_Memory_Delete_uint64_ChunkedUploadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_uint64_ChunkedUploadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_uint64_ChunkedUploadFlow

// @f4 0x1426156e0
namespace ns_bnet_impl_Memory_Delete_bnet_UgcChunkUploadResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_UgcChunkUploadResult_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_UgcChunkUploadResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcChunkUploadResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_UgcChunkUploadResult

// @f4 0x142615710
namespace ns_bnet_impl_Memory_Deleter_uint64_HttpResponseInfo {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_uint64_HttpResponseInfo(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_uint64_HttpResponseInfo

// @f4 0x142615740
namespace ns_bnet_impl_Memory_Deleter_bnet_std_ChunkedUploadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_std_ChunkedUploadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_std_ChunkedUploadFlow

// @f4 0x142615770
namespace ns_bnet_impl_Memory_Deleter_uint64_ChunkedUploadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_uint64_ChunkedUploadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_uint64_ChunkedUploadFlow

// @f4 0x1426157a0
namespace ns_bnet_impl_Memory_Deleter_bnet_UgcChunkUploadResult {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_UgcChunkUploadResult_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_UgcChunkUploadResult(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcChunkUploadResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_UgcChunkUploadResult

// @f4 0x1426157d0
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class ChunkedUploadFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std(const BoundCallback* callback)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std

// @f4 0x142615870
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_2 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_bnet_std_ChunkedUploadFlow[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    Sub1 s1;
    uint8_t pad28[8];
    Sub2 s2;
    uint8_t pad40[0x200];
    Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_bnet_std_ChunkedUploadFlow;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_2

// @f4 0x142615920
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_uint64 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class ChunkedUploadFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<uint64_t, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* bnet_impl_Memory_New_CallbackBind_Callback_uint64(const BoundCallback* callback)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_uint64

// @f4 0x1426159c0
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_uint64_2 {
extern "C" {
    extern void* (*const bnet_impl_Memory_s_allocator)(size_t);
    extern const void* bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_vftable;
    extern const void* bnet_CallbackBind_vftable_uint64;
}

// src: F4 staging obj f4blk_o2; name from FUN_ address (reasoned)
namespace bnet {
namespace _1426159c0 {

struct Callback {
    const void* vtable;         // 0x00
    uint64_t    f08;            // 0x08
    uint8_t     f10;            // 0x10
    uint8_t     pad11[7];       // 0x11
    uint64_t    f18;            // 0x18
    uint64_t    f20;            // 0x20
    uint64_t    f28;            // 0x28
    uint64_t    f30;            // 0x30
    uint64_t    f38;            // 0x38
    uint8_t     f40;            // 0x40
    uint8_t     pad41[0x207];   // 0x41..0x248
    uint64_t    f248;           // 0x248
    uint8_t     f250;           // 0x250
    uint8_t     pad251[0x1ff];  // -> 0x450
    uint64_t    f450;           // 0x450
    uint64_t    f458;           // 0x458
    uint64_t    f460;           // 0x460

    Callback(const Callback& o) {
        vtable = &bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_vftable;
        f08   = o.f08;
        f10   = o.f10;
        f18   = o.f18;
        f20   = o.f20;
        uint64_t* p28 = &f28; *p28 = ~(uint64_t)0;
        f38   = 0;
        f40   = 0;
        f248  = 0;
        f250  = 0;
    }
};

struct CallbackBind : Callback {
    CallbackBind(const CallbackBind& o) : Callback(o) {
        vtable = &bnet_CallbackBind_vftable_uint64;
        f450 = o.f450;
        f458 = o.f458;
        f460 = o.f460;
    }
};

} // namespace _1426159c0
} // namespace bnet

void* bnet_impl_Memory_New_CallbackBind_Callback_uint64_2(void* src)
{
    typedef bnet::_1426159c0::CallbackBind CB;
    CB* p = new (bnet_impl_Memory_s_allocator(0x468)) CB(*(const CB*)src);
    return p;
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_uint64_2

// @f4 0x142615a80
namespace ns_bnet_impl_Memory_New_UgcCancelUploadRequest {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcCancelUploadRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// bnet_impl_Memory_New_UgcCancelUploadRequest: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* bnet_impl_Memory_New_UgcCancelUploadRequest(void* a, void* b, void** c, void* d)
{
    return new (bnet_impl_Memory_s_allocator(0x22668)) bnet_UgcCancelUploadRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace ns_bnet_impl_Memory_New_UgcCancelUploadRequest

// @f4 0x142615b00
namespace ns_bnet_impl_Memory_New_UgcChunkUploadRequest {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// bnet_impl_Memory_New_UgcChunkUploadRequest: allocate a 0x22678-byte object from the big-object allocator
// and construct it in place, forwarding six caller arguments.
// src: reasoned from the allocator call and constructor forwarding sequence.
namespace bnet_UgcChunkUploadRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h);
};
}

void* bnet_impl_Memory_New_UgcChunkUploadRequest(void* p1, void* p2, void** p3, void** p4,
                    void** p5, void** p6, void** p7, void* p8)
{
    bnet_UgcChunkUploadRequest_ctor::Obj* o = new (bnet_impl_Memory_s_allocator(0x22678))
        bnet_UgcChunkUploadRequest_ctor::Obj(p1, p2, *p3, *p4, *p5, *p6, *p7, p8);
    return o;
}
}   // namespace ns_bnet_impl_Memory_New_UgcChunkUploadRequest

// @f4 0x142615bc0
namespace ns_bnet_impl_Memory_New_Status_SharedMutex {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Shared { uint8_t pad[8]; volatile long refs; };
struct Derived { uint8_t pad[0x1a0]; };

// src: reasoned
class Node28 {
public:
    Derived* p;
    int a;
    unsigned long long b;
    unsigned long long c;
    Shared* s;
    Node28(Derived* p_, int a_, unsigned long long b_, unsigned long long c_, Shared* s_) : p(p_), a(a_), b(b_), c(c_), s(s_) {
        _InterlockedExchangeAdd(&s->refs, 1);
    }
    static void* operator new(size_t size) throw() { return bnet_impl_Memory_s_allocator(size); }
};

// src: reasoned
Node28* bnet_impl_Memory_New_Status_SharedMutex(int* a, unsigned long long* b, unsigned long long* c, Derived** d, Shared** s) throw() {
    return new Node28(*d ? (Derived*)((char*)*d + 0x1a0) : 0, *a, *b, *c, *s);
}
}   // namespace ns_bnet_impl_Memory_New_Status_SharedMutex

// @f4 0x142615c50
namespace ns_bnet_impl_Memory_New_uint {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Shared { uint8_t pad[8]; volatile long refs; };
struct Derived { uint8_t pad[0x1a0]; };

// src: reasoned
class Node28 {
public:
    Derived* p;
    int a;
    unsigned long long b;
    unsigned long long c;
    Shared* s;
    Node28(Derived* p_, int a_, unsigned b_, unsigned long long c_, Shared* s_) : p(p_), a(a_), b(b_), c(c_), s(s_) {
        _InterlockedExchangeAdd(&s->refs, 1);
    }
    static void* operator new(size_t size) throw() { return bnet_impl_Memory_s_allocator(size); }
};

// src: reasoned
Node28* bnet_impl_Memory_New_uint(int* a, unsigned* b, unsigned long long* c, Derived** d, Shared** s) throw() {
    return new Node28(*d ? (Derived*)((char*)*d + 0x1a0) : 0, *a, *b, *c, *s);
}
}   // namespace ns_bnet_impl_Memory_New_uint

// @f4 0x142615ce0
namespace ns_bnet_impl_Memory_New_UgcChunkedUploadCompletionRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

class Object_bnet_UgcChunkedUploadCompletionRequest_ctor
{
public:
    Object_bnet_UgcChunkedUploadCompletionRequest_ctor(void* a, void* b, void* c, void* d, void* e);

    char data[0x22668];
};

Object_bnet_UgcChunkedUploadCompletionRequest_ctor* bnet_impl_Memory_New_UgcChunkedUploadCompletionRequest(void* a, void* b, void** c, void** d, void* e)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Object_bnet_UgcChunkedUploadCompletionRequest_ctor))) Object_bnet_UgcChunkedUploadCompletionRequest_ctor(a, b, *c, *d, e);
}
}   // namespace ns_bnet_impl_Memory_New_UgcChunkedUploadCompletionRequest

// @f4 0x142615d70
namespace ns_bnet_impl_Memory_New {
// Bethesda.net request factory: allocates a 0x22668-byte request through the bnet allocation hook and constructs it
// in place from the caller's arguments (the optional id is passed on by value). Unknown name: placeholder kept.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: reasoned name (an optional 32-bit value: the value, then whether it is set)
    template <class T>
    class Optional
    {
    public:
        Optional(const Optional& arOther) : bHasValue(arOther.bHasValue)
        {
            if (bHasValue)
                value = arOther.value;
        }

        T value;          // 00
        bool bHasValue;   // 04
    };

    // The request class this factory builds (its constructor is unbound, so it is named after its address).
    namespace bnet_UgcChunkedUploadInitiationRequest_ctor
    {
        class Request
        {
        public:
            Request(void* apSession, void* apOwner, void* apContext, Optional<unsigned int> aId, void* apFirst,
                void* apSecond, void* apCallback);

            char data[0x22668];
        };
    }
    using bnet_UgcChunkedUploadInitiationRequest_ctor::Request;

    Request* bnet_impl_Memory_New(void* apSession, void* apOwner, void* const& arpContext, const Optional<unsigned int>& arId,
        void* const& arpFirst, void* const& arpSecond, void* apCallback)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(Request)))
            Request(apSession, apOwner, arpContext, arId, arpFirst, arpSecond, apCallback);
    }
}
}   // namespace ns_bnet_impl_Memory_New

// @f4 0x142615e30
namespace ns_bnet_impl_Memory_New_2 {
// Bethesda.net request factory: allocates a 0x22668-byte request through the bnet allocation hook and constructs it
// in place from the caller's arguments (the optional id is passed on by value). Unknown name: placeholder kept.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: reasoned name (an optional 32-bit value: the value, then whether it is set)
    template <class T>
    class Optional
    {
    public:
        Optional(const Optional& arOther) : bHasValue(arOther.bHasValue)
        {
            if (bHasValue)
                value = arOther.value;
        }

        T value;          // 00
        bool bHasValue;   // 04
    };

    // The request class this factory builds (its constructor is unbound, so it is named after its address).
    namespace bnet_UgcChunkedUploadInitiationRequest_ctor
    {
        class Request
        {
        public:
            Request(void* apSession, void* apOwner, void* apContext, Optional<unsigned int> aId, void* apFirst,
                void* apSecond, void* apCallback);

            char data[0x22668];
        };
    }
    using bnet_UgcChunkedUploadInitiationRequest_ctor::Request;

    Request* bnet_impl_Memory_New_2(void* apSession, void* apOwner, void* const& arpContext, const Optional<unsigned int>& arId,
        void* const& arpFirst, void* const& arpSecond, void* apCallback)
    {
        return new (bnet_impl_Memory_s_allocator(sizeof(Request)))
            Request(apSession, apOwner, arpContext, arId, arpFirst, arpSecond, apCallback);
    }
}
}   // namespace ns_bnet_impl_Memory_New_2

// @f4 0x142615f00
namespace ns_bnet_impl_Memory_PlacementNew_CSha256 {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t bnet_impl_Memory_PlacementNew_CSha256(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        memset_2(arg1, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x68));
        return arg1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_CSha256

// @f4 0x142619200
namespace ns_bnet_impl_Memory_Delete_UniquePtr_CdpFileInfoResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_CdpFileInfoResult(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_CdpFileInfoResult

// @f4 0x142619230
namespace ns_bnet_impl_Memory_Delete_UniquePtr_CdpKeyResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_CdpKeyResult(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_CdpKeyResult

// @f4 0x142619260
namespace ns_bnet_impl_Memory_Delete_bnet_std_DownloadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_std_DownloadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_std_DownloadFlow

// @f4 0x142619290
namespace ns_bnet_impl_Memory_Delete_CdpFileInfoResult_DownloadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_CdpFileInfoResult_DownloadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_CdpFileInfoResult_DownloadFlow

// @f4 0x1426192c0
namespace ns_bnet_impl_Memory_Delete_CdpKeyResult_DownloadFlow {
struct HeapObject
{
    virtual void Destroy(uint32_t deleteFlags);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

void bnet_impl_Memory_Delete_CdpKeyResult_DownloadFlow(HeapObject* object)
{
    if (object)
    {
        object->Destroy(0);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_CdpKeyResult_DownloadFlow

// @f4 0x1426192f0
namespace ns_bnet_impl_Memory_Delete_FileChunk_DownloadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_FileChunk_DownloadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_FileChunk_DownloadFlow

// @f4 0x142619320
namespace ns_bnet_impl_Memory_Delete_bnet_FileChunk {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_FileChunk_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_FileChunk(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_FileChunk_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_FileChunk

// @f4 0x142619350
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_CdpFileInfoResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_CdpFileInfoResult(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_CdpFileInfoResult

// @f4 0x142619380
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_CdpKeyResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_CdpKeyResult(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_CdpKeyResult

// @f4 0x1426193b0
namespace ns_bnet_impl_Memory_Deleter_bnet_std_DownloadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_std_DownloadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_std_DownloadFlow

// @f4 0x1426193e0
namespace ns_bnet_impl_Memory_Deleter_CdpFileInfoResult_DownloadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_CdpFileInfoResult_DownloadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_CdpFileInfoResult_DownloadFlow

// @f4 0x142619410
namespace ns_bnet_impl_Memory_Deleter_CdpKeyResult_DownloadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_CdpKeyResult_DownloadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_CdpKeyResult_DownloadFlow

// @f4 0x142619440
namespace ns_bnet_impl_Memory_Deleter_FileChunk_DownloadFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_FileChunk_DownloadFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_FileChunk_DownloadFlow

// @f4 0x142619470
namespace ns_bnet_impl_Memory_Deleter_bnet_FileChunk {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_FileChunk_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_FileChunk(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_FileChunk_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_FileChunk

// @f4 0x1426194e0
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_3 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class DownloadFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::DownloadFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_3(const BoundCallback* callback)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_3

// @f4 0x142619580
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_4 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_bnet_std_DownloadFlow[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    Sub1 s1;
    uint8_t pad28[8];
    Sub2 s2;
    uint8_t pad40[0x200];
    Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_bnet_std_DownloadFlow;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_4

// @f4 0x142619630
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_CdpFileInfoResult[];
    extern void* bnet_CallbackBind_vftable_CdpFileInfoResult[];
}

struct Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    Zero3() : q0(0), q1(0), q2(0) {}
};

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    Zero3 z;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(const Base& o)
        : vtbl(bnet_Callback_vftable_CdpFileInfoResult), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(const CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_CdpFileInfoResult;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr

// @f4 0x1426196e0
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_2 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_CdpFileInfoResult[];
    extern void* bnet_CallbackBind_vftable_CdpFileInfoResult[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_CdpFileInfoResult), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_CdpFileInfoResult;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* MoveClone();
};

CallbackBind* CallbackBind::MoveClone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_2

// @f4 0x1426197a0
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_3 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_CdpKeyResult[];
    extern void* bnet_CallbackBind_vftable_CdpKeyResult[];
}

struct Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    Zero3() : q0(0), q1(0), q2(0) {}
};

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    Zero3 z;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(const Base& o)
        : vtbl(bnet_Callback_vftable_CdpKeyResult), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(const CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_CdpKeyResult;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_3

// @f4 0x142619850
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_4 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_CdpKeyResult[];
    extern void* bnet_CallbackBind_vftable_CdpKeyResult[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_CdpKeyResult), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_CdpKeyResult;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* MoveClone();
};

CallbackBind* CallbackBind::MoveClone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_4

// @f4 0x142619910
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_5 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_FileChunk[];
    extern void* bnet_CallbackBind_vftable_FileChunk_DownloadFlow[];
}

struct Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    Zero3() : q0(0), q1(0), q2(0) {}
};

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    Zero3 z;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(const Base& o)
        : vtbl(bnet_Callback_vftable_FileChunk), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(const CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_FileChunk_DownloadFlow;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_5

// @f4 0x1426199c0
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_6 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_FileChunk[];
    extern void* bnet_CallbackBind_vftable_FileChunk_DownloadFlow[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_FileChunk), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_FileChunk_DownloadFlow;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* MoveClone();
};

CallbackBind* CallbackBind::MoveClone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_6

// @f4 0x142619a80
namespace ns_bnet_impl_Memory_New_CdpFileInfoRequest {
class Obj_bnet_CdpFileInfoRequest_ctor
{
public:
    Obj_bnet_CdpFileInfoRequest_ctor(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22668];
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

Obj_bnet_CdpFileInfoRequest_ctor* bnet_impl_Memory_New_CdpFileInfoRequest(void* a1, void* a2, void* a3, const uint32_t& a4, void* a5)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_CdpFileInfoRequest_ctor))) Obj_bnet_CdpFileInfoRequest_ctor(a1, a2, a3, a4, a5);
}
}   // namespace ns_bnet_impl_Memory_New_CdpFileInfoRequest

// @f4 0x142619b10
namespace ns_bnet_impl_Memory_New_CdpKeyRequest {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern "C" AllocateFn bnet_impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_CdpKeyRequest_ctor {
struct Request {
    char storage[0x22668];
    Request(__int64 globalInfo, __int64 internalUser, __int64 fileLocation,
            unsigned int platform, __int64 callback);
};
}

namespace bnet { namespace _impl { namespace Memory {
// New<CdpKeyRequest, GlobalInfo&, InternalUser&, CdpFileLocation&, Platform&, CallbackBind&&>  // src: PDB 1.10.155
__int64 New(__int64 globalInfo, __int64 internalUser, __int64 fileLocation,
            const unsigned int* platform, __int64 callback)
{
    void* memory = (void*)bnet_impl_Memory_s_allocator(0x22668);
    return (__int64)new (memory) bnet_CdpKeyRequest_ctor::Request(
        globalInfo, internalUser, fileLocation, *platform, callback);
}
}}}
}   // namespace ns_bnet_impl_Memory_New_CdpKeyRequest

// @f4 0x142619ba0
namespace ns_bnet_impl_Memory_New_FileChunk_SharedMutex {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct ContextPrefix {  unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; };
struct AllocationInterface { unsigned __int64 field00; };
struct FactoryContext:public ContextPrefix,public AllocationInterface {};
class _bnet_FileChunk_ctor { public: _bnet_FileChunk_ctor(AllocationInterface*,void*,void*,void*,void*); };
_bnet_FileChunk_ctor* bnet_impl_Memory_New_FileChunk_SharedMutex(FactoryContext* const& first,void* const& second,void* const& third,void* const& fourth,void* const& fifth) {
 return new(bnet_impl_Memory_s_allocator(0x30)) _bnet_FileChunk_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_FileChunk_SharedMutex

// @f4 0x142619c40
namespace ns_bnet_impl_Memory_New_FileDownloader_char_uchar {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);                   // bnet free hook

namespace bnet
{
    // The 0x408-byte object this factory builds; its constructor is unnamed in the symbol map.
    namespace bnet_FileDownloader_ctor
    {
        struct Object
        {
            Object(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7);


            char data[0x408];
        };
    }
    using bnet_FileDownloader_ctor::Object;

    // Allocates the object through the bnet allocation hook and constructs it from the arguments. Real name unknown.
    Object* bnet_impl_Memory_New_FileDownloader_char_uchar(void* const& arArg1, void* const& arArg2, void* const& arArg3, void* const& arArg4,
                          void* apArg5, void* apArg6, void* apArg7)
    {
        Object* pObject = new (bnet_impl_Memory_s_allocator(sizeof(Object))) Object(arArg1, arArg2, arArg3, arArg4, apArg5, apArg6, apArg7);
        return pObject;
    }
}
}   // namespace ns_bnet_impl_Memory_New_FileDownloader_char_uchar

// @f4 0x142619cf0
namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_33 {
// src: reasoned -- allocator + out-of-line constructor family
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcArgLessRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* bnet_impl_Memory_New_UgcArgLessRequest_33(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (bnet_impl_Memory_s_allocator(0x22668))
        bnet_UgcArgLessRequest_ctor::Obj(p1, p2, *p3, p4, (unsigned int)*p5, p6);
}
}   // namespace ns_bnet_impl_Memory_New_UgcArgLessRequest_33

// @f4 0x14261f080
namespace ns_bnet_impl_Memory_New_ulong {
extern "C" { extern void* const bnet_impl_Memory_s_allocator; }
struct H { void* m_inner; };
struct B { void* m_val; };
struct C { unsigned int m_val; };
struct D { void* m_val; };
struct E { void* m_val; };
// src: reasoned
namespace bnet_FileChunk_ctor { struct Obj { Obj(void*, void*, unsigned long long, void*, void*); }; }
void* bnet_impl_Memory_New_ulong(H* h, B* b, C* c, D* d, E* e) {
  return new (((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x30)) bnet_FileChunk_ctor::Obj(h->m_inner ? (char*)h->m_inner + 0x148 : 0, b->m_val, (unsigned long long)c->m_val, d->m_val, e->m_val);
}
}   // namespace ns_bnet_impl_Memory_New_ulong

// @f4 0x142620cc0
namespace ns_bnet_impl_Memory_Delete_FixedVector_UgcContent {
struct Resource;

void bnet_impl_FixedVector_dtor_UgcContent(Resource* resource);

// Imported memory release routine.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// Releases what the resource holds, then frees the resource itself.
void bnet_impl_Memory_Delete_FixedVector_UgcContent(Resource* resource)
{
    if (resource)
    {
        bnet_impl_FixedVector_dtor_UgcContent(resource);
        bnet_impl_detail_ToValue_ctor_helper(resource);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_FixedVector_UgcContent

// @f4 0x142620cf0
namespace ns_bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult_Struct {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" void bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult(bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void (*callback)(void*) = self->unk08;
    if (callback != nullptr) {
        callback(self->unk00);
    }
    self->unk00 = nullptr;
    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult

// @f4 0x142620d30
namespace ns_bnet_impl_Memory_Deleter_FixedVector_UgcContent {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_UgcContent(void* apArg1);

void bnet_impl_Memory_Deleter_FixedVector_UgcContent(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_UgcContent(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_FixedVector_UgcContent

// @f4 0x142620d60
namespace ns_bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult_Struct {
    void* unk00;
    void (*unk08)(void*);
};

extern "C" void bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult(bnet_impl_Memory_Delete_bnet_UgcPagedContentListResult_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void (*callback)(void*) = self->unk08;
    if (callback != nullptr) {
        callback(self->unk00);
    }
    self->unk00 = nullptr;
    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self);
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult

// @f4 0x142620da0
namespace ns_bnet_impl_Memory_New_UgcContent_25 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x12bd00-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_UgcContent_25()
{
    void* memory = bnet_impl_Memory_s_allocator(0x12bd00);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_UgcContent_25

// @f4 0x142620de0
namespace ns_bnet_impl_Memory_New_UgcPagedContentListResult_25 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Pair2 {
    void* a; void* b;
    Pair2(Pair2& o) : a(o.a), b(o.b) { o.a = 0; o.b = 0; }
};

// src: reasoned
class Node28 {
public:
    Pair2 head;
    void* v0;
    void* v1;
    void* v2;
    Node28(Pair2& h, void* x, void* y, void* z) : head(h), v0(x), v1(y), v2(z) {}
    static void* operator new(size_t size) throw() { return bnet_impl_Memory_s_allocator(size); }
};

// src: reasoned
Node28* bnet_impl_Memory_New_UgcPagedContentListResult_25(Pair2* h, void** x, void** y, void** z) throw() {
    return new Node28(*h, *x, *y, *z);
}
}   // namespace ns_bnet_impl_Memory_New_UgcPagedContentListResult_25

// @f4 0x142620e60
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_VCCS_AssociatedMedia {
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper)(uint64_t);

void bnet_impl_Memory_PlacementDelete_bnet_VCCS_AssociatedMedia(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf0);
        if (!(value131 == 0)) {
            bnet_impl_detail_ToValue_ctor_helper(value131);
            *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x100) = static_cast<uint64_t>(0);
        }
        const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value591 == 0)) {
            bnet_impl_detail_ToValue_ctor_helper(value591);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
        }
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_VCCS_AssociatedMedia

// @f4 0x142620ee0
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_MediaImageFile {
struct OwnedBlock
{
    void* data;
    void* unk08;
    void* unk10;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_Memory_PlacementDelete_bnet_MediaImageFile(OwnedBlock* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            bnet_impl_detail_ToValue_ctor_helper(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_MediaImageFile

// @f4 0x142620f10
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_MediaLink {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    uint8_t unk18[0x58];
    void* ptr70;
    void* ptr78;
    void* ptr80;
};

extern "C" void bnet_impl_Memory_PlacementDelete_bnet_MediaLink(Cls* self)
{
    if (self == nullptr) {
        return;
    }
    void* p70 = self->ptr70;
    if (p70 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p70);
        self->ptr70 = nullptr;
        self->ptr78 = nullptr;
        self->ptr80 = nullptr;
    }
    void* p00 = self->ptr00;
    if (p00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_MediaLink

// @f4 0x142624cf0
namespace ns_bnet_impl_Memory_Delete_Count {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// The elements: the storage part has its own cleanup, which also runs when clearing them fails.
struct ElementStorage;
void bnet_impl_FixedVector_ClearStaticBuffer_Count(ElementStorage* range);
void std_vector_clear_Count(ElementStorage* range);
void std_vector_Tidy_Count(ElementStorage* range);

struct ElementStorage
{
    ~ElementStorage() { std_vector_Tidy_Count(this); }

    void* first;
    void* last;
    void* limit;
};

struct CleanupNode
{
    __forceinline ~CleanupNode()
    {
        if (storage.first == storage.last)
            bnet_impl_FixedVector_ClearStaticBuffer_Count(&storage);
        else
            std_vector_clear_Count(&storage);
        size = 0;
    }

    ElementStorage storage;
    uint64_t size;
};

void bnet_impl_Memory_Delete_Count(CleanupNode* node)
{
    if (!node)
        return;
    node->~CleanupNode();
    bnet_impl_detail_ToValue_ctor_helper(node);
}

}   // namespace ns_bnet_impl_Memory_Delete_Count

// @f4 0x142624d40
namespace ns_bnet_impl_Memory_Deleter_Count {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free function

void std_vector_Tidy_Count(void* v); // std::vector::~vector

struct Vector
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear_Count(); // std::vector::clear
    ~Vector() { std_vector_Tidy_Count(this); }
};

struct Obj
{
    Vector items;
    unsigned __int64 count;
    ~Obj();
};

void bnet_impl_FixedVector_ClearStaticBuffer_Count(Obj* self);

inline Obj::~Obj()
{
    if (items.empty())
        bnet_impl_FixedVector_ClearStaticBuffer_Count(this);
    else
        items.std_vector_clear_Count();
    count = 0;
}

void bnet_impl_Memory_Deleter_Count(Obj* p)
{
    if (p)
    {
        p->~Obj();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_Count

// @f4 0x142624f60
namespace ns_bnet_impl_Memory_New_Count_64 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x1060-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_Count_64()
{
    void* memory = bnet_impl_Memory_s_allocator(0x1060);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_Count_64

// @f4 0x142624fb0
namespace ns_bnet_impl_Memory_PlacementDelete_Count {
struct OwnedBlock
{
    void* data;
    void* unk08;
    void* unk10;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_Memory_PlacementDelete_Count(OwnedBlock* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            bnet_impl_detail_ToValue_ctor_helper(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_Count

// @f4 0x142625000
namespace ns_bnet_impl_Memory_PlacementNew_Count {
namespace bnet { namespace _impl {

template <class T> class StdAllocator {};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);
    char data[0x60];
};

}

typedef _detail::FixedString<char, 64, 1, 1, StdAllocator<char> > Str64;

struct Entry
{
    Entry(Entry&& other) : name((Str64&&)other.name), id(other.id) {}
    Str64 name;
    uint32_t id;
};

// src: PC_PDB_2019 0x142625000
Entry* bnet_impl_Memory_PlacementNew_Count(Entry* where, Entry& src)
{
    return ::new (where) Entry((Entry&&)src);
}

}}
}   // namespace ns_bnet_impl_Memory_PlacementNew_Count

// @f4 0x1426291b0
namespace ns_bnet_impl_Memory_Delete_bnet_UgcContent {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_UgcContent_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_UgcContent(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcContent_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_UgcContent

// @f4 0x1426291e0
namespace ns_bnet_impl_Memory_Deleter_bnet_UgcContent {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_UgcContent_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_UgcContent(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcContent_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_UgcContent

// @f4 0x142629210
namespace ns_bnet_impl_Memory_New_bnet_UgcContent {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_UgcContent_ctor { public: _bnet_UgcContent_ctor(); };
_bnet_UgcContent_ctor* bnet_impl_Memory_New_bnet_UgcContent() { return new(bnet_impl_Memory_s_allocator(0xbfe0)) _bnet_UgcContent_ctor; }
}   // namespace ns_bnet_impl_Memory_New_bnet_UgcContent

// @f4 0x14262a2e0
namespace ns_bnet_impl_Memory_AllocateInstance_bnet_UgcUploadDetails {
// bnet_impl_Memory_AllocateInstance_bnet_UgcUploadDetails: calls the function the global bnet_impl_Memory_s_allocator points to with 0x230.
// src: reasoned (name unknown)
extern void (*bnet_impl_Memory_s_allocator)(uint32_t a_value);

void bnet_impl_Memory_AllocateInstance_bnet_UgcUploadDetails()
{
    bnet_impl_Memory_s_allocator(0x230);
}
}   // namespace ns_bnet_impl_Memory_AllocateInstance_bnet_UgcUploadDetails

// @f4 0x14262a330
namespace ns_bnet_impl_Memory_Delete_bnet_UgcUploadDetails {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_UgcUploadDetails_dtor(void* apArg1);

void bnet_impl_Memory_Delete_bnet_UgcUploadDetails(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcUploadDetails_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_UgcUploadDetails

// @f4 0x14262a360
namespace ns_bnet_impl_Memory_Deleter_bnet_UgcUploadDetails {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_UgcUploadDetails_dtor(void* apArg1);

void bnet_impl_Memory_Deleter_bnet_UgcUploadDetails(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcUploadDetails_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_UgcUploadDetails

// @f4 0x14262a390
namespace ns_bnet_impl_Memory_New_bnet_UgcUploadDetails {
extern void* (*bnet_impl_Memory_s_allocator)(int);

void bnet_UgcUploadDetails_ctor(void*);

void bnet_impl_Memory_New_bnet_UgcUploadDetails()
{
    void* result = bnet_impl_Memory_s_allocator(560);
    if (result != 0) {
        bnet_UgcUploadDetails_ctor(result);
    }
}
}   // namespace ns_bnet_impl_Memory_New_bnet_UgcUploadDetails

// @f4 0x14262b7c0
namespace ns_bnet_impl_Memory_New_CreationClubAuthorData {
extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {
namespace _impl {

template <typename T>
class StdAllocator {
};

namespace _detail {

template <typename CharT, size_t InlineCap, bool Flag1, bool Flag2, typename Alloc>
class FixedString {
public:
    FixedString(FixedString&& arOther);
    ~FixedString();

private:
    char m_inlineBuf[16];
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
    uint64_t m_extra;
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

namespace bnet_Ugc_CreationClubAuthorData_ctor {
struct InnerData {
    InnerData(const InnerData& arOther);
    ~InnerData();

    static void* operator new(size_t, void* apWhere) {
        return apWhere;
    }

    uint64_t m_fields[0x128 / 8];
};
} // namespace bnet_Ugc_CreationClubAuthorData_ctor

namespace bnet {

typedef bnet_Ugc_CreationClubAuthorData_ctor::InnerData InnerData;

template <typename T>
class Optional {
public:
    explicit Optional(const T& arValue) {
        m_hasData = true;
        Construct(arValue);
    }

    void Construct(const T& arValue) {
        void* p = m_storage;
        new (p) T(arValue);
    }

private:
    char m_storage[sizeof(T)];
    bool m_hasData;
};

struct AllocatedEntry {
    typedef _impl::_detail::FixedString<char, 10, true, true, _impl::StdAllocator<char> > ShortString;

    AllocatedEntry(const uint32_t& arId, ShortString&& arName, const InnerData& arData)
        : m_id(arId)
        , m_name(static_cast<ShortString&&>(arName))
        , m_data(arData) {
    }
    ~AllocatedEntry();

    static void* operator new(size_t, void* apWhere) {
        return apWhere;
    }

    uint32_t m_id;
    ShortString m_name;
    Optional<InnerData> m_data;
};

} // namespace bnet

bnet::AllocatedEntry* bnet_impl_Memory_New_CreationClubAuthorData(
    const uint32_t& arId,
    bnet::AllocatedEntry::ShortString&& arName,
    const bnet::InnerData& arData) {
    void* pMem = bnet_impl_Memory_s_allocator(sizeof(bnet::AllocatedEntry));
    return new (pMem) bnet::AllocatedEntry(arId, static_cast<bnet::AllocatedEntry::ShortString&&>(arName), arData);
}
}   // namespace ns_bnet_impl_Memory_New_CreationClubAuthorData

// @f4 0x14262b860
namespace ns_bnet_impl_Memory_PlacementNew_Ugc {
namespace bnet_Ugc_CreationClubAuthorData_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

bnet_Ugc_CreationClubAuthorData_ctor::Entitlement* bnet_impl_Memory_PlacementNew_Ugc(void* ptr, const bnet_Ugc_CreationClubAuthorData_ctor::Entitlement& value)
{
    return ::new (ptr) bnet_Ugc_CreationClubAuthorData_ctor::Entitlement(value);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_Ugc

// @f4 0x14262ed50
namespace ns_bnet_impl_Memory_AllocateInstance_bnet_UgcListCategoriesResult {
// bnet_impl_Memory_AllocateInstance_bnet_UgcListCategoriesResult: calls the function the global bnet_impl_Memory_s_allocator points to with 0xf20.
// src: reasoned (name unknown)
extern void (*bnet_impl_Memory_s_allocator)(uint32_t a_value);

void bnet_impl_Memory_AllocateInstance_bnet_UgcListCategoriesResult()
{
    bnet_impl_Memory_s_allocator(0xf20);
}
}   // namespace ns_bnet_impl_Memory_AllocateInstance_bnet_UgcListCategoriesResult

// @f4 0x14262edb0
namespace ns_bnet_impl_Memory_Delete_bnet_UgcListCategoriesResult {

// The heap block and its two ends; giving it back also frees the object itself.
struct StateStorage {
    ~StateStorage();

    void* unk00;                     // 00
    void* unk08;                     // 08
    uint64_t unk10;                  // 10
};

struct ObjectState : StateStorage {
    ~ObjectState();

    void* unk18;                     // 18
};

void bnet_impl_FixedVector_ClearStaticBuffer_64_40(ObjectState* state);
void std_vector_clear_FixedString_64(ObjectState* state);
void std_vector_Tidy_FixedString_64(StateStorage* state);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

inline StateStorage::~StateStorage()
{
    std_vector_Tidy_FixedString_64(this);
    bnet_impl_detail_ToValue_ctor_helper(this);
}

inline ObjectState::~ObjectState()
{
    if (unk00 == unk08)
        bnet_impl_FixedVector_ClearStaticBuffer_64_40(this);
    else
        std_vector_clear_FixedString_64(this);
    unk18 = 0;
}

void bnet_impl_Memory_Deleter_bnet_UgcListCategoriesResult(ObjectState* state)
{
    if (state == 0)
        return;
    ObjectState* object = state;
    object->~ObjectState();
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_UgcListCategoriesResult

// @f4 0x14262ee00
namespace ns_bnet_impl_Memory_Deleter_bnet_UgcListCategoriesResult {

// The heap block and its two ends; giving it back also frees the object itself.
struct StateStorage {
    ~StateStorage();

    void* unk00;                     // 00
    void* unk08;                     // 08
    uint64_t unk10;                  // 10
};

struct ObjectState : StateStorage {
    ~ObjectState();

    void* unk18;                     // 18
};

void bnet_impl_FixedVector_ClearStaticBuffer_64_40(ObjectState* state);
void std_vector_clear_FixedString_64(ObjectState* state);
void std_vector_Tidy_FixedString_64(StateStorage* state);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

inline StateStorage::~StateStorage()
{
    std_vector_Tidy_FixedString_64(this);
    bnet_impl_detail_ToValue_ctor_helper(this);
}

inline ObjectState::~ObjectState()
{
    if (unk00 == unk08)
        bnet_impl_FixedVector_ClearStaticBuffer_64_40(this);
    else
        std_vector_clear_FixedString_64(this);
    unk18 = 0;
}

void bnet_impl_Memory_Deleter_bnet_UgcListCategoriesResult(ObjectState* state)
{
    if (state == 0)
        return;
    ObjectState* object = state;
    object->~ObjectState();
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_UgcListCategoriesResult

// @f4 0x14262f060
namespace ns_bnet_impl_Memory_New_bnet_UgcListCategoriesResult {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0xf20-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_bnet_UgcListCategoriesResult()
{
    void* memory = bnet_impl_Memory_s_allocator(0xf20);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_bnet_UgcListCategoriesResult

// @f4 0x142631020
namespace ns_bnet_impl_Memory_Delete_32_16 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free function

void std_vector_Tidy_FixedString_32(void* v); // std::vector::~vector

struct Vector
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear_FixedString_32(); // std::vector::clear
    ~Vector() { std_vector_Tidy_FixedString_32(this); }
};

struct Obj
{
    Vector items;
    unsigned __int64 count;
    ~Obj();
};

void bnet_impl_FixedVector_ClearStaticBuffer_32_16(Obj* self);

inline Obj::~Obj()
{
    if (items.empty())
        bnet_impl_FixedVector_ClearStaticBuffer_32_16(this);
    else
        items.std_vector_clear_FixedString_32();
    count = 0;
}

void bnet_impl_Memory_Delete_32_16(Obj* p)
{
    if (p)
    {
        p->~Obj();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_32_16

// @f4 0x142631070
namespace ns_bnet_impl_Memory_Deleter_32_16 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free function

void std_vector_Tidy_FixedString_32(void* v); // std::vector::~vector

struct Vector
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear_FixedString_32(); // std::vector::clear
    ~Vector() { std_vector_Tidy_FixedString_32(this); }
};

struct Obj
{
    Vector items;
    unsigned __int64 count;
    ~Obj();
};

void bnet_impl_FixedVector_ClearStaticBuffer_32_16(Obj* self);

inline Obj::~Obj()
{
    if (items.empty())
        bnet_impl_FixedVector_ClearStaticBuffer_32_16(this);
    else
        items.std_vector_clear_FixedString_32();
    count = 0;
}

void bnet_impl_Memory_Deleter_32_16(Obj* p)
{
    if (p)
    {
        p->~Obj();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_32_16

// @f4 0x1426312d0
namespace ns_bnet_impl_Memory_New_32_16 {
struct BufferBlock
{
    void* owner;
    BufferBlock* next;
    uint8_t* readPosition;
    uint8_t* writePosition;
    uint8_t storage[0x400];

    BufferBlock() : owner(0), next(0), readPosition(0), writePosition(0) {}
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

BufferBlock* bnet_impl_Memory_New_32_16()
{
    void* storage = bnet_impl_Memory_s_allocator(sizeof(BufferBlock));
    return storage ? new (storage) BufferBlock : 0;
}
}   // namespace ns_bnet_impl_Memory_New_32_16

// @f4 0x142631340
namespace ns_bnet_impl_Memory_PlacementNew_FixedString_32 {
// A bnet string with a 32-character inline buffer (FixedString<char, 32>); its move constructor is bnet_impl_detail_FixedString_ctor_char_32.
struct FixedString32;

FixedString32* bnet_impl_detail_FixedString_ctor_char_32(FixedString32* a_this, FixedString32& a_source);

struct FixedString32 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString32(FixedString32&& a_source) { bnet_impl_detail_FixedString_ctor_char_32(this, a_source); }
};

// Move-constructs a string into the memory at a_memory; returns it, or null when a_memory is null.
FixedString32* bnet_impl_Memory_PlacementNew_FixedString_32(void* a_memory, FixedString32&& a_source)
{
    return new (a_memory) FixedString32(static_cast<FixedString32&&>(a_source));
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_FixedString_32

// @f4 0x142633350
namespace ns_bnet_impl_Memory_Delete_Platform {
typedef void (*FreeFn)(void*);
extern FreeFn bnet_impl_detail_ToValue_ctor_helper;

struct FixedVectorHeader {
    void* m_first;
    void* m_last;
    void* m_end;
    unsigned __int64 m_size;
};

// src: reasoned
void bnet_impl_Memory_Delete_Platform(FixedVectorHeader* aVector)
{
    if (aVector != nullptr) {
        void* first = aVector->m_first;
        if (first != aVector->m_last) {
            aVector->m_last = first;
        }
        aVector->m_size = 0;
        if (first != nullptr) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            aVector->m_first = nullptr;
            aVector->m_last = nullptr;
            aVector->m_end = nullptr;
        }
        bnet_impl_detail_ToValue_ctor_helper(aVector);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_Platform

// @f4 0x1426333a0
namespace ns_bnet_impl_Memory_Deleter_Platform {
typedef void (*DataReleaser)(void* data);

extern "C" DataReleaser bnet_impl_detail_ToValue_ctor_helper;

struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

void bnet_impl_Memory_Deleter_Platform(ArrayBuffer* object)
{
    if (object == NULL)
        return;
    void* data = object->data;
    if (data != object->end)
        object->end = data;
    object->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        object->data = NULL;
        object->end = NULL;
        object->capacity = NULL;
    }
    bnet_impl_detail_ToValue_ctor_helper(object);
}
}   // namespace ns_bnet_impl_Memory_Deleter_Platform

// @f4 0x142633600
namespace ns_bnet_impl_Memory_New_Platform_10 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x48-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_Platform_10()
{
    void* memory = bnet_impl_Memory_s_allocator(0x48);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_Platform_10

// @f4 0x142634d90
namespace ns_bnet_impl_Memory_Delete_128_8 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);     // bnet free hook

// Stand-in for std::vector<bnet::_impl::FixedString<128,1,1,StdAllocator<char> >, StdAllocator<...> >
// (callee_names): its _Tidy (std_vector_Tidy_FixedString_128) is not in the symbol map, so the real <vector> cannot bind it.
struct FixedStringVector
{
    ~FixedStringVector() { std_vector_Tidy_FixedString_128(); }
    bool empty() const { return _Myfirst == _Mylast; }
    void std_vector_clear_FixedString_128();       // clear
    void std_vector_Tidy_FixedString_128();       // _Tidy

    void* _Myfirst;             // 0x00
    void* _Mylast;              // 0x08
    void* _Myend;               // 0x10
};

// bnet small-buffer vector of FixedString<128> (0xa0-byte elements): heap std::vector + count +
// inline element storage (same layout idea as bnet::_impl::_detail::FixedString).
struct FixedVector
{
    ~FixedVector() { clear(); }

    void clear()
    {
        if (m_data.empty())
            bnet_impl_FixedVector_ClearStaticBuffer_128_8();    // destroys the inline elements
        else
            m_data.std_vector_clear_FixedString_128();
        m_size = 0;
    }
    void bnet_impl_FixedVector_ClearStaticBuffer_128_8();

    FixedStringVector m_data;     // 0x00
    size_t m_size;                          // 0x18
    char m_buffer[0xa0];                    // 0x20
};

void bnet_impl_Memory_Delete_128_8(FixedVector* p)
{
    if (p)
    {
        p->~FixedVector();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_128_8

// @f4 0x142634de0
namespace ns_bnet_impl_Memory_Deleter_128_8 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free function

void std_vector_Tidy_FixedString_128(void* v); // std::vector::~vector

struct Vector
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear_FixedString_128(); // std::vector::clear
    ~Vector() { std_vector_Tidy_FixedString_128(this); }
};

struct Obj
{
    Vector items;
    unsigned __int64 count;
    ~Obj();
};

void bnet_impl_FixedVector_ClearStaticBuffer_128_8(Obj* self);

inline Obj::~Obj()
{
    if (items.empty())
        bnet_impl_FixedVector_ClearStaticBuffer_128_8(this);
    else
        items.std_vector_clear_FixedString_128();
    count = 0;
}

void bnet_impl_Memory_Deleter_128_8(Obj* p)
{
    if (p)
    {
        p->~Obj();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_128_8

// @f4 0x142634e30
namespace ns_bnet_impl_Memory_New_128_8 {
// The allocation hook this code uses.
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction bnet_impl_Memory_s_allocator;

// The header of a 0x520-byte block; it starts out cleared.
struct LargeBlock {
    LargeBlock() : unk00(0), unk08(0), unk10(0), unk18(0) {}

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// Allocates a 0x520-byte block from the hook and clears its header.
LargeBlock* bnet_impl_Memory_New_128_8() {
    return new (bnet_impl_Memory_s_allocator(0x520)) LargeBlock;
}
}   // namespace ns_bnet_impl_Memory_New_128_8

// @f4 0x142634ea0
namespace ns_bnet_impl_Memory_PlacementNew_FixedString_128_1 {
class Object;
void bnet_impl_detail_FixedString_ctor_char_128(Object* self);

class Object
{
public:
    Object() { bnet_impl_detail_FixedString_ctor_char_128(this); }
};

Object* bnet_impl_Memory_PlacementNew_FixedString_128_1(void* memory, void* unused)
{
    return new (memory) Object;
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_FixedString_128_1

// @f4 0x142636fa0
namespace ns_bnet_impl_Memory_Delete_UgcAuthor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);   // free routine

class Base_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy
{
public:
    ~Base_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy();
    char* m_first;      // 0x00
    char* m_last;       // 0x08
};

class Holder : public Base_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy
{
public:
    ~Holder() {}
};

class Node : public Holder
{
public:
    ~Node();
    void bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor();
    void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear();
    static void operator delete(void* p) { bnet_impl_detail_ToValue_ctor_helper(p); }

    char pad10[8];
    void* m_extra;      // 0x18
};

Node::~Node()
{
    if (m_first == m_last)
        bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor();
    else
        std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear();
    m_extra = 0;
}

void bnet_impl_Memory_Delete_UgcAuthor(Node* p)
{
    if (p)
    {
        p->~Node();
        Node::operator delete(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcAuthor

// @f4 0x142636ff0
namespace ns_bnet_impl_Memory_Deleter_UgcAuthor {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free function

void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy(void* v); // std::vector::~vector

struct Vector
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear(); // std::vector::clear
    ~Vector() { std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy(this); }
};

struct Obj
{
    Vector items;
    unsigned __int64 count;
    ~Obj();
};

void bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor(Obj* self);

inline Obj::~Obj()
{
    if (items.empty())
        bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor(this);
    else
        items.std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear();
    count = 0;
}

void bnet_impl_Memory_Deleter_UgcAuthor(Obj* p)
{
    if (p)
    {
        p->~Obj();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcAuthor

// @f4 0x142637040
namespace ns_bnet_impl_Memory_New_UgcAuthor_20 {
// The engine allocator the object is obtained from.  src: reasoned name
extern "C" void* (*bnet_impl_Memory_s_allocator)(uint32_t size);

// A large engine object whose first four pointer members are cleared.  src: reasoned name
struct AllocatedObject {
    void* field00;                        // 0x000
    void* field08;                        // 0x008
    void* field10;                        // 0x010
    void* field18;                        // 0x018
    unsigned char remainder[0x5c0 - 0x20];  // 0x020

    AllocatedObject()
        : field00(0)
        , field08(0)
        , field10(0)
        , field18(0)
    {
    }

    static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator((uint32_t)size); }
};

// Allocates and constructs the object.  src: reasoned name
AllocatedObject* bnet_impl_Memory_New_UgcAuthor_20()
{
    return new AllocatedObject();
}
}   // namespace ns_bnet_impl_Memory_New_UgcAuthor_20

// @f4 0x142637080
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_UgcAuthor {
struct OwnedBlock
{
    void* data;
    void* unk08;
    void* unk10;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_impl_Memory_PlacementDelete_bnet_UgcAuthor(OwnedBlock* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_UgcAuthor

// @f4 0x142638260
namespace ns_bnet_impl_Memory_Delete_UgcNotification {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_UgcNotification(void* apArg1);

void bnet_impl_Memory_Delete_UgcNotification(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_UgcNotification(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper_address);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UgcNotification

// @f4 0x142638290
namespace ns_bnet_impl_Memory_Deleter_UgcNotification {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_UgcNotification(void* apArg1);

void bnet_impl_Memory_Deleter_UgcNotification(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_UgcNotification(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper_address);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UgcNotification

// @f4 0x1426382c0
namespace ns_bnet_impl_Memory_New_UgcNotification_20 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x2820-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_UgcNotification_20()
{
    void* memory = bnet_impl_Memory_s_allocator(0x2820);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_UgcNotification_20

// @f4 0x1426397e0
namespace ns_bnet_impl_Memory_Delete_FixedVector_FixedString {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free function

void std_vector_Tidy_FixedString_10(void* v); // std::vector::~vector

struct Vector
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear_FixedString_10(); // std::vector::clear
    ~Vector() { std_vector_Tidy_FixedString_10(this); }
};

struct Obj
{
    Vector items;
    unsigned __int64 count;
    ~Obj();
};

void bnet_impl_FixedVector_ClearStaticBuffer_10_16(Obj* self);

inline Obj::~Obj()
{
    if (items.empty())
        bnet_impl_FixedVector_ClearStaticBuffer_10_16(this);
    else
        items.std_vector_clear_FixedString_10();
    count = 0;
}

void bnet_impl_Memory_Delete_FixedVector_FixedString(Obj* p)
{
    if (p)
    {
        p->~Obj();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_FixedVector_FixedString

// @f4 0x142639830
namespace ns_bnet_impl_Memory_Deleter_FixedVector_FixedString {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free function

void std_vector_Tidy_FixedString_10(void* v); // std::vector::~vector

struct Vector
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear_FixedString_10(); // std::vector::clear
    ~Vector() { std_vector_Tidy_FixedString_10(this); }
};

struct Obj
{
    Vector items;
    unsigned __int64 count;
    ~Obj();
};

void bnet_impl_FixedVector_ClearStaticBuffer_10_16(Obj* self);

inline Obj::~Obj()
{
    if (items.empty())
        bnet_impl_FixedVector_ClearStaticBuffer_10_16(this);
    else
        items.std_vector_clear_FixedString_10();
    count = 0;
}

void bnet_impl_Memory_Deleter_FixedVector_FixedString(Obj* p)
{
    if (p)
    {
        p->~Obj();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_FixedVector_FixedString

// @f4 0x142639880
namespace ns_bnet_impl_Memory_New_FixedVector_FixedString_10_16 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
struct Block {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block* InitBlock(Block* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x320-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block* bnet_impl_Memory_New_FixedVector_FixedString_10_16()
{
    void* memory = bnet_impl_Memory_s_allocator(0x320);
    return memory ? InitBlock(static_cast<Block*>(memory)) : 0;
}
}   // namespace ns_bnet_impl_Memory_New_FixedVector_FixedString_10_16

// @f4 0x1426398c0
namespace ns_bnet_impl_Memory_PlacementNew_FixedString_10 {
struct Base_bnet_impl_detail_FixedString_ctor_char_10
{
    Base_bnet_impl_detail_FixedString_ctor_char_10();
};

struct Obj : Base_bnet_impl_detail_FixedString_ctor_char_10
{
};

Obj* bnet_impl_Memory_PlacementNew_FixedString_10(void* p, void* unused)
{
    return new (p) Obj;
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_FixedString_10

// @f4 0x142645da0
namespace ns_bnet_impl_Memory_PlacementDelete_bnet_NetworkLoop_Connection {
struct ServiceState;
struct RequestState;
void bnet_HttpConnection_dtor(RequestState*);
void bnet_ConnectionInfo_Server_dtor(ServiceState*);
struct ServiceState {
    char serviceData[0xa68];
    ~ServiceState() { bnet_ConnectionInfo_Server_dtor(this); }
};
struct RequestState {
    void* request;
    ~RequestState() { bnet_HttpConnection_dtor(this); }
};
struct ServiceRequest {
    ServiceState service;
    RequestState request;
};
void bnet_impl_Memory_PlacementDelete_bnet_NetworkLoop_Connection(ServiceRequest* item) {
    if (item) item->~ServiceRequest();
}
}   // namespace ns_bnet_impl_Memory_PlacementDelete_bnet_NetworkLoop_Connection

// @f4 0x142645de0
namespace ns_bnet_impl_Memory_PlacementNew_Connection {
void bnet_ConnectionInfo_Server_ctor(void*, void*);
void bnet_HttpConnection_ctor(void*, void*);
void FUN_cleanup_base(void*);
void FUN_cleanup_member(void*);

struct Base
{
    Base(void* source) { bnet_ConnectionInfo_Server_ctor(this, source); }
    ~Base() { FUN_cleanup_base(this); }
};

struct Member
{
    Member(void* target, void* source) { bnet_HttpConnection_ctor(target, source); }
    ~Member() { FUN_cleanup_member(this); }
};

struct Connection
{
    Base base;
    uint8_t pad[0xa67];
    Member member;

    Connection(Connection* target, Connection* source) : base(source), member(&target->member, &source->member) {}
};

int64_t bnet_impl_Memory_PlacementNew_Connection(int64_t a1, int64_t a2)
{
    return (int64_t)::new ((void*)a1) Connection((Connection*)a1, (Connection*)a2);
}
}   // namespace ns_bnet_impl_Memory_PlacementNew_Connection

// @f4 0x142647c20
namespace ns_bnet_impl_Memory_Delete_bnet_WinHttpTransport {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_WinHttpTransport(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_WinHttpTransport

// @f4 0x142647c50
namespace ns_bnet_impl_Memory_Deleter_bnet_WinHttpTransport {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_WinHttpTransport(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_WinHttpTransport

// @f4 0x142647c80
namespace ns_bnet_impl_Memory_New_WinHttpTransport {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

namespace bnet_WinHttpTransport_ctor {
struct Obj {
    Obj(void* a1, void* a2, void* local);
};
}

namespace {
struct Stack {
    unsigned __int64 value;
    unsigned char flag;
};
}

// bnet_impl_Memory_New_WinHttpTransport: allocate a 0x3030-byte object, build a conditional stack
// argument from the source, and construct the object in place.
// src: reasoned
void* bnet_impl_Memory_New_WinHttpTransport(void* a1, void* a2, Stack* src)
{
    Stack s;
    return new (bnet_impl_Memory_s_allocator(0x3030)) bnet_WinHttpTransport_ctor::Obj(
        a1, a2, (s.flag = src->flag, s.flag ? (s.value = src->value, &s) : &s));
}
}   // namespace ns_bnet_impl_Memory_New_WinHttpTransport

// @f4 0x142649ba0
namespace ns_bnet_impl_Memory_AllocateInstance_CallbackWrapper {
// bnet_impl_Memory_AllocateInstance_CallbackWrapper: calls the function the global bnet_impl_Memory_s_allocator_address points to with 0xe88.
// src: reasoned (name unknown)
extern void (*bnet_impl_Memory_s_allocator_address)(uint32_t a_value);

void bnet_impl_Memory_AllocateInstance_CallbackWrapper()
{
    bnet_impl_Memory_s_allocator_address(0xe88);
}
}   // namespace ns_bnet_impl_Memory_AllocateInstance_CallbackWrapper

// @f4 0x142649d00
namespace ns_bnet_impl_Memory_Delete_lambda_588386b9 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_lambda_588386b9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_lambda_588386b9

// @f4 0x142649d30
namespace ns_bnet_impl_Memory_Deleter_lambda_588386b9 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_lambda_588386b9(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_lambda_588386b9

// @f4 0x142649d80
extern "C" __declspec(dllimport) void* __stdcall bnet_impl_Memory_s_allocator(int);

void bnet_CallbackWrapper_ctor_5(void*, void*);

void bnet_impl_Memory_New_lambda_588386b9(void* apArg1)
{
    void* result = bnet_impl_Memory_s_allocator(0xe88);
    if (result != 0)
    {
        bnet_CallbackWrapper_ctor_5(result, apArg1);
    }
}

// @f4 0x142649db0
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_SessionAuthResult_4 {
// src: PC_PDB_2019 0x142649db0
// bnet CallbackWrapper<Callback<SessionAuthResult,HttpResponseInfo>,lambda_588386b9>::Clone

extern "C" {
    extern void* (*const bnet_impl_Memory_s_allocator_address)(size_t);
    void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(void* self, void const* src) throw(...);
    char bnet_CallbackWrapper_vftable_lambda_588386b9[]; // CallbackWrapper vftable, from RTTI
}

namespace bnet {

struct CW {
    char m_pad[0xe70];
    void* f_e70;
    void* f_e78;
    void* f_e80;
    CW(const CW& src) throw(...)
    {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &src);
        *(void**)this = bnet_CallbackWrapper_vftable_lambda_588386b9;
        f_e70 = src.f_e70;
        f_e78 = src.f_e78;
        f_e80 = src.f_e80;
    }
};

namespace _impl {

class Memory {
public:
    template <class T, class Arg>
    static T* New(const Arg& arg1) {
        void* ptr = bnet_impl_Memory_s_allocator_address(sizeof(T));
        return new (ptr) T(arg1);
    }
};

} // namespace _impl
} // namespace bnet

template bnet::CW* bnet::_impl::Memory::New<bnet::CW, bnet::CW const&>(bnet::CW const& arg1);
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_SessionAuthResult_4

// @f4 0x14264c2e0
namespace ns_bnet_impl_Memory_New_SessionRefreshRequest {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_SessionRefreshRequest_ctor { public: _bnet_SessionRefreshRequest_ctor(void*,void*,void*,int,void*); };
_bnet_SessionRefreshRequest_ctor* bnet_impl_Memory_New_SessionRefreshRequest(void* const& first,void* second,void* const& third,const int& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22670)) _bnet_SessionRefreshRequest_ctor(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_SessionRefreshRequest

// @f4 0x14264c370
namespace ns_bnet_impl_Memory_New_SessionResumeRequest_SessionAuthResult {
// src: reasoned name, twin of CreateSessionResumeTokenRequest (0x1426bda70); the constructed object's vtable is
// ??_7SessionResumeRequest@bnet@@6B@ (path "/login/token-login").
// Allocates a Bethesda.net session-resume request (0x22670 bytes) with the bnet allocation hook and constructs it.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace bnet_SessionResumeRequest_ctor
    {
        // bnet::SessionResumeRequest; its constructor is unnamed in the symbol map.
        struct SessionResumeRequest
        {
            SessionResumeRequest(void* apSession, void* apToken, void* apCallback);
            char data[0x22670];
        };
    }
    using bnet_SessionResumeRequest_ctor::SessionResumeRequest;
}

bnet::SessionResumeRequest* CreateSessionResumeRequest(void* const* apSession, void* apToken, void* apCallback)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet::SessionResumeRequest)))
        bnet::SessionResumeRequest(*apSession, apToken, apCallback);
}
}   // namespace ns_bnet_impl_Memory_New_SessionResumeRequest_SessionAuthResult

// @f4 0x14264cff0
namespace ns_bnet_impl_Memory_AllocateInstance_bnet_std {
// bnet_impl_Memory_AllocateInstance_bnet_std: calls the function the global bnet_impl_Memory_s_allocator points to with 0x460.
// src: reasoned (name unknown)
extern void (*bnet_impl_Memory_s_allocator)(uint32_t a_value);

void bnet_impl_Memory_AllocateInstance_bnet_std()
{
    bnet_impl_Memory_s_allocator(0x460);
}
}   // namespace ns_bnet_impl_Memory_AllocateInstance_bnet_std

// @f4 0x14264d000
namespace ns_bnet_impl_Memory_AllocateInstance_FixedVector {
// bnet_impl_Memory_AllocateInstance_FixedVector: calls the function the global bnet_impl_Memory_s_allocator points to with 0x470.
// src: reasoned (name unknown)
extern void (*bnet_impl_Memory_s_allocator)(uint32_t a_value);

void bnet_impl_Memory_AllocateInstance_FixedVector()
{
    bnet_impl_Memory_s_allocator(0x470);
}
}   // namespace ns_bnet_impl_Memory_AllocateInstance_FixedVector

// @f4 0x14264d010
namespace ns_bnet_impl_Memory_AllocateInstance_bnet_ListRequiredLegalDocumentsRequest {
// bnet_impl_Memory_AllocateInstance_bnet_ListRequiredLegalDocumentsRequest: calls the function the global bnet_impl_Memory_s_allocator points to with 0x22668.
// src: reasoned (name unknown)
extern void (*bnet_impl_Memory_s_allocator)(uint32_t a_value);

void bnet_impl_Memory_AllocateInstance_bnet_ListRequiredLegalDocumentsRequest()
{
    bnet_impl_Memory_s_allocator(0x22668);
}
}   // namespace ns_bnet_impl_Memory_AllocateInstance_bnet_ListRequiredLegalDocumentsRequest

// @f4 0x14264d230
namespace ns_bnet_impl_Memory_Delete_bnet_std_ListLegalDocumentsFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_std_ListLegalDocumentsFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264d260
namespace ns_bnet_impl_Memory_Delete_LegalDocument_ListLegalDocumentsFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_LegalDocument_ListLegalDocumentsFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264d290
namespace ns_bnet_impl_Memory_Delete_bnet_FileDownloader {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_bnet_FileDownloader(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_FileDownloader

// @f4 0x14264d2c0
namespace ns_bnet_impl_Memory_Deleter_bnet_std_ListLegalDocumentsFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_std_ListLegalDocumentsFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264d2f0
namespace ns_bnet_impl_Memory_Deleter_LegalDocument_ListLegalDocumentsFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_LegalDocument_ListLegalDocumentsFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264d320
namespace ns_bnet_impl_Memory_Deleter_bnet_FileDownloader {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_bnet_FileDownloader(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_FileDownloader

// @f4 0x14264d350
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_5 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class ListLegalDocumentsFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ListLegalDocumentsFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_5(const BoundCallback* callback)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_5

// @f4 0x14264d3f0
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_6 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern void* bnet_CallbackBind_vftable_bnet_std_ListLegalDocumentsFlow[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    Sub1 s1;
    uint8_t pad28[8];
    Sub2 s2;
    uint8_t pad40[0x200];
    Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_bnet_std_ListLegalDocumentsFlow;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_6

// @f4 0x14264d4a0
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_7 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_LegalDocument[];
    extern void* bnet_CallbackBind_vftable_LegalDocument_ListLegalDocumentsFlow[];
}

struct Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    Zero3() : q0(0), q1(0), q2(0) {}
};

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    Zero3 z;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(const Base& o)
        : vtbl(bnet_Callback_vftable_LegalDocument), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(const CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_LegalDocument_ListLegalDocumentsFlow;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_7

// @f4 0x14264d550
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_8 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_LegalDocument[];
    extern void* bnet_CallbackBind_vftable_LegalDocument_ListLegalDocumentsFlow[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_LegalDocument), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_LegalDocument_ListLegalDocumentsFlow;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* MoveClone();
};

CallbackBind* CallbackBind::MoveClone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_8

// @f4 0x14264d610
namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Country {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
class _bnet_ListRequiredLegalDocumentsRequest_ctor { public: _bnet_ListRequiredLegalDocumentsRequest_ctor(void*,unsigned int,unsigned int,void*); };
_bnet_ListRequiredLegalDocumentsRequest_ctor* bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Country(void* first,const unsigned int& second,const unsigned int& third,void* fourth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_ListRequiredLegalDocumentsRequest_ctor(first,second,third,fourth);
}
}   // namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Country

// @f4 0x14264d690
namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Language_Country {
class Obj_bnet_ListRequiredLegalDocumentsRequest_ctor_Language
{
public:
    Obj_bnet_ListRequiredLegalDocumentsRequest_ctor_Language(void* a1, uint32_t a2, uint32_t a3, uint32_t a4, void* a5);
    char storage[0x22668];
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

Obj_bnet_ListRequiredLegalDocumentsRequest_ctor_Language* bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Language_Country(void* a1, const uint32_t& a2, const uint32_t& a3, const uint32_t& a4, void* a5)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_ListRequiredLegalDocumentsRequest_ctor_Language))) Obj_bnet_ListRequiredLegalDocumentsRequest_ctor_Language(a1, a2, a3, a4, a5);
}
}   // namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Language_Country

// @f4 0x14264d720
namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Language_Legal {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Language_Legal: allocate a 0x22668-byte object and construct it in place.
// src: reasoned (twin of bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Language_Country)
namespace bnet_ListRequiredLegalDocumentsRequest_ctor_Language_Legal_DocumentFormat {
struct Obj {
    Obj(void* p1, unsigned int d2, void* p3, unsigned int d4, unsigned int d5, void* p6);
};
}

void* bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Language_Legal(void* p1, int* p2, void* p3, int* p4, int* p5, void* p6)
{
    bnet_ListRequiredLegalDocumentsRequest_ctor_Language_Legal_DocumentFormat::Obj* o = new (bnet_impl_Memory_s_allocator(0x22668))
        bnet_ListRequiredLegalDocumentsRequest_ctor_Language_Legal_DocumentFormat::Obj(p1, (unsigned int)*p2, p3, (unsigned int)*p4, (unsigned int)*p5, p6);
    return o;
}
}   // namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_GlobalInfo_Language_Legal

// @f4 0x14264d7c0
namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Country {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _bnet_ListRequiredLegalDocumentsRequest_ctor_User { public: _bnet_ListRequiredLegalDocumentsRequest_ctor_User(void*,void*,int,int,void*); };
_bnet_ListRequiredLegalDocumentsRequest_ctor_User* bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Country(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(bnet_impl_Memory_s_allocator(0x22668)) _bnet_ListRequiredLegalDocumentsRequest_ctor_User(first,second,third,fourth,fifth);
}
}   // namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Country

// @f4 0x14264d850
namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Language_Country {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

// bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Language_Country: allocate a 0x22668-byte object and construct it in place.
// src: reasoned
namespace bnet_ListRequiredLegalDocumentsRequest_ctor_User_Language {
struct Obj {
    Obj(void* p1, void* p2, unsigned int d3, unsigned int d4, unsigned int d5, void* p6);
};
}

void* bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Language_Country(void* p1, void* p2, int* p3, int* p4, int* p5, void* p6)
{
    bnet_ListRequiredLegalDocumentsRequest_ctor_User_Language::Obj* o = new (bnet_impl_Memory_s_allocator(0x22668))
        bnet_ListRequiredLegalDocumentsRequest_ctor_User_Language::Obj(p1, p2, (unsigned int)*p3, (unsigned int)*p4, (unsigned int)*p5, p6);
    return o;
}
}   // namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Language_Country

// @f4 0x14264d8f0
namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Language_Legal {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn bnet_impl_Memory_s_allocator;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace bnet_ListRequiredLegalDocumentsRequest_ctor_User_Legal_DocumentFormat {
struct ListRequiredLegalDocumentsRequest {
    char storage[0x22668];
    ListRequiredLegalDocumentsRequest(void* user, void* info, unsigned int language,
                                      void* format, unsigned int country,
                                      unsigned int platform, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::ListRequiredLegalDocumentsRequest>  // src: PDB 1.10.155
void* bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Language_Legal(void* user, void* info, unsigned int* language,
                    void* format, unsigned int* country, unsigned int* platform,
                    void* callback)
{
    void* memory = (void*)bnet_impl_Memory_s_allocator(0x22668);
    return new (memory) bnet_ListRequiredLegalDocumentsRequest_ctor_User_Legal_DocumentFormat::ListRequiredLegalDocumentsRequest(
        user, info, *language, format, *country, *platform, callback);
}
}   // namespace ns_bnet_impl_Memory_New_ListRequiredLegalDocumentsRequest_User_GlobalInfo_Language_Legal

// @f4 0x14264fbf0
namespace ns_bnet_impl_Memory_Delete_bnet_AccountLinkingResult {
// The heap release routine the game reaches through this global slot.
extern unsigned __int64 bnet_impl_detail_ToValue_ctor_helper;

// A heap block owned by the object: the allocation plus its bookkeeping.
struct OwnedBlock
{
    void* data;
    unsigned __int64 count;
    unsigned __int64 capacity;
};

struct OwnerObject
{
    OwnedBlock primary;                // 0x000
    char pad_18[0x460];                // 0x018
    OwnedBlock secondary;              // 0x478
};

// Frees both owned blocks and then the object itself; a null object is ignored.
void bnet_impl_Memory_Delete_bnet_AccountLinkingResult(OwnerObject* self)
{
    if (self != nullptr)
    {
        if (self->secondary.data != nullptr)
        {
            ((void (*)(void*))bnet_impl_detail_ToValue_ctor_helper)(self->secondary.data);
            self->secondary.data = nullptr;
            self->secondary.count = 0;
            self->secondary.capacity = 0;
        }
        if (self->primary.data != nullptr)
        {
            ((void (*)(void*))bnet_impl_detail_ToValue_ctor_helper)(self->primary.data);
            self->primary.data = nullptr;
            self->primary.count = 0;
            self->primary.capacity = 0;
        }
        ((void (*)(void*))bnet_impl_detail_ToValue_ctor_helper)(self);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_bnet_AccountLinkingResult

// @f4 0x14264fc60
namespace ns_bnet_impl_Memory_Deleter_bnet_AccountLinkingResult {
// Same code as 0x14019c020 (matched). Original name unknown.
void bnet_impl_Memory_Delete_bnet_AccountLinkingResult();

void bnet_impl_Memory_Deleter_bnet_AccountLinkingResult(void)
{
    bnet_impl_Memory_Delete_bnet_AccountLinkingResult();
    return;
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_AccountLinkingResult

// @f4 0x14264fc70
namespace ns_bnet_impl_Memory_New_AccessToken {
extern "C" void* (*bnet_impl_Memory_s_allocator)(unsigned long long);

struct LocalFixedString {
    LocalFixedString(LocalFixedString&&);
    unsigned char m_pad[0x470];
};

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {


template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(FixedString&&);
    unsigned char m_pad[0x420];
};
}}}

typedef bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> > FS1024;

// The first string together with the number behind it.
struct MsgHead {
    LocalFixedString m_text;
    unsigned int          m_field;

    MsgHead(MsgHead&& other)
      : m_text(static_cast<LocalFixedString&&>(other.m_text)),
        m_field(other.m_field) {}
    ~MsgHead();
};

struct Msg {
    MsgHead m_head;
    unsigned int m_pad;
    FS1024  m_str;

    Msg(MsgHead&& a, FS1024&& b)
      : m_head(static_cast<MsgHead&&>(a)),
        m_str(static_cast<FS1024&&>(b)) {}
};


// src: reasoned
Msg* bnet_impl_Memory_New_AccessToken(MsgHead&& a, FS1024&& b)
{
    return new (bnet_impl_Memory_s_allocator(0x898)) Msg(static_cast<MsgHead&&>(a), static_cast<FS1024&&>(b));
}
}

// @f4 0x1426514c0
namespace ns_bnet_impl_Memory_Delete_UniquePtr_BeamUserData {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_BeamUserData(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_BeamUserData

// @f4 0x1426514f0
namespace ns_bnet_impl_Memory_Delete_LegalDocument_AccountQuickCreateFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_LegalDocument_AccountQuickCreateFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_LegalDocument_AccountQuickCreateFlow

// @f4 0x142651520
namespace ns_bnet_impl_Memory_Delete_BeamUserData_AccountQuickCreateFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_BeamUserData_AccountQuickCreateFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_BeamUserData_AccountQuickCreateFlow

// @f4 0x142651550
namespace ns_bnet_impl_Memory_Delete_FixedVector_LegalDocument {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_LegalDocument(void* apArg1);

void bnet_impl_Memory_Delete_FixedVector_LegalDocument(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_LegalDocument(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_FixedVector_LegalDocument

// @f4 0x142651580
namespace ns_bnet_impl_Memory_Delete_bnet_BeamAuthResult {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct OwnedPointer
{
    ~OwnedPointer()
    {
        if (release)
            release(pointer);
        pointer = 0;
    }

    void* pointer;
    void (*release)(void*);
};

struct CallbackHolder
{
    OwnedPointer owner;
    OwnedPointer callback;
};

void bnet_impl_Memory_Delete_bnet_BeamAuthResult(CallbackHolder* holder)
{
    if (holder == 0) {
        return;
    }
    holder->~CallbackHolder();
    bnet_impl_detail_ToValue_ctor_helper(holder);
}

}   // namespace ns_bnet_impl_Memory_Delete_bnet_BeamAuthResult

// @f4 0x1426515e0
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_BeamUserData {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_BeamUserData(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_BeamUserData

// @f4 0x142651610
namespace ns_bnet_impl_Memory_Deleter_LegalDocument_AccountQuickCreateFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_LegalDocument_AccountQuickCreateFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_LegalDocument_AccountQuickCreateFlow

// @f4 0x142651640
namespace ns_bnet_impl_Memory_Deleter_BeamUserData_AccountQuickCreateFlow {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_BeamUserData_AccountQuickCreateFlow(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(object);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_BeamUserData_AccountQuickCreateFlow

// @f4 0x142651670
namespace ns_bnet_impl_Memory_Deleter_FixedVector_LegalDocument {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_LegalDocument(void* apArg1);

void bnet_impl_Memory_Deleter_FixedVector_LegalDocument(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_impl_FixedVector_dtor_LegalDocument(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
        func(apArg1);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_FixedVector_LegalDocument

// @f4 0x1426516a0
namespace ns_bnet_impl_Memory_Deleter_bnet_BeamAuthResult {
// Deletes a bnet object holding two {data, release} pairs (released in reverse order) with the bnet free.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

struct ReleaseSlot
{
    void* data;
    void (*release)(void* data);
    ~ReleaseSlot()
    {
        if (release)
            release(data);
        data = 0;
    }
};

struct Object
{
    ReleaseSlot first;
    ReleaseSlot second;
};

void bnet_impl_Memory_Deleter_bnet_BeamAuthResult(Object* p)
{
    if (p)
    {
        p->~Object();
        bnet_impl_detail_ToValue_ctor_helper(p);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_bnet_BeamAuthResult

// @f4 0x142651700
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_9 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_LegalDocument[];
    extern void* bnet_CallbackBind_vftable_LegalDocument_AccountQuickCreateFlow[];
}

struct Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    Zero3() : q0(0), q1(0), q2(0) {}
};

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    Zero3 z;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(const Base& o)
        : vtbl(bnet_Callback_vftable_LegalDocument), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(const CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_LegalDocument_AccountQuickCreateFlow;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_9

// @f4 0x1426517b0
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_10 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_LegalDocument[];
    extern void* bnet_CallbackBind_vftable_LegalDocument_AccountQuickCreateFlow[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_LegalDocument), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_LegalDocument_AccountQuickCreateFlow;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* MoveClone();
};

CallbackBind* CallbackBind::MoveClone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_10

// @f4 0x142651870
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_11 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_BeamUserData[];
    extern void* bnet_CallbackBind_vftable_BeamUserData[];
}

struct Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    Zero3() : q0(0), q1(0), q2(0) {}
};

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    Zero3 z;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(const Base& o)
        : vtbl(bnet_Callback_vftable_BeamUserData), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(const CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_BeamUserData;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* Clone();
};

CallbackBind* CallbackBind::Clone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_11

// @f4 0x142651920
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_12 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_BeamUserData[];
    extern void* bnet_CallbackBind_vftable_BeamUserData[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_BeamUserData), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct CallbackBind : public Base {
    Tail tail;

    CallbackBind(CallbackBind& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_BeamUserData;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    CallbackBind* MoveClone();
};

CallbackBind* CallbackBind::MoveClone() {
    return new CallbackBind(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_12
