// Functions of bnet/BaseFileDownloader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include <algorithm>
#include <atomic>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>
#include <vector>

// @f4 0x14261f860
// The record that holds this part at 0x120 (virtual 0x20).
class bnet_BaseFileDownloader_Cancel_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct bnet_BaseFileDownloader_Cancel_Inner
{
    void bnet_BaseFileDownloader_Cancel();
};

// Sends message 0x3000000000008 to the record.
void bnet_BaseFileDownloader_Cancel_Inner::bnet_BaseFileDownloader_Cancel()
{
    reinterpret_cast<bnet_BaseFileDownloader_Cancel_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}

// @f4 0x142620120
struct Obj {
    char m_pad_0x0[0x3a0];
    void* m_value;
};

void* bnet_BaseFileDownloader_GetTotalSize(Obj* self) { return self->m_value; }

// @f4 0x142620130
namespace ns_bnet_BaseFileDownloader_GetUrl {
struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint16_t* begin;
    uint64_t unk170;
    uint16_t* end;
    uint64_t unk180;
    uint16_t fallback;
};

uint16_t* bnet_BaseFileDownloader_GetUrl(Owner* self)
{
    uint16_t* begin = self->begin;
    uint16_t* end = self->end;
    if ((uint64_t)(end - begin) > 0)
        return begin;
    return &self->fallback;
}
}   // namespace ns_bnet_BaseFileDownloader_GetUrl

// @f4 0x142620190
uint32_t bnet_GlobalInfo_IsSslCertificateIgnored(uint32_t* out);

// Reasoned: calls bnet_GlobalInfo_IsSslCertificateIgnored with a scratch output (its argument is not used).
uint32_t bnet_BaseFileDownloader_IsSslCertificateIgnored(void*)
{
    uint32_t scratch;
    return bnet_GlobalInfo_IsSslCertificateIgnored(&scratch);
}

// @f4 0x1426201c0
namespace ns_bnet_BaseFileDownloader_OnChunkReady {
// bnet_BaseFileDownloader_OnChunkReady: a member of bnet::FileDownloader (it sits among the FileDownloader functions and is called from
// one). Creates a request through the client, marks it and hands it the completion callback, then gives the request
// to the executor if there is one, else starts it directly.

namespace bnet
{
    // src: reasoned (an owning pointer with a deleter function: {object, deleter})
    template <class T>
    struct UniquePtr
    {
        typedef void (*Deleter)(T*);

        UniquePtr() : pObject(0), pDeleter(0) {}

        template <class U>
        UniquePtr(UniquePtr<U>&& arOther) : pObject(arOther.pObject), pDeleter((Deleter)arOther.pDeleter)
        {
            arOther.pObject = 0;
            arOther.pDeleter = 0;
        }

        ~UniquePtr()
        {
            if (pDeleter)
                pDeleter(pObject);
        }

        UniquePtr& operator=(UniquePtr&& arOther)
        {
            Deleter pOldDeleter = pDeleter;
            pDeleter = arOther.pDeleter;
            arOther.pDeleter = pOldDeleter;
            T* pOldObject = pObject;
            pObject = arOther.pObject;
            arOther.pObject = pOldObject;
            arOther.Reset();
            return *this;
        }

        void Reset()
        {
            if (pDeleter)
                pDeleter(pObject);
            pObject = 0;
        }

        T* operator->() const { return pObject; }

        T* pObject;          // 00
        Deleter pDeleter;    // 08
    };

    struct Callback;

    // src: reasoned (the client's request object, reduced)
    class Request
    {
    public:
        virtual ~Request();
        virtual void Start();

        char unk08[8];
        bool bOwnedByDownloader;           // 10
        UniquePtr<Callback> spCallback;    // 18
    };

    class DownloadRequest : public Request
    {
    };

    // src: reasoned (the HTTP client interface: slot 4 creates a request)
    class Client
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual UniquePtr<DownloadRequest> CreateRequest();
    };

    // src: reasoned (the request executor: slot 3 runs a request)
    class Executor
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Execute(UniquePtr<Request>& arRequest);
    };

    // src: reasoned (bnet::FileDownloader: its neighbouring functions are members; reduced)
    class FileDownloader
    {
    public:
        void bnet_BaseFileDownloader_OnChunkReady(UniquePtr<Callback>&& arCallback);

        char unk000[0x3A8];
        Client* pClient;          // 3A8
        char unk3B0[8];
        Executor* pExecutor;      // 3B8
    };

    void FileDownloader::bnet_BaseFileDownloader_OnChunkReady(UniquePtr<Callback>&& arCallback)
    {
        UniquePtr<DownloadRequest> spRequest = pClient->CreateRequest();
        DownloadRequest* pRequest = spRequest.pObject;
        pRequest->bOwnedByDownloader = true;
        pRequest->spCallback = std::move(arCallback);
        UniquePtr<Request> spBase(std::move(spRequest));
        if (pExecutor)
            pExecutor->Execute(spBase);
        else
            spBase->Start();
    }
}
}   // namespace ns_bnet_BaseFileDownloader_OnChunkReady

// @f4 0x142620370
namespace ns_bnet_BaseFileDownloader_OnFailure {
// src: reasoned name unknown; kept as the placeholder.
// Starts the object's job once: makes a task, hands it the argument, notifies the object, then gives the task
// to the executor (or runs it in place when there is none).

class Task
{
public:
    virtual void v00();
    virtual void Run();

    uint8_t unk08[0x28 - 0x08];
    void* pArg;
};

typedef void (*TaskDeleter)(Task* p);

// A task pointer that owns the task through its deleter.
struct TaskPtr
{
    TaskPtr(TaskPtr& other) : pTask(other.pTask), pDeleter(other.pDeleter)
    {
        other.pTask = 0;
        other.pDeleter = 0;
    }
    ~TaskPtr()
    {
        if (pDeleter)
            pDeleter(pTask);
    }

    Task* pTask;
    TaskDeleter pDeleter;
};

// The same handle, seen through its base type.
struct TaskBasePtr
{
    TaskBasePtr(TaskPtr& other) : pTask(other.pTask), pDeleter(other.pDeleter)
    {
        other.pTask = 0;
        other.pDeleter = 0;
    }
    ~TaskBasePtr()
    {
        if (pDeleter)
            pDeleter(pTask);
    }

    Task* pTask;
    TaskDeleter pDeleter;
};

class TaskFactory
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual TaskPtr Create();
};

class TaskExecutor
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void Submit(TaskBasePtr& arTask);
};

class Job
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void OnStart(void* apArg);

    void bnet_BaseFileDownloader_OnFailure(void* apArg);

    uint8_t unk08[0x160 - 0x08];
    volatile long iStarted;
    uint8_t unk164[0x3a8 - 0x164];
    TaskFactory* pFactory;
    uint8_t unk3b0[0x3b8 - 0x3b0];
    TaskExecutor* pExecutor;
};

void Job::bnet_BaseFileDownloader_OnFailure(void* apArg)
{
    if (_InterlockedExchange(&iStarted, 1) == 0)
    {
        TaskPtr task = pFactory->Create();
        task.pTask->pArg = apArg;
        OnStart(apArg);
        TaskBasePtr moved(task);
        if (pExecutor)
            pExecutor->Submit(moved);
        else
            moved.pTask->Run();
    }
}
}   // namespace ns_bnet_BaseFileDownloader_OnFailure

// @f4 0x1426209b0
extern unsigned char str_The_file_was_bigger_than_the_siz[];
extern unsigned char bnet_BaseFileDownloader_UNKNOWN_SIZE[];
extern unsigned char bnet_Logger_s_minSeverity[];
extern unsigned char bnet_Logger_s_maxDetail[];
extern unsigned char bnet_Logger_s_logFct[];
void bnet_Logger_Log_bnet_BdkNetworkLogT_wchar_t(int, __int64, __int64);

__int64 bnet_BaseFileDownloader_SubstractBytesRead(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 t12;
    v1002 = (__int64)((__int64)(*(__int64*)bnet_BaseFileDownloader_UNKNOWN_SIZE));
    v1003 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 928) != v1002) {
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 920));
        if ((unsigned __int64)(v1004) < (unsigned __int64)((__int64)(a1))) {
            if ((__int64)(*(__int64*)bnet_Logger_s_logFct) != (__int64)0) {
                if ((int)(*(int*)bnet_Logger_s_minSeverity) <= (int)2) {
                    if ((int)(*(int*)bnet_Logger_s_maxDetail) >= (int)1) {
                        auto t2 = *(__int64*)((char*)((__int64)(a0)) + 360);
                        v1005 = (__int64)(t2);
                        auto t1 = *(__int64*)((char*)((__int64)(a0)) + 376);
                        v1006 = (__int64)(t1);
                        v1007 = (__int64)(v1006 - v1005);
                        v1008 = (__int64)(v1007 >> (__int64)1);
                        if (v1008 <= 0 && v1008 >= 0) {
                            v1005 = (__int64)((__int64)(a0) + (__int64)392);
                        }
                        v1009 = (__int64)((__int64)str_The_file_was_bigger_than_the_siz);
                        v1010 = (unsigned int)((int)2);
                        bnet_Logger_Log_bnet_BdkNetworkLogT_wchar_t((int)((int)(v1010)), (__int64)(v1009), (__int64)(v1005));
                    }
                }
            }
            v1024 = (__int64)(*(__int64*)((char*)(v1003)));
            v1025 = (__int64)((__int64)562949953421313);
            v1026 = (__int64)(v1003);
            t12 = (__int64)((__int64 (*)(__int64, __int64))(*(__int64*)((char*)(v1024) + 32)))((__int64)(v1026), (__int64)(v1025));
            return (__int64)(t12);
        } else {
          v1002 = (__int64)(v1004 - (__int64)(a1));
          *(__int64*)((char*)((__int64)(a0)) + 920) = (__int64)(v1002);
        }
    }
    return (__int64)(v1002);
}

// @f4 0x14269e430
namespace ns_bnet_BaseFileDownloader_ctor {
// bnet::BaseFileDownloader constructor (named by its RTTI vtables; no PDB entry). Job, collection,
// observable and completion shapes follow the matched bnet flow constructors (submitted 0x14265b980, 0x14264e5f0) and
// the SharedMutex of tried 0x14261b160; field roles past the IDownloader base are read from the listing.
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void *);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern void bnet_impl_Mutex_ctor(void *);

// The heap part of the fixed string owns the buffer; the string adds the inline storage after it.
struct WStringStorage {
  wchar_t *first, *last, *limit;
  size_t length;
  WStringStorage() : first(0), last(0), limit(0), length(0) {}
  ~WStringStorage() {
    if (first)
      bnet_impl_detail_ToValue_ctor_helper_address(first);
  }
};
struct FixedWString {
  WStringStorage storage;
  wchar_t buffer[256];
  FixedWString(const char *text) {
    buffer[0] = 0;
    storage.last = storage.first;
    AssignChar(text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
  }
  void AssignChar(const char *text, size_t count);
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
template <class Threading, class Errors> class Parallel : public bnet_Composite_bnet_ta_NonThreadSafe_ctor_ {
public:
  virtual ~Parallel() {}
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
template <class T> class Atomic {
public:
  Atomic() { _InterlockedExchange(&value, 0); }
  void Store(T v) { _InterlockedExchange(&value, v); }
  T value;
};
class RefCount {
public:
  RefCount() { refs.Store(1); }
  virtual ~RefCount() {}
  Atomic<long> refs;
};
class SharedMutex : public RefCount {
public:
  SharedMutex() { bnet_impl_Mutex_ctor(lockState); }
  virtual ~SharedMutex() {}
  char lockState[0x28];
  static void *operator new(size_t, void *storage) { return storage; }
};
} // namespace _impl
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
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
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct DownloadOptions {
  void *value;
};

class BaseFileDownloader : public Parallel<ta::NonThreadSafe, ta::ErrorPropagation>,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>,
                           public IDownloader {
public:
  BaseFileDownloader(const char *url, void *storage, void *context, unsigned __int64 size,
                     const Completion &completion, const DownloadOptions &options);
  virtual ~BaseFileDownloader();
  void *m_request;
  _impl::SharedMutex *m_mutex;
  _impl::Atomic<long> m_state;
  FixedWString m_url;
  void *m_storage;
  void *m_context;
  unsigned __int64 m_size;
  unsigned __int64 m_remaining;
  ResultHolder m_output;
  DownloadOptions m_options;
};

// src: RTTI bnet::BaseFileDownloader
BaseFileDownloader::BaseFileDownloader(const char *url, void *storage, void *context, unsigned __int64 size,
                                       const Completion &completion, const DownloadOptions &options)
    : m_request(0), m_mutex(new (bnet_impl_Memory_s_allocator(sizeof(_impl::SharedMutex))) _impl::SharedMutex), m_url(url),
      m_storage(storage), m_context(context), m_size(size), m_remaining(size), m_output(completion),
      m_options(options) {
  m_output->observer = GetObserver();
}
} // namespace bnet
}   // namespace ns_bnet_BaseFileDownloader_ctor

// @f4 0x14269e660
namespace ns_bnet_BaseFileDownloader_dtor {
// bnet::BaseFileDownloader destructor (named by its RTTI vtables; no PDB entry). Layouts follow the matched
// bnet::ChunkedUploadFlow destructor (submitted/0x142616c70) and the matched bnet::BaseFileDownloader constructor
// (submitted/0x14269e430); only the members this destructor touches are named.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void *);
namespace bnet {
class Job {
public:
  virtual ~Job();
  long long jobId;
  void *parent;
};
class IJobCollection {
public:
  virtual ~IJobCollection();
};
namespace _detail {
class Composite : public Job, public IJobCollection {
public:
  char compositeState[0xe0 - 0x20];
  virtual ~Composite();
};
} // namespace _detail
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*release)(T *);
  ~UniquePtr() {
    if (release)
      release(ptr);
    ptr = 0;
  }
};
template <class T> class IProducerConsumerQueue {
public:
  virtual ~IProducerConsumerQueue() {}
};
// Queue element with an out-of-line destructor at 0x1425fc150 (destroyed through the eh vector destructor iterator).
class QueueBuffer_bnet_ProducerConsumerQueue_QueueInternal_dtor {
  char elements[0x18];

public:
  ~QueueBuffer_bnet_ProducerConsumerQueue_QueueInternal_dtor();
};
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job> > {
  size_t cursor;
  QueueBuffer_bnet_ProducerConsumerQueue_QueueInternal_dtor buffers[2];
};
enum BNetError { success };
namespace _impl {
class AsyncOperation {
public:
  virtual ~AsyncOperation() {}
  char operationState[0x18];
  long long operationId;
};
template <class T, class E> class Observable : public T {
public:
  void notify() { Destroy(); }
  void Destroy();
  virtual ~Observable() { notify(); }
};
} // namespace _impl
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void bnet_impl_Mutex_lock(void *);
extern void bnet_impl_Mutex_unlock(void *);
// The wide fixed string's heap part; the inline buffer follows it.
struct WStringStorage {
  wchar_t *first, *last, *limit;
  ~WStringStorage() {
    if (first) {
      bnet_impl_detail_ToValue_ctor_helper_address(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
struct FixedWString {
  WStringStorage storage;
  size_t length;
  wchar_t buffer[256];
};
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class BaseFileDownloader : public QueuedComposite,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>,
                           public IDownloader {
public:
  virtual ~BaseFileDownloader();
  void **m_request;             // +0x150
  OwnerLock *m_mutex;           // +0x158
  long m_state;                 // +0x160
  FixedWString m_url;           // +0x168
  void *m_storage;              // +0x388
  void *m_context;              // +0x390
  unsigned __int64 m_size;      // +0x398
  unsigned __int64 m_remaining; // +0x3a0
  UniquePtr<void> m_output;     // +0x3a8
  void *m_options;              // +0x3b8
};
// src: RTTI bnet::BaseFileDownloader
BaseFileDownloader::~BaseFileDownloader() {
  OwnerLock *lock = m_mutex;
  if (lock)
    bnet_impl_Mutex_lock(lock->mutex);
  if (m_request)
    *m_request = 0;
  if (lock)
    bnet_impl_Mutex_unlock(lock->mutex);
  lock = m_mutex;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    bnet_impl_detail_ToValue_ctor_helper_address(lock);
  }
}
} // namespace bnet
}   // namespace ns_bnet_BaseFileDownloader_dtor

// @f4 0x14269e8d0
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

extern "C" uint64_t bnet_BaseFileDownloader_GetNextChunk(void* self, void* a, void* b)
{
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    void* rsi = b;
    void* rbp = a;

    if (rbx != nullptr) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }

    void* unk08 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (unk08 != nullptr) {
        *reinterpret_cast<void**>(unk08) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x8) = nullptr;
    }

    if (rbx != nullptr) {
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }

    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x148;
    void** vtbl = *reinterpret_cast<void***>(base);
    int eax = reinterpret_cast<int(*)(uint8_t*)>(vtbl[0x0a])(base);

    if (eax != 0) {
        void** vtbl2 = *reinterpret_cast<void***>(base);
        uint64_t constant = 0x17000000000002ULL;
        reinterpret_cast<void(*)(uint8_t*, uint64_t)>(vtbl2[4])(base, constant);
        return constant;
    }

    void** vtbl3 = *reinterpret_cast<void***>(base);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x240) = rbp;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x248) = rsi;
    return reinterpret_cast<uint64_t(*)(uint8_t*)>(vtbl3[9])(base);
}

// @f4 0x14269e980
// bnet::FileDownloader, virtual function slot 1: fraction of the download still outstanding.
// src: RTTI
float bnet_BaseFileDownloader_GetProgress(void* object)
{
    uint64_t* fields = (uint64_t*)object;
    uint64_t received = fields[0x280 / 8];   // bytes received

    if (received == ~0ull && fields[0x278 / 8] != 0)
        return 0.0f;

    uint64_t totalBytes = fields[0x278 / 8];
    if (totalBytes == 0)
        return 1.0f;

    float totalRate = (float)totalBytes;
    float receivedRate = (float)received;
    return 1.0f - totalRate / receivedRate;
}

// @f4 0x14269ea00
namespace ns_bnet_BaseFileDownloader_OnChunkDestruction {
class Owner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual int Busy();  // slot 10
};
struct Part {
    char pad00[8];
    void* current;  // 08
};
void bnet_Job_Abort(Owner* owner);

// When item is the current one: clears it and, unless the owner (0x148 before this part) is busy, runs bnet_Job_Abort.
void bnet_BaseFileDownloader_OnChunkDestruction(Part* part, void* item)
{
    if (item == part->current) {
        part->current = 0;
        Owner* owner = reinterpret_cast<Owner*>(reinterpret_cast<char*>(part) - 0x148);
        if (!owner->Busy()) {
            bnet_Job_Abort(owner);
        }
    }
}
}   // namespace ns_bnet_BaseFileDownloader_OnChunkDestruction

// @f4 0x14269ec30
namespace ns_bnet_BaseFileDownloader_UnsetFromChunk {
struct Lock {
    char pad00[0x10];
    char mutex[8];  // 10
};
struct Object {
    char pad00[0x150];
    void** target;          // 150
    Lock* lock;   // 158
};
void bnet_impl_Mutex_lock(void* mutex);
void bnet_impl_Mutex_unlock(void* mutex);

// Clears the target pointer under the object's lock (when it has one).
void bnet_BaseFileDownloader_UnsetFromChunk(Object* object)
{
    Lock* lock = object->lock;
    if (lock) {
        bnet_impl_Mutex_lock(lock->mutex);
    }
    if (object->target) {
        *object->target = 0;
    }
    if (lock) {
        bnet_impl_Mutex_unlock(lock->mutex);
    }
}
}   // namespace ns_bnet_BaseFileDownloader_UnsetFromChunk
