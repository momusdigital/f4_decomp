// Functions of bshavok/BSClothExtraData in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "hkPlanarPrelude.h"
#include "NiExtraData.h"
#include "Setting.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include <new>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSTArrayIteratorBase.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "shared/NiQuaternion.h"
#include "shared/BSTArrayIterator.h"
#include "types/hkClass.h"
#include "types/hclClothInstance.h"
#include "types/NiStream.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/hclTransformSet.h"
#include "types/hclTransformSetUsage.h"
#include "types/hclAction.h"
#include "enums/BSContainer.h"

// @f4 0x141da5d80  bshavok/BSClothExtraData.cpp:60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSClothExtraData_LoadBinary {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141da5d80

struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};


class hkRootLevelContainer {
public:
    ~hkRootLevelContainer();
    void* findObjectByType(const char* apTypeName, const void* apPrevObject = 0) const;
};
// hkRootLevelContainer's scalar deleting destructor (non-virtual), which the game calls for `delete`
void* hkRootLevelContainer_scalar_deleting_dtor(hkRootLevelContainer* apThis, unsigned int auiFlags);

class hclClothData : public hkReferencedObject {};
class hkaSkeleton : public hkReferencedObject {};
class hclBSWorld : public hkReferencedObject {};

const hkClass& hclClothData_staticClass();   // hclClothData::staticClass
const hkClass& hkaSkeleton_staticClass();   // hkaSkeleton::staticClass

namespace bhkStream {
    unsigned int LoadBinary(NiStream& arStream, hkRootLevelContainer*& arpRoot);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiValue, uint32_t auiSeed);
}

// BSTArray<T, BSTArrayHeapAllocator>
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class P>
    void Add(P* apItem) {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(T));
        if (uiIndex != uint32_t(-1)) {
            T* pSlot = static_cast<T*>(data) + uiIndex;
            new (pSlot) T(apItem);
        }
    }
};

// BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy>
struct SkeletonSetType {
    uint64_t uiPad;
    struct Kernel {
        uint32_t uiPad00;
        uint32_t uiSize;
        uint32_t uiFree;
        uint32_t uiLastFree;
        uint64_t uiSentinel;
        uint64_t uiPad18;
        void* pEntries;
    } kKernel;

    void Insert(const hkRefPtr<hkaSkeleton>& arKey);
};

bool BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(SkeletonSetType::Kernel* apKernel, void* apEntries, uint32_t auiHash, const hkRefPtr<hkaSkeleton>& arKey,
                   const hkRefPtr<hkaSkeleton>& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAt<NoOpPreviousValueFunctor>
void BSTScatterTableBase_Rehash_hkRefPtr(SkeletonSetType::Kernel* apKernel);   // Rehash

inline uint32_t HashKey(const hkRefPtr<hkaSkeleton>& arKey) {
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.val()), 0);
    return uiHash;
}

inline void SkeletonSetType::Insert(const hkRefPtr<hkaSkeleton>& arKey) {
    const uint32_t uiHash = HashKey(arKey);
    NoOpPreviousValueFunctor kFunctor;
    while (!BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(&kKernel, kKernel.pEntries, uiHash, arKey, arKey, kFunctor))
        BSTScatterTableBase_Rehash_hkRefPtr(&kKernel);
}

class BSClothExtraData : public NiExtraData {
public:
    virtual void LoadBinary(NiStream& arStream);

    BSTArray<hkRefPtr<hclClothData> > ClothDataA;
    SkeletonSetType SkeletonSet;
    BSTArray<hkRefPtr<hclClothInstance> > ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};

void BSClothExtraData::LoadBinary(NiStream& arStream) {
    MemoryContextScope kScope(0x32);
    hkRootLevelContainer* prootContainer = 0;
    bhkStream::LoadBinary(arStream, prootContainer);
    if (prootContainer) {
        for (hclClothData* pClothData = static_cast<hclClothData*>(prootContainer->findObjectByType(hclClothData_staticClass().getName()));
             pClothData;
             pClothData = static_cast<hclClothData*>(prootContainer->findObjectByType(hclClothData_staticClass().getName(), pClothData)))
            ClothDataA.Add(pClothData);
        for (hkaSkeleton* pSkeleton = static_cast<hkaSkeleton*>(prootContainer->findObjectByType(hkaSkeleton_staticClass().getName()));
             pSkeleton;
             pSkeleton = static_cast<hkaSkeleton*>(prootContainer->findObjectByType(hkaSkeleton_staticClass().getName(), pSkeleton)))
        {
            hkRefPtr<hkaSkeleton> spSkeleton(pSkeleton);
            // the key handed to the set is a plain copy of the pointer; the reference is held by spSkeleton
            hkaSkeleton* pKey = spSkeleton;
            SkeletonSet.Insert(reinterpret_cast<const hkRefPtr<hkaSkeleton>&>(pKey));
        }
        if (prootContainer)
            hkRootLevelContainer_scalar_deleting_dtor(prootContainer, 1);
    }
}
}   // namespace ns_BSClothExtraData_LoadBinary
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141da6060  bshavok/BSClothExtraData.cpp:82
namespace ns_BSClothExtraData_SaveBinary {
class hkRootLevelContainer {
public:
  struct NamedVariant {
    hkStringPtr m_name;
    hkStringPtr m_className;
    hkRefVariant m_variant;
  };
  __forceinline ~hkRootLevelContainer() {}
  hkArray<NamedVariant> m_namedVariants;
};

class NiStream;
namespace bhkStream {
unsigned int SaveBinary(NiStream &arStream, const hkRootLevelContainer &arRootContainer) throw();
}

class hclClothData;
class hkaSkeleton;
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ClothDataFunctor;
struct SkeletonFunctor;
extern BSContainer::ForEachResult BSClothExtraData_lambda_044ceb00_operator_call(ClothDataFunctor *self, hclClothData *apData) throw();
extern BSContainer::ForEachResult BSClothExtraData_lambda_aad48b3b_operator_call(SkeletonFunctor *self, hkaSkeleton *apSkeleton) throw();
struct ClothDataFunctor {
  hkRootLevelContainer *pContainer;
  BSContainer::ForEachResult operator()(hclClothData *apData) throw() { return BSClothExtraData_lambda_044ceb00_operator_call(this, apData); }
};
struct SkeletonFunctor {
  hkRootLevelContainer *pContainer;
  BSContainer::ForEachResult operator()(hkaSkeleton *apSkeleton) throw() { return BSClothExtraData_lambda_aad48b3b_operator_call(this, apSkeleton); }
};

template <class T> struct ClothArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator : BSTArrayIteratorBase {
    T *ptr;
    iterator(T *p) throw() : ptr(p) {}
    T &operator*() const throw() { return *ptr; }
    void operator++() throw() { ++ptr; }
    bool operator!=(const iterator &o) const throw() { return ptr != o.ptr; }
  };
  iterator begin() throw() { T *p = 0; if (size) p = static_cast<T *>(data); return iterator(p); }
  iterator end() throw() { return iterator(!size ? 0 : static_cast<T *>(data) + size); }
  template <class F> BSContainer::ForEachResult ForEach(F &f) throw() {
    for (T &item : *this)
      if (f(item) != BSContainer::kContinue)
        return BSContainer::kStop;
    return BSContainer::kContinue;
  }
};

template <class K> struct SetEntry {
  K key;
  SetEntry *next;
};
template <class K> struct ClothSet {
  void *hashPolicy;
  unsigned traits, capacity, freeCount, lastFree;
  SetEntry<K> *sentinel;
  void *allocator;
  SetEntry<K> *entries;
  struct iterator;
  iterator begin() const throw() {
    iterator it;
    if (entries) {
      it.last = entries + capacity;
      it.cur = entries;
      it.Skip();
    }
    return it;
  }
  iterator end() const throw() {
    iterator it;
    it.cur = it.last = entries ? entries + capacity : 0;
    return it;
  }
  template <class F> __forceinline BSContainer::ForEachResult ForEach(F &f) throw() {
    iterator it = begin();
    iterator last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != last && result == BSContainer::kContinue) {
      result = f(it.cur->key);
      ++it;
    }
    return result;
  }
  struct iterator {
    SetEntry<K> *cur, *last;
    iterator() throw() : cur(0), last(0) {}
    bool AtEmpty() const throw() { return cur < last && !cur->next; }
    void Skip() throw() {
      while (AtEmpty())
        ++cur;
    }
    bool operator!=(const iterator &o) const throw() { return cur != o.cur; }
    void operator++() throw() {
      do
        ++cur;
      while (cur < last && !cur->next);
    }
  };
};

class BSClothExtraData : public NiExtraData {
public:
  ClothArray<hkRefPtr<hclClothData> > ClothDataA;   // 18
  ClothSet<hkRefPtr<hkaSkeleton> > SkeletonSet;     // 30
  virtual void SaveBinary(NiStream &arStream);
};

// src: PC_PDB_2019 0x141da6060
void BSClothExtraData::SaveBinary(NiStream &arStream) {
  hkRootLevelContainer rootContainer;
  ClothDataFunctor clothFunctor = {&rootContainer};
  ClothDataA.ForEach(clothFunctor);
  SkeletonFunctor skeletonFunctor = {&rootContainer};
  SkeletonSet.ForEach(skeletonFunctor);
  bhkStream::SaveBinary(arStream, rootContainer);
}
}   // namespace ns_BSClothExtraData_SaveBinary

// @f4 0x141da62d0  bshavok/BSClothExtraData.cpp:154
namespace ns_BSClothExtraData_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kCloth = 0x32
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class BSClothExtraData : public NiObject
{
public:
    __declspec(nothrow) BSClothExtraData();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSClothExtraData* clone, NiCloningProcess& arCloning);

private:
    char clothData[0x70];
};

// src: PC_PDB_2019 0x141da62d0
NiObject* BSClothExtraData::CreateClone(NiCloningProcess& arCloning)
{
    AutoMemContext context(kCloth);
    BSClothExtraData* clone = new BSClothExtraData;
    CopyMembers(clone, arCloning);
    return clone;
}
}   // namespace ns_BSClothExtraData_CreateClone

// @f4 0x141da64a0  bshavok/BSClothExtraData.cpp:43
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSClothExtraData_ctor_BSTObjectArena {
#define BSTARRAY_SPECIAL_MEMBERS

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

extern __declspec(thread) int etMemContextS;

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class hclClothData : public hkReferencedObject
{
};
class hclBSWorld : public hkReferencedObject
{
};
class hkaSkeleton : public hkReferencedObject
{
};

namespace BSContainer
{
    // src: reasoned (the callees return 1 to go on)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The name of the extra data block (a BSFixedString global).
extern BSFixedString BSClothExtraData_ExtraDataStr;
// The scatter table's empty-chain sentinel (0xDEADBEEF).
extern uint32_t BSTScatterTableKernel_deadbeef_hkRefPtr;

class NiExtraData
{
public:
    NiExtraData(const BSFixedString& arName);
    virtual ~NiExtraData();

    uint32_t uiRefCount; // 0x08
    BSFixedString kName; // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray();

    // the game's map has template copies taking the element's raw pointer (Add<hkbBehaviorGraph*>)
    template <class Arg>
    uint32_t Add(Arg aArg)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->data) + uiIndex) T(aArg);
        return uiIndex;
    }
};

struct BSTScatterTableDefaultHashPolicy
{
};

// Field names are guesses.
template <class Key, class HashPolicy>
class BSTSet
{
public:
    BSTSet() : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(&BSTScatterTableKernel_deadbeef_hkRefPtr), pEntries(0) {}
    ~BSTSet();

    uint64_t uiHashPad;   // 0x00
    uint32_t uiPad;       // 0x08
    uint32_t uiSize;      // 0x0c
    uint32_t uiFree;      // 0x10
    uint32_t uiLastFree;  // 0x14
    void* pSentinel;      // 0x18
    uint64_t uiAllocPad;  // 0x20
    void* pEntries;       // 0x28
};


template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[N];
        Page* pNext;
    };

    // src: reasoned
    class const_iterator
    {
    public:
        const_iterator(const T* apPos, const Page* apPage) : pPos(apPos), pPage(apPage) {}
        const T& operator*() const { return *pPos; }
        bool operator!=(const const_iterator& arOther) const { return pPos != arOther.pPos; }
        const_iterator& operator++()
        {
            ++pPos;
            if (pPos >= pPage->Items + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->Items;
            }
            return *this;
        }

        const T* pPos;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* pPos = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr && pPos >= pCurr->Items + N && pCurr->pNext)
            pPos = pCurr->pNext->Items;
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end()
                                           : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;        // 0x08
    Page** ppTail;      // 0x10
    Page* pCurr;        // 0x18
    Page* pAvail;       // 0x20
    char* pCurrAddPos;  // 0x28
    char* pCurrHeadPos; // 0x30
    unsigned int Size;  // 0x38
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int Mode>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry* pEntries[6];   // 0x00
        Node* pChildren[7];   // 0x30
        unsigned int uiCount; // 0x68
    };

    template <class Functor>
    static BSContainer::ForEachResult IterateNode(const Node* apNode, const Functor& arFunctor)
    {
        unsigned int uiCount = apNode->uiCount;
        if (uiCount) {
            Entry* const* ppEntry = apNode->pEntries;
            Node* const* ppChild = apNode->pChildren;
            for (; uiCount; --uiCount, ++ppEntry, ++ppChild) {
                if (*ppChild && BSTBTreePolicy_IterateNode_hkRefPtr(*ppChild, arFunctor) != BSContainer::kContinue)
                    return BSContainer::kStop;
                if (arFunctor(**ppEntry) != BSContainer::kContinue)
                    return BSContainer::kStop;
            }
            if (*ppChild)
                return BSTBTreePolicy_IterateNode_hkRefPtr(*ppChild, arFunctor);
        }
        return BSContainer::kContinue;
    }
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int Mode>
class BSTBTree : public Allocator, public BSTBTreePolicy<Key, Value, Entry, Allocator, N, Mode>
{
public:
    typedef BSTBTreePolicy<Key, Value, Entry, Allocator, N, Mode> Policy;

    template <class Functor>
    void ForEach(const Functor& arFunctor) const
    {
        if (pRoot)
            Policy::IterateNode(pRoot, arFunctor);
    }

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    typename Policy::Node* pRoot;
    typename Policy::Node* pAvailNodes;
};

template <class Key>
class BSTScrapSet
{
public:
    struct Entry
    {
        Key kKey;
    };

    template <class Functor>
    struct SetForEachConstShimFunctor
    {
        SetForEachConstShimFunctor(Functor& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(const Entry& arEntry) const { return BSClothExtraData_lambda_85e82267_operator_call(&rFunctor, arEntry.kKey); }

        Functor& rFunctor;
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        SetForEachConstShimFunctor<Functor> kShim(arFunctor);
        Map.ForEach(kShim);
    }

    BSTBTree<Key, Key, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

class BSClothExtraData : public NiExtraData
{
public:
    BSClothExtraData(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32> const& arClothDataA,
                     BSTScrapSet<hkRefPtr<hkaSkeleton> > const& arSkeletonSet);

    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;              // 0x18
    BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy> SkeletonSet;     // 0x30
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;      // 0x60
    hkRefPtr<hclBSWorld> spClothWorld;                                               // 0x78
};

// The constructor's lambda: adds one skeleton to SkeletonSet.
struct lambda_85e82267b551e5ecce0eceadf7e0b186
{
    BSContainer::ForEachResult operator()(const hkRefPtr<hkaSkeleton>& arspSkeleton) const;

    BSClothExtraData* pThis;
};

typedef BSTScrapSet<hkRefPtr<hkaSkeleton> >::SetForEachConstShimFunctor<lambda_85e82267b551e5ecce0eceadf7e0b186> SkeletonShim;
typedef BSTBTree<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton> >::Entry,
                 BSTObjectArenaScrapAlloc, 128, 0> SkeletonTree;

// The game's own copies for this lambda: the lambda body, and BSTBTreePolicy::IterateNode for deeper nodes (found by ADL).
BSContainer::ForEachResult BSClothExtraData_lambda_85e82267_operator_call(const lambda_85e82267b551e5ecce0eceadf7e0b186* apClosure,
                                         const hkRefPtr<hkaSkeleton>& arspSkeleton);
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_hkRefPtr(const SkeletonTree::Node* apNode, const SkeletonShim& arFunctor);

// src: PC_PDB_2019 0x141da64a0
BSClothExtraData::BSClothExtraData(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32> const& arClothDataA,
                                   BSTScrapSet<hkRefPtr<hkaSkeleton> > const& arSkeletonSet)
    : NiExtraData(BSClothExtraData_ExtraDataStr)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(50), false, 0, 0);
    for (const hkRefPtr<hclClothData>& spClothData : arClothDataA)
        ClothDataA.Add(spClothData.val());

    lambda_85e82267b551e5ecce0eceadf7e0b186 kAddSkeleton = { this };
    arSkeletonSet.ForEach(kAddSkeleton);
}
}   // namespace ns_BSClothExtraData_ctor_BSTObjectArena
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141da6720  bshavok/BSClothExtraData.cpp:54
namespace ns_BSClothExtraData_dtor {
struct hkReferencedObject { virtual void Delete(unsigned);virtual void slot1();virtual void getClassType();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned n):old(etMemContextS){etMemContextS=n;}~Tag(){etMemContextS=old;}};
struct Array{BSTArrayHeapAllocator allocator;BSTArrayBase base;void BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(bool);void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(bool);};void BSTArrayBase_dtor(BSTArrayBase*);void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
struct World:hkReferencedObject{void hclBSWorld_RemoveClothInstances(Array*);};
struct Table{void* unk00;unsigned long long kernel00,kernel08,kernel10,kernel18,kernel20;};void BSTScatterTableBase_KillTable_hkRefPtr(void*,void(*)(),bool);void BSTScatterTableKernel_NoOpFunctor_hkRefPtr();extern void* BSClothExtraData_vftable[];
struct BSClothExtraData{void** vtable;unsigned long long unk08,unk10;Array clothData;Table skeletons;Array instances;World* world;void NiExtraData_dtor();void BSClothExtraData_dtor();};
// src: PC_PDB_2019 0x141da6720
void BSClothExtraData::BSClothExtraData_dtor(){vtable=BSClothExtraData_vftable;{Tag tag(0x32);if(world&&instances.base.size){world->hclBSWorld_RemoveClothInstances(&instances);if(world)world->Drop();world=0;}}if(world)world->Drop();world=0;instances.BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(true);BSTArrayBase_dtor(&instances.base);BSTArrayHeapAllocator_dtor(&instances.allocator);BSTScatterTableBase_KillTable_hkRefPtr(&skeletons.kernel00,BSTScatterTableKernel_NoOpFunctor_hkRefPtr,true);clothData.BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(true);BSTArrayBase_dtor(&clothData.base);BSTArrayHeapAllocator_dtor(&clothData.allocator);NiExtraData_dtor();}
}   // namespace ns_BSClothExtraData_dtor

// @f4 0x141da6890  bshavok/BSClothExtraData.cpp:169
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_BSClothExtraData_CreateInstance {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
class NiTransform {
public:
  NiMatrix3 rotate;
  __m128 translateAndScale;
};
extern void NiQuaternion_FromRotation(NiQuaternion *, const NiMatrix3 &);
extern void hkRotationf_set(hkRotationf *, const hkQuaternionf &);
extern __m128 DirectX_g_XMMask3;
extern __declspec(thread) unsigned etMemContextS;
struct HeapScope {
  unsigned previous;
  HeapScope() : previous(etMemContextS) { etMemContextS = 50; }
  ~HeapScope() { etMemContextS = previous; }
};
struct hclSimClothData {
  char simData[224];
  int m_simClothPoses_m_size;
};
struct Options {
  unsigned m_initialState;
  bool m_setPose;
  unsigned m_poseIndex;
  hkTransformf m_transform;
};
class hclClothData {
public:
  char objectData[24];
  hclSimClothData **simCloths;
  int count;
};
struct InstantiationInput {
  void *methods;
  NiAVObject *pRoot3d;
  const void *skeletonSet;
  NiTransform InitialTransform;
};
struct InstantiationOutput {
  void *buffer;
};
struct InstantiationUtil {
  char setup[32];
  NiAVObject *pCloth3d;
  char MeshA[64];
};
extern void hclClothData_InstanceOptions_ctor(Options *);
extern hclClothInstance *hclClothData_createInstance(const hclClothData *, Options *);
extern void BSClothUtils_BSInstantiationInput_ctor(InstantiationInput *, NiAVObject *, void *,
                          hclClothInstance *, const NiTransform &);
extern void BSClothUtils_BSInstantiationUtil_ctor(InstantiationUtil *, NiAVObject *,
                          InstantiationInput *, InstantiationOutput *);
extern void BSClothUtils_BSInstantiationUtil_instantiate(InstantiationUtil *);
extern void BSTObjectArena_dtor_BSClothUtils(void *);
class hclBSClothParameterizedWindAction {
public:
  char action[88];
  bool enabled;
};
extern hclBSClothParameterizedWindAction *bhkWorld_GetRandomWindActionFromPool();
extern void hclClothInstance_addAction(hclClothInstance *,
                          hclBSClothParameterizedWindAction *);
extern void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct IteratorBase {
  ~IteratorBase() {}
};
template <class T> struct ClothIter : IteratorBase {
  T *p;
  ClothIter(T *v) : p(v) {}
  T &operator*() const { return *p; }
  ClothIter &operator++() {
    ++p;
    return *this;
  }
  bool operator!=(const ClothIter &it) const { return p != it.p; }
};
template <class T> struct ClothArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ClothIter<T> begin() {
    T *p;
    if (!count.size)
      p = 0;
    else
      p = static_cast<T *>(allocator.data);
    return p;
  }
  ClothIter<T> end() {
    T *p;
    if (!count.size)
      p = 0;
    else
      p = static_cast<T *>(allocator.data) + count.size;
    return p;
  }
  void append(T value) {
    struct Functor {
      void *vtable;
      BSTArrayHeapAllocator *allocator;
    } f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &allocator};
    unsigned i = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        allocator.capacity, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (i != ~0u) {
      T *p = static_cast<T *>(allocator.data) + i;
      if (p) {
        if (value)
          value->addReference();
        new (p) T(value);
      }
    }
  }
};
class hclBSWorld;
class BSClothExtraData {
public:
  char extraData[24];
  ClothArray<hclClothData *> ClothDataA;
  char SkeletonSet[48];
  ClothArray<hclClothInstance *> ClothInstanceA;
  hclBSWorld* spClothWorld;
  bool CreateInstance(NiAVObject &, const NiTransform &, NiAVObject *);
};
// src: PC_PDB_2019 0x141da6890
bool BSClothExtraData::CreateInstance(NiAVObject &arCloth3d,
                                      const NiTransform &arRootTransf,
                                      NiAVObject *apRoot3d) {
  HeapScope scope;
  if (!ClothInstanceA.count.size) {
    for (auto cloth : ClothDataA) {
      NiQuaternion rotation;
      NiQuaternion_FromRotation(&rotation, arRootTransf.rotate);
      hkQsTransformf clothTransf;
      clothTransf.m_rotation.m_vec(0) = rotation.x;
      clothTransf.m_rotation.m_vec(1) = rotation.y;
      clothTransf.m_rotation.m_vec(2) = rotation.z;
      clothTransf.m_rotation.m_vec(3) = rotation.w;
      clothTransf.m_rotation.normalize();
      clothTransf.m_translation.m_quad =
          _mm_and_ps(arRootTransf.translateAndScale, DirectX_g_XMMask3);
      clothTransf.m_scale.m_quad = _mm_shuffle_ps(
          arRootTransf.translateAndScale, arRootTransf.translateAndScale, 255);
      Options options;
      hclClothData_InstanceOptions_ctor(&options);
      hkRotationf_set(&options.m_transform.getRotation(), clothTransf.m_rotation);
      options.m_transform.setTranslation(clothTransf.m_translation);
      bool enabled = true;
      for (int i = 0; i < cloth->count && enabled; ++i)
        enabled = cloth->simCloths[i] && cloth->simCloths[i]->m_simClothPoses_m_size;
      options.m_setPose = enabled;
      options.m_poseIndex = 0;
      hclClothInstance *inst = hclClothData_createInstance(cloth, &options);
      InstantiationOutput bufferInstOut;
      InstantiationInput bufferInstInput;
      BSClothUtils_BSInstantiationInput_ctor(&bufferInstInput, apRoot3d, &SkeletonSet, inst,
                    arRootTransf);
      InstantiationUtil clothInstUtil;
      BSClothUtils_BSInstantiationUtil_ctor(&clothInstUtil, &arCloth3d, &bufferInstInput,
                    &bufferInstOut);
      BSClothUtils_BSInstantiationUtil_instantiate(&clothInstUtil);
      ClothInstanceA.append(inst);
      inst->removeReference();
      hclBSClothParameterizedWindAction *wind = bhkWorld_GetRandomWindActionFromPool();
      hclClothInstance_addAction(inst, wind);
      wind->enabled = true;
      BSTObjectArena_dtor_BSClothUtils(clothInstUtil.MeshA);
    }
  }
  return ClothInstanceA.count.size != 0;
}
}   // namespace ns_BSClothExtraData_CreateInstance
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141da6c30  bshavok/BSClothExtraData.cpp:210
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSClothExtraData_SetWorld {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141da6c30 (function name and parameter)
class hclClothData;
class hclBSWorld;
class hclSimClothInstance;
class hclBuffer;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_HAVOK_SYSTEM = 0x32
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

template <class T> class BSTArrayConstIterator;

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, the destructor, operator!=)
template <class T>
class BSTArrayConstIterator
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};


// src: PDB 1.10.155 (class template over the kit's allocator and base: begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

class hclClothInstance;

// src: PDB 1.10.155 (base, the destructor, the constructor, the size, 0xa0, gaps named by their offset)
class hclWorld : public hkReferencedObject
{
public:
    struct Options;
    hclWorld(const Options& );
    virtual ~hclWorld();

    unsigned char unknown010[0x90];
};

// src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, the size, 0xa8, gaps named by their offset)
class hclBSWorld : public hclWorld
{
public:
    hclBSWorld(const hclWorld::Options& );

    void AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA);
    void RemoveClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA);

    BSReadWriteLock WorldLock;
};


namespace BSClothUtils
{
    // src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, the size, 0x1c0, gaps named by their offset)
    class BSTransformSet : public hclTransformSet
    {
    public:
        bool QClothSupportsLOD() const;
        void ResetPrediction();

        unsigned char unknown030[0x168];
        int AnimateStateIndex;
        unsigned char unknown19c[0x4];
        int TransitionToSimulateStage;
        unsigned char unknown1a4[0x1c];
    };
}

// src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, the size, 0x60, gaps named by their offset)
class hclClothInstance : public hkReferencedObject
{
public:
    hclClothInstance(const hclClothData*, unsigned int, const hkTransformf& );

    void setCurrentState(unsigned int state);

    unsigned char unknown010[0x30];
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    unsigned char unknown050[0x10];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the members used, at their offsets, static members, the size, 0x80, gaps named by their offset)
class BSClothExtraData : public NiExtraData
{
public:
    void SetWorld(hclBSWorld* apWorld);

    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;
    unsigned char unknown030[0x30];
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};

// src: PC_PDB_2019 0x141da6c30
void BSClothExtraData::SetWorld(hclBSWorld* apWorld)
{
    AutoMemContext memContext(MC_HAVOK_SYSTEM, false, __FILE__, __LINE__);
    if (apWorld != spClothWorld.val() && ClothInstanceA.size != 0)
    {
        if (spClothWorld.val())
            spClothWorld->RemoveClothInstances(ClothInstanceA);
        spClothWorld = apWorld;
        if (apWorld)
        {
            apWorld->AddClothInstances(ClothInstanceA);
            for (BSTArrayIterator<hkRefPtr<hclClothInstance>> iter = ClothInstanceA.begin(), iterEnd = ClothInstanceA.end(); iter != iterEnd; ++iter)
            {
                hclClothInstance* pInstance = (*iter).val();
                unsigned int uiState = 0;
                if (pInstance->m_transformSets.getSize() > 0)
                {
                    BSClothUtils::BSTransformSet* pSet = static_cast<BSClothUtils::BSTransformSet*>(pInstance->m_transformSets[0]);
                    if (pSet->QClothSupportsLOD())
                        uiState = pSet->AnimateStateIndex;
                }
                pInstance->setCurrentState(uiState);
                for (int i = 0; i < pInstance->m_transformSets.getSize(); ++i)
                {
                    BSClothUtils::BSTransformSet* pSet = static_cast<BSClothUtils::BSTransformSet*>(pInstance->m_transformSets[i]);
                    pSet->ResetPrediction();
                    pSet->TransitionToSimulateStage = -1;
                }
            }
        }
    }
}
}   // namespace ns_BSClothExtraData_SetWorld
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141da7c30  bshavok/BSClothExtraData.cpp:85
namespace ns_BSClothExtraData_lambda_044ceb00_operator_call {
extern void* hkContainerHeapAllocator_s_alloc;

void* hclClothData_staticClass(void* obj);
void hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
void hkStringPtr_ctor_2(void* dst, const void* src);
void hkStringPtr_dtor(void* str);

struct hkReferencedObject {
    virtual void Unk00();
    virtual void Unk08();
    virtual void getClassType();
    virtual void DeleteThis(); // +0x18

    volatile long m_refAndFlags; // +0x08 (low 16 = refcount, high 16 = memSizeAndFlags)

    __forceinline void addReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur + 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
        }
    }

    __forceinline void removeReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct Str {
    void* ptr;
    __forceinline Str() {}
    __forceinline Str(const Str& o) { hkStringPtr_ctor_2(this, &o); }
    __forceinline ~Str() { hkStringPtr_dtor(this); }
};

struct RefPtr {
    hkReferencedObject* ptr;
    __forceinline RefPtr() {}
    __forceinline RefPtr(const RefPtr& o) {
        if (o.ptr) o.ptr->addReference();
        ptr = o.ptr;
    }
    __forceinline ~RefPtr() {
        if (ptr) ptr->removeReference();
        ptr = 0;
    }
};

struct Entry {
    Str a;
    Str b;
    RefPtr ref;
    __forceinline Entry() {}
    __forceinline Entry(const Entry& o) : a(o.a), b(o.b), ref(o.ref) {}
    __forceinline ~Entry() {}
};

Entry* hkRootLevelContainer_NamedVariant_ctor_char(Entry* dst, void* p1, void* p2, void* p3);

struct Arr {
    Entry* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct Ctx {
    Arr* arr;
};

int32_t BSClothExtraData_lambda_044ceb00_operator_call(Ctx* ctx, void* pclothData)
{
    void* name = hclClothData_staticClass(ctx);
    Entry tmp;
    Entry* src = hkRootLevelContainer_NamedVariant_ctor_char(&tmp, 0, pclothData, name);
    Arr* arr = ctx->arr;
    if (arr->m_size == (arr->m_capacityAndFlags & 0x3FFFFFFF)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, sizeof(Entry));
    }
    Entry* dst = &arr->m_data[arr->m_size];
    if (dst) {
        new (dst) Entry(*src);
    }
    arr->m_size++;
    return BSContainer::Continue;
}
}   // namespace ns_BSClothExtraData_lambda_044ceb00_operator_call

// @f4 0x141da7d80  bshavok/BSClothExtraData.cpp:91
namespace ns_BSClothExtraData_lambda_aad48b3b_operator_call {
extern void* hkContainerHeapAllocator_s_alloc;

void* hkaSkeleton_staticClass(void* obj);
void hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
void hkStringPtr_ctor_2(void* dst, const void* src);
void hkStringPtr_dtor(void* str);

struct hkReferencedObject {
    virtual void Unk00();
    virtual void Unk08();
    virtual void getClassType();
    virtual void DeleteThis(); // +0x18

    volatile long m_refAndFlags; // +0x08 (low 16 = refcount, high 16 = memSizeAndFlags)

    __forceinline void addReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur + 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
        }
    }

    __forceinline void removeReference() {
        if (*((uint16_t*)&m_refAndFlags + 1) != 0) {
            long cur, next;
            do {
                cur = m_refAndFlags;
                next = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_refAndFlags, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct Str {
    void* ptr;
    __forceinline Str() {}
    __forceinline Str(const Str& o) { hkStringPtr_ctor_2(this, &o); }
    __forceinline ~Str() { hkStringPtr_dtor(this); }
};

struct RefPtr {
    hkReferencedObject* ptr;
    __forceinline RefPtr() {}
    __forceinline RefPtr(const RefPtr& o) {
        if (o.ptr) o.ptr->addReference();
        ptr = o.ptr;
    }
    __forceinline ~RefPtr() {
        if (ptr) ptr->removeReference();
        ptr = 0;
    }
};

struct Entry {
    Str a;
    Str b;
    RefPtr ref;
    __forceinline Entry() {}
    __forceinline Entry(const Entry& o) : a(o.a), b(o.b), ref(o.ref) {}
    __forceinline ~Entry() {}
};

Entry* hkRootLevelContainer_NamedVariant_ctor_char(Entry* dst, void* p1, void* p2, void* p3);

struct Arr {
    Entry* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct Ctx {
    Arr* arr;
};

int32_t BSClothExtraData_lambda_aad48b3b_operator_call(Ctx* ctx, void* pskeleton)
{
    void* name = hkaSkeleton_staticClass(ctx);
    Entry tmp;
    Entry* src = hkRootLevelContainer_NamedVariant_ctor_char(&tmp, 0, pskeleton, name);
    Arr* arr = ctx->arr;
    if (arr->m_size == (arr->m_capacityAndFlags & 0x3FFFFFFF)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, sizeof(Entry));
    }
    Entry* dst = &arr->m_data[arr->m_size];
    if (dst) {
        new (dst) Entry(*src);
    }
    arr->m_size++;
    return BSContainer::Continue;
}
}   // namespace ns_BSClothExtraData_lambda_aad48b3b_operator_call

// @f4 0x141daaa60  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRootLevelContainer_NamedVariant_pushBack {





class hkRootLevelContainer
{
public:
    class NamedVariant
    {
    public:
        __forceinline NamedVariant(const NamedVariant& other)
            : m_name(other.m_name), m_className(other.m_className), m_variant(other.m_variant)
        {
        }

        hkStringPtr m_name;
        hkStringPtr m_className;
        hkRefVariant m_variant;
    };
};


template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141daaa60
template <>
void hkArrayBase<hkRootLevelContainer::NamedVariant>::_pushBack(hkMemoryAllocator& alloc,
                                                               const hkRootLevelContainer::NamedVariant& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkRootLevelContainer::NamedVariant));
    new (&m_data[m_size]) hkRootLevelContainer::NamedVariant(t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkRootLevelContainer_NamedVariant_pushBack
