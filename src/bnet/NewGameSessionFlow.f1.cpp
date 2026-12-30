// Functions of bnet/NewGameSessionFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <chrono>

// @f4 0x14266f5f0
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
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
} // namespace _impl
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
// Opaque completion callback built by MakeCallback (0x460 bytes in the frame).
struct CompletionCallback {
  virtual ~CompletionCallback() {}
  char storage[0x458];
};
struct RequestContext;
struct ServiceInfo {
  char serviceState[0x590];
  const void *token;
  char dataHeader[0x10];
  char data[1];
};
struct Globals {
  char serviceState[0x1a6f0];
  char target[0x998];
  void *session;
  char sessionState[0x8c];
  bool online;
};
// Each of the two request flags occupies a full 64-bit argument slot.
class NewGameSessionRequest_bnet_EventLog_LogEventRequest_ctor {
public:
  NewGameSessionRequest_bnet_EventLog_LogEventRequest_ctor(const RequestContext *, const void *,
                                      const void *, __int64, __int64, __int64,
                                      void *, void *,
                                      const CompletionCallback &);
  char requestStorage[0x23628];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(NewGameSessionRequest_bnet_EventLog_LogEventRequest_ctor *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern ServiceInfo *bnet_GlobalInfo_GetProduct(const RequestContext *);
extern Globals *bnet_g_bnet;
extern void bnet_InternalBNet_SetNewGameSession(Globals *, const void *);
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void Start();
  virtual void Finish();
  virtual void Cancel();
  virtual void CloneInto(ResultHolder &) const;
};
struct ResultHolder {
  Result *result;
  void (*destroy)(void *);
  ResultHolder(const Completion &c) { c.CloneInto(*this); }
  ~ResultHolder() {
    if (destroy)
      destroy(result);
  }
  Result *operator->() const { return result; }
};
class NewGameSessionFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  NewGameSessionFlow(const RequestContext *, const void *, const void *const &,
                     const Completion &);
  virtual ~NewGameSessionFlow();
  void OnEventLogged();
  ResultHolder output;
  const void *context;
  int status;
  long pending;
};
extern CompletionCallback MakeCallback(NewGameSessionFlow *,
                                        void (NewGameSessionFlow::*)());

typedef std::chrono::system_clock::time_point RequestTime;

static inline NewGameSessionRequest_bnet_EventLog_LogEventRequest_ctor *
MakeRequest(const RequestContext *const &ctx, const void *const &token,
            const void *const &data, __int64 first, __int64 second,
            RequestTime time, void *target,
            const CompletionCallback &callback) {
  return new (bnet_impl_Memory_s_allocator(sizeof(NewGameSessionRequest_bnet_EventLog_LogEventRequest_ctor)))
      NewGameSessionRequest_bnet_EventLog_LogEventRequest_ctor(ctx, token, data, first, second,
                                          time.time_since_epoch().count(),
                                          target, 0, callback);
}

// src: RTTI bnet::NewGameSessionFlow
NewGameSessionFlow::NewGameSessionFlow(const RequestContext *ctx,
                                       const void *label,
                                       const void *const &owner,
                                       const Completion &completion)
    : output(completion), context(owner), status(0) {
  _InterlockedExchange(&pending, 0);
  output->observer = GetObserver();
  ServiceInfo *info = bnet_GlobalInfo_GetProduct(ctx);
  const void *token = info->token;
  const void *data = info->data;
  Globals *globals = bnet_g_bnet;
  if (globals->online && globals->session) {
    auto method = &NewGameSessionFlow::OnEventLogged;
    void *target = globals->target;
    IJobCollection::bnet_detail_Composite_Push(bnet_TransportFactory_Create(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(
            ctx, token, data, 1, 1, std::chrono::system_clock::now(), target,
            MakeCallback(this, method))),
        JobOptions()));
    _InterlockedExchangeAdd(&pending, 1);
  }
  bnet_InternalBNet_SetNewGameSession(bnet_g_bnet, label);
  globals = bnet_g_bnet;
  if (globals->online && globals->session) {
    auto method = &NewGameSessionFlow::OnEventLogged;
    void *target = globals->target;
    IJobCollection::bnet_detail_Composite_Push(bnet_TransportFactory_Create(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(
            ctx, token, data, 0, 1, std::chrono::system_clock::now(), target,
            MakeCallback(this, method))),
        JobOptions()));
    _InterlockedExchangeAdd(&pending, 1);
  }
}
} // namespace bnet
