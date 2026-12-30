// Functions of bsmain/BSCullingProcess in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSNonReentrantSpinLock.h"
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NiFrustum.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiCamera.h"
#include "types/NiCollisionObject.h"
#include "types/BSPortalGraphEntry.h"
#include "types/BSCompoundFrustum.h"
#include "types/NiPlane.h"
#include "types/BSCuller.h"
#include "types/NiAccumulator.h"

// @f4 0x141cce200  bsmain/BSCullingProcess.cpp:1794
namespace ns_BSCullingProcess_Process_NiCamera {
class NiCullingProcess;
class NiVisibleArray;
class NiNode;


// The planes a culling process tests bounds against.
class NiFrustumPlanes
{
public:
    float m_aafPlanes[6][4];           // 0x00
    unsigned int m_uiActivePlanes;     // 0x60
    unsigned int m_uiBasePlaneStates;  // 0x64
    unsigned char m_ucPad[8];          // 0x68

    NiFrustumPlanes& operator=(const NiFrustumPlanes& akOther);
};




// The scene object the camera culls.
class NiAVObject
{
public:
    virtual void unk00();

    void Cull(NiCullingProcess& akCuller);

    unsigned __int64 unk08;                             // 0x08
    unsigned __int64 m_kName_pData;                             // 0x10
    unsigned __int64 m_spControllers_m_pObject;                             // 0x18
    unsigned __int64 pExtra;                             // 0x20
    NiNode* m_pkParent;                                 // 0x28
    NiTransform m_kLocal;                               // 0x30
    NiTransform m_kWorld;                               // 0x70
    NiBound m_kWorldBound;                              // 0xB0
    NiTransform m_kPreviousWorld;                       // 0xC0
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 0x100
    unsigned __int64 m_uFlags;                          // 0x108
    unsigned __int64 uiUserData;                        // 0x110
    float fFadeAmount;                                  // 0x118
    unsigned char eMultType;                            // 0x11C
    unsigned char cMeshLODFadingLevel;                  // 0x11D
    unsigned char ucCurrentMeshLODLevel;                // 0x11E
    unsigned char ucPreviousMeshLODLevel;               // 0x11F
};



// The culling state shared by every culling process.
class NiCullingProcess
{
public:
    virtual void Process(const NiCamera* apCamera, NiAVObject* apScene, NiVisibleArray* apVisibleSet);

    void SetFrustum(const NiFrustum& akFrustum);

    bool useVirtualAppend;              // 0x08
    NiVisibleArray* visibleSet;         // 0x10
    NiCamera* camera;                   // 0x18
    NiFrustum frustum;                  // 0x20
    NiFrustumPlanes planes;             // 0x3C
    NiFrustumPlanes customCullPlanes;   // 0xAC
    bool cameraRelatedUpdates;          // 0x11C
    bool updateAccumulateFlag;          // 0x11D
    bool ignorePreprocess;              // 0x11E
    bool bCustomCullPlanes;             // 0x11F
};

// Room sharing and portal state the culling process adds to the base class.
struct BSTHashMapStorage
{
    unsigned char m_auData[0x30];
};

class BSCullingProcess : public NiCullingProcess
{
public:
    virtual void Process(const NiCamera* apCamera, NiAVObject* apScene, NiVisibleArray* apVisibleSet);

    BSTHashMapStorage roomSharedMap;        // 0x120
    BSPortalGraphEntry* pPortalGraphEntry;  // 0x150
    int kCullMode;                          // 0x158
    int eTypeStackA[10];                    // 0x15C
    unsigned int iCTStackIndex;             // 0x184
    BSCompoundFrustum* pCompoundFrustum;    // 0x188
    NiPointer<NiAccumulator> spAccumulator; // 0x190
    bool bRecurseToGeometry;                // 0x198
};

// src: PC_PDB_2019 0x141cce200
void BSCullingProcess::Process(const NiCamera* apCamera, NiAVObject* apScene, NiVisibleArray* apVisibleSet)
{
    if (!apCamera)
        return;
    if (!apScene)
        return;

    camera = const_cast<NiCamera*>(apCamera);
    SetFrustum(apCamera->m_kViewFrustum);

    if (bCustomCullPlanes)
        planes = customCullPlanes;

    NiVisibleArray* pkSavedVisibleSet = 0;
    if (apVisibleSet)
    {
        pkSavedVisibleSet = visibleSet;
        visibleSet = apVisibleSet;
    }

    NiPointer<NiAccumulator> spLocalAccumulator;
    if (!visibleSet)
    {
        if (spAccumulator)
        {
            spLocalAccumulator = spAccumulator;
            spLocalAccumulator->StartAccumulating(apCamera);
        }
    }

    apScene->Cull(*this);

    if (apVisibleSet)
        visibleSet = pkSavedVisibleSet;
}
}   // namespace ns_BSCullingProcess_Process_NiCamera

// @f4 0x141cce5c0  bsmain/BSCullingProcess.cpp:2019
namespace ns_BSCullingProcess_AddShared {
// BSCullingProcess::AddShared (0x141cce5c0): marks an object as shared between rooms; true if it was not marked yet.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};


class BSCullingProcess
{
public:
    bool AddShared(NiAVObject* apObject);

    char cPad000[0x120];
    BSTHashMap<NiAVObject*, bool> kRoomSharedMap;   // 120 (table at 128)
};

// src: PC_PDB_2019 0x141cce5c0
bool BSCullingProcess::AddShared(NiAVObject* apObject)
{
    MemoryContextScope kContext(0x18);
    const bool bShared = kRoomSharedMap.QContainsKey(apObject);
    if (!bShared)
        kRoomSharedMap.SetAt(apObject, true);
    return !bShared;
}
}   // namespace ns_BSCullingProcess_AddShared

// @f4 0x141cd1d80  bsmain/BSCullingProcess.cpp:902
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) int __stdcall ResetEvent(void *hEvent);


struct BSEventFlag {
  void *handle;
};


template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->items + N) {
        page = page->next;
        if (page)
          cur = page->items;
      }
    }
  };

  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), pEnd(0), pBegin(0),
        size(0) {}

  T *EndCursor() {
    T *e = pEnd;
    if (tail && e >= tail->items + N) {
      Page *n = tail->next;
      if (n)
        e = n->items;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return pBegin == pEnd ? iterator(EndCursor(), 0)
                          : iterator(head ? pBegin : 0, head);
  }

  T *Add() {
    void *storage = Reserve();
    return storage ? new (storage) T : 0;
  }

  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *pEnd;
  T *pBegin;
  unsigned size;

private:
  void *Reserve();
};

namespace CullingJob {
struct SubGroupAlloc {};
struct SubGroup {
  SubGroup() : pCurrent(0) {}
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  BSCuller *pCurrent;
};
} // namespace CullingJob

class BSCullingGroup {
public:
  struct CullerArenaAlloc {};

  char pCullingPlanes[0x60];
  BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
};

namespace BSJobs {
enum SyncType { kSyncNone = 0, kSyncBegin = 1, kSyncEnd = 2 };
class JobList {
public:
  void InsertSyncPoint(SyncType aeSyncType);
  void AddJob(void (*aFunction)(void *), void *apData, const char *apName);
  void Submit(JobList *apWaitForJobList, bool abSingleThreaded);

  void *pImpl;
};
} // namespace BSJobs

template <class T> class BatchArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
  struct iterator {
    T *p;
    iterator(T *a) : p(a) {}
    T &operator*() const { return *p; }
    iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const iterator &o) const { return p != o.p; }
  };
  iterator begin() {
    T *p = 0;
    if (BSTArrayBase::size)
      p = static_cast<T *>(this->QBuffer());
    return iterator(p);
  }
  iterator end() {
    T *p;
    if (!BSTArrayBase::size)
      p = 0;
    else
      p = static_cast<T *>(this->QBuffer()) + BSTArrayBase::size;
    return p;
  }
  unsigned size() const { return BSTArrayBase::size; }
  T &AddUninitialized() {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = BSTArrayBase::AddUninitialized(functor, this->QAllocSize(), sizeof(T));
    }
    return static_cast<T *>(this->QBuffer())[index];
  }
};

namespace CullingJob {
class BatchCull : public BSTSingletonSDM<BatchCull, BSTSingletonSDMOpStaticBuffer> {
public:
  struct BatchParam {
    BSCullingGroup *pGroup;
    NiCamera *pCamera;
    const NiPlane *pPlanes;
    char cullParameters[0x4c];
    bool bUseExistingVis;
    bool bFirstStageOnly;
  };
  struct CullParam {
    SubGroup *pSubGroup;
    BSCuller *pCuller;
    BSCullingGroup *pGroup;
    NiCamera *pCamera;
    const NiPlane *pPlanes;
  };

  void EndBatch();

private:
  static void BatchProcessNodeCuller(void *);
  static void BatchProcessCuller(void *);
  static void BatchCullP1Arena(void *);
  static void BatchAccum(void *);

  __forceinline void AddGeomJobs(BatchParam &param) {
    for (BSCuller &culler : param.pGroup->kP2GeomCuller) {
      if (culler.uiSize) {
        CullParam &cull = CullParamA.AddUninitialized();
        cull.pCuller = &culler;
        cull.pCamera = param.pCamera;
        cull.pPlanes = param.pPlanes;
        BatchList.AddJob(BatchProcessCuller, &cull, 0);
      }
    }
  }

  BatchArray<BatchParam> BatchParamA;
  BatchArray<CullParam> CullParamA;
  BSEventFlag BatchCompleteEvent;
  BSJobs::JobList BatchList;
  BSNonReentrantSpinLock SubGroupAllocLock;
};

// src: PC_PDB_2019 0x141cd1d80
void BatchCull::EndBatch() {
  if (!BatchParamA.size())
    return;

  BSCullingGroup *plastGroup = 0;
  auto current = BatchParamA.begin();
  const auto last = BatchParamA.end();
  for (; current != last; plastGroup = (*current).pGroup, ++current) {
    BatchParam &param = *current;
    if (plastGroup == param.pGroup) {
      BatchList.InsertSyncPoint(BSJobs::kSyncBegin);
      BatchList.InsertSyncPoint(BSJobs::kSyncEnd);
    }
    if (!param.bUseExistingVis) {
      if (!param.pGroup->kP1SubGroupA.size) {
        for (BSCuller &culler : param.pGroup->kNodeCuller) {
          if (culler.uiSize) {
            CullParam &cull = CullParamA.AddUninitialized();
            cull.pCuller = &culler;
            cull.pGroup = param.pGroup;
            cull.pCamera = param.pCamera;
            cull.pPlanes = param.pPlanes;
            cull.pSubGroup = param.pGroup->kP1SubGroupA.Add();
            BatchList.AddJob(BatchProcessNodeCuller, &cull, 0);
          }
        }
        if (param.bFirstStageOnly)
          continue;
      } else {
        BSTObjectArena<SubGroup, BSCullingGroup::CullerArenaAlloc,
                       16>::iterator subGroup =
            param.pGroup->kP1SubGroupA.begin();
        for (BSCuller &culler : param.pGroup->kNodeCuller) {
          if (culler.uiSize) {
            CullParam &cull = CullParamA.AddUninitialized();
            cull.pCuller = &culler;
            cull.pGroup = param.pGroup;
            cull.pCamera = param.pCamera;
            cull.pPlanes = param.pPlanes;
            cull.pSubGroup = &*subGroup;
            BatchList.AddJob(BatchProcessNodeCuller, &cull, 0);
            ++subGroup;
          }
        }
        if (param.bFirstStageOnly)
          continue;
      }
      BatchList.InsertSyncPoint(BSJobs::kSyncBegin);
      AddGeomJobs(param);
      BatchList.InsertSyncPoint(BSJobs::kSyncEnd);
    } else {
      if (param.bFirstStageOnly)
        continue;
      AddGeomJobs(param);
    }
    if (param.pGroup->kP1SubGroupA.size) {
      BatchList.AddJob(BatchCullP1Arena, &param, 0);
      BatchList.AddJob(BatchCullP1Arena, &param, 0);
      BatchList.AddJob(BatchCullP1Arena, &param, 0);
    }
    BatchList.InsertSyncPoint(BSJobs::kSyncBegin);
    BatchList.InsertSyncPoint(BSJobs::kSyncEnd);
    BatchList.AddJob(BatchAccum, &param, 0);
  }
  ResetEvent(BatchCompleteEvent.handle);
  BatchList.Submit(0, false);
}
} // namespace CullingJob
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
