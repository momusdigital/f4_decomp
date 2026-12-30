// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include <Windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/AlwaysMatch.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Group.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSAnimationDBData.h"
#include "NiPointer.h"
#include "shared/OwnedObject.h"
#include "shared/QueuedFile.h"
#include "types/hkbAnimationBindingWithTriggers.h"
#include "types/LoadedBehavior.h"
#include "types/BSSubBehaviorGraphSingleton.h"
#include "types/BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask.h"
#include "enums/BSContainer.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "enums/ProcessResult.h"

// @f4 0x141710800  bsanimation/BSSubBehaviorGraphSingleton.cpp:31
namespace ns_SharedBehaviorGraphData_ctor {
extern const unsigned char BSTScatterTableKernel_deadbeef_hkbAnimationBindingWithTriggers;
extern const unsigned char BSTScatterTableKernel_deadbeef_BSFixedString_int;
extern const unsigned char BSTScatterTableKernel_deadbeef_hkbStateMachine;

// BSTArrayBase::BSTArrayBase() (0x141b10d00); BSTArray.h does not declare it yet, so it is called by placeholder.
void BSTArrayBase_ctor(BSTArrayBase* apArray);

class hkbBehaviorGraph;
class hkbStateMachine;
class BShkbGlobalTransitionData;
struct BSTSmartPointerHavokRefCount;

template <class T, class RefManager = BSTSmartPointerHavokRefCount>
struct BSTSmartPointer
{
    BSTSmartPointer() : pPtr(0) {}
    T* pPtr;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel(const void* apTerminator)
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator((entry_type*)apTerminator) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase(const void* apTerminator)
        : BSTScatterTableKernel<Traits>(apTerminator), pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > base_type;
    BSTDefaultScatterTable(const void* apTerminator) : base_type(apTerminator) {}
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    BSTHashMapBase(const void* apTerminator) : Traits::table_type(apTerminator) {}
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
public:
    BSTHashMap(const void* apTerminator) : BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >(apTerminator) {}
};

// Capacity at +0 (top bit set while the elements use the local buffer), then the pointer or local buffer.
template <unsigned N>
struct BSTSmallArrayHeapAllocator
{
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000u) {}
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // real inline element storage of the small array
    } kData;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
    BSTArray() { BSTArrayBase_ctor(this); }
};

template <class T, int N>
struct BSTSmallArray : BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};


class SharedBehaviorGraphData
{
public:
    SharedBehaviorGraphData();

    BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers> > AnimationBindingMap;
    BSTHashMap<BSFixedString, int> mNameToEventID;
    BSTHashMap<BSFixedString, int> mNameToVariableID;
    BSTHashMap<BSFixedString, int> mNameToCharacterPropertyID;
    hkbBehaviorGraph* pRootSubGraph;
    BSTSmallArray<LoadedBehavior, 1> LoadedSubBehaviorA;
    BSTHashMap<unsigned short, hkbStateMachine*> StateMachineTemplateMap;
    BSTSmartPointer<BShkbGlobalTransitionData> spGlobalTransitionData;
};

// src: PC_PDB_2019 0x141710800
SharedBehaviorGraphData::SharedBehaviorGraphData()
    : AnimationBindingMap(&BSTScatterTableKernel_deadbeef_hkbAnimationBindingWithTriggers),
      mNameToEventID(&BSTScatterTableKernel_deadbeef_BSFixedString_int),
      mNameToVariableID(&BSTScatterTableKernel_deadbeef_BSFixedString_int),
      mNameToCharacterPropertyID(&BSTScatterTableKernel_deadbeef_BSFixedString_int),
      pRootSubGraph(0),
      StateMachineTemplateMap(&BSTScatterTableKernel_deadbeef_hkbStateMachine)
{
}
}   // namespace ns_SharedBehaviorGraphData_ctor

// @f4 0x1417108b0  bsanimation/BSSubBehaviorGraphSingleton.cpp:309
namespace ns_BSSubBehaviorGraphSingleton_ctor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// The end-of-chain marker shared by empty scatter tables.
extern uint32_t BSTScatterTableKernel_deadbeef_SubgraphHandle;

// A BSTHashMap<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData> >.  src: PC_PDB_2019 (48 bytes)
struct Unknown_Map {
    Unknown_Map() : capacity(0), freeCount(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_SubgraphHandle), entries(nullptr) {}

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    const uint32_t* sentinel;
    uint64_t allocatorPad;
    void* entries;
};

// A BSTArray<unsigned char>.
struct Unknown_Array {
    explicit Unknown_Array(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        InitialReserve(reserve);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(uint8_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Add(const uint8_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint8_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<uint8_t*>(allocator.data) + index) uint8_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSSpinLock that starts unlocked.
struct Unknown_Lock : BSSpinLock {
    Unknown_Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// The empty singleton base.  src: PC_PDB_2019 BSSubBehaviorGraphSingleton (base)
class BSSubBehaviorGraphSingleton;

// The singleton's instance.
extern BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

template <class T, class Storage>
struct BSTSingletonSDM {
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = static_cast<T*>(this); }

    uint8_t unk00;
};
struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 BSSubBehaviorGraphSingleton
class BSSubBehaviorGraphSingleton : public BSTSingletonSDM<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    BSSubBehaviorGraphSingleton();

    Unknown_Map SubBehaviorMap;
    Unknown_Array SubBehaviorIDSetA;
    Unknown_Lock InternalsLock;
};

// Registers the singleton and fills the free sub-behavior id set with 0..127.
// src: PC_PDB_2019 0x1417108b0
BSSubBehaviorGraphSingleton::BSSubBehaviorGraphSingleton() : SubBehaviorIDSetA(127)
{
    for (uint8_t i = 1; i < 128; ++i) {
        SubBehaviorIDSetA.Add(i);
    }
}
}   // namespace ns_BSSubBehaviorGraphSingleton_ctor

// @f4 0x1417109a0  bsanimation/BSSubBehaviorGraphSingleton.cpp:317
namespace ns_BSSubBehaviorGraphSingleton_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Member_BSTScatterTableBase_dtor_SubgraphHandle
{
public:
    ~Member_BSTScatterTableBase_dtor_SubgraphHandle() throw();
    char pad[0x28];
};

class Holder
{
public:
    void BSSubBehaviorGraphSingleton_dtor();

    char pad00[0x10];
    Member_BSTScatterTableBase_dtor_SubgraphHandle member;            // 0x10
    LocalBSTArray<void*> entries;      // 0x38
};

extern Holder* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

void Holder::BSSubBehaviorGraphSingleton_dtor()
{
    this->Holder::~Holder();
    BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = 0;
}
}   // namespace ns_BSSubBehaviorGraphSingleton_dtor

// @f4 0x141710a00  bsanimation/BSSubBehaviorGraphSingleton.cpp:322

extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingleton[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingletonDataQueuePolicy[];
extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy;
void* BSSubBehaviorGraphSingleton_ctor(void*);
void* CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy(void*);

void BSSubBehaviorGraphSingleton::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = BSSubBehaviorGraphSingleton_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingleton);
    }
    if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy = CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingletonDataQueuePolicy);
    }
}


// @f4 0x141710a50  bsanimation/BSSubBehaviorGraphSingleton.cpp:328
namespace ns_BSSubBehaviorGraphSingleton_KillSDM {
// src: PC_PDB_2019 0x141710a50

extern "C" void BSTArrayBase_dtor(uint32_t* size);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);
extern "C" void BSTScatterTableBase_dtor_SubgraphHandle(void* table);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t pad14;
    void Destroy() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(&this->size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class CleanupQueue {
public:
    virtual ~CleanupQueue();
};

class BSSubBehaviorGraphSingleton {
public:
    uint8_t pad00[0x10];
    uint8_t SubBehaviorMap[0x28];
    BSTArray<unsigned char> SubBehaviorIDSetA;
    BSSpinLock InternalsLock;

    static void KillSDM();
};

extern "C" BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
extern "C" CleanupQueue* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy;

void BSSubBehaviorGraphSingleton::KillSDM() {
    BSSubBehaviorGraphSingleton* inst = BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
    if (inst) {
        inst->SubBehaviorIDSetA.Destroy();
        BSTScatterTableBase_dtor_SubgraphHandle(inst->SubBehaviorMap);
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = nullptr;
    }
    if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy->~CleanupQueue();
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSSubBehaviorGraphSingleton_KillSDM

// @f4 0x141711150  bsanimation/BSSubBehaviorGraphSingleton.cpp:595
namespace ns_QueuedSubBehaviorHandles_DoOnCollectionFinished {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
}

struct AutoMemContext {
    uint32_t prev;
    AutoMemContext(uint32_t ctx) throw() { // Q14: target has no EH frame
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~AutoMemContext() throw() { // Q14: target has no EH frame
        etMemContextS = prev;
    }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}


namespace BShkbHkxDB {
struct DBTraits {};
}

namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual ~PostFlushNotify() throw(); // Q14: target has no EH frame
        virtual bool OnPostFlush() throw(); // Q14: target has no EH frame
    };
};

template <class T>
class EntryDB {};

template <class Traits, class DB>
class EntryDBTraits {
public:
    struct CArgs {};
};

template <class T, class Args>
class Entry {};

template <class EntryT, class DBT>
class RHandleType {
public:
    void* pEntry;
};
}

typedef BSResource::RHandleType<
    BSResource::Entry<
        BSAnimationDBData*,
        BSResource::EntryDBTraits<
            BShkbHkxDB::DBTraits,
            BSResource::EntryDB<BShkbHkxDB::DBTraits>
        >::CArgs
    >,
    BSResource::EntryDB<BShkbHkxDB::DBTraits>
> HkxDBHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* pObject = 0) throw() { // Q14: target has no EH frame
        m_pObject = pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& ptr) throw() { // Q14: target has no EH frame
        T* p = ptr.m_pObject;
        m_pObject = p;
        if (p) {
            p->IncRefCount();
        }
    }

    ~NiPointer() throw() { // Q14: target has no EH frame
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* pObject) throw() { // Q14: target has no EH frame
        T* pTmp = m_pObject;
        if (pTmp != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pTmp) {
                pTmp->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& ptr) throw() { // Q14: target has no EH frame
        return operator=(ptr.m_pObject);
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T>
    static void IncrementRef(T* p) throw() { // Q14: target has no EH frame
        _InterlockedIncrement(&p->refCount);
    }
    template <class T>
    static void DecrementRef(T* p) throw() { // Q14: target has no EH frame
        if (p) {
            p->DecRefCount();
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    T* ptr;

    BSTSmartPointer() throw() : ptr(0) {} // Q14: target has no EH frame
    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr) { // Q14: target has no EH frame
        if (ptr) {
            RefCountPolicy::IncrementRef(ptr);
        }
    }
    ~BSTSmartPointer() throw() { // Q14: target has no EH frame
        RefCountPolicy::DecrementRef(ptr);
    }

    BSTSmartPointer& operator=(T* p) throw() { // Q14: target has no EH frame
        T* old = ptr;
        if (old != p) {
            if (p) {
                RefCountPolicy::IncrementRef(p);
            }
            ptr = p;
            RefCountPolicy::DecrementRef(old);
        }
        return *this;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw() { // Q14: target has no EH frame
        return operator=(other.ptr);
    }

    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

class BSSubBehaviorGraphSingletonData {
public:
    virtual ~BSSubBehaviorGraphSingletonData() throw(); // Q14: target has no EH frame
    char pad_0008[0x28];
    long refCount;

    void IncRefCount() {
        _InterlockedIncrement(&refCount);
    }
    unsigned int DecRefCount() throw() { // Q14: target has no EH frame
        unsigned int uiCount = _InterlockedDecrement(&refCount);
        if (!uiCount) {
            delete this;
        }
        return uiCount;
    }

    void OnLoadFinished() throw(); // Q14: target has no EH frame
};

class QueuedFile {
public:
    virtual ~QueuedFile() throw(); // Q14: target has no EH frame
    char pad_0008[0x07];
    uint8_t priority;
    char pad_0010[0x20];
    long refCount;
    char pad_0034[0x2C];

    unsigned int DecRefCount() throw() { // Q14: target has no EH frame
        unsigned int uiCount = _InterlockedDecrement(&refCount);
        if (!uiCount) {
            delete this;
        }
        return uiCount;
    }

    void QueueMe() throw(); // Q14: target has no EH frame
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParent;
    uint32_t priority;

    BSAutoQueuedResourceCollection(QueuedFile* parent, uint8_t prio) throw() // Q14: target has no EH frame
        : spCollection() {
        pParent = parent;
        priority = prio;
    }

    virtual ~BSAutoQueuedResourceCollection() throw() { // Q14: target has no EH frame
        if (spCollection) {
            spCollection->QueueMe();
        }
    }

    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->() throw(); // Q14: target has no EH frame
};

struct QueuedSubBehaviorEntry {
    HkxDBHandle handle;
    BSFixedString name;
    uint64_t extra;
};

template <class T, uint32_t N>
class SmallResourceArray {
public:
    uint32_t capacity;
    uint32_t pad_04;
    union {
        T* heap;
        char local[sizeof(T) * N];
    } data;
    uint32_t count;

    __forceinline const T* Data() const {
        return (capacity >> 31) ? reinterpret_cast<const T*>(data.local) : data.heap;
    }

    __forceinline const T& operator[](uint32_t idx) const {
        return Data()[idx];
    }
};

namespace BShkbHkxDB {

class QueuedHandles : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    char pad_0068[0x20];
    SmallResourceArray<QueuedSubBehaviorEntry, 2> resources;
    char pad_00c8[0x18];

protected:
    template <class F>
    void ForEachLoadedHandle(F& arFunctor) const throw(); // Q14: target has no EH frame
};

template <class F>
void QueuedHandles::ForEachLoadedHandle(F& arFunctor) const throw() { // Q14: target has no EH frame
    BSContainer::ForEachResult res = BSContainer::kContinue;
    for (uint32_t i = 0; i < resources.count && res == BSContainer::kContinue; ++i) {
        res = arFunctor(resources[i].name, resources[i].handle);
    }
}

}

namespace {

class QueuedSubBehaviorHandles;

struct LoadAppropriateDataFunctor {
    BSSubBehaviorGraphSingletonData* pData;
    BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles>* pCollection;
    bool bMore;

    LoadAppropriateDataFunctor(const NiPointer<BSSubBehaviorGraphSingletonData>& data,
                               BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles>* coll) throw() { // Q14: target has no EH frame
        pData = data;
        pCollection = coll;
        bMore = false;
    }

    BSContainer::ForEachResult operator()(const BSFixedString& name, const HkxDBHandle& handle) throw(); // Q14: target has no EH frame
};

class QueuedSubBehaviorHandles : public BShkbHkxDB::QueuedHandles {
public:
    NiPointer<BSSubBehaviorGraphSingletonData> spData;

private:
    // Processes completed sub-behavior handle loads and queues follow-up loads or finalizes.
    // src: symbol index (?DoOnCollectionFinished@QueuedSubBehaviorHandles@?A0x011e4942@@EEAAXXZ)
    virtual void DoOnCollectionFinished();
};

void QueuedSubBehaviorHandles::DoOnCollectionFinished() {
    AutoMemContext memCtx(0x73);
    NiPointer<BSSubBehaviorGraphSingletonData> localData(spData);
    if (localData) {
        BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles> autoQueue(this, priority);
        LoadAppropriateDataFunctor loadFunctor(localData, &autoQueue);
        ForEachLoadedHandle(loadFunctor);
        if (loadFunctor.bMore) {
            autoQueue->spData = localData;
        } else {
            localData->OnLoadFinished();
        }
    }
    spData = 0;
}

}
}   // namespace ns_QueuedSubBehaviorHandles_DoOnCollectionFinished

// @f4 0x141711330  bsanimation/BSSubBehaviorGraphSingleton.cpp:220
namespace ns_BSSubBehaviorGraphSingleton_lambda_a86ae8b2_operator_call {
struct FixedString;
struct TextField;

// Menu with a text field and a pending-update flag.
struct TextMenu
{
    uint8_t headerData[0x158];
    TextField* field;        // 0x158
    uint8_t pad160[0x44];
    bool needsUpdate;        // 0x1a4
};

// Callback state: the menu it updates.
struct SetTextCallback
{
    TextMenu* menu;

    int BSSubBehaviorGraphSingleton_lambda_a86ae8b2_operator_call(const FixedString& text);
};

const char* BSFixedString_QString(const FixedString& text);
void BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed(TextField* field, const char* text);

// Puts the text into the menu's field when it has one and marks the menu for update.
int SetTextCallback::BSSubBehaviorGraphSingleton_lambda_a86ae8b2_operator_call(const FixedString& arFileToLoad)
{
    if (menu->field)
        BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed(menu->field, BSFixedString_QString(arFileToLoad));
    menu->needsUpdate = true;
    return BSContainer::Continue;
}
}   // namespace ns_BSSubBehaviorGraphSingleton_lambda_a86ae8b2_operator_call

// @f4 0x141711600  bsanimation/BSSubBehaviorGraphSingleton.cpp:456
namespace ns_GetAnimationFilenameFromPath {
// Real name: anonymous namespace::GetAnimationFilenameFromPath  // src: PC_PDB_2019 0x141711600
// Splits an animation file path into its extension and the extension-less filename.

// src: PDB 1.10.155 BSStaticStringT<260>
struct StaticString260
{
    char pMemberString[260];
    const char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern "C" {
extern const unsigned char str_empty[];

bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(StaticString260* self, const char* text, unsigned __int64 length);
bool FilePathUtilities_SplitPath(const char* path, StaticString260* directory, StaticString260* filename);
bool FilePathUtilities_SplitExt(const char* path, StaticString260* name, StaticString260* extension);
BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* text);
BSFixedString& BSFixedString_operator_assign_2(BSFixedString* self, BSFixedString&& other);
void BSFixedString_dtor(BSFixedString* self);
}

void GetAnimationFilenameFromPath(const char* apAnimationFilePath, StaticString260* arFilenameWithExtension,
                   BSFixedString* arFilenameSansExtension)
{
    StaticString260 tempString;
    StaticString260 animNameWithoutExtension;

    tempString.pString = nullptr;
    animNameWithoutExtension.pString = nullptr;
    animNameWithoutExtension.sLen = 0;
    animNameWithoutExtension.sMaxLen = 0;
    tempString.sLen = 0;
    tempString.sMaxLen = 0;

    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(arFilenameWithExtension, apAnimationFilePath, 0);

    const char* animationName = reinterpret_cast<const char*>(str_empty);
    const char* pathForSplit =
        arFilenameWithExtension->pString ? arFilenameWithExtension->pString : animationName;
    FilePathUtilities_SplitPath(pathForSplit, &tempString, arFilenameWithExtension);

    const char* pathForExtension =
        arFilenameWithExtension->pString ? arFilenameWithExtension->pString : animationName;
    FilePathUtilities_SplitExt(pathForExtension, &animNameWithoutExtension, &tempString);

    if (animNameWithoutExtension.pString != nullptr)
        animationName = animNameWithoutExtension.pString;

    BSFixedString nameHolder;
    BSFixedString* constructed = BSFixedString_ctor_char(&nameHolder, animationName);
    BSFixedString_operator_assign_2(arFilenameSansExtension, static_cast<BSFixedString&&>(*constructed));
    BSFixedString_dtor(&nameHolder);
}
}   // namespace ns_GetAnimationFilenameFromPath

// @f4 0x1417116f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSSubBehaviorGraphSingleton_lambda_506b6764_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSSubBehaviorGraphSingleton_lambda_506b6764_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSSubBehaviorGraphSingleton_lambda_506b6764_operator_call

// @f4 0x141711780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSSubBehaviorGraphSingleton_lambda_696994dc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSSubBehaviorGraphSingleton_lambda_696994dc_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSSubBehaviorGraphSingleton_lambda_696994dc_operator_call

// @f4 0x1417117d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSSubBehaviorGraphSingleton_lambda_696994dc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSSubBehaviorGraphSingleton_lambda_696994dc_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSSubBehaviorGraphSingleton_lambda_696994dc_helper_func_cdecl

// @f4 0x1417119b0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BSFixedString {
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable;
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" uint32_t BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BSFixedString(Cls* self, void* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t index = reinterpret_cast<BSTArrayBase*>(&self->size)->AddUninitialized(functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFFU) {
        void* slot = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (slot != nullptr) {
            BSFixedString_ctor_2(slot, aP0);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BSFixedString

// @f4 0x141711a30  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_hkStringPtr {
struct Object;
struct Object2;

struct Object
{
    void** m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
Object2* hkStringPtr_ctor_2(void*, void*);
void hkStringPtr_dtor(Object2*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void BSFixedString_ctor_char(void*, unsigned __int64);

int BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_hkStringPtr(Object* apArg1, void* aP0)
{
    StackObj20 tmp;
    __int64 tmp2;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m10, &tmp, value, 8);
    tmp.m0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (result != -1)
    {
        Object2* result2 = hkStringPtr_ctor_2(&tmp2, aP0);
        void** dest = apArg1->m0 + result;
        Object2* result3 = result2;
        if (dest)
        {
            BSFixedString_ctor_char(dest, ((unsigned __int64)result3->m0) & 0xfffffffffffffffe);
        }
        hkStringPtr_dtor(result3);
    }
    hkStringPtr_dtor((Object2*)aP0);
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_hkStringPtr

// @f4 0x141711ae0  bssystem/IDeferredDeleter.h:479
namespace ns_IDDQueueCollection_AddToQueue_BSSubBehaviorGraphSingletonData {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSSubBehaviorGraphSingletonData
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();
    char pad08[0x30 - 8];
    volatile long m_uiRefCount;     // 0x30
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) throw() : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement((long*)&m_pObject->m_uiRefCount);
    }
    ~NiPointer() throw()
    {
        if (m_pObject && AtomicDecrement((long*)&m_pObject->m_uiRefCount) == 0)
            delete m_pObject;
    }
    T* m_pObject;
};

template <class T, int N>
class QueueWithOverflow
{
public:
    void Push(const T& item) throw();
    char data[0xF00];
};

class IGCQueue
{
public:
    virtual bool IsEnabled();
};

class CleanupQueue : public IGCQueue
{
public:
    char pad08[0x80 - 8];
    QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>, 64> ItemQueue;   // 0x80
};

void IDDQueueCollection_AddToQueue_BSSubBehaviorGraphSingletonData(IGCQueue* collection, const NiPointer<BSSubBehaviorGraphSingletonData>& aObject, CleanupQueue& aQueue)
{
    if (collection->IsEnabled())
    {
        ScopedMemoryContext scope(0x73);
        aQueue.ItemQueue.Push(aObject);
    }
    else
    {
        ScopedMemoryContext scope(0x73);
        NiPointer<BSSubBehaviorGraphSingletonData> discarded(aObject);
    }
}
}   // namespace ns_IDDQueueCollection_AddToQueue_BSSubBehaviorGraphSingletonData

// @f4 0x141711b80  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_SubgraphHandle_BSSubBehaviorGraphSingleton: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_SubgraphHandle_BSSubBehaviorGraphSingleton(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x141711ba0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_SubgraphHandle_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_SubgraphHandle_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_SubgraphHandle_BSIntToType

// @f4 0x141711bc0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SubgraphHandle {
struct BSSubBehaviorGraphSingletonData {
    virtual ~BSSubBehaviorGraphSingletonData();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr {
    BSSubBehaviorGraphSingletonData* ptr;

    __forceinline ~NiPtr() {
        BSSubBehaviorGraphSingletonData* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x141711bc0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SubgraphHandle

// @f4 0x141711d10  bscore/BSTArray.inl:1352
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_hkStringPtr {
extern void hkStringPtr_dtor(uint64_t);
extern void BSFixedString_ctor_char(uint64_t, uint64_t);

void BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_hkStringPtr(int64_t *self,uint32_t aiStartIndex,uint32_t aiCount,uint64_t *aP0)
{
  int64_t value1;
  uint64_t value2;

  value1 = *self + (uint64_t)aiStartIndex * 8;
  if (aiCount != 0) {
    value2 = (uint64_t)aiCount;
    do {
      if (value1 != 0) {
        BSFixedString_ctor_char((uint64_t)(value1), (uint64_t)(*aP0 & 0xfffffffffffffffe));
      }
      value1 = value1 + 8;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  hkStringPtr_dtor((uint64_t)(aP0));
  return;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_hkStringPtr

// @f4 0x141711d70  bscore/bstarrayalg.h:197
namespace ns_Find_hkStringPtr {
extern "C" bool operator_eq_BSFixedString_char(void* a, uint64_t b);

struct Cls {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" uint32_t Find_hkStringPtr(Cls* arArray, uint64_t* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = aiStartIndex;
    while (i < count && idx == 0xFFFFFFFF) {
        void** data = arArray->data;
        uint64_t k = *arValue & 0xFFFFFFFFFFFFFFFEULL;
        if (operator_eq_BSFixedString_char(&data[i], k)) {
            idx = i;
        }
        ++i;
    }
    return idx;
}
}   // namespace ns_Find_hkStringPtr

// @f4 0x141711df0  bscore/BSTArray.h:712
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_a86ae8b2 {
struct BSSubBehaviorGraphSingletonData
{
    char pad[0x158];
    void* spSubBehaviorHandles;         // 0x158
    char pad160[0x1a4 - 0x160];
    uint8_t bFoundSubgraphFilenames;          // 0x1a4
};

struct Visitor
{
    BSSubBehaviorGraphSingletonData* target;
};

struct Name
{
    const char* value;
};

const char* BSFixedString_QString(Name* name);
void BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed(void* list, const char* value);

struct NameArray
{
    Name* data;       // 0x00
    char pad08[8];
    uint32_t size;              // 0x10

    Name* begin() { return size == 0 ? 0 : data; }
    Name* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_a86ae8b2(Visitor* visitor);
};

int NameArray::BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_a86ae8b2(Visitor* functor)
{
    Name* it = begin();
    Name* last = end();
    for (; it != last; ++it)
    {
        if (functor->target->spSubBehaviorHandles)
            BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed(functor->target->spSubBehaviorHandles, BSFixedString_QString(it));
        functor->target->bFoundSubgraphFilenames = 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_a86ae8b2

// @f4 0x141711e70  bsanimation/BShkbHkxDB.h:347
namespace ns_BShkbHkxDB_QueuedHandles_ForEachLoadedHandle_LoadAppropriateDataFunctor {
// ForEachLoadedHandle: run a functor over the queued handles that have loaded.

struct QueuedHandle {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
};

// The functor is a separate function in the anonymous namespace; it is bound by
// its address.  It returns 1 to keep going.
extern int LoadAppropriateDataFunctor_operator_call(void* functor, void* next, void* current);

// Small array whose first two elements live in the object itself.
template <class T, int N>
class SmallArray {
public:
    uint32_t GetSize() const { return m_size; }

    T& operator[](uint32_t index) { return Data()[index]; }

    T* Data() { return (m_capacityAndFlags >> 31) != 0 ? m_inline : m_data; }

private:
    uint32_t m_capacityAndFlags;   // bit 31 says the storage is inline
    union {
        T* m_data;
        T m_inline[N];
    };
    uint32_t m_size;
};

// Stand-in for BShkbHkxDB::QueuedHandles while the shared header is built.
class QueuedHandles {
public:
    uint8_t m_unknown0[0x88];
    SmallArray<QueuedHandle, 2> m_handles;   // 0x88: flags, storage at 0x90, size at 0xc0
public:
    int ForEachLoadedHandle(void* functor);
};

int QueuedHandles::ForEachLoadedHandle(void* arFunctor)
{
    int result = 1;
    for (uint32_t i = 0; i < m_handles.GetSize() && result == 1; ++i) {
        result = LoadAppropriateDataFunctor_operator_call(arFunctor, &m_handles[i].field_08, &m_handles[i].field_00);
    }
    return result;
}
}   // namespace ns_BShkbHkxDB_QueuedHandles_ForEachLoadedHandle_LoadAppropriateDataFunctor

// @f4 0x141711ef0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton {
// src: PC_PDB_2019 (BSSubBehaviorGraphSingletonData, reduced: virtual destructor, reference count at +0x30)
class BSSubBehaviorGraphSingletonData
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    char m_unk08[0x28];
    volatile long m_uiRefCount;   // 30
};


// src: PC_PDB_2019
struct SubgraphHandle
{
    unsigned __int64 ulHandle;

    bool operator==(const SubgraphHandle& rhs) const { return ulHandle == rhs.ulHandle; }
};

// src: PC_PDB_2019
template <class Key, class T>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    T value;
};

// src: PC_PDB_2019
template <class Key, class T, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, T>
{
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019
template <class Key, class T, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef HashPolicy hasher;
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, T, Storage> entry_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hasher
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, V& aValue) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pResult != 0;
        if (bFound)
            aValue = pResult->value;
        return bFound;
    }

    unsigned int uiSize;          // 04
    unsigned int uiFree;          // 08
    unsigned int uiLastFree;      // 0c
    entry_type* pTerminator;      // 10
};

typedef BSTScatterTableTraits<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<SubgraphHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData>, BSTScatterTableDefaultKVStorage> >,
    8> SubgraphSingletonTableTraits;

// src: PC_PDB_2019 0x141711ef0
template bool BSTScatterTableKernel<SubgraphSingletonTableTraits>::GetAt<NiPointer<BSSubBehaviorGraphSingletonData> >(
    const BSTScatterTableKernel<SubgraphSingletonTableTraits>::entry_type* apTable, unsigned int auiHashValue,
    const SubgraphHandle& aKey, NiPointer<BSSubBehaviorGraphSingletonData>& aValue) const;
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton

// @f4 0x141711f90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_hkStringPtr {
struct Object
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

bool operator_eq_BSFixedString_char(void** entry, void* value);

bool IsInArray_hkStringPtr(Object* arArray, void** arValue)
{
    uint32_t index = 0;
    uint32_t count = arArray->count;
    int found = -1;
    if (count)
    {
        do
        {
            if (found != -1)
                break;
            if (operator_eq_BSFixedString_char(&arArray->entries[index], (void*)((uintptr_t)*arValue & ~1)))
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_hkStringPtr

// @f4 0x141712010  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSFixedString_BSTArrayHeapAllocator_hkStringPtr {
struct BSFixedString
{
    void* entry;

    bool operator_eq_BSFixedString_char(const char* text) const;
};

// A string handle whose low bit is a flag.
struct hkStringPtr
{
    uintptr_t raw;

    const char* GetText() const { return reinterpret_cast<const char*>(raw & ~static_cast<uintptr_t>(1)); }
};

struct NameArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool IsInArray_BSFixedString_BSTArrayHeapAllocator_hkStringPtr(const hkStringPtr& name);
};

// Returns whether any name in the array equals the given string.
bool NameArray::IsInArray_BSFixedString_BSTArrayHeapAllocator_hkStringPtr(const hkStringPtr& arValue)
{
    uint32_t count = size;
    int index = -1;
    for (uint32_t i = 0; i < count && index == -1; ++i)
    {
        if (static_cast<BSFixedString*>(data)[i].operator_eq_BSFixedString_char(arValue.GetText()))
            index = static_cast<int>(i);
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSFixedString_BSTArrayHeapAllocator_hkStringPtr

// @f4 0x141712090  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SubgraphHandle {
struct Object;
struct Object2;
struct IOTask;

struct Object
{
    uint8_t pad0[0x4];
    unsigned int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    IOTask* m8;
    void* m10;
};

struct IOTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    long iRefCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_KillTable_SubgraphHandle(Object* apArg1, void* aFunctor, unsigned char abFreeMemory)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m10 != zero)
                {
                    ((void (*)(void*, void*))aFunctor)(pTable, (uint8_t*)pTable + 8);
                    IOTask* value = pTable->m8;
                    pTable->m10 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement(&value->iRefCount);
                        if (refCount == 0)
                        {
                            value->vf0(1);
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x18);
            } while (count != 0);
        }
        if (abFreeMemory != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
            apArg1->m4 = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        apArg1->m4 = 0;
    }
    int value2 = apArg1->m4;
    apArg1->m8 = value2;
    apArg1->mc = value2;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SubgraphHandle

// @f4 0x141712280  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_506b6764 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_506b6764(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_506b6764

// @f4 0x1417123a0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_696994dc {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_lambda_696994dc(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_696994dc

// @f4 0x141712540  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton {
struct BSSubBehaviorGraphSingletonData {
    virtual ~BSSubBehaviorGraphSingletonData();
    uint64_t unk08[5];
    volatile long refCount;
};

struct NiPtr {
    BSSubBehaviorGraphSingletonData* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        BSSubBehaviorGraphSingletonData* old = ptr;
        BSSubBehaviorGraphSingletonData* p = other.ptr;
        if (old != p) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        BSSubBehaviorGraphSingletonData* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SubgraphHandle(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x141712540
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SubgraphHandle(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton

// @f4 0x141712880  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton {
struct Resource;
struct ResourcePtr
{
    Resource* resource;
};

struct Entry
{
    const void* key;
    ResourcePtr value;
    Entry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

struct ResourceTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(Entry* storage, uint32_t hash, const void* const& key,
                       const ResourcePtr& value, bool* inserted);
    void BSTScatterTableBase_Rehash_SubgraphHandle();
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(const void* const& key, const ResourcePtr& value, bool* inserted);
};

void ResourceTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(const void* const& aKey, const ResourcePtr& aValue, bool* arPreviousValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_uint64(&hashValue, aKey, 0);
    const uint32_t hash = hashValue;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_SubgraphHandle();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton

// @f4 0x141712910  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSSubBehaviorGraphSingleton {
void BSTScatterTableBase_Rehash_hkbAnimationBindingWithTriggers(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSSubBehaviorGraphSingleton(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_hkbAnimationBindingWithTriggers(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSSubBehaviorGraphSingleton

// @f4 0x1417129c0  bscore/BSTArray.inl:56
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_ctor_uint {
// A byte array: the heap block and its capacity, followed by the element count.
struct ByteArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Constructs one of the two parts above in place.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* storage);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Reserves room for `capacity` bytes.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                   uint32_t capacity, uint32_t itemSize);

// Builds a byte array with the requested capacity.
ByteArray* BSTArray_unsigned_char_BSTArrayHeapAllocator_ctor_uint(ByteArray* object, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(&object->storage);
    BSTArrayBase_ctor(&object->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&object->storage);
    BSTArrayBase_InitialReserve(&object->base, &allocator, aiReserveSize, sizeof(uint8_t));
    return object;
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_ctor_uint

// @f4 0x141712bc0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_hkbAnimationBindingWithTriggers {
union HandleState
{
    long word;
    struct
    {
        uint16_t references;
        uint16_t handle;
    } fields;
};

struct hkbAnimationBindingWithTriggers
{
    void* dispatch;
    HandleState state;

    void AddHandleReference()
    {
        if (state.fields.handle)
        {
            long observed;
            long updated;
            do
            {
                observed = state.word;
                updated = (observed & ~0xffff) | ((static_cast<uint32_t>(observed) + 1u) & 0xffffu);
            } while (_InterlockedCompareExchange(&state.word, updated, observed) != observed);
        }
    }
};

struct HandleRef
{
    hkbAnimationBindingWithTriggers* object;

    void CopyFrom(const HandleRef& source)
    {
        object = source.object;
        hkbAnimationBindingWithTriggers* target = source.object;
        if (target)
            target->AddHandleReference();
    }
};

struct NamedHandle
{
    void* name;
    HandleRef handle;
};

void BSFixedString_ctor_2(void** name, const char* text);

NamedHandle* BSTScatterTableDefaultKVStorage_ctor_hkbAnimationBindingWithTriggers(NamedHandle* destination, const char* aKey, const HandleRef& aValue)
{
    BSFixedString_ctor_2(&destination->name, aKey);
    destination->handle.CopyFrom(aValue);
    return destination;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_hkbAnimationBindingWithTriggers

// @f4 0x141712c50  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers {
class BSFixedString {
public:
    void* data;
    // Copy constructor body.
    BSFixedString* BSFixedString_ctor_2(const BSFixedString& other);
};

// Reference word: a 16-bit count and 16 bits of flags.
union RefCountWord {
    long raw;
    struct {
        uint32_t count : 16;
        uint32_t flags : 16;
    } bits;
};

// Shared object with a 16-bit reference count at +8.
struct hkbAnimationBindingWithTriggers {
    void* unk00;       // 0x00
    long m_memSizeAndRefCount;      // 0x08

    uint16_t GetFlags() const { return reinterpret_cast<const uint16_t*>(&m_memSizeAndRefCount)[1]; }
    void IncRef()
    {
        long oldValue, newValue;
        do {
            oldValue = m_memSizeAndRefCount;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count + 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
    }
};

struct SharedHandle {
    hkbAnimationBindingWithTriggers* entry;
};

struct NamedEntry {
    BSFixedString name;     // 0x00
    SharedHandle shared;    // 0x08
    void* value;            // 0x10

    NamedEntry* BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers(void* newValue, const BSFixedString& newName, const SharedHandle& handle);
};

NamedEntry* NamedEntry::BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers(void* apNext, const BSFixedString& aKey, const SharedHandle& aValue)
{
    name.BSFixedString_ctor_2(aKey);
    shared.entry = aValue.entry;
    if (aValue.entry && aValue.entry->GetFlags() != 0)
        aValue.entry->IncRef();
    value = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_hkbAnimationBindingWithTriggers

// @f4 0x141712e20  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_BSSubBehaviorGraphSingletonDataQueuePolicy;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_BSSubBehaviorGraphSingletonData(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BSSubBehaviorGraphSingletonData(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct LocalCleanupQueue
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    LocalCleanupQueue* CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy();
};

LocalCleanupQueue* LocalCleanupQueue::CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy = base ? (LocalCleanupQueue*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_BSSubBehaviorGraphSingletonDataQueuePolicy;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141712f40
void BSTLocklessQueue_ObjQueueBase_ctor_BSSubBehaviorGraphSingletonData(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSSubBehaviorGraphSingletonData(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSSubBehaviorGraphSingletonData(apThis);
	return apThis;
}

// @f4 0x141712f60  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSubBehaviorGraphSingletonData {
struct SubBehaviorGraphSingletonDataQueueItem {
    void* object;

    SubBehaviorGraphSingletonDataQueueItem() : object(0) {}
};

struct SubBehaviorGraphSingletonDataPointerQueue {
    SubBehaviorGraphSingletonDataQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    SubBehaviorGraphSingletonDataPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData(SubBehaviorGraphSingletonDataPointerQueue* queue, SubBehaviorGraphSingletonDataQueueItem* item);

// src: Reasoned from the BSSubBehaviorGraphSingletonDataQueuePolicy caller and the BSTLocklessQueue object layout.
struct SubBehaviorGraphSingletonDataObjectQueue {
    SubBehaviorGraphSingletonDataQueueItem data[64];
    SubBehaviorGraphSingletonDataPointerQueue queued;
    SubBehaviorGraphSingletonDataPointerQueue free;

    SubBehaviorGraphSingletonDataObjectQueue();
};

SubBehaviorGraphSingletonDataObjectQueue::SubBehaviorGraphSingletonDataObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSubBehaviorGraphSingletonData

// @f4 0x141713170  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSSubBehaviorGraphSingletonData {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_BSSubBehaviorGraphSingletonData(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSSubBehaviorGraphSingletonData

// @f4 0x1417131b0  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_BSSubBehaviorGraphSingletonData(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_BSSubBehaviorGraphSingletonData(this); }
    uint8_t pad[0xe00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ctor

// @f4 0x141713390  bsanimation/BSSubBehaviorGraphSingleton.cpp:289
namespace ns_BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_ctor {
extern "C" void IOTask_ctor(void* self, int a, uint8_t b);
extern "C" void* BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_vftable;

struct BSSubBehaviorGraphSingletonData {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask {
    void* vtable;
    uint8_t unk08[0x38];
    BSSubBehaviorGraphSingletonData* spDataToDelete;
};

extern "C" BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_ctor(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* self, BSSubBehaviorGraphSingletonData** aspDataToDelete)
{
    IOTask_ctor(self, IO_TASK_PRIORITY_HIGH, 1);
    self->vtable = &BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_vftable;
    BSSubBehaviorGraphSingletonData* p = *aspDataToDelete;
    self->spDataToDelete = p;
    p = *aspDataToDelete;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->spDataToDelete = p;
    return self;
}
}   // namespace ns_BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_ctor

// @f4 0x141713420  bsanimation/BSSubBehaviorGraphSingleton.cpp:41
namespace ns_QueuedSubBehaviorHandles_ctor {
struct QueuedSubBehaviorHandles
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x18];
	volatile unsigned char u80;
	char pad81[0x5f];
	volatile unsigned __int64 ue0;
};
extern void* QueuedSubBehaviorHandles_vftable_QueuedFile[];
void BShkbHkxDB_QueuedHandles_ctor(QueuedSubBehaviorHandles* apThis);
extern void* QueuedSubBehaviorHandles_vftable_BSResource[];

QueuedSubBehaviorHandles* QueuedSubBehaviorHandles_ctor(QueuedSubBehaviorHandles* apThis)
{
	BShkbHkxDB_QueuedHandles_ctor(apThis);
	apThis->pVtable = QueuedSubBehaviorHandles_vftable_QueuedFile;
	apThis->pVtable60 = QueuedSubBehaviorHandles_vftable_BSResource;
	apThis->ue0 = 0;
	apThis->u80 = 0;
	return apThis;
}
}   // namespace ns_QueuedSubBehaviorHandles_ctor

// @f4 0x141713460  bsmain/BSQueuedResourceCollection.h:310
namespace ns_BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_dtor {
class IOTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t QueuedFile_QueueMe(uint64_t);

extern unsigned char BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_vftable[];

void BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_vftable);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value191 == 0)) {
        QueuedFile_QueueMe(value191);
    }
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value331 == 0)) {
        const uint32_t atomicValue421 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value331 + 0x30)->fetch_sub(1) - 1);
        if (!(atomicValue421 != 0)) {
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value331);
            reinterpret_cast<IOTask*>(value331)->Invoke(1);
        }
    }
}
}   // namespace ns_BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_dtor

// @f4 0x141713530  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSSubBehaviorGraphSingletonData {
struct IOTask {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem {
    IOTask* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_BSSubBehaviorGraphSingletonData

// @f4 0x141713670  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SubgraphHandle {

struct BSSubBehaviorGraphSingletonData
{
    virtual void unk00(int flags) = 0;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
};

struct MapEntry
{
    uint64_t Name_HeapTypeBits;
    BSSubBehaviorGraphSingletonData* value;
    MapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* allocator;
    MapEntry* buckets;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_SubgraphHandle(MapEntry* entry, BSSubBehaviorGraphSingletonData** value);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void BSTScatterTableBase_dtor_SubgraphHandle(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_SubgraphHandle(entry, &entry->value);
                    BSSubBehaviorGraphSingletonData* value = entry->value;
                    entry->next = 0;
                    if (value != 0) {
                        long count0 = _InterlockedDecrement(&value->iRefCount);
                        if (count0 == 0)
                            value->unk00(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = map->buckets;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((uint64_t*)(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((uint64_t*)(&MemoryManager_Instance_cbuffer), (OwnedObject*)block, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_SubgraphHandle

// @f4 0x141713800  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_hkbAnimationBindingWithTriggers {
// BSTScatterTableEntry_dtor_hkbAnimationBindingWithTriggers: clears a cached pointer, drops one reference from the attached object's 16-bit
// reference count (deleting it when the count reaches zero) and releases the name string.

struct hkbAnimationBindingWithTriggers
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void getClassType();
    virtual void DeleteThis();

    long m_memSizeAndRefCount;
};

struct NameRefHolder
{
    void BSTScatterTableEntry_dtor_hkbAnimationBindingWithTriggers();

    void* name;
    hkbAnimationBindingWithTriggers* object;
    void* cached;
};

void BSFixedString_dtor(NameRefHolder* a_holder);

void NameRefHolder::BSTScatterTableEntry_dtor_hkbAnimationBindingWithTriggers()
{
    cached = 0;
    hkbAnimationBindingWithTriggers* obj = object;
    if (obj && reinterpret_cast<unsigned short*>(&obj->m_memSizeAndRefCount)[1] != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = obj->m_memSizeAndRefCount;
            newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
        } while (_InterlockedCompareExchange(&obj->m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        if (static_cast<unsigned short>(newValue) == 0) {
            obj->DeleteThis();
        }
    }
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableEntry_dtor_hkbAnimationBindingWithTriggers

// @f4 0x141713920  bssystem/IDeferredDeleter.h:524
namespace ns_CleanupQueue_dtor_BSSubBehaviorGraphSingletonDataQueuePolicy {
struct IOTask {
    virtual void DeleteThis(int);
};

extern unsigned char IGCQueue_vftable[];
extern unsigned char CleanupQueue_vftable_BSSubBehaviorGraphSingletonDataQueuePolicy[];
extern unsigned char BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy[];

__int64 BSTObjectArena_dtor_BSSubBehaviorGraphSingletonData(__int64) throw();
unsigned char QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor_BSSubBehaviorGraphSingletonDataQueuePolicy(__int64 self)
{
    __int64 zero;
    union {
    IOTask* item;
    unsigned char pad_1[4]; };
    long refs;

    IOTask** p;
    int i;


    zero = 0;
    *(__int64*)((self)) = (__int64)CleanupQueue_vftable_BSSubBehaviorGraphSingletonDataQueuePolicy;

    unsigned char popped;

    do {
        item = (IOTask*)zero;
        popped = QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(self + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 0x30));
            if (refs == 0)
                item->DeleteThis(1);
        }
    } while (popped != 0);
    __int64 coll;

    coll = *(__int64*)BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, self);

    BSTObjectArena_dtor_BSSubBehaviorGraphSingletonData(self + 0xe88);

    p = (IOTask**)(self + 0x280);
    i = 63;
    do {
        IOTask* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 0x30));
            if (refs == 0)
                obj->DeleteThis(1);
        }
    } while (--i >= 0);
    __int64 vt;

    vt = (__int64)IGCQueue_vftable;
    *(__int64*)BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy = zero;
    *(__int64*)(self) = vt;
    return vt;
}
}   // namespace ns_CleanupQueue_dtor_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141713a50
namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_NiPointer {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjMultiProdCons_dtor_NiPointer releases them last to first.
struct CountAt30PointerArray13a50
{
	NiPointer<IOTask> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_dtor_NiPointer();
};

void CountAt30PointerArray13a50::BSTLocklessQueue_ObjMultiProdCons_dtor_NiPointer()
{
	NiPointer<IOTask>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_NiPointer

// @f4 0x141713aa0
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSSubBehaviorGraphSingletonData {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long m_refCount;  // 30
};

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjQueueBase_dtor_BSSubBehaviorGraphSingletonData releases them last to first.
struct CountAt30PointerArray13aa0
{
	NiPointer<IOTask> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_BSSubBehaviorGraphSingletonData();
};

void CountAt30PointerArray13aa0::BSTLocklessQueue_ObjQueueBase_dtor_BSSubBehaviorGraphSingletonData()
{
	NiPointer<IOTask>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSSubBehaviorGraphSingletonData

// @f4 0x141713b50  bsanimation/BSSubBehaviorGraphSingleton.cpp:91
namespace ns_BSSubBehaviorGraphSingletonData_dtor {
struct BSSubBehaviorGraphSingletonData;
struct Object2;
struct Object3;
struct IOTask;

struct BSSubBehaviorGraphSingletonData
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x117];
    IOTask* spSubBehaviorHandles_m_pObject; // +0x158
    unsigned char m160; // +0x160
    uint8_t pad161[0x17];
    unsigned char m178; // +0x178
    uint8_t pad179[0x17];
    unsigned char m190; // +0x190
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct IOTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern unsigned char BSSubBehaviorGraphSingletonData_vftable[];
void* SharedBehaviorGraphData_dtor(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(void*);
void IOTask_dtor(void*);

void BSSubBehaviorGraphSingletonData_dtor(BSSubBehaviorGraphSingletonData* apThis)
{
    apThis->m0 = BSSubBehaviorGraphSingletonData_vftable;
    BSFixedString_dtor(&apThis->m190);
    Object2* sub = (Object2*)&apThis->m178;
    void* value10 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value8 = sub->m0;
        if (sub->m10 != 0)
        {
            int value3 = sub->m10;
            void* value4 = sub->m0;
            void* cur = value4;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value10 = value8;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    Object3* sub2 = (Object3*)&apThis->m160;
    void* value21 = sub2->m0;
    if (sub2->m0 != 0)
    {
        void* value19 = sub2->m0;
        if (sub2->m10 != 0)
        {
            void* value14 = sub2->m0;
            int value15 = sub2->m10;
            void* cur3 = value14;
            unsigned __int64 cur4 = (unsigned int)value15;
            do
            {
                BSFixedString_dtor(cur3);
                cur3 = (uint8_t*)cur3 + 0x8;
                cur4 = cur4 - 1;
            } while ((cur4) != 0);
            value19 = cur3;
        }
        BSTArrayHeapAllocator_Deallocate(sub2);
        sub2->m10 = 0;
        value21 = value19;
    }
    BSTArrayBase_dtor(&sub2->m10);
    BSTArrayHeapAllocator_dtor(sub2);
    if (apThis->spSubBehaviorHandles_m_pObject != 0)
    {
        IOTask* value24 = apThis->spSubBehaviorHandles_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apThis->spSubBehaviorHandles_m_pObject->iRefCount);
        if (count0 == 0)
        {
            value24->vf0(1);
        }
    }
    SharedBehaviorGraphData_dtor(&apThis->m40);
    IOTask_dtor(apThis);
}
}   // namespace ns_BSSubBehaviorGraphSingletonData_dtor

// @f4 0x141713c60  bsanimation/BSSubBehaviorGraphSingleton.cpp:293
namespace ns_BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_dtor {
struct BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;
struct BSSubBehaviorGraphSingletonData;

struct BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    BSSubBehaviorGraphSingletonData* spDataToDelete; // +0x40
};

struct BSSubBehaviorGraphSingletonData
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern unsigned char BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_vftable[];
void* AddSubBehaviorGraphSingletonDataToQueue(void*);
void IOTask_dtor(void*);

void BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_dtor(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* apArg1)
{
    apArg1->m0 = BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_vftable;
    void* value2 = apArg1->spDataToDelete;
    if (apArg1->spDataToDelete != 0)
    {
        void* value = apArg1->spDataToDelete;
        _InterlockedIncrement((long*)&apArg1->spDataToDelete->iRefCount);
        value2 = value;
    }
    {
        void* tmp;
        tmp = value2;
        AddSubBehaviorGraphSingletonDataToQueue(&tmp);
    }
    if (apArg1->spDataToDelete != 0)
    {
        BSSubBehaviorGraphSingletonData* value4 = apArg1->spDataToDelete;
        apArg1->spDataToDelete = 0;
        long count0 = _InterlockedDecrement((long*)&value4->iRefCount);
        if (count0 == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->spDataToDelete != 0)
    {
        BSSubBehaviorGraphSingletonData* value6 = apArg1->spDataToDelete;
        if (_InterlockedDecrement((long*)&apArg1->spDataToDelete->iRefCount) == 0)
        {
            value6->vf0(1);
        }
    }
    IOTask_dtor(apArg1);
}
}   // namespace ns_BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_dtor

// @f4 0x141713cf0
namespace ns_QueuedSubBehaviorHandles_dtor {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct BSSubBehaviorGraphSingletonData {
    virtual ~BSSubBehaviorGraphSingletonData();
    char unknown008[0x28];
    volatile long refCount;
};

// An object holding a counted pointer at +0xe0.  src: reasoned name
struct QueuedSubBehaviorHandles {
    char unknown000[0xe0];
    BSSubBehaviorGraphSingletonData* spBSSubBehaviorGraphSingletonData;

    void QueuedSubBehaviorHandles_dtor();
};

void BShkbHkxDB_QueuedHandles_dtor(QueuedSubBehaviorHandles* holder);

// Drops the held reference, then finishes the teardown.
void QueuedSubBehaviorHandles::QueuedSubBehaviorHandles_dtor()
{
    if (BSSubBehaviorGraphSingletonData* held = spBSSubBehaviorGraphSingletonData) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BShkbHkxDB_QueuedHandles_dtor(this);
}
}   // namespace ns_QueuedSubBehaviorHandles_dtor

// @f4 0x141713df0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_QueuedSubBehaviorHandles {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct IOTask {
    virtual ~IOTask();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    IOTask* object;

    RefPtr* BSTSmartPointer_operator_assign_QueuedSubBehaviorHandles(IOTask* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_QueuedSubBehaviorHandles(IOTask* apRhs)
{
    IOTask* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_QueuedSubBehaviorHandles

// @f4 0x141713e30  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSSubBehaviorGraphSingleton {
class hkReferencedObject {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void getClassType();
    virtual void Destroy();
    union {
        volatile long referenceState;
        struct { unsigned short count; unsigned short memSizeAndFlags; };
    };
    void AddReference() {
        if (memSizeAndFlags) {
            long expected;
            long updated;
            do {
                expected = referenceState;
                updated = expected ^ (((expected + 1) ^ expected) & 0xffff);
            } while (_InterlockedCompareExchange(&referenceState, updated, expected) != expected);
        }
    }
    void RemoveReference() {
        if (memSizeAndFlags) {
            long expected;
            long updated;
            do {
                expected = referenceState;
                updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
            } while (_InterlockedCompareExchange(&referenceState, updated, expected) != expected);
            if (static_cast<unsigned short>(updated) == 0)
                Destroy();
        }
    }
};

struct Reference {
    hkReferencedObject* object;
    Reference* BSTSmartPointer_operator_assign_BSSubBehaviorGraphSingleton(hkReferencedObject* incoming);
};

Reference* Reference::BSTSmartPointer_operator_assign_BSSubBehaviorGraphSingleton(hkReferencedObject* apRhs)
{
    hkReferencedObject* old = object;
    if (apRhs != old)
    {
        if (apRhs)
            apRhs->AddReference();
        object = apRhs;
        if (old)
            old->RemoveReference();
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSSubBehaviorGraphSingleton

// @f4 0x141713ec0  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSSubBehaviorGraphSingletonData_operator_assign {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_BSSubBehaviorGraphSingletonData_operator_assign(IOTask** apThis, IOTask* const* arPtr)
{
	IOTask* pNew = *arPtr;
	IOTask* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_BSSubBehaviorGraphSingletonData_operator_assign

// @f4 0x141713f00  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSSubBehaviorGraphSingletonData_operator_assign_2 {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_BSSubBehaviorGraphSingletonData_operator_assign_2(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_BSSubBehaviorGraphSingletonData_operator_assign_2

// @f4 0x141713f40  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_QueuedSubBehaviorHandles_operator_assign {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_QueuedSubBehaviorHandles_operator_assign(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_QueuedSubBehaviorHandles_operator_assign

// @f4 0x141714040  bsmain/BSQueuedResourceCollection.h:291
namespace ns_BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_operator_arrow {
struct Object;
struct Object2;
struct IOTask;

struct Object
{
    uint8_t pad0[0x8];
    IOTask* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x2c];
    void* m60; // +0x60
    uint8_t pad68[0x18];
    unsigned char m80; // +0x80
    uint8_t pad81[0x5f];
    void* me0; // +0xe0
};

struct IOTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char QueuedSubBehaviorHandles_vftable_QueuedFile[];
extern unsigned char QueuedSubBehaviorHandles_vftable_BSResource[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BShkbHkxDB_QueuedHandles_ctor(Object2*, int, void*);
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_operator_arrow(Object* apArg1)
{
    if (apArg1->m8 == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        Object2* result2 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xe8, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            BShkbHkxDB_QueuedHandles_ctor(result2, apArg1->m18, apArg1->m10);
            result2->m0 = QueuedSubBehaviorHandles_vftable_QueuedFile;
            result2->m60 = QueuedSubBehaviorHandles_vftable_BSResource;
            (&result2->me0)[0] = 0;
            result2->m80 = 0;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        if ((void*)value5 != apArg1->m8)
        {
            IOTask* value7 = apArg1->m8;
            if (value5 != 0)
            {
                void* value6 = apArg1->m8;
                _InterlockedIncrement((long*)&value5->m30);
                value7 = (IOTask*)value6;
            }
            apArg1->m8 = (IOTask*)value5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->iRefCount);
                if (count0 == 0)
                {
                    value7->vf0(1);
                }
            }
        }
    }
    return &apArg1->m8;
}
}   // namespace ns_BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_operator_arrow

// @f4 0x141714b20
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_QueuedSubBehaviorHandles {
extern "C" void* BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_vftable[];
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct IOTask {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedSubBehaviorHandles of anon b32c14a7): vtable at 0, handle block at 8.
struct QueuedCollection {
    void* vtbl;
    IOTask* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection::DeletingDtor(uint32_t flags)
{
    vtbl = BSAutoQueuedResourceCollection_QueuedSubBehaviorHandles_vftable;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    IOTask* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr(), this, false);
    }
    return this;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_QueuedSubBehaviorHandles

// @f4 0x141714bb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphHandle {
struct Object;
struct BSSubBehaviorGraphSingletonData;

struct Object
{
    uint8_t pad0[0x8];
    BSSubBehaviorGraphSingletonData* m8; // +0x8
    void* m10; // +0x10
};

struct BSSubBehaviorGraphSingletonData
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_SubgraphHandle(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        BSSubBehaviorGraphSingletonData* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->iRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphHandle

// @f4 0x141714c30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkbAnimationBindingWithTriggers {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);


struct hkbAnimationBindingWithTriggers
{
    virtual void Destroy();
    virtual void* GetClass() const;
    virtual void CalculateStatistics() const;
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        struct Counts
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct Bits
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        ReferenceState before;
        ReferenceState after;
        do
        {
            before.word = state.word;
            after.word = before.word;
            --after.bits.references;
        } while (_InterlockedCompareExchange(&state.word, after.word, before.word) != before.word);
        if (!after.counts.references)
            DeleteThis();
    }
};

struct ResourceOwner;
void BSFixedString_dtor(ResourceOwner* owner);

struct ResourceOwner
{
    const void* dispatch;
    hkbAnimationBindingWithTriggers* resource;
    void* data;

    ResourceOwner* BSTScatterTableEntry_scalar_deleting_dtor_hkbAnimationBindingWithTriggers(uint32_t deletionFlags);
};

ResourceOwner* ResourceOwner::BSTScatterTableEntry_scalar_deleting_dtor_hkbAnimationBindingWithTriggers(uint32_t deletionFlags)
{
    hkbAnimationBindingWithTriggers* previous = resource;
    data = 0;
    if (previous && previous->state.counts.allocationSize)
        previous->Release();
    BSFixedString_dtor(this);

    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkbAnimationBindingWithTriggers

// @f4 0x141714cd0
namespace ns_CleanupQueue_scalar_deleting_dtor_BSSubBehaviorGraphSingletonDataQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_BSSubBehaviorGraphSingletonDataQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_BSSubBehaviorGraphSingletonDataQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_BSSubBehaviorGraphSingletonDataQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141714d30
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSSubBehaviorGraphSingletonData_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141714da0
namespace ns_BSSubBehaviorGraphSingleton_scalar_deleting_dtor {
struct BSSubBehaviorGraphSingleton;

struct BSSubBehaviorGraphSingleton
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    void* SubBehaviorIDSetA_pBuffer; // +0x38
    uint8_t pad40[0x8];
    int SubBehaviorIDSetA_iSize; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
void* BSTScatterTableBase_dtor_SubgraphHandle(void*);
void* MemoryManager_Deallocate(void*, BSSubBehaviorGraphSingleton*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

BSSubBehaviorGraphSingleton* BSSubBehaviorGraphSingleton_scalar_deleting_dtor(BSSubBehaviorGraphSingleton* apArg1, int apArg2)
{
    if (apArg1->SubBehaviorIDSetA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->SubBehaviorIDSetA_pBuffer, apArg2);
        apArg1->SubBehaviorIDSetA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->SubBehaviorIDSetA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->SubBehaviorIDSetA_pBuffer);
    BSTScatterTableBase_dtor_SubgraphHandle(&apArg1->m10);
    BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSSubBehaviorGraphSingleton_scalar_deleting_dtor

// @f4 0x141714e40
namespace ns_BSSubBehaviorGraphSingletonData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSSubBehaviorGraphSingletonData;

void BSSubBehaviorGraphSingletonData_dtor(BSSubBehaviorGraphSingletonData* object);  // BSSubBehaviorGraphSingletonData's destructor

// src: RTTI (slot 0 of BSSubBehaviorGraphSingletonData's vtable, .?AVBSSubBehaviorGraphSingletonData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSubBehaviorGraphSingletonData* object, unsigned int flags)
{
    BSSubBehaviorGraphSingletonData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSubBehaviorGraphSingletonData_scalar_deleting_dtor

// @f4 0x141714ea0
namespace ns_BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_dtor(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* object);  // BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask's destructor

// src: RTTI (slot 0 of BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask's vtable, .?AVBSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask* object, unsigned int flags)
{
    BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask_scalar_deleting_dtor

// @f4 0x141714f00
namespace ns_QueuedSubBehaviorHandles_scalar_deleting_dtor {
// The refcounted member object with a virtual destructor.
struct BSSubBehaviorGraphSingletonData
{
    virtual ~BSSubBehaviorGraphSingletonData();
    unsigned char pad08[0x28];
    volatile long refCount;   // 0x30
};

// The owning object.
struct QueuedSubBehaviorHandles
{
    unsigned char pad[0xe0];
    BSSubBehaviorGraphSingletonData* spBSSubBehaviorGraphSingletonData;           // 0xe0
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern "C" void BShkbHkxDB_QueuedHandles_dtor(void* self);

// Destroys the object and, when deleting is set, frees its storage.
extern "C" void* QueuedSubBehaviorHandles_scalar_deleting_dtor(QueuedSubBehaviorHandles* self, uint32_t deleting)
{
    BSSubBehaviorGraphSingletonData* member = self->spBSSubBehaviorGraphSingletonData;
    if (member != 0)
    {
        if (_InterlockedDecrement(&member->refCount) == 0)
            delete member;
    }

    BShkbHkxDB_QueuedHandles_dtor(self);

    if ((deleting & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_QueuedSubBehaviorHandles_scalar_deleting_dtor

// @f4 0x141714fc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_Add {
// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const uint8_t& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UcharArray::Add(const uint8_t& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint8_t));
    if (index != (uint32_t)-1) {
        new (&static_cast<uint8_t*>(data)[index]) uint8_t(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_Add

// @f4 0x141715020  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSSubBehaviorGraphSingletonData {
struct RefObject {
    char pad[0x30];
    volatile long refCount;
};

struct RefArray {
    char pad[0x30];
    uint32_t count;
};

RefObject** BSTObjectArena_Reserve_BSSubBehaviorGraphSingletonData(RefArray* array);

uint32_t BSTObjectArena_Add_BSSubBehaviorGraphSingletonData(RefArray* array, RefObject** arElem)
{
    RefObject** slot = BSTObjectArena_Reserve_BSSubBehaviorGraphSingletonData(array);
    if (slot) {
        *slot = *arElem;
        RefObject* object = *arElem;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        *slot = object;
    }
    return array->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSSubBehaviorGraphSingletonData

// @f4 0x141715060  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_BSSubBehaviorGraphSingletonDataQueuePolicy {
// CleanupQueue_Add_BSSubBehaviorGraphSingletonDataQueuePolicy: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Push(void* object, void* argument);
extern __declspec(thread) int etMemContextS;

void CleanupQueue_Add_BSSubBehaviorGraphSingletonDataQueuePolicy(char* object, void* aItem)
{
    int previous = etMemContextS;
    etMemContextS = 0x73;
    QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Push(object + 0x80, aItem);
    etMemContextS = previous;
}
}   // namespace ns_CleanupQueue_Add_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x1417150b0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData

// @f4 0x141715170  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_AddUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_unsigned_char_BSTArrayHeapAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_unsigned_char_BSTArrayHeapAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 1);
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1417151b0  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSSubBehaviorGraphSingletonData {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSSubBehaviorGraphSingletonData(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData(void* self, void* item);

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSSubBehaviorGraphSingletonData(Cls* self, void** apObj)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_Next_BSSubBehaviorGraphSingletonData(reinterpret_cast<uint8_t*>(self) + 0x800);
    if (item == nullptr) {
        return false;
    }
    void* old = *reinterpret_cast<void**>(item);
    void* nw = *apObj;
    if (old != nw) {
        if (nw != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(nw)->refCount);
        }
        *reinterpret_cast<void**>(item) = nw;
        if (old != nullptr) {
            long v = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted*>(old)->refCount, -1) - 1;
            if (v == 0) {
                delete reinterpret_cast<IOTask*>(old);
            }
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData(reinterpret_cast<uint8_t*>(self) + 0x200, item);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSSubBehaviorGraphSingletonData

// @f4 0x141715250  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SubgraphHandle {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SubgraphHandle(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SubgraphHandle

// @f4 0x1417152a0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_hkbAnimationBindingWithTriggers {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_hkbAnimationBindingWithTriggers(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_hkbAnimationBindingWithTriggers

// @f4 0x141715370  bsanimation/BSSubBehaviorGraphSingleton.cpp:115
namespace ns_BSSubBehaviorGraphSingletonData_Cancel {
extern void* pIOManager_2;

void IOManager_CancelTask(void* manager, void* item, void* extra);

struct BSSubBehaviorGraphSingletonData {
    char unk000[0x158];
    void* spSubBehaviorHandles;      // 158
    char unk160[0x43];
    bool bFinishedLoading;   // 1a3
};

// src: reasoned; IOManager_CancelTask on the global manager with the +0x158 item unless disabled. Name unknown.
void BSSubBehaviorGraphSingletonData_Cancel(const BSSubBehaviorGraphSingletonData* object)
{
    if (!object->bFinishedLoading) {
        IOManager_CancelTask(pIOManager_2, object->spSubBehaviorHandles, 0);
    }
}
}   // namespace ns_BSSubBehaviorGraphSingletonData_Cancel

// @f4 0x1417153a0  bsanimation/BSSubBehaviorGraphSingleton.cpp:107
extern void* pIOManager_2;
void IOManager_CancelTask(void*, void*, int);

void BSSubBehaviorGraphSingletonData_CancelSingletonDataTask(void* apArg1)
{
    IOManager_CancelTask(pIOManager_2, apArg1, 0);
}

// @f4 0x1417153c0  bssystem/IDeferredDeleter.h:634
namespace ns_CleanupQueue_CleanNextItem_BSSubBehaviorGraphSingletonDataQueuePolicy {
struct Object;
struct IOTask;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct IOTask
{
    virtual void* unk0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};

struct Holder
{
    IOTask* ptr;

    void Release()
    {
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->iRefCount);
            if (count0 == 0)
                ptr->unk0(1);
        }
    }
};


unsigned char QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(void*, void*);

int CleanupQueue_CleanNextItem_BSSubBehaviorGraphSingletonDataQueuePolicy(Object* apArg1)
{
    Holder topItem;
    topItem.ptr = 0;
    unsigned char result = QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Pop(&apArg1->m80, &topItem);
    topItem.Release();
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x1417154a0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSSubBehaviorGraphSingletonData {
struct IOTask {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem {
    IOTask* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSSubBehaviorGraphSingletonData

// @f4 0x1417155f0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSubBehaviorGraphSingletonData {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BSSubBehaviorGraphSingletonData(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSSubBehaviorGraphSingletonData

// @f4 0x141715630  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSSubBehaviorGraphSingletonData {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long m_refCount;  // 30
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEB30
{
	NiPointer<IOTask> m_items[256];  // 000
	PointerQueuePageEB30*  m_next;        // 800
};

struct PointerQueueEB30;

void BSTObjectArena_RemoveHeadPage_BSSubBehaviorGraphSingletonData(PointerQueueEB30* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_BSSubBehaviorGraphSingletonData drops the front entry.
struct PointerQueueEB30
{
	PointerQueuePageEB30*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<IOTask>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_BSSubBehaviorGraphSingletonData(bool a_arg);
};

void PointerQueueEB30::BSTObjectArena_ClearFront_BSSubBehaviorGraphSingletonData(bool abFreeMemory)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_BSSubBehaviorGraphSingletonData(this, abFreeMemory);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSSubBehaviorGraphSingletonData

// @f4 0x141715710  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SubgraphHandle {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SubgraphHandle(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SubgraphHandle

// @f4 0x141715750  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkbAnimationBindingWithTriggers {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_hkbAnimationBindingWithTriggers(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkbAnimationBindingWithTriggers

// @f4 0x1417157a0  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_BSSubBehaviorGraphSingleton_Destroy {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Member_BSTScatterTableBase_dtor_SubgraphHandle
{
public:
    ~Member_BSTScatterTableBase_dtor_SubgraphHandle() throw();
    char pad[0x28];
};

class Holder
{
public:
    void BSTSingletonSDMOpStaticBuffer_BSSubBehaviorGraphSingleton_Destroy();

    char pad00[0x10];
    Member_BSTScatterTableBase_dtor_SubgraphHandle member;            // 0x10
    LocalBSTArray<void*> entries;      // 0x38
};

extern Holder* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

void Holder::BSTSingletonSDMOpStaticBuffer_BSSubBehaviorGraphSingleton_Destroy()
{
    this->Holder::~Holder();
    BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSSubBehaviorGraphSingleton_Destroy

// @f4 0x141715830  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_hkbAnimationBindingWithTriggers {
class BSFixedString;
void BSFixedString_dtor(BSFixedString* str) throw();

class BSFixedString
{
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    const char* data;  // 00
};

// Reference counts share one word: the low half counts references, the high half must be non-zero to count.
class hkReferencedObject
{
public:
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void getClassType() = 0;
    virtual void DeleteThis() throw() = 0;

    union {
        long m_memSizeAndRefCount;  // 08
        struct {
            uint16_t references;  // 08
            uint16_t holders;     // 0A
        };
    };
};

class SharedRef
{
public:
    ~SharedRef() throw()
    {
        hkReferencedObject* shared = block;
        if (shared && shared->holders != 0) {
            long old;
            long now;
            do {
                old = shared->m_memSizeAndRefCount;
                now = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&shared->m_memSizeAndRefCount, now, old) != old);
            if (static_cast<uint16_t>(now) == 0)
                shared->DeleteThis();
        }
    }

    hkReferencedObject* block;  // 00
};

class NamedSharedEntry
{
public:
    ~NamedSharedEntry() throw();

    BSFixedString name;          // 00
    SharedRef shared;   // 08
    void* cached;                // 10
};

// src: reasoned name (destructor: clears the cached pointer, releases the shared block, then the name)
NamedSharedEntry::~NamedSharedEntry() throw()
{
    cached = 0;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_hkbAnimationBindingWithTriggers

// @f4 0x141715890  bsanimation/BSSubBehaviorGraphSingleton.cpp:57
namespace ns_QueuedSubBehaviorHandles_DoClearHandles {
// Does nothing (an empty override or callback).
void QueuedSubBehaviorHandles_DoClearHandles()
{
}
}   // namespace ns_QueuedSubBehaviorHandles_DoClearHandles

// @f4 0x1417158a0  bsanimation/BSSubBehaviorGraphSingleton.cpp:52
namespace ns_QueuedSubBehaviorHandles_DoOnCanceled {
// DoOnCanceled: QueuedSubBehaviorHandles, virtual function slot 13: drops the held behaviour
// graph reference.

struct BSSubBehaviorGraphSingletonData
{
    virtual void DeleteThis(unsigned int a_flags);

    unsigned char pad08[0x28];
    long iRefCount;
};

struct QueuedSubBehaviorHandles
{
    void DoOnCanceled();

    unsigned char pad00[0xe0];
    BSSubBehaviorGraphSingletonData* graph;
};

void QueuedSubBehaviorHandles::DoOnCanceled()
{
    BSSubBehaviorGraphSingletonData* held = graph;
    if (held) {
        graph = 0;
        if (_InterlockedDecrement(&held->iRefCount) == 0) {
            held->DeleteThis(1);
        }
    }
}
}   // namespace ns_QueuedSubBehaviorHandles_DoOnCanceled

// @f4 0x1417158d0  bscore/bsthashmap.h:361
void** BSTHashMapBase_End_BSFixedString(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}

// @f4 0x141715900  bscore/BSTScatterTable.h:1354
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_hkbAnimationBindingWithTriggers(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}

// @f4 0x141715930  bsanimation/BSSubBehaviorGraphSingleton.cpp:234


void BSSubBehaviorGraphSingletonData::Finish()
{
}


// @f4 0x141715940  bsanimation/BSSubBehaviorGraphSingleton.cpp:300


void BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask::Finish()
{
}


// @f4 0x141715950  bscore/bstlocklessqueue.h:352
namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_NiPointer {
struct Object;

struct Object
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData(void*);

void BSTLocklessQueue_ObjQueueBase_FreeObject_NiPointer(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BSSubBehaviorGraphSingletonData(&apArg1->m800);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_NiPointer

// @f4 0x141715960  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SubgraphHandle {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_SubgraphHandle(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SubgraphHandle

// @f4 0x1417159c0  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_hkbAnimationBindingWithTriggers {
extern "C" void BSFixedString_operator_assign(void* self, void* ptr);
extern "C" void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* self, void* ptr);

extern "C" void BSTHashMapBase_GetAt_hkbAnimationBindingWithTriggers(void* self, void** aWhere, void* aKey, void* aValue)
{
    void* ptr = *aWhere;
    if (ptr != nullptr) {
        BSFixedString_operator_assign(aKey, ptr);
        BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(aValue, reinterpret_cast<uint8_t*>(*aWhere) + 8);
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_hkbAnimationBindingWithTriggers

// @f4 0x141715a00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2

// @f4 0x141715a60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphHandle {
// BSTScatterTableBase_GetAtImpl_SubgraphHandle: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_SubgraphHandle(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_SubgraphHandle(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphHandle

// @f4 0x141715ac0  bscore/BSTScatterTable.h:1406
extern "C" void BSFixedString_operator_assign(void* self, void* ptr);
extern "C" void BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(void* self, void* ptr);

extern "C" void BSTScatterTableBase_GetAtImpl_BSSubBehaviorGraphSingleton(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_operator_assign(r8, ptr);
        BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}

// @f4 0x141715b10  bssystem/IDeferredDeleter.h:579
// Returns the string "DeferredDeleter:BSSubBehaviorGraphSingletonData".  src: STRING "DeferredDeleter:BSSubBehaviorGraphSingletonData"
const char* GetDeferredDeleterBSSubBehaviorGraphSingletonDataName()
{
    return "DeferredDeleter:BSSubBehaviorGraphSingletonData";
}

// @f4 0x141715b20  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SubgraphHandle {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_SubgraphHandle(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_SubgraphHandle(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SubgraphHandle

// @f4 0x141715b80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_hkbAnimationBindingWithTriggers {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_hkbAnimationBindingWithTriggers

// @f4 0x141715c20  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_BSSubBehaviorGraphSingletonDataQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_BSSubBehaviorGraphSingletonDataQueuePolicy() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_BSSubBehaviorGraphSingletonDataQueuePolicy() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141715c60  bssystem/IDeferredDeleter.h:410
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems()
{
    return false;
}

// @f4 0x141715c70  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_HasItems

// @f4 0x141715cb0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_SubgraphHandle_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_SubgraphHandle_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_SubgraphHandle_Hash

// @f4 0x141715d40  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingletonDataQueuePolicy {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingletonDataQueuePolicy[];
extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy;
void* CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy(void*);

void BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingletonDataQueuePolicy()
{
    if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy = CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingletonDataQueuePolicy);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141715d70  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingleton[];
extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
void* BSSubBehaviorGraphSingleton_ctor(void*);

void BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = BSSubBehaviorGraphSingleton_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingleton);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSSubBehaviorGraphSingleton

// @f4 0x141715da0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingletonDataQueuePolicy {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingletonDataQueuePolicy[];
extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy;
void* CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy(void*);

void BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingletonDataQueuePolicy()
{
    if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy = CleanupQueue_ctor_BSSubBehaviorGraphSingletonDataQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingletonDataQueuePolicy);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141715dd0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingleton[];
extern void* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
void* BSSubBehaviorGraphSingleton_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = BSSubBehaviorGraphSingleton_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSSubBehaviorGraphSingleton);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSSubBehaviorGraphSingleton

// @f4 0x141715e00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_unsigned_char_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_unsigned_char_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 1);
}
}   // namespace ns_BSTArray_unsigned_char_BSTArrayHeapAllocator_InitialReserve

// @f4 0x141715e80  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_BSSubBehaviorGraphSingletonDataQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_BSSubBehaviorGraphSingletonDataQueuePolicy() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_BSSubBehaviorGraphSingletonDataQueuePolicy() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141715eb0  bssystem/IDeferredDeleter.h:414
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_ItemCount()
{
    return 0;
}

// @f4 0x141715ec0  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ItemCount {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ItemCount() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_ItemCount

// @f4 0x141715ef0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingletonDataQueuePolicy {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingletonDataQueuePolicy() {
    if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141715f80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingletonDataQueuePolicy {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingletonDataQueuePolicy() {
    if (BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingletonDataQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x141716010  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSSubBehaviorGraphSingletonData {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSSubBehaviorGraphSingletonData

// @f4 0x1417160c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphHandle {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SubgraphHandle()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphHandle

// @f4 0x1417160d0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hkbAnimationBindingWithTriggers()
{
}

// @f4 0x141716890  bssystem/IDeferredDeleter.h:610
namespace ns_CleanupQueue_PostCleanup_BSSubBehaviorGraphSingletonDataQueuePolicy {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void CleanupQueue_PostCleanup_BSSubBehaviorGraphSingletonDataQueuePolicy()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_CleanupQueue_PostCleanup_BSSubBehaviorGraphSingletonDataQueuePolicy

// @f4 0x1417168b0  bssystem/IDeferredDeleter.h:622
// Always false (a trivial override).
bool CleanupQueue_ProcessNextItem_BSSubBehaviorGraphSingletonDataQueuePolicy()
{
    return false;
}

// @f4 0x1417168c0  bssystem/IDeferredDeleter.h:398
namespace ns_DoNothingProcessPolicy_ProcessNow {
struct IOTask
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long iRefCount;
};

struct RefPointerSlot
{
    IOTask* pointer;
};

uint32_t DoNothingProcessPolicy_ProcessNow(RefPointerSlot* self, RefPointerSlot* aItem, RefPointerSlot* arProcessedItem)
{
    IOTask* oldPointer = arProcessedItem->pointer;
    IOTask* newPointer = aItem->pointer;
    if (oldPointer != newPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->iRefCount);
        arProcessedItem->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->iRefCount) == 0)
                oldPointer->unknown000(1);
        }
    }
    return Success;
}
}   // namespace ns_DoNothingProcessPolicy_ProcessNow

// @f4 0x1417169c0  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Push {
// Takes the spin lock (0: no timeout).  src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins) throw();

// Releases one hold of the lock; the last hold clears the owner first.  src: modding community (BSSpinLock::Unlock)
inline void UnlockSpin(BSSpinLock* lock)
{
    lock->Unlock();
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock() { if (lock) UnlockSpin(lock); }
};

// A reference-counted object.  src: reasoned name
struct BSSubBehaviorGraphSingletonData {
    char unknown000[0x30];
    volatile long refCount;
};

// A counted pointer.  src: reasoned name
struct CountedPtr {
    BSSubBehaviorGraphSingletonData* object;
    static BSSubBehaviorGraphSingletonData* Acquire(BSSubBehaviorGraphSingletonData* o)
    {
        if (o)
            _InterlockedIncrement(&o->refCount);
        return o;
    }
    CountedPtr(const CountedPtr& other) : object(other.object)
    {
        object = Acquire(other.object);
    }
};

// A pool of queued pointers.  src: reasoned name
struct PointerPool {
    char unknown000[8];
};

// A queue of pointers guarded by a lock.  src: reasoned name
struct PointerQueue {
    char unknown000[0xe00];
    BSSpinLock lock;
    PointerPool pool;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSSubBehaviorGraphSingletonData(PointerQueue* queue) throw();
CountedPtr* BSTObjectArena_Reserve_BSSubBehaviorGraphSingletonData(PointerPool* pool) throw();

// Queues a copy of the pointer unless the queue is shut down.
void QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Push(PointerQueue* queue, const CountedPtr* aItem)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSSubBehaviorGraphSingletonData(queue))
        return;
    AutoLock guard(&queue->lock);
    CountedPtr* slot = BSTObjectArena_Reserve_BSSubBehaviorGraphSingletonData(&queue->pool);
    if (slot)
        new (slot) CountedPtr(*aItem);
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSSubBehaviorGraphSingletonData_64_Push

// @f4 0x141716b90  bssystem/IDeferredDeleter.h:603
// Returns the fixed value 0x40; what the value means is not known yet.
int CleanupQueue_QueueSize_BSSubBehaviorGraphSingletonDataQueuePolicy()
{
    return 0x40;
}

// @f4 0x141716ba0  bssystem/IDeferredDeleter.h:418
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_QueueSize()
{
    return 0;
}

// @f4 0x141716bb0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SubgraphHandle {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_SubgraphHandle(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_SubgraphHandle

// @f4 0x141716cc0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_hkbAnimationBindingWithTriggers {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_hkbAnimationBindingWithTriggers(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_hkbAnimationBindingWithTriggers

// @f4 0x141716e50  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_SubgraphHandle {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_SubgraphHandle(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_SubgraphHandle(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_SubgraphHandle(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_SubgraphHandle

// @f4 0x141716ea0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_SubgraphHandle {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_SubgraphHandle(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_SubgraphHandle(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_SubgraphHandle(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_SubgraphHandle

// @f4 0x141716ec0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSSubBehaviorGraphSingletonData {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool abFreeMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSSubBehaviorGraphSingletonData

// @f4 0x141716f40  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_SubgraphHandle {
// Header of the key hash table; the 0x18-byte entries themselves sit in the
// block at 0x20 and are chained per bucket.
// src: reasoned name (field use taken from the routine that walks the chains)
struct ScatterTable {
    uint32_t unk00;
    uint32_t bucketMask;  // 0x04: bucket count - 1
    uint32_t entryCount;  // 0x08
    uint32_t unk0C;
    void* chainEnd;  // 0x10: ends every bucket chain
    uint64_t unk18;
    void* buckets;  // 0x20
};

void BSCRC32_GenerateCRC_uint64(uint64_t* outHash, uint64_t keyValue, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_SubgraphHandle(ScatterTable* table, void* buckets, uint32_t hash, void* key, uint32_t& entryIndex);

// Adds the key to the table: hashes the key's id, then inserts it into the
// bucket chain that the hash selects.
void BSTScatterTableBase_RemoveImpl_SubgraphHandle(ScatterTable* self, void* aKey)
{
    uint32_t entryIndex;
    uint64_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *(uint64_t*)aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_SubgraphHandle(self, self->buckets, static_cast<uint32_t>(hash), aKey, entryIndex);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_SubgraphHandle

// @f4 0x1417171b0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSSubBehaviorGraphSingletonData {
// BSTObjectArena_Reserve_BSSubBehaviorGraphSingletonData: hands out the next 8-byte slot from a chain of 2 KB blocks, taking a block
// from the free list (or allocating one) and linking it in when the current block is full.

struct SlotBlock
{
    char slots[0x800];
    SlotBlock* next;
};

struct SlotPool;

SlotBlock* BSTObjectArenaHeapAlloc_Allocate(SlotPool* a_pool, unsigned int a_size);

struct SlotPool
{
    void* BSTObjectArena_Reserve_BSSubBehaviorGraphSingletonData();

    void* unk00;
    SlotBlock** tailLink;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    char* cursor;
    SlotBlock* first;
    unsigned int count;
};

void* SlotPool::BSTObjectArena_Reserve_BSSubBehaviorGraphSingletonData()
{
    SlotBlock* block = current;
    if (!block || cursor == block->slots + 0x800) {
        SlotBlock* fresh = freeBlocks;
        if (fresh) {
            freeBlocks = fresh->next;
        } else {
            fresh = BSTObjectArenaHeapAlloc_Allocate(this, 0x808);
        }
        if (fresh) {
            SlotBlock** link = &fresh->next;
            *link = 0;
            *tailLink = fresh;
            tailLink = link;
        }
        current = fresh;
        cursor = fresh->slots;
        if (!first) {
            first = fresh;
        }
    }
    ++count;
    char* slot = cursor;
    cursor = slot + 8;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSSubBehaviorGraphSingletonData

// @f4 0x141717270  bsanimation/BSSubBehaviorGraphSingleton.cpp:204
namespace ns_BSSubBehaviorGraphSingletonData_Run {
// Queues the files a sub-behavior graph needs: its speed, stance and clip data, its behavior file and every
// extra behavior file registered for the subgraph, then queues the load itself.


// The engine's dynamic array.  src: modding community
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};


namespace BShkbHkxDB {

// The behavior files queued for one graph.  src: PC_PDB_2019 (class name)
class QueuedHandles : public QueuedFile {
public:
    // src: PC_PDB_2019 0x1414a7990
    bool AddhkxRequestExtensionFixed(const char* name);
};

}  // namespace BShkbHkxDB


namespace AnimationSpeedInformationSingleton {
// src: PC_PDB_2019 0x14164af30
bool QueueSpeedInformationForSubgraph(const SubgraphIdentifier& subgraph, BShkbHkxDB::QueuedHandles& handles);
}

namespace AnimationStanceDataSingleton {
// src: PC_PDB_2019 0x1416ab5f0
bool QueueStanceDataForSubgraph(const SubgraphIdentifier& subgraph, BShkbHkxDB::QueuedHandles& handles);
}

// src: PC_PDB_2019 (class name)
class AnimationClipDataSingleton {
public:
    // src: PC_PDB_2019 0x14160ee10
    bool QueueSubgraphAndOffsetData(const SubgraphIdentifier& subgraph, BShkbHkxDB::QueuedHandles& handles);
};

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;

// The extra behavior files registered for a subgraph.
BSTArray<BSFixedString, BSTArrayHeapAllocator>* AnimationFileLookupSingleton_GetSubgraphFilenames(const SubgraphIdentifier& subgraph);

// src: PC_PDB_2019 (class name)
class BSSubBehaviorGraphSingletonData {
private:
    virtual void Run();

public:
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t SharedData_AnimationBindingMap_pTerminator;
    uint64_t unk060;
    uint64_t SharedData_AnimationBindingMap_pTable;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t SharedData_mNameToEventID_pTerminator;
    uint64_t unk090;
    uint64_t SharedData_mNameToEventID_pTable;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t SharedData_mNameToVariableID_pTerminator;
    uint64_t unk0C0;
    uint64_t SharedData_mNameToVariableID_pTable;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t SharedData_mNameToCharacterPropertyID_pTerminator;
    uint64_t unk0F0;
    uint64_t SharedData_mNameToCharacterPropertyID_pTable;
    uint64_t SharedData_pRootSubGraph;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t SharedData_StateMachineTemplateMap_pTerminator;
    uint64_t unk140;
    uint64_t SharedData_StateMachineTemplateMap_pTable;
    uint64_t SharedData_spGlobalTransitionData_pPtr;
    BShkbHkxDB::QueuedHandles* handles;                         // 158  src: reasoned name
    BSTArray<BSFixedString, BSTArrayHeapAllocator> behaviorFiles;  // 160  src: reasoned name
    uint64_t AnimationPathA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t GraphNameC_pData;
    SubgraphIdentifier subgraph;                                 // 198  src: reasoned name
    uint32_t unk1A0;
    bool hasExtraFiles;                                          // 1A4  src: reasoned name
};

// src: PC_PDB_2019 0x141717270
void BSSubBehaviorGraphSingletonData::Run()
{
    AnimationSpeedInformationSingleton::QueueSpeedInformationForSubgraph(subgraph, *handles);
    AnimationStanceDataSingleton::QueueStanceDataForSubgraph(subgraph, *handles);
    BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton->QueueSubgraphAndOffsetData(subgraph, *handles);
    if (behaviorFiles.size != 0) {
        handles->AddhkxRequestExtensionFixed(behaviorFiles[0].QString());
    }
    BSTArray<BSFixedString, BSTArrayHeapAllocator>* extraFiles = AnimationFileLookupSingleton_GetSubgraphFilenames(subgraph);
    BSFixedString* file = extraFiles->begin();
    BSFixedString* last = extraFiles->end();
    for (; file != last; ++file) {
        if (handles) {
            handles->AddhkxRequestExtensionFixed(file->QString());
        }
        hasExtraFiles = true;
    }
    if (handles) {
        handles->QueueMe();
    }
}
}   // namespace ns_BSSubBehaviorGraphSingletonData_Run

// @f4 0x141717390  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SubgraphHandle(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SubgraphHandle(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2

// @f4 0x1417174e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_hkbAnimationBindingWithTriggers(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hkbAnimationBindingWithTriggers(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton_2

// @f4 0x141717630  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SubgraphHandle(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SubgraphHandle(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_SubgraphHandle_NiPointer_BSSubBehaviorGraphSingleton_2

// @f4 0x1417176c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSSubBehaviorGraphSingleton_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_hkbAnimationBindingWithTriggers(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSSubBehaviorGraphSingleton_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSSubBehaviorGraphSingleton(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_hkbAnimationBindingWithTriggers(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSSubBehaviorGraphSingleton_2

// @f4 0x142ae11f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton

// @f4 0x142ae1200  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSSubBehaviorGraphSingleton {
extern float DEG_1_BSSubBehaviorGraphSingleton;
extern float DEG_15_BSSubBehaviorGraphSingleton;

// Derives one global setting from another at startup.
void init_DEG_15_BSSubBehaviorGraphSingleton()
{
    DEG_15_BSSubBehaviorGraphSingleton = DEG_1_BSSubBehaviorGraphSingleton * 15.0f;
}
}   // namespace ns_init_DEG_15_BSSubBehaviorGraphSingleton

// @f4 0x142ae1220  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSSubBehaviorGraphSingleton;
extern float DEG_1_BSSubBehaviorGraphSingleton;

void init_DEG_1_BSSubBehaviorGraphSingleton()
{
    DEG_1_BSSubBehaviorGraphSingleton = DEG_TO_RAD_BSSubBehaviorGraphSingleton;
}

// @f4 0x142ae1240  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorGraphSingleton {
extern unsigned char EmptyIdentifierSC_BSSubBehaviorGraphSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorGraphSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSSubBehaviorGraphSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorGraphSingleton

// @f4 0x142ae1250  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton {
extern float DEG_15_BSSubBehaviorGraphSingleton;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton = DEG_15_BSSubBehaviorGraphSingleton;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSSubBehaviorGraphSingleton

// @f4 0x142bfc9a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSSubBehaviorGraphSingleton
