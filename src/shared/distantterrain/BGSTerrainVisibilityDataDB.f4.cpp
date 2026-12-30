// Functions of shared/distantterrain/BGSTerrainVisibilityDataDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/BGSTerrainVisibilityData.h"

// @f4 0x1407cbac0  shared/distantterrain/BGSTerrainVisibilityDataDB.cpp:49
namespace ns_BGSTerrainVisibilityDataDB_DBTraits_Create {
extern __declspec(thread) unsigned int etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

inline MemoryManager *GetMemoryManager() throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

struct MemoryContext {
  unsigned int uiPrevious;
  explicit MemoryContext(unsigned int auiContext) throw() : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
  ~MemoryContext() throw() { etMemContextS = uiPrevious; }
};

class BSBitFieldHeapAllocator;
extern void BSBitFieldHeapAllocator_Allocate(BSBitFieldHeapAllocator *self, unsigned int auiNewSize) throw();
class BSBitFieldHeapAllocator {
public:
  unsigned int *pHeap;
  BSBitFieldHeapAllocator() throw() : pHeap(0) {}
  void Allocate(unsigned int auiNewSize) throw() { BSBitFieldHeapAllocator_Allocate(this, auiNewSize); }
};

extern void *BSBitField_BSBitFieldHeapAllocator_scalar_deleting_dtor(void *self, unsigned int arg0) throw();
template <class Allocator> class BSBitField : public Allocator {
public:
  unsigned int *pBits;
  unsigned int uiSize;
  explicit BSBitField(unsigned int auiBits) throw() : pBits(0), uiSize((auiBits + 31) >> 5) {
    if (uiSize > 1) {
      this->Allocate(uiSize);
      pBits = this->pHeap;
    }
  }
  void Delete() throw() { BSBitField_BSBitFieldHeapAllocator_scalar_deleting_dtor(this, 1); }
  unsigned int *GetData() throw() { return uiSize > 1 ? pBits : reinterpret_cast<unsigned int *>(&pBits); }
  static void *operator new(size_t aSize) throw() { return MemoryManager_Allocate(GetMemoryManager(), aSize, 0, false); }
};

class BGSTerrainVisibilityData;
class BGSTerrainVisibilityData {
public:
  void *pData;
  explicit BGSTerrainVisibilityData(BSBitField<BSBitFieldHeapAllocator> *apBits) throw();
  static void *operator new(size_t aSize) throw() { return MemoryManager_Allocate(GetMemoryManager(), aSize, 0, false); }
  static void operator delete(void *) throw();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const throw() { return ptr; }
};

namespace BSResource {
class Stream {
public:
  virtual ~Stream();
  virtual unsigned DoOpen();
  virtual void DoClose();
  virtual void DoClone();
  virtual void DoGetKey();
  virtual void DoGetInfo();
  virtual unsigned DoRead(void *, size_t, size_t &);
  unsigned totalSize;
  long flags;
  unsigned Open() throw() {
    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous | 14, previous) != previous);
    return DoOpen();
  }
  void Close() throw() {
    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous & ~14, previous) != previous);
    DoClose();
  }
  unsigned Read(void *out, size_t size, size_t &actual) throw() {
    return flags & 1 ? 8 : DoRead(out, size, actual);
  }
};
} // namespace BSResource

namespace BGSTerrainVisibilityDataDB {
struct DBTraits {
  struct ArgsType;
  static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, const char *,
                     const ArgsType &, BGSTerrainVisibilityData *&arpResult);
};
} // namespace BGSTerrainVisibilityDataDB

// src: PC_PDB_2019 0x1407cbac0
void BGSTerrainVisibilityDataDB::DBTraits::Create(
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, const char *, const ArgsType &,
    BGSTerrainVisibilityData *&arpResult) {
  MemoryContext context(0x69);
  if (arspStream->Open() == 0) {
    size_t ui64read = 0;
    unsigned int uisize;
    arspStream->Read(&uisize, 4, ui64read);
    unsigned int uiBits = uisize * 8;
    BSBitField<BSBitFieldHeapAllocator> *pBits = new BSBitField<BSBitFieldHeapAllocator>(uiBits);
    if (arspStream->Read(pBits->GetData(), uisize, ui64read) != 0 || ui64read != uisize) {
      pBits->Delete();
      pBits = 0;
    }
    arpResult = new BGSTerrainVisibilityData(pBits);
    arspStream->Close();
  }
}
}   // namespace ns_BGSTerrainVisibilityDataDB_DBTraits_Create

// @f4 0x1407cbd30  shared/distantterrain/BGSTerrainVisibilityDataDB.cpp:102
namespace ns_BGSTerrainVisibilityDataDB_InitSDM {
// BGSTerrainVisibilityDataDB::InitSDM, ported from the BSVisDB twin 0x1427b6750

extern __declspec(thread) uint32_t etMemContextS;

struct Scope {
    Scope(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~Scope() { etMemContextS = saved; }
    uint32_t saved;
};

struct EntryDB {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
extern uint32_t BGSTerrainVisibilityDataDB_ExtensionID_at_4;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSTerrainVisibilityDataDB[];
EntryDB* BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_ctor(void*);
void BSResource_GetLocationRoot(void** out, bool flag);
void BSResource_RegisterDBForExtension(uint32_t id, EntryDB* db);

static inline void Help_1()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB)
        BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB = BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BGSTerrainVisibilityDataDB);
}

void BGSTerrainVisibilityDataDB_InitSDM()
{
    Scope scope(9);
    void* proot = 0;
    Help_1();
    BSResource_GetLocationRoot(&proot, false);
    BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB->root = proot;
    BSResource_RegisterDBForExtension(BGSTerrainVisibilityDataDB_ExtensionID_at_4, BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB);
}
}   // namespace ns_BGSTerrainVisibilityDataDB_InitSDM

// @f4 0x1407ce4c0  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Ring
{
    char storage[0x1000];
};

void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainVisibilityData(Ring* ring);

struct Target
{
    char pad00[0x0c];
    uint32_t flags;             // 0x0c
};

struct Node
{
    char pad00[0x18];
    Node* next;       // 0x18
    char pad20[0x30 - 0x20];
    Node** slot;      // 0x30
    Target* target;   // 0x38
};

struct Spinner
{
    Spinner() : count(0) {}
    void Yield()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    uint32_t count;
};

struct SpinGuard
{
    explicit SpinGuard(volatile long* l) throw() : lock(l)
    {
        Spinner spinner;
        while (_InterlockedCompareExchange(l, 1, 0) != 0)
            spinner.Yield();
        _mm_mfence();
    }
    ~SpinGuard() throw()
    {
        if (lock)
        {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    }
    volatile long* lock;
};

struct Table
{
    bool BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData(Node** rejected);
    void BSResource_Streamer_ScheduleRequest_BGSTerrainVisibilityData(Node* node);

    Node* slots[0x80];        // 0x0000
    char pad0400[0x1400 - 0x400];
    Ring pending;             // 0x1400
    volatile long lock;                 // 0x2400
    char pad2404[0x2498 - 0x2404];
    Node* removed;            // 0x2498
    uint32_t used;                      // 0x24a0
};

bool Table::BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData(Node** appDeadHead)
{
    SpinGuard guard(&lock);
    bool added = false;
    for (Node* node = (Node*)BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainVisibilityData(&pending); node;
         node = (Node*)BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainVisibilityData(&pending))
    {
        _mm_mfence();
        Target* target = node->target;
        uint32_t type = target ? target->flags & 0x70000000 : 0;
        if (target && type != 0x30000000 && type != 0x40000000 && type != 0x50000000)
        {
            BSResource_Streamer_ScheduleRequest_BGSTerrainVisibilityData(node);
            uint32_t index = ((uint64_t)node->target >> 4) & 0x7f;
            uint32_t found = 0x80;
            uint32_t remaining = 0x80;
            do
            {
                if (remaining == 0)
                    break;
                Node* entry = slots[index];
                if (!entry || entry == removed)
                    found = index;
                index = (index * 5 + 1) & 0x7f;
                --remaining;
            } while (found == 0x80);
            added = true;
            Node** slot = &slots[found];
            node->slot = slot;
            *slot = node;
            ++used;
        }
        else
        {
            node->next = *appDeadHead;
            *appDeadHead = node;
        }
    }
    return added;
}
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData

// @f4 0x1407ce9e0  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSTerrainVisibilityDataDB {
class BSFixedString
{
public:
  BSFixedString();
  BSFixedString(const BSFixedString& arRHS);
  ~BSFixedString();
  void* data;
};


namespace BGSTerrainVisibilityDataDB {
  struct DBTraits {};
}

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits;

  template <class T, class A> class Entry {
  public:
    typedef A ArgsType;
  };

  class EntryDBBaseUtil {
  public:
    enum TryFailAction { TFA_NONE, TFA_REQUEUE };
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
  };

  template <class T> class EntryQueue {
  public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
    void Push(T* apEntry);
  };

  template <class T, uint32_t N> class EntryBucketQueue {
  public:
    EntryQueue<T> Buckets[N];
    uint32_t uiStep;

    // Puts the entry in the bucket before the current step.
    void Push(T* apEntry) {
      const uint32_t& ruiPrev = uiStep + (N - 1);
      Buckets[ruiPrev & (N - 1)].Push(apEntry);
    }
  };

  template <class T, class DB> class RHandleType {
  public:
    typedef T EntryType;
    T* pEntry;
  };

  template <class H, int N> class Streamer {
  public:
    uint8_t unk000[0x2500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > {
    struct CArgs {
      struct Flags { uint8_t uiBits; };
      CArgs() : kFlags() {}
      Flags kFlags;
      BSFixedString strName;
    };
  };
}

typedef BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<BGSTerrainVisibilityData*, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BGSTerrainVisibilityDataDB::DBTraits {
  public:
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
    uint64_t unk8;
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
    uint8_t ECache[0x80];
    Streamer<RHandleType<ThisEntry, ThisDB>, 64> EStreamer;
    EntryBucketQueue<ThisEntry, 128> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x1407ce9e0
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSTerrainVisibilityDataDB

// @f4 0x1407cef50  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSTerrainVisibilityDataDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource


namespace BGSTerrainVisibilityDataDB {
struct DBTraits {
    typedef BGSTerrainVisibilityData* DataType;
    struct ArgsType {
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BGSTerrainVisibilityDataDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[1184];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1407cef50
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BGSTerrainVisibilityDataDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSTerrainVisibilityDataDB

// @f4 0x1407cf270  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_BGSTerrainVisibilityData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t pad0;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSTerrainVisibilityData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSTerrainVisibilityData(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x400];
    StreamRequest aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs aArgs[64];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407cf270
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSTerrainVisibilityData(this, &pdead);
            if (pReq) {
                pResult = pReq->pEntry;
                arArgsResult->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BGSTerrainVisibilityData(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BGSTerrainVisibilityData

// @f4 0x1407cf420  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSTerrainVisibilityDataDB {
// Pops streamer requests of at least the given priority and loads them until one load fails to complete
// or the streamer has nothing left; returns whether any request was popped.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};


namespace BGSTerrainVisibilityDataDB
{
    struct DBTraits
    {
        typedef BGSTerrainVisibilityData* Value_t;

        struct ArgsType
        {
        };
    };
}

namespace BSResource
{
    template <class T, class Args>
    class Entry
    {
    public:
        typedef Args Args_t;

        uint64_t unk00;
    };

    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        typedef EntryType Entry_t;

        RHandleType() : pEntry(0) {}
        ~RHandleType();

        EntryType* pEntry;
    };

    template <class HandleType, int SIZE>
    class Streamer
    {
    public:
        typedef typename HandleType::Entry_t Entry_t;
        typedef typename Entry_t::Args_t Args_t;

        Entry_t* PopRequestIfSameOrBetter(uint32_t aPriority, Args_t& args);

        uint64_t unk00;
    };

    template <class DBTraitsType>
    class EntryDB;

    template <class DBTraitsType, class DB>
    struct EntryDBTraits
    {
        typedef DBTraitsType DBTraits;
        typedef typename DBTraitsType::Value_t Value_t;

        struct CArgs
        {
            CArgs() : UserArgs() {}

            typename DBTraitsType::ArgsType UserArgs;
            BSFixedString NameText;
        };

        typedef Entry<Value_t, CArgs> Entry_t;
        typedef RHandleType<Entry_t, DB> Handle_t;
    };

    struct EntryDBBaseUtil
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public Traits::DBTraits
    {
        typedef typename Traits::Entry_t Entry_t;
        typedef typename Traits::CArgs CArgs;

    protected:
        bool PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);

    private:
        bool LoadEntryFromQueue(Entry_t* entry, const CArgs& args, bool abSkipIfBusy);

    public:
        uint64_t unk010;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;
        uint64_t unk0F0;
        uint64_t unk0F8;
        Streamer<typename Traits::Handle_t, 64> EStreamer;  // 0x100
    };
}

// src: PC_PDB_2019 0x1407cf420
template <class Traits>
bool BSResource::EntryDBBase<Traits>::PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy)
{
    CArgs cargs;
    Entry_t* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool popped = entry != 0;
    if (popped && !LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
        while ((entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
                break;
            }
        }
    }
    return popped;
}

template bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits > > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSTerrainVisibilityDataDB

// @f4 0x1407cf510  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSTerrainVisibilityData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint64_t pad0;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSTerrainVisibilityData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSTerrainVisibilityData(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x400];
    StreamRequest aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs aArgs[64];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407cf510
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSTerrainVisibilityData(this, &pdead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= aPriority) {
                pResult = pReq->pEntry;
                arArgsResult->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSTerrainVisibilityData(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BGSTerrainVisibilityData(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSTerrainVisibilityData

// @f4 0x1407cfbc0  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_BGSTerrainVisibilityData {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSTerrainVisibilityDataDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x1407cfbc0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BGSTerrainVisibilityData

// @f4 0x1407cfc70  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_BGSTerrainVisibilityData {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSTerrainVisibilityDataDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1407cfc70
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_BGSTerrainVisibilityData
