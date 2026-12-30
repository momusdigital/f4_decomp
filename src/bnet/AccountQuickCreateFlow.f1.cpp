// Functions of bnet/AccountQuickCreateFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1426523d0
namespace ns_bnet_AccountQuickCreateFlow_ctor {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct CbBase {
    virtual ~CbBase() {}
};
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void *dst, const char *text, size_t length);

namespace bnet {
struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport;
// Slot 4 of the primary vtable is called through "this" at the failure path: its first argument is the error
// code.
struct Job {
    virtual ~Job();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Fail(unsigned long long error);
    // A base-class member keeps the call virtual when it is expanded inside a derived constructor.
    void Abort(unsigned long long error) { Fail(error); }
    char state[16];
};
struct IJobCollection {
    virtual void bnet_detail_Composite_Push(JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport);
    char collectionState[0x100];
};
namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
} // namespace ta
struct bnet_Composite_bnet_ta_NonThreadSafe_ctor_ : Job, IJobCollection {
    bnet_Composite_bnet_ta_NonThreadSafe_ctor_();
    virtual ~bnet_Composite_bnet_ta_NonThreadSafe_ctor_();
};
template <class Threading, class Errors> class Sequence : public bnet_Composite_bnet_ta_NonThreadSafe_ctor_ {
  public:
    virtual ~Sequence() {}
};
enum BNetError { success };
enum Platform { PlatformNone };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
  public:
    Observable();
    virtual ~Observable();
    void *observer;
    char state[0x18];
};
} // namespace _impl
class BeamUserData;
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
struct FixedString {
    size_t capacity;
    size_t length;
    char text[512];
    FixedString() : length(0) { text[0] = 0; }
    FixedString(const char *s) : length(0) {
        text[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, s, bnet_impl_StringUtil_CodePointLength_char(s));
    }
};
class HttpResponseInfo {
  public:
    int status, code;
    FixedString headers;
    FixedString message;
    HttpResponseInfo() : status(-1), code(-1) {}
    HttpResponseInfo(const char *h, const char *m) : status(0), code(0), headers(h), message(m) {}
};

template <class Result, class Info> class Callback : public CbBase {
  public:
    long long id;
    bool enabled;
    Result result;
    void *pending;
    Info info;
    Callback() : id(-1), enabled(false), pending(0) {}
    virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
  public:
    typedef void (Flow::*Method)(void *, void *, unsigned long long);
    Flow *flow;
    Method method;
    CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
};
struct OwnedJob {
    void *job;
    void (*destroy)(void *);
    OwnedJob() : job(0), destroy(0) {}
    ~OwnedJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

// What the steps of the flow share.
struct StateBuffer {
    void *job;
    void (*destroy)(void *);
    StateBuffer() : job(0), destroy(0) {}
    ~StateBuffer() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

// A job once the flow has taken it in.
struct FlowJob {
    void *job;
    void (*destroy)(void *);
    FlowJob() : job(0), destroy(0) {}
    ~FlowJob() {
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
    JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(FlowJob &&);

  private:
    JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport &);

  public:
    ~JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport() {
        if (destroy)
            destroy(job);
        job = 0;
    }
    void *job;
    void (*destroy)(void *);
};
struct GlobalInfo;
class AccountQuickCreationInfo {
  public:
    char pad[0x80];
    unsigned optionsLo; // +0x80
    unsigned optionsHi; // +0x84
};
class BeamQuickCreationRequest {
  public:
    BeamQuickCreationRequest(GlobalInfo &, const AccountQuickCreationInfo &, Platform,
                             const CbBase &);
    char requestStorage[0x22668];
    static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedJob bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(BeamQuickCreationRequest *);
extern FlowJob bnet_TransportFactory_Create(OwnedJob &&, JobOptions);
extern Platform GetCurrentPlatform();

struct BeamHost {
    virtual bool Has(unsigned what);
};
struct Connection {
    char pad[0x30];
    char notifier[8];
};
extern void bnet_AuthenticationFlow_AssignSystem(char *notifier, unsigned long long error, const HttpResponseInfo &info);

// The base constructor installs the AuthenticationFlow virtual tables.
class bnet_AuthenticationFlow_ctor_ : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
                                         public _impl::Observable<_impl::AsyncOperation, BNetError> {
  public:
    bnet_AuthenticationFlow_ctor_(GlobalInfo &, BeamHost *, unsigned, void *, void *, void *);
    Connection *connection;
    char baseState[0x30];
};
class AccountQuickCreateFlow : public bnet_AuthenticationFlow_ctor_ {
  public:
    AccountQuickCreateFlow(GlobalInfo &global, BeamHost *host, const AccountQuickCreationInfo &info,
                           unsigned provider, void *observer, void *context, void *completion);
    virtual ~AccountQuickCreateFlow();
    void OnUserCreated(void *, void *, unsigned long long);
    unsigned state;
    float progress;
    unsigned flags;
    unsigned options;
    StateBuffer stateBuffer;
    HttpResponseInfo response;
};
typedef CallbackBind<Callback<UniquePtr<BeamUserData>, HttpResponseInfo>, AccountQuickCreateFlow>
    QuickCreateCallback;

static inline BeamQuickCreationRequest *MakeRequest(GlobalInfo &global, const AccountQuickCreationInfo &info,
                                                    const Platform &platform,
                                                    const QuickCreateCallback &callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(BeamQuickCreationRequest)))
        BeamQuickCreationRequest(global, info, platform, callback);
}

// src: RTTI bnet::AccountQuickCreateFlow
AccountQuickCreateFlow::AccountQuickCreateFlow(GlobalInfo &global, BeamHost *host,
                                               const AccountQuickCreationInfo &info, unsigned provider,
                                               void *observer, void *context, void *completion)
    : bnet_AuthenticationFlow_ctor_(global, host, provider, observer, context, completion), progress(0),
      flags(info.optionsHi), options(info.optionsLo) {
    if (host->Has(1)) {
        QuickCreateCallback::Method method = &AccountQuickCreateFlow::OnUserCreated;
        IJobCollection::bnet_detail_Composite_Push(bnet_TransportFactory_Create(
            bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(global, info, GetCurrentPlatform(), QuickCreateCallback(this, method))),
            JobOptions()));
    } else {
        const unsigned long long beamRequired = 0x1000000000001ULL;
        Abort(beamRequired);
        HttpResponseInfo failure("", "Beam required");
        bnet_AuthenticationFlow_AssignSystem(connection->notifier, beamRequired, failure);
    }
}
} // namespace bnet
}   // namespace ns_bnet_AccountQuickCreateFlow_ctor

// @f4 0x1426534f0
namespace ns_bnet_AccountQuickCreateFlow_OnUserCreated {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct CbBase {
  virtual ~CbBase() {}
};

namespace bnet {
struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport;
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual void bnet_detail_Composite_Push(JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport);
  char collectionState[0x100];
};
namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
} // namespace ta
struct bnet_Composite_bnet_ta_NonThreadSafe_ctor_ : Job, IJobCollection {
  bnet_Composite_bnet_ta_NonThreadSafe_ctor_();
  virtual ~bnet_Composite_bnet_ta_NonThreadSafe_ctor_();
};
template <class Threading, class Errors>
class Sequence : public bnet_Composite_bnet_ta_NonThreadSafe_ctor_ {
public:
  virtual ~Sequence() {}
};
enum BNetError { success };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
public:
  Observable();
  virtual ~Observable();
  void *observer;
  void *GetObserver() const { return observer; }
  char state[0x18];
};
template <class T> class StdAllocator;
template <class T, int N, bool Fixed, class Alloc> class FixedVector;
} // namespace _impl
class LegalDocument;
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
} // namespace bnet

extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void *dst, const char *text, size_t length);

namespace bnet {
struct FixedString {
  size_t capacity;
  size_t length;
  char text[512];
  FixedString() : length(0) { text[0] = 0; }
  void CopyFrom(const FixedString &other) {
    length = 0;
    text[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, other.text, other.length);
  }
};
class HttpResponseInfo {
public:
  int status, code;
  FixedString headers;
  FixedString message;
  HttpResponseInfo() : status(-1), code(-1) {}
  void CopyFrom(const HttpResponseInfo &other) {
    status = other.status;
    code = other.code;
    headers.CopyFrom(other.headers);
    message.CopyFrom(other.message);
  }
};

template <class Result, class Info> class Callback : public CbBase {
public:
  long long id;
  bool enabled;
  Result result;
  void *pending;
  Info info;
  Callback() : id(-1), enabled(false), pending(0) {}
  virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
  typedef void (Flow::*Method)(void *, void *, unsigned long long);
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedJob {
  void *job;
  void (*destroy)(void *);
  ~OwnedJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void Swap(OwnedJob &other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    void *j = job;
    job = other.job;
    other.job = j;
  }
};

// The job that carries the state to the next step.
struct StateJob {
  void *job;
  void (*destroy)(void *);
  ~StateJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void Swap(StateJob &other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    void *j = job;
    job = other.job;
    other.job = j;
  }
};

// A job once the flow has taken it in.
struct FlowJob {
  void *job;
  void (*destroy)(void *);
  ~FlowJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void Swap(FlowJob &other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    void *j = job;
    job = other.job;
    other.job = j;
  }
};
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport {
  JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(FlowJob &&);

private:
  JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport &);

public:
  ~JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void *job;
  void (*destroy)(void *);
};
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const char *, const void *, unsigned, unsigned, unsigned,
                                    const CbBase &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedJob bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(ListRequiredLegalDocumentsRequest *);
extern FlowJob bnet_TransportFactory_Create(OwnedJob &&, JobOptions);
extern unsigned GetCurrentPlatform();
} // namespace bnet

// A small vector whose data pointer is the heap block, or the inline room when none is held.
struct StringBuffer {
  char *first, *last, *end;
  size_t count;
  char inl[0x5c8];
  StringBuffer() : first(0), last(0), end(0), count(0) {}
  size_t Capacity() const { return end - first; }
  const char *Data() const { return Capacity() ? first : inl; }
  static void *operator new(size_t, void *storage) { return storage; }
};

struct Handle {
  void *ptr;
  void (*destroy)(void *);
  Handle(void *object, void (*deleter)(void *)) : ptr(object), destroy(deleter) {}
  Handle(bnet::OwnedJob &other) : ptr(other.job), destroy(other.destroy) {
    other.job = 0;
    other.destroy = 0;
  }
  Handle(Handle &&);   // never called: a temporary is made in place
  Handle(Handle &other) : ptr(other.ptr), destroy(other.destroy) {
    other.ptr = 0;
    other.destroy = 0;
  }
  ~Handle() {
    if (destroy)
      destroy(ptr);
  }
};
class HandlePair {
public:
  HandlePair(Handle, Handle);
  char pairStorage[0x20];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern void bnet_impl_Memory_Deleter_FixedVector_LegalDocument(void *);
// @f4-second-body 0x1426513c0
Handle bnet_impl_UniquePtrFactory_Create_LegalDocument_5(StringBuffer *buffer) {
  return Handle(buffer, bnet_impl_Memory_Deleter_FixedVector_LegalDocument);
}

extern bnet::StateJob bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult(HandlePair *);

class AuthFlowState : public bnet::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>,
                      public bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> {
public:
  void StartAuthStep(void *, void *, unsigned long long);
  char authState[0x38];
  unsigned context;
  float progress;
  unsigned flags;
  unsigned options;
  bnet::OwnedJob stateBuffer;
  bnet::HttpResponseInfo info;
};
namespace bnet {
class AccountQuickCreateFlow : public AuthFlowState {};
typedef CallbackBind<Callback<UniquePtr<_impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > >,
                              HttpResponseInfo>,
                     AccountQuickCreateFlow>
    LegalCallback;
extern void bnet_AuthenticationFlow_OnBeamAuthenticated(AccountQuickCreateFlow *self, void *observer, StateJob &job, unsigned long long mode,
                          const HttpResponseInfo *info);

static inline ListRequiredLegalDocumentsRequest *
MakeRequest(const char *const &name, const unsigned &context, const unsigned &flags, const unsigned &options,
            const unsigned &language, const LegalCallback &callback) {
  return new (bnet_impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(name, &context, flags, options, language, callback);
}
} // namespace bnet

using namespace bnet;
// src: RTTI bnet::AccountQuickCreateFlow
void bnet_AccountQuickCreateFlow_OnUserCreated(AccountQuickCreateFlow *self, void *, OwnedJob &stateIn, unsigned long long mode,
                   const HttpResponseInfo &response) {
  self->info.CopyFrom(response);
  if (mode == 0x4000000000001ULL) {
    self->progress = 0.33f;
    self->stateBuffer.Swap(stateIn);
    if (stateIn.destroy)
      stateIn.destroy(stateIn.job);
    stateIn.job = 0;
    self->bnet_detail_Composite_Push(bnet_TransportFactory_Create(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(static_cast<const StringBuffer *>(self->stateBuffer.job)->Data(),
                                  self->context, self->flags, self->options, GetCurrentPlatform(),
                                  LegalCallback(self, &AccountQuickCreateFlow::StartAuthStep))),
        JobOptions()));
  } else {
    StringBuffer *buffer = new (bnet_impl_Memory_s_allocator(sizeof(StringBuffer))) StringBuffer;
    Handle created = bnet_impl_UniquePtrFactory_Create_LegalDocument_5(buffer);
    HandlePair *pair = new (bnet_impl_Memory_s_allocator(sizeof(HandlePair)))
        HandlePair(stateIn, created);
    StateJob job = bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult(pair);
    if (mode) {
      self->progress = 1.0f;
      bnet_AuthenticationFlow_OnBeamAuthenticated(self, self->GetObserver(), job, mode, &self->info);
    } else {
      self->progress = 0.5f;
      bnet_AuthenticationFlow_OnBeamAuthenticated(self, self->GetObserver(), job, 0, &self->info);
    }
  }
}
}   // namespace ns_bnet_AccountQuickCreateFlow_OnUserCreated
