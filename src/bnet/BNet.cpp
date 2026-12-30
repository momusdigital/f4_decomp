// Functions of bnet/BNet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <assert.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x1425b0050
namespace ns_bnet_BNet_DoInitialize {
typedef void* (*AllocateCallback)(size_t);
typedef void (*FreeCallback)(void*);
typedef void (*ReleaseCallback)(void*);

struct AllocatorCallbacks
{
    AllocateCallback allocate;
    FreeCallback free;
};

struct StartupOptions
{
    AllocatorCallbacks allocator;
    char reserved[8];
    void* serviceContext;
    int serviceFlags;
    void* platformContext;
};

struct CallbackOwner
{
    void* context;
    ReleaseCallback release;

    // Release callbacks must return without propagating exceptions.
    __declspec(nothrow) ~CallbackOwner()
    {
        if (release)
            release(context);
    }

    void Reset()
    {
        if (release)
            release(context);
        context = 0;
    }

    void Replace(CallbackOwner&& incoming)
    {
        ReleaseCallback previousRelease = release;
        release = incoming.release;
        incoming.release = previousRelease;

        void* previousContext = context;
        context = incoming.context;
        incoming.context = previousContext;

        incoming.Reset();
    }
};

struct CallbackFactory
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual CallbackOwner Create();
};

extern bool bnet_BNet_s_initialized;
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern bool bnet_impl_Memory_s_initialized;
extern AllocatorCallbacks bnet_impl_Memory_s_allocator;
extern CallbackOwner atexit_caller_helper_data;
extern const wchar_t str_isEqual[];
extern const wchar_t str_src_BNet_cpp[];
extern char bnet_impl_Memory_Allocate[];
extern char bnet_impl_Memory_Deallocate[];
extern char bnet_BNet_Log_address[];

struct Session_bnet_InternalBNet_ctor
{
    Session_bnet_InternalBNet_ctor(void* title, int environment, void* platform,
        const StartupOptions* options, void* dispatcher, CallbackOwner* logger,
        CallbackOwner* callbacks);

    static void* operator new(size_t, void* memory) throw()
    {
        return memory;
    }


    char state[0x1c820];
};

extern Session_bnet_InternalBNet_ctor* bnet_g_bnet;

bool bnet_BNetOption_IsAnySystemEnabled(const StartupOptions* options);
void bnet_Assert_Initialize(void* platformContext);
void bnet_Allocator_operator_assign(AllocatorCallbacks* destination, const AllocatorCallbacks* source);
void bnet_Configuration_Initialize();
void CryptLibrary_CryptLibrary_Initialize(const void* const* callbacks, const int* count, void* handler);
void bnet_TomCryptLibrary_Initialize();
struct CallbackSlot
{
    void* context;
    ReleaseCallback release;
};
CallbackOwner* bnet_SDKInternalErrorCB_ctor(CallbackSlot* storage, CallbackFactory* factory);

__forceinline int InstallAllocator(const AllocatorCallbacks& allocator)
{
    if (bnet_impl_Memory_s_initialized)
        return 1;
    bnet_Allocator_operator_assign(&bnet_impl_Memory_s_allocator, &allocator);
    bnet_impl_Memory_s_initialized = true;
    return 0;
}

int bnet_BNet_DoInitialize(void* title, int environment, void* platform,
    CallbackFactory* callbackFactory, CallbackFactory* loggerFactory,
    const StartupOptions* options, void* dispatcher)
{
    if (bnet_BNet_s_initialized)
        return 1;

    if (!bnet_BNetOption_IsAnySystemEnabled(options))
        return 2;

    bnet_BNet_s_initialized = true;
    const int serviceFlags = options->serviceFlags;
    bnet_Logger_s_logFct = options->serviceContext;
    bnet_Logger_s_minSeverity = serviceFlags;
    bnet_Assert_Initialize(options->platformContext);

    if (options->allocator.allocate && options->allocator.free)
    {
        const bool installed = InstallAllocator(options->allocator) == 0;
        if (!installed)
            _wassert(str_isEqual, str_src_BNet_cpp, 110);
    }

    bnet_Configuration_Initialize();
    {
        const void* callbacks[] = { bnet_impl_Memory_Allocate, bnet_impl_Memory_Deallocate };
        int count = 8;
        CryptLibrary_CryptLibrary_Initialize(callbacks, &count, bnet_BNet_Log_address);
    }
    bnet_TomCryptLibrary_Initialize();

    atexit_caller_helper_data.Replace(callbackFactory->Create());

    CallbackSlot logger;
    CallbackOwner* activeLogger = bnet_SDKInternalErrorCB_ctor(&logger, loggerFactory);
    Session_bnet_InternalBNet_ctor* session = new (bnet_impl_Memory_s_allocator.allocate(sizeof(Session_bnet_InternalBNet_ctor)))
        Session_bnet_InternalBNet_ctor(title, environment, platform, options,
            dispatcher, activeLogger, &atexit_caller_helper_data);
    bnet_g_bnet = session;
    if (logger.release)
        logger.release(logger.context);
    return 0;
}
}   // namespace ns_bnet_BNet_DoInitialize

// @f4 0x1425b02a0
namespace ns_bnet_BNet_GetLanguage {
struct Manager
{
    uint8_t       unk00[0x1b120];
    volatile long state; // 0x1b120
};

extern Manager* bnet_g_bnet;

// Reads the manager's state atomically; 15 when there is no manager.
long bnet_BNet_GetLanguage()
{
    if (bnet_g_bnet)
    {
        return _InterlockedOr(&bnet_g_bnet->state, 0);
    }
    return 15;
}
}   // namespace ns_bnet_BNet_GetLanguage

// @f4 0x1425b0340
namespace ns_bnet_BNet_Initialize_ServerInfo_Callback_BNetError {
void bnet_BNet_DoInitialize(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth,
                   uint8_t* result);

struct Result {
    uint8_t value;
};

void bnet_BNet_Initialize_BNetOption(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth)
{
    Result result = {};
    bnet_BNet_DoInitialize(first, second, third, fourth, fifth, sixth, &result.value);
}
}   // namespace ns_bnet_BNet_Initialize_ServerInfo_Callback_BNetError

// @f4 0x1425b0390
namespace ns_bnet_BNet_Initialize_ServerInfo_Callback_BNetError_2 {
void bnet_BNet_DoInitialize(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth,
                   uint8_t* result);

struct Result {
    uint8_t value;
};

void bnet_BNet_Initialize_BNetOption_2(const uint8_t* first, const uint8_t* second, const uint8_t* third,
                   const uint8_t* fourth, const uint8_t* fifth, const uint8_t* sixth)
{
    Result result = {};
    bnet_BNet_DoInitialize(first, second, third, fourth, fifth, sixth, &result.value);
}
}   // namespace ns_bnet_BNet_Initialize_ServerInfo_Callback_BNetError_2

// @f4 0x1425b0730
namespace ns_bnet_BNet_InitializeCryptLibrary {
extern "C" void CryptLibrary_CryptLibrary_Initialize(void* a, void* b, void* c);
extern "C" void* bnet_impl_Memory_Allocate;
extern "C" void* bnet_impl_Memory_Deallocate;
extern "C" void* bnet_BNet_Log_address;

extern "C" void bnet_BNet_InitializeCryptLibrary()
{
    struct {
        void* p0;
        void* p8;
    } local;
    uint32_t count;
    local.p0 = &bnet_impl_Memory_Allocate;
    local.p8 = &bnet_impl_Memory_Deallocate;
    count = 8;
    CryptLibrary_CryptLibrary_Initialize(&local, &count, &bnet_BNet_Log_address);
}
}   // namespace ns_bnet_BNet_InitializeCryptLibrary

// @f4 0x1425b07c0
// Same code as 0x140043a30 (matched). Original name unknown.

void bnet_BNet_Log()
{
}

// @f4 0x1425b0830
namespace ns_bnet_BNet_Pump {
extern void* bnet_g_bnet;  // the shared instance

void bnet_InternalBNet_Pump(void* instance);

// Hands the shared instance bnet_g_bnet to bnet_InternalBNet_Pump when there is one.
void bnet_BNet_Pump()
{
    if (bnet_g_bnet) {
        bnet_InternalBNet_Pump(bnet_g_bnet);
    }
}
}   // namespace ns_bnet_BNet_Pump

// @f4 0x1425b0850
namespace ns_bnet_BNet_Resume {
struct ResumeFlowCallback;
// src: reasoned from the result subobject accepted by Handle
struct Source
{
    std::aligned_storage<0x50, 8>::type state;
};
struct Handle;
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class Job;

// src: RTTI
template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other);
    ~UniquePtr();

private:
    UniquePtr(const UniquePtr& other);

    T* object;
    void (*destroy)(T*);
};

// src: RTTI
template <class T>
class IDispenser
{
public:
    virtual T* Take() = 0; // src: reasoned from the dispenser interface
};

// src: RTTI
class IHttpConnectionProvider
{
public:
    virtual ~IHttpConnectionProvider();
};

// src: RTTI
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<Job> job); // src: reasoned from the ownership transfer
};

// src: RTTI
class Network : public IDispenser<Job>, public IHttpConnectionProvider
{
public:
    IJobCollection& GetJobs()
    {
        return jobs;
    }

    IJobCollection jobs;
    std::aligned_storage<0x398, 8>::type networkState;
    void* callbacks;
};
}

extern bnet::Network* bnet_g_bnet;

// src: RTTI
class ResumeFlow
{
public:
    ResumeFlow(void* context, const uint64_t& token, const ResumeFlowCallback& callback);

    std::aligned_storage<0x120, 8>::type jobState;
    Source resultSource;
};

bnet::UniquePtr<bnet::Job> bnet_impl_UniquePtrFactory_Create_bnet_Job(ResumeFlow* flow);

// src: reasoned from the constructor that binds to the result source
struct Handle
{
public:
    Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct SuspendContext {}; // src: reasoned from the constructor's address-only argument

Handle bnet_BNet_Resume(const ResumeFlowCallback& request)
{
    using namespace bnet;

    SuspendContext context;
    uint64_t token = reinterpret_cast<uint64_t>(&bnet_g_bnet->callbacks);
    ResumeFlow* flow = new (bnet_impl_Memory_s_allocator(sizeof(ResumeFlow))) ResumeFlow(&context, token, request);
    Network* network = bnet_g_bnet;
    network->GetJobs().Submit(bnet_impl_UniquePtrFactory_Create_bnet_Job(flow));
    return Handle(flow ? &flow->resultSource : nullptr);
}
}   // namespace ns_bnet_BNet_Resume

// @f4 0x1425b09a0
extern "C" {
    void* bnet_Configuration_GetInstance(void* param_rcx);
    void bnet_Configuration_SetVariable(void* param_rcx, void* param_rdx, void* param_r8);
}

void bnet_BNet_SetConfiguration(void* param_rcx, void* param_rdx) {
    void* result_rax = bnet_Configuration_GetInstance(param_rcx);
    void* arg_r8 = param_rdx;
    void* arg_rdx = param_rcx;
    void* arg_rcx = result_rax;

    bnet_Configuration_SetVariable(arg_rcx, arg_rdx, arg_r8);
}

// @f4 0x1425b09d0
namespace ns_bnet_BNet_SetConfiguration_int {
unsigned __int64 bnet_Configuration_GetInstance();
void bnet_Configuration_SetVariable_int(unsigned __int64, unsigned __int64, unsigned int);

void bnet_BNet_SetConfiguration_int(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	unsigned __int64 instance = bnet_Configuration_GetInstance();
	bnet_Configuration_SetVariable_int(instance, auiArg0, (unsigned int)auiArg1);
}
}   // namespace ns_bnet_BNet_SetConfiguration_int

// @f4 0x1425b0a00
namespace ns_bnet_BNet_SetConfiguration_float {
unsigned __int64 bnet_Configuration_GetInstance();
void bnet_Configuration_SetVariable_float(unsigned __int64, unsigned __int64, float);

void bnet_BNet_SetConfiguration_float(unsigned __int64 auiArg0, float afArg1)
{
	unsigned __int64 instance = bnet_Configuration_GetInstance();
	bnet_Configuration_SetVariable_float(instance, auiArg0, afArg1);
}
}   // namespace ns_bnet_BNet_SetConfiguration_float

// @f4 0x1425b0a30
extern "C" {
    void* bnet_Configuration_GetInstance(void* param_rcx);
    void bnet_Configuration_SetVariable_int64(void* param_rcx, void* param_rdx, void* param_r8);
}

void bnet_BNet_SetConfiguration_int64(void* param_rcx, void* param_rdx) {
    void* result_rax = bnet_Configuration_GetInstance(param_rcx);
    void* arg_r8 = param_rdx;
    void* arg_rdx = param_rcx;
    void* arg_rcx = result_rax;

    bnet_Configuration_SetVariable_int64(arg_rcx, arg_rdx, arg_r8);
}

// @f4 0x1425b0a60
extern void *bnet_Configuration_GetInstance();
extern void bnet_Configuration_SetVariable_bool(void *service, void *owner, uint8_t enabled);
// src: reasoned forwarding of an owner and byte option through the active service.
void ForwardOwnerOption(void *owner, uint8_t enabled) {
  bnet_Configuration_SetVariable_bool(bnet_Configuration_GetInstance(), owner, enabled);
}

// @f4 0x1425b0ae0
namespace ns_bnet_BNet_Suspend {
struct Arg3;
// src: reasoned from the result subobject accepted by Handle
struct Source
{
    std::aligned_storage<0x50, 8>::type state;
};
struct Handle;
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class Job;

// src: RTTI
template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other);
    ~UniquePtr();

private:
    UniquePtr(const UniquePtr& other);

    T* object;
    void (*destroy)(T*);
};

// src: RTTI
template <class T>
class IDispenser
{
public:
    virtual T* Take() = 0; // src: reasoned from the dispenser interface
};

// src: RTTI
class IHttpConnectionProvider
{
public:
    virtual ~IHttpConnectionProvider();
};

// src: RTTI
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<Job> job); // src: reasoned from the ownership transfer
};

// src: RTTI
class Network : public IDispenser<Job>, public IHttpConnectionProvider
{
public:
    IJobCollection& GetJobs()
    {
        return jobs;
    }

    IJobCollection jobs;
    std::aligned_storage<0x398, 8>::type networkState;
    void* callbacks;
};
}

extern bnet::Network* bnet_g_bnet;

namespace bnet
{
// src: RTTI
class SuspendFlow
{
public:
    SuspendFlow(void* context, void** callbacks, Arg3* request);

    std::aligned_storage<0x120, 8>::type jobState;
    Source resultSource;
};
}

bnet::UniquePtr<bnet::Job> bnet_impl_UniquePtrFactory_Create_bnet_Job(bnet::SuspendFlow* flow);

// src: reasoned from the constructor that binds to the result source
struct Handle
{
public:
    Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct SuspendContext {}; // src: reasoned from the constructor's address-only argument

// src: reasoned from creation and submission of the suspend flow
Handle bnet_BNet_Suspend(Arg3* request)
{
    using namespace bnet;

    SuspendContext context;
    void* callbacks = &bnet_g_bnet->callbacks;
    SuspendFlow* flow = new (bnet_impl_Memory_s_allocator(sizeof(SuspendFlow))) SuspendFlow(&context, &callbacks, request);
    Network* network = bnet_g_bnet;
    network->GetJobs().Submit(bnet_impl_UniquePtrFactory_Create_bnet_Job(flow));
    return Handle(flow ? &flow->resultSource : nullptr);
}
}   // namespace ns_bnet_BNet_Suspend

// @f4 0x1425b0ba0
namespace ns_bnet_BNet_Terminate {
// When the feature flag bnet_BNet_s_initialized is set and the object at bnet_g_bnet exists, forwards to bnet_InternalBNet_Terminate on it.

struct Object
{
	void bnet_InternalBNet_Terminate();
};

extern bool bnet_BNet_s_initialized;
extern Object* bnet_g_bnet;

void bnet_BNet_Terminate()
{
	if (bnet_BNet_s_initialized && bnet_g_bnet)
		bnet_g_bnet->bnet_InternalBNet_Terminate();
}
}   // namespace ns_bnet_BNet_Terminate
