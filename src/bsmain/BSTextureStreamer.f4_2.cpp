// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <memory>
#include <intrin.h>
#include "types/BSThread.h"

// @f4 0x141cb30c0  bsmain/BSTextureStreamer.cpp:1470
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void BSResource_UnregisterClearArchiveRegistryEventSink(void *);
extern void BSResource_UnregisterArchive2RegisteredEvent(void *);
extern void BSResource_UnregisterNameFoundEventSink(void *);
extern void BSTScatterTableBase_dtor_BSResource_ID(void *);
extern void BSTArray_dtor_Stream(void *);
extern void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned *);
extern void BSFixedString_dtor(BSFixedString *);
extern bool BSTextureStreamer_HasAManager;
namespace BSResource {
    struct NameFoundEvent;
    namespace Archive2 { class RegisteredEvent; struct ClearRegistryEvent; }
}
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual unsigned ProcessEvent(const T&, void*) = 0;
};
namespace BSTextureStreamer { class Manager; }
extern BSTextureStreamer::Manager* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
template<class T> class BSTSingletonSDM {
public:
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BSTextureStreamer = 0; }
};
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct TextureEntry {
  char resourceState[0x18];
  TextureEntry *nextRelease;
};
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry *);
struct SafeSleep {
  unsigned count;
  SafeSleep() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct QueueLock {
  volatile long value;
  void acquire() {
    SafeSleep backoff;
    while (_InterlockedCompareExchange(&value, 1, 0)) {
      backoff.wait();
    }
    _mm_mfence();
  }
  void release() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};
template <class Mutex> struct LockPolicy {
  static void Lock(Mutex &m) { m.acquire(); }
  static void Unlock(Mutex &m) { m.release(); }
};
struct ReleaseQueue {
  QueueLock lock;
  TextureEntry *head;
  TextureEntry **tail;
  void append(TextureEntry *entry) {
    BSAutoLock<QueueLock, LockPolicy> guard(lock);
    *tail = entry;
    tail = &entry->nextRelease;
  }
};
struct TextureDatabase {
  char entryStorage[0x22700];
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(TextureEntry *entry, unsigned index) {
    queues[index % 64].append(entry);
  }
  void release(TextureEntry *entry) { enqueue(entry, current + 63); }
};
extern TextureDatabase *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
struct TextureHandle {
  TextureEntry *entry;
  __forceinline ~TextureHandle() {
    if (entry) {
      TextureEntry *old = entry;
      TextureDatabase *database = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old)) database->release(old);
    }
  }
};
struct BSEventFlag { void *handle; ~BSEventFlag() { CloseHandle(handle); } };
namespace BSBTreeFile { class MemoryPager { unsigned uiPageSize; protected: ~MemoryPager(); }; }
namespace BSResource {
class Stream {
public:
    virtual ~Stream() throw();
    virtual unsigned DoOpen();
    virtual void DoClose();
    unsigned uiTotalSize;
    long uiFlags;

    void Close() {
        long flags;
        do {
            flags = uiFlags;
        } while (_InterlockedCompareExchange(&uiFlags, flags & ~14L, flags) != flags);
        DoClose();
    }
    void IncRef() throw() {
        long current = uiFlags;
        long expected;
        do {
            expected = current;
            current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
        } while (current != expected);
    }
    void DecRef() throw() {
        long current = uiFlags;
        long expected, updated;
        do {
            expected = current;
            updated = current - 0x1000;
            current = _InterlockedCompareExchange(&uiFlags, updated, expected);
        } while (current != expected);
        if ((updated & 0xfffff000) == 0)
            delete this;
    }
};
}
template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        if (ptr)
            ptr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw() {
        T* old = ptr;
        if (old != rhs.ptr) {
            ptr = rhs.ptr;
            if (ptr)
                ptr->IncRef();
            if (old)
                old->DecRef();
        }
        return *this;
    }
    T* operator->() const { return ptr; }
};

namespace BSTextureStreamer {
class StreamDetailI {
public:
  virtual ~StreamDetailI();
  virtual void SetAllocator();
  virtual void Initialize();
  virtual void Start();
  virtual void Stop();
  virtual void Reset();
  virtual void Finish();
  virtual bool IsReady();
  virtual void Shutdown();
};
class Pager : public BSBTreeFile::MemoryPager { unsigned pageState; };
struct TextureIndex {
  void *pager;
  struct IndexTable { unsigned *entries; ~IndexTable() { BSTSmallIndexScatterTableUtil_DeleteTable(entries); } } table;
  char dataFiles[0x10];
  struct StreamArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~StreamArray() { BSTArray_dtor_Stream(this); }
  } streams;
  char tree[3168-56];
  bool GetStream(unsigned i, BSTSmartPointer<BSResource::Stream> &stream) {
    bool found = i < streams.size;
    if (found) stream = static_cast<BSTSmartPointer<BSResource::Stream> *>(streams.data)[i];
    return found;
  }
};
struct LooseTextureSet { void *policy; char table[40]; ~LooseTextureSet() { BSTScatterTableBase_dtor_BSResource_ID(table); } };
struct ChunkDesc {
  unsigned __int64 uiOffset;
  unsigned uiSize;
  char chunkState[12];
  ~ChunkDesc();
};
struct TextureName : BSFixedString { ~TextureName() { BSFixedString_dtor(this); } };
struct NativeDesc { __forceinline ~NativeDesc() {} char entryHeader[24]; ChunkDesc chunks[4]; TextureName name; };
struct TexturePtr {
  NiRefObject *pObject;
  __forceinline ~TexturePtr() { if (pObject) pObject->DecRefCount(); }
};
struct TextureRequest {
  __forceinline ~TextureRequest() {}
  NativeDesc Desc;
  unsigned uiUncompressedSizesA[4];
  uintptr_t uiParentAndBlack;
  TextureRequest *pLeft, *pRight, **ppRoot, *pNext, *pAuxBatchLink;
  TextureHandle Handle;
  TexturePtr spTexture;
  TextureName Name;
  volatile unsigned *puiUserTag;
  void *pInputBuffer;
  unsigned uiMinLODOrSlice, uiPriority, uiReqID, uiTotalLoadSize;
  volatile unsigned uiIoTag;
  unsigned uiIoTagValue;
  unsigned short usFirstDesiredChunk, usLastDesiredChunk;
  int eType;
  bool bForceSRGB, bAllowDegrade, bEscalated, bQueueAllocated, bNeedTagSignal,
      bDegradeInProgress;
};
struct TextureEscalateRequest {
  TextureHandle Handle;
};

struct RequestQueues {
  __forceinline ~RequestQueues() {}
  TextureRequest requests[2048];
  char pending[0x8200], free[0x8200];
};
struct EscalationQueues {
  TextureEscalateRequest requests[32];
  char pending[0x400], free[0x400];
};
typedef BSTEventSink<BSResource::NameFoundEvent> NameSink;
typedef BSTEventSink<BSResource::Archive2::RegisteredEvent> RegisteredSink;
typedef BSTEventSink<BSResource::Archive2::ClearRegistryEvent> ClearSink;
class Manager : public BSThread, public NameSink, public RegisteredSink, public ClearSink, public BSTSingletonSDM<Manager> {
    __declspec(align(128)) RequestQueues RequestQueue;
    EscalationQueues EscalateQueue;
    std::unique_ptr<StreamDetailI> pThreadZStream;
    void* pThreadShadowBuffer;
    void* pRootRequest;
    void* pLowestRequest;
    BSEventFlag HasWork, AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;
    bool bRun;
    volatile bool bThreadActive;
public:
    virtual ~Manager();
    virtual unsigned ProcessEvent(const BSResource::NameFoundEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::RegisteredEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, void*);
};

// src: PC_PDB_2019 0x141cb30c0
Manager::~Manager() {
  if (bRun) {
    bRun = false;
    SetEvent(HasWork.handle);
    while (bThreadActive == true) Sleep(16);
  }
  for (unsigned i = 0; i < Tr.streams.size; ++i) {
    BSTSmartPointer<BSResource::Stream> stream;
    if (Tr.GetStream(i, stream)) stream->Close();
  }
  pThreadZStream->Shutdown();
  void *buffer = pThreadShadowBuffer;
  MemoryManager::Instance().Deallocate(buffer, false);
  BSResource_UnregisterClearArchiveRegistryEventSink(static_cast<ClearSink *>(this));
  BSResource_UnregisterArchive2RegisteredEvent(static_cast<RegisteredSink *>(this));
  BSResource_UnregisterNameFoundEventSink(static_cast<NameSink *>(this));
  BSTextureStreamer_HasAManager = false;
}
}
