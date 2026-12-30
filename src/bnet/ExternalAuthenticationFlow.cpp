// Functions of bnet/ExternalAuthenticationFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142658ff0
#pragma push_macro("externalFlowObserverTable")
namespace ns_bnet_ExternalAuthenticationFlow_ctor {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
// The flow's third vtable, stored at +0x120 by the constructor (bound to the game's data by its address).
#define externalFlowObserverTable bnet_ExternalAuthenticationFlow_vftable
extern char externalFlowObserverTable[];

// No PDB for this function: every type below is a private stand-in whose layout is read off the listing (offsets, sizes
// and vtable slots it touches); names follow the symbol map. Class names ending in _FUN_<address> bind that
// constructor to the game's address.
namespace bnet {
class Session;
struct SessionInfo {
    char sessionState[0x1f8];
    char applicationId[0x390];
    bool hasBeamAuth;  // +0x588, tested before the Beam request
    const char *GetApplicationId() const { return applicationId; }
};
extern SessionInfo *bnet_GlobalInfo_GetProduct(Session *);
extern unsigned bnet_GlobalInfo_GetLanguage(Session *);
struct Credentials {
    virtual bool Supports(unsigned method) const = 0;
};
struct CollectionState {
    virtual ~CollectionState();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(uint64_t);
    virtual size_t Count() const;
};
struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(uint64_t);
    virtual void Cancel();
    virtual void Finish();
    virtual CollectionState *GetCollectionState();
    void Fail(uint64_t error) { SetError(error); }
    CollectionState *GetJobs() { return GetCollectionState(); }
    char jobState[16];
};
struct IJobCollection {
    virtual ~IJobCollection();
    char collectionHeader[0x18];
    size_t pending;
    char collectionState[0xe0];
};
// The shared base constructor of every authentication flow; the class name carries the constructor's address.
class bnet_AuthenticationFlow_ctor_ : public Job, public IJobCollection {
public:
    bnet_AuthenticationFlow_ctor_(Session *, Credentials *, unsigned, void *, void *, void *);
    ~bnet_AuthenticationFlow_ctor_();
    const void *observerMethods;
    char observerState[0x58];
};
struct ExternalAuthInfo {
    virtual ~ExternalAuthInfo();
    unsigned provider;
    char *begin, *end, *capacityEnd;
    size_t length;
    char inlineText[1024];
};
struct SteamExternalAuthInfo : ExternalAuthInfo {
    SteamExternalAuthInfo(const SteamExternalAuthInfo &);
};

// Defined before the callbacks that name its member functions so their pointers use the class's own layout size.
class ExternalAuthenticationFlow : public bnet_AuthenticationFlow_ctor_ {
public:
    SteamExternalAuthInfo externalAuthInfo;
    ExternalAuthenticationFlow(Session *, Credentials *, const SteamExternalAuthInfo &, const ExternalAuthInfo &, unsigned, void *,
                               void *, void *);
    virtual ~ExternalAuthenticationFlow();
    void bnet_AuthenticationFlow_OnBeamAuthenticated();
    void OnSessionAuthenticated();
};

class SessionAuthResult {
public:
    void *handle;
    char storage[0xa20];
};
extern void bnet_SessionAuthResult_dtor(SessionAuthResult *);
class BeamAuthResult;
template <class T> class UniquePtr {
public:
    T *ptr;
    void (*destroy)(T *);
    UniquePtr() : ptr(0), destroy(0) {}
    ~UniquePtr() {
        if (destroy)
            destroy(ptr);
    }
};
struct FixedText {
    size_t length;
    char text[512];
    FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
    int status, code;
    size_t headerCapacity;
    FixedText headers;
    size_t messageCapacity;
    FixedText message;
    HttpResponseInfo() : status(-1), code(-1) {}
};
class AuthCallbackBase {
public:
    virtual ~AuthCallbackBase() {}
};
template <class Result, class Info> class Callback : public AuthCallbackBase {
public:
    virtual ~Callback() {}
    int64_t id;
    bool enabled;
    Result result;
    void *pending;
    Info info;
    Callback() : id(-1), enabled(false), pending(0) {}
};
template <> class Callback<SessionAuthResult, HttpResponseInfo> : public AuthCallbackBase {
public:
    virtual ~Callback() { bnet_SessionAuthResult_dtor(&result); }
    int64_t id;
    bool enabled;
    SessionAuthResult result;
    void *pending;
    HttpResponseInfo info;
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
    typedef void (Flow::*Method)();
    Flow *flow;
    Method method;
    CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionCallback;
// The session callback's bound form is built out of line; the class name carries the constructor's address.
struct BoundSessionCallback_bnet_MakeCallback_SessionAuthResult_ExternalAuthenticationFlow : SessionCallback {
    typedef void (ExternalAuthenticationFlow::*Method)();
    BoundSessionCallback_bnet_MakeCallback_SessionAuthResult_ExternalAuthenticationFlow(ExternalAuthenticationFlow *, Method);
    ExternalAuthenticationFlow *flow;
    Method method;
};
typedef CallbackBind<Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo>, ExternalAuthenticationFlow> BeamCallback;

struct OptionalLanguage {
    unsigned language;
    bool present;
    OptionalLanguage(unsigned value) {
        present = true;
        language = value;
    }
    OptionalLanguage(const OptionalLanguage &rhs) : present(rhs.present) {
        if (present)
            language = rhs.language;
    }
    ~OptionalLanguage() { present = false; }
};
// The request constructors are bound by the address in the class name.
class bnet_BeamExternalAuthenticationRequest_ctor_ {
public:
    bnet_BeamExternalAuthenticationRequest_ctor_(const Session *, const ExternalAuthInfo &, unsigned, const AuthCallbackBase &);
    char requestStorage[0x22668];
    static void *operator new(size_t, void *storage) { return storage; }
};
class bnet_SessionExternalAuthRequest_ctor_ {
public:
    bnet_SessionExternalAuthRequest_ctor_(const Session *, const ExternalAuthInfo &, const char *, unsigned, OptionalLanguage,
                                             const AuthCallbackBase &);
    char requestStorage[0x22670];
    static void *operator new(size_t, void *storage) { return storage; }
};
struct OwnedRequest {
    void *job;
    void (*destroy)(void *);
    ~OwnedRequest() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

struct OwnedJob {
    void *job;
    void (*destroy)(void *);
    ~OwnedJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};
struct JobOptions {
    void *context;
    JobOptions() : context(0) {}
};
struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport {
    JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(OwnedJob &&);
    void *job;
    void (*destroy)(void *);
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_BeamExternalAuthenticationRequest_ctor_ *);
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_SessionExternalAuthRequest_ctor_ *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern void bnet_detail_Composite_Push(IJobCollection *, const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport &);

typedef bnet_BeamExternalAuthenticationRequest_ctor_ BeamRequest;
typedef bnet_SessionExternalAuthRequest_ctor_ SessionRequest;
typedef BoundSessionCallback_bnet_MakeCallback_SessionAuthResult_ExternalAuthenticationFlow BoundSessionCallback;
typedef JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport JobHandle;

// Q14: request factories (inline, nothing is emitted for them, no game function sits behind them). The listing builds the
// callback temporary and evaluates every argument before the request storage is allocated; a plain placement new in the
// constructor allocates first, so the factory shape is what reproduces that order.
static inline SessionRequest *makeSessionRequest(Session *const &session, const ExternalAuthInfo &info,
                                                 const char *const &applicationId, const unsigned &provider,
                                                 const unsigned &language, const BoundSessionCallback &callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(SessionRequest))) SessionRequest(session, info, applicationId, provider, language, callback);
}

static inline BeamRequest *makeBeamRequest(Session *const &session, const ExternalAuthInfo &info, const unsigned &provider,
                                           const BeamCallback &callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(BeamRequest))) BeamRequest(session, info, provider, callback);
}

// src: RTTI bnet::ExternalAuthenticationFlow
ExternalAuthenticationFlow::ExternalAuthenticationFlow(Session *session, Credentials *credentials, const SteamExternalAuthInfo &info,
                                                       const ExternalAuthInfo &sessionInfo, unsigned provider, void *observer,
                                                       void *context, void *completion)
    : bnet_AuthenticationFlow_ctor_(session, credentials, provider, observer, context, completion),
      // Q14: the table is stored before the info copy, as in the listing.
      externalAuthInfo((observerMethods = externalFlowObserverTable, info)) {
    if (credentials->Supports(1) && bnet_GlobalInfo_GetProduct(session)->hasBeamAuth) {
        bnet_detail_Composite_Push(this, JobHandle(bnet_TransportFactory_Create(
            bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(makeBeamRequest(session, info, provider, BeamCallback(this, &ExternalAuthenticationFlow::bnet_AuthenticationFlow_OnBeamAuthenticated))),
            JobOptions())));
    }
    if (credentials->Supports(2)) {
        bnet_detail_Composite_Push(this, JobHandle(bnet_TransportFactory_Create(
            bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(makeSessionRequest(session, sessionInfo, bnet_GlobalInfo_GetProduct(session)->GetApplicationId(), provider,
                                             bnet_GlobalInfo_GetLanguage(session),
                                             BoundSessionCallback(this, &ExternalAuthenticationFlow::OnSessionAuthenticated))),
            JobOptions())));
    }
    CollectionState *current = GetJobs();
    const size_t count = pending;
    if (current->Count() + count == 0)
        Fail(0x1000000000001ULL);
}
}
}   // namespace ns_bnet_ExternalAuthenticationFlow_ctor
#pragma pop_macro("externalFlowObserverTable")

// @f4 0x142659380
namespace ns_bnet_ExternalAuthenticationFlow_ctor_bool {
// Stand-ins for the Bethesda.net SDK types this function uses (not in the shared headers).
extern void* (*bnet_impl_Memory_s_allocator)(unsigned int size);   // SDK alloc

struct CbBase
{
    virtual ~CbBase() {}
};

struct ExternalCredentials;

struct OptionalLanguage
{
    OptionalLanguage(int value) { m_set = true; m_value = value; }
    OptionalLanguage(const OptionalLanguage& other) : m_value(other.m_value), m_set(other.m_set) {}
    int m_value;
    bool m_set;
};

namespace bnet
{
typedef void (*Deleter)(void*);

template <class T>
class UniquePtr
{
public:
    T* m_ptr;            // 00
    Deleter m_deleter;   // 08

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    ~UniquePtr() { if (m_deleter) m_deleter(m_ptr); }
};

class HttpResponseInfo
{
public:
    __int64 m_code;
};

class BeamAuthResult;

class SessionAuthResult
{
public:
    void bnet_SessionAuthResult_dtor();
    ~SessionAuthResult() { bnet_SessionAuthResult_dtor(); }
    __int64 m_unk000, m_unk008, m_unk010, m_unk018, m_unk020, m_unk028, m_unk030, m_unk038;
    __int64 m_unk040, m_unk048, m_unk050, m_unk058, m_unk060, m_unk068, m_unk070, m_unk078;
    __int64 m_unk080, m_unk088, m_unk090, m_unk098, m_unk0a0, m_unk0a8, m_unk0b0, m_unk0b8;
    __int64 m_unk0c0, m_unk0c8, m_unk0d0, m_unk0d8, m_unk0e0, m_unk0e8, m_unk0f0, m_unk0f8;
    __int64 m_unk100, m_unk108, m_unk110, m_unk118, m_unk120, m_unk128, m_unk130, m_unk138;
    __int64 m_unk140, m_unk148, m_unk150, m_unk158, m_unk160, m_unk168, m_unk170, m_unk178;
    __int64 m_unk180, m_unk188, m_unk190, m_unk198, m_unk1a0, m_unk1a8, m_unk1b0, m_unk1b8;
    __int64 m_unk1c0, m_unk1c8, m_unk1d0, m_unk1d8, m_unk1e0, m_unk1e8, m_unk1f0, m_unk1f8;
    __int64 m_unk200, m_unk208, m_unk210, m_unk218, m_unk220, m_unk228, m_unk230, m_unk238;
    __int64 m_unk240, m_unk248, m_unk250, m_unk258, m_unk260, m_unk268, m_unk270, m_unk278;
    __int64 m_unk280, m_unk288, m_unk290, m_unk298, m_unk2a0, m_unk2a8, m_unk2b0, m_unk2b8;
    __int64 m_unk2c0, m_unk2c8, m_unk2d0, m_unk2d8, m_unk2e0, m_unk2e8, m_unk2f0, m_unk2f8;
    __int64 m_unk300, m_unk308, m_unk310, m_unk318, m_unk320, m_unk328, m_unk330, m_unk338;
    __int64 m_unk340, m_unk348, m_unk350, m_unk358, m_unk360, m_unk368, m_unk370, m_unk378;
    __int64 m_unk380, m_unk388, m_unk390, m_unk398, m_unk3a0, m_unk3a8, m_unk3b0, m_unk3b8;
    __int64 m_unk3c0, m_unk3c8, m_unk3d0, m_unk3d8, m_unk3e0, m_unk3e8, m_unk3f0, m_unk3f8;
    __int64 m_unk400, m_unk408, m_unk410, m_unk418, m_unk420, m_unk428, m_unk430, m_unk438;
    __int64 m_unk440, m_unk448, m_unk450, m_unk458, m_unk460, m_unk468, m_unk470, m_unk478;
    __int64 m_unk480, m_unk488, m_unk490, m_unk498, m_unk4a0, m_unk4a8, m_unk4b0, m_unk4b8;
    __int64 m_unk4c0, m_unk4c8, m_unk4d0, m_unk4d8, m_unk4e0, m_unk4e8, m_unk4f0, m_unk4f8;
    __int64 m_unk500, m_unk508, m_unk510, m_unk518, m_unk520, m_unk528, m_unk530, m_unk538;
    __int64 m_unk540, m_unk548, m_unk550, m_unk558, m_unk560, m_unk568, m_unk570, m_unk578;
    __int64 m_unk580, m_unk588, m_unk590, m_unk598, m_unk5a0, m_unk5a8, m_unk5b0, m_unk5b8;
    __int64 m_unk5c0, m_unk5c8, m_unk5d0, m_unk5d8, m_unk5e0, m_unk5e8, m_unk5f0, m_unk5f8;
    __int64 m_unk600, m_unk608, m_unk610, m_unk618, m_unk620, m_unk628, m_unk630, m_unk638;
    __int64 m_unk640, m_unk648, m_unk650, m_unk658, m_unk660, m_unk668, m_unk670, m_unk678;
    __int64 m_unk680, m_unk688, m_unk690, m_unk698, m_unk6a0, m_unk6a8, m_unk6b0, m_unk6b8;
    __int64 m_unk6c0, m_unk6c8, m_unk6d0, m_unk6d8, m_unk6e0, m_unk6e8, m_unk6f0, m_unk6f8;
    __int64 m_unk700, m_unk708, m_unk710, m_unk718, m_unk720, m_unk728, m_unk730, m_unk738;
    __int64 m_unk740, m_unk748, m_unk750, m_unk758, m_unk760, m_unk768, m_unk770, m_unk778;
    __int64 m_unk780, m_unk788, m_unk790, m_unk798, m_unk7a0, m_unk7a8, m_unk7b0, m_unk7b8;
    __int64 m_unk7c0, m_unk7c8, m_unk7d0, m_unk7d8, m_unk7e0, m_unk7e8, m_unk7f0, m_unk7f8;
    __int64 m_unk800, m_unk808, m_unk810, m_unk818, m_unk820, m_unk828, m_unk830, m_unk838;
    __int64 m_unk840, m_unk848, m_unk850, m_unk858, m_unk860, m_unk868, m_unk870, m_unk878;
    __int64 m_unk880, m_unk888, m_unk890, m_unk898, m_unk8a0, m_unk8a8, m_unk8b0, m_unk8b8;
    __int64 m_unk8c0, m_unk8c8, m_unk8d0, m_unk8d8, m_unk8e0, m_unk8e8, m_unk8f0, m_unk8f8;
    __int64 m_unk900, m_unk908, m_unk910, m_unk918, m_unk920, m_unk928, m_unk930, m_unk938;
    __int64 m_unk940, m_unk948, m_unk950, m_unk958, m_unk960, m_unk968, m_unk970, m_unk978;
    __int64 m_unk980, m_unk988, m_unk990, m_unk998, m_unk9a0, m_unk9a8, m_unk9b0, m_unk9b8;
    __int64 m_unk9c0, m_unk9c8, m_unk9d0, m_unk9d8, m_unk9e0, m_unk9e8, m_unk9f0, m_unk9f8;
    __int64 m_unka00, m_unka08, m_unka10, m_unka18, m_unka20, m_unka28;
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

template <class R, class I>
class Callback : public CbBase
{
public:
    typedef R Result;
    Callback() : m_unk08(-1), m_unk10(false), m_unk28(0), m_unk30(-1) {}
    virtual ~Callback() {}
    virtual void Invoke(R& result, I info) = 0;

    __int64 m_unk08;            // 08
    bool m_unk10;               // 10
    R m_result;                 // 18
    __int64 m_unk28;
    __int64 m_unk30;
    __int64 m_unk38;
    ShortText m_text40;
    LongText m_text250;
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

namespace bnet_BeamExternalAuthenticationRequest_ctor
{
class BeamExternalAuthenticationRequest
{
public:
    BeamExternalAuthenticationRequest(void* context, const ExternalCredentials& credentials, int flags, void* callback);
};
}
using bnet_BeamExternalAuthenticationRequest_ctor::BeamExternalAuthenticationRequest;

namespace bnet_SessionExternalAuthRequest_ctor
{
class SessionExternalAuthRequest
{
public:
    SessionExternalAuthRequest(const void* context, const ExternalCredentials& credentials, const char* title, int flags,
                               OptionalLanguage language, const CbBase& callback);
};
}
using bnet_SessionExternalAuthRequest_ctor::SessionExternalAuthRequest;

template <class T, unsigned int Size, class A1, class A2, class A3, class A4, class A5, class A6>
__forceinline T* New(const A1& a1, const A2& a2, const A3& a3, const A4& a4, const A5& a5, const A6& a6)
{
    return new (bnet_impl_Memory_s_allocator(Size)) T(a1, a2, a3, a4, a5, a6);
}

template <class T, unsigned int Size, class A1, class A2, class A3, class C>
__forceinline T* NewWithCallback(A1 a1, const A2& a2, A3 a3, const C& callback)
{
    return new (bnet_impl_Memory_s_allocator(Size)) T(a1, a2, a3, const_cast<C*>(&callback));
}

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
{
class RequestOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    explicit RequestOwner(BeamExternalAuthenticationRequest* ptr);
    explicit RequestOwner(SessionExternalAuthRequest* ptr);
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

struct GlobalInfo
{
    const char* Title() const { return m_title; }
    __int64 m_unk000, m_unk008, m_unk010, m_unk018, m_unk020, m_unk028, m_unk030, m_unk038;
    __int64 m_unk040, m_unk048, m_unk050, m_unk058, m_unk060, m_unk068, m_unk070, m_unk078;
    __int64 m_unk080, m_unk088, m_unk090, m_unk098, m_unk0a0, m_unk0a8, m_unk0b0, m_unk0b8;
    __int64 m_unk0c0, m_unk0c8, m_unk0d0, m_unk0d8, m_unk0e0, m_unk0e8, m_unk0f0, m_unk0f8;
    __int64 m_unk100, m_unk108, m_unk110, m_unk118, m_unk120, m_unk128, m_unk130, m_unk138;
    __int64 m_unk140, m_unk148, m_unk150, m_unk158, m_unk160, m_unk168, m_unk170, m_unk178;
    __int64 m_unk180, m_unk188, m_unk190, m_unk198, m_unk1a0, m_unk1a8, m_unk1b0, m_unk1b8;
    __int64 m_unk1c0, m_unk1c8, m_unk1d0, m_unk1d8, m_unk1e0, m_unk1e8, m_unk1f0;
    char m_title[0x100];       // 1f8
    __int64 m_unk2f8, m_unk300, m_unk308, m_unk310, m_unk318, m_unk320, m_unk328, m_unk330;
    __int64 m_unk338, m_unk340, m_unk348, m_unk350, m_unk358, m_unk360, m_unk368, m_unk370;
    __int64 m_unk378, m_unk380, m_unk388, m_unk390, m_unk398, m_unk3a0, m_unk3a8, m_unk3b0;
    __int64 m_unk3b8, m_unk3c0, m_unk3c8, m_unk3d0, m_unk3d8, m_unk3e0, m_unk3e8, m_unk3f0;
    __int64 m_unk3f8, m_unk400, m_unk408, m_unk410, m_unk418, m_unk420, m_unk428, m_unk430;
    __int64 m_unk438, m_unk440, m_unk448, m_unk450, m_unk458, m_unk460, m_unk468, m_unk470;
    __int64 m_unk478, m_unk480, m_unk488, m_unk490, m_unk498, m_unk4a0, m_unk4a8, m_unk4b0;
    __int64 m_unk4b8, m_unk4c0, m_unk4c8, m_unk4d0, m_unk4d8, m_unk4e0, m_unk4e8, m_unk4f0;
    __int64 m_unk4f8, m_unk500, m_unk508, m_unk510, m_unk518, m_unk520, m_unk528, m_unk530;
    __int64 m_unk538, m_unk540, m_unk548, m_unk550, m_unk558, m_unk560, m_unk568, m_unk570;
    __int64 m_unk578, m_unk580;
    bool m_beamEnabled;        // 588
};

class Context
{
public:
    GlobalInfo* bnet_GlobalInfo_GetProduct();
    int bnet_GlobalInfo_GetLanguage();
};

class Listener
{
public:
    virtual bool IsEnabled(int what) = 0;
};

class JobCounter
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual __int64 Count();
};

class Job
{
public:
    virtual ~Job();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Finish(unsigned __int64 result);
    virtual void V5();
    virtual void V6();
    virtual JobCounter* Jobs();
    __int64 m_unk08;
    __int64 m_unk10;
};

class IJobCollection
{
public:
    virtual void V0();
    void bnet_detail_Composite_Push(RequestPtr request);
    __int64 m_unk20;
    __int64 m_unk28;
    __int64 m_unk30;
    __int64 m_count;   // 38
};

namespace bnet_AuthenticationFlow_ctor
{
class AuthenticationFlow : public Job, public IJobCollection
{
public:
    AuthenticationFlow(Context* context, Listener* listener, int flags, void* a6, void* a7, void* a8);
    virtual ~AuthenticationFlow();
    __int64 m_unk040, m_unk048, m_unk050, m_unk058, m_unk060, m_unk068, m_unk070, m_unk078;
    __int64 m_unk080, m_unk088, m_unk090, m_unk098, m_unk0a0, m_unk0a8, m_unk0b0, m_unk0b8;
    __int64 m_unk0c0, m_unk0c8, m_unk0d0, m_unk0d8, m_unk0e0, m_unk0e8, m_unk0f0, m_unk0f8;
    __int64 m_unk100, m_unk108, m_unk110, m_unk118;
};
}
using bnet_AuthenticationFlow_ctor::AuthenticationFlow;

class AuthenticationFlowHandler
{
public:
    virtual void H0();
};

struct SteamExternalAuthInfo
{
    SteamExternalAuthInfo(const SteamExternalAuthInfo& other);
    ~SteamExternalAuthInfo();
    char m_data[0x430];
};

class ExternalAuthenticationFlow : public AuthenticationFlow, public AuthenticationFlowHandler
{
public:
    ExternalAuthenticationFlow(Context* context, Listener* listener, const SteamExternalAuthInfo& credentials, bool flag, int flags,
                               void* a6, void* a7, void* a8);
    void bnet_AuthenticationFlow_OnBeamAuthenticated(UniquePtr<BeamAuthResult>& result, HttpResponseInfo info);
    void OnSessionAuthenticated(SessionAuthResult& result, HttpResponseInfo info);

    char m_unk128[0x58];
    SteamExternalAuthInfo m_credentials;   // 180
    bool m_flag;                           // 5b0
};

typedef CallbackBind<Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo>, ExternalAuthenticationFlow> BeamCallback;

class SessionCallback : public Callback<SessionAuthResult, HttpResponseInfo>
{
public:
    virtual void Invoke(SessionAuthResult& result, HttpResponseInfo info) {}
    ExternalAuthenticationFlow* m_obj;
    void (ExternalAuthenticationFlow::*m_method)(SessionAuthResult& result, HttpResponseInfo info);
};

SessionCallback MakeCallback(ExternalAuthenticationFlow* flow,
                              void (ExternalAuthenticationFlow::*method)(SessionAuthResult& result, HttpResponseInfo info));
}

// src: RTTI (class name from the ??_7ExternalAuthenticationFlow@bnet@@ vtables this constructor installs)
bnet::ExternalAuthenticationFlow::ExternalAuthenticationFlow(Context* context, Listener* listener, const SteamExternalAuthInfo& credentials,
                                                             bool flag, int flags, void* a6, void* a7, void* a8)
    : AuthenticationFlow(context, listener, flags, a6, a7, a8)
    , m_credentials(credentials)
    , m_flag(flag)
{
    const ExternalCredentials& external = reinterpret_cast<const ExternalCredentials&>(credentials);
    if (listener->IsEnabled(1) && context->bnet_GlobalInfo_GetProduct()->m_beamEnabled)
    {
        bnet_detail_Composite_Push(HttpOwner(RequestOwner(NewWithCallback<BeamExternalAuthenticationRequest, 0x22668>(
            context, external, flags, BeamCallback(this, &ExternalAuthenticationFlow::bnet_AuthenticationFlow_OnBeamAuthenticated)))));
    }
    if (listener->IsEnabled(2))
    {
        bnet_detail_Composite_Push(HttpOwner(RequestOwner(New<SessionExternalAuthRequest, 0x22670>(
            context, external, context->bnet_GlobalInfo_GetProduct()->Title(), flags, context->bnet_GlobalInfo_GetLanguage(),
            MakeCallback(this, &ExternalAuthenticationFlow::OnSessionAuthenticated)))));
    }
    Job* job = this;
    JobCounter* jobs = job->Jobs();
    __int64 count = m_count;
    if (count + jobs->Count() == 0)
        job->Finish(0x1000000000001);
}
}   // namespace ns_bnet_ExternalAuthenticationFlow_ctor_bool

// @f4 0x142659e90
namespace ns_bnet_ExternalAuthenticationFlow_OnSessionAuthenticated {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned int size);   // SDK alloc

namespace bnet
{
typedef void (*Deleter)(void*);

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};
}

class UpdateFirstPartyEntitlementRequest
{
public:
    UpdateFirstPartyEntitlementRequest(void* token, void* title, unsigned int flags, void* credentials, void* context, void* callback);
};

namespace bnet
{
namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
{
class RequestOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    explicit RequestOwner(UpdateFirstPartyEntitlementRequest* ptr);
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

struct TitleInfo
{
    char* bnet_GlobalInfo_GetProduct();
};

class SessionAuthResult
{
public:
    char* Token() { return m_end != m_begin ? m_begin : m_inline; }
    char* m_begin;
    char* m_unk08;
    char* m_end;
    char* m_unk18;
    char m_inline[0x200];
};

class Listener
{
public:
    virtual bool IsEnabled(int what) = 0;
};

struct CbBase
{
    virtual ~CbBase() {}
};

struct EntitlementCallback : CbBase
{
    EntitlementCallback(const EntitlementCallback& other);
    char m_data[0x458];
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

class ExternalAuthenticationFlow : public Job, public IJobCollection
{
public:
    void OnSessionAuthenticated(void* sender, SessionAuthResult& result, unsigned __int64 error, void* info);
    void OnVCCSFulfillmentFirstPartyUpdated(void* sender, void* result, unsigned __int64 error, void* info);
    void bnet_AuthenticationFlow_OnSessionAuthenticated(void* sender, SessionAuthResult& result, unsigned __int64 error, void* info);

    unsigned int Flags() const { return m_flags; }

    char m_unk20[0x138];
    Listener* m_listener;        // 158
    __int64 m_unk160;
    TitleInfo m_title;           // 168
    char m_unk169[3];
    unsigned int m_flags;        // 16c
    char m_unk170[0x10];
    struct Credentials { char m_data[0x430]; } m_credentials;   // 180
    bool m_updateEntitlement;    // 5b0
};

typedef void (ExternalAuthenticationFlow::*EntitlementMethod)(void* sender, void* result, unsigned __int64 error, void* info);

EntitlementCallback MakeCallback(ExternalAuthenticationFlow* flow, EntitlementMethod method);

template <class T, unsigned int Size, class A1, class A2, class A3, class A4, class A5, class A6>
__forceinline T* New(const A1& a1, const A2& a2, const A3& a3, const A4& a4, const A5& a5, const A6& a6)
{
    return new (bnet_impl_Memory_s_allocator(Size)) T(a1, a2, a3, const_cast<A4*>(&a4), a5, const_cast<A6*>(&a6));
}
}

// src: RTTI (bnet::ExternalAuthenticationFlow; the session handler its constructor binds)
void bnet::ExternalAuthenticationFlow::OnSessionAuthenticated(void* sender, SessionAuthResult& result, unsigned __int64 error, void* info)
{
    if (!error && m_updateEntitlement && m_listener->IsEnabled(10))
    {
        Add(HttpOwner(RequestOwner(New<UpdateFirstPartyEntitlementRequest, 0x22668>(
            result.Token(), &m_title, Flags(), m_credentials, m_title.bnet_GlobalInfo_GetProduct() + 0xb0,
            MakeCallback(this, &ExternalAuthenticationFlow::OnVCCSFulfillmentFirstPartyUpdated)))));
    }
    bnet_AuthenticationFlow_OnSessionAuthenticated(sender, result, error, info);
}
}   // namespace ns_bnet_ExternalAuthenticationFlow_OnSessionAuthenticated
