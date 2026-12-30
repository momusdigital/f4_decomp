// Functions of bnet/ChunkedUploadFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include <utility>
#include <stdarg.h>
#include <cstdarg>
#include <memory>
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x142616c70
namespace ns_bnet_ChunkedUploadFlow_dtor {
// Layouts follow the matched bnet::DownloadFlow destructor (submitted/0x14261b9e0) and the ChunkedUploadFlow members
// read by tried/0x1426177a0; only the members this destructor touches are named.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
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
  char compositeState[0xe8 - 0x20];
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
class QueueBuffer_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job {
  char elements[0x40];

public:
  ~QueueBuffer_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job();
};
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job> > {
  size_t cursor;
  QueueBuffer_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job buffers[2];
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
template <class Subject> class Observer {
public:
  void Release();
};
} // namespace _impl
class IUgcUploader {
public:
  virtual ~IUgcUploader() {}
};
struct RefControl {
  virtual void Dispose() = 0;
  virtual void Release() = 0;
  long owners, weakOwners;
};
struct WeakSession {
  void *session;
  RefControl *control;
  ~WeakSession() {
    RefControl *owner = control;
    if (owner && !_InterlockedDecrement(&owner->weakOwners))
      owner->Release();
  }
};
class ByteBuffer {
  unsigned char *first, *last, *limit;

public:
  ~ByteBuffer() {
    if (first) {
      bnet_impl_detail_ToValue_ctor_helper(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
// an optional value: trivially destructible storage, then the engaged flag the destructor clears
struct OptionalState {
  char storage[0x1c];
  bool engaged;
  ~OptionalState() {
    if (engaged)
      engaged = false;
  }
};
class UploadHandle : public _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > {
public:
  ~UploadHandle() { Release(); }
  char handleState[0x20];
};
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void bnet_impl_Mutex_lock(void *);
extern void bnet_impl_Mutex_unlock(void *);
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class ChunkedUploadFlow : public QueuedComposite,
                          public _impl::Observable<_impl::AsyncOperation, BNetError>,
                          public IUgcUploader {
public:
  char destination[8];        // +0x1a8
  WeakSession session;        // +0x1b0
  ByteBuffer contentType;     // +0x1c0
  OptionalState contentState; // +0x1d8
  ByteBuffer chunk;           // +0x1f8
  char chunkState[0x2a0 - 0x210];
  UploadHandle uploadHandle;  // +0x2a0
  char hash[0x340 - 0x2c0];
  UniquePtr<void> job;        // +0x340
  void **link;                // +0x350
  OwnerLock *owner;           // +0x358
  bool cancelled;             // +0x360
  long long requestId;        // +0x368
  virtual ~ChunkedUploadFlow();
};
// src: RTTI bnet::ChunkedUploadFlow
ChunkedUploadFlow::~ChunkedUploadFlow() {
  operationId = requestId;
  notify();
  OwnerLock *lock = owner;
  if (lock)
    bnet_impl_Mutex_lock(lock->mutex);
  if (link) {
    *link = 0;
    link = 0;
  }
  if (lock)
    bnet_impl_Mutex_unlock(lock->mutex);
  lock = owner;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    bnet_impl_detail_ToValue_ctor_helper(lock);
  }
}
} // namespace bnet
}   // namespace ns_bnet_ChunkedUploadFlow_dtor

// @f4 0x142617400
namespace ns_bnet_ChunkedUploadFlow_CompleteWithError {
struct Object {
  virtual void Destroy();
  virtual void Release();
};

struct Guard {
  Object* arg;
  void (*release)(void*);
  Guard(struct Factory* factory);
  Guard() {}
  ~Guard() {
    if (release) release(arg);
  }
};

// The task made from an item, on its way to the sink.
struct TaskGuard {
  Object* arg;
  void (*release)(void*);
  void Submit(struct Sink* sink);
  ~TaskGuard() {
    if (release) release(arg);
  }
};

void bnet_impl_detail_FixedString_Append_char_512_0_uint64(struct NameBuf* dst, const char* src, unsigned long long len);

struct NameBuf {
  void* data;
  unsigned long long length;
  bool owned;
};

struct Item {
  char pad0[0x28];
  void* owner;
  unsigned int a;
  unsigned int b;
  NameBuf name;
  char pad1[0x248 - 0x38 - sizeof(NameBuf)];
  NameBuf path;

};

struct Info {
  unsigned int a;
  unsigned int b;
  unsigned long long pad;
  unsigned long long nameLen;
  char name[0x208];
  unsigned long long pathLen;
  char path[1];
};

struct Factory {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Create(Guard* out);
};

struct Sink {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void Add(TaskGuard* h);
};

TaskGuard bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcChunkUploadResult(Guard* src);


struct Owner {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Set(void* p);
  char pad[0x2d0 - 8];
  Sink* sink;
  char pad2[0x340 - 0x2d8];
  Factory* factory;
  char pad3[0x361 - 0x348];
  bool flag;
  char pad4[6];
  void* ptr;
  void bnet_ChunkedUploadFlow_CompleteWithError(void* p, Info* info);
};

Guard::Guard(Factory* factory) {
  factory->Create(this);
}

void TaskGuard::Submit(Sink* sink) {
  if (sink)
    sink->Add(this);
  else
    arg->Release();
}

void Owner::bnet_ChunkedUploadFlow_CompleteWithError(void* p, Info* info) {
  ptr = p;
  Guard created(factory);
  Item* item = (Item*)created.arg;
  item->owner = p;
  item = (Item*)created.arg;
  item->a = info->a;
  item->b = info->b;
  NameBuf* name = &item->name;
  name->length = 0;
  name->owned = false;
  bnet_impl_detail_FixedString_Append_char_512_0_uint64(name, info->name, info->nameLen);
  NameBuf* path = &item->path;
  path->length = 0;
  path->owned = false;
  bnet_impl_detail_FixedString_Append_char_512_0_uint64(path, info->path, info->pathLen);
  Set(p);
  bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcChunkUploadResult(&created).Submit(sink);
  flag = true;
}
}   // namespace ns_bnet_ChunkedUploadFlow_CompleteWithError

// @f4 0x142617520
namespace ns_bnet_ChunkedUploadFlow_DetachResult {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

struct Cls_142617520 {
    uint8_t unk00[0x350];
    void** ptr350;
    void* ptr358;
};

extern "C" void bnet_ChunkedUploadFlow_DetachResult(Cls_142617520* self)
{
    void* rbx = self->ptr358;
    if (rbx != nullptr) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
    void** rax = self->ptr350;
    if (rax != nullptr) {
        *rax = nullptr;
        self->ptr350 = nullptr;
    }
    if (rbx != nullptr) {
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
}
}   // namespace ns_bnet_ChunkedUploadFlow_DetachResult

// @f4 0x142617590
namespace ns_bnet_ChunkedUploadFlow_DoIsCompleted {
struct Object
{
    uint8_t pad0[0x361];
    unsigned char m361;
};

void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(void*, void*);
unsigned char bnet_detail_Composite_DoIsCompleted(void*);
void bnet_impl_WinSRWMutex_unlock_shared(void*);

struct LockGuard
{
    void* mLock;

    LockGuard(void* owner) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(owner, &mLock); }
    ~LockGuard() { if (mLock != 0) bnet_impl_WinSRWMutex_unlock_shared(mLock); }
};

bool bnet_ChunkedUploadFlow_DoIsCompleted(Object* apArg1)
{
    if (apArg1->m361 != 0)
    {
        unsigned char result;
        {
            LockGuard guard(apArg1);
            result = bnet_detail_Composite_DoIsCompleted(apArg1);
        }
        if (result != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_bnet_ChunkedUploadFlow_DoIsCompleted

// @f4 0x1426176f0
extern const float real_3f800000;
extern const float real_3f733333;

struct LoadTimer {
    float bnet_AsyncOperationProxy_GetProgress();
};

struct LoadProgress {
    float bnet_ChunkedUploadFlow_GetProgress();

    uint8_t unk00[0x120];
    uint64_t loaded;
    LoadTimer timer;
    uint8_t unk129[0x1f];
    uint64_t total;
    uint64_t base;
    uint8_t unk158[0x91];
    bool finished;
};

// Fraction of loading done, capped at the maximum.
float LoadProgress::bnet_ChunkedUploadFlow_GetProgress() {
    if (finished) {
        return real_3f800000;
    }
    float progress = (timer.bnet_AsyncOperationProxy_GetProgress() * static_cast<float>(loaded) + static_cast<float>(base)) / static_cast<float>(total);
    if (progress > real_3f733333) {
        progress = real_3f733333;
    }
    return progress;
}

// @f4 0x142618040
namespace ns_bnet_ChunkedUploadFlow_OnCurrentUploadCancelled {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);

// Every type below is a private stand-in whose layout is read off the listing (offsets and vtable slots the function
// touches), in the shape of the matched bnet flows (submitted 0x142615090) and the parked sibling tried/0x1426177a0.
namespace bnet_std {
struct void_t {};
}
namespace bnet {
// 64-bit: the listing stores the error register whole (mov qword) into two u64 fields
enum BNetError : unsigned long long { BNetErrorNone };

struct FixedString512 {
    size_t capacity, length;
    char text[512];
    void assign(const FixedString512 &source);
};
class HttpResponseInfo {
public:
    int status;
    int serverCode;
    FixedString512 headers;
    FixedString512 message;
    HttpResponseInfo &operator=(const HttpResponseInfo &other) {
        status = other.status;
        serverCode = other.serverCode;
        headers.assign(other.headers);
        message.assign(other.message);
        return *this;
    }
};

// an owning pointer with its deleter, as the bnet jobs and callbacks are passed around
template <class T> struct Owned {
    T *p;
    void (*destroy)(void *);
    void Reset() {
        if (destroy)
            destroy(p);
        p = 0;
    }
    Owned &operator=(Owned &&other) {
        void (*d)(void *) = destroy;
        destroy = other.destroy;
        other.destroy = d;
        T *q = p;
        p = other.p;
        other.p = q;
        other.Reset();
        return *this;
    }
    ~Owned() { Reset(); }
};

struct Job;
struct UploadCallback {
    virtual ~UploadCallback();
    long long id;
    bool started;
    Owned<Job> job;
    BNetError error;
    HttpResponseInfo info;
    void Start(Owned<Job> &&pending) {
        started = true;
        job = static_cast<Owned<Job> &&>(pending);
    }
};
struct CallbackFactory {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual Owned<UploadCallback> Create();
};
struct Runnable {
    virtual ~Runnable();
    virtual void Run();
};
struct Dispatcher {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void Post(const Owned<Runnable> &task);
};
struct Lock {
    char lockState[0x10];
};
struct LockedOwner {
    void *vtable;
    long refs;
    char pad0c[4];
    Lock lock;  // +0x10
};
struct Link {
    void *back;
};
// the cancel request the flow hands to its job wrapper
struct CancelRequest {
    void *first;
    int kind;
    void *second;
    unsigned long long chunkSize;
    LockedOwner *owner;
    CancelRequest(unsigned long long size, LockedOwner *o) : first(0), kind(2), second(0), chunkSize(size), owner(o) {
        _InterlockedExchangeAdd(&o->refs, 1);
    }
};

} // namespace bnet

extern void bnet_impl_Mutex_lock(bnet::Lock *);
extern void bnet_impl_Mutex_unlock(bnet::Lock *);
extern bnet::Owned<bnet::Job> bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult(bnet::CancelRequest *);
extern bnet::Owned<bnet::Runnable> bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcChunkUploadResult(const bnet::Owned<bnet::UploadCallback> &);
extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(bnet::FixedString512 *, const char *, size_t);

namespace bnet {

struct Guard {
    LockedOwner *held;
    Guard(LockedOwner *o) : held(o) {
        if (held)
            bnet_impl_Mutex_lock(&held->lock);
    }
    ~Guard() {
        if (held)
            bnet_impl_Mutex_unlock(&held->lock);
    }
};

class ChunkedUploadFlow {
public:
    char flowState[0x288];
    unsigned long long chunkSize;   // +0x288
    char pad290[0x2d0 - 0x290];
    Dispatcher *dispatcher;         // +0x2d0
    char pad2d8[0x340 - 0x2d8];
    CallbackFactory *factory;       // +0x340
    char pad348[8];
    Link *link;                     // +0x350
    LockedOwner *owner;             // +0x358
    bool cancelled;                 // +0x360
    bool finished;                  // +0x361
    BNetError lastError;            // +0x368
private:
    void Dispatch(const Owned<Runnable> &task) {
        if (dispatcher)
            dispatcher->Post(task);
        else
            task.p->Run();
    }
    void OnCurrentUploadCancelled(unsigned long long, bnet_std::void_t &&, BNetError, const HttpResponseInfo &);
};

inline void FixedString512::assign(const FixedString512 &source) {
    length = 0;
    text[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, source.text, source.length);
}

// src: PC_PDB_2019 0x142618040 (bnet::ChunkedUploadFlow::OnCurrentUploadCancelled)
void ChunkedUploadFlow::OnCurrentUploadCancelled(unsigned long long, bnet_std::void_t &&, BNetError aError,
                                                 const HttpResponseInfo &info) {
    lastError = aError;
    Owned<UploadCallback> callback = factory->Create();
    callback.p->info = info;
    callback.p->error = aError;
    {
        Guard guard(owner);
        if (link) {
            link->back = 0;
            link = 0;
        }
    }
    callback.p->Start(bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult(new (bnet_impl_Memory_s_allocator(sizeof(CancelRequest))) CancelRequest(chunkSize, owner)));
    Dispatch(bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcChunkUploadResult(callback));
    finished = true;
}
} // namespace bnet
}   // namespace ns_bnet_ChunkedUploadFlow_OnCurrentUploadCancelled

// @f4 0x142618280
namespace ns_bnet_ChunkedUploadFlow_OnFileCompleted {
// src: PDB 1.10.155 - bnet::ChunkedUploadFlow::OnFileCompleted

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

struct Watched {
    void* unk00;
    long refCount;
    uint32_t reserved;
    uint8_t unk10[8];
};

struct StateNode {
    void* unk00;
    void* unk08;
    uint8_t active;
    uint8_t unk11[7];
    void* item;
    void (*pendingRelease)(void*);
};

struct ObjectGuard {
    void* object;
    void (*destroy)(void*);
    ~ObjectGuard() { if (destroy) destroy(object); }
};

struct Pending {
    void* item;
    void (*release)(void*);
};

struct Change {
    Change() { }
    void* target;
    uint32_t unk08;
    void* unk10;
    void* unk18;
    Watched* watched;
};

struct Provider {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual ObjectGuard getObject();
};

struct Handler {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void handle(void* result);
};

struct ResultObject {
    virtual void unk00();
    virtual void unk08();
};

void bnet_ChunkedUploadFlow_CompleteWithError(void* context, void* arg4, void* arg5);
void bnet_Callback_SetStatus_UgcChunkUploadResult(void* object, void* arg5);
void bnet_impl_Mutex_lock(void* data);
void bnet_impl_Mutex_unlock(void* data);
void* bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult(ObjectGuard* guard, void* object);
ObjectGuard bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcChunkUploadResult(void** object);

struct Context {
    uint8_t unk000[0x1a0];
    void* unk1a0;
    uint8_t unk1a8[0xd8];
    void* unk280;
    void* unk288;
    uint8_t unk290[0x40];
    Handler* handler;
    uint8_t unk2d8[0x68];
    Provider* provider;
    uint8_t unk348[8];
    Change* change;
    Watched* watched;
    uint8_t unk360;
    uint8_t flag361;
};


static inline void dispatchResult(Context* context, const ObjectGuard& res)
{
    if (context->handler)
        context->handler->handle((void*)&res);
    else
    {
        ResultObject* resultObject = (ResultObject*)res.object;
        resultObject->unk08();
    }
}

void bnet_ChunkedUploadFlow_OnFileCompleted(Context* context, void* arg2, void* arg3, void* arg4, void* arg5)
{
    if (arg4)
    {
        bnet_ChunkedUploadFlow_CompleteWithError(context, arg4, arg5);
    }
    else
    {
        ObjectGuard state = context->provider->getObject();
        bnet_Callback_SetStatus_UgcChunkUploadResult(state.object, arg5);

        struct WRef { Watched* p; };
        WRef w = { context->watched };
        if (w.p)
            bnet_impl_Mutex_lock(w.p->unk10);

        Change* previous = context->change;
        if (previous)
        {
            previous->target = 0;
            context->change = 0;
        }

        if (w.p)
            bnet_impl_Mutex_unlock(w.p->unk10);

        void* mem = bnet_impl_Memory_s_allocator(0x28);
        Change* change = mem ? new (mem) Change() : 0;
        if (change)
        {
            void* t = &context->unk1a0;
            Watched* wp = context->watched;
            void* b = context->unk288;
            void* a = context->unk280;
            change->target = t;
            change->unk08 = 0;
            change->unk10 = a;
            change->unk18 = b;
            change->watched = wp;
            _InterlockedExchangeAdd(&wp->refCount, 1);
        }
        context->change = change;

        {
            ObjectGuard pendingGuard;
            Pending* pending = (Pending*)bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult(&pendingGuard, change);
            StateNode* node = (StateNode*)state.object;
            node->active = NVAPI_ACTIVE;

            void (*oldRelease)(void*) = node->pendingRelease;
            node->pendingRelease = pending->release;
            pending->release = oldRelease;

            void* oldItem = node->item;
            node->item = pending->item;
            pending->item = oldItem;

            void (*release)(void*) = pending->release;
            if (release)
                release(oldItem);
            pending->item = 0;
        }

        dispatchResult(context, bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcChunkUploadResult(&state.object));
    }

    context->flag361 = 1;
}
}   // namespace ns_bnet_ChunkedUploadFlow_OnFileCompleted

// @f4 0x142618440
struct Request;

struct Primary
{
    virtual void v0();
};

struct Flow
{
    void bnet_ChunkedUploadFlow_OnResultDestruction(Request* req);

    char pad[0x1b0];
    Request* pending;     // 0x1b0
    char pad2[0x1c1 - 0x1b8];
    bool done;                      // 0x1c1
};

void Flow::bnet_ChunkedUploadFlow_OnResultDestruction(Request* req)
{
    if (pending && req == pending && !done)
    {
        Primary* p = (Primary*)((char*)this - 0x28);
        p->v0();
    }
    pending = 0;
}

// @f4 0x142618a10
namespace ns_bnet_ChunkedUploadFlow_UploadNextChunk {
namespace bnet
{
// src: reasoned layout view beginning at the secondary IUgcUploader vtable
struct ChunkedUploadView
{
    const void* uploaderVtable;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;

    // src: reasoned from the upload range and requested chunk size
    uint64_t chunkOffset;
    uint64_t chunkSize;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t uploadSize;
    uint64_t uploadedBytes;

    void bnet_ChunkedUploadFlow_UploadNextChunk(uint64_t uploadOffset, uint64_t maxChunkSize);
};

// src: RTTI
struct ChunkedUploadFlow
{
    const void* jobVtable;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    ChunkedUploadView uploader;

    void InternalUploadNextChunk();
};

// src: RTTI (uploader virtual function)
void ChunkedUploadView::bnet_ChunkedUploadFlow_UploadNextChunk(uint64_t uploadOffset, uint64_t maxChunkSize)
{
    chunkOffset = uploadOffset;
    ChunkedUploadFlow* flow = reinterpret_cast<ChunkedUploadFlow*>(
        reinterpret_cast<char*>(this) - offsetof(ChunkedUploadFlow, uploader));
    const uint64_t remainingBytes = flow->uploader.uploadSize - flow->uploader.uploadedBytes;
    const uint64_t chunkLimit = maxChunkSize;
    const uint64_t* selectedSize;
    if (remainingBytes < chunkLimit)
        selectedSize = &remainingBytes;
    else
        selectedSize = &chunkLimit;
    chunkSize = *selectedSize;
    return flow->InternalUploadNextChunk();
}
}
}   // namespace ns_bnet_ChunkedUploadFlow_UploadNextChunk
