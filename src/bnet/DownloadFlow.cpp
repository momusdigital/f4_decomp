// Functions of bnet/DownloadFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <utility>
#include <atomic>
#include <intrin.h>
#include <new>
#include <cstdint>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <stdint.h>
#include "shared/Part.h"

// @f4 0x14261b9e0
namespace ns_bnet_DownloadFlow_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
struct BufferHolder {
  char buffers[0x40];
};
extern void ReleaseBlocks(BufferHolder *);
namespace bnet {
class Job {
public:
  virtual ~Job();
  std::atomic<long long> jobId;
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
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job>> {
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
} // namespace _impl
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct RefControl {
  virtual void Dispose() = 0;
  virtual void Release() = 0;
  long owners, weakOwners;
};
struct WeakConnection {
  void *connection;
  RefControl *control;
  ~WeakConnection() {
    RefControl *owner = control;
    if (owner && !_InterlockedDecrement(&owner->weakOwners))
      owner->Release();
  }
};
struct DownloadContext_bnet_CdpFileLocation_dtor {
  char state[0xd8];
  ~DownloadContext_bnet_CdpFileLocation_dtor();
};
struct DownloadBuffer {
  char storage[0x100400];
  bool inUse;
};
struct ScopedBuffer : BufferHolder {
  ~ScopedBuffer() { ReleaseBlocks(this); }
};
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void bnet_impl_Mutex_lock(void *);
extern void bnet_impl_Mutex_unlock(void *);
class TransferBuffer {
  unsigned char *first, *last, *limit;

public:
  void clear() {
    if (first - last)
      last = first;
  }
  ~TransferBuffer() {
    if (first) {
      bnet_impl_detail_ToValue_ctor_helper(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class DownloadFlow : public QueuedComposite,
                     public _impl::Observable<_impl::AsyncOperation, BNetError>,
                     public IDownloader {
public:
  char downloaderState[8];
  DownloadBuffer *buffer;
  bool ownsBuffer;
  char streamState[15];
  WeakConnection connection;
  DownloadContext_bnet_CdpFileLocation_dtor context;
  UniquePtr<void> request;
  char requestState[8];
  UniquePtr<void> stream;
  char streamInfo[8];
  UniquePtr<void> response;
  char fileState[0x14b0 - 0x2f0];
  UniquePtr<void> file;
  ScopedBuffer blocks;
  void **activeDownload;
  TransferBuffer pending;
  size_t offset;
  char transferStorage[0x101930 - 0x1528];
  OwnerLock *owner;
  virtual ~DownloadFlow();
};
// src: RTTI bnet::DownloadFlow
DownloadFlow::~DownloadFlow() {
  operationId = jobId.load();
  notify();
  OwnerLock *lock = owner;
  if (lock)
    bnet_impl_Mutex_lock(lock->mutex);
  if (activeDownload)
    *activeDownload = 0;
  if (lock)
    bnet_impl_Mutex_unlock(lock->mutex);
  lock = owner;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    bnet_impl_detail_ToValue_ctor_helper(lock);
  }
  if (ownsBuffer)
    buffer->inUse = false;
  pending.clear();
  offset = 0;
}
} // namespace bnet
}   // namespace ns_bnet_DownloadFlow_dtor

// @f4 0x14261c560
void bnet_impl_Mutex_lock(uint8_t *);
void bnet_impl_Mutex_unlock(uint8_t *);

void bnet_DownloadFlow_Cancel(int64_t a1)
{
    struct { int64_t v; } w_v1;

    w_v1.v = *(int64_t *)(a1 + 0x1017b8);
    if (w_v1.v != 0) {
        bnet_impl_Mutex_lock((uint8_t *)(w_v1.v + 0x10));
    }
    if (*(uint64_t **)(a1 + 5000) != (uint64_t *)0x0) {
        **(uint64_t **)(a1 + 5000) = 0;
        *(uint64_t *)(a1 + 5000) = 0;
    }
    if (w_v1.v != 0) {
        bnet_impl_Mutex_unlock((uint8_t *)(w_v1.v + 0x10));
    }
    if (1 < *(int *)(a1 + 0x148) - 2U) {
        *(uint32_t *)(a1 + 0x148) = 3;
        *(uint8_t *)(a1 + 0x1017c0) = 1;
    }
    return;
}

// @f4 0x14261c780
namespace ns_bnet_DownloadFlow_CompleteWithError {
// bnet_DownloadFlow_CompleteWithError: builds a download-flow record from its source descriptor.

struct FixedString {
    void Clear() {
        length = 0;
        chars[0] = 0;
    }

    uint64_t reserved;
    uint64_t length;
    char chars[0x200];
};

struct Owned {
    void* object;
    void (*destroy)(void*);

    ~Owned() {
        if (destroy)
            destroy(object);
    }
};

void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedString* target, const char* source, uint64_t count);
// The same handle, seen through its base type.
struct OwnedBase {
    void* object;
    void (*destroy)(void*);
    ~OwnedBase() {
        if (destroy)
            destroy(object);
    }
};
OwnedBase bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_FileChunk(Owned& source);

struct Provider {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual Owned Create() = 0;
};

struct Created {
    virtual void slot0() = 0;
    virtual void Complete() = 0;

    uint8_t reserved0[0x20];
    void* key;
    int firstValue;
    int secondValue;
    FixedString primary;
    FixedString secondary;
};

struct Hook {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void Invoke(const OwnedBase& owned) = 0;
};

inline void Deliver(Hook* const& hook, const OwnedBase& owned) {
    if (hook)
        hook->Invoke(owned);
    else
        static_cast<Created*>(owned.object)->Complete();
}
struct Source {
    int firstValue;
    int secondValue;
    FixedString primary;
    FixedString secondary;
};

struct Context {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Register(void* key) = 0;

    uint8_t reserved0[0x2a0];
    Hook* hook;
    Provider* provider;
    uint8_t reserved1[8];
    int state;

    void bnet_DownloadFlow_CompleteWithError(void* key, const Source* source);
};

void Context::bnet_DownloadFlow_CompleteWithError(void* key, const Source* source) {
        Owned owned = provider->Create();

        static_cast<Created*>(owned.object)->key = key;
        Created* record = static_cast<Created*>(owned.object);
        record->firstValue = source->firstValue;
        record->secondValue = source->secondValue;

        record->primary.Clear();
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(&record->primary, source->primary.chars, source->primary.length);

        record->secondary.Clear();
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(&record->secondary, source->secondary.chars, source->secondary.length);

        Register(key);
        state = 3;

        Deliver(hook, bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_FileChunk(owned));
}
}   // namespace ns_bnet_DownloadFlow_CompleteWithError

// @f4 0x14261c8a0
uint64_t bnet_DownloadFlow_CopyFromOverflow(int64_t a1,uint8_t *a2,uint64_t a3)
{
    uint64_t v1;
    int64_t v2;
    uint64_t _MaxCount;

    v1 = *(int64_t *)(a1 + 0x1520) - *(int64_t *)(a1 + 0x101928);
    if (v1 == 0) {
        return 0;
    }
    _MaxCount = a3;
    if (a3 > v1) {
        _MaxCount = v1;
    }
    v2 = *(int64_t *)(a1 + 0x1508);
    if (v2 == *(int64_t *)(a1 + 0x1510)) {
        v2 = a1 + 0x1528;
    }
    memcpy_s(a2,a3,(uint8_t *)(*(int64_t *)(a1 + 0x101928) + v2),_MaxCount);
    *(int64_t *)(a1 + 0x101928) = *(int64_t *)(a1 + 0x101928) + _MaxCount;
    return _MaxCount;
}

// @f4 0x14261ca00
namespace ns_bnet_DownloadFlow_CopyToOverflow {
// src: PDB 1.10.155
namespace bnet {
    namespace _impl {
        struct FixedVector {
            unsigned char* _Myfirst;
            unsigned char* _Mylast;
            unsigned char* _Myend;
            size_t m_size;
            unsigned char m_buffer[1049600];

            unsigned char* data() {
                return (_Myfirst == _Mylast) ? m_buffer : _Myfirst;
            }
        };
    }

    struct DownloadFlow {
        char pad1508[0x1508];
        _impl::FixedVector m_overflow;

        // src: PDB 1.10.155
        errno_t CopyToOverflow(const void* buffer, size_t count);
    };
}

extern void bnet_impl_FixedVector_resize_uchar_1049600(void* vector, size_t newSize); // src: PDB 1.10.155 bnet::_impl::FixedVector<uchar,1049600,1,bnet::_impl::StdAllocator<uchar>>::resize

// bnet::DownloadFlow::CopyToOverflow // src: PDB 1.10.155
errno_t bnet::DownloadFlow::CopyToOverflow(const void* buffer, size_t count)
{
    size_t oldSize = m_overflow.m_size;
    bnet_impl_FixedVector_resize_uchar_1049600(&m_overflow, oldSize + count);
    return memcpy_s(m_overflow.data() + oldSize, count, buffer, count);
}
}   // namespace ns_bnet_DownloadFlow_CopyToOverflow

// @f4 0x14261cc30
extern "C" uint32_t CryptLibrary_Encryptor_UpdateDecrypt(void* self, void* a, void* b);

extern "C" uint64_t bnet_DownloadFlow_Decrypt(void* self, void* a, void* b)
{
    uint32_t result = CryptLibrary_Encryptor_UpdateDecrypt(a, b, reinterpret_cast<uint8_t*>(self) + 0x2F0);
    uint64_t mask = (result != 0) ? 0x15000000000000ULL : 0ULL;
    return mask;
}

// @f4 0x14261cc70
uint64_t bnet_impl_Mutex_unlock(uint64_t);
uint64_t bnet_impl_Mutex_lock(uint64_t);

uint64_t bnet_DownloadFlow_DetachLastChunkSent(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x101930);
    if (!(value101 == 0)) {
        bnet_impl_Mutex_lock(value101 + 0x10);
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1500);
    if (!(value341 == 0)) {
        *reinterpret_cast<uint64_t*>(value341) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1500) = static_cast<uint64_t>(0);
    }
    if (value101 == 0) {
        return value341;
    } else {
        const uint64_t callResult671 = bnet_impl_Mutex_unlock(value101 + 0x10);
        return callResult671;
    }
}

// @f4 0x14261ccd0
namespace ns_bnet_DownloadFlow_DoIsCompleted {
struct Guard;
struct Record { unsigned __int64 fields[88]; unsigned int state; };
extern void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(Record*,Guard*);
extern bool bnet_detail_Composite_DoIsCompleted(Record*);
extern void bnet_impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(object,this); } ~Guard() { if(lock) bnet_impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_DownloadFlow_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=bnet_detail_Composite_DoIsCompleted(object); }
 return result && object->state == 3;
}
}   // namespace ns_bnet_DownloadFlow_DoIsCompleted

// @f4 0x14261d280
namespace ns_bnet_DownloadFlow_EndDecrypt {
struct Object {
    char unknown000[0x2f0];
    Part part;

    uint64_t bnet_DownloadFlow_EndDecrypt();
};

int CryptLibrary_Encryptor_CloseDecrypt(Part* part);

// The flag mask when the part reports set.
uint64_t Object::bnet_DownloadFlow_EndDecrypt()
{
    return CryptLibrary_Encryptor_CloseDecrypt(&part) ? 0x15000000000000ULL : 0;
}
}   // namespace ns_bnet_DownloadFlow_EndDecrypt

// @f4 0x14261d340
namespace ns_bnet_DownloadFlow_GetNextChunk {
extern "C" {
    void bnet_impl_Mutex_lock(void*);
    void bnet_impl_Mutex_unlock(void*);
    size_t bnet_DownloadFlow_CopyFromOverflow(void*, void*, size_t);
    void bnet_DownloadFlow_DownloadCdpChunk(void*);
    void bnet_DownloadFlow_SendChunk(void*);
    void bnet_DownloadFlow_SetFileTransferCompleted(void*);
}

namespace bnet {

struct LockObj {
    char pad00[0x10];
    char cs[0x28];
};

struct AutoLock {
    LockObj* lock;
    AutoLock(LockObj* l) : lock(l) {
        if (lock) {
            bnet_impl_Mutex_lock(lock->cs);
        }
    }
    ~AutoLock() {
        if (lock) {
            bnet_impl_Mutex_unlock(lock->cs);
        }
    }
};

struct IDownloader {
    virtual uint64_t Slot0(void* dst, size_t size) = 0;
};

struct DownloadFlowBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void f20(uint64_t);
    char pad008[0x198];
};

struct DownloadFlow : public DownloadFlowBase, public IDownloader {
    char pad1a8[0xe8];
    void* m_dst;
    size_t m_requested;
    size_t m_copied;
    char pad2a8[0x18];
    uint32_t m_state;
    char pad2c4[0x123c];
    void** m_handlePtr;
    char pad1508[0x18];
    size_t m_totalSize;
    char pad1528[0x100400];
    size_t m_offset;
    LockObj* m_lock;
    virtual uint64_t Slot0(void* dst, size_t size);
};

// src: RTTI (bnet::DownloadFlow, IDownloader virtual slot 0)
uint64_t DownloadFlow::Slot0(void* dst, size_t size) {
    if ((m_state & 0xFFFFFFFD) != 0) {
        uint64_t err = 0x17000000000002ULL;
        f20(err);
        return err;
    }
    DownloadFlow* self = static_cast<DownloadFlow*>(static_cast<DownloadFlowBase*>(this));
    {
        AutoLock guard(self->m_lock);
        if (self->m_handlePtr) {
            *self->m_handlePtr = 0;
            self->m_handlePtr = 0;
        }
    }
    m_dst = dst;
    m_requested = size;
    size_t copied = bnet_DownloadFlow_CopyFromOverflow(self, dst, size);
    m_copied = copied;
    if (copied != size && m_state != 2) {
        m_state = 1;
        bnet_DownloadFlow_DownloadCdpChunk(self);
        return 0;
    }
    if ((self->m_totalSize - self->m_offset) == 0 && m_state == 2) {
        bnet_DownloadFlow_SetFileTransferCompleted(self);
    }
    bnet_DownloadFlow_SendChunk(self);
    return 0;
}

}
}   // namespace ns_bnet_DownloadFlow_GetNextChunk

// @f4 0x14261d4c0
namespace ns_bnet_DownloadFlow_GetProgress {
namespace bnet {

// The object reached through DownloadFlow's transfer field.  src: reasoned name
struct DownloadProgress {
    uint64_t field_0;
    uint64_t total;
};

// bnet::DownloadFlow, virtual function slot 1.  src: RTTI (??_7DownloadFlow@bnet@@6B@)
struct DownloadFlow {
    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0a0;
    uint64_t field_0a8;
    uint64_t field_0b0;
    uint64_t field_0b8;
    uint64_t field_0c0;
    uint64_t field_0c8;
    uint64_t field_0d0;
    uint64_t field_0d8;
    uint64_t field_0e0;
    uint64_t field_0e8;
    uint64_t field_0f0;
    uint64_t field_0f8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    uint64_t field_138;
    uint64_t field_140;
    uint32_t state;
    uint32_t field_14c;
    DownloadProgress* progress;
    uint64_t field_158;
    uint64_t field_160;

    float GetProgress();
};

float DownloadFlow::GetProgress() {
    if (state - 2u > 1u) {
        DownloadProgress* p = progress;
        if (!p)
            return 0.0f;

        uint64_t total = p->total;
        if (!total)
            return 1.0f;

        uint64_t done = field_128 - field_160 + total;
        float ratio = (float)done / (float)total;
        if (ratio > 0.95f)
            return 0.95f;
        return ratio;
    }
    return 1.0f;
}

}  // namespace bnet
}   // namespace ns_bnet_DownloadFlow_GetProgress

// @f4 0x14261d630
extern "C" {
    bool bnet_DownloadFlow_IsLastCdpChunk(void* param_rcx);
}

struct InnerStruct {
    uint8_t unk00[0x1a8];
    uint64_t field_1a8;
};

struct OuterStruct {
    uint8_t unk00[0x14a8];
    uint64_t field_14a8;
};

extern "C" bool bnet_DownloadFlow_IsLastCdpChunk(void* param_rcx) {
    OuterStruct* self = (OuterStruct*)param_rcx;
    InnerStruct* inner = *(InnerStruct**)(self->unk00 + 0x2c8);
    uint64_t rdx = inner->field_1a8;
    rdx -= 1;

    bool result = (self->field_14a8 == rdx);
    return result;
}

// @f4 0x14261d650
// Reasoned: whether the read position (0x1520) has caught up with the write position (0x101928).
struct bnet_DownloadFlow_IsOverflowEmpty_Queue
{
    bool bnet_DownloadFlow_IsOverflowEmpty() const;

    uint8_t  unk000000[0x1520];
    volatile uint64_t readPosition; // 0x1520, advanced by the consumer thread
    uint8_t  unk001528[0x100400];
    uint64_t writePosition; // 0x101928
};

bool bnet_DownloadFlow_IsOverflowEmpty_Queue::bnet_DownloadFlow_IsOverflowEmpty() const
{
    return readPosition == writePosition ? true : false;
}

// @f4 0x14261d930
namespace ns_bnet_DownloadFlow_OnCdpChunkDownloaded {
extern void* bnet_FileChunk_UNKNOWN_SIZE;

struct Node
{
    uint8_t unk000[0x18];
    void* cell;
    void* type;
};

struct CountSource
{
    uint8_t unk000[0x1a8];
    uint64_t count;
};

typedef void (*Callback)(void*);

struct Record
{
    void* first;
    Callback second;
};

struct Block
{
    void* node;
    Callback callback;
};

struct Object
{
    uint8_t unk000[0x1b0];
    void* manager;
    uint8_t unk1b8[0xe0];
    uint64_t threshold;
    uint64_t position;
    uint8_t unk2a8[0x18];
    uint32_t mode;
    uint8_t unk2c4[4];
    CountSource* countSource;
    uint8_t unk2d0[0x20];
    uint8_t workState[0x11b8];
    uint64_t counter;
    Record pending;
    uint8_t cleanup[0x60];
    uint64_t flag1520;
};

void bnet_DownloadFlow_CompleteWithError(Object* object, uint64_t code, void* argument);
uint32_t CryptLibrary_Encryptor_UpdateDecrypt(void* manager, void* cell, uint8_t* workState);
uint64_t bnet_DownloadFlow_Decompress(Object* object, void* manager, void* cell);
uint32_t CryptLibrary_Encryptor_CloseDecrypt(uint8_t* workState);
void CryptLibrary_CompressorStream_Reset(uint8_t* cleanup);
void bnet_UniquePtr_bnet_FileChunk_reset(Record* pending);
void bnet_DownloadFlow_SetFileTransferCompleted(Object* object);
void bnet_DownloadFlow_SendChunk(Object* object);
void bnet_DownloadFlow_DownloadCdpChunk(Object* object);
void bnet_FileChunk_GetNextChunk(Node* node, void* manager, uint32_t flags);

void bnet_DownloadFlow_OnCdpChunkDownloaded(Object* object, void* unused, Block* entry, uint64_t code, void* argument)
{
    if (code)
        return bnet_DownloadFlow_CompleteWithError(object, code, argument);

    Record* pending = &object->pending;
    Callback saved = pending->second;
    pending->second = entry->callback;
    entry->callback = saved;
    void* previous = pending->first;
    pending->first = entry->node;
    entry->node = previous;
    if (entry->callback)
        entry->callback(previous);
    entry->node = 0;

    Node* firstNode = static_cast<Node*>(pending->first);
    void* cell = firstNode->cell;
    uint64_t result = CryptLibrary_Encryptor_UpdateDecrypt(object->manager, cell, object->workState)
        ? 0x15000000000000ull : 0ull;
    if (result)
        return bnet_DownloadFlow_CompleteWithError(object, result, argument);

    void* sharedCell = static_cast<Node*>(pending->first)->cell;
    uint64_t check = bnet_DownloadFlow_Decompress(object, object->manager, sharedCell);
    if (check)
        return bnet_DownloadFlow_CompleteWithError(object, check, argument);

    Node* checkNode = static_cast<Node*>(pending->first);
    bool empty = (checkNode->type == bnet_FileChunk_UNKNOWN_SIZE)
        ? (checkNode->cell == 0) : (checkNode->type == 0);
    if (empty)
    {
        uint64_t result2 = CryptLibrary_Encryptor_CloseDecrypt(object->workState)
            ? 0x15000000000000ull : 0ull;
        if (result2)
            return bnet_DownloadFlow_CompleteWithError(object, result2, argument);

        CryptLibrary_CompressorStream_Reset(object->cleanup);
        if (object->counter == object->countSource->count - 1)
        {
            if (!object->flag1520)
                bnet_DownloadFlow_SetFileTransferCompleted(object);
            object->mode = 2;
            bnet_DownloadFlow_SendChunk(object);
        }
        else
        {
            if (object->position >= object->threshold)
            {
                bnet_UniquePtr_bnet_FileChunk_reset(pending);
                ++object->counter;
                object->mode = 0;
                bnet_DownloadFlow_SendChunk(object);
            }
            else
            {
                bnet_UniquePtr_bnet_FileChunk_reset(pending);
                ++object->counter;
                bnet_DownloadFlow_DownloadCdpChunk(object);
            }
        }
    }
    else
    {
        if (object->position >= object->threshold)
        {
            object->mode = 0;
            bnet_DownloadFlow_SendChunk(object);
        }
        else
        {
            bnet_FileChunk_GetNextChunk(checkNode, object->manager, 0x100400);
        }
    }
}
}   // namespace ns_bnet_DownloadFlow_OnCdpChunkDownloaded

// @f4 0x14261db30
struct StateObject
{
    uint8_t unk00[0x120];
    uint32_t state;
    uint8_t unk124[0x1360 - 0x124];
    void* activeHandle;
    uint8_t unk1368[0x101798 - 0x1368];
    uint8_t flag;
};

void bnet_DownloadFlow_OnChunkDestruction(StateObject* object, void* handle)
{
    if (handle != object->activeHandle)
        return;

    uint32_t state = object->state;
    object->activeHandle = 0;

    uint32_t adjusted = state - 2;
    if (adjusted <= 1)
        return;

    object->state = 3;
    object->flag = 1;
}

// @f4 0x14261db70
extern unsigned char str_Download_stat_increment_failed_Server_me[];
extern unsigned char bnet_Logger_s_minSeverity[];
extern unsigned char bnet_Logger_s_maxDetail[];
extern bool bnet_Logger_s_logFct[];
void bnet_Logger_Log_bnet_BdkTestLogT(int, __int64, __int64, __int64) throw();
__forceinline void Help_1(__int64& v1002, unsigned int& v1003, __int64& v1004, __int64 v1001)
{
    v1002 = (__int64)((__int64)str_Download_stat_increment_failed_Server_me);
    v1003 = (unsigned int)((int)1);
    v1004 = (__int64)(v1001 + (__int64)552);
}

static __forceinline void Help_2(unsigned int& v1003, __int64& v1002, __int64& v1005, __int64& v1004)
{
    bnet_Logger_Log_bnet_BdkTestLogT((int)((int)(v1003)), (__int64)(v1002), (__int64)(v1005), (__int64)(v1004));
}

static __forceinline void Help_3(__int64& v1001, __int64& a4, __int64& v1002, unsigned int& v1003, __int64& v1004)
{
    v1001 = (__int64)((__int64)(a4));
    Help_1(v1002, v1003, v1004, v1001);
}

void bnet_DownloadFlow_OnDownloadStatIncremented(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4)
{

    {

      unsigned int v1003;

      __int64 v1002;
      {

        *(int*)((char*)((__int64)(a0)) + 704) = (int)((int)3);
        __int64 v1001;
        if ((__int64)(a3) != (__int64)0) {
            __int64 v1005;
            __int64 v1004;
            if ((__int64)(*(__int64*)bnet_Logger_s_logFct) != (__int64)0) {
                if ((int)(*(int*)bnet_Logger_s_minSeverity) <= (int)1) {
                    if ((int)(*(int*)bnet_Logger_s_maxDetail) >= (int)0) {
                        Help_3(v1001, a4, v1002, v1003, v1004);
                        v1005 = (__int64)(v1001 + (__int64)24);
                        {
                            unsigned int& v1003_in1 = v1003;
                            __int64& v1002_in1 = v1002;
                            __int64& v1005_in1 = v1005;
                            __int64& v1004_in1 = v1004;
                            bnet_Logger_Log_bnet_BdkTestLogT((int)((int)(v1003_in1)), (__int64)(v1002_in1), (__int64)(v1005_in1), (__int64)(v1004_in1));
                        }
                        return;
                    }
                }
            }
        }
      }
    }
    return;
}

// @f4 0x14261df40
struct Range1508 {
    uint64_t begin;
    uint64_t end;
    uint64_t unk10;
    uint64_t length;
};

struct Owner {
    uint8_t unk0000[0x1508];
    Range1508 range;
    uint8_t unk1528[0x101928 - 0x1528];
    uint64_t counter;
};

void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(Range1508* range, int flags);

void bnet_DownloadFlow_ResetOverflow(Owner* owner)
{
    Range1508* range = &owner->range;

    if (range->begin != range->end)
    {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(range, 0);
        range->length = range->end - range->begin;
        owner->counter = 0;
        return;
    }

    range->length = 0;
    owner->counter = 0;
}
