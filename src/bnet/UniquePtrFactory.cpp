// Functions of bnet/UniquePtrFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <bitset>
#include <new>
#include <memory>
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <type_traits>
#include <chrono>
#include <vector>
#include <stdarg.h>
#include <cstdint>
#include <string.h>
#include <utility>
#include <windows.h>
#include <assert.h>
#include <algorithm>
#include <cstdarg>
#include <xmmintrin.h>
#include <cstring>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <winhttp.h>
#include <xmemory>
#include <stdexcept>
#include <xutility>
#include <Windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <xmemory0>
#include <stddef.h>

// @f4 0x1425aebb0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_EmptyTerminationCB(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_EmptyTerminationCB);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB

// @f4 0x1425aed20
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Job {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_Job(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_Job(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_Job);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Job

// @f4 0x1425af1b0
extern const char bnet_impl_Memory_Deleter_BNetError_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_EmptyTerminationCB(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_EmptyTerminationCB(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_EmptyTerminationCB(self, input, bnet_impl_Memory_Deleter_BNetError_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x1425de200
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_bcae189c {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_bcae189c(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_bcae189c(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_bcae189c);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_bcae189c

// @f4 0x1425de370
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_c211967a {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_c211967a(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_c211967a(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_c211967a);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_c211967a

// @f4 0x1425de4e0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_LogoutFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_LogoutFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_LogoutFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_LogoutFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_LogoutFlow

// @f4 0x1425dea10
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t[];
void bnet_UniquePtr_StaticCast_lambda_bcae189c(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_lambda_bcae189c(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_lambda_bcae189c(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t, key, 0);
    return self;
}

// @f4 0x1425dea70
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t[];
void bnet_UniquePtr_StaticCast_lambda_c211967a(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_lambda_c211967a(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_lambda_c211967a(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t, key, 0);
    return self;
}

// @f4 0x1425e0700
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_BaseHttpRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_BaseHttpRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest

// @f4 0x1425ee1d0
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_9399aef1 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_9399aef1(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_9399aef1(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_9399aef1);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_9399aef1

// @f4 0x1425ee340
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_d7c73fab {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_d7c73fab(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_d7c73fab(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_d7c73fab);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_d7c73fab

// @f4 0x1425eed20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_9399aef1 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_lambda_9399aef1(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_lambda_9399aef1(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_lambda_9399aef1(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_lambda_9399aef1(this, name, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_9399aef1

// @f4 0x1425eed80
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_d7c73fab {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_lambda_d7c73fab(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_lambda_d7c73fab(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_lambda_d7c73fab(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_lambda_d7c73fab(this, name, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_d7c73fab

// @f4 0x1425eede0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Job(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_bnet_HttpTransport_StaticCast_bnet_Job_bnet_HttpTransport(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Job as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(void* name, void* unused, void* context)
{
    bnet_UniquePtr_bnet_HttpTransport_StaticCast_bnet_Job_bnet_HttpTransport(this, name, bnet_impl_Memory_Deleter_bnet_Job, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport

// @f4 0x1425f8bd0
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_ede56f28 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_ede56f28(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_ede56f28(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_ede56f28);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_ede56f28

// @f4 0x1425f8d40
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UserProcessor {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UserProcessor(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UserProcessor(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UserProcessor);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UserProcessor

// @f4 0x1425f9070
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_ede56f28 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_lambda_ede56f28(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_lambda_ede56f28(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_lambda_ede56f28(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_lambda_ede56f28(this, name, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_ede56f28

// @f4 0x1425fbba0
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback_address[];
void bnet_UniquePtr_StaticCast_bnet_std_void_t(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_bnet_std_void_t(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback_address, key, 0);
    return self;
}

// @f4 0x1425fd260
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_4a6a5efa {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_4a6a5efa(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_4a6a5efa(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_4a6a5efa);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_4a6a5efa

// @f4 0x1425fd3f0
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_934f5db8 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_934f5db8(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_934f5db8(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_934f5db8);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_934f5db8

// @f4 0x1425fd580
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_2a3d0974 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_2a3d0974(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_2a3d0974(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_2a3d0974);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_2a3d0974

// @f4 0x1425fdd40
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t_address[];
void bnet_UniquePtr_StaticCast_lambda_4a6a5efa(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_lambda_4a6a5efa(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_lambda_4a6a5efa(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t_address, key, 0);
    return self;
}

// @f4 0x1425fdda0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_934f5db8 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_lambda_934f5db8(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_lambda_934f5db8(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_lambda_934f5db8(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_lambda_934f5db8(this, name, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_934f5db8

// @f4 0x1425fde00
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo_address[];
void bnet_UniquePtr_StaticCast_lambda_2a3d0974(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_lambda_2a3d0974(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_lambda_2a3d0974(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo_address, key, 0);
    return self;
}

// @f4 0x142601620
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AnonymousAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_AnonymousAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_AnonymousAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_AnonymousAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AnonymousAuthenticationFlow

// @f4 0x142601650
namespace ns_bnet_impl_UniquePtrFactory_Create_ExternalServiceRetrieveAccountRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_ExternalServiceRetrieveAccountRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_ExternalServiceRetrieveAccountRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_ExternalServiceRetrieveAccountRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_ExternalServiceRetrieveAccountRequest

// @f4 0x142601680
namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkConflictResolveFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkConflictResolveFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkConflictResolveFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkConflictResolveFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkConflictResolveFlow

// @f4 0x1426016b0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkFlow

// @f4 0x1426016e0
namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountGameCodeAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountGameCodeAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_GameAccountGameCodeAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountGameCodeAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountGameCodeAuthenticationFlow

// @f4 0x142601710
namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountLinkConflictResolveFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountLinkConflictResolveFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_GameAccountLinkConflictResolveFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountLinkConflictResolveFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountLinkConflictResolveFlow

// @f4 0x142601740
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountLinkFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountLinkFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkFlow

// @f4 0x142601770
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameCodeAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameCodeAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_GameCodeAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameCodeAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameCodeAuthenticationFlow

// @f4 0x1426017a0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountJob {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountJob(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountJob(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountJob);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountJob

// @f4 0x1426017d0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_SessionValidateRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_SessionValidateRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateRequest

// @f4 0x142608200
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_761a9567 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_761a9567(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_761a9567(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_761a9567);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_761a9567

// @f4 0x142608370
// The callback handle stores a heap object and the routine that releases it.
// src: vtable names in the constructing caller (bnet::CallbackWrapper<>).
struct VolatileSlot {
    volatile int value;
    char unused[12];
};

struct CallbackHandle {
    void* object;
    void (*release)(CallbackHandle*);

    CallbackHandle(void* anObject);
};

void bnet_impl_Memory_Deleter_lambda_b03e91aa(CallbackHandle*);

CallbackHandle::CallbackHandle(void* anObject)
{
    VolatileSlot slot;
    slot.value = 0;
    object = anObject;
    release = &bnet_impl_Memory_Deleter_lambda_b03e91aa;
}

// @f4 0x1426084e0
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_cb01a838 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_cb01a838(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_cb01a838(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_cb01a838);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_cb01a838

// @f4 0x142609260
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t_address[];
void bnet_UniquePtr_StaticCast_lambda_761a9567(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_lambda_761a9567(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_lambda_761a9567(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t_address, key, 0);
    return self;
}

// @f4 0x1426092c0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_b03e91aa {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_lambda_b03e91aa(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_lambda_b03e91aa(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_lambda_b03e91aa(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_lambda_b03e91aa(this, name, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_b03e91aa

// @f4 0x142609320
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_cb01a838 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_lambda_cb01a838(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_lambda_cb01a838(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_lambda_cb01a838(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_lambda_cb01a838(this, name, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_cb01a838

// @f4 0x142610dc0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_BalanceRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_BalanceRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest

// @f4 0x142610df0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest

// @f4 0x142611870
namespace ns_bnet_impl_UniquePtrFactory_Create_Fulfillment {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_Fulfillment(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_Fulfillment(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_Fulfillment);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Fulfillment

// @f4 0x142612c50
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_GetItemRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_GetItemRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest

// @f4 0x142612c80
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_ListItemsRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_ListItemsRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest

// @f4 0x142613fc0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Status_GetExtServerStatusRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_Status_GetExtServerStatusRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_Status_GetExtServerStatusRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_Status_GetExtServerStatusRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Status_GetExtServerStatusRequest

// @f4 0x142614420
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_52f20290 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_52f20290(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_52f20290(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_52f20290);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_52f20290

// @f4 0x142614840
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t[];
void bnet_UniquePtr_StaticCast_lambda_52f20290(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_lambda_52f20290(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_lambda_52f20290(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t, key, 0);
    return self;
}

// @f4 0x142615390
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_ChunkedUploadFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_std_ChunkedUploadFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_std_ChunkedUploadFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_std_ChunkedUploadFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_ChunkedUploadFlow

// @f4 0x1426154b0
namespace ns_bnet_impl_UniquePtrFactory_Create_uint64_ChunkedUploadFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_uint64_ChunkedUploadFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_uint64_ChunkedUploadFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_uint64_ChunkedUploadFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_uint64_ChunkedUploadFlow

// @f4 0x1426155d0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcChunkUploadResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcChunkUploadResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult

// @f4 0x142615fb0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ChunkedUploadFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_bnet_std_ChunkedUploadFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ChunkedUploadFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ChunkedUploadFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_bnet_std_ChunkedUploadFlow(this, name, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ChunkedUploadFlow

// @f4 0x142616010
extern const char bnet_impl_Memory_Deleter_uint64_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_uint64_ChunkedUploadFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_uint64_ChunkedUploadFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_uint64_ChunkedUploadFlow(self, input, bnet_impl_Memory_Deleter_uint64_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x142616070
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_UgcChunkUploadResult_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcChunkUploadResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcChunkUploadResult_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142618df0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_DownloadFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_std_DownloadFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_std_DownloadFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_std_DownloadFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_DownloadFlow

// @f4 0x142618f10
namespace ns_bnet_impl_UniquePtrFactory_Create_CdpFileInfoResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_CdpFileInfoResult_DownloadFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_CdpFileInfoResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_CdpFileInfoResult_DownloadFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_CdpFileInfoResult

// @f4 0x142618fa0
namespace ns_bnet_impl_UniquePtrFactory_Create_CdpKeyResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_CdpKeyResult_DownloadFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_CdpKeyResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_CdpKeyResult_DownloadFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_CdpKeyResult

// @f4 0x142619030
namespace ns_bnet_impl_UniquePtrFactory_Create_FileChunk_DownloadFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_FileChunk_DownloadFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_FileChunk_DownloadFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_FileChunk_DownloadFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_FileChunk_DownloadFlow

// @f4 0x1426190c0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_FileChunk {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_FileChunk(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_FileChunk(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_FileChunk);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_FileChunk

// @f4 0x142619e60
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t[];
void bnet_UniquePtr_StaticCast_bnet_std_DownloadFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_DownloadFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_bnet_std_DownloadFlow(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t, key, 0);
    return self;
}

// @f4 0x142619ec0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_CdpFileInfoResult_DownloadFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_CdpFileInfoResult(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_CdpFileInfoResult_DownloadFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_CdpFileInfoResult_DownloadFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_CdpFileInfoResult as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_CdpFileInfoResult_DownloadFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_CdpFileInfoResult_DownloadFlow(this, name, bnet_impl_Memory_Deleter_UniquePtr_CdpFileInfoResult, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_CdpFileInfoResult_DownloadFlow

// @f4 0x142619f20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_CdpKeyResult_DownloadFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_CdpKeyResult(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_CdpKeyResult_DownloadFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_CdpKeyResult_DownloadFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_CdpKeyResult as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_CdpKeyResult_DownloadFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_CdpKeyResult_DownloadFlow(this, name, bnet_impl_Memory_Deleter_UniquePtr_CdpKeyResult, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_CdpKeyResult_DownloadFlow

// @f4 0x142619f80
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_FileChunk_DownloadFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_FileChunk(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_FileChunk_DownloadFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_FileChunk_DownloadFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_FileChunk as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_FileChunk_DownloadFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_FileChunk_DownloadFlow(this, name, bnet_impl_Memory_Deleter_UniquePtr_FileChunk, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_FileChunk_DownloadFlow

// @f4 0x142619fe0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_FileChunk {
void bnet_impl_Memory_Deleter_bnet_BaseCallback();

class Object
{
public:
    Object* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_FileChunk(void* arg, void* unused, void* c);
    void bnet_UniquePtr_StaticCast_FileChunk_BaseCallback(void* arg, void (*callback)(), void* c, int flags);
};

Object* Object::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_FileChunk(void* arg, void* unused, void* c)
{
    bnet_UniquePtr_StaticCast_FileChunk_BaseCallback(arg, bnet_impl_Memory_Deleter_bnet_BaseCallback, c, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_FileChunk

// @f4 0x142620c40
namespace ns_bnet_impl_UniquePtrFactory_Create_FixedVector_UgcContent_25 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_FixedVector_UgcContent(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_FixedVector_UgcContent_25(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_FixedVector_UgcContent);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_FixedVector_UgcContent_25

// @f4 0x142620c70
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcPagedContentListResult {
struct CallbackRecord;
void bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult(CallbackRecord* record);

typedef std::unique_ptr<CallbackRecord, void (*)(CallbackRecord*)> CallbackRecordPtr;

CallbackRecordPtr bnet_impl_UniquePtrFactory_Create_bnet_UgcPagedContentListResult(CallbackRecord* record)
{
    return CallbackRecordPtr(record, bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcPagedContentListResult

// @f4 0x142621030
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcPagedContentListResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcPagedContentListResult_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142624cb0
namespace ns_bnet_impl_UniquePtrFactory_Create_Count {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_Count(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_Count(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_Count);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Count

// @f4 0x1426250d0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_Count {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_Count(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_Count(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_Count(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_Count(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_Count

// @f4 0x142627b30
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcType {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_UgcType(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_UgcType(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_UgcType(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_UgcType(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcType

// @f4 0x142629170
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcContent {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcContent(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcContent(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcContent);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcContent

// @f4 0x1426292e0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcContent {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_UgcContent_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcContent(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcContent(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_UgcContent_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcContent

// @f4 0x14262a2f0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcUploadDetails {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcUploadDetails(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcUploadDetails(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcUploadDetails);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcUploadDetails

// @f4 0x14262a450
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcUploadDetails {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_UgcUploadDetails(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_UgcUploadDetails(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_UgcUploadDetails(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_UgcUploadDetails(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UgcUploadDetails

// @f4 0x14262b680
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcCreationResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcCreationResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcCreationResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcCreationResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcCreationResult

// @f4 0x14262b9b0
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_UgcCreationResult_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcCreationResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcCreationResult_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x14262e440
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_FixedVector_UgcContent_25(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_FixedVector_UgcContent_25(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_FixedVector_UgcContent_25(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x14262ed70
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcListCategoriesResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcListCategoriesResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcListCategoriesResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcListCategoriesResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcListCategoriesResult

// @f4 0x14262f1a0
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcListCategoriesResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcListCategoriesResult_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142630fe0
namespace ns_bnet_impl_UniquePtrFactory_Create_32_16 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_32_16(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_32_16(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_32_16);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_32_16

// @f4 0x142631400
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_32_16(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_32_16(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_32_16(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142633310
namespace ns_bnet_impl_UniquePtrFactory_Create_Platform {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_Platform(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_Platform(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_Platform);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Platform

// @f4 0x1426336e0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_Platform {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_Platform(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_Platform(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_Platform(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_Platform(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_Platform

// @f4 0x142634d50
namespace ns_bnet_impl_UniquePtrFactory_Create_128_8 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_128_8(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_128_8(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_128_8);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_128_8

// @f4 0x142634f60
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_128_8(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_128_8(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_128_8(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142636f60
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcAuthor {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_UgcAuthor(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_UgcAuthor(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_UgcAuthor);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcAuthor

// @f4 0x142637140
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_UgcAuthor(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcAuthor(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcAuthor(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142638220
namespace ns_bnet_impl_UniquePtrFactory_Create_UgcNotification {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_UgcNotification(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_UgcNotification(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_UgcNotification);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UgcNotification

// @f4 0x1426383a0
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_UgcNotification(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcNotification(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcNotification(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x1426397a0
namespace ns_bnet_impl_UniquePtrFactory_Create_FixedVector {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_FixedVector_FixedString(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_FixedVector(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_FixedVector_FixedString);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_FixedVector

// @f4 0x142639a00
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_Callback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_Callback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback

// @f4 0x14263e330
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_UgcReleaseNote(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_UgcReleaseNote(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UgcReleaseNote(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142647be0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_WinHttpTransport {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_WinHttpTransport(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_WinHttpTransport(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_WinHttpTransport);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_WinHttpTransport

// @f4 0x142649bb0
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_588386b9 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_588386b9(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_588386b9(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_588386b9);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_588386b9

// @f4 0x142649ee0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_588386b9 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_lambda_588386b9(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_lambda_588386b9(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_lambda_588386b9(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_lambda_588386b9(this, name, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_lambda_588386b9

// @f4 0x14264c720
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_bool_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_bool_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool

// @f4 0x14264d020
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_ListLegalDocumentsFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_std_ListLegalDocumentsFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_std_ListLegalDocumentsFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_std_ListLegalDocumentsFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264d140
namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_ListLegalDocumentsFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_LegalDocument_ListLegalDocumentsFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_LegalDocument_ListLegalDocumentsFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_LegalDocument_ListLegalDocumentsFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264d1d0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_FileDownloader {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_FileDownloader(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_FileDownloader(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_FileDownloader);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_FileDownloader

// @f4 0x14264da10
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ListLegalDocumentsFlow {
struct OwnedObject;
typedef void (*ObjectDeleter)(OwnedObject* object);

struct ObjectOwner
{
    OwnedObject* object;
    ObjectDeleter deleter;

    ObjectOwner* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ListLegalDocumentsFlow(OwnedObject*& source, ObjectDeleter destinationDeleter, ObjectDeleter sourceDeleter);
};

void bnet_impl_Memory_Deleter_bnet_std_void_t(OwnedObject* object);
ObjectOwner* bnet_UniquePtr_StaticCast_bnet_std_ListLegalDocumentsFlow(ObjectOwner* owner, OwnedObject*& source,
    ObjectDeleter deleter, ObjectDeleter sourceDeleter, int32_t movePolicy);

ObjectOwner* ObjectOwner::bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ListLegalDocumentsFlow(OwnedObject*& source, ObjectDeleter destinationDeleter, ObjectDeleter sourceDeleter)
{
    bnet_UniquePtr_StaticCast_bnet_std_ListLegalDocumentsFlow(this, source, bnet_impl_Memory_Deleter_bnet_std_void_t, sourceDeleter, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ListLegalDocumentsFlow

// @f4 0x14264da70
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_ListLegalDocumentsFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_LegalDocument_ListLegalDocumentsFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_ListLegalDocumentsFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_ListLegalDocumentsFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_LegalDocument_ListLegalDocumentsFlow(this, name, bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_ListLegalDocumentsFlow

// @f4 0x14264dad0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_LegalDocument_5(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_LegalDocument_5(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5

// @f4 0x14264db30
extern const char bnet_impl_Memory_Deleter_bnet_Job[];
void bnet_UniquePtr_StaticCast_FileDownloader(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_FileDownloader(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_FileDownloader(self, input, bnet_impl_Memory_Deleter_bnet_Job, key, 0);
    return self;
}

// @f4 0x14264fbb0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountLinkingResult {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_AccountLinkingResult_address(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, bnet_impl_Memory_Deleter_bnet_AccountLinkingResult_address);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountLinkingResult

// @f4 0x14264fd70
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_AccountLinkingResult_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountLinkingResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_AccountLinkingResult_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x1426512a0
namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_AccountQuickCreateFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_LegalDocument_AccountQuickCreateFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_LegalDocument_AccountQuickCreateFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_LegalDocument_AccountQuickCreateFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_AccountQuickCreateFlow

// @f4 0x142651330
namespace ns_bnet_impl_UniquePtrFactory_Create_BeamUserData {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_BeamUserData_AccountQuickCreateFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_BeamUserData(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_BeamUserData_AccountQuickCreateFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_BeamUserData

// @f4 0x1426513c0
namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_5 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_FixedVector_LegalDocument(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_LegalDocument_5(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_FixedVector_LegalDocument);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_5

// @f4 0x1426513f0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_BeamAuthResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_BeamAuthResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult

// @f4 0x142651c10
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AccountQuickCreateFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_LegalDocument_AccountQuickCreateFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AccountQuickCreateFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AccountQuickCreateFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_LegalDocument_AccountQuickCreateFlow(this, name, bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AccountQuickCreateFlow

// @f4 0x142651c70
extern const char bnet_impl_Memory_Deleter_UniquePtr_BeamUserData_address[];
void bnet_UniquePtr_StaticCast_BeamUserData_AccountQuickCreateFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BeamUserData_AccountQuickCreateFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_BeamUserData_AccountQuickCreateFlow(self, input, bnet_impl_Memory_Deleter_UniquePtr_BeamUserData_address, key, 0);
    return self;
}

// @f4 0x142653c30
namespace ns_bnet_impl_UniquePtrFactory_Create_AnonymousAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_AnonymousAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_AnonymousAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_AnonymousAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_AnonymousAuthenticationFlow

// @f4 0x142654010
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_AnonymousAuthenticationFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_AnonymousAuthenticationFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_AnonymousAuthenticationFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_AnonymousAuthenticationFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_AnonymousAuthenticationFlow(this, name, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_AnonymousAuthenticationFlow

// @f4 0x142654710
namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAnonymousCreateFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_SessionAnonymousCreateFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_SessionAnonymousCreateFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_SessionAnonymousCreateFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAnonymousCreateFlow

// @f4 0x142654a10
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_SessionAnonymousCreateFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_SessionAnonymousCreateFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_SessionAnonymousCreateFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_SessionAnonymousCreateFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_SessionAnonymousCreateFlow(this, name, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_SessionAnonymousCreateFlow

// @f4 0x142655100
namespace ns_bnet_impl_UniquePtrFactory_Create_SessionQuickCreateFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_SessionQuickCreateFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_SessionQuickCreateFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_SessionQuickCreateFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_SessionQuickCreateFlow

// @f4 0x142655420
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_SessionQuickCreateFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_SessionQuickCreateFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_SessionQuickCreateFlow(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x142656510
namespace ns_bnet_impl_UniquePtrFactory_Create_BeamAuthResult_UserCredentialsAuthenticationFlow {
struct ScriptObject;
void bnet_impl_Memory_Deleter_BeamAuthResult_UserCredentialsAuthenticationFlow(ScriptObject* object);

typedef std::unique_ptr<ScriptObject, void (*)(ScriptObject*)> ScriptObjectPtr;

ScriptObjectPtr bnet_impl_UniquePtrFactory_Create_BeamAuthResult_UserCredentialsAuthenticationFlow(ScriptObject* object)
{
    return ScriptObjectPtr(object, bnet_impl_Memory_Deleter_BeamAuthResult_UserCredentialsAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x1426565a0
namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_UserCredentialsAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_SessionAuthResult_UserCredentialsAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_SessionAuthResult_UserCredentialsAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_SessionAuthResult_UserCredentialsAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142656cc0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_BeamAuthResult(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_BeamAuthResult as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow(this, name, bnet_impl_Memory_Deleter_UniquePtr_BeamAuthResult, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_UserCredentialsAuthenticationFlow

// @f4 0x142656d20
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_SessionAuthResult_UserCredentialsAuthenticationFlow(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x142657e80
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_ExternalAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_std_ExternalAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_std_ExternalAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_std_ExternalAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_ExternalAuthenticationFlow

// @f4 0x142657fa0
namespace ns_bnet_impl_UniquePtrFactory_Create_BeamAuthResult_ExternalAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_BeamAuthResult_ExternalAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_BeamAuthResult_ExternalAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_BeamAuthResult_ExternalAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x142658030
namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_ExternalAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_SessionAuthResult_ExternalAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_SessionAuthResult_ExternalAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_SessionAuthResult_ExternalAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_ExternalAuthenticationFlow

// @f4 0x142658960
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t[];
void bnet_UniquePtr_StaticCast_bnet_std_ExternalAuthenticationFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_ExternalAuthenticationFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_bnet_std_ExternalAuthenticationFlow(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t, key, 0);
    return self;
}

// @f4 0x1426589c0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_ExternalAuthenticationFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_BeamAuthResult(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_BeamAuthResult_ExternalAuthenticationFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_ExternalAuthenticationFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_BeamAuthResult as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_ExternalAuthenticationFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_BeamAuthResult_ExternalAuthenticationFlow(this, name, bnet_impl_Memory_Deleter_UniquePtr_BeamAuthResult, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_ExternalAuthenticationFlow

// @f4 0x142658a20
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_SessionAuthResult_ExternalAuthenticationFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_ExternalAuthenticationFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_SessionAuthResult_ExternalAuthenticationFlow(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x14265a190
namespace ns_bnet_impl_UniquePtrFactory_Create_GameCodeAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_GameCodeAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_GameCodeAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_GameCodeAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_GameCodeAuthenticationFlow

// @f4 0x14265a560
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_GameCodeAuthenticationFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_GameCodeAuthenticationFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_GameCodeAuthenticationFlow(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x14265ac70
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_UnlinkAccountFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_std_UnlinkAccountFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_std_UnlinkAccountFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_std_UnlinkAccountFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_UnlinkAccountFlow

// @f4 0x14265ad90
namespace ns_bnet_impl_UniquePtrFactory_Create_UpgradeTokenResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_UpgradeTokenResult_UnlinkAccountFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_UpgradeTokenResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_UpgradeTokenResult_UnlinkAccountFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_UpgradeTokenResult

// @f4 0x14265b3d0
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t[];
void bnet_UniquePtr_StaticCast_bnet_std_UnlinkAccountFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UnlinkAccountFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_bnet_std_UnlinkAccountFlow(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t, key, 0);
    return self;
}

// @f4 0x14265b430
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UpgradeTokenResult_UnlinkAccountFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_UpgradeTokenResult(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_UpgradeTokenResult_UnlinkAccountFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_UpgradeTokenResult_UnlinkAccountFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_UpgradeTokenResult as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_UpgradeTokenResult_UnlinkAccountFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_UpgradeTokenResult_UnlinkAccountFlow(this, name, bnet_impl_Memory_Deleter_UniquePtr_UpgradeTokenResult, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_UpgradeTokenResult_UnlinkAccountFlow

// @f4 0x14265d7b0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_TwitchAccountInfoResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_TwitchAccountInfoResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult

// @f4 0x14265d950
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_TwitchAccountInfoResult(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_TwitchAccountInfoResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_TwitchAccountInfoResult(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x14265f250
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_SessionValidateResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_SessionValidateResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateResult

// @f4 0x14265f3b0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_SessionValidateResult {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_SessionValidateResult(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_SessionValidateResult(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_SessionValidateResult(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_SessionValidateResult(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_SessionValidateResult

// @f4 0x1426601a0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountInfoResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_AccountInfoResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_AccountInfoResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_AccountInfoResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountInfoResult

// @f4 0x142660370
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_AccountInfoResult {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_AccountInfoResult(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_AccountInfoResult(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_AccountInfoResult(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_AccountInfoResult(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_AccountInfoResult

// @f4 0x142661010
namespace ns_bnet_impl_UniquePtrFactory_Create_ExternalAccountInfo {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_RetrieveExternalAccountJob(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_ExternalAccountInfo(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_RetrieveExternalAccountJob);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_ExternalAccountInfo

// @f4 0x1426610a0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountRequest

// @f4 0x142661560
extern const char bnet_impl_Memory_Deleter_UniquePtr_ExternalAccountInfo_address[];
void bnet_UniquePtr_StaticCast_RetrieveExternalAccountJob(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_RetrieveExternalAccountJob(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_RetrieveExternalAccountJob(self, input, bnet_impl_Memory_Deleter_UniquePtr_ExternalAccountInfo_address, key, 0);
    return self;
}

// @f4 0x142662b30
namespace ns_bnet_impl_UniquePtrFactory_Create_ExternalIdAccountInfo {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_ExternalIdAccountInfo(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_ExternalIdAccountInfo(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_ExternalIdAccountInfo);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_ExternalIdAccountInfo

// @f4 0x142662fe0
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_ExternalIdAccountInfo(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_ExternalIdAccountInfo(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_ExternalIdAccountInfo(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142667730
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_FixedString_2000(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_FixedString_2000(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_FixedString_2000(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x1426686a0
namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountLinkFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_GameAccountLinkFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_GameAccountLinkFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_GameAccountLinkFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountLinkFlow

// @f4 0x142668a80
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_GameAccountLinkFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_GameAccountLinkFlow(this, name, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkFlow

// @f4 0x142669160
namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountLinkConflictResolveFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_GameAccountLinkConflictResolveFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountLinkConflictResolveFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_GameAccountLinkConflictResolveFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountLinkConflictResolveFlow

// @f4 0x142669530
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_GameAccountLinkConflictResolveFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_GameAccountLinkConflictResolveFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_GameAccountLinkConflictResolveFlow(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x142669bd0
namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalLinkConflictResolveFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_GameAccountExternalLinkConflictResolveFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalLinkConflictResolveFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_GameAccountExternalLinkConflictResolveFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalLinkConflictResolveFlow

// @f4 0x142669fa0
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_GameAccountExternalLinkConflictResolveFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkConflictResolveFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_GameAccountExternalLinkConflictResolveFlow(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x14266a650
namespace ns_bnet_impl_UniquePtrFactory_Create_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266a6e0
namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266ad30
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_BeamAuthResult(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_BeamAuthResult as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(this, name, bnet_impl_Memory_Deleter_UniquePtr_BeamAuthResult, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow

// @f4 0x14266ad90
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x14266ba30
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_GameAccountExternalAuthenticationFlow {
// The destroy hook stored into the wrapper. src: shared symbol map
void bnet_impl_Memory_Deleter_GameAccountExternalAuthenticationFlow();

typedef volatile uint32_t published_word;

struct HookedObject {
    void* context;
    void* destroy;
};

// Builds a hooked-object wrapper: the caller's context plus the destroy hook, returned in rax.
// src: name paired with the shared DestroyHookedObject symbol at 0x14266bd40 (HookedObject builder).
HookedObject* CreateHookedObject(HookedObject* self, void* arg) {
    uint32_t scratch[4];
    // Publish the initial zero word before the wrapper is filled in.
    ((published_word*)scratch)[0] = 0;
    self->context = arg;
    self->destroy = (void*)&bnet_impl_Memory_Deleter_GameAccountExternalAuthenticationFlow;
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266bb50
namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalAuthenticationFlow {
class HookedObject
{
public:
    virtual void* Destroy(unsigned int flags) = 0;
};

void DestroyHookedObject(HookedObject* object);

typedef std::unique_ptr<HookedObject, void (*)(HookedObject*)> HookedObjectPtr;

// src: reasoned name (pointer wrapped with its delete function DestroyHookedObject)
HookedObjectPtr MakeHookedObjectUniquePtr(HookedObject* object)
{
    return HookedObjectPtr(object, DestroyHookedObject);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266c210
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow(this, name, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_std_GameAccountExternalAuthenticationFlow

// @f4 0x14266c270
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow {
// bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow: initialises the object through the general initialiser, supplying the default
// handler bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo and a zero option. Returns the object.

typedef void (*DefaultHandler)();

void bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo();

struct HandlerObject
{
    HandlerObject* bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow(void* a_source, void* a_unused, void* a_context);
    void bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow(void* a_source, DefaultHandler a_handler, void* a_context, int a_option);
};

HandlerObject* HandlerObject::bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow(void* a_source, void* a_unused, void* a_context)
{
    bnet_UniquePtr_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow(a_source, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, a_context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_SessionAuthResult_GameAccountExternalAuthenticationFlow

// @f4 0x14266cfb0
namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_GameAccountExternalLinkFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_GameAccountExternalLinkFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkFlow

// @f4 0x14266d3b0
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_GameAccountExternalLinkFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_GameAccountExternalLinkFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_GameAccountExternalLinkFlow(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x14266daa0
namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountGameCodeAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_GameAccountGameCodeAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountGameCodeAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_GameAccountGameCodeAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountGameCodeAuthenticationFlow

// @f4 0x14266de70
extern const char bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_GameAccountGameCodeAuthenticationFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_GameAccountGameCodeAuthenticationFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_GameAccountGameCodeAuthenticationFlow(self, input, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, key, 0);
    return self;
}

// @f4 0x14266e530
extern "C" void bnet_impl_Memory_Deleter_SessionResumeFlow(void* object);

// A holder that owns one object together with the function that releases it.
// src: reasoned name
struct Holder {
    void* object;
    void (*release)(void*);
};

// The state word published while the holder is attached.  src: reasoned name
struct AttachState {
    volatile int32_t state;
    char pad[0x0c];
};

// Attaches an object to a holder and installs its release function.
// src: reasoned name
extern "C" Holder* bnet_impl_UniquePtrFactory_Create_SessionResumeFlow(Holder* out, void* object)
{
    AttachState state = { 0 };
    out->object = object;
    out->release = &bnet_impl_Memory_Deleter_SessionResumeFlow;
    return out;
}

// @f4 0x14266e8f0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_SessionResumeFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_SessionResumeFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_SessionResumeFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_SessionResumeFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_SessionResumeFlow(this, name, bnet_impl_Memory_Deleter_SessionAuthResult_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_SessionResumeFlow

// @f4 0x14266efb0
namespace ns_bnet_impl_UniquePtrFactory_Create_NewGameSessionFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_NewGameSessionFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_NewGameSessionFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_NewGameSessionFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_NewGameSessionFlow

// @f4 0x14266f3f0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_NewGameSessionFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_std_void_t(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_NewGameSessionFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_NewGameSessionFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_std_void_t as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_NewGameSessionFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_NewGameSessionFlow(this, name, bnet_impl_Memory_Deleter_bnet_std_void_t, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_NewGameSessionFlow

// @f4 0x14266fe10
namespace ns_bnet_impl_UniquePtrFactory_Create_Vector {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_Entitlements_Item_address(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_Entitlements_Item_address);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Vector

// @f4 0x14266fff0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Vector_Entitlements_Item {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_Vector_Entitlements_Item_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Vector_Entitlements_Item(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Vector_Entitlements_Item(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_Vector_Entitlements_Item_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Vector_Entitlements_Item

// @f4 0x1426725a0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_ConsumeResponse {
struct Request1426725a0;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_ConsumeResponse(Request1426725a0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426725a0 {
    Request1426725a0* bnet_impl_UniquePtrFactory_StaticCast_ConsumeResponse(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request1426725a0* Request1426725a0::bnet_impl_UniquePtrFactory_StaticCast_ConsumeResponse(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_ConsumeResponse(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_ConsumeResponse

// @f4 0x142684bd0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_Balance {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_Balance(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_Balance(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_Balance);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_Balance

// @f4 0x142684d70
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_VCCS_Wallet_Balance_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_Balance(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_VCCS_Wallet_Balance_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142685b60
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseResult

// @f4 0x142685d60
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_VCCS_Wallet_PurchaseResult_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_PurchaseResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_VCCS_Wallet_PurchaseResult_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x142686ad0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_UgcMtxPurchaseFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_std_UgcMtxPurchaseFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_std_UgcMtxPurchaseFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_std_UgcMtxPurchaseFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_std_UgcMtxPurchaseFlow

// @f4 0x142686bf0
namespace ns_bnet_impl_UniquePtrFactory_Create_PurchaseResult_UgcMtxPurchaseFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_PurchaseResult_UgcMtxPurchaseFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_PurchaseResult_UgcMtxPurchaseFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_PurchaseResult_UgcMtxPurchaseFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_PurchaseResult_UgcMtxPurchaseFlow

// @f4 0x142687270
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t[];
void bnet_UniquePtr_StaticCast_bnet_std_UgcMtxPurchaseFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_UgcMtxPurchaseFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_bnet_std_UgcMtxPurchaseFlow(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t, key, 0);
    return self;
}

// @f4 0x1426872d0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_PurchaseResult_UgcMtxPurchaseFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_PurchaseResult(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_PurchaseResult_UgcMtxPurchaseFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_PurchaseResult_UgcMtxPurchaseFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_PurchaseResult as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_PurchaseResult_UgcMtxPurchaseFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_PurchaseResult_UgcMtxPurchaseFlow(this, name, bnet_impl_Memory_Deleter_UniquePtr_VCCS_Wallet_PurchaseResult, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_PurchaseResult_UgcMtxPurchaseFlow

// @f4 0x14268acf0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_Item {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_Item(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_Item(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_Item);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_Item

// @f4 0x14268af30
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_VCCS_Catalog_Item_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Catalog_Item(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_VCCS_Catalog_Item_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x14268d510
namespace ns_bnet_impl_UniquePtrFactory_Create_Vector_Catalog {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_VCCS_Catalog_Item_address(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_VCCS_Catalog_Item_address);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Vector_Catalog

// @f4 0x14268d910
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_ListItemsResult(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_ListItemsResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_ListItemsResult(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x1426929d0
namespace ns_bnet_impl_UniquePtrFactory_Create_CMS_Message_5 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_FixedVector_CMS(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_CMS_Message_5(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_FixedVector_CMS);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_CMS_Message_5

// @f4 0x142692d60
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_5 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_CMS_Message_5(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_5(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_5(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_CMS_Message_5(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_5

// @f4 0x142695000
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Status_ExtServerStatusResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_Status_ExtServerStatusResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_Status_ExtServerStatusResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_Status_ExtServerStatusResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Status_ExtServerStatusResult

// @f4 0x142695200
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Status_ExtServerStatusResult {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_Status_ExtServerStatusResult_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Status_ExtServerStatusResult(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Status_ExtServerStatusResult(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_Status_ExtServerStatusResult_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Status_ExtServerStatusResult

// @f4 0x1426979e0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_uint64 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_uint64_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_uint64(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_uint64(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_uint64_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_uint64

// @f4 0x1426997d0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpFileInfoResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_CdpFileInfoResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_CdpFileInfoResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_CdpFileInfoResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpFileInfoResult

// @f4 0x142699bc0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpFileInfoResult {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_CdpFileInfoResult_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpFileInfoResult(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpFileInfoResult(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_CdpFileInfoResult_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpFileInfoResult

// @f4 0x14269cac0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpKeyResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_CdpKeyResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_CdpKeyResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_CdpKeyResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpKeyResult

// @f4 0x14269ce80
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_CdpKeyResult_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpKeyResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_CdpKeyResult_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x1426b9a50
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_SessionAuthResult_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_SessionAuthResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_SessionAuthResult_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x1426ba560
namespace ns_bnet_impl_UniquePtrFactory_Create_FileChunk_LegalDocument {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_FileChunk_LegalDocument(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_FileChunk_LegalDocument(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_FileChunk_LegalDocument);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_FileChunk_LegalDocument

// @f4 0x1426ba680
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_LegalDocumentContent {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_LegalDocumentContent(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_LegalDocumentContent(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_LegalDocumentContent);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_LegalDocumentContent

// @f4 0x1426ba9f0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_FileChunk_LegalDocument {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_UniquePtr_FileChunk(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_FileChunk_LegalDocument(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_FileChunk_LegalDocument(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_UniquePtr_FileChunk as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_FileChunk_LegalDocument(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_FileChunk_LegalDocument(this, name, bnet_impl_Memory_Deleter_UniquePtr_FileChunk, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_FileChunk_LegalDocument

// @f4 0x1426bc9f0
namespace ns_bnet_impl_UniquePtrFactory_Create_40_AuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_40_AuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_40_AuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_40_AuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_40_AuthenticationFlow

// @f4 0x1426bcb00
namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_AuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_LegalDocument_AuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_LegalDocument_AuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_LegalDocument_AuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_LegalDocument_AuthenticationFlow

// @f4 0x1426bcb90
namespace ns_bnet_impl_UniquePtrFactory_Create_CdpAuthenticationResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_CdpAuthenticationResult_AuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_CdpAuthenticationResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_CdpAuthenticationResult_AuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_CdpAuthenticationResult

// @f4 0x1426bcc20
namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_bfa368bf {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_lambda_bfa368bf(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_lambda_bfa368bf(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_lambda_bfa368bf);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_lambda_bfa368bf

// @f4 0x1426bcd90
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_AccountResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_AccountResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_AccountResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountResult

// @f4 0x1426bcdc0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ListRequiredLegalDocumentsRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_ListRequiredLegalDocumentsRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_ListRequiredLegalDocumentsRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_ListRequiredLegalDocumentsRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ListRequiredLegalDocumentsRequest

// @f4 0x1426bdba0
extern const char bnet_impl_Memory_Deleter_bnet_std_void_t[];
void bnet_UniquePtr_StaticCast_lambda_bfa368bf(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_lambda_bfa368bf(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_lambda_bfa368bf(self, input, bnet_impl_Memory_Deleter_bnet_std_void_t, key, 0);
    return self;
}

// @f4 0x1426bdc00
extern const char bnet_impl_Memory_Deleter_FixedString_40_address[];
void bnet_UniquePtr_StaticCast_40_AuthenticationFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_40_AuthenticationFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_40_AuthenticationFlow(self, input, bnet_impl_Memory_Deleter_FixedString_40_address, key, 0);
    return self;
}

// @f4 0x1426bdc60
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AuthenticationFlow {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_LegalDocument_AuthenticationFlow(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AuthenticationFlow(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AuthenticationFlow(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_LegalDocument_AuthenticationFlow(this, name, bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_LegalDocument, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_AuthenticationFlow

// @f4 0x1426bdcc0
extern const char bnet_impl_Memory_Deleter_UniquePtr_CdpAuthenticationResult_address[];
void bnet_UniquePtr_StaticCast_CdpAuthenticationResult_AuthenticationFlow(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_CdpAuthenticationResult_AuthenticationFlow(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_CdpAuthenticationResult_AuthenticationFlow(self, input, bnet_impl_Memory_Deleter_UniquePtr_CdpAuthenticationResult_address, key, 0);
    return self;
}

// @f4 0x1426bdd20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountResult_AccountAuthenticationStatus {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_AccountResult_AccountAuthenticationStatus_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountResult_AccountAuthenticationStatus(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountResult_AccountAuthenticationStatus(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_AccountResult_AccountAuthenticationStatus_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountResult_AccountAuthenticationStatus

// @f4 0x1426c1a20
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_BeamUserData_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamUserData(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_BeamUserData_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x1426c2f20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamAuthResult {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_BeamAuthResult_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamAuthResult(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamAuthResult(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_BeamAuthResult_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamAuthResult

// @f4 0x1426c3bf0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UpgradeTokenResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UpgradeTokenResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UpgradeTokenResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UpgradeTokenResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UpgradeTokenResult

// @f4 0x1426c3db0
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_UpgradeTokenResult_BaseCallback(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UpgradeTokenResult(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_UpgradeTokenResult_BaseCallback(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}

// @f4 0x1426c5ef0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BeamUserData {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_BeamUserData(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_BeamUserData(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_BeamUserData);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BeamUserData

// @f4 0x1426c6890
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ExternalAccountInfo {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_ExternalAccountInfo(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_ExternalAccountInfo(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_ExternalAccountInfo);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ExternalAccountInfo

// @f4 0x1426c69a0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_ExternalAccountInfo {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_ExternalAccountInfo_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_ExternalAccountInfo(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_ExternalAccountInfo(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_ExternalAccountInfo_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_ExternalAccountInfo

// @f4 0x1426ce500
namespace ns_bnet_impl_UniquePtrFactory_Create_Mapping {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_Mapping(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_Mapping(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_Mapping);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Mapping

// @f4 0x1426dbdf0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpAuthenticationResult {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_CdpAuthenticationResult(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, bnet_impl_Memory_Deleter_bnet_CdpAuthenticationResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpAuthenticationResult

// @f4 0x1426dbf90
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_CdpAuthenticationResult_BaseCallback(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_CdpAuthenticationResult_BaseCallback(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult

// @f4 0x1426dcc90
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_User {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_User(BNetOwnedObject* object);

// src: reasoned name (bnet object pointer wrapped with its delete function)
std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)>(object, bnet_impl_Memory_Deleter_bnet_User);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_User

// @f4 0x1426dd570
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_FixedString_40(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_FixedString_40(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_FixedString_40(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
