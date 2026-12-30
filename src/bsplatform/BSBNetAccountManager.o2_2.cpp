// Functions of bsplatform/BSBNetAccountManager in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "enums/BSPlatform.h"

// @f4 0x1425b2790  bsplatform/BSBNetAccountManager.cpp:47
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10And18(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    return fields;
}

// @f4 0x1425b27b0  bsplatform/BSBNetAccountManager.cpp:54
namespace ns_BSPlatform_BSBNetAccountManager_dtor {
namespace bnet
{
class User;

template <typename T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr()
    {
        reset();
    }

    void reset()
    {
        if (m_deleter)
        {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};
}

namespace BSPlatform
{
class BSBethesdaPlatform;

class BSBNetAccountManager
{
public:
    ~BSBNetAccountManager();

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

// src: PC_PDB_2019 0x1425b27b0
BSBNetAccountManager::~BSBNetAccountManager()
{
    iEntitlementsProductId = 0;
    upUser.reset();
}
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_dtor

// @f4 0x1425b2810  bsplatform/BSBNetAccountManager.cpp:62
namespace ns_BSPlatform_BSBNetAccountManager_Initialize {
struct BSBNetAccountManager
{
    uint8_t unknown000[8];
    uint32_t value;
    uint8_t unknown00c[4];
    void* pointer;
    void (*release)(void*);
    void Initialize(int value);
};

void BSBNetAccountManager::Initialize(int aiEntitlementsProductId)
{
    uint32_t* valueField = &this->value;
    *valueField = aiEntitlementsProductId;
    void (*release)(void*) = this->release;
    if (release != NULL)
    {
        release(pointer);
        pointer = NULL;
        return;
    }
    pointer = NULL;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_Initialize

// @f4 0x1425b2850  bsplatform/BSBNetAccountManager.cpp:71
struct CallbackHolder {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
    void* context;
    void (*callback)(void*);
};

void BSPlatform_BSBNetAccountManager_Shutdown(CallbackHolder* holder)
{
    uint32_t* flagSlot = &holder->unk08;
    *flagSlot = 0;
    CallbackHolder* self = holder;
    void (*callback)(void*) = self->callback;
    if (callback)
    {
        callback(self->context);
    }
    self->context = 0;
}

// @f4 0x1425b28a0  bsplatform/BSBNetAccountManager.cpp:80
// Does nothing (an empty override or callback).
void BSPlatform_BSBNetAccountManager_Update()
{
}

// @f4 0x1425b28b0  bsplatform/BSBNetAccountManager.cpp:89
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool BSPlatform_BSBNetAccountManager_IsPlatformInitialized(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}

// @f4 0x1425b28d0  bsplatform/BSBNetAccountManager.cpp:99
namespace ns_BSPlatform_BSBNetAccountManager_IsLoggedIn {
namespace bnet
{
    struct String
    {
        char* pData;
        uint64_t uiLength;
        char* pInlineBuffer;
        uint64_t uiCapacity;
        char cInlineData[8];

        size_t Capacity() const { return static_cast<size_t>(pInlineBuffer - pData); }
        const char* c_str() const
        {
            return (Capacity() != 0) ? pData : cInlineData;
        }
    };

    class User;

    template <class T>
    struct UniquePtr
    {
        T* pObject;
        T* get() const { return pObject; }
    };
}

const char* bnet_User_GetUsername(const bnet::User* apUser);
const bnet::String* bnet_User_GetAccessToken(const bnet::User* apUser);
const bnet::String* bnet_User_GetCdpAccessToken(const bnet::User* apUser);

namespace BSPlatform
{
    class BSBethesdaPlatform
    {
    public:
        uint64_t platformHeader;
        uint16_t platformFlags;
        bool bLoggedIn;
    };

    class BSBNetAccountManager
    {
    public:
        BSBethesdaPlatform* pParent;
        int iEntitlementsProductId;
        bnet::UniquePtr<bnet::User> upUser;

        bool IsLoggedIn(bool abValidateCDP) const;
    };
}

static inline bool IsStringEmpty(const char* apStr)
{
    return (!apStr || !*apStr) ? 1 : 0;
}

// src: PC_PDB_2019 0x1425b28d0
bool BSPlatform::BSBNetAccountManager::IsLoggedIn(bool abValidateCDP) const
{
    bool bResult = false;
    if (pParent && pParent->bLoggedIn && upUser.get())
    {
        const char* pAccount = bnet_User_GetUsername(upUser.get());
        const char* pName = bnet_User_GetAccessToken(upUser.get())->c_str();
        const char* pCDP = bnet_User_GetCdpAccessToken(upUser.get())->c_str();
        if (!IsStringEmpty(pAccount))
        {
            if (!IsStringEmpty(pName))
            {
                if (abValidateCDP)
                    bResult = !IsStringEmpty(pCDP);
                else
                    bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_IsLoggedIn

// @f4 0x1425b2ac0  bsplatform/BSBNetAccountManager.cpp:159
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_LoginAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* bnet_CallbackBind_vftable_AccountResult[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Account_CredentialsAuthenticate[];
extern void* bnet_Callback_vftable_AccountResult[];
}
extern void BSPlatform_BSBNetAccountManager_OnAuthenticate();
extern void* operator_new(size_t size);
extern bool BSPlatform_BSBNetAccountManager_IsValidUsernameCharacters(const void* acctMgr, const char* s);
extern bool BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters(const void* acctMgr, const char* s);
extern void bnet_AccountAuthenticationStatus_System_ctor(void* elem);
extern void bnet_AccountAuthenticationStatus_System_dtor(void* elem);
extern void eh_vector_constructor_iterator(void* ptr, size_t sz, int count, void (*ctor)(void*), void (*dtor)(void*));
extern void eh_vector_destructor_iterator(void* ptr, size_t sz, int count, void (*dtor)(void*));
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    BaseCallback() : vtbl(bnet_Callback_vftable_AccountResult), m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0) {}
    ~BaseCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
        vtbl = bnet_BaseCallback_vftable;
    }
};

struct MidCallback : public BaseCallback {
    uint8_t elems[5 * 0x258];
    MidCallback() : BaseCallback() {
        eh_vector_constructor_iterator(elems, 0x258, 5, bnet_AccountAuthenticationStatus_System_ctor, bnet_AccountAuthenticationStatus_System_dtor);
    }
    ~MidCallback() {
        vtbl = bnet_Callback_vftable_AccountResult;
        eh_vector_destructor_iterator(elems, 0x258, 5, bnet_AccountAuthenticationStatus_System_dtor);
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        vtbl = bnet_CallbackBind_vftable_AccountResult;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) { return operator_new(sz); }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Account_CredentialsAuthenticate(const char* user, const char* pass, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    void (*pSessionDestroy)(void*);
    uint64_t LoginAsync(const char* apUser, const char* apPass, Fn_t aCallback);
};

// Submits LoginAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b2ac0
uint64_t BSBNetAccountManager::LoginAsync(const char* apUsername, const char* apPassword, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pSessionDestroy) {
        pSessionDestroy(pSession);
    }
    pSession = 0;
    if (pPlatform && pPlatform->bInitialized) {
        if (BSPlatform_BSBNetAccountManager_IsValidUsernameCharacters(this, apUsername) && BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters(this, apPassword)) {
            AsyncOp asyncProxy = bnet_Account_CredentialsAuthenticate(apUsername, apPassword, CallbackBind_t(this, (void(*)())BSPlatform_BSBNetAccountManager_OnAuthenticate));
            uiReqId = asyncProxy.uiRequestId;
            if (uiReqId != (uint64_t)-1) {
                BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
                BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
                BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Account_CredentialsAuthenticate);
            }
        } else if (aCallback) {
            aCallback(static_cast<BNetResult>(0x6a), uiReqId);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_LoginAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b2e70  bsplatform/BSBNetAccountManager.cpp:220
namespace ns_BSPlatform_BSBNetAccountManager_LoginSteamAsync {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace bnet
{
class User;
class AccountResult;
enum BNetError : int;

template <class T>
class UniquePtr
{
public:
    UniquePtr() : ptr(nullptr), deleter(nullptr) {}
    ~UniquePtr() { Reset(); }

    void Reset()
    {
        if (deleter)
            deleter(ptr);
        ptr = nullptr;
    }

private:
    T* ptr;
    void (*deleter)(T*);
};

class AccountAuthenticationStatus
{
public:
    struct System
    {
        System();
        ~System();

    private:
        // src: reasoned ABI storage for the opaque authentication system record
        std::aligned_storage<600, 8>::type record;
    };

private:
    System systems[5];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;

};

template <class Result, class Status>
class Callback : public BaseCallback
{
public:
    Callback() : requestID(uint64_t(-1)), completed(false), error(0) {}
    virtual ~Callback() {}
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback> Clone() const = 0;
    virtual UniquePtr<Callback> MakePtr() = 0;

protected:
    uint64_t requestID;
    bool completed;
    Result result;
    uint64_t error;
    Status status;
};

template <class CallbackType, class Receiver>
class CallbackBind;

template <class Result, class Status, class Receiver>
class CallbackBind<Callback<Result, Status>, Receiver> : public Callback<Result, Status>
{
    typedef Callback<Result, Status> CallbackType;
    typedef void (Receiver::*Handler)(uint64_t, Result&&, BNetError, const Status&);

public:
    CallbackBind(Receiver* receiver, Handler handler) : receiver(receiver), handler(handler) {}
    virtual void Call();
    virtual UniquePtr<CallbackType> Clone() const;
    virtual UniquePtr<CallbackType> MakePtr();

private:
    Receiver* receiver;
    Handler handler;
};

namespace _impl
{
class AsyncOperation;

template <class Subject>
class Observer;

template <class T, class Error>
class Observable;

typedef Observer<Observable<AsyncOperation, BNetError>> AsyncObserver;
void bnet_AsyncOperationProxy_ctor(AsyncObserver*, AsyncObserver&&);

template <class Subject>
class Observer
{
public:
    Observer(Observer&& other) { bnet_AsyncOperationProxy_ctor(this, static_cast<Observer&&>(other)); }
    void Release();
    ~Observer() { Release(); }
    uint64_t GetRequestID() const { return requestID; }

private:
    Subject* subject;
    Observer* next;
    Observer* previous;
    uint64_t requestID;
};

template <class T>
class StdAllocator
{
public:
    static void Deallocate(T* ptr) { bnet_impl_detail_ToValue_ctor_helper(ptr); }
};

namespace _detail
{
template <class Char, int Capacity, bool Overflow, bool NullTerminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&&);
    ~FixedString() { Tidy(); }

private:
    void Tidy()
    {
        if (first) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            Allocator::Deallocate(first);
            first = nullptr;
            last = nullptr;
            capacity = nullptr;
        }
    }

private:
    Char* first;
    Char* last;
    Char* capacity;
    Char inlineText[Capacity + NullTerminate];
};
}

template <int Capacity, bool Overflow, bool NullTerminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, Overflow, NullTerminate, Allocator>
{
};
}

class AsyncOperationProxy
{
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) : observer(std::move(other.observer)) {}

    uint64_t GetRequestID() const { return observer.GetRequestID(); }

private:
    _impl::AsyncObserver observer;
};

struct ExternalAuthInfo
{
    typedef _impl::FixedString<1024, true, true, _impl::StdAllocator<char>> Payload;

    virtual ~ExternalAuthInfo() {}
    virtual UniquePtr<ExternalAuthInfo> Clone() const;

protected:
    enum AuthType
    {
        Steam = 2
    };

    ExternalAuthInfo(AuthType type, Payload&& source) : type(type), payload(std::move(source)) {}

private:
    AuthType type;
    _impl::_detail::FixedString<char, 1024, true, true, _impl::StdAllocator<char>> payload;
};

struct SteamExternalAuthInfo : public ExternalAuthInfo
{
    __forceinline SteamExternalAuthInfo(const unsigned char* ticket, uint64_t size)
        : ExternalAuthInfo(Steam, SetPayload(ticket, size))
    {
    }

    virtual UniquePtr<ExternalAuthInfo> Clone() const;

private:
    static Payload SetPayload(const unsigned char* ticket, uint64_t size);
};

AsyncOperationProxy bnet_Account_ExternalAuthenticate_2(const ExternalAuthInfo&, const BaseCallback&);
}

namespace BSPlatform
{
enum BNetResult : int;
typedef std::function<void(BNetResult, uint64_t)> LoginCallback;

class BSAsyncRequestBase
{
public:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& proxy)
        : asyncProxy(std::move(proxy)), startTime(0), requestType(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::system_clock::now().time_since_epoch())
                        .count();
    }

    virtual ~BSAsyncRequestBase();

private:
    bnet::AsyncOperationProxy asyncProxy;
    int64_t startTime;
    BSFixedString name;
    int requestType;
};

void std_Func_class_Resetm_BSPlatform_BNetResult(void* storage, LoginCallback&& callback);

template <class Callback>
class RequestCallback
{
public:
    explicit RequestCallback(Callback&& source)
    {
        std_Func_class_Resetm_BSPlatform_BNetResult(&storage.raw, std::move(source));
    }

private:
    struct Storage
    {
        ~Storage() { reinterpret_cast<Callback*>(&raw)->~Callback(); }

        typename std::aligned_storage<sizeof(Callback), std::alignment_of<Callback>::value>::type raw;
    };

    Storage storage;
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& proxy, Callback&& completion)
        : BSAsyncRequestBase(std::move(proxy)), callback(std::move(completion))
    {
    }

private:
    RequestCallback<Callback> callback;
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
    friend class BSBNetAccountManager;

private:
    bool AddRequest(uint64_t requestID, BSAsyncRequestBase* request);

    void* platform;
    bool initialized;
    bool shuttingDown;
    bool online;
};

class BSBNetLogger
{
public:
    static void SubmitRequestForLogging(uint64_t requestID, const char* operation);
};

class BSBNetAccountManager
{
public:
    uint64_t LoginSteamAsync(unsigned char* apAppTicket, uint64_t auiTicketSize, LoginCallback aCallback);

private:
    void OnAuthenticate(uint64_t requestID, bnet::UniquePtr<bnet::AccountResult>&& result,
                        bnet::BNetError error, const bnet::AccountAuthenticationStatus& status);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

// src: PC_PDB_2019 0x1425b2e70
uint64_t BSBNetAccountManager::LoginSteamAsync(unsigned char* apAppTicket, uint64_t auiTicketSize,
                                              LoginCallback aCallback)
{
    uint64_t requestID = uint64_t(-1);
    upUser.Reset();

    if (pParent && pParent->online && apAppTicket && auiTicketSize) {
        typedef bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>
            AuthenticateCallback;
        bnet::AsyncOperationProxy asyncProxy =
            bnet::bnet_Account_ExternalAuthenticate_2(bnet::SteamExternalAuthInfo(apAppTicket, auiTicketSize),
                               bnet::CallbackBind<AuthenticateCallback, BSBNetAccountManager>(
                                   this, &BSBNetAccountManager::OnAuthenticate));

        requestID = asyncProxy.GetRequestID();
        if (requestID != uint64_t(-1)) {
            BSAsyncRequestBase* request =
                new BSAsyncRequest<LoginCallback>(std::move(asyncProxy), std::move(aCallback));
            pParent->AddRequest(requestID, request);
            BSBNetLogger::SubmitRequestForLogging(requestID, "bnet::Account::ExternalAuthenticate");
        }
    }

    return requestID;
}
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_LoginSteamAsync

// @f4 0x1425b3290  bsplatform/BSBNetAccountManager.cpp:278
namespace ns_BSPlatform_BSBNetAccountManager_LoginPS4Async {
namespace bnet {
struct User;

template <typename T>
struct UniquePtr {
    T* ptr;
    void (*deleter)(T*);
};
}  // namespace bnet

namespace BSPlatform {
enum BNetResult : int;
class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;

    unsigned __int64 LoginPS4Async(std::function<void (BNetResult, unsigned __int64)> aCallback);
};
}  // namespace BSPlatform

// src: PC_PDB_2019 0x1425b3290
unsigned __int64 BSPlatform::BSBNetAccountManager::LoginPS4Async(std::function<void (BNetResult, unsigned __int64)> aCallback)
{
    if (upUser.deleter) {
        upUser.deleter(upUser.ptr);
    }
    upUser.ptr = nullptr;
    return static_cast<unsigned __int64>(-1);
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_LoginPS4Async

// @f4 0x1425b3410  bsplatform/BSBNetAccountManager.cpp:333
namespace ns_BSPlatform_BSBNetAccountManager_LoginXboxOneAsync {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


namespace bnet {
struct User;

template <typename T>
struct UniquePtr {
    T* ptr;
    void (*deleter)(T*);
};
}  // namespace bnet

namespace BSPlatform {
enum BNetResult : int;
class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;

    unsigned __int64 LoginPS4Async(std::function<void (BNetResult, unsigned __int64)> aCallback);
};
}  // namespace BSPlatform

// src: PC_PDB_2019 0x1425b3410
unsigned __int64 BSPlatform::BSBNetAccountManager::LoginPS4Async(std::function<void (BNetResult, unsigned __int64)> aCallback)
{
    if (upUser.deleter) {
        upUser.deleter(upUser.ptr);
    }
    upUser.ptr = nullptr;
    return static_cast<unsigned __int64>(-1);
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_LoginXboxOneAsync

// @f4 0x1425b34a0  bsplatform/BSBNetAccountManager.cpp:445
extern "C" void BSPlatform_LogLocalOnlyMessage(const char* msg);
extern "C" void BSPlatform_BSBizIntEventManager_HandleBNetLogout(void* self);
extern "C" char str_BSPlatform_BSBNetAccountManager_Logout_c;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    void (*unk18)(void*);
};

extern "C" uint32_t BSPlatform_BSBNetAccountManager_Logout(Cls* self)
{
    BSPlatform_LogLocalOnlyMessage(&str_BSPlatform_BSBNetAccountManager_Logout_c);
    BSPlatform_BSBizIntEventManager_HandleBNetLogout(static_cast<uint8_t*>(self->unk00) + 0xC0);
    if (self->unk18 != nullptr) {
        self->unk18(self->unk10);
    }
    uint32_t result = 0;
    *&self->unk10 = reinterpret_cast<void*>(static_cast<uintptr_t>(result));
    return result;
}

// @f4 0x1425b3600  bsplatform/BSBNetAccountManager.cpp:506
namespace ns_BSPlatform_BSBNetAccountManager_GetFirstPartyEmailAndCountryCodeAsync {
struct VirtualObject
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void _Delete_this(bool flag);
};

struct Holder
{
    uint8_t _Copy[0x18];
    VirtualObject* object;
};

int64_t BSPlatform_BSBNetAccountManager_GetFirstPartyEmailAndCountryCodeAsync(void* context, Holder* aCallback)
{
    VirtualObject* object = aCallback->object;
    if (object != NULL)
    {
        object->_Delete_this(object != (void*)aCallback);
        aCallback->object = NULL;
    }
    object = aCallback->object;
    if (object != NULL)
    {
        object->_Delete_this(object != (void*)aCallback);
        aCallback->object = NULL;
    }
    return -1;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_GetFirstPartyEmailAndCountryCodeAsync

// @f4 0x1425b3c70  bsplatform/BSBNetAccountManager.cpp:749
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_IsAccountLinkableAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_bool[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Account_IsAccountLinkable[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnIsAccountLinkable();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bool; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Func kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Func&& SetVtbl(Func&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Func&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Manager {
    void* pPlatform;
    uint64_t pad08;
    void* pSession;
    uint64_t SubmitAsync(Func aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Account_IsAccountLinkable(void* session, uint32_t auiType, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x1425b3c70
uint64_t Manager::SubmitAsync(Func aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, true)) {
        AsyncOp asyncProxy = bnet_Account_IsAccountLinkable(pSession, 2, CallbackBind(this, BSPlatform_BSBNetAccountManager_OnIsAccountLinkable));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Account_IsAccountLinkable);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_IsAccountLinkableAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b3f50  bsplatform/BSBNetAccountManager.cpp:862
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_LinkSteamAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern void* bnet_ExternalAuthInfo_vftable[];
extern void* bnet_SteamExternalAuthInfo_vftable[];
extern const char str_bnet_Account_LinkAccount[];
}
extern void* operator_new(size_t size);
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnLinkAccount();
extern void bnet_impl_detail_FixedString_ctor_char_1024(void* dst, const void* src);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
typedef std::function<void(BNetResult, uint64_t)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct SteamVec {
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCap;
    uint8_t pad18[0x408];
    SteamVec() {}
    SteamVec(const SteamVec& o) { bnet_impl_detail_FixedString_ctor_char_1024(this, &o); }
    ~SteamVec() {
        if (pBegin) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
};

} // namespace BSPlatform

extern BSPlatform::SteamVec bnet_SteamExternalAuthInfo_SetPayload(const uint8_t* data, size_t sz);

namespace BSPlatform {

struct SteamCredsBase {
    void* volatile vtbl;
    int32_t iPlatform;
    uint32_t pad0c;
    SteamVec kTicket;
    SteamCredsBase(const SteamVec& v) : vtbl(bnet_ExternalAuthInfo_vftable), iPlatform(2), kTicket(v) {}
    ~SteamCredsBase() { vtbl = bnet_ExternalAuthInfo_vftable; }
};

struct SteamCreds : public SteamCredsBase {
    __forceinline SteamCreds(const uint8_t* data, size_t sz) : SteamCredsBase(bnet_SteamExternalAuthInfo_SetPayload(data, sz)) { vtbl = bnet_SteamExternalAuthInfo_vftable; }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) { return operator_new(sz); }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Account_LinkAccount(void* sess, const BSPlatform::SteamCredsBase& creds, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t LinkSteamAsync(const uint8_t* apTicket, size_t aTicketSize, Fn_t aCallback);
};

// Submits LinkSteamAsync request with Steam ticket credentials and registers its completion callback.
// src: PC_PDB_2019 0x1425b3f50
uint64_t BSBNetAccountManager::LinkSteamAsync(const uint8_t* apAppTicket, size_t auiTicketSize, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false) && apAppTicket && auiTicketSize) {
        AsyncOp asyncProxy = bnet_Account_LinkAccount(pSession, SteamCreds(apAppTicket, auiTicketSize), CallbackBind_t(this, (void(*)())BSPlatform_BSBNetAccountManager_OnLinkAccount));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Account_LinkAccount);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_LinkSteamAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b4300  bsplatform/BSBNetAccountManager.cpp:918
struct FunctionStorage
{
    typedef std::_Get_function_impl<void()>::type::_Ptrt Callable;

    uintptr_t inlineStorage[3];
    Callable* implementation;

    ~FunctionStorage()
    {
        Clear();
    }

    void Clear()
    {
        if (implementation)
        {
            implementation->_Delete_this(static_cast<void*>(implementation) != inlineStorage);
            implementation = 0;
        }
    }
};

struct CallbackOwner;

intptr_t BSPlatform_BSBNetAccountManager_LinkPS4Async(CallbackOwner* owner, FunctionStorage* callback)
{
    callback->Clear();
    callback->~FunctionStorage();
    return -1;
}

// @f4 0x1425b4430  bsplatform/BSBNetAccountManager.cpp:971
namespace ns_BSPlatform_BSBNetAccountManager_LinkXboxOneAsync {
struct VirtualObject
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void _Delete_this(bool flag);
};

struct Holder
{
    uint8_t _Copy[0x18];
    VirtualObject* object;
};

int64_t BSPlatform_BSBNetAccountManager_LinkXboxOneAsync(void* context, Holder* aCallback)
{
    VirtualObject* object = aCallback->object;
    if (object != NULL)
    {
        object->_Delete_this(object != (void*)aCallback);
        aCallback->object = NULL;
    }
    object = aCallback->object;
    if (object != NULL)
    {
        object->_Delete_this(object != (void*)aCallback);
        aCallback->object = NULL;
    }
    return -1;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_LinkXboxOneAsync

// @f4 0x1425b4570  bsplatform/BSBNetAccountManager.cpp:1098
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_UnlinkSteamAsync {
// src: PC_PDB_2019 0x1425b4570
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

template <class R>
class Callback<bnet_std::void_t, R> : public BaseCallback {
public:
  typedef bnet_std::void_t Result;

  virtual ~Callback() {}

  R info;  // 0x18
};

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_bnet_AsyncOperationProxy_ctor
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_bnet_AsyncOperationProxy_ctor(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_bnet_AsyncOperationProxy_ctor bnet_Account_UnlinkAccount(void* apAccount, const int& aePlatform, const char* apPassword, bnet::BaseCallback& aCallback);

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_bnet_AsyncOperationProxy_ctor operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSBNetAccountManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> UnlinkCallback;

  uint64_t UnlinkSteamAsync(const char* apPassword, UnlinkCallback aCallback);
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  BSBethesdaPlatform* pPlatform;  // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10

private:
  void OnUnlinkAccount(uint64_t auiId, bnet_std::void_t&& aResult, bnet::BNetError aeError,
                       const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSBNetAccountManager::UnlinkSteamAsync(const char* apPassword, UnlinkCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (IsLoggedIn(false) && apPassword && *apPassword) {
    AsyncProxy_bnet_AsyncOperationProxy_ctor asyncProxy = bnet_Account_UnlinkAccount(
        GetAccount(), 2, apPassword,
        bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSBNetAccountManager>(
            this, &BSBNetAccountManager::OnUnlinkAccount));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<UnlinkCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Account::UnlinkAccount");
    }
  }
  return uiRequest;
}

}
}   // namespace ns_BSPlatform_BSBNetAccountManager_UnlinkSteamAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b4880  bsplatform/BSBNetAccountManager.cpp:1148
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_UnlinkPS4Async {
// src: PC_PDB_2019 0x1425b4880
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

template <class R>
class Callback<bnet_std::void_t, R> : public BaseCallback {
public:
  typedef bnet_std::void_t Result;

  virtual ~Callback() {}

  R info;  // 0x18
};

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_bnet_AsyncOperationProxy_ctor
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_bnet_AsyncOperationProxy_ctor(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_bnet_AsyncOperationProxy_ctor bnet_Account_UnlinkAccount(void* apAccount, const int& aePlatform, const char* apPassword, bnet::BaseCallback& aCallback);

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_bnet_AsyncOperationProxy_ctor operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSBNetAccountManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> UnlinkCallback;

  uint64_t UnlinkPS4Async(const char* apPassword, UnlinkCallback aCallback);
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  BSBethesdaPlatform* pPlatform;  // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10

private:
  void OnUnlinkAccount(uint64_t auiId, bnet_std::void_t&& aResult, bnet::BNetError aeError,
                       const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSBNetAccountManager::UnlinkPS4Async(const char* apPassword, UnlinkCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (IsLoggedIn(false) && apPassword && *apPassword) {
    AsyncProxy_bnet_AsyncOperationProxy_ctor asyncProxy = bnet_Account_UnlinkAccount(
        GetAccount(), 1, apPassword,
        bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSBNetAccountManager>(
            this, &BSBNetAccountManager::OnUnlinkAccount));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<UnlinkCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Account::UnlinkAccount");
    }
  }
  return uiRequest;
}

}
}   // namespace ns_BSPlatform_BSBNetAccountManager_UnlinkPS4Async
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b4b90  bsplatform/BSBNetAccountManager.cpp:1198
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_UnlinkXboxOneAsync {
// src: PC_PDB_2019 0x1425b4b90
#define _VARIADIC_MAX 10

class BSFixedString {
public:
  BSFixedString();
  ~BSFixedString();
  void* pData;
};

namespace bnet_std {
struct void_t {};
}

namespace bnet {

enum BNetError : unsigned long long { BNET_OK = 0 };

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {};

template <class T>
class Observer {
public:
  ~Observer() { Release(); }
  void Release();
};

}

template <size_t N>
class FixedString {
public:
  FixedString() : uiSize(0) { cData[0] = 0; }

  size_t uiSize;
  char cData[N];
};

class BaseCallback {
public:
  BaseCallback() : iHandle(-1), bFlag(false) {}
  virtual ~BaseCallback() {}

  long long iHandle;  // 0x08
  bool bFlag;         // 0x10
};

class HttpResponseInfo {
public:
  HttpResponseInfo() : pData(0), iStatus(-1), iCode(-1) {}

  void* pData;                 // 0x00
  int iStatus;                 // 0x08
  int iCode;                   // 0x0C
  void* pUnk10;                // 0x10
  FixedString<0x208> strUrl;   // 0x18
  FixedString<0x200> strBody;  // 0x228
};

template <class T>
class UniquePtr {
public:
  UniquePtr() : pPtr(0), pDeleter(0) {}
  ~UniquePtr() {
    if (pDeleter)
      pDeleter(pPtr);
    pPtr = 0;
  }

  T* pPtr;
  void (*pDeleter)(T*);
};

template <class T, class R>
class Callback : public BaseCallback {
public:
  typedef T Result;

  virtual ~Callback() {}

  T result;  // 0x18
  R info;
};

template <class R>
class Callback<bnet_std::void_t, R> : public BaseCallback {
public:
  typedef bnet_std::void_t Result;

  virtual ~Callback() {}

  R info;  // 0x18
};

template <class TCallback, class T>
class CallbackBind : public TCallback {
public:
  typedef void (T::*Function)(uint64_t, typename TCallback::Result&&, BNetError, const HttpResponseInfo&);

  CallbackBind(T* apObject, Function apFunction) : pObject(apObject), pFunction(apFunction) {}
  virtual void Call();

  T* pObject;
  Function pFunction;
};

}

class AsyncProxy_bnet_AsyncOperationProxy_ctor
    : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
  AsyncProxy_bnet_AsyncOperationProxy_ctor(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOther);

  char pad00[0x18];
  uint64_t uiId;
};

AsyncProxy_bnet_AsyncOperationProxy_ctor bnet_Account_UnlinkAccount(void* apAccount, const int& aePlatform, const char* apPassword, bnet::BaseCallback& aCallback);

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0 };

class BSAsyncRequestBase {
public:
  BSAsyncRequestBase(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOperation) : operation(aOperation), iTimeSent(0), uiUnk38(0) {
    iTimeSent = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  }
  virtual ~BSAsyncRequestBase();

  static __forceinline void* operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
  }
  static void operator delete(void* apMemory);

  AsyncProxy_bnet_AsyncOperationProxy_ctor operation;  // 0x08
  long long iTimeSent;      // 0x28
  BSFixedString strName;    // 0x30
  uint32_t uiUnk38;         // 0x38
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  BSAsyncRequest(const AsyncProxy_bnet_AsyncOperationProxy_ctor& aOperation, T&& aCallback)
      : BSAsyncRequestBase(aOperation), callback(std::move(aCallback)) {}
  virtual ~BSAsyncRequest() {}

  T callback;  // 0x40
};

class BSBethesdaPlatform {
public:
  char pad00[0xa];
  bool bInitialized;  // 0x0A

private:
  friend class BSBNetAccountManager;
  bool AddRequest(uint64_t auiId, BSAsyncRequestBase* apRequest);
};

class BSBNetLogger {
public:
  static void SubmitRequestForLogging(uint64_t auiId, const char* apName);
};

class BSBNetAccountManager {
public:
  typedef std::function<void(BNetResult, uint64_t)> UnlinkCallback;

  uint64_t UnlinkXboxOneAsync(const char* apPassword, UnlinkCallback aCallback);
  bool IsLoggedIn(bool abRefresh) const;
  void* GetAccount() const { return pAccount; }

  BSBethesdaPlatform* pPlatform;  // 0x00
  void* pUnk08;    // 0x08
  void* pAccount;  // 0x10

private:
  void OnUnlinkAccount(uint64_t auiId, bnet_std::void_t&& aResult, bnet::BNetError aeError,
                       const bnet::HttpResponseInfo& aResponse);
};

uint64_t BSBNetAccountManager::UnlinkXboxOneAsync(const char* apPassword, UnlinkCallback aCallback) {
  uint64_t uiRequest = static_cast<uint64_t>(-1);
  if (IsLoggedIn(false) && apPassword && *apPassword) {
    AsyncProxy_bnet_AsyncOperationProxy_ctor asyncProxy = bnet_Account_UnlinkAccount(
        GetAccount(), 0, apPassword,
        bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSBNetAccountManager>(
            this, &BSBNetAccountManager::OnUnlinkAccount));
    uiRequest = asyncProxy.uiId;
    if (uiRequest != static_cast<uint64_t>(-1)) {
      pPlatform->AddRequest(uiRequest, new BSAsyncRequest<UnlinkCallback>(asyncProxy, std::move(aCallback)));
      BSBNetLogger::SubmitRequestForLogging(uiRequest, "bnet::Account::UnlinkAccount");
    }
  }
  return uiRequest;
}

}
}   // namespace ns_BSPlatform_BSBNetAccountManager_UnlinkXboxOneAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b4ea0  bsplatform/BSBNetAccountManager.cpp:1296
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_VerifyLinkAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* bnet_CallbackBind_vftable_bool[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Account_VerifyLink[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnVerifyLink();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bool;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Account_VerifyLink(void* sess, const int32_t& ePlat, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t VerifyLinkAsync(int32_t ePlatform, Fn_t aCallback);
};

// Submits VerifyLinkAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b4ea0
uint64_t BSBNetAccountManager::VerifyLinkAsync(int32_t aePlatform, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false)) {
        int32_t authScheme = 2;
        if (aePlatform == ::BSPlatform::BNET_PS4) authScheme = 1;
        else if (aePlatform == ::BSPlatform::BNET_XB1) authScheme = 0;
        AsyncOp asyncProxy = bnet_Account_VerifyLink(pSession, authScheme, CallbackBind_t(this, (void(*)())BSPlatform_BSBNetAccountManager_OnVerifyLink));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Account_VerifyLink);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_VerifyLinkAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b5190  bsplatform/BSBNetAccountManager.cpp:1415
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_RequestCodeAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* bnet_CallbackBind_vftable_bnet_std_BSBNetAccountManager[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Account_AddFingerprint[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnAddFingerprint();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bnet_std_BSBNetAccountManager;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Account_AddFingerprint(void* sess, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t RequestCodeAsync(Fn_t aCallback);
};

// Submits RequestCodeAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b5190
uint64_t BSBNetAccountManager::RequestCodeAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, true)) {
        AsyncOp asyncProxy = bnet_Account_AddFingerprint(pSession, CallbackBind_t(this, (void(*)())BSPlatform_BSBNetAccountManager_OnAddFingerprint));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Account_AddFingerprint);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_RequestCodeAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b5460  bsplatform/BSBNetAccountManager.cpp:1511
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_VerifyCodeAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_bool[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Account_VerifyFingerprint[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnVerifyFingerprint();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bool; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Func kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Func&& SetVtbl(Func&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Func&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Manager {
    void* pPlatform;
    uint64_t pad08;
    void* pSession;
    uint64_t SubmitAsync(const char* apStr, Func aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Account_VerifyFingerprint_2(void* session, const char* apStr, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x1425b5460
uint64_t Manager::SubmitAsync(const char* apOTPCode, Func aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, true) && apOTPCode && *apOTPCode) {
        AsyncOp asyncProxy = bnet_Account_VerifyFingerprint_2(pSession, apOTPCode, CallbackBind(this, BSPlatform_BSBNetAccountManager_OnVerifyFingerprint));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Account_VerifyFingerprint);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_VerifyCodeAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b57b0  bsplatform/BSBNetAccountManager.cpp:1619
namespace ns_BSPlatform_BSBNetAccountManager_GetLegalDocumentsListAsync {

extern const char str_TXT[];
extern const char str_empty;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
// src: import for std::_Container_base0::_Orphan_all
extern "C" __declspec(dllimport) void imp_Orphan_all_Container_base0_std_QEAAXXZ(void* container);

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
unsigned bnet_CountryStringToEnum(const char* language);
unsigned bnet_LanguageStringToEnum(const char* country);

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* c_str() const { return data ? data : &str_empty; }

    const char* data;
};

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* block, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* fence);
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
}

namespace bnet {
class LegalDocument;
class User;
// src: RTTI
enum BNetError : int;
class AsyncOperationProxy;

void bnet_AsyncOperationProxy_ctor(AsyncOperationProxy* target, AsyncOperationProxy& source);
void bnet_impl_Observer_Release(AsyncOperationProxy* proxy);

namespace _impl {
template <class T>
class StdAllocator;
template <class T, int Capacity, bool CanGrow, class Allocator>
class FixedVector;

namespace _detail {
// src: reasoned ownership of the fixed string character range
template <class T>
class StringStorage {
protected:
    StringStorage() : first(nullptr), last(nullptr), limit(nullptr) {}

    ~StringStorage()
    {
        if (first) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

    T* first;
    T* last;
    T* limit;
};

// src: PC_PDB_2019 0x1425bc390
template <class T, int BlockSize, bool CanGrow, bool NullTerminate, class Allocator>
class FixedString : private StringStorage<T> {
public:
    explicit FixedString(const T* text) : allocation(nullptr)
    {
        inlineBuffer[0] = 0;
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        this->last = this->first;
        Append(text, bnet_impl_StringUtil_CodePointLength_char(text));
    }

private:
    void Append(const T* text, size_t length);

    T* allocation;
    T inlineBuffer[BlockSize];
};
}

typedef _detail::FixedString<char, 32, true, true, StdAllocator<char>> LegalDocumentFilter;

// src: reasoned temporary owner for a filter constructed in place
class LegalDocumentFilterStorage {
public:
    explicit LegalDocumentFilterStorage(const char* text) : filter(text) {}
    operator const LegalDocumentFilter&() const { return filter; }

private:
    LegalDocumentFilter filter;
};
}

// src: RTTI
template <class T>
class UniquePtr {
public:
    UniquePtr() : object(nullptr), destroy(nullptr) {}

    ~UniquePtr()
    {
        if (destroy)
            destroy(object);
        object = nullptr;
    }

private:
    T* object;
    void (*destroy)(T*);
};

typedef UniquePtr<_impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument>>>
    LegalDocuments;

// src: reasoned layout for the two inline HTTP text fields
struct HttpText {
    HttpText() : length(0) { text[0] = '\0'; }

    size_t capacity;
    size_t length;
    char text[512];
};

// src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : response(nullptr), error(static_cast<BNetError>(-1)), status(-1) {}

private:
    const char* response;
    BNetError error;
    int status;
    HttpText headers;
    HttpText body;
};

// src: RTTI
class BaseCallback {
public:
    BaseCallback() : requestId(UINT64_MAX), ready(false) {}
    virtual ~BaseCallback() {}
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;

protected:
    uint64_t requestId;
    bool ready;
};

// src: RTTI
template <class Data, class Response>
class Callback : public BaseCallback {
public:
    Callback() {}
    virtual ~Callback() {}
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback> Clone() const = 0;
    virtual UniquePtr<Callback> MakePtr() = 0;

private:
    Data data;
    Response response;
};

// src: RTTI
template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    typedef void (Owner::*Handler)(uint64_t, LegalDocuments&&, BNetError, const HttpResponseInfo&);

    CallbackBind(Owner* owner, Handler handler) : owner(owner), handler(handler) {}
    virtual void Call();
    virtual UniquePtr<CallbackType> Clone() const;
    virtual UniquePtr<CallbackType> MakePtr();

private:
    Owner* owner;
    Handler handler;
};

typedef Callback<LegalDocuments, HttpResponseInfo> LegalDocumentsCallback;
void bnet_Legal_ListLegalDocuments_DocumentFormat(AsyncOperationProxy* proxy, unsigned country,
                   const _impl::LegalDocumentFilter& filter, unsigned language,
                   bool downloadContent, const LegalDocumentsCallback& callback);

// src: PC_PDB_2019 0x1425917c0
class AsyncOperationProxy {
public:
    AsyncOperationProxy(bool downloadContent, const char* country, const char* language,
                        const LegalDocumentsCallback& callback,
                        const _impl::LegalDocumentFilter& filter)
    {
        bnet_Legal_ListLegalDocuments_DocumentFormat(this, bnet_LanguageStringToEnum(country), filter,
                      bnet_CountryStringToEnum(language), downloadContent, callback);
    }

    AsyncOperationProxy(AsyncOperationProxy&& other) { bnet_AsyncOperationProxy_ctor(this, other); }
    ~AsyncOperationProxy() { bnet_impl_Observer_Release(this); }

    uint64_t GetRequestID() const { return requestId; }

private:
    void* observable;
    void* observer;
    void* subscription;
    uint64_t requestId;
};
}

namespace BSPlatform {
enum BNetResult : int;
class BSLegalDocument;
class BSAsyncRequestBase;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)>
    LegalDocumentsCallback;

// src: PC_PDB_2019 0x142576fb0
class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

private:
    friend class BSBNetAccountManager;

    bool AddRequest(uint64_t requestId, BSAsyncRequestBase* request);

    // src: reasoned partial layout of the platform state and locale fields
    bool initialized;
    bool suspended;
    bool online;
    unsigned productId;
    void* platformState;
    void* accountManager;
    void* sessionManager;
    void* modsManager;
    void* creationClubManager;
    void* loggingManager;
    void* requestMap;
    void* requestsToCancel;
    void* requestsToComplete;
    void* eventQueue;
    void* taskQueue;
    void* platformConfiguration;
    void* titleConfiguration;
    void* languageConfiguration;
    BSFixedString languageCode;
    BSFixedString defaultLanguageCode;
    BSFixedString countryCode;
};

// src: PC_PDB_2019 0x1425c31e0
class BSBNetLogger {
public:
    static void SubmitRequestForLogging(uint64_t requestId, const char* name);
};

// src: PC_PDB_2019 0x14258fb70
class BSAsyncRequestBase {
public:
    explicit BSAsyncRequestBase(bnet::AsyncOperationProxy&& proxy)
        : operation(std::move(proxy)), startTime(0), progress(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::system_clock::now().time_since_epoch())
                        .count();
    }

    virtual ~BSAsyncRequestBase();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

    static void operator delete(void* block)
    {
        MemoryManager::GetSingleton()->Deallocate(block, false);
    }

private:
    bnet::AsyncOperationProxy operation;
    int64_t startTime;
    BSFixedString name;
    unsigned progress;
};

typedef std::_Func_class<void, BNetResult, uint64_t,
                         const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&,
                         std::_Nil, std::_Nil, std::_Nil, std::_Nil>
    LegalDocumentsCallbackBase;

void std_Func_class_Resetm_BSLegalDocument(LegalDocumentsCallbackBase* destination, LegalDocumentsCallback&& source);

// src: RTTI
template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& operation, Callback&& callback)
        : BSAsyncRequestBase(std::move(operation)), callbackStorage(std::move(callback))
    {}

    virtual ~BSAsyncRequest();

private:
    // src: reasoned storage for the callback moved by the request's callable implementation
    class CallbackStorage : private LegalDocumentsCallbackBase {
    public:
        explicit CallbackStorage(Callback&& callback)
        {
            std_Func_class_Resetm_BSLegalDocument(this, std::move(callback));
        }
    };

    CallbackStorage callbackStorage;
};

// src: PC_PDB_2019 0x1425b57b0
class BSBNetAccountManager {
public:
    uint64_t GetLegalDocumentsListAsync(bool abDownloadContent, LegalDocumentsCallback aCallback);

private:
    void OnListLegalDocuments(uint64_t requestId, bnet::LegalDocuments&& documents,
                              bnet::BNetError error, const bnet::HttpResponseInfo& response);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

// src: PC_PDB_2019 0x1425b57b0
uint64_t BSBNetAccountManager::GetLegalDocumentsListAsync(bool abDownloadContent,
                                                         LegalDocumentsCallback aCallback)
{
    uint64_t requestId = UINT64_MAX;
    if (pParent && pParent->online) {
        bnet::AsyncOperationProxy asyncProxy(
            abDownloadContent,
            pParent->countryCode.c_str(),
            pParent->languageCode.c_str(),
            bnet::CallbackBind<bnet::LegalDocumentsCallback, BSBNetAccountManager>(
                this, &BSBNetAccountManager::OnListLegalDocuments),
            bnet::_impl::LegalDocumentFilterStorage(str_TXT));
        requestId = asyncProxy.GetRequestID();
        if (requestId != UINT64_MAX) {
            BSAsyncRequestBase* request = new BSAsyncRequest<LegalDocumentsCallback>(
                std::move(asyncProxy), std::move(aCallback));
            pParent->AddRequest(requestId, request);
            BSBNetLogger::SubmitRequestForLogging(requestId, "bnet::Legal::ListLegalDocuments");
        }
    }
    return requestId;
}
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_GetLegalDocumentsListAsync

// @f4 0x1425b5f80  bsplatform/BSBNetAccountManager.cpp:1786
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_AcceptLegalDocumentAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_bool[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Legal_AcceptLegalDocument[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnAcceptLegalDocument();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bool; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Func kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Func&& SetVtbl(Func&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Func&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Manager {
    void* pPlatform;
    uint64_t pad08;
    void* pSession;
    uint64_t SubmitAsync(uint32_t auiVal, Func aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Legal_AcceptLegalDocument(void* session, uint32_t auiVal, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x1425b5f80
uint64_t Manager::SubmitAsync(uint32_t aiDocumentId, Func aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false)) {
        AsyncOp asyncProxy = bnet_Legal_AcceptLegalDocument(pSession, aiDocumentId, CallbackBind(this, BSPlatform_BSBNetAccountManager_OnAcceptLegalDocument));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Legal_AcceptLegalDocument);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_AcceptLegalDocumentAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b62a0  bsplatform/BSBNetAccountManager.cpp:1889
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSBNetAccountManager_GetEntitlementsListAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSEntitlement[];
extern const char str_bnet_Entitlements_List[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnListEntitlements();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSEntitlement; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Entitlements_List(void* sess, int32_t env, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t GetEntitlementsListAsync(Fn_t aCallback);
};

// Submits GetEntitlementsListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b62a0
uint64_t BSBNetAccountManager::GetEntitlementsListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false)) {
        AsyncOp asyncProxy = bnet_Entitlements_List(pSession, iEnv, CallbackBind_t(this, (void(*)())BSPlatform_BSBNetAccountManager_OnListEntitlements));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Entitlements_List);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_GetEntitlementsListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b64d0  bsplatform/BSBNetAccountManager.cpp:1976
bool BSPlatform_BSBNetAccountManager_IsValidUsernameCharacters(void* unused, const unsigned char* s)
{
    if (s && *s)
    {
        do
        {
            unsigned char c = *s;
            if ((unsigned char)(c - '0') <= 9)
                s += 1;
            else if ((unsigned char)(c - 'A') <= 25)
                s += 1;
            else if ((unsigned char)(c - 'a') <= 25)
                s += 1;
            else if (c == '+' || c == '-' || c == '.' || c == '_')
                s += 1;
            else if (c == 0xc3)
            {
                unsigned char d = s[1];
                if ((unsigned char)(d + 0x80) > 0x3f || d == 0xb7)
                    return false;
                s += 2;
            }
            else if (c == 0xc5)
            {
                unsigned char d = s[1];
                if (d != 0x92 && d != 0x93 && d != 0xa0 && d != 0xa1 && d != 0xb8 && d != 0xbd && d != 0xbe)
                    return false;
                s += 2;
            }
            else
                return false;
        } while (*s);
        return true;
    }
    return false;
}

// @f4 0x1425b6570  bsplatform/BSBNetAccountManager.cpp:2061
namespace ns_BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters {
// Checks that a non-empty UTF-8 string only holds visible ASCII characters (no spaces), Latin-1 letters encoded as
// C3 xx, or the Latin Extended-A letters OE/oe, S/s with caron, Y with diaeresis and Z/z with caron (C5 92, 93, A0,
// A1, B8, BD, BE).

struct BSBNetAccountManager
{
	bool BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters(const char* a_text);
};

bool BSBNetAccountManager::BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters(const char* apPassword)
{
	if (!apPassword || !*apPassword)
		return false;

	while (*apPassword) {
		uint8_t c = (uint8_t)*apPassword;
		if ((uint8_t)(c - 0x21) <= 0x5D) {
			++apPassword;
		} else if (c == 0xC3) {
			if ((uint8_t)(apPassword[1] + 0x80) > 0x3F)
				return false;
			apPassword += 2;
		} else if (c == 0xC5) {
			uint8_t next = (uint8_t)apPassword[1];
			if (next != 0x92 && next != 0x93 && next != 0xA0 && next != 0xA1 && next != 0xB8 && next != 0xBD &&
			    next != 0xBE)
				return false;
			apPassword += 2;
		} else {
			return false;
		}
	}
	return true;
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_IsValidPasswordCharacters

// @f4 0x1425b65d0  bsplatform/BSBNetAccountManager.cpp:373
namespace ns_BSPlatform_BSBNetAccountManager_OnAuthenticate {
// src: PC_PDB_2019 0x1425b65d0

namespace bnet {
enum BNetError : __int64 {};

class User;

template <typename T>
class UniquePtr {
public:
    UniquePtr& operator=(UniquePtr&& other);

    void reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

class AccountResult {
public:
    UniquePtr<User> user;
};

class AccountAuthenticationStatus {
public:
    unsigned char m_systems[3000];
};
} // namespace bnet

extern "C" const char* bnet_User_GetId(bnet::User*);

namespace BSPlatform {

enum BNetResult {};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
};

template <typename T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    unsigned char pad08[0x38];
    T callback;
};

class BSBizIntEventManager {
public:
    void HandleBNetLogin(const char* userName);
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::AccountAuthenticationStatus& arAuthenticationStatus);
};

class BSBethesdaPlatform {
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    friend class BSBNetAccountManager;

public:
    unsigned __int64 RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
    bool DeleteRequest(unsigned __int64 aOperationId);

    unsigned char pad00[0xc0];
    BSBizIntEventManager eventManager;
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetAccountManager {
public:
    void OnAuthenticate(
        unsigned __int64 aOperationId,
        bnet::UniquePtr<bnet::AccountResult>&& aspResult,
        bnet::BNetError aeErrorCode,
        const bnet::AccountAuthenticationStatus& arAuthenticationStatus);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

void BSBNetAccountManager::OnAuthenticate(
    unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::AccountResult>&& aspResult,
    bnet::BNetError aeErrorCode,
    const bnet::AccountAuthenticationStatus& arAuthenticationStatus)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arAuthenticationStatus);
    upUser.reset();

    BSAsyncRequestBase* req = pParent->GetRequest(aOperationId);
    if (!req) {
        return;
    }

    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> > AuthRequest;
    AuthRequest* authReq = dynamic_cast<AuthRequest*>(req);
    if (authReq) {
        BNetResult result = GetBNetResult(aeErrorCode);
        if (aspResult.m_ptr && aspResult.m_ptr->user.m_ptr) {
            upUser = static_cast<bnet::UniquePtr<bnet::User>&&>(aspResult.m_ptr->user);
        }
        if (upUser.m_ptr) {
            pParent->RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)>());
            const char* userName = bnet_User_GetId(upUser.m_ptr);
            pParent->eventManager.HandleBNetLogin(userName);
        }
        if (authReq->callback) {
            authReq->callback(result, aOperationId);
        }
    }

    pParent->DeleteRequest(aOperationId);
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnAuthenticate

// @f4 0x1425b6730  bsplatform/BSBNetAccountManager.cpp:561
namespace ns_BSPlatform_BSBNetAccountManager_OnGetFirstPartyEmailAndCountryCode {
namespace bnet
{
    enum BNetError : unsigned __int64   // 64-bit: the game passes the full register on
    {
    };

    enum Country
    {
    };

    namespace _impl
    {
        template <class T> class StdAllocator;

        // Heap block of a FixedString (laid out like std::vector<char>); this layout is the <N, true, B> form (N + 32 bytes).
        struct HeapText
        {
            char* pFirst;
            char* pLast;
            char* pEnd;
        };

        template <int N, bool B1, bool B2, class A>
        class FixedString
        {
        public:
            const char* c_str() const { return kHeap.pEnd != kHeap.pFirst ? kHeap.pFirst : aStorage; }

            HeapText kHeap;
            unsigned __int64 uiSize;
            char aStorage[N];   // inline text, used while no heap block is held
        };
    }

    template <class T, bool B>
    class Optional
    {
    public:
        ~Optional() { m_hasData = false; }   // clears the flag (the game keeps an unwind state for the returned copy)

        T m_data;          // guessed name
        bool m_hasData;    // guessed name
    };

    typedef _impl::FixedString<32, true, true, _impl::StdAllocator<char> > ExternalString;   // capacity from GetCountry offsets; flags guessed (heap form)

    // Layout from GetCountry (0x1425c0ad0): the country Optional sits at 0x100 right after the email text.
    // The fields before 0xc0 are unknown; three strings of the same capacity fill them (guess).
    class ExternalAccountInfo
    {
    public:
        Optional<Country, true> GetCountry() const;

        ExternalString m_unknown00;   // meaning unknown
        ExternalString m_unknown40;   // meaning unknown
        ExternalString m_unknown80;   // meaning unknown
        ExternalString m_email;       // guessed name
        Optional<Country, true> m_country;   // guessed name
    };

    template <class T>
    class UniquePtr
    {
    public:
        T* operator->() const { return m_ptr; }
        operator bool() const { return m_ptr != 0; }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    class HttpResponseInfo;

    class User;
}

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_RESULT_OK = 0
    };

    BNetResult GetBNetResult(bnet::BNetError aeError);

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        // From the destructor (0x142593e80): a bnet Observer starts at 0x08 and a BSFixedString sits at 0x30.
        unsigned __int64 uiUnknown08;   // meaning unknown
        unsigned __int64 uiUnknown10;   // meaning unknown
        unsigned __int64 uiUnknown18;   // meaning unknown
        unsigned __int64 uiUnknown20;   // meaning unknown
        unsigned __int64 uiUnknown28;   // meaning unknown
        unsigned __int64 uiUnknown30;   // meaning unknown
        unsigned __int64 uiUnknown38;   // meaning unknown
    };

    // src: RTTI BSAsyncRequest<std::function<...> >
    template <class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback kCallback;   // guessed name
    };

    class BSBNetAccountManager;

    class BSBethesdaPlatform
    {
    public:
        bool DeleteRequest(unsigned __int64 auiRequestId);

    private:
        friend class BSBNetAccountManager;
        BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
    };

    class BSBNetLogger
    {
    public:
        static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo& arHttpResponseInfo);
    };

    class BSBNetAccountManager
    {
    private:
        void OnGetFirstPartyEmailAndCountryCode(unsigned __int64 aOperationId,
                                                bnet::UniquePtr<bnet::ExternalAccountInfo>&& aupResult,
                                                bnet::BNetError aeErrorCode,
                                                const bnet::HttpResponseInfo& arHttpResponseInfo);

        BSBethesdaPlatform* pParent;
    };
}

const char* bnet_CountryEnumToString(bnet::Country aeCountry);   // country code text (not bound in the symbol map)

namespace BSPlatform
{
    typedef std::function<void (BNetResult, unsigned __int64, const char*, const char*)> EmailAndCountryCallback;

    // src: PC_PDB_2019 0x1425b6730
    void BSBNetAccountManager::OnGetFirstPartyEmailAndCountryCode(unsigned __int64 aOperationId,
                                                                  bnet::UniquePtr<bnet::ExternalAccountInfo>&& aupResult,
                                                                  bnet::BNetError aeErrorCode,
                                                                  const bnet::HttpResponseInfo& arHttpResponseInfo)
    {
        BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
        BSAsyncRequestBase* pRequestBase = pParent->GetRequest(aOperationId);
        if (pRequestBase) {
            BSAsyncRequest<EmailAndCountryCallback>* pRequest =
                dynamic_cast<BSAsyncRequest<EmailAndCountryCallback>*>(pRequestBase);
            if (pRequest) {
                BNetResult eResult = GetBNetResult(aeErrorCode);
                const char* pEmail = "";
                const char* pCountryCode = "";
                if (eResult == BNET_RESULT_OK && aupResult) {
                    pEmail = aupResult->m_email.c_str();
                    bnet::Optional<bnet::Country, true> country = aupResult->GetCountry();
                    if (country.m_hasData)
                        pCountryCode = bnet_CountryEnumToString(country.m_data);
                }
                if (pRequest->kCallback)
                    pRequest->kCallback(eResult, aOperationId, pEmail, pCountryCode);
            }
            pParent->DeleteRequest(aOperationId);
        }
    }
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnGetFirstPartyEmailAndCountryCode

// @f4 0x1425b6890  bsplatform/BSBNetAccountManager.cpp:674
namespace ns_BSPlatform_BSBNetAccountManager_OnQuickCreate {
namespace bnet
{
class AccountAuthenticationStatus;
class AccountResult;
class User;

// src: PC_PDB_2019 0x1425b6890
enum BNetError : __int64
{
    kBNetErrorNone = 0
};

template <class T>
class UniquePtr
{
public:
    void reset(T* p = nullptr)
    {
        if (m_deleter != nullptr)
            m_deleter(m_ptr);
        m_ptr = p;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

// src: PC_PDB_2019 0x1425b6890
class AccountResult
{
public:
    UniquePtr<User> m_user;
};
}

namespace BSPlatform
{
// src: PC_PDB_2019 0x1425b6890
enum BNetResult
{
    kBNetResultNone = 0
};

// src: PC_PDB_2019 0x1425b6890
class BSBNetAccountManager
{
public:
    void OnQuickCreate(unsigned __int64 aOperationId,
                       bnet::UniquePtr<bnet::AccountResult>&& aspResult,
                       bnet::BNetError aeErrorCode,
                       const bnet::AccountAuthenticationStatus& arAuthenticationStatus);

    void* pParent;                // BSBethesdaPlatform*
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};
}

extern unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern unsigned char BSPlatform_BSAsyncRequest[];

__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
void BSPlatform_BSBNetLogger_SubmitResponseForLogging_AccountAuthenticationStatus(unsigned __int64, bnet::BNetError, const bnet::AccountAuthenticationStatus&);
__int64 BSPlatform_BSBethesdaPlatform_GetRequest(void*, unsigned __int64);
int BSPlatform_GetBNetResult(bnet::BNetError);
void bnet_UniquePtr_bnet_User_operator_assign(bnet::UniquePtr<bnet::User>*, const bnet::UniquePtr<bnet::User>*);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(void*, unsigned __int64);

// Request object that carries the quick-create completion callback.
struct QuickCreateRequest
{
    unsigned char m_requestBase[0x40];
    std::function<void(BSPlatform::BNetResult, unsigned __int64)> m_callback;
};

// src: PC_PDB_2019 0x1425b6890
void BSPlatform::BSBNetAccountManager::OnQuickCreate(unsigned __int64 aOperationId,
                                                     bnet::UniquePtr<bnet::AccountResult>&& aspResult,
                                                     bnet::BNetError aeErrorCode,
                                                     const bnet::AccountAuthenticationStatus& arAuthenticationStatus)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_AccountAuthenticationStatus(aOperationId, aeErrorCode, arAuthenticationStatus);

    upUser.reset();

    void* pRequest = (void*)BSPlatform_BSBethesdaPlatform_GetRequest(pParent, aOperationId);
    if (pRequest != nullptr)
    {
        QuickCreateRequest* pQuickCreate = (QuickCreateRequest*)RTDynamicCast(
            (__int64)pRequest, 0, (__int64)BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor, (__int64)BSPlatform_BSAsyncRequest, 0);
        if (pQuickCreate != nullptr)
        {
            BSPlatform::BNetResult eResult = (BSPlatform::BNetResult)BSPlatform_GetBNetResult(aeErrorCode);

            bnet::AccountResult* pAccountResult = aspResult.m_ptr;
            if (pAccountResult != nullptr && pAccountResult->m_user.m_ptr != nullptr)
                bnet_UniquePtr_bnet_User_operator_assign(&upUser, &pAccountResult->m_user);

            if (pQuickCreate->m_callback)
                pQuickCreate->m_callback(eResult, aOperationId);
        }

        BSPlatform_BSBethesdaPlatform_DeleteRequest(pParent, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnQuickCreate

// @f4 0x1425b6990  bsplatform/BSBNetAccountManager.cpp:783
namespace ns_BSPlatform_BSBNetAccountManager_OnIsAccountLinkable {
// src: PC_PDB_2019 0x1425b6990

namespace bnet {
enum BNetError : __int64 { kBNetErrorNone };
class HttpResponseInfo;
}

namespace BSPlatform {

enum BNetResult { kBNetResultNone };

class BSAsyncRequestBase
{
public:
	virtual ~BSAsyncRequestBase();
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
	unsigned __int64 unk08;
	unsigned __int64 unk10;
	unsigned __int64 unk18;
	unsigned __int64 unk20;
	unsigned __int64 unk28;
	unsigned __int64 unk30;
	unsigned __int64 unk38;
	Callback callback;  // 40
};

class BSBNetLogger
{
public:
	static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
	bool DeleteRequest(unsigned __int64 aOperationId);

private:
	friend class BSBNetAccountManager;
	BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
};

class BSBNetAccountManager
{
public:
	void OnIsAccountLinkable(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

	BSBethesdaPlatform* pParent;  // 00
};

void BSBNetAccountManager::OnIsAccountLinkable(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
	BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
	BSAsyncRequestBase* request = pParent->GetRequest(aOperationId);
	if (request) {
		typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> > Request;
		Request* typed = dynamic_cast<Request*>(request);
		if (typed) {
			BNetResult result;
			if (!aeErrorCode)
				result = static_cast<BNetResult>(abResult ? 0x71 : 0x72);
			else
				result = GetBNetResult(aeErrorCode);
			if (typed->callback)
				typed->callback(result, aOperationId);
		}
		pParent->DeleteRequest(aOperationId);
	}
}

}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnIsAccountLinkable

// @f4 0x1425b6a70  bsplatform/BSBNetAccountManager.cpp:1010
namespace ns_BSPlatform_BSBNetAccountManager_OnLinkAccount {
struct BSAsyncRequestBase
{
    virtual void vf0();
    virtual void vf1();
};

struct LinkingRequest : BSAsyncRequestBase
{
    char pad[0x38];
    std::function<void(int, uint64_t)> callback;
};

struct BSBNetAccountManager
{
    void* pParent;
    int iEntitlementsProductId;
    uint8_t padc[0x4];
    void* upUser_m_ptr;
    void OnLinkAccount(uint64_t aOperationId, void* aspResult, uint64_t aeErrorCode, void* arHttpResponseInfo);
};

struct CallbackArg
{
    void* pad[3];
    void* impl;
};

extern unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern unsigned char BSPlatform_BSAsyncRequest[];

extern "C" void* __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);
void BSPlatform_BSBethesdaPlatform_RefreshFirstPartyEntitlementsAsync(void*, void*);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(void*, uint64_t);
void* BSPlatform_BSBethesdaPlatform_GetRequest(void*, uint64_t);
int BSPlatform_GetBNetResult(void*);
void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(uint64_t, void*, void*);

void BSBNetAccountManager::OnLinkAccount(uint64_t aOperationId, void* aspResult, uint64_t aeErrorCode, void* arHttpResponseInfo)
{
    CallbackArg callbackArg;

    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, (void*)(uintptr_t)aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* request = (BSAsyncRequestBase*)BSPlatform_BSBethesdaPlatform_GetRequest(pParent, aOperationId);
    if (request != 0)
    {
        LinkingRequest* linking = (LinkingRequest*)__RTDynamicCast(request, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor, BSPlatform_BSAsyncRequest, 0);
        if (linking != 0)
        {
            int result = BSPlatform_GetBNetResult((void*)(uintptr_t)aeErrorCode);
            if (upUser_m_ptr != 0)
            {
                callbackArg.impl = 0;
                BSPlatform_BSBethesdaPlatform_RefreshFirstPartyEntitlementsAsync(pParent, &callbackArg);
            }
            if (linking->callback)
                linking->callback(result, aOperationId);
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(pParent, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnLinkAccount

// @f4 0x1425b6b60  bsplatform/BSBNetAccountManager.cpp:1227
namespace ns_BSPlatform_BSBNetAccountManager_OnUnlinkAccount {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequestBase();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct LocalBSAsyncRequest : LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequest();
    Callback callback;
};

typedef LocalBSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned long long id, void* response, void* extra);
extern "C" LocalBSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct BSBNetAccountManager
{
    void* pParent;
    void OnUnlinkAccount(unsigned long long a_id, void* a_unused, void* a_response, void* a_extra);
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSBNetAccountManager::OnUnlinkAccount(unsigned long long aOperationId, void* aVoid,
                 void* aeErrorCode, void* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    LocalBSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(pParent, aOperationId);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(aeErrorCode);
            if (request->callback) {
                request->callback(result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(pParent, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnUnlinkAccount

// @f4 0x1425b6c30  bsplatform/BSBNetAccountManager.cpp:1333
namespace ns_BSPlatform_BSBNetAccountManager_OnVerifyLink {
namespace BSPlatform
{
    enum BNetResult
    {
        kSuccess = 0
    };

    // src: RTTI
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        uint8_t unk08[0x38];
    };

    // src: RTTI
    template <class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback callback;
    };
}

typedef BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned __int64)> > ResultRequest;

struct BNetError;

struct BSBethesdaPlatform
{
    BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(unsigned __int64 requestID);
    void BSPlatform_BSBethesdaPlatform_DeleteRequest(unsigned __int64 requestID);
};

void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned __int64 requestID, BNetError* error, void* response);
BSPlatform::BNetResult BSPlatform_GetBNetResult(BNetError* error);

struct BSBNetAccountManager
{
    BSBethesdaPlatform* manager;

    void BSPlatform_BSBNetAccountManager_OnVerifyLink(unsigned __int64 requestID, bool succeeded, BNetError* error, void* response);
};

void BSBNetAccountManager::BSPlatform_BSBNetAccountManager_OnVerifyLink(unsigned __int64 aOperationId, bool abResult, BNetError* aeErrorCode, void* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSPlatform::BSAsyncRequestBase* base = manager->BSPlatform_BSBethesdaPlatform_GetRequest(aOperationId);
    if (!base)
        return;
    ResultRequest* request = dynamic_cast<ResultRequest*>(base);
    if (request)
    {
        BSPlatform::BNetResult result;
        if (!aeErrorCode)
            result = abResult ? BSPlatform::kSuccess : static_cast<BSPlatform::BNetResult>(0x6B);
        else
            result = BSPlatform_GetBNetResult(aeErrorCode);
        if (request->callback)
            request->callback(result, aOperationId);
    }
    manager->BSPlatform_BSBethesdaPlatform_DeleteRequest(aOperationId);
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnVerifyLink

// @f4 0x1425b6d20  bsplatform/BSBNetAccountManager.cpp:1441
namespace ns_BSPlatform_BSBNetAccountManager_OnAddFingerprint {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequestBase();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct LocalBSAsyncRequest : LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequest();
    Callback callback;
};

typedef LocalBSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned long long id, void* response, void* extra);
extern "C" LocalBSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct BSBNetAccountManager
{
    void* pParent;
    void OnAddFingerprint(unsigned long long a_id, void* a_unused, void* a_response, void* a_extra);
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSBNetAccountManager::OnAddFingerprint(unsigned long long aOperationId, void* aVoid,
                 void* aeErrorCode, void* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    LocalBSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(pParent, aOperationId);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(aeErrorCode);
            if (request->callback) {
                request->callback(result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(pParent, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSBNetAccountManager_OnAddFingerprint
