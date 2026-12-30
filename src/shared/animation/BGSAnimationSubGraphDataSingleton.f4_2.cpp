// Functions of shared/animation/BGSAnimationSubGraphDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <type_traits>
#include <new>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/SubgraphIdentifier.h"
#include "types/BGSKeyword.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x140030140  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:104
namespace ns_BGSAnimationSubGraphDataSingleton_ctor {
class BGSAnimationSubGraphDataSingleton;
extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T, template <class> class Storage>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T>>>
{
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <>
inline BGSAnimationSubGraphDataSingleton*&
BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer>::Instance()
{
    return BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
}

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Storage, class Hash> struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<unsigned, unsigned, BSTScatterTableDefaultKVStorage> SubGraphIndexEntry;
extern const SubGraphIndexEntry BSTScatterTableKernel_deadbeef;

class SubGraphIndexKernel
    : BSTScatterTableTraits<unsigned, unsigned, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned>>,
      BSTScatterTableDefaultHashPolicy<unsigned>
{
protected:
    explicit SubGraphIndexKernel(const SubGraphIndexEntry* sentinel)
        : capacity(0), freeCount(0), lastFree(0), endEntry(sentinel) {}

private:
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const SubGraphIndexEntry* endEntry;
};

class SubGraphIndexTable : SubGraphIndexKernel
{
public:
    SubGraphIndexTable() : SubGraphIndexKernel(&BSTScatterTableKernel_deadbeef), entries(nullptr) {}

private:
    BSTScatterTableHeapAllocator<SubGraphIndexEntry> allocator;
    SubGraphIndexEntry* entries;
};

struct SubGraphIndexMap : BSTScatterTableDefaultKVStorage, SubGraphIndexTable {};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);

class ListTable;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase elements;
};

class BSReadWriteLock
{
public:
    BSReadWriteLock();

private:
    unsigned writerThread;
    volatile unsigned lockState;
};

class BGSAnimationSubGraphDataSingleton
    : public BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    BGSAnimationSubGraphDataSingleton();

private:
    SubGraphIndexMap raceIndex;
    BSTArray<ListTable> raceSubGraphs;
    BSReadWriteLock lock;
};

// src: PDB 1.10.155
BGSAnimationSubGraphDataSingleton::BGSAnimationSubGraphDataSingleton()
    : raceIndex(), raceSubGraphs(), lock(BSReadWriteLock())
{}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ctor

// @f4 0x140031830  shared/animation/BGSAnimationSubGraphDataSingleton.cpp:497
namespace ns_RaceSubGraphData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ObjectList;
void BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(ObjectList* list, uint32_t first, uint32_t count);

// A heap array whose items need destroying.
struct ObjectList : BSTArrayHeapAllocator, BSTArrayBase {
    ~ObjectList() {
        if (data) {
            BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(this, 0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// A heap array of plain items.
struct PlainList : BSTArrayHeapAllocator, BSTArrayBase {
    ~PlainList() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ListPair {
    ObjectList objects;
    PlainList plain;
};

struct SmallArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);

// The block of a small array: a few items live inside it, more go to the heap.  src: modding community (BSTSmallArrayHeapAllocator)
struct SmallArrayAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineItems[8];
    };

    void* GetData() { return local ? inlineItems : heap; }
};

struct SmallList {
    ~SmallList() {
        if (allocator.GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

// Ten list pairs and a small list.  src: reasoned name (what it holds)
struct ListTable {
    ~ListTable();

    ListPair pairs[10];
    SmallList small;
};

// The members do all the work: the small list goes first, then the pairs from last to first.
ListTable::~ListTable() {
}
}   // namespace ns_RaceSubGraphData_dtor

// @f4 0x140033e20  bscore/BSTArray.inl:1408
namespace ns_BSTArray_ConstructItems_BGSAnimationSubGraphDataSingleton {
class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : int;
};
class BSFixedString;
struct SubgraphIdentifier;
template<class T> class BSScrapArray;
template<class T, unsigned N> class BSTSmallArray;
template<class T, class A, unsigned N> class BSTObjectArena;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> AnimationPaths;
typedef BSScrapArray<const BGSKeyword*> Keywords;

extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier*);
extern void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator(BSTSmallArray<const BGSKeyword*, 1>*, const Keywords&);
extern void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc(BSTSmallArray<BSFixedString, 1>*, const AnimationPaths&);
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
extern const char* BSFixedString_QString(const BSFixedString* self);
extern bool BSSubBehaviorUtils_CreateID_BSTObjectArena(const char* apGraphFilename, const AnimationPaths& arAnimationPathA,
                          SubgraphIdentifier& arIdentifier);
extern unsigned CalculateKeywordArrayRank(const BSTSmallArray<const BGSKeyword*, 1>& arKeywordA);

struct SubgraphIdentifier {
    unsigned __int64 identifier;
    SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
};

class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q, class R, class S, class U>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1, R aP2, S aP3, U aP4);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N>> {
public:
    explicit BSTSmallArray(const BSScrapArray<T>& other) { BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSScrapArrayAllocator(this, other); }
    explicit BSTSmallArray(const AnimationPaths& other) { BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArenaScrapAlloc(this, other); }
};

struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA, TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    unsigned uiRank, uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;

    SubGraphData(const BGSAnimationSubGraphDataSingleton::Role& areRole,
                 const Keywords& arActorKeywordA, const Keywords& arTargetKeywordA,
                 const BSFixedString& arGraphName, const AnimationPaths& arAnimationPathA)
        : ActorKeywordA(arActorKeywordA), TargetKeywordA(arTargetKeywordA), AnimationPathA(arAnimationPathA),
          eRole(areRole), GraphName(arGraphName), uiRank(0), uiOrder(0), bFirst(false)
    {
        BSSubBehaviorUtils_CreateID_BSTObjectArena(BSFixedString_QString(&GraphName), arAnimationPathA, Identifier);
        uiRank = CalculateKeywordArrayRank(ActorKeywordA);
    }
};

typedef BGSAnimationSubGraphDataSingleton::Role Role;
template<> template<>
// src: PC_PDB_2019 0x140033e20
void BSTArray<SubGraphData, BSTArrayHeapAllocator>::ConstructItems<const Role&, const Keywords&, const Keywords&,
                                                                  const BSFixedString&, const AnimationPaths&>(
    unsigned aiStartIndex, unsigned aiCount, const Role& aP0, const Keywords& aP1, const Keywords& aP2,
    const BSFixedString& aP3, const AnimationPaths& aP4)
{
    SubGraphData* next = static_cast<SubGraphData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SubGraphData(aP0, aP1, aP2, aP3, aP4);
}
}   // namespace ns_BSTArray_ConstructItems_BGSAnimationSubGraphDataSingleton

// @f4 0x140033f20  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_RaceSubGraphData {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator() and BSTArrayBase::BSTArrayBase().  src: symbol map
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_HeapArray {
public:
    Unknown_HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The sub-graph data of one race and one set of keywords.  src: PC_PDB_2019 SubGraphDataArray
class SubGraphDataArray {
public:
    Unknown_HeapArray SubGraphDataA;
    Unknown_HeapArray ActorKeywordCountStartIndexA;
};

// A BSTSmallArray<unsigned int, 2>.  src: PC_PDB_2019 BSTSmallArray<unsigned int,2>
class Unknown_SmallArray {
public:
    Unknown_SmallArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    uint32_t* Data()
    {
        uint32_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<uint32_t*>(local);
        } else {
            pData = static_cast<uint32_t*>(heap);
        }
        return pData;
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            uint32_t* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

// The animation sub-graph data shared by some races.  src: PC_PDB_2019 RaceSubGraphData
class RaceSubGraphData {
public:
    explicit RaceSubGraphData(uint32_t auiRace) : ucUseCount(0) { OwnedRaceA.Add(auiRace); }

    SubGraphDataArray SubGraphDataArrayA[10];
    Unknown_SmallArray OwnedRaceA;
    uint8_t ucUseCount;
};

// A BSTArray<RaceSubGraphData> on the heap allocator.  src: PC_PDB_2019 BSTArray<RaceSubGraphData,BSTArrayHeapAllocator>
class Unknown : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // ConstructItems<unsigned int>: builds aiCount items from aiStartIndex on, each from aP0.
    void BSTArray_ConstructItems_RaceSubGraphData(uint32_t aiStartIndex, uint32_t aiCount, uint32_t aP0);
};

// src: PC_PDB_2019 0x140033f20
void Unknown::BSTArray_ConstructItems_RaceSubGraphData(uint32_t aiStartIndex, uint32_t aiCount, uint32_t aP0)
{
    RaceSubGraphData* item = static_cast<RaceSubGraphData*>(data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (item) RaceSubGraphData(aP0);
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_RaceSubGraphData

// @f4 0x140035180
namespace ns_SubGraphData_dtor {
// src: PC_PDB_2019 0x140035180
// SubGraphData::~SubGraphData() (Shared/Animation/BGSAnimationSubGraphDataSingleton.cpp).

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// Defined out of line in the game (0x14002d770).
template <>
BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::~BSTArray();



// src: PC_PDB_2019 (SubGraphData)
struct SubGraphData
{
    ~SubGraphData();

    SubgraphIdentifier Identifier;                     // 00
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA; // 08
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;// 20
    BSTSmallArray<BSFixedString, 1> AnimationPathA;    // 38
    uint32_t eRole;                                    // 50
    BSFixedString GraphName;                           // 58
    unsigned int uiRank;                               // 60
    unsigned int uiOrder;                              // 64
    unsigned short OwnedRaceIndex;                     // 68
    bool bFirst;                                       // 6a
};

SubGraphData::~SubGraphData()
{
}
}   // namespace ns_SubGraphData_dtor

// @f4 0x140035ce0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems {
class BSTSmallArrayHeapAllocatorCore;
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* self);

class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
class BSTSmallArrayHeapAllocatorCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[sizeof(void*)];
    } Buffer;
public:
    void* GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};
template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() {
        if (GetBuffer()) {
            unsigned count = size;
            T* item = static_cast<T*>(GetBuffer());
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : int;
};
struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA, TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    unsigned uiRank, uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140035ce0
void BSTArray<SubGraphData, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SubGraphData* item = static_cast<SubGraphData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~SubGraphData();
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems
