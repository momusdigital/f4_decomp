// Functions of bnet/Legal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>
#include <memory>

// @f4 0x142600c60
namespace ns_bnet_Legal_AcceptLegalDocument {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t data[2];

    ~AsyncOperationProxy();
};
}

struct EmptyTag {
};

namespace bnet_AcceptLegalDocumentsRequest_ctor {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }

    RequestObject(const void* requestData, const EmptyTag* tag, uint32_t flags, const void* callback);
};
}

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
struct ScopedRequest {
    void* ptr;
    void (*deleter)(void*);

    ScopedRequest(bnet_AcceptLegalDocumentsRequest_ctor::RequestObject* obj);

    ~ScopedRequest() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}


struct FlowManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::ScopedRequest& request);
};

extern FlowManager* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Legal_AcceptLegalDocument(const void* requestData, uint32_t flags, const void* callback) {
    EmptyTag tag;
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::ScopedRequest(
            new (bnet_impl_Memory_s_allocator(sizeof(bnet_AcceptLegalDocumentsRequest_ctor::RequestObject)))
                bnet_AcceptLegalDocumentsRequest_ctor::RequestObject(requestData, &tag, flags, callback)));
}
}   // namespace ns_bnet_Legal_AcceptLegalDocument

// @f4 0x142600ef0
namespace ns_bnet_Legal_ListLegalDocuments_Language {
// The process-wide request allocator and the manager both requests are queued on.
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern struct RequestManager* bnet_g_bnet;

// Registered Handle constructor parameter.
struct Source
{
    void* state;
};

// Registered constructor symbol.
class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct RequestOptions { RequestOptions() {} };
struct RequestContext {};

struct RequestContextRef
{
    RequestContext* context;
};

// The request object this entry point allocates before it is queued.
class Request_bnet_ListLegalDocumentsFlow_ctor_Language
{
public:
    Request_bnet_ListLegalDocumentsFlow_ctor_Language(const RequestOptions& options, unsigned int id, unsigned int flags, bool flag,
                          const RequestContextRef& context, void* callback);
    std::aligned_storage<0x120, 8>::type requestState;
    Source source;
    std::aligned_storage<0x50, 8>::type responseState;
};

struct PendingRequest
{
    explicit PendingRequest(Request_bnet_ListLegalDocumentsFlow_ctor_Language* request);
    PendingRequest(PendingRequest&& other);
    ~PendingRequest() {}

    Request_bnet_ListLegalDocumentsFlow_ctor_Language* request;
    void (*destroy)(Request_bnet_ListLegalDocumentsFlow_ctor_Language* request);

private:
    PendingRequest(const PendingRequest& other);
};

PendingRequest bnet_impl_UniquePtrFactory_Create_bnet_Job(Request_bnet_ListLegalDocumentsFlow_ctor_Language* request);

class RequestQueue
{
public:
    virtual void Push(PendingRequest&& request);
};

struct RequestManager
{
    std::aligned_storage<0x10, 8>::type state;
    RequestQueue queue;
    std::aligned_storage<0x398, 8>::type serviceState;
    RequestContext context;
};

// src: PC_PDB_2019 0x142600ef0
Handle bnet_Legal_ListLegalDocuments_Language(unsigned int uiId, unsigned int uiFlags, bool bFlag, void* pCallback)
{
    RequestContextRef context = { &bnet_g_bnet->context };
    Request_bnet_ListLegalDocumentsFlow_ctor_Language* request = new (bnet_impl_Memory_s_allocator(sizeof(Request_bnet_ListLegalDocumentsFlow_ctor_Language)))
        Request_bnet_ListLegalDocumentsFlow_ctor_Language(RequestOptions(), uiId, uiFlags, bFlag, context, pCallback);
    // Q14: Capture the manager before constructing the queue argument.
    RequestManager* manager = bnet_g_bnet;
    RequestQueue& queue = manager->queue;
    const auto submit = [&queue](PendingRequest&& pending)
    {
        queue.Push(static_cast<PendingRequest&&>(pending));
    };
    submit(bnet_impl_UniquePtrFactory_Create_bnet_Job(request));
    return Handle(request != nullptr ? &request->source : nullptr);
}
}   // namespace ns_bnet_Legal_ListLegalDocuments_Language

// @f4 0x142600fe0
namespace ns_bnet_Legal_ListUnacceptedLegalDocuments {
// src: reasoned names from the request allocation and submission.
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// src: registered Handle constructor parameter.
struct Source
{
    void* state;
};

// src: registered constructor symbol.
class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct RequestOptions { RequestOptions() {} };
struct RequestContext {};

struct RequestContextRef
{
    RequestContext* context;
};

class Request_bnet_ListLegalDocumentsFlow_ctor_User
{
public:
    Request_bnet_ListLegalDocumentsFlow_ctor_User(const char* name, const RequestOptions& options, unsigned int id, bool flag,
                 const RequestContextRef& context, void* callback);

    std::aligned_storage<0x120, 8>::type requestState;
    Source source;
    std::aligned_storage<0x50, 8>::type responseState;
};

struct PendingRequest
{
    explicit PendingRequest(Request_bnet_ListLegalDocumentsFlow_ctor_User* request);
    PendingRequest(PendingRequest&& other);
    ~PendingRequest() {}
    Request_bnet_ListLegalDocumentsFlow_ctor_User* request;
    void (*destroy)(Request_bnet_ListLegalDocumentsFlow_ctor_User* request);

private:
    PendingRequest(const PendingRequest& other);
};

PendingRequest bnet_impl_UniquePtrFactory_Create_bnet_Job(Request_bnet_ListLegalDocumentsFlow_ctor_User* request);

class RequestQueue
{
public:
    virtual void Push(PendingRequest&& request);
};

struct RequestManager
{
    std::aligned_storage<0x10, 8>::type state;
    RequestQueue queue;
    std::aligned_storage<0x398, 8>::type serviceState;
    RequestContext context;
};

extern RequestManager* bnet_g_bnet;

// src: reasoned request creation and submission.
Handle bnet_Legal_ListUnacceptedLegalDocuments(const char* name, unsigned int id, bool flag, void* callback)
{
    RequestContextRef context = { &bnet_g_bnet->context };
    Request_bnet_ListLegalDocumentsFlow_ctor_User* request = new (bnet_impl_Memory_s_allocator(sizeof(Request_bnet_ListLegalDocumentsFlow_ctor_User))) Request_bnet_ListLegalDocumentsFlow_ctor_User(name, RequestOptions(), id, flag, context, callback);
    // Q14: Capture the manager before constructing the queue argument.
    RequestManager* manager = bnet_g_bnet;
    RequestQueue& queue = manager->queue;
    const auto submit = [&queue](PendingRequest&& pending) {
        queue.Push(static_cast<PendingRequest&&>(pending));
    };
    submit(bnet_impl_UniquePtrFactory_Create_bnet_Job(request));
    return Handle(request ? &request->source : nullptr);
}
}   // namespace ns_bnet_Legal_ListUnacceptedLegalDocuments

// @f4 0x1426010d0
namespace ns_bnet_Legal_ListUnacceptedLegalDocuments_DocumentFormat {
void operator delete(void*, void*) throw();

// src: Handle constructor signature
struct Source
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
};

class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

// src: reasoned names from the construction and registration sequence
struct RequestOptions
{
};

struct CallbackRegistry
{
    void* state;
};

struct RequestContext
{
    CallbackRegistry* callbacks;
};

struct RequestData;

struct RequestFlow_bnet_ListLegalDocumentsFlow_ctor_User_Legal_DocumentFormat
{
    RequestFlow_bnet_ListLegalDocumentsFlow_ctor_User_Legal_DocumentFormat(const RequestData* request, const RequestOptions& options, unsigned int count,
                const void* extra, unsigned int flags, bool enabled, const RequestContext& context, const void* callback);

    static void* operator new(size_t size, void* storage) throw();

    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    Source source;
};

typedef RequestFlow_bnet_ListLegalDocumentsFlow_ctor_User_Legal_DocumentFormat RequestFlow;

class FlowQueue;

struct FlowOwner_bnet_impl_UniquePtrFactory_Create_bnet_Job
{
    explicit FlowOwner_bnet_impl_UniquePtrFactory_Create_bnet_Job(RequestFlow* flow);
    void Enqueue(FlowQueue& queue) const;
    RequestFlow* flow;
};

typedef FlowOwner_bnet_impl_UniquePtrFactory_Create_bnet_Job FlowOwner;

class FlowQueue
{
public:
    virtual void Submit(const FlowOwner& flow);
};

inline void FlowOwner::Enqueue(FlowQueue& queue) const
{
    queue.Submit(*this);
}

struct RequestManager
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    FlowQueue queue;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    uintptr_t unknown138;
    uintptr_t unknown140;
    uintptr_t unknown148;
    uintptr_t unknown150;
    uintptr_t unknown158;
    uintptr_t unknown160;
    uintptr_t unknown168;
    uintptr_t unknown170;
    uintptr_t unknown178;
    uintptr_t unknown180;
    uintptr_t unknown188;
    uintptr_t unknown190;
    uintptr_t unknown198;
    uintptr_t unknown1A0;
    uintptr_t unknown1A8;
    uintptr_t unknown1B0;
    uintptr_t unknown1B8;
    uintptr_t unknown1C0;
    uintptr_t unknown1C8;
    uintptr_t unknown1D0;
    uintptr_t unknown1D8;
    uintptr_t unknown1E0;
    uintptr_t unknown1E8;
    uintptr_t unknown1F0;
    uintptr_t unknown1F8;
    uintptr_t unknown200;
    uintptr_t unknown208;
    uintptr_t unknown210;
    uintptr_t unknown218;
    uintptr_t unknown220;
    uintptr_t unknown228;
    uintptr_t unknown230;
    uintptr_t unknown238;
    uintptr_t unknown240;
    uintptr_t unknown248;
    uintptr_t unknown250;
    uintptr_t unknown258;
    uintptr_t unknown260;
    uintptr_t unknown268;
    uintptr_t unknown270;
    uintptr_t unknown278;
    uintptr_t unknown280;
    uintptr_t unknown288;
    uintptr_t unknown290;
    uintptr_t unknown298;
    uintptr_t unknown2A0;
    uintptr_t unknown2A8;
    uintptr_t unknown2B0;
    uintptr_t unknown2B8;
    uintptr_t unknown2C0;
    uintptr_t unknown2C8;
    uintptr_t unknown2D0;
    uintptr_t unknown2D8;
    uintptr_t unknown2E0;
    uintptr_t unknown2E8;
    uintptr_t unknown2F0;
    uintptr_t unknown2F8;
    uintptr_t unknown300;
    uintptr_t unknown308;
    uintptr_t unknown310;
    uintptr_t unknown318;
    uintptr_t unknown320;
    uintptr_t unknown328;
    uintptr_t unknown330;
    uintptr_t unknown338;
    uintptr_t unknown340;
    uintptr_t unknown348;
    uintptr_t unknown350;
    uintptr_t unknown358;
    uintptr_t unknown360;
    uintptr_t unknown368;
    uintptr_t unknown370;
    uintptr_t unknown378;
    uintptr_t unknown380;
    uintptr_t unknown388;
    uintptr_t unknown390;
    uintptr_t unknown398;
    uintptr_t unknown3A0;
    uintptr_t unknown3A8;
    CallbackRegistry callbacks;
};

extern RequestManager* bnet_g_bnet;
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

inline void* RequestFlow::operator new(size_t, void* storage) throw()
{
    return storage;
}

// bnet_Legal_ListUnacceptedLegalDocuments_DocumentFormat: the overload of 0x1426011d0 that also hands an extra argument to the request flow.
// src: reasoned implementation of request flow creation and registration
Handle bnet_Legal_ListUnacceptedLegalDocuments_DocumentFormat(const RequestData* request, unsigned int count, const void* extra, unsigned int flags,
                     bool enabled, const void* callback)
{
    RequestContext context = {&bnet_g_bnet->callbacks};
    RequestOptions options;
    void* storage = bnet_impl_Memory_s_allocator(sizeof(RequestFlow));
    RequestFlow* flow = new (storage) RequestFlow(request, options, count, extra, flags, enabled, context, callback);

    RequestManager* manager = bnet_g_bnet;
    FlowOwner(flow).Enqueue(manager->queue);

    return Handle(flow ? &flow->source : 0);
}
}   // namespace ns_bnet_Legal_ListUnacceptedLegalDocuments_DocumentFormat

// @f4 0x1426011d0
namespace ns_bnet_Legal_ListUnacceptedLegalDocuments_Language {
void operator delete(void*, void*) throw();

// src: Handle constructor signature
struct Source
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
};

class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

// src: reasoned names from the construction and registration sequence
struct RequestOptions
{
};

struct CallbackRegistry
{
    void* state;
};

struct RequestContext
{
    CallbackRegistry* callbacks;
};

struct RequestData;

struct RequestFlow_bnet_ListLegalDocumentsFlow_ctor_User_Language
{
    RequestFlow_bnet_ListLegalDocumentsFlow_ctor_User_Language(const RequestData* request, const RequestOptions& options, unsigned int count,
                unsigned int flags, bool enabled, const RequestContext& context, const void* callback);

    static void* operator new(size_t size, void* storage) throw();

    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    Source source;
};

typedef RequestFlow_bnet_ListLegalDocumentsFlow_ctor_User_Language RequestFlow;

class FlowQueue;

struct FlowOwner_bnet_impl_UniquePtrFactory_Create_bnet_Job
{
    explicit FlowOwner_bnet_impl_UniquePtrFactory_Create_bnet_Job(RequestFlow* flow);
    void Enqueue(FlowQueue& queue) const;
    RequestFlow* flow;
};

typedef FlowOwner_bnet_impl_UniquePtrFactory_Create_bnet_Job FlowOwner;

class FlowQueue
{
public:
    virtual void Submit(const FlowOwner& flow);
};

inline void FlowOwner::Enqueue(FlowQueue& queue) const
{
    queue.Submit(*this);
}

struct RequestManager
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    FlowQueue queue;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    uintptr_t unknown80;
    uintptr_t unknown88;
    uintptr_t unknown90;
    uintptr_t unknown98;
    uintptr_t unknownA0;
    uintptr_t unknownA8;
    uintptr_t unknownB0;
    uintptr_t unknownB8;
    uintptr_t unknownC0;
    uintptr_t unknownC8;
    uintptr_t unknownD0;
    uintptr_t unknownD8;
    uintptr_t unknownE0;
    uintptr_t unknownE8;
    uintptr_t unknownF0;
    uintptr_t unknownF8;
    uintptr_t unknown100;
    uintptr_t unknown108;
    uintptr_t unknown110;
    uintptr_t unknown118;
    uintptr_t unknown120;
    uintptr_t unknown128;
    uintptr_t unknown130;
    uintptr_t unknown138;
    uintptr_t unknown140;
    uintptr_t unknown148;
    uintptr_t unknown150;
    uintptr_t unknown158;
    uintptr_t unknown160;
    uintptr_t unknown168;
    uintptr_t unknown170;
    uintptr_t unknown178;
    uintptr_t unknown180;
    uintptr_t unknown188;
    uintptr_t unknown190;
    uintptr_t unknown198;
    uintptr_t unknown1A0;
    uintptr_t unknown1A8;
    uintptr_t unknown1B0;
    uintptr_t unknown1B8;
    uintptr_t unknown1C0;
    uintptr_t unknown1C8;
    uintptr_t unknown1D0;
    uintptr_t unknown1D8;
    uintptr_t unknown1E0;
    uintptr_t unknown1E8;
    uintptr_t unknown1F0;
    uintptr_t unknown1F8;
    uintptr_t unknown200;
    uintptr_t unknown208;
    uintptr_t unknown210;
    uintptr_t unknown218;
    uintptr_t unknown220;
    uintptr_t unknown228;
    uintptr_t unknown230;
    uintptr_t unknown238;
    uintptr_t unknown240;
    uintptr_t unknown248;
    uintptr_t unknown250;
    uintptr_t unknown258;
    uintptr_t unknown260;
    uintptr_t unknown268;
    uintptr_t unknown270;
    uintptr_t unknown278;
    uintptr_t unknown280;
    uintptr_t unknown288;
    uintptr_t unknown290;
    uintptr_t unknown298;
    uintptr_t unknown2A0;
    uintptr_t unknown2A8;
    uintptr_t unknown2B0;
    uintptr_t unknown2B8;
    uintptr_t unknown2C0;
    uintptr_t unknown2C8;
    uintptr_t unknown2D0;
    uintptr_t unknown2D8;
    uintptr_t unknown2E0;
    uintptr_t unknown2E8;
    uintptr_t unknown2F0;
    uintptr_t unknown2F8;
    uintptr_t unknown300;
    uintptr_t unknown308;
    uintptr_t unknown310;
    uintptr_t unknown318;
    uintptr_t unknown320;
    uintptr_t unknown328;
    uintptr_t unknown330;
    uintptr_t unknown338;
    uintptr_t unknown340;
    uintptr_t unknown348;
    uintptr_t unknown350;
    uintptr_t unknown358;
    uintptr_t unknown360;
    uintptr_t unknown368;
    uintptr_t unknown370;
    uintptr_t unknown378;
    uintptr_t unknown380;
    uintptr_t unknown388;
    uintptr_t unknown390;
    uintptr_t unknown398;
    uintptr_t unknown3A0;
    uintptr_t unknown3A8;
    CallbackRegistry callbacks;
};

extern RequestManager* bnet_g_bnet;
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

inline void* RequestFlow::operator new(size_t, void* storage) throw()
{
    return storage;
}

// src: reasoned implementation of request flow creation and registration
Handle bnet_Legal_ListUnacceptedLegalDocuments_Language(const RequestData* request, unsigned int count, unsigned int flags,
                     bool enabled, const void* callback)
{
    RequestContext context = {&bnet_g_bnet->callbacks};
    RequestOptions options;
    void* storage = bnet_impl_Memory_s_allocator(sizeof(RequestFlow));
    RequestFlow* flow = new (storage) RequestFlow(request, options, count, flags, enabled, context, callback);

    RequestManager* manager = bnet_g_bnet;
    FlowOwner(flow).Enqueue(manager->queue);

    return Handle(flow ? &flow->source : 0);
}
}   // namespace ns_bnet_Legal_ListUnacceptedLegalDocuments_Language
