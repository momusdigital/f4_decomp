#include "f4_common.h"
#include <memory>
#include <new>
#include "shared/CbBase.h"


struct ArrayView
{
    ArrayView(const void* data, unsigned __int64 size) : m_data(data), m_size(size) {}
    const void* m_data;
    unsigned __int64 m_size;
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned int size);   // SDK alloc

namespace bnet_std
{
struct void_t {};
}

namespace bnet
{
typedef void (*Deleter)(void*);

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};

namespace Ugc
{
class RefreshEntitlementRequest
{
public:
    RefreshEntitlementRequest(const void* uploader, const void* user, ::ArrayView ids, const void* callback);
};
}
using Ugc::RefreshEntitlementRequest;
}

namespace bnet
{
namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
{
class RequestOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    explicit RequestOwner(RefreshEntitlementRequest* ptr);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::RequestOwner;

namespace bnet_TransportFactory_Create
{
class HttpOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    HttpOwner(RequestOwner&& other, ConvertTag tag = ConvertTag());
    ~HttpOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using bnet_TransportFactory_Create::HttpOwner;

namespace bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport
{
class RequestPtr
{
public:
    void* m_ptr;
    Deleter m_deleter;
    RequestPtr(HttpOwner&& other);
    RequestPtr(const RequestPtr& other);
    ~RequestPtr();
};
}
using bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport::RequestPtr;

struct Range
{
    Range() : m_first(-1), m_last(-1) {}
    int m_first;
    int m_last;
};

struct ShortText
{
    ShortText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x208];
};

struct LongText
{
    LongText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x200];
};

class HttpResponseInfo
{
public:
    __int64 m_code;
};

template <class R, class I>
class Callback : public CbBase
{
public:
    typedef R Result;
    Callback() : m_unk08(-1), m_unk10(false), m_unk18(0) {}
    virtual ~Callback() {}
    virtual void Invoke(R& result, I info) = 0;

    __int64 m_unk08;
    bool m_unk10;
    R m_result;
    __int64 m_unk18;
    Range m_unk20;
    __int64 m_unk28;
    ShortText m_text30;
    LongText m_text240;
};

template <class C, class O>
class CallbackBind : public C
{
public:
    typedef typename C::Result R;
    typedef void (O::*Method)(R& result, HttpResponseInfo info);

    CallbackBind(O* obj, Method method) : m_obj(obj), m_method(method) {}
    virtual void Invoke(R& result, HttpResponseInfo info) {}

    O* m_obj;
    Method m_method;
};

class Job
{
public:
    virtual void V0();
    __int64 m_unk08;
    __int64 m_unk10;
};

class IJobCollection
{
public:
    virtual void Add(RequestPtr request);
};

struct Uploader;

struct UploaderRef
{
    std::shared_ptr<Uploader> bnet_UserProvider_GetUser();
};

struct ResultPtr
{
    void* m_ptr;
    Deleter m_deleter;

    void Swap(ResultPtr& other)
    {
        Deleter deleter = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = deleter;
        void* ptr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = ptr;
    }
    void Release()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};

struct Operation
{
    char m_unk00[0x10];
    bool m_armed;               // 10
    ResultPtr m_result;         // 18
    unsigned __int64 m_error;   // 28

    void SetResult(ResultPtr& result)
    {
        m_armed = true;
        m_result.Swap(result);
        result.Release();
    }
    void bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet_2(void* info);
};

struct IdArray
{
    const void* Data() { return m_begin != m_end ? m_begin : m_inline; }
    ArrayView View()
    {
        unsigned __int64 size = m_size;
        return ArrayView(Data(), size);
    }
    const char* m_begin;
    const char* m_end;
    const char* m_unk10;
    unsigned __int64 m_size;
    char m_inline[0x10];
};

class UgcMtxPurchaseFlow : public Job, public IJobCollection
{
public:
    void OnPurchaseCompleted(void* sender, ResultPtr& result, unsigned __int64 error, void* info);
    void OnUgcRefreshCompleted(bnet_std::void_t& result, HttpResponseInfo info);
    void OnCompletion();

    char m_unk20[0x130];
    Operation* m_operation;     // 150
    __int64 m_unk158;
    UploaderRef m_uploader;     // 160
    char m_unk161[0xf];
    char m_user[0x128];         // 170
    IdArray m_ids;              // 298
    char m_unk2c8[0x14];
    float m_progress;           // 2dc
};

typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, UgcMtxPurchaseFlow> RefreshCallback;

template <class T, unsigned int Size, class A1, class A2, class A3, class A4>
__forceinline T* New(const A1& a1, const A2& a2, const A3& a3, const A4& a4)
{
    return new (bnet_impl_Memory_s_allocator(Size)) T(a1, a2, a3, &a4);
}
}

// src: RTTI (class name from the CallbackBind vtable this method installs)
void bnet::UgcMtxPurchaseFlow::OnPurchaseCompleted(void* sender, ResultPtr& result, unsigned __int64 error, void* info)
{
    if (!error)
    {
        m_progress = 0.5f;
        m_operation->SetResult(result);
        std::shared_ptr<Uploader> uploader = m_uploader.bnet_UserProvider_GetUser();
        if (uploader)
        {
            Add(HttpOwner(RequestOwner(New<Ugc::RefreshEntitlementRequest, 0x22668>(
                uploader.get(), m_user, m_ids.View(), RefreshCallback(this, &UgcMtxPurchaseFlow::OnUgcRefreshCompleted)))));
        }
        else
        {
            m_operation->m_error = 0x2000000000003;
            m_operation->bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet_2(info);
            OnCompletion();
        }
    }
    else
    {
        m_operation->m_error = error;
        m_operation->bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet_2(info);
        OnCompletion();
    }
}
