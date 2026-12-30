#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <string.h>

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            object->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr) {
            if (!pPtr->DecRef())
                delete pPtr;
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr) {
            T* previous = pPtr;
            T* object = other.pPtr;
            if (object)
                object->IncRef();
            pPtr = object;
            if (previous) {
                if (!previous->DecRef())
                    delete previous;
            }
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        if (pPtr != object) {
            T* previous = pPtr;
            if (object)
                object->IncRef();
            pPtr = object;
            if (previous) {
                if (!previous->DecRef())
                    delete previous;
            }
        }
        return *this;
    }

    void Construct(const BSTSmartPointer& other)
    {
        pPtr = other.pPtr;
        if (other.pPtr)
            other.pPtr->IncRef();
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

private:
    long uiRefCount;
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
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
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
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

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x142756690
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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class ErrorLogger;
namespace Internal {
class VirtualMachine;
}

struct RefCountedObject {
    virtual ~RefCountedObject();
};

class IFunction : public RefCountedObject, public BSIntrusiveRefCounted {
public:
    virtual const BSFixedString& GetName() const;
    virtual const BSFixedString& GetObjectTypeName() const;
};

class ObjectTypeInfo : public RefCountedObject, public BSIntrusiveRefCounted {
public:

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint64_t unk10[9];

private:
    friend class Internal::VirtualMachine;

    ObjectTypeInfo(const BSFixedString& name);
    bool BindNativeFunction(IFunction* function, ErrorLogger& logger);
};
typedef BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ObjectTypeInfoPtr;

namespace Internal {
class VirtualMachine {
public:
    virtual bool BindNativeMethod(IFunction* apFunction);

    uint64_t unk0008[15];
    ErrorLogger& rkErrorLogger;
    uint64_t unk0088[7];
    BSSpinLock kTypeInfoLock;
    uint64_t unk00c8[20];
    BSTHashMap<BSFixedString, ObjectTypeInfoPtr> kObjectTypeMap;
};
}
}

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

// src: PC_PDB_2019 0x1427338a0
bool BSScript::Internal::VirtualMachine::BindNativeMethod(IFunction* apFunction)
{
    AutoMemContext context(0x15);
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> spfunction(apFunction);
    const BSFixedString& typeName = apFunction->GetObjectTypeName();
    ObjectTypeInfoPtr pobjType;
    kTypeInfoLock.Lock();
    if (!kObjectTypeMap.GetAt(typeName, pobjType) || !pobjType) {
        pobjType = new ObjectTypeInfo(typeName);
        kObjectTypeMap.table.SetAt(typeName, pobjType);
    }
    bool bound = pobjType->BindNativeFunction(apFunction, rkErrorLogger);
    kTypeInfoLock.Unlock();
    return bound;
}
