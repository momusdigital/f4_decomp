// Functions of bsplatform/BSBethesdaPlatform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <map>
#include <windows.h>
#include <stdarg.h>
#include "MemoryManager.h"
#include <vector>
#include <chrono>
#include "BSSpinLock.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <utility>
#include "Setting.h"
#include <stdlib.h>
#include "shared/BGSProcedureRange.h"
#include "shared/CallbackSlot.h"
#include "shared/RefStub.h"
#include "shared/SettingLifetime.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStaticStringT.h"

// @f4 0x142571ec0  bsplatform/BSBethesdaPlatform.cpp:112
namespace ns_BSPlatform_BSBethesdaPlatform_InitSDM {
namespace BSPlatform {
class BSBethesdaPlatform {
public:
    BSBethesdaPlatform();
    static void InitSDM();
};
}

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSPlatform[];

// src: PC_PDB_2019 0x142571ec0
void BSPlatform::BSBethesdaPlatform::InitSDM() {
    if (!BSTSingletonSDMBase_pinstanceS_BSPlatform) {
        void* storage = BSTSingletonSDMOpStaticBuffer_cBuffer_BSPlatform;
        BSTSingletonSDMBase_pinstanceS_BSPlatform = new (storage) BSBethesdaPlatform();
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_InitSDM

// @f4 0x142571f00  bsplatform/BSBethesdaPlatform.cpp:120
namespace ns_BSPlatform_BSBethesdaPlatform_KillSDM {
extern "C" void BSPlatform_BSBethesdaPlatform_Shutdown(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSPlatform;

extern "C" void BSPlatform_BSBethesdaPlatform_KillSDM()
{
    BSPlatform_BSBethesdaPlatform_Shutdown(BSTSingletonSDMBase_pinstanceS_BSPlatform);
    void* obj = BSTSingletonSDMBase_pinstanceS_BSPlatform;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*DestroyFunc)(void*, uint32_t);
        DestroyFunc destroy = reinterpret_cast<DestroyFunc>(vtable[0]);
        destroy(obj, 0);
        BSTSingletonSDMBase_pinstanceS_BSPlatform = nullptr;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_KillSDM

// @f4 0x142577070  bsplatform/BSBethesdaPlatform.cpp:3691
namespace ns_BSPlatform_BSBethesdaPlatform_GetRequest {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct CriticalSectionGuard
{
    explicit CriticalSectionGuard(void* s) throw() : section(s) { EnterCriticalSection(section); }
    ~CriticalSectionGuard() throw() { if (section) LeaveCriticalSection(section); }

    void* section;
};

struct Entry;

struct BSBethesdaPlatform
{
    char pad00[0x148];
    std::map<uint64_t, Entry*> entries;   // 0x148
    char lock[0x28];                                 // 0x158

    Entry* BSPlatform_BSBethesdaPlatform_GetRequest(uint64_t key);
};

Entry* BSBethesdaPlatform::BSPlatform_BSBethesdaPlatform_GetRequest(uint64_t auiRequestId)
{
    CriticalSectionGuard guard(lock);
    Entry* result = 0;
    std::map<uint64_t, Entry*>::iterator it = entries.find(auiRequestId);
    if (it != entries.end())
        result = it->second;
    return result;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetRequest

// @f4 0x142577120  bsplatform/BSBethesdaPlatform.cpp:3712
namespace ns_BSPlatform_BSBethesdaPlatform_FlushRequest {
// The spin-then-sleep wait (as in the verified 0x1427af460 and 0x1424ac560).
// Q14: the sleep counter in this object, not a plain local: with a plain local the counter and the request ID swap
// their callee-saved registers (rdi/rbx) and save slots.
struct SpinWait
{
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000)
        {
            ++uiSleepCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019 (BSCriticalSection, 40 bytes: the Win32 critical section); member names reasoned
class BSCriticalSection
{
public:
    void Enter() { EnterCriticalSection(&CriticalSection); }
    void Leave() { LeaveCriticalSection(&CriticalSection); }

    CRITICAL_SECTION CriticalSection;
};

// src: reasoned name (the status of a request's bnet state, 0x1000000000006 while it is still pending)
unsigned __int64 bnet_AsyncOperationProxy_GetTerminationState(void* apRequestState);
// src: reasoned name (runs the bnet service's pending work when the service exists)
void bnet_BNet_Pump();

namespace BSPlatform
{
    // src: PC_PDB_2019 (BNetResult); the names of the values used here are reasoned
    enum BNetResult
    {
        BNET_SUCCESS = 0,
        BNET_INVALID_REQUEST = 2,
        BNET_REQUEST_NOT_FOUND = 4
    };

    // src: RTTI (BSPlatform::BSAsyncRequestBase has a vtable); the request state at +8 is reasoned: only its address is
    // used here, and the status call reads +0x0 and +0x10 of it
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        unsigned char RequestState[0x18];
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform: AsyncRequests +0x148, AsyncRequestsCS +0x158); the members
    // before them are left as one gap
    class BSBethesdaPlatform
    {
    public:
        unsigned char pad000[0x148];
        std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
        BSCriticalSection AsyncRequestsCS;

    private:
        BNetResult FlushRequest(unsigned __int64 auiRequestId);
    };

    const unsigned __int64 BNET_STATUS_PENDING = 0x1000000000006ULL;  // src: reasoned name (see bnet_AsyncOperationProxy_GetTerminationState)

    // src: PC_PDB_2019 0x142577120
    BNetResult BSBethesdaPlatform::FlushRequest(unsigned __int64 auiRequestId)
    {
        if (auiRequestId != static_cast<unsigned __int64>(-1))
        {
            AsyncRequestsCS.Enter();
            std::map<unsigned __int64, BSAsyncRequestBase*>::iterator it = AsyncRequests.find(auiRequestId);
            if (it != AsyncRequests.end())
            {
                SpinWait spinWait;
                for (; it != AsyncRequests.end(); it = AsyncRequests.find(auiRequestId))
                {
                    if (it->second == NULL)
                        break;
                    // Q14: the state's address in a local before the call: written in the call itself, the map's
                    // head pointer moves from r8 to rdx in the first find (12 rows)
                    void* pRequestState = it->second->RequestState;
                    if (bnet_AsyncOperationProxy_GetTerminationState(pRequestState) != BNET_STATUS_PENDING)
                        break;
                    AsyncRequestsCS.Leave();
                    spinWait.Wait();
                    bnet_BNet_Pump();
                    AsyncRequestsCS.Enter();
                }

                AsyncRequestsCS.Leave();
                return BNET_SUCCESS;
            }

            AsyncRequestsCS.Leave();
            return BNET_REQUEST_NOT_FOUND;
        }

        return BNET_INVALID_REQUEST;
    }
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_FlushRequest

// @f4 0x1425772d0  bsplatform/BSBethesdaPlatform.cpp:65
namespace ns_OnBDKError {
// Same code as 0x141085560 (matched). Original name unknown.

void BSPlatform_BSBNetLogger_SubmitResponseForLogging_BNetErrorResult(void*, void*, void*);

void OnBDKError(void* aOperationId, void* aErrorResult, void* aeErrorCode)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_BNetErrorResult(aOperationId, aeErrorCode, aErrorResult);
}
}   // namespace ns_OnBDKError

// @f4 0x142577420  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_BNetErrorResult {
extern "C" {
    void bnet_impl_Memory_Deleter_BNetErrorResult_EmptyStatus_BNetError(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_BNetErrorResult(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_BNetErrorResult_EmptyStatus_BNetError);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_BNetErrorResult

// @f4 0x142577480  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform {
// The Bethesda.net SDK's allocation hook (no symbol yet).
extern "C" void* (*bnet_impl_Memory_s_allocator_global)(size_t aSize);

namespace bnet
{
	class BNetErrorResult;
	struct EmptyStatus;

	enum BNetError
	{
	};

	template <class Result, class Status>
	class Callback
	{
	public:
		Callback(const Callback& arCallback);
		virtual ~Callback();

		unsigned char pad08[0x140 - 8];
	};

	template <class CallbackT, class Function>
	class CallbackWrapper : public CallbackT
	{
	public:
		virtual ~CallbackWrapper() {}

		Function pfnCallback;
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr();

		T* pObject;
	};

	namespace _impl
	{
		struct UniquePtrFactory
		{
			template <class T>
			static UniquePtr<T> Create(T* apObject);
		};
	}

	struct CallbackFactory
	{
		template <class T, class A1>
		static UniquePtr<T> Create(A1&& arg1)
		{
			return _impl::UniquePtrFactory::Create<T>(new (bnet_impl_Memory_s_allocator_global(sizeof(T))) T(arg1));
		}
	};

	typedef CallbackWrapper<Callback<BNetErrorResult, EmptyStatus>, void (*)(unsigned __int64, BNetErrorResult&&, BNetError, const EmptyStatus&)> ErrorResultCallbackWrapper;
}

// src: PC_PDB_2019 0x142577480
template bnet::UniquePtr<bnet::ErrorResultCallbackWrapper> bnet::CallbackFactory::Create<bnet::ErrorResultCallbackWrapper, const bnet::ErrorResultCallbackWrapper&>(const bnet::ErrorResultCallbackWrapper& a1);
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform

// @f4 0x142577510  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform_2 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class BNetErrorResult
{
public:
    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

struct EmptyStatus
{
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

typedef void (__cdecl* CallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, EmptyStatus const&);

template <class Base, class F>
class CallbackWrapper : public Base
{
public:
    CallbackWrapper(CallbackWrapper&& other)
        : Base(static_cast<Base&&>(other)), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackWrapper();

private:
    F m_fct;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef CallbackWrapper<ErrorCallback, CallbackFn> Wrapper;

namespace _impl
{
class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

class CallbackFactory
{
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x142577510
template <>
UniquePtr<Wrapper> CallbackFactory::Create<Wrapper, Wrapper>(Wrapper&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(Wrapper));
    Wrapper* callback = ::new (ptr) Wrapper(static_cast<Wrapper&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform_2

// @f4 0x1425775a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback {
extern "C" {
    void bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback

// @f4 0x142577600  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_BSTerminatedCallback {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    uint8_t m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    __int64 m28; // +0x28
    uint8_t pad30[0x8];
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x207u];
    void* m248; // +0x248
    unsigned char m250; // +0x250
    int8_t pad251[0x1ff];
    void* m450; // +0x450
};

extern uint8_t BSPlatform_BSTerminatedCallback_vftable[];
extern Object2* (*bnet_impl_Memory_s_allocator)(int, void*, void*, void*, int32_t);
void* bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback(void*, Object2*);

void* bnet_CallbackFactory_Create_BSTerminatedCallback(void* apArg1, Object* arg1, void* apArg3, void* apArg4)
{
    Object2* result;
    result = (Object2*)(bnet_impl_Memory_s_allocator(0x458, arg1, apArg3, apArg4, 0));
    Object2* value4;
    if (0 != result) {
        void* value2 = (&arg1->m0)[0];
        result->m8 = -1;
        (&result->m10)[0] = 0;
        result->m20 = 0;
        (&result->m28)[0] = -1;
        result->m38 = 0;
        result->m40 = 0;
        result->m248 = 0;
        result->m250 = 0;
        (&result->m0)[0] = BSPlatform_BSTerminatedCallback_vftable;
        (&result->m450)[0] = value2;
        value4 = result;
    } else {
        value4 = 0;
    }
    bnet_impl_UniquePtrFactory_Create_BSPlatform_BSTerminatedCallback(apArg1, value4);
    return apArg1;
}
}   // namespace ns_bnet_CallbackFactory_Create_BSTerminatedCallback

// @f4 0x1425776c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_BNetErrorResult {
namespace bnet {
struct FixedString;
}
void bnet_impl_detail_FixedString_Append_char_256_0_uint64(bnet::FixedString* apThis, const char* apText, uint64_t auiLength);
namespace bnet {

struct FixedString {
    FixedString& operator=(const FixedString& arOther) { uiLength = 0; acBuffer[0] = 0; bnet_impl_detail_FixedString_Append_char_256_0_uint64(this, arOther.acBuffer, arOther.uiLength); return *this; }
    uint64_t unk00;
    uint64_t uiLength;
    char acBuffer[256];
};

struct BNetErrorResult {
    uint64_t uiCode;
    FixedString kMessage;
    BNetErrorResult() : uiCode(0)
    {
        kMessage.uiLength = 0;
        kMessage.acBuffer[0] = 0;
    }
    BNetErrorResult& operator=(const BNetErrorResult& arOther)
    {
        uiCode = arOther.uiCode;
        kMessage = arOther.kMessage;
        return *this;
    }
};

struct BNetError { uint64_t unk; };
struct EmptyStatus { uint64_t unk; };

template <class R, class S>
class Callback {
public:
    void* vtable;
    uint64_t m_operationId;
    bool m_dataSet;
    R m_data;
    BNetError m_error;
    S m_status;
    template <class T> void DefaultData();
};

// src: PC_PDB_2019 0x1425776c0
template <> template <>
void Callback<BNetErrorResult, EmptyStatus>::DefaultData<BNetErrorResult>()
{
    m_data = BNetErrorResult();
}

}
}   // namespace ns_bnet_Callback_DefaultData_BNetErrorResult

// @f4 0x142577700  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
struct GameHeapObject
{
    virtual void unknown000(int deletionFlag) = 0;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(GameHeapObject* object);

void bnet_impl_Memory_Delete_Callback_BNetErrorResult_EmptyStatus(GameHeapObject* object)
{
    if (object == NULL)
        return;
    object->unknown000(0);
    bnet_impl_detail_ToValue_ctor_helper(object);
}

// @f4 0x142577730  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_BNetErrorResult_EmptyStatus_BNetError {
extern void *bnet_impl_detail_ToValue_ctor_helper;

struct PolymorphicObject
{
    virtual ~PolymorphicObject();
};

void bnet_impl_Memory_Delete_BNetErrorResult_EmptyStatus_BNetError(PolymorphicObject *ptr)
{
    if (ptr)
    {
        ptr->~PolymorphicObject();
        ((void (*)(void *))bnet_impl_detail_ToValue_ctor_helper)(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_BNetErrorResult_EmptyStatus_BNetError

// @f4 0x142577760  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_BSPlatform_BSTerminatedCallback {
class BSTerminatedCallback {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_BSPlatform_BSTerminatedCallback(BSTerminatedCallback* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_BSPlatform_BSTerminatedCallback

// @f4 0x142577790  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_Callback_BNetErrorResult_EmptyStatus {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_Callback_BNetErrorResult_EmptyStatus(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_Callback_BNetErrorResult_EmptyStatus

// @f4 0x1425777c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_BNetErrorResult_EmptyStatus_BNetError {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_BNetErrorResult_EmptyStatus_BNetError(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_BNetErrorResult_EmptyStatus_BNetError

// @f4 0x1425777f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback {
// bnet::_impl::Memory::Deleter<BSPlatform::BSTerminatedCallback>  // src: PDB 1.10.155

struct BSTerminatedCallback;  // src: PDB 1.10.155

// The callback object starts with a pointer to its dispatch table; slot 0 is
// the vector deleting destructor, which takes the object and a flags word.
struct BSTerminatedCallbackVtbl  // src: PDB 1.10.155
{
    void (*dtr_BaseCallback)(BSTerminatedCallback*, int);
};

struct BSTerminatedCallback  // src: PDB 1.10.155
{
    BSTerminatedCallbackVtbl* vtable;
};

typedef void (*DeallocateFn)(BSTerminatedCallback*);

// The allocator's deallocate routine is stored as a function pointer here.
extern DeallocateFn bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback(BSTerminatedCallback* ptr)
{
    if (ptr != nullptr)
    {
        ptr->vtable->dtr_BaseCallback(ptr, 0);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_BSPlatform_BSTerminatedCallback

// @f4 0x142577820  sdk/bethesdanet/bnet-sdk-cpp/include/logger/Logger.h:227
namespace ns_bnet_Logger_Log_bnet_BdkMemoryLogT {
extern bool bnet_BdkMemoryLogT_s_isEnabled;
extern int bnet_BdkMemoryLogT_s_channel;

// Writes one formatted line to the log for the given channel name.
void bnet_Logger_Log(int level, int category, const char* channel, const char* format, va_list args);

// Logs a formatted message on the "BDK Memory" channel when that channel is enabled.
void bnet_Logger_Log_bnet_BdkMemoryLogT(int logLevel, const char* format, ...)
{
    if (bnet_BdkMemoryLogT_s_isEnabled)
    {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log(logLevel, bnet_BdkMemoryLogT_s_channel, "BDK Memory", format, args);
        va_end(args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkMemoryLogT

// @f4 0x142577860  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:165
namespace ns_bnet_MakeCallback_BNetErrorResult {
namespace bnet {

enum BNetError { BNET_OK = 0 };
struct EmptyStatus { uint64_t unk; };

struct FixedString {
    uint64_t unk00;
    uint64_t uiLength;
    char acBuffer[256];
};

class BNetErrorResult {
public:
    uint64_t uiCode;
    FixedString kMessage;
    BNetErrorResult() : uiCode(0)
    {
        kMessage.uiLength = 0;
        kMessage.acBuffer[0] = 0;
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback();
    virtual void Invoke();
};

template <class R, class S>
class Callback : public BaseCallback {
public:
    uint64_t m_operationId;
    bool m_dataSet;
    R m_data;
    uint64_t m_error;
    S m_status;
    Callback() : m_operationId(~0ULL), m_dataSet(false), m_error(BNET_OK) {}
};

template <class C, class F>
class CallbackWrapper : public C {
public:
    F m_function;
    CallbackWrapper(F afFunction) : m_function(afFunction) {}
    virtual void Invoke();
};

typedef void (*CallbackFn)(uint64_t, BNetErrorResult&&, BNetError, const EmptyStatus&);

template <class C, class F>
CallbackWrapper<C, F*> MakeCallback(F& afFunction)
{
    return CallbackWrapper<C, F*>(&afFunction);
}

}

// src: PC_PDB_2019 0x142577860
bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackFn> bnet_MakeCallback_BNetErrorResult(void (&fct)(uint64_t, bnet::BNetErrorResult&&, bnet::BNetError, const bnet::EmptyStatus&))
{
    return bnet::CallbackWrapper<bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>, bnet::CallbackFn>(&fct);
}
}   // namespace ns_bnet_MakeCallback_BNetErrorResult

// @f4 0x1425778a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform {
// src: PC_PDB_2019 0x1425778a0

extern "C" {
    extern void* (*bnet_impl_Memory_s_allocator)(size_t);
}

namespace bnet {

class BNetErrorResult;
struct EmptyStatus;
enum BNetError {};

template <class Res, class Stat>
class Callback {
public:
    virtual ~Callback();
    char m_pad[0x138];
    Callback(const Callback&);
};

template <class Base, class Fn>
class CallbackWrapper : public Base {
public:
    Fn m_fn;
    virtual ~CallbackWrapper();
};

namespace _impl {

class Memory {
public:
    template <class T, class Arg>
    static T* New(const Arg& arg1) {
        void* ptr = bnet_impl_Memory_s_allocator(sizeof(T));
        return new (ptr) T(arg1);
    }
};

} // namespace _impl
} // namespace bnet

typedef bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus> CB;
typedef void (*Fn)(unsigned __int64, bnet::BNetErrorResult&&, bnet::BNetError, bnet::EmptyStatus const&);
typedef bnet::CallbackWrapper<CB, Fn> CW;

template CW* bnet::_impl::Memory::New<CW, CW const&>(CW const& arg1);
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform

// @f4 0x142577910  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform_2 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class BNetErrorResult
{
public:
    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

struct EmptyStatus
{
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other);
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

typedef void (__cdecl* CallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, EmptyStatus const&);

template <class Base, class F>
class CallbackWrapper : public Base
{
public:
    CallbackWrapper(CallbackWrapper&& other)
        : Base(static_cast<Base&&>(other)), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackWrapper();

private:
    F m_fct;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef CallbackWrapper<ErrorCallback, CallbackFn> Wrapper;

namespace _impl
{
class Memory
{
public:
    template <class T, class Arg>
    static T* New(Arg&& arg1);
};

// src: PC_PDB_2019 0x142577910
template <>
Wrapper* Memory::New<Wrapper, Wrapper>(Wrapper&& arg1)
{
    void* ptr = bnet_impl_Memory_s_allocator(sizeof(Wrapper));
    return ::new (ptr) Wrapper(static_cast<Wrapper&&>(arg1));
}
}
}
}   // namespace ns_bnet_impl_Memory_New_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform_2

// @f4 0x142577980  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_BSTerminatedCallback {
struct BSBethesdaPlatform;
struct BSTerminatedCallback;

struct BSBethesdaPlatform
{
    void* __restrict m0; // +0x0
    BSTerminatedCallback* bnet_impl_Memory_New_BSTerminatedCallback() throw();
};

struct BSTerminatedCallback
{
    void* volatile m0; // +0x0
    volatile __int64 m8; // +0x8
    uint8_t m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    volatile __int64 m28; // +0x28
    bool pad30[0x8];
    void* m38; // +0x38
    volatile uint8_t m40; // +0x40
    bool pad41[0x207];
    void* volatile m248; // +0x248
    volatile unsigned char m250; // +0x250
    uint8_t pad251[0x1ff];
    void* m450; // +0x450
    ~BSTerminatedCallback() throw() {}
    __forceinline BSTerminatedCallback& operator=(const BSTerminatedCallback& rhs_) { m8 = rhs_.m8; m10 = (&rhs_.m10)[0]; m20 = (&rhs_.m20)[0]; m28 = (&rhs_.m28)[0]; m38 = (&rhs_.m38)[0]; m40 = rhs_.m40; m250 = (&rhs_.m250)[0]; m450 = (&rhs_.m450)[0]; memcpy(pad11, (&rhs_.pad11)[0], sizeof(pad11)); memcpy(pad30, (&rhs_.pad30)[0], sizeof(pad30)); memcpy(pad41, rhs_.pad41, sizeof(pad41)); memcpy(pad251, (&rhs_.pad251)[0], sizeof(pad251)); return *this; }
};

extern unsigned char BSPlatform_BSTerminatedCallback_vftable[];
extern BSTerminatedCallback* (*bnet_impl_Memory_s_allocator)(uint32_t);

BSTerminatedCallback* BSBethesdaPlatform::bnet_impl_Memory_New_BSTerminatedCallback()
{
    union { BSTerminatedCallback* result; unsigned char pad_1[12]; };
    BSBethesdaPlatform& self = *this;


    result = bnet_impl_Memory_s_allocator(0x458);
    BSTerminatedCallback* ret_p2;

    if (0 != result)
      {
          void* value2 = (&self.m0)[0];
          (&result->m10)[0] = 0;
          (&result->m20)[0] = 0;
          (&result->m8)[0] = -1;
          (&result->m28)[0] = -1;
          (&result->m40)[0] = 0;
          (&result->m38)[0] = 0;
          (&result->m248)[0] = 0;
          (&result->m250)[0] = 0;
          (&result->m0)[0] = BSPlatform_BSTerminatedCallback_vftable;
          (&result->m450)[0] = value2;
          { ret_p2 = result; goto exit_p2; }
      }
      ret_p2 = (BSTerminatedCallback*)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace ns_bnet_impl_Memory_New_BSTerminatedCallback

// @f4 0x1425779f0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_BNetErrorResult {
// src: PC_PDB_2019 0x1425779f0
namespace bnet {

enum BNetError {};

class BNetErrorResult {
public:
    virtual ~BNetErrorResult();
};

struct EmptyStatus {};

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class FuncType>
class CallbackWrapper : public CallbackType {
public:
    virtual ~CallbackWrapper();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<BNetErrorResult, EmptyStatus> ErrorCallback;
typedef void (*ErrorCallbackFn)(unsigned __int64, BNetErrorResult&&, BNetError, const EmptyStatus&);
typedef CallbackWrapper<ErrorCallback, ErrorCallbackFn> ErrorCallbackWrapper;

template UniquePtr<ErrorCallback> UniquePtr<ErrorCallbackWrapper>::StaticCast<ErrorCallback, ErrorCallbackWrapper>(
    UniquePtr<ErrorCallbackWrapper>&& ptr,
    void (*newDeleter)(ErrorCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_BNetErrorResult

// @f4 0x142577a20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BNetErrorResult {
struct Object;

void bnet_impl_Memory_Deleter_Callback_BNetErrorResult_EmptyStatus();
void bnet_UniquePtr_StaticCast_BNetErrorResult(Object* object, void* key, void (*callback)(), void* context, int flags);

Object* bnet_impl_UniquePtrFactory_StaticCast_BNetErrorResult(Object* object, void* ptr, void* descriptor, void* context)
{
    bnet_UniquePtr_StaticCast_BNetErrorResult(object, ptr, bnet_impl_Memory_Deleter_Callback_BNetErrorResult_EmptyStatus, context, 0);
    return object;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_BNetErrorResult

// @f4 0x142577a50  VC/xmemory0:22
namespace ns_std_Allocate_pair {
// std_Allocate_pair: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_pair(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_pair

// @f4 0x142578180  VC/xtree:1147
namespace ns_std_Tree_insert_uint64 {
struct Localm18;
struct Result0;
struct Result1;
struct Arg1;

struct Localm18
{
	char pad00[0x10];
};

struct Member20_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x20];
	Member20_Result0 k20;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned char u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned char u8;
};

Result0* std_Tree_buy_Buynode_uint64(unsigned __int64, unsigned __int64);
Result1* std_Tree_Insert_nohint_uint64(unsigned __int64, void*, unsigned int, void*, Result0*);

Arg1* std_Tree_insert_uint64(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 _Val)
{
	Localm18 kLocalm18;
	Result0* uint = std_Tree_buy_Buynode_uint64(auiArg0, _Val);
	Result1* uint2 = std_Tree_Insert_nohint_uint64(auiArg0, &kLocalm18, 0, &uint->k20, uint);
	unsigned __int64 v0 = uint2->u0;
	apArg1->u8 = (unsigned char)uint2->u8;
	apArg1->u0 = v0;
	return apArg1;
}
}   // namespace ns_std_Tree_insert_uint64

// @f4 0x142578310  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:81
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform {
namespace bnet {
namespace _impl {

    template <class T>
    class StdAllocator {
    };

    namespace _detail {

        // src: PC_PDB_2019 (class name).  Reasoned layout: a string with its storage inline.
        template <class C, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString() : m_length(0) { m_data[0] = 0; }
            FixedString(FixedString&& other) : m_length(0)
            {
                m_data[0] = 0;
                Append(other.m_data, other.m_length);
                other.Clear();
            }
            ~FixedString() {}

            void Clear()
            {
                m_length = 0;
                m_data[0] = 0;
            }

        private:
            void Append(const C* apData, unsigned __int64 auiLength);

            Alloc m_allocator;            // 00
            unsigned __int64 m_length;    // 08
            C m_data[N];                  // 10
        };

    }  // namespace _detail
}  // namespace _impl

// src: PC_PDB_2019 (class names).  Reasoned layouts.
class BNetErrorResult {
public:
    BNetErrorResult(BNetErrorResult&& other) : m_code(other.m_code), m_message(static_cast<_impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message)) {}

    unsigned __int64 m_code;                                                                // 00
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;     // 08
};

struct BNetError {
    unsigned __int64 m_value;
};

struct EmptyStatus {
};

// src: PC_PDB_2019 (class name)
class BaseCallback {
public:
    BaseCallback() {}
    virtual ~BaseCallback();
};

template <class Result, class Status>
class Callback : public BaseCallback {
public:
    Callback(Callback&& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    Result m_data;                   // 18
    BNetError m_error;               // 130
    Status m_status;                 // 138
};

// src: PC_PDB_2019 0x142578310
template <>
Callback<BNetErrorResult, EmptyStatus>::Callback(Callback&& other)
    : m_operationId(other.m_operationId),
      m_dataSet(other.m_dataSet),
      m_data(static_cast<BNetErrorResult&&>(other.m_data)),
      m_error(other.m_error),
      m_status(other.m_status)
{
}

}  // namespace bnet
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform

// @f4 0x1425783a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
#pragma push_macro("BNET_ASSERT")
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform_2 {
extern const char str_In_Callback_copy_constructor_Copy_constr[];  // assert location text
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4[];  // assert location text

namespace bnet {

// Reports a failed assertion; returns true when the debugger should break.
bool bnet_impl_OnAssertFail(const char* apExpression, const char* apFile, const char* apFunction, int aiLine);

#define BNET_ASSERT(expr, line) do { const bool bAssertOk = (expr); if (!bAssertOk && bnet_impl_OnAssertFail(#expr, str_In_Callback_copy_constructor_Copy_constr, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_4, line)) __debugbreak(); } while (0)

namespace _impl {

    template <class T>
    class StdAllocator {
    };

    namespace _detail {

        // src: PC_PDB_2019 (class name).  Reasoned layout: a string with its storage inline.
        template <class C, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString() : m_length(0) { m_data[0] = 0; }
            FixedString(FixedString&& other) : m_length(0)
            {
                m_data[0] = 0;
                Append(other.m_data, other.m_length);
                other.Clear();
            }
            ~FixedString() {}

            void Clear()
            {
                m_length = 0;
                m_data[0] = 0;
            }

        private:
            void Append(const C* apData, unsigned __int64 auiLength);

            Alloc m_allocator;            // 00
            unsigned __int64 m_length;    // 08
            C m_data[N];                  // 10
        };

    }  // namespace _detail
}  // namespace _impl

// src: PC_PDB_2019 (class names).  Reasoned layouts.
class BNetErrorResult {
public:
    BNetErrorResult() : m_code(0) {}
    BNetErrorResult(BNetErrorResult&& other) : m_code(other.m_code), m_message(static_cast<_impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message)) {}

    unsigned __int64 m_code;                                                                // 00
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;     // 08
};

struct BNetError {
    BNetError() : m_value(0) {}
    BNetError(const BNetError& other) : m_value(other.m_value) {}
    unsigned __int64 m_value;
};

struct EmptyStatus {
};

// src: PC_PDB_2019 (class name)
class BaseCallback {
public:
    BaseCallback() {}
    virtual ~BaseCallback();
};

template <class Result, class Status>
class Callback : public BaseCallback {
public:
    Callback(Callback&& other);
    Callback(const Callback& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    Result m_data;                   // 18
    BNetError m_error;               // 130
    Status m_status;                 // 138
};

// src: PC_PDB_2019 0x1425783a0
template <>
Callback<BNetErrorResult, EmptyStatus>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet)
{
    BNET_ASSERT(!m_dataSet, 0x48);
}

}  // namespace bnet
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform_2
#pragma pop_macro("BNET_ASSERT")

// @f4 0x142578490  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:119
namespace ns_bnet_CallbackWrapper_ctor_BNetErrorResult_EmptyStatus_uint64_BSBethesdaPlatform {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 u140;
};

struct Source
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform(Object* apThis, Source* apOther);
extern void* bnet_CallbackWrapper_vftable_BNetErrorResult[];

Object* bnet_CallbackWrapper_ctor_BNetErrorResult_EmptyStatus_uint64_BSBethesdaPlatform(Object* apThis, Source* other)
{
	bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform(apThis, other);
	apThis->pVtable = bnet_CallbackWrapper_vftable_BNetErrorResult;
	apThis->u140 = other->u140;
	return apThis;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_BNetErrorResult_EmptyStatus_uint64_BSBethesdaPlatform

// @f4 0x142578510  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:113
namespace ns_bnet_CallbackWrapper_ctor_BNetErrorResult_EmptyStatus_uint64_BSBethesdaPlatform_2 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 u140;
};

struct Source
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform_2(Object* apThis, Source* apOther);
extern void* bnet_CallbackWrapper_vftable_BNetErrorResult[];

Object* bnet_CallbackWrapper_ctor_BNetErrorResult_EmptyStatus_uint64_BSBethesdaPlatform_2(Object* apThis, Source* other)
{
	bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_ctor_BSBethesdaPlatform_2(apThis, other);
	apThis->pVtable = bnet_CallbackWrapper_vftable_BNetErrorResult;
	apThis->u140 = other->u140;
	return apThis;
}
}   // namespace ns_bnet_CallbackWrapper_ctor_BNetErrorResult_EmptyStatus_uint64_BSBethesdaPlatform_2

// @f4 0x142578560  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:48
namespace ns_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform {
struct bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform;
void bnet_impl_detail_FixedString_Append_char_256_0_1(bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform();
};

bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform::bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_256_0_1(this);
}
}   // namespace ns_bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform

// @f4 0x1425785a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:60
namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform {
// Moves the source's subobject into the destination.  src: traced callee
extern "C" void bnet_impl_detail_FixedString_Append_char_256_0_uint64(void* out, void* source, uint64_t value);

// The moved-from holder: an offset/token at +0x08 and a subobject at +0x10.
// src: reasoned name
struct Holder {
    uint8_t pad00[8];       // 0x00
    uint64_t field8;        // 0x08
    volatile uint8_t field10; // 0x10
};

// The destination: the same shape.  src: reasoned name
struct Destination {
    uint8_t pad00[8];    // 0x00
    uint64_t field8;     // 0x08
    uint8_t field10;     // 0x10
};

// Transfers the source's subobject into the destination, clearing the source.
// src: reasoned name
Destination* bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform(Destination* out, Holder* other)
{
    out->field8 = 0;
    out->field10 = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(out, (uint8_t*)other + 0x10, other->field8);
    other->field8 = 0;
    other->field10 = 0;
    return out;
}
}   // namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform

// @f4 0x142578610  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:48
namespace ns_bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform {
struct bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform;
void bnet_impl_detail_FixedString_Append_char_33_0(bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform();
};

bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform::bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_33_0(this);
}
}   // namespace ns_bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor_BSBethesdaPlatform

// @f4 0x142578660  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:77
namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0_1_BSBethesdaPlatform {
struct bnet_impl_detail_FixedString_ctor_char_256_BSBethesdaPlatform;
void bnet_impl_detail_FixedString_Append_char_256_0_1(bnet_impl_detail_FixedString_ctor_char_256_BSBethesdaPlatform* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_char_256_BSBethesdaPlatform
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_char_256_BSBethesdaPlatform();
};

bnet_impl_detail_FixedString_ctor_char_256_BSBethesdaPlatform::bnet_impl_detail_FixedString_ctor_char_256_BSBethesdaPlatform() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_256_0_1(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0_1_BSBethesdaPlatform

// @f4 0x1425786a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:98
namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0_BSBethesdaPlatform {
extern "C" void bnet_impl_detail_FixedString_Append_char_256_0_uint64(void* dst, const char* src, void* ptr);

struct Base {
    uint8_t pad00[0x8];
    void* ptr;
};

struct MoveObj : Base {
    char buf[8];

    MoveObj* MoveConstruct(MoveObj* rhs);
};

// Move-constructs by zeroing destination, transferring payload via bnet_impl_detail_FixedString_Append_char_256_0_uint64, and clearing source.
// src: reasoned name
MoveObj* MoveObj::MoveConstruct(MoveObj* other) {
    ptr = 0;
    buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(this, other->buf, other->ptr);
    other->ptr = 0;
    other->buf[0] = 0;
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0_BSBethesdaPlatform

// @f4 0x142578710  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:77
namespace ns_bnet_impl_detail_FixedString_ctor_char_33_BSBethesdaPlatform {
struct bnet_impl_detail_FixedString_ctor_char_33_BSBethesdaPlatform;
void bnet_impl_detail_FixedString_Append_char_33_0(bnet_impl_detail_FixedString_ctor_char_33_BSBethesdaPlatform* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_char_33_BSBethesdaPlatform
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_char_33_BSBethesdaPlatform();
};

bnet_impl_detail_FixedString_ctor_char_33_BSBethesdaPlatform::bnet_impl_detail_FixedString_ctor_char_33_BSBethesdaPlatform() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_33_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_33_BSBethesdaPlatform

// @f4 0x142578790  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_CallbackWrapper {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_CallbackWrapper(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_CallbackWrapper

// @f4 0x1425787e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_ctor {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_BSPlatform_BSTerminatedCallback_ctor(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_ctor

// @f4 0x142578830  VC/xtree:1071
namespace ns_std_Tree_ctor_uint64 {
void* std_Tree_alloc_Buyheadnode_uint64(void*);

void* std_Tree_ctor_uint64(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_uint64(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_ctor_uint64

// @f4 0x142578860  VC/xtree:776
namespace ns_std_Tree_alloc_ctor_uint64 {
void* std_Tree_alloc_Buyheadnode_uint64(void*);

void* std_Tree_alloc_ctor_uint64(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_uint64(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_alloc_ctor_uint64

// @f4 0x142578890  VC/xtree:893
namespace ns_std_Tree_buy_ctor_uint64 {
void* std_Tree_alloc_Buyheadnode_uint64(void*);

void* std_Tree_buy_ctor_uint64(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_uint64(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_buy_ctor_uint64

// @f4 0x1425788c0  VC/xtree:1007
namespace ns_std_Tree_comp_ctor_uint64 {
void* std_Tree_alloc_Buyheadnode_uint64(void*);

void* std_Tree_comp_ctor_uint64(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_uint64(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace ns_std_Tree_comp_ctor_uint64

// @f4 0x142578970  VC/functional:575
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578970 (std::function<void (BSPlatform::BNetResult, unsigned __int64)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64)>;

}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_BSBethesdaPlatform

// @f4 0x1425789c0  VC/functional:575
namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSExternalServerStatusInfo_BSBethesdaPlatform {
// src: PC_PDB_2019 0x1425789c0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo &)>;

}
}   // namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSExternalServerStatusInfo_BSBethesdaPlatform

// @f4 0x142578a60  VC/functional:575
namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578a60 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &)>;

}
}   // namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSBethesdaPlatform

// @f4 0x142578ab0  VC/functional:575
namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_BSBethesdaPlatform {
struct FuncBase
{
    virtual FuncBase* _Copy(void* _Where) = 0;
};

struct FuncClass
{
    ~FuncClass();

    char _Space[0x18];                // 0x00
    FuncBase* _Impl;        // 0x18
};

struct Function : FuncClass
{
    Function(Function& _Right);
};

Function::Function(Function& _Right)
{
    FuncBase* pImpl = _Right._Impl;
    if (pImpl == 0)
        _Impl = 0;
    else if (pImpl == (FuncBase*)&_Right)
        _Impl = pImpl->_Copy(&_Space);
    else
        _Impl = pImpl->_Copy(0);
}
}   // namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_BSBethesdaPlatform

// @f4 0x142578b00  VC/functional:575
namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSEntitlement_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578b00 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> &)>;

}
}   // namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSTArray_BSEntitlement_BSBethesdaPlatform

// @f4 0x142578bf0  VC/functional:575
namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSCreation_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578bf0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation &)>;

}
}   // namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSCreation_BSBethesdaPlatform

// @f4 0x142578c40  VC/functional:575
namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSUserContent_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578c40 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent &)>;

}
}   // namespace ns_std_function_ctor_BSPlatform_BNetResult_uint64_BSUserContent_BSBethesdaPlatform

// @f4 0x142578c90  VC/functional:575
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_ctor_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578c90 (std::function<void (BSPlatform::BNetResult, unsigned __int64, int)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, int)>;

}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_int_ctor_BSBethesdaPlatform

// @f4 0x142578ce0  VC/functional:575
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_BSBethesdaPlatform {
// src: PC_PDB_2019 0x142578ce0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const char *)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const char *)>;

}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_BSBethesdaPlatform

// @f4 0x142578d30  VC/map:92
void* std_Tree_alloc_Buyheadnode_uint64(void*);

void* std_map_ctor_uint64(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_uint64(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}

// @f4 0x142578d80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/bneterrorcallback.h:85
namespace ns_bnet_BNetErrorResult_ctor_BSBethesdaPlatform {
struct Owner;

// A short buffer with inline storage.  src: reasoned name
struct Buffer {
    void* data;
    uint64_t size;
    char storage[8];
    void MoveFrom(Buffer* other);
};

void bnet_impl_detail_FixedString_Append_char_256_0_uint64(Buffer* buffer, const char* text, uint64_t size);

inline void Buffer::MoveFrom(Buffer* other)
{
    size = 0;
    storage[0] = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(this, other->storage, other->size);
    other->size = 0;
    other->storage[0] = 0;
}

// src: reasoned name
struct BNetErrorResult {
    Owner* owner;
    Buffer buffer;
};

// Moves the other object's owner and buffer into this one, leaving the other empty.
BNetErrorResult* bnet_BNetErrorResult_ctor_BSBethesdaPlatform(BNetErrorResult* object, BNetErrorResult* other)
{
    object->owner = other->owner;
    object->buffer.MoveFrom(&other->buffer);
    return object;
}
}   // namespace ns_bnet_BNetErrorResult_ctor_BSBethesdaPlatform

// @f4 0x142578f30  sdk/bethesdanet/bnet-sdk-cpp/include/Product.h:306
namespace ns_bnet_Product_ctor_char {
// Allocation-free string with an inline buffer; the constructor only touches the
// bookkeeping pointer and the first byte of the buffer.
namespace bnet
{
    namespace _impl
    {
        namespace _detail
        {
            template <int N>
            class FixedString
            {
            public:
                void* m_pFirst;
                char* m_pData;
                char m_buf[N];

                void Clear()
                {
                    m_pData = 0;
                    m_buf[0] = 0;
                }
            };
        }
    }

    class Product
    {
    public:
        enum BILoggingPlatform
        {
            kNone = 0
        };

        Product(const char* beamKey, const char* name, const char* version,
                const char* webPurifyKey, const char* gspKey);

    private:
        char m_name[128];
        char m_version[32];
        _impl::_detail::FixedString<256> m_beamKey;
        _impl::_detail::FixedString<33> m_webPurifyKey;
        _impl::_detail::FixedString<256> m_oauthClientId;
        _impl::_detail::FixedString<37> m_applicationId;
        _impl::_detail::FixedString<256> m_notificationsProductId;
        _impl::_detail::FixedString<33> m_gspApiKey;
        _impl::_detail::FixedString<256> m_bnetKey;
        bool m_shouldUseBeamAuth;
        unsigned __int64 m_loggingProductId;
        _impl::_detail::FixedString<129> m_loggingSecretKey;
        BILoggingPlatform m_BILoggingPlatform;
        bool m_automatedMetricsLogging;
    };
}

void bnet_impl_detail_FixedString_Append_char_256_0_1(void* self, const char* value);
void bnet_impl_detail_FixedString_Append_char_33_0(void* self, const char* value);
void bnet_impl_StringUtil_SafeCopy_char(const char* source, char* destination, unsigned int size);

// src: PC_PDB_2019 0x142578f30
bnet::Product::Product(const char* beamKey, const char* name, const char* version,
                       const char* webPurifyKey, const char* gspKey)
{
    m_beamKey.Clear();
    bnet_impl_detail_FixedString_Append_char_256_0_1(&m_beamKey, beamKey);
    m_webPurifyKey.Clear();
    bnet_impl_detail_FixedString_Append_char_33_0(&m_webPurifyKey, webPurifyKey);
    m_oauthClientId.Clear();
    m_applicationId.Clear();
    m_notificationsProductId.Clear();
    m_gspApiKey.Clear();
    bnet_impl_detail_FixedString_Append_char_33_0(&m_gspApiKey, gspKey);
    m_bnetKey.Clear();
    m_shouldUseBeamAuth = true;
    m_loggingProductId = 0;
    m_loggingSecretKey.Clear();
    m_BILoggingPlatform = kNone;
    m_automatedMetricsLogging = true;
    bnet_impl_StringUtil_SafeCopy_char(name, m_name, sizeof(m_name));
    bnet_impl_StringUtil_SafeCopy_char(version, m_version, sizeof(m_version));
}
}   // namespace ns_bnet_Product_ctor_char

// @f4 0x142579040
namespace ns_BSStaticStringT_40_dtor {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void BSStaticStringT_40_dtor(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace ns_BSStaticStringT_40_dtor

// @f4 0x142579060  bscore/bsstring.h:670
namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_dtor {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void BSStringT_char_40_FixedLengthMemoryManagementPol_dtor(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_dtor

// @f4 0x142579080  bscore/bstsingleton.h:179
namespace ns_BSTSingletonSDM_dtor_BSPlatform {
extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;

void BSTSingletonSDM_dtor_BSPlatform()
{
    BSTSingletonSDMBase_pinstanceS_BSPlatform = 0;
}
}   // namespace ns_BSTSingletonSDM_dtor_BSPlatform

// @f4 0x142579090  bscore/bstsingleton.h:92
namespace ns_BSTSingletonSDMBase_dtor_BSPlatform {
extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;

void BSTSingletonSDMBase_dtor_BSPlatform()
{
    BSTSingletonSDMBase_pinstanceS_BSPlatform = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_BSPlatform

// @f4 0x1425790a0  bscore/bstsingleton.h:210
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_BSPlatform_BSBethesdaPlatform_dtor()
{
}

// @f4 0x1425790b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425790c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor

// @f4 0x1425790d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:123
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_CallbackWrapper_dtor_BNetErrorResult(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425790e0  bscore/bsstring.h:444
// Does nothing (an empty override or callback).
void FixedLengthMemoryManagementPol_char_40_dtor()
{
}

// @f4 0x1425790f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:138
namespace ns_bnet_impl_FixedVector_int_32_0_bnet_impl_StdAllocator_int_dtor {
struct Obj {
    void* m_value;
};

void bnet_impl_FixedVector_int_32_0_bnet_impl_StdAllocator_int_dtor(Obj* self) { self->m_value = 0; }
}   // namespace ns_bnet_impl_FixedVector_int_32_0_bnet_impl_StdAllocator_int_dtor

// @f4 0x142579100  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:138
namespace ns_bnet_impl_FixedVector_dtor_uint64_0 {
struct Obj {
    void* m_value;
};

void bnet_impl_FixedVector_dtor_uint64_0(Obj* self) { self->m_value = 0; }
}   // namespace ns_bnet_impl_FixedVector_dtor_uint64_0

// @f4 0x142579110
namespace ns_bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor

// @f4 0x142579120  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:166
namespace ns_bnet_detail_Optional_std_chrono_duration_int64_std_ratio_1_1000_dtor {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_detail_Optional_std_chrono_duration_int64_std_ratio_1_1000_dtor();
};

// Clears the flag if it is set.
void Object::bnet_detail_Optional_std_chrono_duration_int64_std_ratio_1_1000_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_detail_Optional_std_chrono_duration_int64_std_ratio_1_1000_dtor

// @f4 0x142579130
namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_bnet_ServerInfo_Protocol_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_dtor

// @f4 0x142579140  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:166
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_bnet_ServerInfo_Protocol_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_dtor

// @f4 0x142579150  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142579190  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor {
void bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor

// @f4 0x1425791d0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_dtor_BNetErrorResult(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142579210  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_dtor {
void bnet_UniquePtr_BSPlatform_BSTerminatedCallback_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_BSPlatform_BSTerminatedCallback_dtor

// @f4 0x142579250  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
void bnet_UniquePtr_bnet_BaseCallback_dtor(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142579290  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSExternalServerStatusInfo_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSExternalServerStatusInfo_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSExternalServerStatusInfo_BSBethesdaPlatform

// @f4 0x1425792c0  VC/functional:516
namespace ns_std_Func_class_dtor_BSTArray_uint {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSTArray_uint(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSTArray_uint

// @f4 0x1425792f0  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSBethesdaPlatform

// @f4 0x142579320  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_BSBethesdaPlatform

// @f4 0x142579350  VC/functional:516
namespace ns_std_Func_class_dtor_BSEntitlement {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSEntitlement(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSEntitlement

// @f4 0x142579380  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_BSBethesdaPlatform

// @f4 0x1425793b0  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSBethesdaPlatform

// @f4 0x1425793e0  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSCreation_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSCreation_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSCreation_BSBethesdaPlatform

// @f4 0x142579410  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSUserContent_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSUserContent_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSUserContent_BSBethesdaPlatform

// @f4 0x142579440  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_int_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_int_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_int_BSBethesdaPlatform

// @f4 0x142579470  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_char_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_char_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_char_BSBethesdaPlatform

// @f4 0x1425794a0  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSBethesdaPlatform

// @f4 0x1425794d0  VC/xtree:1188
namespace ns_std_Tree_dtor_uint64 {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform(ListNode* firstNode, ListNode* lastNode);
};

void* std_Tree_dtor_uint64(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform(node->next, node);
    node = head->first;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
}
}   // namespace ns_std_Tree_dtor_uint64

// @f4 0x142579530  VC/xtree:782
namespace ns_std_Tree_alloc_dtor_uint64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_dtor_uint64(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_alloc_dtor_uint64

// @f4 0x142579570
namespace ns_std_Tree_buy_dtor_uint64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_dtor_uint64(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_buy_dtor_uint64

// @f4 0x1425795b0
namespace ns_std_Tree_comp_dtor_uint64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_comp_dtor_uint64(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Tree_comp_dtor_uint64

// @f4 0x1425795f0  VC/functional:637
namespace ns_std_function_dtor_uint {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_uint();
};

void ObjectStub::std_function_dtor_uint()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_uint

// @f4 0x142579640  VC/functional:637
namespace ns_std_function_dtor_BSEntitlement {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSEntitlement();
};

void ObjectStub::std_function_dtor_BSEntitlement()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSEntitlement

// @f4 0x142579690
namespace ns_std_map_dtor_uint64 {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform(ListNode* firstNode, ListNode* lastNode);
};

void* std_map_dtor_uint64(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform(node->next, node);
    node = head->first;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
}
}   // namespace ns_std_map_dtor_uint64

// @f4 0x1425796f0  VC/Memory:1398
struct std_auto_ptr_Json_CharReader_dtor_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};


extern "C" void std_unique_ptr_BSStorage_std_default_delete_BSStorage_dtor(void* rcx)
{
    void* obj = *(void**)rcx;

    if (obj != nullptr)
    {
        std_auto_ptr_Json_CharReader_dtor_VirtualTable* vtable = *(std_auto_ptr_Json_CharReader_dtor_VirtualTable**)obj;
        void* method_ptr = vtable->unk00;
        ((void (*)(void*, int32_t))method_ptr)(obj, 1);
    }
}

// @f4 0x142579710
namespace ns_bnet_BNetOption_dtor {
extern const char str_Optional_did_not_have_valid_data_fix_the[];
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s[];

bool bnet_impl_OnAssertFail(const char* apExpression, const char* apFile, const char* apFunction, int aiLine);

namespace bnet {

    template <class T, int N>
    class FixedVector {
    public:
        ~FixedVector() {
            m_count = 0;
        }

        size_t m_count;
        T m_data[N];
    };

    template <class T, bool CheckOnAccess = true>
    class Optional {
    public:
        ~Optional() {
            if (HasData()) {
                Clear();
            }
        }

        bool HasData() const {
            return m_hasData;
        }

        T& Get() {
            if (!HasData() && bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
                __debugbreak();
            }
            return *reinterpret_cast<T*>(m_storage);
        }

        void Destroy() {
            if (!HasData() && bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x142)) {
                __debugbreak();
            }
            Get().~T();
        }

        void Clear() {
            if (!HasData() && bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x13D)) {
                __debugbreak();
            }
            Destroy();
            m_hasData = false;
        }

        char m_storage[sizeof(T)];
        bool m_hasData;
    };

    class BNetOption {
    public:
        // src: PC_PDB_2019 0x142579710
        ~BNetOption();

        uint64_t m_allocator0;
        uint64_t m_allocator1;
        uint32_t m_userActivationSettings;
        uint32_t m_systemActivationSettings;
        void* m_logFct;
        uint32_t m_logMinSeverity;
        uint32_t m_pad24;
        void* m_assertFct;
        uint32_t m_jobThreadCount;
        uint32_t m_pad34;
        FixedVector<uint64_t, 32> m_threadAffinities;
        FixedVector<int, 32> m_threadPriorities;
        int m_threadSleepTime;
        uint32_t m_platformOptions;
        uint64_t m_formatCode[4];
        bool m_ignoreSslCertificate;
        uint8_t m_pad1F1[7];
        Optional<std::chrono::milliseconds, true> m_timeout;
    };

    // src: PC_PDB_2019 0x142579710
    BNetOption::~BNetOption() {
    }

}
}   // namespace ns_bnet_BNetOption_dtor

// @f4 0x1425797b0
namespace ns_BSPlatform_BSBNetEnvironment_dtor {
// The game heap: a static buffer that is set up on first use.
extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* pMemory, bool bAligned);
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template <class T, int N, class MemoryPolicy>
class BSStringT {
public:
    ~BSStringT() {
        T* pOld = pString;
        if (pOld) {
            MemoryManager::GetSingleton().Deallocate(pOld, false);
            pString = 0;
        }
    }
    T* pString;
    unsigned int uiUnknown08;
    unsigned int uiUnknown0C;
};

namespace BSPlatform {
enum EnvironmentType { ENV_UNKNOWN };

class BSBNetEnvironment {
public:
    ~BSBNetEnvironment();

    EnvironmentType eEnvironment;
    BSStringT<char, -1, DynamicMemoryManagementPol> sBeamKey;
    BSStringT<char, -1, DynamicMemoryManagementPol> sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSStringT<char, -1, DynamicMemoryManagementPol> sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSStringT<char, -1, DynamicMemoryManagementPol> sAccountsURL;
    BSStringT<char, -1, DynamicMemoryManagementPol> sModsURL;
};

// src: PC_PDB_2019 0x1425797b0
BSBNetEnvironment::~BSBNetEnvironment() {}
}
}   // namespace ns_BSPlatform_BSBNetEnvironment_dtor

// @f4 0x142579910
namespace ns_BSPlatform_BSBizIntEventManager_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(void*, char*, bool);
extern void MemoryManager_UpdateInitState(void*, unsigned*);

// src: PDB 1.10.155
template <class CharT, int N>
struct FixedLengthMemoryManagementPol
{
	CharT pMemberString[N];
};

// src: PDB 1.10.155
template <class CharT, int N>
struct DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155
template <class CharT, int N, template <class, int> class MemoryManagementPol>
struct BSStringT;

// src: PDB 1.10.155
template <class CharT, int N>
struct BSStringT<CharT, N, FixedLengthMemoryManagementPol> : FixedLengthMemoryManagementPol<CharT, N>
{
	CharT* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	~BSStringT()
	{
		if (pString != nullptr)
			pString = nullptr;
	}
};

// src: PDB 1.10.155
template <class CharT, int N>
struct BSStringT<CharT, N, DynamicMemoryManagementPol> : DynamicMemoryManagementPol<CharT, N>
{
	CharT* pString;
	unsigned short sLen;
	unsigned short sMaxLen;

	~BSStringT()
	{
		CharT* accountId = pString;
		if (accountId != nullptr)
		{
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, accountId, false);
			pString = nullptr;
		}
	}
};


namespace BSPlatform
{
	// src: PDB 1.10.155
	class BSBizIntEventManager
	{
	public:
		enum TrackedMenuType : int { };

		BSStaticStringT<40> sSessionUuid;
		BSStaticStringT<40> sPersistentUuid;
		BSStringT<char, -1, DynamicMemoryManagementPol> sAccountId;
		TrackedMenuType eMenuTypeOn;
		bool bDidInitialDauEvent;

		~BSBizIntEventManager();
	};

	// src: PC_PDB_2019 0x142579910
	BSBizIntEventManager::~BSBizIntEventManager() {}
}
}   // namespace ns_BSPlatform_BSBizIntEventManager_dtor

// @f4 0x1425799b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/BaseCallback.h:21
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_BaseCallback_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425799c0
namespace ns_bnet_ServerInfo_dtor {
void bnet_ServerInfo_UrlPort_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

void bnet_ServerInfo_dtor(void* apArg1)
{
    eh_vector_destructor_iterator(apArg1, 0x230, 0x14, bnet_ServerInfo_UrlPort_dtor);
}
}   // namespace ns_bnet_ServerInfo_dtor

// @f4 0x1425799e0
namespace ns_bnet_ServerInfo_UrlPort_dtor {
struct UrlPort {
    char m_pad_0x0[0x228];
    unsigned char protocol_m_hasData;
};

void bnet_ServerInfo_UrlPort_dtor(UrlPort* self) { if (self->protocol_m_hasData) self->protocol_m_hasData = 0; }
}   // namespace ns_bnet_ServerInfo_UrlPort_dtor

// @f4 0x142579a00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:78
namespace ns_bnet_impl_FixedString_operator_assign_256_0_1_BSBethesdaPlatform {
struct bnet_impl_FixedString_operator_assign_BSBethesdaPlatform;
void bnet_impl_detail_FixedString_Append_char_256_0_1(bnet_impl_FixedString_operator_assign_BSBethesdaPlatform* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_operator_assign_BSBethesdaPlatform
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_operator_assign_BSBethesdaPlatform();
};

bnet_impl_FixedString_operator_assign_BSBethesdaPlatform::bnet_impl_FixedString_operator_assign_BSBethesdaPlatform() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_256_0_1(this);
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_256_0_1_BSBethesdaPlatform

// @f4 0x142579a30  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:94
namespace ns_bnet_impl_FixedString_operator_assign_256_0_BSBethesdaPlatform {
struct Str {
    Str(Str& other);
    void* unknown00;
    size_t length;      // 0x08
    char buffer[1];     // 0x10
};

void bnet_impl_detail_FixedString_Append_char_256_0_uint64(Str* dest, char* source, size_t length);

Str::Str(Str& other)
{
    length = 0;
    buffer[0] = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(this, other.buffer, other.length);
    other.length = 0;
    other.buffer[0] = 0;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_256_0_BSBethesdaPlatform

// @f4 0x142579a80  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:78
namespace ns_bnet_impl_FixedString_operator_assign_129_0 {
struct bnet_impl_FixedString_operator_assign_129_0;
void bnet_impl_detail_FixedString_Append_char_129_0(bnet_impl_FixedString_operator_assign_129_0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_operator_assign_129_0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_operator_assign_129_0();
};

bnet_impl_FixedString_operator_assign_129_0::bnet_impl_FixedString_operator_assign_129_0() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_129_0(this);
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_129_0

// @f4 0x142579ab0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:146
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_0_1_BSBethesdaPlatform {
struct bnet_impl_detail_FixedString_operator_assign_char_256_0_1_BSBethesdaPlatform;
void bnet_impl_detail_FixedString_Append_char_256_0_1(bnet_impl_detail_FixedString_operator_assign_char_256_0_1_BSBethesdaPlatform* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign_char_256_0_1_BSBethesdaPlatform
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign_char_256_0_1_BSBethesdaPlatform();
};

bnet_impl_detail_FixedString_operator_assign_char_256_0_1_BSBethesdaPlatform::bnet_impl_detail_FixedString_operator_assign_char_256_0_1_BSBethesdaPlatform() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_256_0_1(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_0_1_BSBethesdaPlatform

// @f4 0x142579ae0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:170
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_0_BSBethesdaPlatform {
// FixedString move assignment operator // src: PDB 1.10.155
struct FixedString {
    char        pad[8];       // offset 0
    int64_t     m_length;     // offset 8
    char        m_buffer[257];// offset 0x10
};

// Append member function // src: PDB 1.10.155
void __fastcall bnet_impl_detail_FixedString_Append_char_256_0_uint64(FixedString* self, const char* src, int64_t length);

FixedString* __fastcall bnet_impl_detail_FixedString_operator_assign_char_256_0_BSBethesdaPlatform(FixedString* self, FixedString* other)
{
    self->m_length = 0;
    self->m_buffer[0] = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(self, other->m_buffer, other->m_length);
    other->m_length = 0;
    other->m_buffer[0] = 0;
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_0_BSBethesdaPlatform

// @f4 0x142579b30  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:146
namespace ns_bnet_impl_detail_FixedString_operator_assign_129_0 {
struct bnet_impl_detail_FixedString_operator_assign_129_0;
void bnet_impl_detail_FixedString_Append_char_129_0(bnet_impl_detail_FixedString_operator_assign_129_0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign_129_0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign_129_0();
};

bnet_impl_detail_FixedString_operator_assign_129_0::bnet_impl_detail_FixedString_operator_assign_129_0() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_129_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_129_0

// @f4 0x142579b60  sdk/bethesdanet/bnet-sdk-cpp/include/callback/bneterrorcallback.h:95
namespace ns_bnet_BNetErrorResult_operator_assign {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <class C, int N, int A, int B, class Alloc> class FixedStringBase;
template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString() throw() : m_pad(0), m_size(0) { m_text[0] = 0; }
private:
    void Append(const C* s, size_t n) throw();
    friend class _impl::FixedString<N, A, B, Alloc>;

protected:
    void* m_pad;            // 0x00
    size_t m_size;          // 0x08
    C m_text[N];            // 0x10
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public:
    FixedString& operator=(FixedString&& other) throw()
    {
        this->m_size = 0;
        this->m_text[0] = 0;
        this->Append(other.m_text, other.m_size);
        other.m_size = 0;
        other.m_text[0] = 0;
        return *this;
    }
};
}

class BNetError {
public:
    int code;
    int pad;
};

class BNetErrorResult {
public:
    BNetErrorResult& operator=(BNetErrorResult&& other);

    BNetError m_error;
    _impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
};

// src: PC_PDB_2019 0x142579b60
BNetErrorResult& BNetErrorResult::operator=(BNetErrorResult&& other)
{
    m_error = other.m_error;
    m_message = static_cast<_impl::FixedString<256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message);
    return *this;
}
}
}   // namespace ns_bnet_BNetErrorResult_operator_assign

// @f4 0x142579d40  VC/xtree:283
namespace ns_std_Tree_const_iterator_operator_dec_uint64 {
void std_Tree_unchecked_const_iterator_operator_dec_uint64(void* apThis);

void* std_Tree_const_iterator_operator_dec_uint64(void* apThis)
{
	std_Tree_unchecked_const_iterator_operator_dec_uint64(apThis);
	return apThis;
}
}   // namespace ns_std_Tree_const_iterator_operator_dec_uint64

// @f4 0x142579d60  VC/xtree:424
namespace ns_std_Tree_iterator_operator_dec_uint64 {
struct TreeNode;

struct TreeIterator
{
    TreeNode* node;

    TreeIterator& std_Tree_iterator_operator_dec_uint64();
};

TreeIterator& std_Tree_unchecked_const_iterator_operator_dec_uint64(TreeIterator& iterator);

TreeIterator& TreeIterator::std_Tree_iterator_operator_dec_uint64()
{
    std_Tree_unchecked_const_iterator_operator_dec_uint64(*this);
    return *this;
}
}   // namespace ns_std_Tree_iterator_operator_dec_uint64

// @f4 0x142579d80  VC/xtree:84
namespace ns_std_Tree_unchecked_const_iterator_operator_dec_uint64 {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator {
    TreeNode* ptr;

    TreeIterator& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator& TreeIterator::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace ns_std_Tree_unchecked_const_iterator_operator_dec_uint64

// @f4 0x142579e00  VC/Memory:1149
class BGSProcedureRangeCreator
{
public:
    void std_default_delete_BSStorage_operator_call(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::std_default_delete_BSStorage_operator_call(BGSProcedureRange* procedure)
{
    delete procedure;
}

// @f4 0x142579e20  VC/xstddef:179
namespace ns_std_less_unsigned_int64_operator_call {
// Comparator: true when the first 64-bit key is below the second (unsigned). The first argument is not read.
bool std_less_unsigned_int64_operator_call(void* a_unused, const unsigned __int64& _Left, const unsigned __int64& _Right)
{
	return _Left < _Right;
}
}   // namespace ns_std_less_unsigned_int64_operator_call

// @f4 0x142579e30
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const bnet_BaseCallback_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_scalar_deleting_dtor(uint32_t flags)
{
    vftable = bnet_BaseCallback_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_scalar_deleting_dtor

// @f4 0x142579e80
namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_scalar_deleting_dtor {
extern char bnet_BaseCallback_vftable;                 // ??_7BaseCallback@bnet@@6B@
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00

    Cls* bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_scalar_deleting_dtor(uint32_t flags);
};

Cls* Cls::bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_scalar_deleting_dtor(uint32_t flags)
{
    vtbl = &bnet_BaseCallback_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_scalar_deleting_dtor

// @f4 0x142579ed0
namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_BNetErrorResult {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t bnet_BaseCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* bnet_CallbackWrapper_scalar_deleting_dtor_BNetErrorResult(void** self, uint32_t flags) {
    *self = bnet_BaseCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackWrapper_scalar_deleting_dtor_BNetErrorResult

// @f4 0x142579f20
namespace ns_BSPlatform_BSBNetAccountManager_scalar_deleting_dtor {
struct CallbackOwner;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSPlatform_BSBNetAccountManager_dtor(CallbackOwner* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CallbackOwner* BSPlatform_BSBNetAccountManager_scalar_deleting_dtor(CallbackOwner* object, unsigned flags)
{
    BSPlatform_BSBNetAccountManager_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_scalar_deleting_dtor

// @f4 0x142579f80
namespace ns_BSPlatform_BSBethesdaPlatform_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSBethesdaPlatform_dtor(void*, int);

void* BSPlatform_BSBethesdaPlatform_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSBethesdaPlatform_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_scalar_deleting_dtor

// @f4 0x142579fe0
namespace ns_BSPlatform_BSCoreServicesManager_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct BSCoreServicesManager
{
    void BSPlatform_BSCoreServicesManager_dtor();
};

BSCoreServicesManager* BSPlatform_BSCoreServicesManager_scalar_deleting_dtor(BSCoreServicesManager* object, uint32_t deletionFlags)
{
    object->BSPlatform_BSCoreServicesManager_dtor();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSPlatform_BSCoreServicesManager_scalar_deleting_dtor

// @f4 0x14257a040
namespace ns_BSPlatform_BSCreationClubManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSCreationClubManager_dtor(void*, int);

void* BSPlatform_BSCreationClubManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSCreationClubManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPlatform_BSCreationClubManager_scalar_deleting_dtor

// @f4 0x14257a0a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSModsManager_dtor(void*, int);

void* BSPlatform_BSModsManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSModsManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14257a100
namespace ns_BSPlatform_BSTerminatedCallback_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    BaseCallback* BSPlatform_BSTerminatedCallback_scalar_deleting_dtor(uint32_t deleteFlags);
};

BaseCallback* BaseCallback::BSPlatform_BSTerminatedCallback_scalar_deleting_dtor(uint32_t deleteFlags)
{
    this->BaseCallback::~BaseCallback();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}
}   // namespace ns_BSPlatform_BSTerminatedCallback_scalar_deleting_dtor

// @f4 0x14257a150
namespace ns_bnet_BaseCallback_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t bnet_BaseCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* bnet_BaseCallback_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = bnet_BaseCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_bnet_BaseCallback_scalar_deleting_dtor

// @f4 0x14257a1b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:56
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*bnet_impl_Memory_s_allocator)(void);

void bnet_impl_Memory_Allocate(void)
{
    bnet_impl_Memory_s_allocator();
    return;
}

// @f4 0x14257a1c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_256_0_1 {
struct FixedString;

extern FixedString* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern unsigned char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

size_t bnet_impl_StringUtil_CodePointLength_char(const FixedString* source);
void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(FixedString* object, const FixedString* source, size_t length);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int code, const void* location, const char* message);

void bnet_impl_detail_FixedString_Append_char_256_0_1(FixedString* object, const FixedString* pSrc)
{
    if (pSrc == NULL)
    {
        if (bnet_Logger_s_logFct == pSrc)
            return;
        if (bnet_Logger_s_minSeverity > 4)
            return;
        if (bnet_Logger_s_maxDetail < 0)
            return;
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        return;
    }

    size_t length = bnet_impl_StringUtil_CodePointLength_char(pSrc);
    bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(object, pSrc, length);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_256_0_1

// @f4 0x14257a330  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_char_256_0_uint64 {
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR;

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* channel, const char* message);

template <class T>
inline const T& Min(const T& a, const T& b)
{
    return a < b ? a : b;
}

struct LocalFixedString
{
    void* unknown00;            // 0x00
    size_t length;              // 0x08
    char text[0x100];           // 0x10

    void bnet_impl_detail_FixedString_Append_char_256_0_uint64(const char* string, size_t count);
};

// Appends up to count characters, clamped to the 255-character capacity
// (src: STRING "Appending FixedString with nullptr").
void LocalFixedString::bnet_impl_detail_FixedString_Append_char_256_0_uint64(const char* string, size_t count)
{
    if (string)
    {
        if (count)
        {
            size_t space = 0xff - length;
            size_t copied = Min(count, space);
            memcpy(text + length, string, copied);
            length += copied;
            text[length] = 0;
        }
    }
    else if (count && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
    {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_256_0_uint64

// @f4 0x14257a3e0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_33_0 {
extern "C" uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
extern "C" void bnet_impl_detail_FixedString_Append_33_0_uint64(void* self, const char* str, uint64_t len);
extern "C" void bnet_Logger_Log_bnet_BdkMemoryLogT(uint32_t level, const char* file, const char* msg);

extern "C" uint64_t bnet_Logger_s_logFct;
extern "C" int32_t bnet_Logger_s_minSeverity;
extern "C" int32_t bnet_Logger_s_maxDetail;
extern "C" const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern "C" const char str_Appending_FixedString_with_nullptr[];

extern "C" void bnet_impl_detail_FixedString_Append_char_33_0(void* self, const char* pSrc)
{
    if (pSrc == nullptr) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_Appending_FixedString_with_nullptr);
        }
        return;
    }
    uint64_t len = bnet_impl_StringUtil_CodePointLength_char(pSrc);
    bnet_impl_detail_FixedString_Append_33_0_uint64(self, pSrc, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_33_0

// @f4 0x14257a560  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_129_0 {
extern "C" uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
extern "C" void bnet_impl_detail_FixedString_Append_129_0_uint64(void* self, const char* str, uint64_t len);
extern "C" void bnet_Logger_Log_bnet_BdkMemoryLogT(uint32_t level, const char* file, const char* msg);

extern "C" uint64_t bnet_Logger_s_logFct;
extern "C" int32_t bnet_Logger_s_minSeverity;
extern "C" int32_t bnet_Logger_s_maxDetail;
extern "C" const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern "C" const char str_Appending_FixedString_with_nullptr[];

extern "C" void bnet_impl_detail_FixedString_Append_char_129_0(void* self, const char* pSrc)
{
    if (pSrc == nullptr) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_Appending_FixedString_with_nullptr);
        }
        return;
    }
    uint64_t len = bnet_impl_StringUtil_CodePointLength_char(pSrc);
    bnet_impl_detail_FixedString_Append_129_0_uint64(self, pSrc, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_129_0

// @f4 0x14257a7d0  bscore/win32/bscoreutils_win32.inl:233
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);

extern "C" int BSWideToMultiByteChar(const wchar_t* lpWideCharStr, char* lpMultiByteStr, int cbMultiByte)
{
    return WideCharToMultiByte(0xFDE9, 0, lpWideCharStr, -1, lpMultiByteStr, cbMultiByte, nullptr, nullptr);
}

// @f4 0x14257a830  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_BaseClone {
// src: PC_PDB_2019 0x14257a830

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_BaseClone

// @f4 0x14257a8a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_BaseClone {
// src: PC_PDB_2019 0x14257a8a0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_BaseClone

// @f4 0x14257a910  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:130
namespace ns_bnet_CallbackWrapper_Call_BNetErrorResult {
struct ResultText
{
    size_t capacity;
    size_t length;
    char text[256];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct BNetErrorResult
{
    uint64_t status;
    ResultText message;
};

typedef void (*OperationCallback)(uint64_t operationId, const BNetErrorResult& result,
    void* userData, const uint64_t& requestToken);

struct OnlineOperation
{
    const void* dispatch;
    uint64_t operationId;
    bool hasResult;
    BNetErrorResult result;
    void* userData;
    struct Request
    {
        uint64_t token;
        OperationCallback callback;

        void Notify(uint64_t id, const BNetErrorResult& result, void* context) const
        {
            return callback(id, result, context, token);
        }
    } request;

    void bnet_CallbackWrapper_Call_BNetErrorResult();
};

extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* filename, int line);
void bnet_impl_detail_FixedString_Append_char_256_0_uint64(ResultText* destination, const char* text, size_t length);

void OnlineOperation::bnet_CallbackWrapper_Call_BNetErrorResult()
{
    if (operationId == static_cast<uint64_t>(-1) &&
        bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID",
            "OperationId not set.", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 131))
    {
        __debugbreak();
    }

    void* context = userData;
    if (!hasResult)
    {
        BNetErrorResult empty;
        result.status = 0;
        result.message.Clear();
        empty.status = 0;
        empty.message.Clear();
        bnet_impl_detail_FixedString_Append_char_256_0_uint64(&result.message, empty.message.text, empty.message.length);
    }
    return request.Notify(operationId, result, context);
}
}   // namespace ns_bnet_CallbackWrapper_Call_BNetErrorResult

// @f4 0x14257a9c0  bsplatform/BSBethesdaPlatform.cpp:92
namespace ns_BSPlatform_BSTerminatedCallback_Call {
// The part's setting at +0xa.  src: reasoned name
struct BSBethesdaPlatform {
    char unknown000[0xa];
    uint8_t setting;
};

// An object with an optional part at +0x450.  src: reasoned name
struct BSTerminatedCallback {
    char unknown000[0x450];
    BSBethesdaPlatform* part;

    void BSPlatform_BSTerminatedCallback_Call();
};

// Sets the part's setting to 0, if there is a part.
void BSTerminatedCallback::BSPlatform_BSTerminatedCallback_Call()
{
    if (part)
        part->setting = 0;
}
}   // namespace ns_BSPlatform_BSTerminatedCallback_Call

// @f4 0x14257a9e0  bsplatform/BSAsyncRequest.h:103
namespace ns_BSPlatform_BSAsyncRequestBase_CancelRequest {
struct BSAsyncRequestBase;

struct BSAsyncRequestBase
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void CancelRequest();
};

void bnet_AsyncOperationProxy_Cancel(void*);

void BSAsyncRequestBase::CancelRequest()
{
    bnet_AsyncOperationProxy_Cancel(&m8);
}
}   // namespace ns_BSPlatform_BSAsyncRequestBase_CancelRequest

// @f4 0x14257a9f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:635
// Does nothing (an empty override or callback).
void bnet_impl_FixedVector_ClearStaticBuffer_int()
{
}

// @f4 0x14257aa00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:635
// Does nothing (an empty override or callback).
void bnet_impl_FixedVector_ClearStaticBuffer_uint64()
{
}

// @f4 0x14257aa10  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:139
namespace ns_bnet_CallbackWrapper_Clone_BNetErrorResult {
struct LocalCb {};
struct bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor {
    LocalCb* ptr;
    void (*deleter)(LocalCb*);
    ~bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor();
};
struct Wrapper {
    typedef bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor UniquePtrCb;
    struct UniquePtrWrap {
        Wrapper* ptr;
        void (*deleter)(Wrapper*);
        ~UniquePtrWrap() {
            if (deleter) {
                deleter(ptr);
            }
        }
    };
    UniquePtrCb bnet_CallbackWrapper_Clone() const;
};

Wrapper::UniquePtrWrap bnet_CallbackFactory_Create_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform(const Wrapper&);
Wrapper::UniquePtrCb bnet_impl_UniquePtrFactory_StaticCast_BNetErrorResult(Wrapper::UniquePtrWrap&&);

// src: PC_PDB_2019 0x14257aa10
Wrapper::UniquePtrCb Wrapper::bnet_CallbackWrapper_Clone() const {
    return bnet_impl_UniquePtrFactory_StaticCast_BNetErrorResult(bnet_CallbackFactory_Create_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform(*this));
}
}   // namespace ns_bnet_CallbackWrapper_Clone_BNetErrorResult

// @f4 0x14257aa70  bsplatform/BSBethesdaPlatform.cpp:87
namespace ns_BSPlatform_BSTerminatedCallback_Clone {
namespace BSPlatform
{
class BSBethesdaPlatform;
class BSTerminatedCallback;
}

namespace bnet
{
template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    T* m_ptr;
    void (*m_deleter)(void*);
};
}

// bnet::UniquePtr<bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>>, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor
{
public:
    template <class U>
    bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor(bnet::UniquePtr<U>&& other)
    {
        m_ptr = other.m_ptr;
        m_deleter = other.m_deleter;
        other.m_ptr = 0;
        other.m_deleter = 0;
    }
    ~bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

namespace bnet
{
class CallbackFactory
{
public:
    template <class CallbackType, class Arg1>
    static UniquePtr<CallbackType> Create(Arg1&& arg1);
};

enum BNetError;
class HttpResponseInfo;

template <class Result, class Status>
class Callback
{
public:
    virtual ~Callback();
    virtual bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor Clone() const = 0;

    unsigned char storage[1096];
};
}

namespace BSPlatform
{
class BSTerminatedCallback : public bnet::Callback<bnet::BNetError, bnet::HttpResponseInfo>
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor Clone() const;

    BSBethesdaPlatform* pBethesdaPlatform;
};

// src: PC_PDB_2019 0x14257aa70
bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_dtor BSTerminatedCallback::Clone() const
{
    return bnet::CallbackFactory::Create<BSTerminatedCallback>(pBethesdaPlatform);
}
}
}   // namespace ns_BSPlatform_BSTerminatedCallback_Clone

// @f4 0x14257aae0  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_BSPlatform_BSBethesdaPlatform_Create {
namespace BSPlatform {

class BSBethesdaPlatform {
public:
    BSBethesdaPlatform();
    virtual ~BSBethesdaPlatform();
    char data[384];
};

}

template <class T>
struct BSTSingletonSDMOpStaticBuffer {
    static T* Create();
};

extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSPlatform[392];

// src: PC_PDB_2019 0x14257aae0
BSPlatform::BSBethesdaPlatform* BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>::Create()
{
    void* buffer = BSTSingletonSDMOpStaticBuffer_cBuffer_BSPlatform;
    return ::new (buffer) BSPlatform::BSBethesdaPlatform();
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSPlatform_BSBethesdaPlatform_Create

// @f4 0x14257ab30  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:63
namespace ns_bnet_impl_Memory_Deallocate {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void);

void bnet_impl_Memory_Deallocate(void)
{
    bnet_impl_detail_ToValue_ctor_helper();
    return;
}
}   // namespace ns_bnet_impl_Memory_Deallocate

// @f4 0x14257ab50  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:341
namespace ns_bnet_detail_Optional_DestroyData_chrono {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern "C" char str_Optional_did_not_have_valid_data_fix_the;

struct Cls {
    uint8_t unk00[8];
    uint8_t hasData;
};

extern "C" void bnet_detail_Optional_DestroyData_chrono(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
            __debugbreak();
        }
    }
    self->hasData = 0;
}
}   // namespace ns_bnet_detail_Optional_DestroyData_chrono

// @f4 0x14257abf0  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:341
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_DestroyData {
extern "C" bool bnet_impl_OnAssertFail(const char* a, const char* b, void* c, uint32_t d);
extern "C" void* str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern "C" const char str_Optional_did_not_have_valid_data_fix_the[];

struct Cls {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" void bnet_detail_Optional_bnet_ServerInfo_Protocol_DestroyData(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x156)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x142)) {
            __debugbreak();
        }
        if (self->hasData == 0) {
            if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
                __debugbreak();
            }
        }
    }
    self->hasData = 0;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_DestroyData

// @f4 0x14257aca0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetError {
struct Obj {
    char m_pad_0x0[0x130];
    void* m_value;
};

void* bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetError(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetError

// @f4 0x14257acb0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
// A node with four leading pointers and a payload pointer at offset 0x20.
struct PayloadHolderE {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_GetError(PayloadHolderE* self)
{
    return self->payload;
}

// @f4 0x14257acc0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/BaseCallback.h:34
namespace ns_bnet_BaseCallback_GetError {
namespace bnet {
class BaseCallback;

int bnet_BaseCallback_GetError(const BaseCallback*)
{
    return 0;
}
}
}   // namespace ns_bnet_BaseCallback_GetError

// @f4 0x14257acd0  bsplatform/BSBethesdaPlatform.h:311
namespace ns_BSPlatform_BSBethesdaPlatform_GetLanguageCode {
extern "C" {
    extern void* str_empty;
}

struct BSBethesdaPlatform {
    uint8_t unk00[0x90];
    void* unk90;
};

extern "C" void* BSPlatform_BSBethesdaPlatform_GetLanguageCode(BSBethesdaPlatform* self)
{
    void* p = self->unk90;
    void* fallback = (void*)&str_empty;

    if (p != nullptr)
    {
        fallback = p;
    }

    return fallback;
}
}   // namespace ns_BSPlatform_BSBethesdaPlatform_GetLanguageCode

// @f4 0x14257acf0  sdk/bethesdanet/bnet-sdk-cpp/include/logger/Logger.h:58
// src: reasoned name

extern unsigned char str_BDK_Memory[];

void* bnet_BdkMemoryLogT_GetName()
{
    return str_BDK_Memory;
}

// @f4 0x14257ad00  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
// A node whose payload pointer sits at offset 8.
struct PayloadHolderF {
    void* unk00;
    void* payload;
};

// Returns the payload pointer stored in the node.
void* bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_GetOperationId(PayloadHolderF* self)
{
    return self->payload;
}

// @f4 0x14257ad10  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:321
namespace ns_bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s[];
extern "C" const char str_Optional_did_not_have_valid_data_fix_the[];

struct bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform_Struct
{
    uint64_t unk00;
    uint8_t hasData;
};

extern "C" bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform_Struct* bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform(bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform_Struct* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, (void*)str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, (void*)str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform

// @f4 0x14257ad80  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:326
namespace ns_bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform_2 {
extern "C" uint8_t bnet_impl_OnAssertFail(const char* expr, const char* msg, const char* file, uint32_t line);
extern "C" char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern "C" char str_Optional_did_not_have_valid_data_fix_the;

struct bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform_2_Struct {
    uint64_t unk00;
    uint8_t hasData;
};

extern "C" bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform_2_Struct* bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform_2(bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform_2_Struct* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_GetRefData_chrono_duration_int64_BSBethesdaPlatform_2

// @f4 0x14257adc0  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:321
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern "C" char str_Optional_did_not_have_valid_data_fix_the;

struct Cls {
    uint32_t unk00;
    uint8_t hasData;
};

extern "C" Cls* bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x142)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform

// @f4 0x14257ae30  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:326
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform_2 {
extern "C" bool bnet_impl_OnAssertFail(const char* expr, const char* msg, void* file, uint32_t line);
extern "C" char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern "C" char str_Optional_did_not_have_valid_data_fix_the;

struct Cls {
    uint8_t unk00[4];
    uint8_t hasData;
};

extern "C" Cls* bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform_2(Cls* self)
{
    if (self->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_GetRefData_BSBethesdaPlatform_2

// @f4 0x14257af20  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSPlatform {
namespace BSPlatform
{
class BSBethesdaPlatform
{
public:
	BSBethesdaPlatform();
};
}

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Buffer>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase :
	public Traits,
	public BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>
{
	static void InitSDM();
};

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSPlatform[];

// src: PC_PDB_2019 0x14257af20
template <>
void BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform> > >::InitSDM()
{
	if (BSTSingletonSDMBase_pinstanceS_BSPlatform == 0) {
		void* buf = BSTSingletonSDMOpStaticBuffer_cBuffer_BSPlatform;
		BSTSingletonSDMBase_pinstanceS_BSPlatform = new (buf) BSPlatform::BSBethesdaPlatform();
	}
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSPlatform

// @f4 0x14257af60  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSPlatform {
namespace BSPlatform
{
    class BSBethesdaPlatform
    {
    public:
        BSBethesdaPlatform();
    };
}

template<class T0>
struct BSTSingletonSDMOpStaticBuffer
{
};

template<class T0, class T1>
struct BSTSDMTraits
{
};

template<class T0>
struct BSTSingletonSDMBase;

template<class T0, class T1>
struct BSTSingletonSDMBase<BSTSDMTraits<T0, T1> > : public BSTSDMTraits<T0, T1>, public T1
{
};

template<class T0, template<class> class T1>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >
{
    static void InitSDM();
};

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern BSPlatform::BSBethesdaPlatform BSTSingletonSDMOpStaticBuffer_cBuffer_BSPlatform[1];

// src: twin of 0x14257af20, RTTI 0x1438ada90
template<class T0, template<class> class T1>
void BSTSingletonSDM<T0, T1>::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSPlatform == nullptr)
    {
        T0* pBuffer = BSTSingletonSDMOpStaticBuffer_cBuffer_BSPlatform;
        BSTSingletonSDMBase_pinstanceS_BSPlatform = new (pBuffer) T0;
    }
}

template struct BSTSingletonSDM<BSPlatform::BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>;
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSPlatform

// @f4 0x14257b020  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSPlatform {
// BSPlatform::BSBethesdaPlatform: the singleton object (destroyed through its virtual destructor).
class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();
};

extern BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer>
struct BSPlatform_BSBethesdaPlatformSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPlatform_BSBethesdaPlatformSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSPlatform) {
        BSTSingletonSDMBase_pinstanceS_BSPlatform->~BSBethesdaPlatform();
        BSTSingletonSDMBase_pinstanceS_BSPlatform = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSPlatform

// @f4 0x14257b050  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSPlatform {
// BSPlatform::BSBethesdaPlatform: the singleton object (destroyed through its virtual destructor).
class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();
};

extern BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPlatform::BSBethesdaPlatform,BSTSingletonSDMOpStaticBuffer<BSPlatform::BSBethesdaPlatform>>>
struct BSPlatform_BSBethesdaPlatformSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPlatform_BSBethesdaPlatformSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSPlatform) {
        BSTSingletonSDMBase_pinstanceS_BSPlatform->~BSBethesdaPlatform();
        BSTSingletonSDMBase_pinstanceS_BSPlatform = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSPlatform

// @f4 0x14257b0a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MakePtr {
struct Object
{
    virtual void unknown000();
    virtual void Call();
    virtual void BaseClone();
    virtual void GetError();
    virtual void Clone(uint64_t value, uint64_t source, uint64_t context, uint32_t flags);
};

uint64_t bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MakePtr(Object* object, uint64_t value, uint64_t source, uint64_t context)
{
    object->Clone(value, source, context, 0);
    return value;
}
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MakePtr

// @f4 0x14257b0c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr {
// bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Call();
    virtual void BaseClone();
    virtual void GetError();
    virtual Result Clone(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_MakePtr

// @f4 0x14257b0e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:147
namespace ns_bnet_CallbackWrapper_MakePtr_BNetErrorResult {
class LocalCallbackWrapper;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor
{
public:
    ~bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_Ptr
{
public:
    ~CallbackWrapper_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackWrapper* m_ptr;
    void (*m_deleter)(LocalCallbackWrapper*);
};

CallbackWrapper_Ptr bnet_CallbackFactory_Create_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform_2(LocalCallbackWrapper& source);
bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor bnet_impl_UniquePtrFactory_StaticCast_BNetErrorResult(CallbackWrapper_Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x14257b0e0.
class LocalCallbackWrapper
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor MakePtr();
};

// src: PC_PDB_2019 0x14257b0e0
bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_dtor LocalCallbackWrapper::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_BNetErrorResult(bnet_CallbackFactory_Create_CallbackWrapper_Callback_BNetErrorResult_BSBethesdaPlatform_2(*this));
}
}   // namespace ns_bnet_CallbackWrapper_MakePtr_BNetErrorResult

// @f4 0x14257b160  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MoveData {
// bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MoveData: 88 bytes.
// Real name (PC_PDB_2019): bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MoveData
// Declaration: bnet::BNetErrorResult&& bnet::Callback<bnet::BNetErrorResult,bnet::EmptyStatus>::MoveData()
// Decorated: ?MoveData@?$Callback@VBNetErrorResult@bnet@@UEmptyStatus@2@@bnet@@QEAA$$QEAVBNetErrorResult@2@XZ
// Original source file: BSPlatform/BSBethesdaPlatform.cpp
// Tag it: // src: PC_PDB_2019 0x14257b160   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14257b160` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace bnet
{
	typedef __int64 BNetError;

	namespace _impl
	{
		template <class T> class StdAllocator
		{
		};

		namespace _detail
		{
			template <class C, int N, int A, int B, class Alloc> class FixedString
			{
			public:
				FixedString() : m_length(0)
				{
					m_buffer[0] = 0;
				}

				FixedString& operator=(const FixedString& rhs)
				{
					m_length = 0;
					m_buffer[0] = 0;
					Append(rhs.m_buffer, rhs.m_length);
					return *this;
				}

			private:
				void Append(const C* apString, unsigned __int64 auiLength);

				Alloc m_allocator;
				unsigned __int64 m_length;
				C m_buffer[N];
			};
		}

		template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
		{
		};
	}

	class BNetErrorResult
	{
	public:
		BNetErrorResult() : m_error(0)
		{
		}

		BNetError m_error;
		_impl::FixedString<256, 0, 0, _impl::StdAllocator<char> > m_message;
	};

	struct EmptyStatus
	{
	};

	class BaseCallback
	{
	public:
		virtual ~BaseCallback();
	};

	template <class T, class S> class Callback : public BaseCallback
	{
	public:
		T&& MoveData()
		{
			if (!m_dataSet)
				m_data = T();
			return std::move(m_data);
		}

		unsigned __int64 m_operationId;
		bool m_dataSet;
		T m_data;
		BNetError m_error;
		S m_status;
	};

	// src: PC_PDB_2019 0x14257b160
	template BNetErrorResult&& Callback<BNetErrorResult, EmptyStatus>::MoveData();
}
}   // namespace ns_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_MoveData

// @f4 0x14257b460  VC/xtree:897
namespace ns_std_Tree_buy_Buynode0_uint64 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
    uint64_t key;
    void* request;
};

struct NodeAllocator
{
    static TreeNode* allocate(size_t count)
    {
        void* memory = MemoryManager::Instance().Allocate(count * sizeof(TreeNode), 0, false);
        if (memory == 0)
            std::_Xbad_alloc();
        return static_cast<TreeNode*>(memory);
    }
    static __forceinline void deallocate(TreeNode* node, size_t)
    {
        MemoryManager::Instance().Deallocate(node, false);
    }
    static void construct(TreeNode** where, TreeNode* const& value)
    {
        ::new (where) TreeNode*(value);
    }
};

struct TreeBuy : NodeAllocator
{
    TreeNode* myhead;

    TreeNode* std_Tree_buy_Buynode0_uint64();
};

TreeNode* TreeBuy::std_Tree_buy_Buynode0_uint64()
{
    TreeNode* node = allocate(1);
    try
    {
        construct(&node->left, myhead);
        construct(&node->parent, myhead);
        construct(&node->right, myhead);
    }
    catch (...)
    {
        deallocate(node, 1);
        throw;
    }
    return node;
}
}   // namespace ns_std_Tree_buy_Buynode0_uint64

// @f4 0x14257b520  VC/xtree:1651
namespace ns_std_Tree_Destroy_if_not_nil_uint64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_Destroy_if_not_nil_uint64(void*, void* _Newnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Newnode, false);
}
}   // namespace ns_std_Tree_Destroy_if_not_nil_uint64

// @f4 0x14257b560  VC/xtree:2060
namespace ns_std_Tree_Erase_uint64 {
struct AsyncRequestNode {
    AsyncRequestNode* Left;
    AsyncRequestNode* Parent;
    AsyncRequestNode* Right;
    uint8_t Color;
    uint8_t Isnil;
    uint8_t pad[0x16];
};

extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* pool, unsigned* initState);
void MemoryManager_Deallocate(void* pool, void* block, bool releaseNode);
void std_Tree_Erase_uint64(void* map, AsyncRequestNode* root);
}

// Erases a whole subtree, freeing each node once its children are gone.
void std_Tree_Erase_uint64(void* map, AsyncRequestNode* _Rootnode)
{
    AsyncRequestNode* last = _Rootnode;
    AsyncRequestNode* node = _Rootnode;
    if (node->Isnil == 0) {
        do {
            std_Tree_Erase_uint64(map, node->Right);
            node = node->Left;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, last, false);
            last = node;
        } while (node->Isnil == 0);
    }
}
}   // namespace ns_std_Tree_Erase_uint64

// @f4 0x14257b5e0  VC/xtree:862
namespace ns_std_Tree_alloc_Freeheadnode_uint64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_Freeheadnode_uint64(void*, void* _Pnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Pnode, false);
}
}   // namespace ns_std_Tree_alloc_Freeheadnode_uint64

// @f4 0x14257b620  VC/xtree:916
namespace ns_std_Tree_buy_Freenode0_uint64 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_Freenode0_uint64(void*, void* _Pnode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Pnode, false);
}
}   // namespace ns_std_Tree_buy_Freenode0_uint64

// @f4 0x14257b7f0  VC/xtree:2113
namespace ns_std_Tree_Lrotate_uint64 {
struct Node {
    Node* left;
    Node* parent;
    Node* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree {
    Node* root;
};

extern "C" void std_Tree_Lrotate_uint64(Tree* self, Node* _Wherenode)
{
    Node* successor = _Wherenode->right;
    _Wherenode->right = successor->left;
    Node* child = successor->left;
    if (child->color == 0) {
        child->parent = _Wherenode;
    }
    successor->parent = _Wherenode->parent;
    Node* root = self->root;
    if (_Wherenode == root->parent) {
        root->parent = successor;
        successor->left = _Wherenode;
        _Wherenode->parent = successor;
        return;
    }
    Node* parent = _Wherenode->parent;
    if (_Wherenode == parent->left) {
        parent->left = successor;
        successor->left = _Wherenode;
        _Wherenode->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = _Wherenode;
    _Wherenode->parent = successor;
}
}   // namespace ns_std_Tree_Lrotate_uint64

// @f4 0x14257b850  VC/xtree:612
namespace ns_std_Tree_val_Max_uint64 {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node {
    Node* left;    // 00
    Node* parent;  // 08
    Node* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Max); the rightmost node below the given one. Name unknown.
Node* std_Tree_val_Max_uint64(Node* _Pnode)
{
    while (!_Pnode->right->isnil) {
        _Pnode = _Pnode->right;
    }
    return _Pnode;
}
}   // namespace ns_std_Tree_val_Max_uint64

// @f4 0x14257b880  VC/xtree:619
namespace ns_std_Tree_val_Min_uint64 {
// src: reasoned (std::_Tree node: left, parent, right, colour, isnil at +0x19)
struct Node {
    Node* left;    // 00
    Node* parent;  // 08
    Node* right;   // 10
    char color;              // 18
    bool isnil;              // 19
};

// src: reasoned (std::_Tree::_Min); the leftmost node below the given one. Name unknown.
Node* std_Tree_val_Min_uint64(Node* _Pnode)
{
    while (!_Pnode->left->isnil) {
        _Pnode = _Pnode->left;
    }
    return _Pnode;
}
}   // namespace ns_std_Tree_val_Min_uint64

// @f4 0x14257b8a0  VC/xtree:122
__int64 std_Tree_unchecked_const_iterator_Mynode_uint64(const __int64* value)
{
    return *value;
}

// @f4 0x14257b8b0  VC/xtree:607
namespace ns_std_Tree_val_Myval_uint64 {
// A node whose pointer block starts at offset 0x20.
struct PayloadHolderG {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* block;
};

// Returns the address of the node's pointer block.
void** std_Tree_val_Myval_uint64(PayloadHolderG* _Pnode)
{
    return &_Pnode->block;
}
}   // namespace ns_std_Tree_val_Myval_uint64

// @f4 0x14257b8c0  VC/xtree:597
// A node whose pointer block starts at offset 8.
struct PayloadHolderH {
    void* unk00;
    void* block;
};

// Returns the address of the node's pointer block.
void** std_Tree_val_Parent_uint64(PayloadHolderH* self)
{
    return &self->block;
}

// @f4 0x14257b8d0  VC/functional:516
namespace ns_std_Func_class_Reset_BSExternalServerStatusInfo_Func_class {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSExternalServerStatusInfo_Func_class(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSExternalServerStatusInfo_Func_class

// @f4 0x14257b920  VC/functional:516
namespace ns_std_Func_class_Reset_BSTArray_uint {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSTArray_uint(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSTArray_uint

// @f4 0x14257b970  VC/functional:516
namespace ns_std_Func_class_Reset_BSStringT_char_DynamicMemoryManagementPol {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSStringT_char_DynamicMemoryManagementPol(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSStringT_char_DynamicMemoryManagementPol

// @f4 0x14257b9c0  VC/functional:516
namespace ns_std_Func_class_Reset_BSTArray_BSCreation {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSTArray_BSCreation(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSTArray_BSCreation

// @f4 0x14257ba10  VC/functional:516
namespace ns_std_Func_class_Reset_BSTArray_BSEntitlement {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSTArray_BSEntitlement(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSTArray_BSEntitlement

// @f4 0x14257ba60  VC/functional:516
namespace ns_std_Func_class_Reset_BSTArray_BSLegalDocument {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSTArray_BSLegalDocument(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSTArray_BSLegalDocument

// @f4 0x14257bab0  VC/functional:516
namespace ns_std_Func_class_Reset_BSTArray_BSUserContent {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSTArray_BSUserContent(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSTArray_BSUserContent

// @f4 0x14257bb00  VC/functional:516
namespace ns_std_Func_class_Reset_BSCreation_Func_class {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSCreation_Func_class(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSCreation_Func_class

// @f4 0x14257bb50  VC/functional:516
namespace ns_std_Func_class_Reset_BSUserContent_Func_class {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSUserContent_Func_class(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSUserContent_Func_class

// @f4 0x14257bba0  VC/functional:516
namespace ns_std_Func_class_Reset_int_Func_class {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_int_Func_class(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_int_Func_class

// @f4 0x14257bbf0  VC/functional:516
namespace ns_std_Func_class_Reset_char_Func_class {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_char_Func_class(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_char_Func_class

// @f4 0x14257bc40  VC/functional:516
namespace ns_std_Func_class_Reset_BSPlatform_Func_class {
struct Node {
    virtual Node* Clone(Node* parent);
    uint64_t unk8;
    uint64_t unk10;
    Node* child;
};
void std_Func_class_Reset_BSPlatform_Func_class(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        return;
    }
    dst->child = c->Clone(0);
}
}   // namespace ns_std_Func_class_Reset_BSPlatform_Func_class

// @f4 0x14257bcc0  VC/xtree:2143
namespace ns_std_Tree_Rrotate_uint64 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t color;
    bool sentinel;
};

struct OrderedTree
{
    TreeNode* header;

    void std_Tree_Rrotate_uint64(TreeNode* pivot);
};

void OrderedTree::std_Tree_Rrotate_uint64(TreeNode* _Wherenode)
{
    TreeNode* promoted = _Wherenode->left;
    _Wherenode->left = promoted->right;
    if (!promoted->right->sentinel)
        promoted->right->parent = _Wherenode;
    promoted->parent = _Wherenode->parent;
    if (_Wherenode == header->parent)
        header->parent = promoted;
    else if (_Wherenode == _Wherenode->parent->right)
        _Wherenode->parent->right = promoted;
    else
        _Wherenode->parent->left = promoted;
    promoted->right = _Wherenode;
    _Wherenode->parent = promoted;
}
}   // namespace ns_std_Tree_Rrotate_uint64

// @f4 0x14257bd20  VC/functional:516
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void std_Func_class_Set_BSExternalServerStatusInfo(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::std_Func_class_Set_BSExternalServerStatusInfo(void* object) {
    unk18 = object;
}

// @f4 0x14257bd30  VC/functional:516
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderI {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void std_Func_class_Set_uint(PayloadHolderI* self, void* value)
{
    self->payload = value;
}

// @f4 0x14257bd40  VC/functional:516
namespace ns_std_Func_class_Set_BSStringT {
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderJ {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void std_Func_class_Set_BSStringT(PayloadHolderJ* self, void* _Ptr)
{
    self->payload = _Ptr;
}
}   // namespace ns_std_Func_class_Set_BSStringT

// @f4 0x14257bd50  VC/functional:516
// A node whose payload pointer sits at offset 0x18.
struct PayloadHolderK {
    void* unk00;
    void* unk08;
    void* unk10;
    void* payload;
};

// Stores a new payload pointer in the node.
void std_Func_class_Set_BSTArray_BSCreation(PayloadHolderK* self, void* value)
{
    self->payload = value;
}

// @f4 0x14257bd60  VC/functional:516
namespace ns_std_Func_class_Set_BSEntitlement {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSEntitlement(Setter* self, void* _Ptr) {
    self->value18 = _Ptr;
}
}   // namespace ns_std_Func_class_Set_BSEntitlement

// @f4 0x14257bd70  VC/functional:516
namespace ns_std_Func_class_Set_BSLegalDocument {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSLegalDocument(Setter* self, void* _Ptr) {
    self->value18 = _Ptr;
}
}   // namespace ns_std_Func_class_Set_BSLegalDocument

// @f4 0x14257bd80  VC/functional:516
namespace ns_std_Func_class_Set_BSTArray_BSUserContent {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSTArray_BSUserContent(Setter* self, void* _Ptr) {
    self->value18 = _Ptr;
}
}   // namespace ns_std_Func_class_Set_BSTArray_BSUserContent

// @f4 0x14257bd90  VC/functional:516
namespace ns_std_Func_class_Set_BSCreation {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSCreation(Setter* self, void* _Ptr) {
    self->value18 = _Ptr;
}
}   // namespace ns_std_Func_class_Set_BSCreation

// @f4 0x14257bda0  VC/functional:516
namespace ns_std_Func_class_Set_BSUserContent {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSUserContent(Setter* self, void* _Ptr) {
    self->value18 = _Ptr;
}
}   // namespace ns_std_Func_class_Set_BSUserContent

// @f4 0x14257bdb0  VC/functional:516
namespace ns_std_Func_class_Set_int {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_int(Setter* self, void* _Ptr) {
    self->value18 = _Ptr;
}
}   // namespace ns_std_Func_class_Set_int

// @f4 0x14257bdc0  VC/functional:516
namespace ns_std_Func_class_Set_char {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_char(Setter* self, void* _Ptr) {
    self->value18 = _Ptr;
}
}   // namespace ns_std_Func_class_Set_char

// @f4 0x14257bdd0  VC/functional:516
namespace ns_std_Func_class_Set_BSBethesdaPlatform {
struct Setter {
    void* f00;
    void* f08;
    void* f10;
    void* value18;
};

void std_Func_class_Set_BSBethesdaPlatform(Setter* self, void* _Ptr) {
    self->value18 = _Ptr;
}
}   // namespace ns_std_Func_class_Set_BSBethesdaPlatform

// @f4 0x14257bde0  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSExternalServerStatusInfo_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSExternalServerStatusInfo_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSExternalServerStatusInfo_BSBethesdaPlatform

// @f4 0x14257be10  VC/functional:516
namespace ns_std_Func_class_Tidy_BSTArray_uint {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSTArray_uint(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSTArray_uint

// @f4 0x14257be40  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSBethesdaPlatform

// @f4 0x14257be70  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSCreation_BSBethesdaPlatform

// @f4 0x14257bea0  VC/functional:516
namespace ns_std_Func_class_Tidy_BSEntitlement {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSEntitlement(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSEntitlement

// @f4 0x14257bed0  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSLegalDocument_BSBethesdaPlatform

// @f4 0x14257bf00  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSBethesdaPlatform

// @f4 0x14257bf30  VC/functional:516
struct SubordinateLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void SetDetachedState(bool detached) = 0;
};

struct SubordinateHolder : SubordinateLink {
    uint64_t field_8;
    uint64_t field_10;
    SubordinateLink* subordinate;
};

void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSCreation_BSBethesdaPlatform(SubordinateHolder* object) {
    SubordinateLink* subordinate = object->subordinate;
    if (subordinate) {
        subordinate->SetDetachedState(subordinate != object);
        object->subordinate = nullptr;
    }
}

// @f4 0x14257bf60  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSUserContent_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSUserContent_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSUserContent_BSBethesdaPlatform

// @f4 0x14257bf90  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_int_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_int_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_int_BSBethesdaPlatform

// @f4 0x14257bfc0  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_char_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_char_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_char_BSBethesdaPlatform

// @f4 0x14257bff0  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSBethesdaPlatform {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSBethesdaPlatform(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSBethesdaPlatform

// @f4 0x14257c020  VC/xtree:2215
namespace ns_std_Tree_Tidy_uint64 {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node {
    Node* next;  // 00
};

struct List {
    Node* head;  // 00
};

void std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform(List* list, void** result, Node* first, Node* last);

// src: reasoned; std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform over [head->next, head) into a discarded result (like clear() via erase(begin, end)). Name unknown.
void std_Tree_Tidy_uint64(List* list)
{
    void* result;
    std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform(list, &result, list->head->next, list->head);
}
}   // namespace ns_std_Tree_Tidy_uint64

// @f4 0x14257c040  VC/xmemory0:875
namespace ns_std_Wrap_alloc_allocate_BSPlatform {
// std_Wrap_alloc_allocate_BSPlatform: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_Wrap_alloc_allocate_BSPlatform(size_t a_count);
};

Item* Allocator::std_Wrap_alloc_allocate_BSPlatform(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Wrap_alloc_allocate_BSPlatform

// @f4 0x14257c0b0  VC/xmemory0:590
namespace ns_std_allocator_allocate_BSAsyncRequestBase {
// std_allocator_allocate_BSAsyncRequestBase: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSAsyncRequestBase(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSAsyncRequestBase(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSAsyncRequestBase

// @f4 0x14257c1e0  VC/xtree:1532
namespace ns_std_Tree_clear_uint64 {
extern "C" void std_Tree_Erase_uint64(void* self, void* node);

struct List {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear_uint64(List* self)
{
    void* node = self->head;
    std_Tree_Erase_uint64(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace ns_std_Tree_clear_uint64

// @f4 0x14257c2f0  VC/xmemory0:886
namespace ns_std_Wrap_alloc_deallocate_BSPlatform {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_BSPlatform(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_deallocate_BSPlatform

// @f4 0x14257c330  VC/xmemory0:585
namespace ns_std_allocator_deallocate_BSAsyncRequestBase {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSAsyncRequestBase(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_BSAsyncRequestBase

// @f4 0x14257c3b0  VC/xtree:1508
namespace ns_std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void std_Tree_Erase_uint64(TreeNode* node);
    TreeIterator std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform_2(TreeIterator position);
    TreeIterator std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform(TreeIterator _First, TreeIterator _Last)
{
    if (_First.node == head->left && _Last.node == head)
    {
        std_Tree_Erase_uint64(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (_First != _Last)
        std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform_2(_First++);
    return _First;
}
}   // namespace ns_std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform

// @f4 0x14257c4b0  VC/xtree:1323
namespace ns_std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform_2 {
namespace std {__declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char*);}
extern const char str_invalid_map_set_T_iterator[];
extern int MemoryManager_Instance_uiinitFence;
struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};
extern Allocator MemoryManager_Instance_cbuffer;
struct EraseNode{EraseNode* _Left;EraseNode* _Parent;EraseNode* _Right;char _Color;char _Isnil;};
template<class T> void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
struct EraseTree{
 typedef EraseNode* _Nodeptr;
 EraseNode* _Myhead;size_t _Mysize;
 enum {_Red,_Black};
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }

 struct const_iterator {
  _Nodeptr _Ptr;
  const_iterator():_Ptr(0){} const_iterator(_Nodeptr p,const EraseTree*):_Ptr(p){}
  _Nodeptr _Mynode()const{return _Ptr;}
  void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{_Nodeptr p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}
 };
 struct iterator:const_iterator{iterator(_Nodeptr p,const EraseTree* t):const_iterator(p,t){}};
 iterator _Make_iter(const_iterator p)const{return iterator(p._Ptr,this);}
 void std_Tree_Lrotate_uint64(_Nodeptr);void std_Tree_Rrotate_uint64(_Nodeptr);
 iterator std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform_2(const_iterator);
};
EraseTree::iterator EraseTree::std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform_2(const_iterator _Where)

{  // erase element at _Where

    if (_Isnil(_Where._Mynode()))
        std::_Xout_of_range(str_invalid_map_set_T_iterator);
    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase
    _Where.Increment();                       // save successor iterator for return

    _Nodeptr _Fixnode;        // the node to recolor as needed
    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)
    _Nodeptr _Pnode = _Erasednode;

    if (_Isnil(_Left(_Pnode)))
        _Fixnode = _Right(_Pnode);  // must stitch up right subtree
    else if (_Isnil(_Right(_Pnode)))
        _Fixnode = _Left(_Pnode);  // must stitch up left subtree
    else
    {                               // two subtrees, must lift successor node to replace erased
        _Pnode = _Where._Mynode();  // _Pnode is successor node
        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree
    }

    if (_Pnode == _Erasednode)
    {  // at most one subtree, relink it
        _Fixnodeparent = _Parent(_Erasednode);
        if (!_Isnil(_Fixnode))
            _Parent(_Fixnode) = _Fixnodeparent;  // link up

        if (_Root() == _Erasednode)
            _Root() = _Fixnode;  // link down from root
        else if (_Left(_Fixnodeparent) == _Erasednode)
            _Left(_Fixnodeparent) = _Fixnode;  // link down to left
        else
            _Right(_Fixnodeparent) = _Fixnode;  // link down to right

        if (_Lmost() == _Erasednode)
            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node
                                        : _Min(_Fixnode);  // smallest in relinked subtree

        if (_Rmost() == _Erasednode)
            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node
                                        : _Max(_Fixnode);  // largest in relinked subtree
    }
    else
    {                                          // erased has two subtrees, _Pnode is successor to erased
        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up
        _Left(_Pnode) = _Left(_Erasednode);    // link successor down

        if (_Pnode == _Right(_Erasednode))
            _Fixnodeparent = _Pnode;  // successor is next to erased
        else
        {                                      // successor further down, link in place of erased
            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's
            if (!_Isnil(_Fixnode))
                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up
            _Left(_Fixnodeparent) = _Fixnode;        // link fix down
            _Right(_Pnode) = _Right(_Erasednode);    // link successor down
            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up
        }

        if (_Root() == _Erasednode)
            _Root() = _Pnode;  // link down from root
        else if (_Left(_Parent(_Erasednode)) == _Erasednode)
            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left
        else
            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right

        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up
        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it
    }

    if (_Color(_Erasednode) == _Black)
    {  // erasing black link, must recolor/rebalance tree
        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))
            if (_Fixnode == _Left(_Fixnodeparent))
            {  // fixup left subtree
                _Pnode = _Right(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from right subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Lrotate_uint64(_Fixnodeparent);
                    _Pnode = _Right(_Fixnodeparent);
                }

                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)
                {  // redden right subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange right subtree
                    if (_Color(_Right(_Pnode)) == _Black)
                    {  // rotate red up from left sub-subtree
                        _Color(_Left(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Rrotate_uint64(_Pnode);
                        _Pnode = _Right(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Right(_Pnode)) = _Black;
                    std_Tree_Lrotate_uint64(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }
            else
            {  // fixup right subtree
                _Pnode = _Left(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from left subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Rrotate_uint64(_Fixnodeparent);
                    _Pnode = _Left(_Fixnodeparent);
                }
                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)
                {  // redden left subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange left subtree
                    if (_Color(_Left(_Pnode)) == _Black)
                    {  // rotate red up from right sub-subtree
                        _Color(_Right(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Lrotate_uint64(_Pnode);
                        _Pnode = _Left(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Left(_Pnode)) = _Black;
                    std_Tree_Rrotate_uint64(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }

        _Color(_Fixnode) = _Black;  // ensure stopping node is black
    }

    if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(_Erasednode,false);

    if (0 < _Mysize)
        --_Mysize;

    return (_Make_iter(_Where));  // return successor iterator
}
}   // namespace ns_std_Tree_erase_Tmap_traits_uint64_BSPlatform_BSBethesdaPlatform_2

// @f4 0x14257ca00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_Callback_bnet_BNetErrorResult_bnet_EmptyStatus_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14257ca40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14257ca80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_BNetErrorResult {
void bnet_UniquePtr_reset_BNetErrorResult(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_BNetErrorResult

// @f4 0x14257cac0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_BSPlatform_BSTerminatedCallback_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14257cb00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_BaseCallback_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x142b41180  VC/xmemory0:627
namespace ns_init_std_Error_objects_int_Iostream_object_BSBethesdaPlatform {
void atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_BSBethesdaPlatform

// @f4 0x142b41190  bscore/bscoremath.h:46
namespace ns_init_DEG_10_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_10_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_10_BSBethesdaPlatform()
{
    DEG_10_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 10.0f;
}
}   // namespace ns_init_DEG_10_BSBethesdaPlatform

// @f4 0x142b411b0  bscore/bscoremath.h:53
namespace ns_init_DEG_120_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_120_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_120_BSBethesdaPlatform()
{
    DEG_120_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 120.0f;
}
}   // namespace ns_init_DEG_120_BSBethesdaPlatform

// @f4 0x142b411d0  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_135_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_135_BSBethesdaPlatform()
{
    DEG_135_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 135.0f;
}
}   // namespace ns_init_DEG_135_BSBethesdaPlatform

// @f4 0x142b411f0  bscore/bscoremath.h:55
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_150_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_150_BSBethesdaPlatform()
{
    DEG_150_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 150.0f;
}

// @f4 0x142b41210  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_15_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_15_BSBethesdaPlatform()
{
    DEG_15_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 15.0f;
}
}   // namespace ns_init_DEG_15_BSBethesdaPlatform

// @f4 0x142b41230  bscore/bscoremath.h:56
namespace ns_init_DEG_180_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_180_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_180_BSBethesdaPlatform()
{
    DEG_180_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 180.0f;
}
}   // namespace ns_init_DEG_180_BSBethesdaPlatform

// @f4 0x142b41250  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSBethesdaPlatform {
extern float DEG_TO_RAD_BSBethesdaPlatform;
extern float DEG_1_BSBethesdaPlatform;

void init_DEG_1_BSBethesdaPlatform()
{
    DEG_1_BSBethesdaPlatform = DEG_TO_RAD_BSBethesdaPlatform;
}
}   // namespace ns_init_DEG_1_BSBethesdaPlatform

// @f4 0x142b41270  bscore/bscoremath.h:57
namespace ns_init_DEG_270_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_270_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_270_BSBethesdaPlatform()
{
    DEG_270_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 270.0f;
}
}   // namespace ns_init_DEG_270_BSBethesdaPlatform

// @f4 0x142b41290  bscore/bscoremath.h:48
namespace ns_init_DEG_30_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_30_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_30_BSBethesdaPlatform()
{
    DEG_30_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 30.0f;
}
}   // namespace ns_init_DEG_30_BSBethesdaPlatform

// @f4 0x142b412b0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_360_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_360_BSBethesdaPlatform()
{
    DEG_360_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 360.0f;
}
}   // namespace ns_init_DEG_360_BSBethesdaPlatform

// @f4 0x142b412d0  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_45_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_45_BSBethesdaPlatform()
{
    DEG_45_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 45.0f;
}
}   // namespace ns_init_DEG_45_BSBethesdaPlatform

// @f4 0x142b412f0  bscore/bscoremath.h:45
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_5_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_5_BSBethesdaPlatform()
{
    DEG_5_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 5.0f;
}

// @f4 0x142b41310  bscore/bscoremath.h:50
namespace ns_init_DEG_60_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_60_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_60_BSBethesdaPlatform()
{
    DEG_60_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 60.0f;
}
}   // namespace ns_init_DEG_60_BSBethesdaPlatform

// @f4 0x142b41330  bscore/bscoremath.h:51
namespace ns_init_DEG_75_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_75_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_75_BSBethesdaPlatform()
{
    DEG_75_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 75.0f;
}
}   // namespace ns_init_DEG_75_BSBethesdaPlatform

// @f4 0x142b41350  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSBethesdaPlatform {
extern float DEG_1_BSBethesdaPlatform;
extern float DEG_90_BSBethesdaPlatform;

// Derives one global setting from another at startup.
void init_DEG_90_BSBethesdaPlatform()
{
    DEG_90_BSBethesdaPlatform = DEG_1_BSBethesdaPlatform * 90.0f;
}
}   // namespace ns_init_DEG_90_BSBethesdaPlatform

// @f4 0x142b41370  bsplatform/BSBethesdaPlatform.cpp:38
namespace ns_init_bEnableBNetPlatform {
// src: placeholder name init_bEnableBNetPlatform (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41370)

extern SettingT<INISettingCollection> bEnableBNetPlatform;
extern void atexit_bEnableBNetPlatform();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&bEnableBNetPlatform);
    }
};

int init_bEnableBNetPlatform()
{
    reinterpret_cast<SettingInit &>(bEnableBNetPlatform).SettingInit::SettingInit();
    return atexit(atexit_bEnableBNetPlatform);
}
}   // namespace ns_init_bEnableBNetPlatform

// @f4 0x142b413e0  bsplatform/BSBethesdaPlatform.cpp:39
namespace ns_init_sBNetEnvironment {
// src: placeholder name init_sBNetEnvironment (dynamic initializer for 'sBNetEnvironment', PC_PDB_2019 0x142b413e0)

extern SettingT<INISettingCollection> sBNetEnvironment;
extern void atexit_sBNetEnvironment();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&sBNetEnvironment);
    }
};

int init_sBNetEnvironment()
{
    reinterpret_cast<SettingInit &>(sBNetEnvironment).SettingInit::SettingInit();
    return atexit(atexit_sBNetEnvironment);
}
}   // namespace ns_init_sBNetEnvironment

// @f4 0x142c04140
namespace ns_atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_BSBethesdaPlatform

// @f4 0x142c04150
namespace ns_atexit_bEnableBNetPlatform {
// src: placeholder name atexit_bEnableBNetPlatform (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142c04150)

extern SettingT<INISettingCollection> bEnableBNetPlatform;

void atexit_bEnableBNetPlatform()
{
    bEnableBNetPlatform.~SettingT();
}
}   // namespace ns_atexit_bEnableBNetPlatform

// @f4 0x142c041a0
namespace ns_atexit_sBNetEnvironment {
extern SettingT<INISettingCollection> sBNetEnvironment;

// Atexit destructor of the INI setting sBNetEnvironment (BSBethesdaPlatform.cpp).
// src: PC_PDB_2019 0x142c041a0
void atexit_sBNetEnvironment()
{
    sBNetEnvironment.~SettingT();
}
}   // namespace ns_atexit_sBNetEnvironment
