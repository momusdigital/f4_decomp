// Functions of shared/tesforms/world/ExteriorCellLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/QueuedFile.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "types/ExteriorCellLoader.h"
#include "types/CellLoaderTask.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/TESObjectCELL.h"
#include "types/CELL_LOAD_DATA.h"

// @f4 0x140391390  shared/tesforms/world/ExteriorCellLoader.cpp:81
namespace ns_CellLoaderTask_ctor_int {
enum IO_TASK_PRIORITY : int;
enum BS_TASK_STATE : int;

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY priority, bool pausable);
    virtual ~IOTask();
    virtual void Run();
    virtual void GenerateKey();

private:
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class TESFile
{
public:
    bool GetMaster() const;
};

class TESForm
{
public:
    unsigned int GetFormID() const { return formID; }
    TESFile* GetFile(int index = -1);

private:
    char precedingFormID[0x14];
    unsigned int formID;
};

class TESObjectCELL : public TESForm {};

class TESWorldSpace : public TESForm
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int key) const;
};


template <class T> class NiPointer
{
public:
    NiPointer() : ptr(0) {}

private:
    T* ptr;
};

namespace BSResource {
enum ErrorCode : int;
}

namespace BGSCombinedCellGeometryDB {
BSResource::ErrorCode RequestPreload(unsigned int formID, int x, int y, TESWorldSpace* worldSpace,
                                     NiPointer<QueuedFile>& request, IO_TASK_PRIORITY priority);
}

struct CELL_LOAD_DATA
{
    CELL_LOAD_DATA(TESWorldSpace* worldSpace, int x, int y, bool deferReferences, bool loadImmediately)
        : worldSpace(worldSpace), cell(0), x(x), y(y), state(0), deferReferences(deferReferences),
          interior(false), loadImmediately(loadImmediately)
    {}

    TESWorldSpace* worldSpace;
    TESObjectCELL* cell;
    int x;
    int y;
    long state;
    bool deferReferences;
    bool interior;
    bool loadImmediately;
};

class CellLoaderTask : public IOTask
{
public:
    CellLoaderTask(ExteriorCellLoader* loader, int x, int y, TESWorldSpace* worldSpace,
                   bool deferReferences, IO_TASK_PRIORITY priority, bool loadImmediately);
    ~CellLoaderTask() override;
    void Run() override;
    void GenerateKey() override;

private:
    CELL_LOAD_DATA loadData;
    ExteriorCellLoader* loader;
    NiPointer<QueuedFile> preloadRequest;
};

// src: PC_PDB_2019 0x140391390
CellLoaderTask::CellLoaderTask(ExteriorCellLoader* loader, int x, int y, TESWorldSpace* worldSpace,
                               bool deferReferences, IO_TASK_PRIORITY priority, bool loadImmediately)
    : IOTask(priority, true),
      loadData(worldSpace, x, y, deferReferences, loadImmediately),
      loader(loader),
      preloadRequest()
{
    const unsigned int key = (static_cast<unsigned int>(x) << 16) | static_cast<uint16_t>(y);
    TESObjectCELL* cell = worldSpace->GetCellFromKey(key);
    if (!cell || !cell->GetFile() || cell->GetFile()->GetMaster()) {
        BGSCombinedCellGeometryDB::RequestPreload(worldSpace->GetFormID(), x, y, worldSpace,
                                                  preloadRequest, priority);
    }
}
}   // namespace ns_CellLoaderTask_ctor_int

// @f4 0x140391c10  shared/tesforms/world/ExteriorCellLoader.cpp:380
namespace ns_ExteriorCellLoader_CellIsQueued_TESObjectCELL {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned int auiData, unsigned int auiSeed);
}  // namespace BSCRC32


// Holds a read lock on a BSReadWriteLock for the lifetime of the scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock* pLock;
};



struct QueuedCellEntry {
    unsigned int key;
    NiPointer<CellLoaderTask> value;
    QueuedCellEntry* pNext;
};

class QueuedCellHashMap {
public:
    __forceinline QueuedCellEntry* Find(unsigned int aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        QueuedCellEntry* pFound = nullptr;
        if (pTable) {
            QueuedCellEntry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    void* pUnknown00;
    unsigned int uiUnknown08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    QueuedCellEntry* pSentinel;
    void* pUnknown20;
    QueuedCellEntry* pTable;
};

class TESFileArray;
class TESObjectCELL {
public:
    void* pUnknown00;
    TESFileArray* pUnknown08;
    unsigned int uiUnknown10;
    unsigned int uiFormID;
};

class ExteriorCellLoader {
public:
    bool CellIsQueued(TESObjectCELL* apInterior) const;

    mutable BSReadWriteLock MapLock;
    QueuedCellHashMap QueuedCellMap;
};

// src: PC_PDB_2019 0x140391c10
bool ExteriorCellLoader::CellIsQueued(TESObjectCELL* apInterior) const {
    if (apInterior) {
        BSAutoReadLock kLock(&MapLock);
        return QueuedCellMap.Find(apInterior->uiFormID) != nullptr;
    }
    return false;
}
}   // namespace ns_ExteriorCellLoader_CellIsQueued_TESObjectCELL

// @f4 0x140391cc0  shared/tesforms/world/ExteriorCellLoader.cpp:393
namespace ns_ExteriorCellLoader_GetQueuedCell {

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class CellLoaderTask {
public:
    virtual ~CellLoaderTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&iRefCount);
        if (!count)
            delete this;
        return count;
    }

    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    volatile long iRefCount;
};


class ExteriorCellLoader {
public:
    void GetQueuedCell(short aiCellX, short aiCellY, NiPointer<CellLoaderTask>& aspTask) const;

    mutable BSReadWriteLock MapLock;
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> QueuedCellMap;
};

// src: PC_PDB_2019 0x140391cc0
void ExteriorCellLoader::GetQueuedCell(short aiCellX, short aiCellY, NiPointer<CellLoaderTask>& aspTask) const
{
    unsigned int ikey = (aiCellX << 16) | static_cast<unsigned short>(aiCellY);
    aspTask = 0;
    BSAutoReadLock lock(MapLock);
    QueuedCellMap.GetAt(ikey, aspTask);
}
}   // namespace ns_ExteriorCellLoader_GetQueuedCell

// @f4 0x140391db0  shared/tesforms/world/ExteriorCellLoader.cpp:505
namespace ns_ExteriorCellLoader_QueueCellLoad_TESObjectCELL {
class ExteriorCellLoader;
class TESObjectCELL;
class TESWorldSpace;
class QueuedFile;
class TESFileArray;
struct GridCell { TESObjectCELL *pCell; };

enum IO_TASK_PRIORITY : int {};
enum BS_TASK_STATE : int {};
enum MEM_CONTEXT : int {};

// src: PC_PDB_2019 TESFileContainer
class TESFileContainer { public: const TESFileArray *pArray; };
// src: PC_PDB_2019 TESForm
class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL : public TESForm {};

class TESWorldSpace
{
public:
    TESObjectCELL *GetCellFromKey(unsigned int) const;
    void PrefetchCellData(int, int, unsigned int);
};
class TES
{
    friend class ExteriorCellLoader;
protected:
    bool IsBuffered(TESObjectCELL *);
    void AddToPreloadedExtCellBuffer(TESObjectCELL &);
    void AddToBuffer(TESObjectCELL *);
public:
    GridCell *GetGridCellForCell(TESObjectCELL *);
};
extern TES *tes_2;

// src: PC_PDB_2019 IOTask
class IOTask
{
public:
    virtual ~IOTask();
    unsigned __int64 iKey;
    IOTask *pLeft, *pRight, **ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(const_cast<int *>(&iRefCount))); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long *>(const_cast<int *>(&iRefCount))) == 0)
            delete this;
    }
};
// src: PC_PDB_2019 NiPointer<CellLoaderTask>
template<class T> class NiPointer
{
public:
    NiPointer(T *object = 0) : m_pObject(object)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer &other) : m_pObject(other.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer &operator=(const NiPointer &other)
    {
        T *next = other.m_pObject;
        T *previous = m_pObject;
        if (previous != next)
        {
            if (next) next->IncRefCount();
            m_pObject = next;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        T *object = m_pObject;
        if (object && _InterlockedDecrement(reinterpret_cast<long *>(const_cast<int *>(&object->iRefCount))) == 0)
            delete object;
    }
    operator T *() const { return m_pObject; }
    T *m_pObject;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager
{
public:
    void *Allocate(size_t, unsigned int, bool);
    void Deallocate(void *, bool);
    static MemoryManager &GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char *, unsigned int *);
};
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 AutoMemContext
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT context) : iOldMemContext(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }
    MEM_CONTEXT iOldMemContext;
};
// src: PC_PDB_2019 CELL_LOAD_DATA
struct CELL_LOAD_DATA
{
    TESWorldSpace *pWorld;
    TESObjectCELL *pCell;
    int iX, iY;
    unsigned int uiState;
    bool bFull3D, bInterior, bPreload;
};
// src: PC_PDB_2019 CellLoaderTask
class CellLoaderTask : public IOTask
{
public:
    CellLoaderTask(ExteriorCellLoader *, int, int, TESWorldSpace *, bool, IO_TASK_PRIORITY, bool);
    CellLoaderTask(ExteriorCellLoader *, TESObjectCELL *, bool, IO_TASK_PRIORITY);
    virtual ~CellLoaderTask();
    static void *operator new(size_t bytes) { return MemoryManager::GetSingleton().Allocate(bytes, 0, false); }
    static void operator delete(void *memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }
    CELL_LOAD_DATA CellData;
    ExteriorCellLoader *pLoader;
    NiPointer<QueuedFile> spAuxLoadTask;
};
class IOManager { public: bool AddTask(IOTask *); };
extern IOManager *pIOManager_2;

namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned int, unsigned int); }

// src: PC_PDB_2019 BSTScatterTableDefaultKVStorage<unsigned int,NiPointer<CellLoaderTask>>
template<class K, class V> struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const K &key, const V &value) : Key(key), Value(value) {}
    K Key;
    V Value;
};
template<class K, class V, template<class,class> class Storage>
struct BSTScatterTableEntry : public Storage<K,V>
{
    BSTScatterTableEntry(const K &key, const V &value, BSTScatterTableEntry *next)
        : Storage<K,V>(key,value), pNext(next) {}
    BSTScatterTableEntry *pNext;
};
template<class K> struct BSTScatterTableDefaultHashPolicy { static unsigned int Hash(const K &key) { unsigned int result; BSCRC32::GenerateCRC(result, key, 0); return result; } };
template<class K, class V, template<class,class> class Storage, class Hash, class Allocator, int Initial>
struct BSTScatterTableTraits
{
    typedef K KeyType;
    typedef V ValueType;
    typedef BSTScatterTableEntry<K,V,Storage> Entry;
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
};
template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::HashPolicy
{
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    struct NoOpPreviousValueFunctor { void operator()(const Value &) const {} };
    Entry *GetNewEntry(Entry *);
    template<class Handler> bool SetAt(Entry *, unsigned int, const Key &, const Value &, Handler &);
    unsigned int uiSize, uiFree, uiLastFree;
    Entry *pTerminator;
};
template<class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    void SetAtValue(const Key &key, const Value &value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
    template<class Handler> bool TrySetAt(unsigned int hash, const Key &key, const Value &value, Handler &previous)
    {
        return Kernel::SetAt(pTable, hash, key, value, previous);
    }
    bool QContainsKey(const Key &key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry *found = 0;
        if (pTable)
        {
            Entry *entry = &pTable[hash & (uiSize - 1)];
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->Key == key) { found = entry; break; }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found != 0;
    }
    Entry *pTable;
private:
    template<class> friend class BSTHashMapBase;
    friend class ExteriorCellLoader;
    void Rehash();
};
template<class K, class V, template<class,class> class Storage, template<class> class Hash,
    template<class> class Allocator, int Initial>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Allocator<BSTScatterTableEntry<K,V,Storage> >,Initial> > {};
template<class K, class V> struct BSTDefaultScatterTable : public BSTScatterTable<K,V,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8> {};
template<class K, class V, class Table> struct BSTHashMapTraits {};
template<class Traits> class BSTHashMapBase;
template<class K, class V, class Table>
class BSTHashMapBase<BSTHashMapTraits<K,V,Table> > : public BSTHashMapTraits<K,V,Table>, public Table
{
public:
    void SetAt(const K &key, const V &value)
    {
        const unsigned int hash = BSTScatterTableDefaultHashPolicy<K>::Hash(key);
        typename Table::Kernel::NoOpPreviousValueFunctor previous;
        while (!Table::Kernel::SetAt(this->pTable, hash, key, value, previous))
            this->Rehash();
    }
};
template<class K, class V, template<class,class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K,V,Table<K,V> > > {};

// src: PC_PDB_2019 ExteriorCellLoader
class ExteriorCellLoader
{
public:
    void QueueCellLoad(TESObjectCELL *, TESWorldSpace *, short, short, bool, IO_TASK_PRIORITY, bool);
    bool CellIsQueued(TESObjectCELL *) const;
    BSReadWriteLock MapLock;
    BSTHashMap<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable> QueuedCellMap;
};
static_assert(sizeof(IOTask) == 64, "base task");
static_assert(offsetof(IOTask,iRefCount) == 48, "reference count");
static_assert(sizeof(CELL_LOAD_DATA) == 32, "cell request");
static_assert(sizeof(CellLoaderTask) == 112, "cell task");
static_assert(offsetof(CellLoaderTask,CellData) == 64, "cell task request");
static_assert(sizeof(BSReadWriteLock) == 8, "map lock");
static_assert(sizeof(ExteriorCellLoader) == 56, "cell loader");
static_assert(offsetof(ExteriorCellLoader,QueuedCellMap) == 8, "queued map");
static_assert(offsetof(TESForm,iFormID) == 20, "form ID");

typedef BSTScatterTableEntry<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage> CellEntry;
typedef BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<CellEntry>,8> CellTableTraits;
typedef BSTScatterTableKernel<CellTableTraits> CellTableKernel;

// src: PC_PDB_2019 0x140394290
template<class Traits> template<class Handler>
inline bool BSTScatterTableKernel<Traits>::SetAt(
    Entry *entries, unsigned int hash, const Key &key,
    const Value &value, Handler &previous)
{
    if (!entries) return false;
    Entry *bucket = &entries[hash & (uiSize - 1)];
    if (!bucket->pNext)
    {
        new (bucket) Entry(key, value, pTerminator);
        --uiFree;
        return true;
    }
    Entry *current = bucket;
    do
    {
        if (current->Key == key)
        {
            previous(current->Value);
            current->Value = value;
            return true;
        }
        current = current->pNext;
    } while (current != pTerminator);
    Entry *fresh = GetNewEntry(entries);
    if (!fresh) return false;
    const unsigned int existingHash = Traits::HashPolicy::Hash(bucket->Key);
    Entry *home = &entries[existingHash & (uiSize - 1)];
    if (home == bucket)
    {
        new (fresh) Entry(key, value, bucket->pNext);
        bucket->pNext = fresh;
    }
    else
    {
        while (home->pNext != bucket) home = home->pNext;
        memcpy_s(fresh, sizeof(Entry), bucket, sizeof(Entry));
        home->pNext = fresh;
        new (bucket) Entry(key, value, pTerminator);
    }
    return true;
}

typedef BSTScatterTableBase<CellTableTraits> CellTable;

static_assert(offsetof(CellTableKernel,uiSize) == 4, "kernel size offset");
static_assert(offsetof(CellTableKernel,uiFree) == 8, "kernel free offset");
static_assert(offsetof(CellTableKernel,uiLastFree) == 12, "kernel last-free offset");
static_assert(offsetof(CellTableKernel,pTerminator) == 16, "kernel terminator offset");
static_assert(offsetof(CellTable,pTable) == 32, "table pointer offset");
static_assert(sizeof(CellEntry) == 24, "entry size");
static_assert(offsetof(CellEntry,Key) == 0, "entry key offset");
static_assert(offsetof(CellEntry,Value) == 8, "entry value offset");
static_assert(offsetof(CellEntry,pNext) == 16, "entry next offset");

// src: PC_PDB_2019 0x140391db0
void ExteriorCellLoader::QueueCellLoad(TESObjectCELL *apInterior, TESWorldSpace *apWorld,
    short aiCellX, short aiCellY, bool abFull3D, IO_TASK_PRIORITY aePriority, bool abPreload)
{
    if (!apWorld && !apInterior) return;
    TESObjectCELL *cell = apInterior ? apInterior : apWorld->GetCellFromKey(
        (static_cast<unsigned int>(static_cast<int>(aiCellX)) << 16) | static_cast<unsigned short>(aiCellY));
    if (cell && tes_2->IsBuffered(cell))
    {
        if (abPreload)
            tes_2->AddToPreloadedExtCellBuffer(*cell);
        else
        {
            tes_2->AddToBuffer(cell);
            GridCell *grid = tes_2->GetGridCellForCell(cell);
            if (grid && !grid->pCell) grid->pCell = cell;
        }
        return;
    }
    if (apWorld)
    {
        unsigned int ikey = (static_cast<unsigned int>(static_cast<int>(aiCellX)) << 16) | static_cast<unsigned short>(aiCellY);
        bool queued;
        {
            BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy> lock(MapLock);
            queued = QueuedCellMap.QContainsKey(ikey);
        }
        if (!queued)
        {
            AutoMemContext context(static_cast<MEM_CONTEXT>(103));
            NiPointer<CellLoaderTask> sptask = new CellLoaderTask(this, aiCellX, aiCellY, apWorld, abFull3D, aePriority, abPreload);
            {
                const unsigned int key = ikey;
                BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(MapLock);
                const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(key);
                CellTableKernel::NoOpPreviousValueFunctor previous;
                while (!QueuedCellMap.TrySetAt(hash, key, sptask, previous))
                    QueuedCellMap.Rehash();
            }
            apWorld->PrefetchCellData(aiCellX, aiCellY, static_cast<unsigned int>(aePriority));
            pIOManager_2->AddTask(sptask);
            return;
        }
    }
    if (apInterior && !CellIsQueued(apInterior))
    {
        AutoMemContext context(static_cast<MEM_CONTEXT>(103));
        NiPointer<CellLoaderTask> sptask = new CellLoaderTask(this, apInterior, abFull3D, aePriority);
        {
            BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(MapLock);
            const unsigned int key = apInterior->iFormID;
            const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(key);
            CellTableKernel::NoOpPreviousValueFunctor previous;
            while (!QueuedCellMap.TrySetAt(hash, key, sptask, previous))
                QueuedCellMap.Rehash();
        }
        pIOManager_2->AddTask(sptask);
    }
}
}   // namespace ns_ExteriorCellLoader_QueueCellLoad_TESObjectCELL

// @f4 0x1403922a0  shared/tesforms/world/ExteriorCellLoader.cpp:426
namespace ns_ExteriorCellLoader_TryCancelTasks {
// src: PC_PDB_2019 0x1403922a0 (function name, parameter and the local)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

class CellLoaderTask;
class ExteriorCellLoader;
class QueuedFile;
class TESObjectCELL;
class TESWorldSpace;



// the thread-local iteration flag of ExteriorCellLoader.cpp (bExteriorCellIteration, src: PDB 1.10.155)
extern __declspec(thread) bool bExteriorCellIteration;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiInit);

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (the enumeration, the enumerators the code passes)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7
};

// src: PDB 1.10.155 (the members, the inlined reference counting)
class IOTask
{
public:
    virtual ~IOTask();
    virtual bool GetDescription(char* apBuffer, unsigned int auiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE aeState, void* apData);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(unsigned int aePriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        unsigned int iCount = _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount));
        if (iCount == 0) delete this;
    }

    unsigned __int64 iKey;             // 08
    IOTask* pLeft;                     // 10
    IOTask* pRight;                    // 18
    IOTask** ppRoot;                   // 20
    unsigned __int64 uiParentAndBlack; // 28
    int iRefCount;                   // 30
    BS_TASK_STATE eState;              // 34
    const bool bPausable;              // 38
};

// src: PDB 1.10.155 (members, the assignments, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject) pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = apObject;
            if (apObject) apObject->IncRefCount();
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// src: PDB 1.10.155 (struct, members)
struct CELL_LOAD_DATA
{
    TESWorldSpace* pWorld; // 00
    TESObjectCELL* pCell;  // 08
    int iX;                // 10
    int iY;                // 14
    unsigned int uiState;  // 18
    bool bFull3D;          // 1c
    bool bInterior;        // 1d
    bool bPreload;         // 1e
};

// src: PDB 1.10.155 (base, members, virtual slot 6)
class CellLoaderTask : public IOTask
{
public:
    virtual ~CellLoaderTask();
    virtual void PostProcess();

    CELL_LOAD_DATA CellData;             // 40
    ExteriorCellLoader* pLoader;         // 60
    NiPointer<QueuedFile> spAuxLoadTask; // 68
};

// src: PC_PDB_2019 0x141ca35a0; src: PDB 1.10.155 (class)
class IOManager
{
public:
    bool TryCancelTask(IOTask* apTask, void* apData);
};

// a .data global with no name in the shared map: the IO manager (pIOManager, src: PDB 1.10.155)
extern IOManager* pIOManager_2;

template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;   // 00
    TStored Value; // 08
    BSTScatterTableEntry* pNext; // 10

    // src: PC_PDB_2019 0x140394c20
    ~BSTScatterTableEntry() { pNext = 0; }
    const BSTScatterTableEntry& operator=(const BSTScatterTableEntry& arOther);
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const { return BSCRC32::CRC(arKey, 0); }
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;     // 04
    unsigned int uiFree;     // 08
    unsigned int uiLastFree; // 0c
    EntryType* pTerminator;  // 10
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the iterators, begin, end, the member and the table member)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apTable, unsigned int auiSize)
        {
            EntryType* pFirst = 0;
            EntryType* pBound = 0;
            if (apTable)
            {
                pBound = apTable + auiSize;
                pFirst = apTable;
                while (IsEmpty(pFirst, pBound)) ++pFirst;
            }
            pCurr = pFirst;
            pEnd = pBound;
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd) {}
        bool IsEmptySlot() const { return IsEmpty(pCurr, pEnd); }
        static bool IsEmpty(const EntryType* cur, const EntryType* end) { return cur < end && cur->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do { ++pCurr; } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }
        EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() {}
        Iterator(EntryType* apTable, unsigned int auiSize) : ConstIterator(apTable, auiSize) {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}
        EntryType* operator->() const { return this->pCurr; }
        const Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }
    };

    Iterator begin() { return Iterator(pTable, this->uiSize); }
    Iterator end() { return Iterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }

    EntryType* pTable; // 20
};

// src: PDB 1.10.155 (class template BSTScatterTable over the traits)
template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, begin, end and RemoveAt over an iterator)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::Iterator Iterator;
    typedef typename TTraits::TableType::EntryType EntryType;
    Iterator begin() { return TTraits::TableType::begin(); }
    Iterator end() { return TTraits::TableType::end(); }
    __forceinline void RemoveAt(Iterator& iter)
    {
    EntryType* pCurr = iter.pCurr;
    if (pCurr)
    {
    EntryType* pNext = pCurr->pNext;
    if (pNext)
    {
        EntryType* pFree;
        if (pNext == this->pTerminator)
        {
            unsigned int uiHash = this->Hash(pCurr->Key);
            EntryType* pEntry = this->pTable + (uiHash & (this->uiSize - 1));
            if (pEntry != pCurr)
            {
                while (pEntry->pNext != pCurr) pEntry = pEntry->pNext;
                pEntry->pNext = this->pTerminator;
            }
            pFree = pCurr;
            ++pCurr;
        }
        else
        {
            *pCurr = *pNext;
            if (pNext < pCurr) ++pCurr;
            pFree = pNext;
        }
        pFree->~EntryType();
        ++this->uiFree;
    }
    while (ConstIterator::IsEmpty(pCurr, iter.pEnd)) ++pCurr;
    }
    iter.pCurr = pCurr;
    }
};

// src: PDB 1.10.155 (class template BSTHashMap)
template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class; the size, 0x38)
class ExteriorCellLoader
{
public:
    unsigned int TryCancelTasks();

    BSReadWriteLock MapLock; // 00
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> QueuedCellMap; // 08
};

// src: PC_PDB_2019 0x1403922a0
unsigned int ExteriorCellLoader::TryCancelTasks()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(MapLock);
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable>::Iterator iter = QueuedCellMap.begin();
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable>::EntryType*& pIterCurr = iter.pCurr;
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable>::Iterator iterEnd = QueuedCellMap.end();
    unsigned int uiRemainingCount = 0;
    NiPointer<CellLoaderTask> spTask;
    bExteriorCellIteration = true;
    for (; pIterCurr != iterEnd.pCurr;)
    {
        if (pIterCurr)
            spTask = pIterCurr->Value;
        if (_InterlockedCompareExchange(reinterpret_cast<long*>(&spTask->CellData.uiState), BS_TASK_STATE_CANCELED, BS_TASK_STATE_PENDING) == BS_TASK_STATE_PENDING &&
            pIOManager_2->TryCancelTask(spTask, 0))
        {
            QueuedCellMap.RemoveAt(iter);
        }
        else
        {
            ++iter;
            ++uiRemainingCount;
        }
    }
    bExteriorCellIteration = false;
    return uiRemainingCount;
}
}   // namespace ns_ExteriorCellLoader_TryCancelTasks

// @f4 0x140392500  shared/tesforms/world/ExteriorCellLoader.cpp:452
namespace ns_ExteriorCellLoader_WaitForTasks {
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock *l) : lock(l) { lock->LockForWrite(); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class BSReadLockGuard {
  BSReadWriteLock *lock;

public:
  BSReadLockGuard(BSReadWriteLock *l) : lock(l) { lock->LockForRead(); }
  ~BSReadLockGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class IOManager;
class IOTask {
public:
  virtual ~IOTask();
  virtual bool GetDescription(char *, unsigned) const;
  virtual bool Process();
  virtual void OnProcessComplete();
  virtual void Cancel(int, void *);
  virtual void PostProcess();
  // This slot runs on each completed task before removal.
  virtual void Finalize();
  unsigned __int64 iKey;
  IOTask *pLeft, *pRight, **ppRoot;
  unsigned __int64 uiParentAndBlack;
  long iRefCount;
  int eState;
  bool bPausable;
  void AddRef() { _InterlockedIncrement(&iRefCount); }
  void Release() {
    long remaining = _InterlockedDecrement(&iRefCount);
    if (!remaining)
      delete this;
  }
};
class TESWorldSpace;
class CellLoaderTask : public IOTask {
public:
  TESWorldSpace* world;
  TESForm *cell;
  int cellX, cellY;
  long state;
  bool completed, interior;
  unsigned Key() const {
    unsigned key = 0;
    if (interior) {
      if (cell)
        key = cell->iFormID;
    } else {
      key = (static_cast<unsigned>(cellX) << 16) |
            static_cast<unsigned short>(cellY);
    }
    return key;
  }
};
class IOManager {
public:
  void WaitForTask(IOTask *apTask);
};
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}
extern IOManager *pIOManager_2;
extern __declspec(thread) bool bExteriorCellIteration;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    T *task = ptr;
    if (task)
      task->AddRef();
    ptr = task;
  }
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *next = other.ptr;
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        next->AddRef();
      if (old)
        old->Release();
    }
    return *this;
  }
};

struct Entry {
  unsigned key;
  NiPointer<CellLoaderTask> value;
  Entry *next;
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct ScatterIteratorBase {
  ~ScatterIteratorBase() {}
};
struct Cursor : ScatterIteratorBase {
  Entry *p, *limit;
  Cursor(Entry *cur, Entry *end) : p(cur), limit(end) {}
  bool GetValue(NiPointer<CellLoaderTask> &task) const {
    if (!p)
      return false;
    task = p->value;
    return true;
  }
  Cursor &operator++() {
    do {
      ++p;
    } while (IsEmpty(p, limit));
    return *this;
  }
};

template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage)
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs)
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena();

  const_iterator end() const {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pEnd) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  __forceinline Page *AllocatePage() {
    Page *pPage = pFree;
    if (pPage)
      pFree = pPage->pNext;
    else
      pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (pPage) {
      pPage->pNext = 0;
      *ppNext = pPage;
      ppNext = &pPage->pNext;
      return pPage;
    } else {
      return 0;
    }
  }

public:
  __forceinline void push_back(const T &arItem) {
    if (!pTail || reinterpret_cast<char *>(pEnd) ==
                      pTail->buffer + sizeof(pTail->buffer)) {
      Page *pPage = AllocatePage();
      if (pPage)
        pTail = pPage;
      else
        pTail = 0;
      if (!pBegin)
        pBegin = reinterpret_cast<T *>(pTail);
      pEnd = reinterpret_cast<T *>(pTail);
    }
    ++uiSize;
    T *pItem = pEnd++;
    if (pItem)
      new (pItem) T(arItem);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};
typedef NiPointer<CellLoaderTask> TaskPtr;
typedef BSTObjectArena<TaskPtr, BSTObjectArenaScrapAlloc, 64> TaskArena;
// Both arena destructors call the same cleanup with the arena as the sole
// argument.
extern void BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_dtor(TaskArena *);
template <> inline TaskArena::~BSTObjectArena() { BSTObjectArena_NiPointer_CellLoaderTask_BSTObjectArenaScrapAlloc_64_dtor(this); }
struct QueuedCellTable {
  void *policyData;
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  Cursor begin() {
    Entry *current = 0, *last = 0;
    if (pTable) {
      last = pTable + capacity;
      current = Seek(pTable, last);
    }
    return Cursor(current, last);
  }
  Entry *end() { return pTable ? pTable + capacity : 0; }
  __forceinline void Remove(unsigned key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    if (!pTable)
      return;
    Entry *entry = pTable + (hash & (capacity - 1));
    if (!entry->next)
      return;
    Entry *prev = 0;
    do {
      // A matching key exits the chain scan directly into removal.
      if (entry->key == key)
        goto found;
      prev = entry;
      entry = entry->next;
    } while (entry != sentinel);
    return;
  found:
    Entry *successor = entry->next;
    if (successor == sentinel) {
      if (prev)
        prev->next = sentinel;
      CellLoaderTask *old = entry->value.ptr;
      entry->next = 0;
      if (old)
        old->Release();
    } else {
      CellLoaderTask *old = entry->value.ptr;
      entry->next = 0;
      if (old)
        old->Release();
      memcpy_s(entry, sizeof(Entry), successor, sizeof(Entry));
      successor->next = 0;
    }
    ++freeCount;
  }
};
struct ExteriorCellLoader {
  BSReadWriteLock MapLock;
  QueuedCellTable QueuedCellMap;
  void WaitForTasks();
};
// src: PC_PDB_2019 0x140392500
void ExteriorCellLoader::WaitForTasks() {
  TaskArena taskA;
  TaskArena delayedremoveA;
  {
    BSReadLockGuard guard(&MapLock);
    Cursor iter = QueuedCellMap.begin();
    Entry *last = QueuedCellMap.end();
    TaskPtr task;
    for (; iter.p != last; ++iter) {
      iter.GetValue(task);
      taskA.push_back(task);
    }
  }
  for (TaskArena::const_iterator it = taskA.begin(), last = taskA.end();
       it != last; ++it) {
    TaskPtr task(*it);
    pIOManager_2->WaitForTask(task.ptr);
    long state = _InterlockedCompareExchange(&task.ptr->state, 3, 2);
    if (state == 2 || state == 3)
      delayedremoveA.push_back(task);
  }
  BSWriteLockGuard guard(&MapLock);
  bExteriorCellIteration = true;
  for (TaskArena::const_iterator it = delayedremoveA.begin(),
                                 last = delayedremoveA.end();
       it != last; ++it) {
    TaskPtr task(*it);
    task.ptr->Finalize();
    QueuedCellMap.Remove(task.ptr->Key());
  }
  bExteriorCellIteration = false;
}
}   // namespace ns_ExteriorCellLoader_WaitForTasks

// @f4 0x140392af0  shared/tesforms/world/ExteriorCellLoader.cpp:401
namespace ns_ExteriorCellLoader_PostProcessCompletedTasks {
extern __declspec(thread) bool bExteriorCellIteration;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

class TESWorldSpace;
class ExteriorCellLoader;

// src: PC_PDB_2019 IOTask
class IOTask {
public:
    virtual ~IOTask() {}
    virtual void GetDescription() {}
    virtual void Run() {}
    virtual void Finish() {}
    virtual void Cancel() {}
    virtual void Process() {}
    virtual void PostProcess() {}

    void IncRefCount() {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount() {
        unsigned int uiRef = (unsigned int)_InterlockedDecrement(&iRefCount);
        if (uiRef == 0) {
            delete this;
        }
    }

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
    unsigned int eState;
    bool bPausable;
};


// src: PC_PDB_2019 CellLoaderTask
class CellLoaderTask : public IOTask {
public:
    CELL_LOAD_DATA CellData;
    ExteriorCellLoader* pLoader;
    QueuedFile* spAuxLoadTask;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        T* pObject = m_pObject;
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject) {
                apObject->IncRefCount();
            }
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arRhs) {
        T* pOld = m_pObject;
        T* pNew = arRhs.m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class K, class V>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;

    ~BSTScatterTableEntry() {
        pNext = 0;
    }
};

struct BSTScatterTableIteratorBase {
    ~BSTScatterTableIteratorBase() {}
};

template <class K, class V>
class BSTScatterTable {
public:
    typedef BSTScatterTableEntry<K, V> EntryType;

    struct Iterator : public BSTScatterTableIteratorBase {
        EntryType* pCurr;
        EntryType* pEnd;

        Iterator(EntryType* apCurr, EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const Iterator& arRhs) const {
            return pCurr != arRhs.pCurr;
        }

        __forceinline Iterator& operator++() {
            EntryType* pNext = pCurr;
            do {
                ++pNext;
            } while (pNext < pEnd && pNext->pNext == 0);
            pCurr = pNext;
            return *this;
        }
    };

    static bool IsEmpty(const EntryType* apCurr, const EntryType* apEnd) {
        return apCurr < apEnd && apCurr->pNext == 0;
    }

    __forceinline Iterator begin() {
        EntryType* pFirst = 0;
        EntryType* pBound = 0;
        if (pEntries) {
            pBound = pEntries + uiSize;
            pFirst = pEntries;
            while (IsEmpty(pFirst, pBound)) {
                ++pFirst;
            }
        }
        return Iterator(pFirst, pBound);
    }

    __forceinline Iterator end() {
        EntryType* pBound = pEntries ? pEntries + uiSize : 0;
        return Iterator(pBound, pBound);
    }

    __forceinline void RemoveAt(Iterator& arIter) {
        EntryType* pEntry = arIter.pCurr;
        EntryType* pNextCurr = pEntry;
        if (pEntry) {
            EntryType* pNext = pEntry->pNext;
            if (pNext) {
                if (pNext == pSentinel) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->key, 0);
                    EntryType* pBucket = pEntries + (uiHash & (uiSize - 1));
                    if (pBucket != pEntry) {
                        while (pBucket->pNext != pEntry) {
                            pBucket = pBucket->pNext;
                        }
                        pBucket->pNext = pSentinel;
                    }
                    pNext = pEntry;
                    pNextCurr = pEntry + 1;
                } else {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    if (pNext < pEntry) {
                        pNextCurr = pEntry + 1;
                    }
                }
                pNext->~EntryType();
                ++uiFreeCount;
            }
            while (IsEmpty(pNextCurr, arIter.pEnd)) {
                ++pNextCurr;
            }
        }
        arIter.pCurr = pNextCurr;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    EntryType* pSentinel;
    uint64_t pad20;
    EntryType* pEntries;
};

struct BSAutoWriteLock {
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) {
        pLock->LockForWrite();
    }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }
};

// src: PC_PDB_2019 ExteriorCellLoader
class ExteriorCellLoader {
public:
    // src: PC_PDB_2019 0x140392af0
    void PostProcessCompletedTasks();

    BSReadWriteLock MapLock;
    BSTScatterTable<unsigned int, NiPointer<CellLoaderTask> > QueuedCellMap;
};

void ExteriorCellLoader::PostProcessCompletedTasks() {
    BSAutoWriteLock kLock(&MapLock);
    BSTScatterTable<unsigned int, NiPointer<CellLoaderTask> >::Iterator iter = QueuedCellMap.begin();
    BSTScatterTable<unsigned int, NiPointer<CellLoaderTask> >::Iterator kEnd = QueuedCellMap.end();
    NiPointer<CellLoaderTask> spTask;
    bExteriorCellIteration = true;
    while (iter != kEnd) {
        if (iter.pCurr) {
            spTask = iter.pCurr->value.m_pObject;
        }
        unsigned int uiPrev = (unsigned int)_InterlockedCompareExchange((long*)&spTask->CellData.uiState, 3, 2);
        switch (uiPrev) {
        case 2:
        case 3:
            spTask->PostProcess();
            QueuedCellMap.RemoveAt(iter);
            break;
        default:
            ++iter;
            break;
        }
    }
    bExteriorCellIteration = false;
}
}   // namespace ns_ExteriorCellLoader_PostProcessCompletedTasks

// @f4 0x140392da0  shared/tesforms/world/ExteriorCellLoader.cpp:580
namespace ns_ExteriorCellLoader_RemoveCell_short {
extern __declspec(thread) bool bExteriorCellIteration;


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}



template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};



class ExteriorCellLoader {
public:
    void RemoveCell(short aiCellX, short aiCellY);

    mutable BSReadWriteLock MapLock;
    BSTHashMap<unsigned int, NiPointer<CellLoaderTask>, BSTDefaultScatterTable> QueuedCellMap;
};

// src: PC_PDB_2019 0x140392da0
void ExteriorCellLoader::RemoveCell(short aiCellX, short aiCellY)
{
    if (!bExteriorCellIteration) {
        BSAutoWriteLock lock(MapLock);
        unsigned int ikey = (aiCellX << 16) | static_cast<unsigned short>(aiCellY);
        QueuedCellMap.RemoveAt(ikey);
    }
}
}   // namespace ns_ExteriorCellLoader_RemoveCell_short

// @f4 0x140392e40  shared/tesforms/world/ExteriorCellLoader.cpp:590
namespace ns_ExteriorCellLoader_RemoveCell_uint {
extern __declspec(thread) bool bExteriorCellIteration;

namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}



template<class K> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int GetHash(const K& key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};
template<class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef H HashPolicy;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template<class T> class BSTScatterTableKernel {
    unsigned int unk00, capacity, freeCount, freeOffset;
    typename T::Entry* sentinel;
    void* unk18;
    typename T::Entry* entries;
public:
    struct AlwaysMatchFunctor { template<class V> bool operator()(V&) const { return true; } };
    template<class F> bool ConditionalRemoveAt(typename T::Entry* table, unsigned int hash, const typename T::Key& key, F& match) {
        if (!table) return false;
        typename T::Entry* entry = &table[hash & (capacity - 1)];
        if (!entry->next) return false;
        typename T::Entry* prev = 0;
        while (entry->key != key) {
            prev = entry;
            entry = entry->next;
            if (entry == sentinel) return false;
        }
        if (!match(entry->value)) return false;
        typename T::Entry* next = entry->next;
        typedef typename T::Entry Entry;
        if (next == sentinel) {
            if (prev) prev->next = sentinel;
            entry->next = 0;
            entry->~Entry();
        } else {
            entry->next = 0;
            entry->~Entry();
            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
            next->next = 0;
        }
        ++freeCount;
        return true;
    }
    bool RemoveAt(typename T::Entry* table, unsigned int hash, const typename T::Key& key) {
        AlwaysMatchFunctor match;
        return ConditionalRemoveAt(table, hash, key, match);
    }
    bool RemoveImpl(const typename T::Key& key) {
        return RemoveAt(entries, T::HashPolicy::GetHash(key), key);
    }
};

typedef BSTScatterTableDefaultKVStorage Storage;
typedef NiPointer<CellLoaderTask> TaskPtr;
typedef BSTScatterTableEntry<unsigned int, TaskPtr, Storage> CellEntry;
typedef BSTScatterTableTraits<unsigned int, TaskPtr, Storage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<CellEntry>, 8> CellTraits;
class ExteriorCellLoader {
    BSReadWriteLock MapLock;
    struct {
        void* unk00;
        BSTScatterTableKernel<CellTraits> kernel;
    } QueuedCellMap;
public:
    void RemoveCell(unsigned int auiInteriorID);
};

// src: PC_PDB_2019 0x140392e40
void ExteriorCellLoader::RemoveCell(const unsigned int auiInteriorID) {
    if (bExteriorCellIteration) return;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(MapLock);
    QueuedCellMap.kernel.RemoveImpl(auiInteriorID);
}
}   // namespace ns_ExteriorCellLoader_RemoveCell_uint

// @f4 0x140393e90  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_67051cf4 {
class DoorTeleportData;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: reasoned name (the enumerators: 1 lets the walk go on)
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    DoorTeleportData* GetTeleport() const;      // src: PC_PDB_2019 0x14047fc20
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);    // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL;

// src: PC_PDB_2019 (DoorTeleportData; 0x28 bytes)
class DoorTeleportData
{
public:
    TESObjectCELL* pTransitionCell;     // 00  the cell on the other side of the door
};

// src: PC_PDB_2019 (BGSOpenCloseForm)
class BGSOpenCloseForm
{
public:
    // src: PC_PDB_2019 (BGSOpenCloseForm::OPEN_STATE)
    // src: reasoned name (the enumerators: 1 is a door that stands open)
    enum OPEN_STATE
    {
        BGSOPEN_NONE = 0,
        BGSOPEN_OPEN = 1
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);    // src: PC_PDB_2019 0x1401439b0
};

// src: PC_PDB_2019 (TESObjectDOOR)
class TESObjectDOOR
{
public:
    static void AttachTransitionCell(TESObjectREFR& arDoor);      // src: PC_PDB_2019 0x14033e510
};

// src: reasoned name (what the loader works on: the cell it brings in is its first member)
struct ExteriorCellLoadData
{
    TESObjectCELL* pCell;       // 00
};

// src: PC_PDB_2019 (<lambda_67051cf450bbd97d8509da78b2530e03>, a lambda of Shared/TESForms/World/ExteriorCellLoader.cpp)
// src: reasoned name (the closure type; it holds the load data pointer it captured by reference)
struct lambda_67051cf450bbd97d8509da78b2530e03
{
    ExteriorCellLoadData*& rpLoadData;

    BSContainer::ForEachResult operator()(const uint32_t&, BSPointerHandle<TESObjectREFR>& ahRef) const
    {
        // Look the door up by its handle.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor compiles to a function of another size.
        NiPointer<TESObjectREFR> spLookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spLookup);
        BSScopedHandleRef<TESObjectREFR> spref(spLookup);
        if (spref) {
            // Q14: the captured load data is read into a local before the door tests; read through the capture at
            // the comparison, the function comes out at another size.
            ExteriorCellLoadData*& rpData = rpLoadData;
            // An open door that leads into the cell being loaded gets its transition cell attached.
            if (BGSOpenCloseForm::GetOpenState(spref) == BGSOpenCloseForm::BGSOPEN_OPEN) {
                DoorTeleportData* pTeleport = spref->GetTeleport();
                if (pTeleport && pTeleport->pTransitionCell == rpData->pCell)
                    TESObjectDOOR::AttachTransitionCell(*spref);
            }
        }
        return BSContainer::FOR_EACH_CONTINUE;
    }
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 0, value 04, chain link 08)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* pNext;    // 08
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,KVStorage,HashPolicy,Allocator,8>)
template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KVStorage> EntryType;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const EntryType* operator->() const { return pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<uint32_t, RefHandle, BSTScatterTableDefaultKVStorage> RefHandleEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<RefHandleEntry>, 8> > RefHandleTable;

// src: PC_PDB_2019 0x140393e90
// Calls the functor with the key and a copy of the handle of every used slot of the table.
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl(const F& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        RefHandle hValue = it->value;
        aFunctor(it->key, hValue);
    }
}

template void RefHandleTable::ForEachImpl<lambda_67051cf450bbd97d8509da78b2530e03>(
    const lambda_67051cf450bbd97d8509da78b2530e03& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_67051cf4

// @f4 0x1429cb230  shared/tesforms/world/ExteriorCellLoader.cpp:47
namespace ns_init_bBackgroundCellLoads {
// src: PC_PDB_2019 0x1429cb230: bBackgroundCellLoads. One definition, two functions: its dynamic initializer 0x1429cb230 and its atexit
// destructor 0x142b68770.
SettingT<INISettingCollection> bBackgroundCellLoads("bBackgroundCellLoads:BackgroundLoad", true);
}   // namespace ns_init_bBackgroundCellLoads

// @f4 0x142b68770
// src: PC_PDB_2019 0x1429cb230: bBackgroundCellLoads. One definition, two functions: its dynamic initializer 0x1429cb230 and its atexit
// destructor 0x142b68770.
SettingT<INISettingCollection> bBackgroundCellLoads("bBackgroundCellLoads:BackgroundLoad", true);
