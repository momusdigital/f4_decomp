// Functions of bnet/ListLegalDocumentsFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <atomic>

// @f4 0x14264df10
namespace ns_bnet_ListLegalDocumentsFlow_ctor {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct CbBase {
  virtual ~CbBase() {}
};
namespace bnet {
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual ~IJobCollection();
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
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
class LegalDocumentsRequest_bnet_ListRequiredLegalDocumentsRequest_ctor {
public:
  LegalDocumentsRequest_bnet_ListRequiredLegalDocumentsRequest_ctor(void *, int, unsigned,
                                      const CbBase &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(LegalDocumentsRequest_bnet_ListRequiredLegalDocumentsRequest_ctor *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern void bnet_detail_Composite_Push(IJobCollection *, const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport &);
extern unsigned GetCurrentPlatform();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(void *, int, bool, const void *const &,
                         const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static inline LegalDocumentsRequest_bnet_ListRequiredLegalDocumentsRequest_ctor *
MakeRequest(void *session, int application, unsigned language,
            CompletionCallback const &callback) {
  return new (bnet_impl_Memory_s_allocator(sizeof(LegalDocumentsRequest_bnet_ListRequiredLegalDocumentsRequest_ctor)))
      LegalDocumentsRequest_bnet_ListRequiredLegalDocumentsRequest_ctor(session, application, language,
                                          callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(void *session, int application,
                                               bool requiredOnly,
                                               const void *const &owner,
                                               const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::OnLegalDocumentsListed;
  unsigned language = GetCurrentPlatform();
  bnet_detail_Composite_Push(
      this, JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(bnet_TransportFactory_Create(
                bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(session, application, language,
                                          CompletionCallback(this, method))),
                JobOptions())));
}
} // namespace bnet
}   // namespace ns_bnet_ListLegalDocumentsFlow_ctor

// @f4 0x14264e160
namespace ns_bnet_ListLegalDocumentsFlow_ctor_Language_Legal_DocumentFormat {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct CbBase {
  virtual ~CbBase() {}
};
namespace bnet {
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual ~IJobCollection();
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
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
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const void *, unsigned, const char *, unsigned, unsigned,
                                      const CbBase &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern void bnet_detail_Composite_Push(IJobCollection *, const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport &);
extern unsigned GetCurrentPlatform();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, unsigned, const char *, unsigned, bool, const void *const &,
                         const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static __forceinline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *session, unsigned application, const char *product, const unsigned &version, unsigned language,
            const CompletionCallback &callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
        ListRequiredLegalDocumentsRequest(session, application, product, version, language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(const void *session, unsigned application, const char *product, unsigned version,
                                               bool requiredOnly,
                                               const void *const &owner,
                                               const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::OnLegalDocumentsListed;
  unsigned language = GetCurrentPlatform();
  bnet_detail_Composite_Push(
      this, JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(bnet_TransportFactory_Create(
                bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(session, application, product, version, language, CompletionCallback(this, method))),
                JobOptions())));
}
} // namespace bnet
}   // namespace ns_bnet_ListLegalDocumentsFlow_ctor_Language_Legal_DocumentFormat

// @f4 0x14264e3b0
namespace ns_bnet_ListLegalDocumentsFlow_ctor_Language {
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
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
  ListRequiredLegalDocumentsRequest(const void *, unsigned, unsigned, unsigned,
                                    const CbBase &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);

extern unsigned GetCurrentPlatform();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, unsigned, unsigned, bool,
                         const void *const &, const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static inline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *session, unsigned application, unsigned platform,
            unsigned language, const CompletionCallback &callback) {
  return new (bnet_impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(session, application, platform,
                                        language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(
    const void *session, unsigned application, unsigned platform,
    bool requiredOnly, const void *const &owner, const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::OnLegalDocumentsListed;
  unsigned language = GetCurrentPlatform();
  IJobCollection::bnet_detail_Composite_Push(bnet_TransportFactory_Create(
      bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(session, application, platform, language,
                                CompletionCallback(this, method))),
      JobOptions()));
}
} // namespace bnet
}   // namespace ns_bnet_ListLegalDocumentsFlow_ctor_Language

// @f4 0x14264e5f0
namespace ns_bnet_ListLegalDocumentsFlow_ctor_User {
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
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
  ListRequiredLegalDocumentsRequest(const void *, const void *, unsigned,
                                    unsigned, const CbBase &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);

extern unsigned GetCurrentPlatform();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, const void *, unsigned, bool,
                         const void *const &, const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static inline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *const &session, const void *const &application,
            const unsigned &platform, const unsigned &language,
            const CompletionCallback &callback) {
  return new (bnet_impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(session, application, platform,
                                        language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(
    const void *session, const void *application, unsigned platform,
    bool requiredOnly, const void *const &owner, const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::OnLegalDocumentsListed;
  unsigned language = GetCurrentPlatform();
  IJobCollection::bnet_detail_Composite_Push(bnet_TransportFactory_Create(
      bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(session, application, platform, language,
                                CompletionCallback(this, method))),
      JobOptions()));
}
} // namespace bnet
}   // namespace ns_bnet_ListLegalDocumentsFlow_ctor_User

// @f4 0x14264e830
namespace ns_bnet_ListLegalDocumentsFlow_ctor_User_Legal_DocumentFormat {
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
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
  ListRequiredLegalDocumentsRequest(const void *, const void *, unsigned, const char *, unsigned, unsigned, const CbBase &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);

extern unsigned GetCurrentPlatform();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, const void *, unsigned, const char *, unsigned, bool,
                         const void *const &, const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static inline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *const &session, const void *const &user, const unsigned &application,
            const char *const &document, const unsigned &platform, const unsigned &language,
            const CompletionCallback &callback) {
  return new (bnet_impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(session, user, application, document, platform, language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(
    const void *session, const void *user, unsigned application, const char *document, unsigned platform,
    bool requiredOnly, const void *const &owner, const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::OnLegalDocumentsListed;
  unsigned language = GetCurrentPlatform();
  IJobCollection::bnet_detail_Composite_Push(bnet_TransportFactory_Create(
      bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(session, user, application, document, platform, language,
                                CompletionCallback(this, method))),
      JobOptions()));
}
} // namespace bnet
}   // namespace ns_bnet_ListLegalDocumentsFlow_ctor_User_Legal_DocumentFormat

// @f4 0x14264ea90
namespace ns_bnet_ListLegalDocumentsFlow_ctor_User_Language {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct CbBase {
  virtual ~CbBase() {}
};
namespace bnet {
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual ~IJobCollection();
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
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
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const void *, const void *, unsigned,
                                    unsigned, unsigned,
                                    const CbBase &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern void bnet_detail_Composite_Push(IJobCollection *, const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport &);
extern unsigned GetCurrentPlatform();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, const void *, unsigned, unsigned, bool,
                         const void *const &, const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static __forceinline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *session, const void *user, unsigned application,
            const unsigned &platform, unsigned language,
            const CompletionCallback &callback) {
  return new (bnet_impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(session, user, application, platform,
                                        language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(
    const void *session, const void *user, unsigned application,
    unsigned platform, bool requiredOnly, const void *const &owner,
    const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::OnLegalDocumentsListed;
  unsigned language = GetCurrentPlatform();
  bnet_detail_Composite_Push(this, JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(bnet_TransportFactory_Create(
                          bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeRequest(
                              session, user, application, platform, language,
                              CompletionCallback(this, method))),
                          JobOptions())));
}
} // namespace bnet
}   // namespace ns_bnet_ListLegalDocumentsFlow_ctor_User_Language

// @f4 0x14264f560
namespace ns_bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed {
struct CallbackBase {
  virtual ~CallbackBase() {}
};
namespace bnet_std { struct void_t {}; }
namespace bnet {
template<class T> class UniquePtr;
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual void Submit(UniquePtr<Job>);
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
enum BNetError : unsigned long long { success };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
public:
  Observable();
  virtual ~Observable();
  void *observer;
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
  UniquePtr(UniquePtr&& other) : ptr(other.ptr), destroy(other.destroy) { other.ptr = 0; other.destroy = 0; }
private:
  UniquePtr(const UniquePtr&);
public:
  T* operator->() const { return ptr; }
  T& operator*() const { return *ptr; }
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
    ptr = 0;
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

template <class Result, class Info> class Callback : public CallbackBase {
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
  typedef void (Flow::*Method)(unsigned long long, bnet_std::void_t&&, BNetError, const HttpResponseInfo&);
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
class FileDownloader;
extern UniquePtr<FileDownloader> bnet_impl_UniquePtrFactory_Create_bnet_FileDownloader(FileDownloader*);
extern UniquePtr<Job> bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_FileDownloader(UniquePtr<FileDownloader>&&);
class LegalDocument {
public:
  char documentData[0x128];
};
typedef Callback<bnet_std::void_t, HttpResponseInfo> DownloadCallback;
extern FileDownloader* bnet_LegalDocument_CreateDownloader(LegalDocument*, const DownloadCallback&);

namespace _impl {
template<class T, int N, bool Fixed, class Alloc> class FixedVector {
public:
  T *data, *inlineMarker;
  size_t capacity, size;
  T local[N];
  T* begin() { return data == inlineMarker ? local : data; }
  T* end() { return data != inlineMarker ? data + size : local + size; }
};
}
typedef _impl::FixedVector<LegalDocument,5,true,_impl::StdAllocator<LegalDocument> > Documents;
struct DocumentResult {
  void *methods, *observer;
  bool received;
  UniquePtr<Documents> documents;
  BNetError error;
  void set(UniquePtr<Documents>& value) {
    received = true;
    void (*priorDestroy)(Documents*) = documents.destroy;
    documents.destroy = value.destroy;
    value.destroy = priorDestroy;
    Documents* prior = documents.ptr;
    documents.ptr = value.ptr;
    value.ptr = prior;
    if (value.destroy) value.destroy(value.ptr);
    value.ptr = 0;
  }
};
extern void bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument(DocumentResult*, const HttpResponseInfo&);
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  virtual ~ListLegalDocumentsFlow();
  void OnLegalDocumentsDownloaded(unsigned long long, bnet_std::void_t&&, BNetError, const HttpResponseInfo&);
private:
  void OnLegalDocumentsListed(unsigned long long, UniquePtr<Documents>&&, BNetError, const HttpResponseInfo&);
public:
  const void *context;
  UniquePtr<DocumentResult> output;
  bool active, cancelled;
  float progress;
  bool required;
  std::atomic<size_t> outstanding;
};
extern void bnet_ListLegalDocumentsFlow_OnCompletion(ListLegalDocumentsFlow*);
typedef CallbackBind<DownloadCallback, ListLegalDocumentsFlow> Bound;
}
using namespace bnet;
// src: PDB 1.10.155 0x14264f560
void ListLegalDocumentsFlow::OnLegalDocumentsListed(unsigned long long, UniquePtr<Documents>&& documents,
                   BNetError error, const HttpResponseInfo &info) {
  if (error == success) {
    if (required && documents->size > 0) {
      outstanding = documents->size;
      for (LegalDocument *it = documents->begin(), *end = documents->end(); it != end; ++it) {
        Bound::Method method = &ListLegalDocumentsFlow::OnLegalDocumentsDownloaded;
        Submit(bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_FileDownloader(bnet_impl_UniquePtrFactory_Create_bnet_FileDownloader(bnet_LegalDocument_CreateDownloader(it, Bound(this, method)))));
      }
      progress = 0.5f;
      output->set(documents);
    } else {
      progress = 1.0f;
      output->set(documents);
      bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument(output.ptr, info);
      bnet_ListLegalDocumentsFlow_OnCompletion(this);
    }
  } else {
    output->error = error;
    bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument(output.ptr, info);
    bnet_ListLegalDocumentsFlow_OnCompletion(this);
  }
}
}   // namespace ns_bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed
