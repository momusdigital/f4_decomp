// Functions of bsresource/BSResourceCacheDrive in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSource.h"
#include <Windows.h>
#include <cstring>
#include <string.h>

// @f4 0x141b887e0  bsresource/BSResourceCacheDrive.cpp:688
namespace ns_BSResource_CacheDrive_RegisterTask {
// src: checked FO4 owned-reference replacement reference. Target worker wait/start flow, count50, constructor and virtual slots recovered independently.
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct CacheDrive;struct Request;struct Task{virtual void v0();virtual void Complete(unsigned,void*);};extern const char str_BSResource_CacheDrive_thread[];
struct Impl{virtual void DeleteThis(unsigned);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;long count;unsigned field54;void* field58;HANDLE handle;Task* task;unsigned field70,token;void* field78;void* field80;void* field88;void* field90;Impl(CacheDrive*,Request*,unsigned);void BSThread_Initialize(unsigned,const char*);};
struct CacheDrive{void* field0;void* field8;Impl* worker;void* field18;void* field20;unsigned field28;unsigned char field2c;bool enabled;bool BSResource_CacheDrive_RegisterTask(Request*,unsigned);};
bool CacheDrive::BSResource_CacheDrive_RegisterTask(Request* arspTask,unsigned auiPriority){if(worker)WaitForSingleObject(worker->handle,INFINITE);if(enabled){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(Impl),0,false);Impl* result=memory?new(memory)Impl(this,arspTask,auiPriority):0;Impl* old=worker;if(result!=old){if(result)_InterlockedIncrement(&result->count);worker=result;if(old&&_InterlockedExchangeAdd(&old->count,-1)-1==0)old->DeleteThis(1);}Impl* p=worker;p->BSThread_Initialize(0x4000,str_BSResource_CacheDrive_thread);if(p->token!=0xffffffffu)p->task->Complete(p->token,&p->field78);}return enabled;}
}   // namespace ns_BSResource_CacheDrive_RegisterTask

// @f4 0x141b88d20  bsresource/BSResourceCacheDrive.cpp:1493
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSResource_CacheDrive_Task_ValidateFiles {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template<class T, template<class> class RefCount> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    struct Info
    {
        FILETIME ModifyTime;
        FILETIME CreateTime;
        uint64_t uiFileSize;
    };

    enum ErrorCode : int;
    class LocationTraverser;

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual ErrorCode DoGetInfo(Info& arInfo);
    };

    class Stream : public StreamBase {};
    class AsyncStream : public StreamBase {};

    class Location
    {
    public:
        virtual ~Location();
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        virtual void UnknownVirtual30();
        virtual ErrorCode DoGetInfo(const char* apPath, Info& arResult, LocationTraverser* apTraverser);
        virtual ErrorCode DoDelete(const char* apPath);

        bool bMounted;
    };

    class LooseFileLocation : public Location
    {
    public:
        BSFixedString Prefix;
        unsigned int uiMinimumAsyncPacketSize;
        bool bAsyncSupported;
    };

    class CacheEvent
    {
    public:
        unsigned int uiUnknown00;  // meaning unknown
        const BSFixedString* pUnknown08;  // meaning unknown
        float fUnknown10;  // meaning unknown
        const BSFixedString* pUnknown18;  // meaning unknown
    };

    class CacheDrive : public Location
    {
    public:
        static void VMessage(const char* apFormat, ...);

        class Op : public BSIntrusiveRefCounted
        {
        public:
            virtual ~Op();

            uint64_t uiUnknown10;  // meaning unknown
            BSFixedString sUnknown18;  // meaning unknown
            AsyncStream* pUnknown20;  // meaning unknown
            Stream* pUnknown28;  // meaning unknown
            Location& rUnknown30;  // meaning unknown
            StreamBase* pUnknown38;  // meaning unknown
            unsigned int uiUnknown40;  // meaning unknown
        };

        struct ValidateContext
        {
            uint64_t uiPartitionFreeSpace[2];  // Partition counters in the recorded layout.
            LooseFileLocation* pPartitionsA[2];
            CacheDrive& rCacheDrive;
            uint64_t uiTotalSize;
            uint64_t uiInitialTargetPriority;
            bool bFullyCached;
        };

        class Task;

        // Fields initialized by the CacheDrive constructor.
        uint64_t uiUnknown10;  // meaning unknown
        unsigned int uiUnknown18;  // meaning unknown
        LooseFileLocation* pUnknown20;  // meaning unknown
        unsigned int uiUnknown28;  // meaning unknown
    };
}

template<>
class BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSResource::CacheDrive::Op* pPtr;
};

typedef BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> CacheOpPointer;

template<>
class BSTArray<CacheOpPointer, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

template<>
class BSTEventSource<BSResource::CacheEvent>
{
public:
    void Notify(const BSResource::CacheEvent& arEvent);
};

class BSResource::CacheDrive::Task : public BSIntrusiveRefCounted
{
public:
    virtual ~Task();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18(uint64_t auiTotal);

    bool ValidateFiles(ValidateContext& arCtx);

private:
    static bool InfoEqual(const Info& arCached, const Info& arSource);
    static void OnValid(const CacheOpPointer& arOp, CacheDrive& arDrive);
    BSTArray<CacheOpPointer, BSTArrayHeapAllocator> Ops;
};

extern "C" BSTEventSource<BSResource::CacheEvent> BSResource_CacheEventSource;
extern "C" const char str_VALIDATE_InvalidSource_s[];
extern "C" const char str_VALIDATE_AlreadyCached_on_partition_u_s[];
extern "C" const char str_VALIDATE_Removed_from_partition_u_s[];

extern "C" const char str_empty[];

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(str_empty);
    return empty;
}

// src: PC_PDB_2019 0x141b88d20
bool BSResource::CacheDrive::Task::ValidateFiles(ValidateContext& arCtx)
{
    Info sourceInfo;
    sourceInfo.uiFileSize = 0;
    memset(&sourceInfo.ModifyTime, 0, sizeof(sourceInfo.ModifyTime));
    memset(&sourceInfo.CreateTime, 0, sizeof(sourceInfo.CreateTime));
    Info cachedInfo;
    cachedInfo.uiFileSize = 0;
    memset(&cachedInfo.ModifyTime, 0, sizeof(cachedInfo.ModifyTime));
    memset(&cachedInfo.CreateTime, 0, sizeof(cachedInfo.CreateTime));
    BSTArray<CacheOpPointer, BSTArrayHeapAllocator>& rOps = Ops;
    CacheOpPointer* pOp = rOps.size == 0 ? nullptr : static_cast<CacheOpPointer*>(rOps.data);
    uint64_t uiTotal = 0;
    arCtx.bFullyCached = false;
    bool bFoundCachedFile = false;

    while (pOp != (rOps.size == 0 ? nullptr : static_cast<CacheOpPointer*>(rOps.data) + rOps.size))
    {
        StreamBase* pStream = pOp->pPtr->pUnknown20;
        if (!pStream)
            pStream = pOp->pPtr->pUnknown28;

        if (pStream && pStream->DoGetInfo(sourceInfo) == 0)
        {
            bool bCached = false;
            const unsigned int uiCount = arCtx.rCacheDrive.uiUnknown28;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                LooseFileLocation* pPartition = i < arCtx.rCacheDrive.uiUnknown28 ? arCtx.rCacheDrive.pUnknown20 + i : nullptr;
                if (!bCached)
                {
                    const char* pCachePath = pOp->pPtr->sUnknown18.QString();
                    if (pPartition->DoGetInfo(pCachePath, cachedInfo, nullptr) == 0 &&
                        InfoEqual(cachedInfo, sourceInfo) && cachedInfo.uiFileSize == sourceInfo.uiFileSize)
                    {
                        VMessage(str_VALIDATE_AlreadyCached_on_partition_u_s, i, pOp->pPtr->sUnknown18.QString());
                        OnValid(*pOp, arCtx.rCacheDrive);

                        CacheEvent event;
                        event.uiUnknown00 = 3;
                        event.pUnknown08 = &pOp->pPtr->sUnknown18;
                        event.fUnknown10 = 100.0f;
                        event.pUnknown18 = &pPartition->Prefix;
                        BSResource_CacheEventSource.Notify(event);
                        bCached = true;
                        bFoundCachedFile = true;
                        continue;
                    }
                }
                const char* pPath = pOp->pPtr->sUnknown18.QString();
                if (pPartition->DoDelete(pPath) == 0)
                    VMessage(str_VALIDATE_Removed_from_partition_u_s, i, pOp->pPtr->sUnknown18.QString());
            }
            if (bCached)
            {
                const unsigned int uiIndex = static_cast<unsigned int>(pOp - static_cast<CacheOpPointer*>(rOps.data));
                rOps.Remove(uiIndex, 1);
                pOp = rOps.size == 0 ? nullptr : static_cast<CacheOpPointer*>(rOps.data) + uiIndex;
                arCtx.uiTotalSize -= sourceInfo.uiFileSize;
                continue;
            }
            if (pOp->pPtr->uiUnknown40 < arCtx.uiInitialTargetPriority)
                uiTotal += sourceInfo.uiFileSize;
            pOp->pPtr->uiUnknown10 = sourceInfo.uiFileSize;
            ++pOp;
        }
        else
        {
            VMessage(str_VALIDATE_InvalidSource_s, pOp->pPtr->sUnknown18.QString());
            const unsigned int uiCount = arCtx.rCacheDrive.uiUnknown28;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                const char* pPath = pOp->pPtr->sUnknown18.QString();
                LooseFileLocation* pPartition = i < arCtx.rCacheDrive.uiUnknown28 ? arCtx.rCacheDrive.pUnknown20 + i : nullptr;
                pPartition->DoDelete(pPath);
            }
            const unsigned int uiIndex = static_cast<unsigned int>(pOp - static_cast<CacheOpPointer*>(rOps.data));
            rOps.Remove(uiIndex, 1);
            pOp = rOps.size == 0 ? nullptr : static_cast<CacheOpPointer*>(rOps.data) + uiIndex;
            arCtx.uiTotalSize -= sourceInfo.uiFileSize;
        }
    }

    const bool bHasOps = Ops.size != 0;
    if (!bHasOps)
    {
        if (bFoundCachedFile)
            arCtx.bFullyCached = true;

        const BSFixedString& rPath = BSShaderDataEmptyPath();
        const BSFixedString& rPrefix = BSShaderDataEmptyPath();
        CacheEvent event;
        event.uiUnknown00 = 4;
        event.pUnknown08 = &rPath;
        event.fUnknown10 = 0.0f;
        event.pUnknown18 = &rPrefix;
        BSResource_CacheEventSource.Notify(event);
    }
    UnknownVirtual18(uiTotal);
    return bHasOps;
}
}   // namespace ns_BSResource_CacheDrive_Task_ValidateFiles
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141b89290  bsresource/BSResourceCacheDrive.cpp:1654
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSResource_CacheDrive_Task_Cache {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

typedef unsigned __int64 ByteCount;
struct _FILETIME {
  unsigned long dwLowDateTime, dwHighDateTime;
};
extern const char str_empty[], str_Begin_AsyncCopy_s[], str_Begin_StandardCopy_s[], str_Copy_Failed_s[];
inline const BSFixedString &BSShaderDataEmptyPath() {
  static BSFixedString empty(str_empty);
  return empty;
}
extern void BSResource_MakeDirectoryTree(const BSFixedString &, BSFixedString &);
extern int BSSystemFile_SetTime(const char *, const _FILETIME *, const _FILETIME *, const _FILETIME *);

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && !old->DecRef())
      old->DeleteThis(1);
  }
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
  void reset() {
    T *old = pPtr;
    if (old) {
      pPtr = 0;
      if (!old->DecRef())
        old->DeleteThis(1);
    }
  }
};

extern const char str_Copy_error_s[], str_OnComplete_s[];

extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
namespace BSResource {
enum ErrorCode { Success, CopyFailed = 3 };
struct Info {
  _FILETIME modifyTime, createTime;
  ByteCount size;
  Info() : modifyTime(), createTime(), size(0) {}
};
class StreamBase {
public:
  // Slot zero takes a deletion flag of one when the last stream reference drops.
  virtual void DeleteThis(unsigned flags) = 0;
  virtual ErrorCode DoOpen() = 0;
  virtual void DoClose() = 0;
  virtual ByteCount DoGetKey() const = 0;
  virtual ErrorCode DoGetInfo(Info &) = 0;
  unsigned totalSize;
  long flags;
  ErrorCode Open() {
    long prior;
    do {
      prior = flags;
    } while (_InterlockedCompareExchange(&flags, prior | 8, prior) != prior);
    return DoOpen();
  }
  void Close() {
    long prior;
    do {
      prior = flags;
    } while (_InterlockedCompareExchange(&flags, prior & ~14L, prior) != prior);
    DoClose();
  }
  void IncRef() {
    long prior, current = flags;
    do {
      prior = current;
      current = _InterlockedCompareExchange(&flags, prior + 0x1000, prior);
    } while (current != prior);
  }
  unsigned DecRef() {
    long prior, next, current = flags;
    do {
      prior = current;
      next = prior - 0x1000;
      current = _InterlockedCompareExchange(&flags, next, prior);
    } while (current != prior);
    return next & 0xfffff000;
  }
};
class Stream : public StreamBase {
public:
  virtual void DoClone(BSTSmartPointer<Stream> &) const = 0;
  virtual ErrorCode DoRead(void *, ByteCount, ByteCount &) = 0;
  virtual ErrorCode DoReadAt(void *, ByteCount, ByteCount, ByteCount &) = 0;
  virtual ErrorCode DoWrite(const void *, ByteCount, ByteCount &) = 0;
};
class AsyncStream : public StreamBase {};
class Location {
public:
  virtual ~Location();
  virtual ErrorCode DoMount() = 0;
  virtual void DoUnmount() = 0;
  virtual ErrorCode DoCreateStream(const char *, BSTSmartPointer<Stream> &, Location *&, bool,
                                   Location *) = 0;
  virtual ErrorCode DoCreateAsyncStream(const char *, BSTSmartPointer<AsyncStream> &, Location *&, bool,
                                        Location *) = 0;
  virtual void DoTraversePrefix() = 0;
  virtual void DoGetInfo() = 0;
  virtual void DoGetInfoByID() = 0;
  virtual ErrorCode DoDelete(const char *) = 0;
  unsigned flags;
  bool CreateStream(const char *path, BSTSmartPointer<Stream> &dest) {
    Location *location = 0;
    return path && DoCreateStream(path, dest, location, true, 0) == Success;
  }
  bool CreateAsyncStream(const char *path, BSTSmartPointer<AsyncStream> &dest) {
    Location *location = 0;
    return path && DoCreateAsyncStream(path, dest, location, true, 0) == Success;
  }
};
class LooseFileLocation : public Location {
public:
  BSFixedString prefix;
};
// The copy functors reload their stream on final release. Destination handles retain the original
// pointer.
template <class T> struct StreamRef {
  T *pPtr;
  T *operator->() const { return pPtr; }
  StreamRef(const BSTSmartPointer<T> &src) : pPtr(src) {
    if (pPtr)
      pPtr->IncRef();
  }
  ~StreamRef() {
    if (pPtr && !pPtr->DecRef())
      pPtr->DeleteThis(1);
  }
};
struct AsyncFunctor {
  StreamRef<AsyncStream> spStream;
  ByteCount uiFileSize;
  mutable ByteCount uiStreamPos;
  AsyncFunctor(const BSTSmartPointer<AsyncStream> &src, ByteCount size)
      : spStream(src), uiFileSize(size), uiStreamPos(0) {}
};
struct StandardFunctor {
  StreamRef<Stream> spStream;
  ByteCount uiFileSize;
  // Successive synchronous functors occupy 24 bytes. Only the first 16 are written.
  ByteCount reserved;
  StandardFunctor(const BSTSmartPointer<Stream> &src, ByteCount size)
      : spStream(src), uiFileSize(size) {}
};
class CacheEvent {
public:
  enum Type { Finished = 4 };
  Type type;
  const BSFixedString &path;
  float progress;
  const BSFixedString &prefix;
  CacheEvent(Type eventType, const BSFixedString &name, float amount, const BSFixedString &base)
      : type(eventType), path(name), progress(amount), prefix(base) {}
};
extern BSTEventSource<CacheEvent> BSResource_CacheEventSource;
extern void BSTEventSource_BSResource_CacheEvent_Notify(BSTEventSource<CacheEvent> *, const CacheEvent &);
class CacheDrive : public Location {
public:
  void FlushCache();
  static void VMessage(const char *, ...);
  struct CacheContext {
    CacheDrive &rCacheDrive;
    void *pScrapHeap;
    char *pBuffer;
    unsigned uiBufferSize;
    void *spTask;
    unsigned uiInitialTargetPriority;
    unsigned &ruiCurrentPriority;
    void *PauseEvent, *BlockingMutex;
    volatile long &ruiPauseFlags;
    __forceinline void TestProgress() {
      if (ruiPauseFlags & 1) {
        {
          auto &flags = ruiPauseFlags;
          long prior;
          do {
            prior = flags;
          } while (_InterlockedCompareExchange(&flags, prior | 2, prior) != prior);
        }
        ReleaseMutex(BlockingMutex);
        do {
          WaitForSingleObject(PauseEvent, ~0u);
        } while (ruiPauseFlags & 1);
        WaitForSingleObject(BlockingMutex, ~0u);
        {
          auto &flags = ruiPauseFlags;
          long prior;
          do {
            prior = flags;
          } while (_InterlockedCompareExchange(&flags, prior & ~2L, prior) != prior);
        }
      }
    }
  };
  class Op {
  public:
    // The operation release also passes one to slot zero.
    virtual void DeleteThis(unsigned flags) = 0;
    virtual void Cancel() = 0;
    virtual void OnStart(CacheDrive &) = 0;
    virtual void OnProgress(CacheDrive &, ByteCount) = 0;
    virtual void OnComplete(CacheDrive &) = 0;
    virtual void OnError(CacheDrive &) = 0;

    long refCount;
    ByteCount uiFileSize;
    BSFixedString Path;
    BSTSmartPointer<AsyncStream> spAsyncSource;
    BSTSmartPointer<Stream> spSource;
    Location *pSourceLocation;
    LooseFileLocation *pDestLocation;
    unsigned uiPriority;
    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
  };
  typedef BSTSmartPointer<Op> OpPtr;
  struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
  };
  struct OpIterator : BSTArrayIteratorBase {
    OpPtr *current;
    explicit OpIterator(OpPtr *value) : current(value) {}
    OpPtr &operator*() const { return *current; }
    OpIterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const OpIterator &other) const { return current != other.current; }
  };
  struct OpArray : BSTArray<OpPtr, BSTArrayHeapAllocator> {
    OpIterator begin() {
      OpPtr *first = 0;
      if (size)
        first = static_cast<OpPtr *>(data);
      return OpIterator(first);
    }
    OpIterator end() {
      OpPtr *last;
      if (!size)
        last = 0;
      else
        last = static_cast<OpPtr *>(data) + size;
      return OpIterator(last);
    }
  };
  class Task {
  public:
    virtual ~Task();
    virtual void Start() = 0;
    virtual void Cancel() = 0;
    virtual void Pause() = 0;
    virtual void Resume() = 0;
    virtual void ReportProgress(ByteCount) = 0;
    virtual void BeginInitialCaching() = 0;
    virtual void EndInitialCaching() = 0;
    unsigned refCount;
    OpArray Ops;
    const char *pCleanFilesList;
    unsigned uiMaximumPacketAlign, uiMaximumBufferSize;
    bool bCancel, bInitialCachingCompleted;
    void Cache(CacheContext &arCtx);
    void CompleteInitialCaching() {
      if (!bInitialCachingCompleted) {
        EndInitialCaching();
        bInitialCachingCompleted = true;
      }
    }
  };
};
typedef CacheDrive::OpPtr OpPtr;
// Cache calls the progress check out of line. The synchronous copy inlines the same check.
extern void BSResource_CacheDrive_CacheContext_TestProgress(CacheDrive::CacheContext *);
extern ErrorCode BSResource_CacheDrive_Task_CopyStreamASync(CacheDrive::Task *, CacheDrive::CacheContext &,
                               const BSTSmartPointer<AsyncStream> &, const AsyncFunctor &,
                               const OpPtr &);
extern ErrorCode BSResource_CacheDrive_Task_SetDestStreamSize(const BSTSmartPointer<Stream> &, ByteCount);
// The synchronous copy takes the task first and reads the functor by reference.
// @f4-second-body 0x141b8ac30
ErrorCode BSResource_CacheDrive_Task_CopyStream_BSResource_StandardFunctor(CacheDrive::Task *self, CacheDrive::CacheContext &arCtx,
                        const BSTSmartPointer<Stream> &arspDest, const StandardFunctor &arFunctor,
                        const OpPtr &arspOp) {
  ErrorCode result = arFunctor.spStream->Open();
  if (result == Success) {
    ByteCount remaining = arFunctor.uiFileSize;
    ByteCount bufferSize = arCtx.uiBufferSize;
    ByteCount uiread = 0, uiwrite = 0;
    arspOp->OnStart(arCtx.rCacheDrive);
    while (remaining && result == Success && !self->bCancel) {
      if (!(arFunctor.spStream->flags & 1) &&
          arFunctor.spStream->DoRead(arCtx.pBuffer, bufferSize, uiread) == Success &&
          (arspDest->flags & 1) && arspDest->DoWrite(arCtx.pBuffer, uiread, uiwrite) == Success &&
          uiwrite == uiread) {
        arspOp->OnProgress(arCtx.rCacheDrive, uiread);
        remaining -= uiread;
        if (!self->bInitialCachingCompleted)
          self->ReportProgress(uiread);
      } else {
        CacheDrive::VMessage(str_Copy_error_s, arspOp->Path.QString());
        arspOp->OnError(arCtx.rCacheDrive);
        result = CopyFailed;
        if (!self->bInitialCachingCompleted)
          self->ReportProgress(remaining);
      }
      arCtx.TestProgress();
    }
    if (result == Success && !self->bCancel) {
      CacheDrive::VMessage(str_OnComplete_s, arspOp->Path.QString());
      arCtx.rCacheDrive.FlushCache();
      arspOp->OnComplete(arCtx.rCacheDrive);
    }
    arspDest->Close();
    arFunctor.spStream->Close();
  }
  return result;
}
extern ErrorCode BSResource_CacheDrive_Task_CopyStream_BSResource_AsyncFunctor(CacheDrive::Task *, CacheDrive::CacheContext &,
                               const BSTSmartPointer<Stream> &, const AsyncFunctor &, const OpPtr &);
extern void BSResource_CacheDrive_Task_OnValid(const OpPtr &, CacheDrive &);

// src: PC_PDB_2019 0x141b89290
void CacheDrive::Task::Cache(CacheContext &arCtx) {
  BSTSmartPointer<AsyncStream> spdestAsync;
  BSTSmartPointer<Stream> spdest;
  ErrorCode result = CopyFailed;
  if (!bInitialCachingCompleted)
    BeginInitialCaching();
  for (OpPtr &op : Ops) {
    if (bCancel)
      break;
    unsigned priority = op->uiPriority;
    arCtx.ruiCurrentPriority = priority;
    if (priority >= arCtx.uiInitialTargetPriority)
      CompleteInitialCaching();
    BSResource_CacheDrive_CacheContext_TestProgress(&arCtx);
    BSResource_MakeDirectoryTree(op->pDestLocation->prefix, op->Path);
    const char *name = op->Path.QString();
    if (op->pDestLocation->CreateAsyncStream(name, spdestAsync)) {
      if (op->spAsyncSource) {
        spdestAsync->Open();
        VMessage(str_Begin_AsyncCopy_s, op->Path.QString());
        result =
            BSResource_CacheDrive_Task_CopyStreamASync(this, arCtx, spdestAsync, AsyncFunctor(op->spAsyncSource, op->uiFileSize), op);
      } else if (op->spSource) {
        name = op->Path.QString();
        if (op->pDestLocation->CreateStream(name, spdest)) {
          result = BSResource_CacheDrive_Task_SetDestStreamSize(spdest, op->uiFileSize);
          if (result == Success) {
            VMessage(str_Begin_StandardCopy_s, op->Path.QString());
            result =
                BSResource_CacheDrive_Task_CopyStream_BSResource_StandardFunctor(this, arCtx, spdest, StandardFunctor(op->spSource, op->uiFileSize), op);
          }
        }
      }
    } else {
      name = op->Path.QString();
      if (op->pDestLocation->CreateStream(name, spdest)) {
        result = BSResource_CacheDrive_Task_SetDestStreamSize(spdest, op->uiFileSize);
        if (op->spAsyncSource && result == Success) {
          VMessage(str_Begin_StandardCopy_s, op->Path.QString());
          result =
              BSResource_CacheDrive_Task_CopyStream_BSResource_AsyncFunctor(this, arCtx, spdest, AsyncFunctor(op->spAsyncSource, op->uiFileSize), op);
        }
        if (op->spSource && result == Success) {
          VMessage(str_Begin_StandardCopy_s, op->Path.QString());
          result = BSResource_CacheDrive_Task_CopyStream_BSResource_StandardFunctor(this, arCtx, spdest, StandardFunctor(op->spSource, op->uiFileSize), op);
        }
      }
    }
    if (result == Success) {
      Info sourceInfo;
      StreamBase *src = op->spAsyncSource;
      if (!src)
        src = op->spSource;
      if (src && src->DoGetInfo(sourceInfo) == Success) {
        char path[260];
        strcpy_s(path, sizeof path, op->pDestLocation->prefix.QString());
        strcat_s(path, sizeof path, op->Path.QString());
        BSSystemFile_SetTime(path, &sourceInfo.createTime, &sourceInfo.modifyTime, &sourceInfo.modifyTime);
      }
      BSResource_CacheDrive_Task_OnValid(op, arCtx.rCacheDrive);
    } else {
      VMessage(str_Copy_Failed_s, op->Path.QString());
      const char *path = op->Path.QString();
      arCtx.rCacheDrive.DoDelete(path);
    }
    op.reset();
  }
  CompleteInitialCaching();
  CacheEvent event(CacheEvent::Finished, BSShaderDataEmptyPath(), 0.0f, BSShaderDataEmptyPath());
  BSTEventSource_BSResource_CacheEvent_Notify(&BSResource_CacheEventSource, event);
}
}
}   // namespace ns_BSResource_CacheDrive_Task_Cache
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
