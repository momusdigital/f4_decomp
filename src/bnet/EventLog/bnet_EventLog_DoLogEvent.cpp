#include "f4_common.h"

#include <windows.h>
#include <vector>

// The game's allocation hooks: the request objects of this unit are built in memory they hand out.
extern void* (*bnet_impl_Memory_s_allocator)(size_t uiSize);

// Slots from the callback base vtable (slot 1 is the call entry point).
struct CbBase
{
    virtual ~CbBase();
    virtual void Call();
};

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
// The callback passes the error on as a 64-bit value.
enum BNetError : uint64_t;

class HttpResponseInfo;
class Job;

template<class T> class UniquePtr
{
public:
    UniquePtr(UniquePtr&& kOther) : pObject(kOther.pObject), pDeleter(kOther.pDeleter)
    {
        kOther.pObject = 0;
        kOther.pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* operator->() const { return pObject; }

    T* pObject;
    void (*pDeleter)(T*);
};

template<class Result, class Info> class Callback : public ::CbBase
{
public:
    virtual UniquePtr<::CbBase> BaseClone() const;
    virtual void UnknownVirtual18();
    virtual UniquePtr<Callback> Clone() const;

    uint64_t uiOperationId;
    uint64_t uiUnknown10;
    BNetError eError;
};

namespace ta { struct ThreadSafe; }

template<class T> class IProducerConsumerQueue
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void Enqueue(T&& kItem);
};

template<class T, class Policy> class ProducerConsumerQueue : public IProducerConsumerQueue<T> {};

namespace _impl
{
template<class T> class StdAllocator
{
};

template<class T, unsigned N> struct FixedVector
{
    std::vector<T> overflow;
    size_t count;
    T entries[N];
};

namespace _detail
{
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator> class FixedString;
template<class Allocator> class FixedString<char, 256, false, false, Allocator>
{
    uint64_t uiUnknown00;
    size_t length;
    char text[256];
};
}
}

struct NetworkError
{
    uint64_t code;
    _impl::_detail::FixedString<char, 256, false, false, _impl::StdAllocator<char> > message;
};

template<class T> struct IDispenser { virtual void UnknownVirtual00(); };
struct IHttpConnectionProvider
{
    virtual bool CanConnect(uint32_t uiId);
};
struct IJobCollection { virtual void UnknownVirtual00(); };

// src: PDB 1.10.155 bnet::AsyncOperationProxy: the operation handle the request queue hands back
struct AsyncOperationProxy
{
    ~AsyncOperationProxy();
    void* pUnknown00;
    uint64_t uiUnknown08;
    void* pUnknown10;
    uint64_t uiUnknown18;
};

class BaseHttpRequest
{
};

// src: PDB 1.10.155 bnet::Network: the request queue a new request is pushed to
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection
{
public:
    _impl::FixedVector<NetworkError, 3> errors;
    CRITICAL_SECTION errorLock;
    bool winsockStarted;
    ProducerConsumerQueue<UniquePtr<::CbBase>, ta::ThreadSafe> callbacks;
    char m_pad0[0x1a6f0 - 0x3b8];
    char m_emptyName[1];

    AsyncOperationProxy Push(UniquePtr<BaseHttpRequest>&& arRequest);
};

// src: PDB 1.10.155 bnet::Network instance
extern Network* bnet_g_bnet;

// src: PDB 1.10.155 bnet::GlobalInfo: the process-wide bnet state handle
class GlobalInfo
{
};

// src: PDB 1.10.155 bnet::Product: the product block of the global info
class Product
{
public:
    char m_unknown000[0x590];
    unsigned __int64 uiProductId;
    char m_unknown598[0x10];
    char szName[1];
};

namespace EventLog
{
// src: reasoned (the event timestamp the log request carries)
struct EventTime
{
    __int64 m_ticks;
};

// src: PDB 1.10.155 bnet::EventLog::LogEventRequest: the queued request that reports one event
struct LogEventRequest : BaseHttpRequest
{
    LogEventRequest(void const* pAllocator, unsigned __int64 uiProductId, unsigned __int64 uiProductName,
        unsigned __int64 uiEventType, unsigned __int64 uiOperationId, unsigned __int64 uiTime,
        char const* pszDataA, char const* pszDataB, CbBase const& arCallback);

    char m_body[0x23628];
};
}
}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LogCallback;
typedef bnet::UniquePtr<bnet::BaseHttpRequest> RequestPtr;

// src: PDB 1.10.155 bnet::AsyncOperationProxy::AsyncOperationProxy(void)
bnet::AsyncOperationProxy bnet_AsyncOperationProxy_ctor_2();

// src: PDB 1.10.155 bnet::GlobalInfo::GetProduct
extern bnet::Product* bnet_GlobalInfo_GetProduct(bnet::GlobalInfo* pInfo);

// src: PDB 1.10.155 bnet::_impl::StringUtil::CodePointLength
extern size_t bnet_impl_StringUtil_CodePointLength_char(char* pszText);

// src: PDB 1.10.155 bnet::_impl::UniquePtrFactory::Create<bnet::BaseHttpRequest>
extern RequestPtr bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::BaseHttpRequest* pRequest);

// src: PDB 1.10.155 bnet::EventLog::anonymous_namespace::DoLogEvent
bnet::AsyncOperationProxy bnet_EventLog_DoLogEvent_chrono(unsigned __int64 uiEventType, unsigned __int64 uiOperationId,
    bnet::EventLog::EventTime kTime, char* pszDataA, char* pszDataB, LogCallback& arCallback)
{
    if (!bnet::bnet_g_bnet->CanConnect(14))
    {
        bnet::UniquePtr<LogCallback> pResult = arCallback.Clone();
        pResult->eError = bnet::BNetError(0x1000000000001);
        pResult->uiOperationId = (uint64_t)-3;
        {
            bnet::UniquePtr<::CbBase> pPosted(
                reinterpret_cast<bnet::UniquePtr<::CbBase>&&>(pResult));
            // Q14: the queue address goes through a temporary so the null test is on the address itself.
            struct QRef { bnet::IProducerConsumerQueue<bnet::UniquePtr<::CbBase> >* p; } q = { &bnet::bnet_g_bnet->callbacks };
            if (q.p)
                q.p->Enqueue(static_cast<bnet::UniquePtr<::CbBase>&&>(pPosted));
            else
                pPosted->Call();
        }
        return bnet_AsyncOperationProxy_ctor_2();
    }

    bnet::GlobalInfo kInfo;
    bnet::_impl::StdAllocator<char> kAllocator;
    bnet::Product* pProduct = bnet_GlobalInfo_GetProduct(&kInfo);
    unsigned __int64 uiProductId = pProduct->uiProductId;
    char* pszProductName = pProduct->szName;
    bnet_impl_StringUtil_CodePointLength_char(pszProductName);
    char* pszSelected = pszDataB;
    if (pszSelected == 0 || pszSelected[0] == 0)
        pszSelected = bnet::bnet_g_bnet->m_emptyName;
    return bnet::bnet_g_bnet->Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
        new (bnet_impl_Memory_s_allocator(sizeof(bnet::EventLog::LogEventRequest))) bnet::EventLog::LogEventRequest(&kAllocator,
            uiProductId, (unsigned __int64)pszProductName, uiEventType, uiOperationId, (unsigned __int64)kTime.m_ticks,
            pszSelected, pszDataA, arCallback)));
}
