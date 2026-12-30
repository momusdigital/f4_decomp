#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <new>
#include <string.h>

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        T* object = other.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* previous = m_pObject;
            T* object = other.m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* object)
    {
        Assign(object);
        return *this;
    }

    void Construct(const NiPointer& other)
    {
        m_pObject = other.m_pObject;
        T* object = other.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    void Assign(T* object)
    {
        if (m_pObject != object) {
            T* previous = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
    }

    T* m_pObject;
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second.Construct(value);
    }
};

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

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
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

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1410ab570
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

    bool GetAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        typename Kernel::Entry* entry = this->Find(this->entries, Traits::Hasher::Hash(key), key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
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

class TESObjectREFR {
public:
    unsigned int GetFormID() const { return formID; }

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
};

class CombatThreatData {
public:
    unsigned int uiThreatType;
    TESObjectREFR* pThreat;
    float fDamage;
};

class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    unsigned int DecRefCount()
    {
        unsigned int count = _InterlockedDecrement(&refCount);
        if (!count)
            DeleteThis();
        return count;
    }

    volatile long refCount;
};

class CombatThreat : public CombatObjectBase {
public:
    virtual unsigned int GetThreatType() const;
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Initialize(const CombatThreatData& threatData);
};

template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* Create() const;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class K, class C, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<K, C, N, Singleton> > {
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> CombatObjectFactoryManager;

IBSTCreator<CombatObjectBase>* BSTFactoryManager_GetFactory_CombatObjectBase(CombatObjectFactoryManager& manager, const unsigned int& type);   // GetFactory

struct AITimeStamp {
    AITimeStamp(float time) : fTime(time) {}

    float fTime;
};

extern float AITimer_fTimer;   // the current AI time

class CombatThreatMap {
public:
    uint64_t unk00;

protected:
    void AddThreat(const CombatThreatData& arThreatData);

    BSTHashMap<unsigned int, NiPointer<CombatThreat> > ThreatMap;
    BSReadWriteLock Lock;
    AITimeStamp fLastThreatAddedTimeStamp;
};

// src: PC_PDB_2019 0x1410a95a0
void CombatThreatMap::AddThreat(const CombatThreatData& arThreatData)
{
    if (arThreatData.fDamage <= 0.0f)
        return;

    BSAutoWriteLock lock(Lock);
    NiPointer<CombatThreat> spthreat;
    if (!ThreatMap.table.GetAt(arThreatData.pThreat->GetFormID(), spthreat)
        || spthreat->GetThreatType() != arThreatData.uiThreatType) {
        IBSTCreator<CombatObjectBase>* creator = BSTFactoryManager_GetFactory_CombatObjectBase(CombatObjectFactoryManager::QInstance(), arThreatData.uiThreatType);
        spthreat = static_cast<CombatThreat*>(creator ? creator->Create() : 0);
        ThreatMap.table.SetAt(arThreatData.pThreat->GetFormID(), spthreat);
    }
    spthreat->Initialize(arThreatData);
    fLastThreatAddedTimeStamp = AITimeStamp(AITimer_fTimer);
}
