#include "f4_common.h"

#include <windows.h>
#include <vector>

namespace bnet_std { struct void_t; }

namespace bnet
{
// The callback passes the error on as a 64-bit value (CallbackBind::Call, 0x1425955c0).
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

// Slots from ??_7BaseCallback@bnet@@6B@ (slot 1 is pure; CallbackBind names it Call).
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call() = 0;
};

// Slot names from the CallbackBind vtable; fields from CallbackBind::Call (0x1425955c0).
template<class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual void UnknownVirtual18();   // placeholder slot, not used here
    virtual UniquePtr<Callback> Clone() const;

    uint64_t uiOperationId;   // guessed name (the "OperationId not set." check reads it)
    uint64_t uiUnknown10;     // meaning unknown
    BNetError eError;         // guessed name
};

namespace ta { struct ThreadSafe; }

template<class T> class IProducerConsumerQueue
{
public:
    // Earlier slots have unknown signatures.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void Enqueue(T&& kItem);   // guessed name (slot 3, 0x1425f3f30)
};

template<class T, class Policy> class ProducerConsumerQueue : public IProducerConsumerQueue<T> {};

namespace _impl
{
template<class T> class StdAllocator;

template<class T, unsigned N> struct FixedVector
{
    std::vector<T> overflow;
    size_t count;
    T entries[N];   // inline elements when the heap range is empty
};

namespace _detail
{
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator> class FixedString;
template<class Allocator> class FixedString<char, 256, false, false, Allocator>
{
    uint64_t uiUnknown00;   // meaning unknown
    size_t length;
    char text[256];         // inline message text
};
}
}

struct NetworkError   // guessed name for the queued code and message
{
    uint64_t code;
    _impl::_detail::FixedString<char, 256, false, false, _impl::StdAllocator<char> > message;
};

template<class T> struct IDispenser { virtual void UnknownVirtual00(); };
struct IHttpConnectionProvider
{
    virtual bool CanConnect(uint32_t uiId);   // guessed name (slot 0)
};
struct IJobCollection { virtual void UnknownVirtual00(); };

// Network layout from the Network functions (0x1425b0ae0, 0x1425f22b0): the callback queue is at 0x3b0.
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection
{
public:
    _impl::FixedVector<NetworkError, 3> errors;
    CRITICAL_SECTION errorLock;
    bool winsockStarted;
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
};
class InternalBNet : public Network {};

struct EventData;
struct LogContext;
struct LogDetails;

// src: PDB 1.10.155 (default constructor at 0x1425adae0)
struct AsyncOperationProxy
{
    ~AsyncOperationProxy();
    void* pUnknown00;       // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    void* pUnknown10;       // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LogCallback;

extern bnet::InternalBNet* bnet_g_bnet;
bnet::AsyncOperationProxy bnet_AsyncOperationProxy_ctor_2();   // src: PDB 1.10.155 bnet::AsyncOperationProxy::AsyncOperationProxy(void)
bnet::AsyncOperationProxy bnet_EventLog_DoCollectErrorData(char* pszError, LogCallback& kCallback);   // src: PDB 1.10.155 bnet::EventLog::anonymous_namespace::DoCollectErrorData

namespace bnet
{
// src: PDB 1.10.155 0x14260da10 bnet::EventLog::CollectErrorData
AsyncOperationProxy CollectErrorData(char* pszError, LogCallback& kCallback)
{
    if (!bnet_g_bnet->CanConnect(14))
    {
        UniquePtr<LogCallback> pResult = kCallback.Clone();
        pResult->eError = BNetError(0x1000000000001);
        pResult->uiOperationId = (uint64_t)-3;
        {
            UniquePtr<BaseCallback> pPosted(reinterpret_cast<UniquePtr<BaseCallback>&&>(pResult));
            // Q14: the queue address goes through a temporary so the null test is on the address itself.
            struct QRef { IProducerConsumerQueue<UniquePtr<BaseCallback> >* p; } q = { &bnet_g_bnet->callbacks };
            if (q.p)
                q.p->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
            else
                pPosted->Call();
        }
        return bnet_AsyncOperationProxy_ctor_2();
    }
    return bnet_EventLog_DoCollectErrorData(pszError, kCallback);
}
}
