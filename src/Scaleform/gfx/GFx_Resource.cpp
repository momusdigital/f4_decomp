// Functions of Scaleform/gfx/GFx_Resource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <windows.h>
#include "shared/AllocInfo.h"
#include "shared/Resource.h"
#include "shared/RefCounted.h"

// @f4 0x142126560  Scaleform/kernel/sf_hash.h:933
uint64_t Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(void*, void*);
void Scaleform_HashSetBase_add_ResourceWeakLib(void*, void*, void*, uint64_t);

void Scaleform_HashSet_Add_ResourceWeakLib(void* apArg1, void* apArg2)
{
    uint64_t result;
    {
        int tmp;
        result = Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(&tmp, apArg2);
    }
    return Scaleform_HashSetBase_add_ResourceWeakLib(apArg1, apArg1, apArg2, result);
}

// @f4 0x1421265a0  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_ResourceWeakLib {
uint64_t Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(void*, void*, void*);
void Scaleform_HashSetBase_add_ResourceWeakLib(void*, void*, void*, uint64_t);

struct HashSetBase
{
    void Add(void* pmemAddr, void* key);
};

void HashSetBase::Add(void* pmemAddr, void* key)
{
    uint64_t hashValue;
    {
        int hashOp;
        hashValue = Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(&hashOp, key, key);
    }
    return Scaleform_HashSetBase_add_ResourceWeakLib(this, pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Add_ResourceWeakLib

// @f4 0x1421265f0  Scaleform/kernel/sf_hash.h:355
namespace ns_Scaleform_HashSetBase_Get_Resource {

struct Entry
{
    int64_t nextInChain;            // 0x00
    Resource* value;                // 0x08
};

struct TableType
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry entries[1];     // 0x10
};

// Scaleform HashSetBase<Resource*, ResourcePtrHashFunc, ...>
class Set
{
public:
    int64_t Scaleform_HashSetBase_findIndexCore_Resource(Resource* const& key, uint64_t hashValue) const;     // findIndexCore
    Resource** Scaleform_HashSetBase_Get_Resource(Resource* const& key);                            // Get

    TableType* pTable;
};

// src: PC_PDB_2019 0x1421265f0
Resource** Set::Scaleform_HashSetBase_Get_Resource(Resource* const& key)
{
    TableType* table = pTable;
    if (table)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_Resource(key, (((uint64_t)key >> 6) ^ (uint64_t)key) & table->sizeMask);
        if (index >= 0)
            return &table->entries[index].value;
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_Get_Resource

// @f4 0x142126630  Scaleform/kernel/sf_hash.h:355
namespace ns_Scaleform_HashSetBase_Get_ResourceWeakLib {
namespace Scaleform
{
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

class Resource;

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;

        Entry& E(UPInt index) { return reinterpret_cast<Entry*>(this + 1)[index]; }
    };

    template <class K>
    C* Get(const K& key);

private:
    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;

    template <class K>
    SPInt findIndex(const K& key) const
    {
        if (pTable == 0)
        {
            return -1;
        }
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    TableType* pTable;
};

namespace GFx
{
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(void* data);
        virtual void Release(void* data);
        virtual int GetKeyType(void* data) const;
        virtual UPInt GetHashCode(void* data) const;
    };

    UPInt GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp
        {
            UPInt operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        int Type;
        Resource* pResource;
    };
};
}

typedef HashSetBase<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp,
                    GFx::ResourceWeakLib::ResourceNode::HashOp, AllocatorGH<GFx::ResourceWeakLib::ResourceNode, 2>,
                    HashsetCachedEntry<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp> >
    ResourceNodeHashSetBase;

// src: PC_PDB_2019 0x142126630
template <>
template <>
GFx::ResourceWeakLib::ResourceNode* ResourceNodeHashSetBase::Get<GFx::ResourceKey>(const GFx::ResourceKey& key)
{
    SPInt index = findIndex(key);
    if (index >= 0)
    {
        return &pTable->E(index).Value;
    }
    return 0;
}
}
}   // namespace ns_Scaleform_HashSetBase_Get_ResourceWeakLib

// @f4 0x1421266c0  Scaleform/kernel/sf_hash.h:291
struct HashEntry
{
    uint64_t next;
    uint64_t key;
};

struct HashMap
{
    uint64_t count;
    uint64_t mask;
    HashEntry entries[1];
};

void Scaleform_HashSetBase_RemoveAlt_Resource(HashMap** mapPtr, uint64_t* keyPtr)
{
    HashMap* map = *mapPtr;
    if (map == 0)
        return;

    uint64_t key = *keyPtr;
    uint64_t mask = map->mask;
    uint64_t bucket = (key ^ (key >> 6)) & mask;

    HashEntry* entry = &map->entries[bucket];
    if (entry->next == 0xFFFFFFFFFFFFFFFE)
        return;

    uint64_t entryHash = entry->key ^ (entry->key >> 6);
    if ((entryHash & mask) != bucket)
        return;

    uint64_t prev = 0xFFFFFFFFFFFFFFFF;
    uint64_t current = bucket;

    for (;;)
    {
        uint64_t entryKey = entry->key;
        uint64_t hash = (entryKey ^ (entryKey >> 6)) & mask;
        if (hash == current && entryKey == key)
            break;

        prev = bucket;
        bucket = entry->next;
        if (bucket == 0xFFFFFFFFFFFFFFFF)
            return;
        entry = &map->entries[bucket];
    }

    if (current == bucket)
    {
        uint64_t next = entry->next;
        if (next != 0xFFFFFFFFFFFFFFFF)
        {
            entry->next = 0xFFFFFFFFFFFFFFFE;
            HashEntry* nextEntry = &map->entries[next];
            entry->next = nextEntry->next;
            entry->key = nextEntry->key;
            entry = nextEntry;
        }
    }
    else
    {
        map->entries[prev].next = entry->next;
    }

    entry->next = 0xFFFFFFFFFFFFFFFE;
    --(*mapPtr)->count;
}

// @f4 0x1421267c0  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_ResourceWeakLib {
// src: PC_PDB_2019

namespace Scaleform {

template <class T, int SID>
struct AllocatorGH {};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;

    HashsetCachedEntry() : NextInChain(-2) {}
    HashsetCachedEntry(const HashsetCachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
    void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }
    void Clear() {
        NextInChain = -2;
    }
    void Free() { Clear(); }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;

    Entry& E(unsigned __int64 index) {
        return *(((Entry*)(pTable + 1)) + index);
    }

    template <class K>
    void RemoveAlt(const K& key);
};

namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void* hdata) {}
        virtual void Release(void* hdata) {}
        virtual int GetKeyType(void* hdata) const { return 0; }
        virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;

    unsigned __int64 CalcHash() const {
        return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0;
    }
};

class ResourceWeakLib {
public:
    struct ResourceNode {
        void* pResource;
        void* pResolver;

        bool operator==(const ResourceKey& key) const;

        struct HashOp {
            unsigned __int64 operator()(const ResourceKey& key) const {
                return key.CalcHash();
            }
        };
    };
};

} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::RemoveAlt(const K& key)
{
    if (!pTable)
        return;

    unsigned __int64 hashValue = AltHashF()(key);
    unsigned __int64 index = hashValue & pTable->SizeMask;

    Entry* pe = &E(index);

    if (pe->IsEmpty() || (pe->GetCachedHash(pTable->SizeMask) != index))
        return;

    unsigned __int64 naturalIndex = index;
    unsigned __int64 prevIndex = (unsigned __int64)-1;

    while (1)
    {
        if ((pe->GetCachedHash(pTable->SizeMask) == naturalIndex) && (pe->Value == key))
            break;

        prevIndex = index;
        index = pe->NextInChain;
        if (index == (unsigned __int64)-1)
            return;
        pe = &E(index);
    }

    if (naturalIndex == index)
    {
        unsigned __int64 next = pe->NextInChain;
        if (next != (unsigned __int64)-1)
        {
            Entry* pnext = &E(next);
            pe->Clear();
            *pe = *pnext;
            pe = pnext;
        }
        pe->Clear();
        --pTable->EntryCount;
    }
    else
    {
        E(prevIndex).NextInChain = pe->NextInChain;
        pe->Clear();
        --pTable->EntryCount;
    }
}

} // namespace Scaleform

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode Node;
typedef Scaleform::GFx::ResourceWeakLib::ResourceNode::HashOp HashOp;

template void Scaleform::HashSetBase<
    Node,
    HashOp,
    HashOp,
    Scaleform::AllocatorGH<Node, 2>,
    Scaleform::HashsetCachedEntry<Node, HashOp>
>::RemoveAlt<Scaleform::GFx::ResourceKey>(const Scaleform::GFx::ResourceKey&);
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_ResourceWeakLib

// @f4 0x1421268f0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_Resource {
extern void Scaleform_HashSetBase_setRawCapacity_Resource(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct Entry {
    intptr_t NextInChain;
    uint64_t Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return ((Entry*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x1421268f0
void HashSetBase::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_Resource(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_Resource(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = (((size_t)pe->Value >> 6) ^ (size_t)pe->Value) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_Resource

// @f4 0x142126a30  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_ResourceWeakLib {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    SPInt NextInChain;
    UPInt HashValue;
    T Value;

    HashsetCachedEntry() : NextInChain(-2) {}
    HashsetCachedEntry(const HashsetCachedEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    HashsetCachedEntry(const T& key, SPInt next)
        : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt maskValue) const { (void)maskValue; return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
};

namespace GFx {

class Resource;

class ResourceLib {
public:
    class ResourceSlot;
};

class ResourceWeakLib {
public:
    struct ResourceNode {
        enum NodeType {
            Node_Resolver,
            Node_Resource
        };

        struct HashOp {};

        NodeType Type;
        union {
            ResourceLib::ResourceSlot* pResolver;
            Resource* pResource;
        };
    };
};

} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
    enum { HashMinSize = 8 };

    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    TableType* pTable;

    Entry& E(UPInt index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void setRawCapacity(void* pmemAddr, UPInt newSize);

    void checkExpand(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, HashMinSize);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    // src: PC_PDB_2019 0x142126a30
    template <class K>
    void add(void* pmemAddr, const K& key, UPInt hashValue) {
        checkExpand(pmemAddr);
        hashValue &= pTable->SizeMask;

        pTable->EntryCount++;

        SPInt index = hashValue;
        Entry* naturalEntry = &E(index);

        if (naturalEntry->IsEmpty()) {
            naturalEntry->NextInChain = -1;
            naturalEntry->Value = key;
        } else {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while (!E(blankIndex).IsEmpty());

            Entry* blankEntry = &E(blankIndex);

            if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<UPInt>(index)) {
                ::new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value = key;
                naturalEntry->NextInChain = blankIndex;
            } else {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;) {
                    Entry* e = &E(collidedIndex);
                    if (e->NextInChain == index) {
                        ::new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }

                naturalEntry->Value = key;
                naturalEntry->NextInChain = -1;
            }
        }

        naturalEntry->SetCachedHash(hashValue);
    }
};

template void HashSetBase<
    GFx::ResourceWeakLib::ResourceNode,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    GFx::ResourceWeakLib::ResourceNode::HashOp,
    AllocatorGH<GFx::ResourceWeakLib::ResourceNode, 2>,
    HashsetCachedEntry<GFx::ResourceWeakLib::ResourceNode, GFx::ResourceWeakLib::ResourceNode::HashOp>
>::add<GFx::ResourceWeakLib::ResourceNode>(
    void* pmemAddr,
    const GFx::ResourceWeakLib::ResourceNode& key,
    UPInt hashValue);

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_ResourceWeakLib

// @f4 0x142126bd0  Scaleform/kernel/sf_hash.h:681
namespace ns_Scaleform_HashSetBase_findIndex_ResourceWeakLib {
// src: PC_PDB_2019 0x142126bd0
// Scaleform HashSetBase<ResourceWeakLib::ResourceNode>::findIndex<ResourceKey> (const): -1 when the table is empty;
// otherwise hashes the resource key through its key interface (0 without one) and searches the bucket chain.

namespace Scaleform
{
namespace GFx
{
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual void AddRef(void* hdata) = 0;
        virtual void Release(void* hdata) = 0;
        virtual int GetKeyType(void* hdata) const = 0;
        virtual void* GetFileInfo(void* hdata) const = 0;
        virtual unsigned __int64 GetHashCode(void* hdata) const = 0;
    };

    unsigned __int64 GetHashCode() const { return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0; }

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp
        {
            unsigned __int64 operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        int Type;
        void* pResource;
    };
};
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    template <class K>
    __int64 findIndex(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef GFx::ResourceWeakLib::ResourceNode WeakNode;

template <>
template <>
__int64 HashSetBase<WeakNode, WeakNode::HashOp, WeakNode::HashOp, AllocatorGH<WeakNode, 2>,
                    HashsetCachedEntry<WeakNode, WeakNode::HashOp> >::findIndex<GFx::ResourceKey>(
    const GFx::ResourceKey& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = WeakNode::HashOp()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_ResourceWeakLib

// @f4 0x142126c30  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_Resource {
// src: PC_PDB_2019 0x142126c30
// Scaleform HashSetBase<GFx::Resource*>::findIndexCore<Resource*>: walks the natural bucket chain (pointer hashes
// recomputed) and returns the entry index of the resource, or -1.

namespace Scaleform
{
namespace GFx
{
class Resource;

class ResourceLib
{
public:
    struct ResourcePtrHashFunc
    {
        unsigned __int64 operator()(Resource* const& ptr) const
        {
            unsigned __int64 p = (unsigned __int64)ptr;
            return (p >> 6) ^ p;
        }
    };
};
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::Resource* ResourcePtr;
typedef GFx::ResourceLib::ResourcePtrHashFunc ResourceHash;
typedef HashsetEntry<ResourcePtr, ResourceHash> ResourceEntry;

template <>
template <>
__int64 HashSetBase<ResourcePtr, ResourceHash, ResourceHash, AllocatorGH<ResourcePtr, 2>, ResourceEntry>::findIndexCore<
    ResourcePtr>(const ResourcePtr& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const ResourceEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    for (;;)
    {
        if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
            return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Resource

// @f4 0x142126cc0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_ResourceWeakLib {
namespace Scaleform {
namespace GFx {

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual void f0();
        virtual void f1();
        virtual void Release(void* data);
        virtual void f3();
        virtual void f4();
        virtual bool KeyEquals(void* data, const ResourceKey& key) const;
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class Resource {
public:
    virtual void f0();
    virtual ResourceKey* GetKey(ResourceKey* pkey);

    char pad[0x20];
    ResourceKey::KeyInterface* pKeyInterface;
    void* hKeyData;
};

namespace ResourceWeakLib {

struct ResourceNode {
    unsigned int keyType;
    unsigned int pad;
    Resource* pResource;

    bool operator==(const ResourceKey& key) const
    {
        bool result = false;
        if (keyType == 0)
        {
            ResourceKey resourceKey;
            ResourceKey* pkey = pResource->GetKey(&resourceKey);
            result = (pkey->pKeyInterface && key.pKeyInterface)
                ? pkey->pKeyInterface->KeyEquals(pkey->hKeyData, key) : false;
            if (resourceKey.pKeyInterface)
                resourceKey.pKeyInterface->Release(resourceKey.hKeyData);
        }
        else
        {
            bool r = (pResource->pKeyInterface && key.pKeyInterface)
                ? pResource->pKeyInterface->KeyEquals(pResource->hKeyData, key) : false;
            result = r;
        }
        return result;
    }

    struct HashOp {
    };
};

} // namespace ResourceWeakLib
} // namespace GFx

template <class T, int SID>
struct AllocatorGH {
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    TableType* pTable;

    const Entry& E(unsigned __int64 index) const
    {
        return ((const Entry*)(pTable + 1))[index];
    }

private:
    // src: PC_PDB_2019 0x142126cc0
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(
    const K& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const Entry* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;

    while (1)
    {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            return index;

        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;

        e = &E(index);
    }
    return -1;
}

} // namespace Scaleform

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp HashOp;
typedef Scaleform::HashsetCachedEntry<ResourceNode, HashOp> Entry;
typedef Scaleform::AllocatorGH<ResourceNode, 2> TableAllocator;
typedef Scaleform::HashSetBase<ResourceNode, HashOp, HashOp, TableAllocator, Entry> Table;

// src: PC_PDB_2019 0x142126cc0
template __int64 Table::findIndexCore<Scaleform::GFx::ResourceKey>(
    const Scaleform::GFx::ResourceKey&, unsigned __int64) const;
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_ResourceWeakLib

// @f4 0x142127000  Scaleform/gfx/GFx_Resource.cpp:509
namespace ns_Scaleform_GFx_ResourceFileInfo_ctor {
struct ResourceFileInfo;
struct Object2;

struct ResourceFileInfo
{
    void* m0; // +0x0
    int RefCount; // +0x8
    uint8_t padc[0x4];
    int Format; // +0x10
    uint8_t pad14[0x4];
    void* pExporterInfo; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

extern unsigned char Scaleform_GFx_ResourceFileInfo_vftable[];
void Scaleform_String_ctor_SF_String(void*, void*);

void* Scaleform_GFx_ResourceFileInfo_ctor(ResourceFileInfo* apArg1, Object2* src)
{
    apArg1->RefCount = 1;
    apArg1->m0 = Scaleform_GFx_ResourceFileInfo_vftable;
    Scaleform_String_ctor_SF_String(&apArg1->m20, &src->m20);
    apArg1->Format = src->m10;
    apArg1->pExporterInfo = src->m18;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceFileInfo_ctor

// @f4 0x142127050  Scaleform/gfx/GFx_Resource.cpp:503
namespace ns_Scaleform_GFx_ResourceFileInfo_ctor_2 {
struct ResourceFileInfo;

struct ResourceFileInfo
{
    void* m0; // +0x0
    int RefCount; // +0x8
    uint8_t padc[0x4];
    int Format; // +0x10
    uint8_t pad14[0x4];
    void* pExporterInfo; // +0x18
    unsigned char m20; // +0x20
};

extern unsigned char Scaleform_GFx_ResourceFileInfo_vftable[];
void Scaleform_String_ctor_SF_String_2(void*);

void* Scaleform_GFx_ResourceFileInfo_ctor_2(ResourceFileInfo* apArg1)
{
    apArg1->RefCount = 1;
    apArg1->m0 = Scaleform_GFx_ResourceFileInfo_vftable;
    Scaleform_String_ctor_SF_String_2(&apArg1->m20);
    apArg1->Format = 1;
    apArg1->pExporterInfo = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceFileInfo_ctor_2

// @f4 0x142127090  Scaleform/gfx/GFx_Resource.cpp:535
namespace ns_Scaleform_GFx_ResourceKey_ctor {
struct ResourceKey;
struct KeyInterface;
struct Object3;

struct ResourceKey
{
    KeyInterface* m0; // +0x0
    void* m8; // +0x8
};

struct KeyInterface
{
    virtual void vf0();
    virtual void AddRef(void*);
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* Scaleform_GFx_ResourceKey_ctor(Object3* apArg1, ResourceKey* src)
{
    if (src->m0 != 0)
    {
        src->m0->AddRef(src->m8);
    }
    apArg1->m0 = src->m0;
    apArg1->m8 = src->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_ctor

// @f4 0x1421270d0  Scaleform/gfx/GFx_Resource.cpp:527
namespace ns_Scaleform_GFx_ResourceKey_ctor_KeyInterface {
struct KeyInterface;
struct ResourceKey;

struct KeyInterface
{
    virtual void vf0();
    virtual void vf1(void*, void*);
};

struct ResourceKey
{
    void* pKeyInterface; // +0x0
    void* hKeyData; // +0x8
};


void* Scaleform_GFx_ResourceKey_ctor_KeyInterface(ResourceKey* apArg1, KeyInterface* pki, void* hk)
{
    if (pki != 0)
    {
        pki->vf1(hk, hk);
    }
    apArg1->hKeyData = hk;
    apArg1->pKeyInterface = pki;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_ctor_KeyInterface

// @f4 0x142127120  Scaleform/gfx/GFx_Resource.cpp:521
namespace ns_Scaleform_GFx_ResourceKey_ctor_2 {
struct ResourceKey;

struct ResourceKey
{
    void* m0; // +0x0
    void* m8; // +0x8
};


ResourceKey* Scaleform_GFx_ResourceKey_ctor_2(ResourceKey* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_ctor_2

// @f4 0x142127130  Scaleform/gfx/GFx_Resource.cpp:77
namespace ns_Scaleform_GFx_ResourceLib_ctor {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x142127130 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_GFx_ResourceLib_vftable[];
uint8_t* Scaleform_GFx_ResourceWeakLib_ctor(uint8_t*, uint8_t*);

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol_18_uint64_t
{
    uint8_t pad0[0x18];
    uint64_t volatile f;
};

struct Vol_20_uint8_t
{
    uint8_t pad0[0x20];
    uint8_t volatile f;
};

uint64_t Scaleform_GFx_ResourceLib_ctor(uint8_t* self, bool debug)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint8_t* r4;
    *(uint64_t*)(self) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_8_uint32_t*)(self))->f = 1;
    *(uint64_t*)(self) = (uint64_t)Scaleform_GFx_ResourceLib_vftable;
    ((Vol_18_uint64_t*)(self))->f = (uint64_t)0;
    ((Vol_20_uint8_t*)(self))->f = debug;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x50, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        r4 = Scaleform_GFx_ResourceWeakLib_ctor((uint8_t*)r2, self);
        *(uint64_t*)(self + 0x10) = (uint64_t)r4;
        return (uint64_t)self;
    } else {
        *(uint64_t*)(self + 0x10) = (uint64_t)0;
        return (uint64_t)self;
    }
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ctor

// @f4 0x1421272a0  Scaleform/gfx/GFx_Resource.cpp:254
namespace ns_Scaleform_GFx_ResourceWeakLib_ctor {
// src: PC_PDB_2019 0x1421272a0 (Scaleform/GFx/GFx_Resource.cpp)

// Scaleform::GFx::ResourceWeakLib's virtual function table (no name in the shared map).
extern const void* const Scaleform_GFx_ResourceWeakLib_vftable[];
// The name of the image heap: "_ResourceLib_Images".
extern const char str_ResourceLib_Images[];

namespace Scaleform {

typedef size_t UPInt;

// src: Scaleform (Lock)
class Lock
{
public:
    Lock(unsigned spinCount = 0);

    void* cs[5];
};

// src: Scaleform (MemoryHeap, reduced to the virtual functions used here)
class MemoryHeap
{
public:
    enum HeapFlags
    {
        Heap_FixedGranularity = 0x4,
        Heap_UserDebug = 0x1000
    };

    struct HeapDesc
    {
        HeapDesc(unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024,
                 UPInt reserve = 0, UPInt threshold = ~UPInt(0), UPInt limit = 0,
                 UPInt heapId = 0, UPInt arena = 0)
        {
            Arena = arena;
            Flags = flags;
            MinAlign = minAlign;
            Granularity = granularity;
            Reserve = reserve;
            Threshold = threshold;
            Limit = limit;
            HeapId = heapId;
        }

        unsigned Flags;
        UPInt    MinAlign;
        UPInt    Granularity;
        UPInt    Reserve;
        UPInt    Threshold;
        UPInt    Limit;
        UPInt    HeapId;
        UPInt    Arena;
    };

    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

// src: Scaleform (HeapId)
enum HeapId
{
    HeapId_Images = 5
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

// src: Scaleform (Ptr<C>, reduced)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}

    // Takes over the reference the object comes with.
    const Ptr<C>& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }

    C* pObject;
};

// src: Scaleform (RefCountImplCore)
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

    volatile int RefCount;      // 08
};

namespace GFx {

class ResourceWeakLib;

// src: PC_PDB_2019 (Scaleform::GFx::ResourceLib)
class ResourceLib : public RefCountImplCore
{
public:
    bool IsDebugHeap() const { return DebugFlag; }

    ResourceWeakLib* pWeakLib;  // 10
    void* PinSet;               // 18
    bool DebugFlag;             // 20
};

// src: PC_PDB_2019 (Scaleform::GFx::ResourceLibBase)
class __declspec(novtable) ResourceLibBase : public RefCountImplCore
{
public:
    // The derived library passes its own vtable.
    ResourceLibBase(const void* const* apVtable) { *reinterpret_cast<const void* const**>(this) = apVtable; }
};

// src: PC_PDB_2019 (HashSet: a single table pointer)
class ResourceNodeHashSet
{
public:
    ResourceNodeHashSet() : pTable(0) {}

    void* pTable;
};

// src: PC_PDB_2019 (Scaleform::GFx::ResourceWeakLib)
class __declspec(novtable) ResourceWeakLib : public ResourceLibBase
{
public:
    ResourceWeakLib(ResourceLib* pstrongLib) throw();

    ResourceLib* pStrongLib;            // 10
    Lock ResourceLock;                  // 18
    ResourceNodeHashSet Resources;      // 40
    Ptr<MemoryHeap> pImageHeap;         // 48
};

ResourceWeakLib::ResourceWeakLib(ResourceLib* pstrongLib) throw()
    : ResourceLibBase(Scaleform_GFx_ResourceWeakLib_vftable)
{
    pStrongLib = pstrongLib;

    unsigned flags = (pstrongLib && pstrongLib->IsDebugHeap()) ? MemoryHeap::Heap_UserDebug : 0;
    MemoryHeap::HeapDesc desc(flags | MemoryHeap::Heap_FixedGranularity, 64, 4096);
    desc.HeapId = HeapId_Images;
    pImageHeap = *Scaleform_Memory_pGlobalHeap->CreateHeap(str_ResourceLib_Images, desc);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_ctor

// @f4 0x142127380  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_Resource {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor_Resource(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_Resource

// @f4 0x1421273e0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_ResourceWeakLib {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class Memory
{
public:
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class C, int Id>
struct AllocatorGH {};

template <class C, class H>
struct HashsetCachedEntry
{
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    void Clear() { NextInChain = (int64_t)-2; }

    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

namespace GFx {
class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        struct HashOp {};
        void* pLib;
        void* pResource;
    };
};
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;    // 0x00
        uint64_t SizeMask;      // 0x08
    };

    Entry& E(uint64_t index) const { return *(Entry*)((char*)pTable + sizeof(TableType) + index * sizeof(Entry)); }

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    ~HashSet();
};

typedef GFx::ResourceWeakLib::ResourceNode Node;
typedef GFx::ResourceWeakLib::ResourceNode::HashOp NodeHash;

// src: PC_PDB_2019 0x1421273e0
template <>
HashSet<Node, NodeHash, NodeHash, AllocatorGH<Node, 2>, HashsetCachedEntry<Node, NodeHash> >::~HashSet()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            HashsetCachedEntry<Node, NodeHash>* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        Memory::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSet_dtor_ResourceWeakLib

// @f4 0x142127440  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_Resource {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_Resource(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_Resource

// @f4 0x1421274a0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ResourceWeakLib {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace ResourceWeakLib
{
struct ResourceNode
{
    struct HashOp;

    void* m_links[2];
};
}
}

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp ResourceHashOp;
typedef HashsetCachedEntry<ResourceNode, ResourceHashOp> ResourceEntry;

// src: PC_PDB_2019 0x1421274a0
template <>
HashSetBase<ResourceNode, ResourceHashOp, ResourceHashOp,
             AllocatorGH<ResourceNode, 2>, ResourceEntry>::~HashSetBase()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ResourceNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ResourceWeakLib

// @f4 0x142127500  Scaleform/kernel/sf_hash.h:1059
namespace ns_Scaleform_HashSetUncached_dtor {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetUncached_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetUncached_dtor

// @f4 0x1421275e0
namespace ns_Scaleform_GFx_ResourceFileInfo_dtor {
struct RefCountedBlock
{
    uint64_t unk00;
    long refCount;
};

struct ResourceFileInfo
{
    uint8_t unk00[0x20];
    uintptr_t block;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountNTSImplCore_dtor(ResourceFileInfo* owner);

void Scaleform_GFx_ResourceFileInfo_dtor(ResourceFileInfo* owner)
{
    RefCountedBlock* block = (RefCountedBlock*)(owner->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
    Scaleform_RefCountNTSImplCore_dtor(owner);
}
}   // namespace ns_Scaleform_GFx_ResourceFileInfo_dtor

// @f4 0x142127620  Scaleform/gfx/GFx_Resource.cpp:82
namespace ns_Scaleform_GFx_ResourceLib_dtor {
struct Object;

class MemoryHeap
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object* Scaleform_Memory_pGlobalHeap;

struct TableEntry
{
    int64_t key;
    uint64_t unk08;
};

struct Table
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry entries[1];
};

struct TableRef
{
    Table* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry* entries = table->entries;
                if (entries[index].key != -2)
                    entries[index].key = -2;
            }
            if (table)
                ((MemoryHeap*)(*&Scaleform_Memory_pGlobalHeap))->unk60(table);
            table = 0;
        }
    }
};

struct ResourceLib
{
    const void* vtable;
    uint64_t unk08;
    void* member10;
    TableRef tableRef;
};

extern const char Scaleform_GFx_ResourceLib_vftable;

void Scaleform_GFx_ResourceWeakLib_UnpinAll(void* member);
void Scaleform_RefCountImpl_Release(void* member);
void Scaleform_RefCountImplCore_dtor(void* object);

void Scaleform_GFx_ResourceLib_dtor(ResourceLib* object)
{
    object->vtable = &Scaleform_GFx_ResourceLib_vftable;

    if (object->member10)
    {
        Scaleform_GFx_ResourceWeakLib_UnpinAll(object->member10);
        Scaleform_RefCountImpl_Release(object->member10);
    }

    object->tableRef.Clear();

    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_GFx_ResourceLib_dtor

// @f4 0x1421276c0  Scaleform/gfx/GFx_Resource.cpp:101
namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_dtor {
// Scaleform::GFx::ResourceLib::ResourceSlot's virtual table (it has no name in the shared symbol map)
extern const void* const Scaleform_GFx_ResourceLib_ResourceSlot_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // Scaleform's typed atomic operations (SF_Atomic.h): the raw 4-byte operation behind them
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;

        static T ExchangeAdd_NoSync(volatile T* p, T val)
        {
            return _InterlockedExchangeAdd(p, val);
        }
    };

    template <int Size>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
    {
    };

    // Q14: the value goes to the raw type and back through a union, as the SDK does it; this spelling of the
    // string data's reference drop is what gives the game's choice of the saved registers
    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(C)> Ops;
        typedef typename Ops::T T;
        typedef volatile T* PT;

        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    // Stand-in for Scaleform::MemoryHeap: only the free slot (0x60) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    // Q14: the virtual table pointer is a plain first member, so that ResourceSlot's destructor below can store the
    // table itself; the destructor of the base is called by its address (no name in the shared symbol map)
    class RefCountImplCore
    {
    public:
        void Scaleform_RefCountImplCore_dtor();

        const void* const* vfptr;
        volatile int RefCount;
    };

    class RefCountVImpl
    {
    public:
        // RefCountVImpl::Release (called by its address: no name in the shared symbol map)
        void Scaleform_RefCountImpl_Release();

        const void* const* vfptr;
        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            void Unlock() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    class String
    {
    public:
        // Q14: the reference count drops through the typed atomic helper; the result tells whether it reached zero
        struct DataDesc
        {
            bool Release()
            {
                return AtomicOps<unsigned long>::ExchangeAdd_NoSync(&RefCount, (unsigned long)-1) - 1 == 0;
            }

            UPInt Size;
            volatile unsigned long RefCount;
        };

        // The two low bits of the data pointer carry the heap type
        DataDesc* GetData() const { return (DataDesc*)(pData & ~(UPInt)3); }

        UPInt pData;
    };

    // Stand-in for Scaleform::Event: only its destructor is reached here (called by its address)
    class Event
    {
    public:
        void Scaleform_Event_dtor();
    };

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetCachedEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        template <class K>
        void RemoveAlt(const K& key);

        void* pTable;
    };

    namespace GFx
    {
        class Resource;

        // Stand-in for the library base of a resource: only the release notification (slot 1) is reached here
        class ResourceLibBase
        {
        public:
            virtual void vf00();
            virtual void RemoveResourceOnRelease(Resource* pres);
        };

        class Resource
        {
        public:
            virtual ~Resource();

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    if (pLib)
                    {
                        pLib->RemoveResourceOnRelease(this);
                        pLib = 0;
                    }
                    delete this;
                }
            }

            volatile long RefCount;
            ResourceLibBase* pLib;
        };

        class ResourceKey
        {
        public:
            typedef void* KeyHandle;

            // Stand-in for the key's interface: only the handle release (slot 2) is reached here
            class KeyInterface
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void Release(KeyHandle hdata);
            };

            KeyInterface* pKeyInterface;
            KeyHandle hKeyData;
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        public:
            struct ResourceNode
            {
                struct HashOp
                {
                };
            };

            void* pStrongLib;
            Lock ResourceLock;
            HashSetBase<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
        };

        class ResourceLib
        {
        public:
            enum ResolveState
            {
                RS_Unbound,
                RS_Waiting,
                RS_Available,
                RS_Error
            };

            class ResourceSlot : public RefCountImplCore
            {
            public:
                ~ResourceSlot();

                Ptr<ResourceWeakLib> pLib;
                volatile ResolveState State;
                Resource* volatile pResource;
                ResourceKey Key;
                String ErrorMessage;
                Event ResolveComplete;
            };
        };

        // src: PC_PDB_2019 0x1421276c0
        // Drops the slot's resource or its table entry under the library's lock, then destroys the members in
        // reverse order (event, error message, key, library pointer) and the base.
        ResourceLib::ResourceSlot::~ResourceSlot()
        {
            // Q14: a virtual destructor begins by storing its own virtual table; the table has no name in the
            // shared symbol map, so the destructor is declared without the compiler's own store and writes it itself
            vfptr = Scaleform_GFx_ResourceLib_ResourceSlot_vftable;

            {
                Lock::Locker lock(&pLib->ResourceLock);

                if (State == RS_Unbound)
                {
                    pLib->Resources.RemoveAlt(Key);
                }
                else if (pResource)
                {
                    pResource->Release();
                }

                lock.Unlock();
            }

            ResolveComplete.Scaleform_Event_dtor();

            String::DataDesc* pdesc = ErrorMessage.GetData();
            if (pdesc->Release())
                Scaleform_Memory_pGlobalHeap->Free(pdesc);

            if (Key.pKeyInterface)
                Key.pKeyInterface->Release(Key.hKeyData);

            if (pLib.pObject)
                pLib.pObject->Scaleform_RefCountImpl_Release();

            RefCountImplCore::Scaleform_RefCountImplCore_dtor();
        }
    }
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_dtor

// @f4 0x142127940  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_MemoryHeap_operator_assign {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
};

struct Holder {
    MemoryHeap* ptr;
};

Holder* Scaleform_Ptr_Scaleform_MemoryHeap_operator_assign(Holder* holder, MemoryHeap* src)
{
    MemoryHeap* current = holder->ptr;
    if (current)
        current->unk40();
    holder->ptr = src;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_MemoryHeap_operator_assign

// @f4 0x142127980  Scaleform/gfx/GFx_Resource.cpp:544
namespace ns_Scaleform_GFx_ResourceKey_operator_assign {
struct Object;
struct KeyInterface;
struct Object3;
struct Object4;

struct Object
{
    KeyInterface* m0; // +0x0
    void* m8; // +0x8
};

struct KeyInterface
{
    virtual void vf0();
    virtual void AddRef(void*);
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(void*);
};


void* Scaleform_GFx_ResourceKey_operator_assign(Object3* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        src->m0->AddRef(src->m8);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->Release(apArg1->m8);
    }
    apArg1->m0 = (Object4*)src->m0;
    apArg1->m8 = src->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_operator_assign

// @f4 0x142127aa0  Scaleform/gfx/GFx_Resource.h:825
namespace ns_Scaleform_GFx_ResourceWeakLib_ResourceNode_operator_eq {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct KeyInterface;
struct Object6;
struct Object7;

struct Object
{
    int m0;
    uint8_t pad4[0x4];
    Object2* m8;
};

struct Object2
{
    virtual void vf0();
    virtual Object3* GetKey(void*);
    uint8_t pad8[0x20];
    Object7* m28;
    void* m30;
};

struct Object3
{
    KeyInterface* m0;
    void* m8;
};

struct Object4
{
    void* m0;
};

struct KeyInterface
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetKeyType();
    virtual void GetHashCode();
    virtual bool KeyEquals(void*, void*);
};

struct Object6
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(void*);
};

struct Object7
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetKeyType();
    virtual void GetHashCode();
    virtual bool KeyEquals(void*, void*);
};

struct StackObj20
{
    Object6* m0;
    void* m8;
};

bool Scaleform_GFx_ResourceWeakLib_ResourceNode_operator_eq(Object* node, Object4* k)
{
    if (node->m0 == 0)
    {
        StackObj20 tmp;
        Object3* r = node->m8->GetKey(&tmp);
        bool result;
        if (r->m0 != 0 && k->m0 != 0)
            result = r->m0->KeyEquals(r->m8, k);
        else
            result = false;
        if (tmp.m0 != 0)
            tmp.m0->Release(tmp.m8);
        return result;
    }
    else
    {
        Object7* res = node->m8->m28;
        if (res != 0 && k->m0 != 0)
            return res->KeyEquals(node->m8->m30, k);
        return false;
    }
}
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_ResourceNode_operator_eq

// @f4 0x142127ea0
namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_scalar_deleting_dtor {
struct Object;
struct Resource;
struct ResourceLibBase;

struct Object
{
    Resource* m0; // +0x0
};

struct Resource
{
    virtual void vf0(int);
    int m8; // +0x8
    uint8_t padc[0x4];
    ResourceLibBase* m10; // +0x10
};

struct ResourceLibBase
{
    virtual void vf0();
    virtual void RemoveResourceOnRelease(void*);
};


void operator_delete_BGSAIWorldLocation(Object*);

Object* Scaleform_Ptr_Scaleform_GFx_Resource_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Resource* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            if (value->m10 != 0)
            {
                value->m10->RemoveResourceOnRelease(value);
                value->m10 = 0;
            }
            value->vf0(1);
        }
        value2 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_scalar_deleting_dtor

// @f4 0x142127f10
namespace ns_Scaleform_RefCountBase_Scaleform_GFx_ResourceLib_2_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_GFx_ResourceLib_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_GFx_ResourceLib_2_scalar_deleting_dtor

// @f4 0x142127f50
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ResourceLibBase {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_ResourceLibBase(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ResourceLibBase

// @f4 0x142127f90
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ResourceLib {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_ResourceLib(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ResourceLib

// @f4 0x142127fd0
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ResourceFileInfo {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ResourceFileInfo(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ResourceFileInfo

// @f4 0x142128010
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_2 {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountNTSImpl_2

// @f4 0x142128050
namespace ns_Scaleform_GFx_ResourceFileInfo_scalar_deleting_dtor {
struct Object;
struct Owner;

struct MemoryHeap
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* block);
};

extern Object* Scaleform_Memory_pGlobalHeap;

struct ResourceFileInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pExporterInfo;
    uint64_t FileName;
};
void Scaleform_RefCountNTSImplCore_dtor(Owner*);

ResourceFileInfo* Scaleform_GFx_ResourceFileInfo_scalar_deleting_dtor(ResourceFileInfo* object, int flags)
{
    uint32_t* refCount = (uint32_t*)(object->FileName & ~(uint64_t)3);
    if (_InterlockedDecrement((long*)(refCount + 2)) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(refCount);

    Scaleform_RefCountNTSImplCore_dtor(reinterpret_cast<Owner*>(object));

    if (flags & 1)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_ResourceFileInfo_scalar_deleting_dtor

// @f4 0x1421280b0
namespace ns_Scaleform_GFx_ResourceLib_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ResourceLib_dtor(void*, int);

void* Scaleform_GFx_ResourceLib_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_ResourceLib_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceLib_scalar_deleting_dtor

// @f4 0x1421280f0
namespace ns_Scaleform_GFx_ResourceLibBase_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_GFx_ResourceLibBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceLibBase_scalar_deleting_dtor

// @f4 0x142128130
namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ResourceLib_ResourceSlot_dtor(void*, int);

void* Scaleform_GFx_ResourceLib_ResourceSlot_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_ResourceLib_ResourceSlot_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_scalar_deleting_dtor

// @f4 0x142128170
namespace ns_Scaleform_GFx_ResourceWeakLib_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ResourceWeakLib_dtor(void*, int);

void* Scaleform_GFx_ResourceWeakLib_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_ResourceWeakLib_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_scalar_deleting_dtor

// @f4 0x1421281b0  Scaleform/gfx/GFx_Resource.cpp:30

int Scaleform_GFx_Resource_AddRef(RefCounted* object)
{
    return _InterlockedIncrement(&object->refCount) - 1;
}

// @f4 0x1421281c0  Scaleform/gfx/GFx_Resource.cpp:56
namespace ns_Scaleform_GFx_Resource_AddRef_NotZero {
// src: PC_PDB_2019 0x1421281c0

namespace Scaleform
{
template <class Item>
class AtomicInt
{
public:
    volatile Item Value;
};

namespace GFx
{
class ResourceLibBase;

// A GFx resource: the reference count and the library that owns it.
class Resource
{
public:
    virtual void V0();
    virtual void V1();

    AtomicInt<long> RefCount;   // +0x08
    ResourceLibBase* pLib;      // +0x10

    bool AddRef_NotZero();
};
}
}

bool Scaleform::GFx::Resource::AddRef_NotZero()
{
    for (;;)
    {
        long oldValue = RefCount.Value;
        if (oldValue == 0)
            return false;
        if (_InterlockedCompareExchange(&RefCount.Value, oldValue + 1, oldValue) == oldValue)
            return true;
    }
}
}   // namespace ns_Scaleform_GFx_Resource_AddRef_NotZero

// @f4 0x1421281f0  Scaleform/kernel/sf_hash.h:637
namespace ns_Scaleform_HashSetBase_Begin_Resource {
// src: reasoned
struct Entry { int64_t NextInChain; int64_t data; };
struct Table { int64_t EntryCount; int64_t SizeMask; };
struct Iterator { void* pHash; int64_t Index; };
struct HashSet { Table* pTable; Iterator Scaleform_HashSetBase_Begin_Resource(); };
Iterator HashSet::Scaleform_HashSetBase_Begin_Resource()
{
    Iterator it;
    HashSet* self = this;
    int64_t i = 0;
    Table* t = self->pTable;
    if (!t) {
        it.pHash = 0;
        it.Index = i;
        return it;
    }
    int64_t mask = t->SizeMask;
    Entry* e = reinterpret_cast<Entry*>(t + 1);
    do {
        if (e->NextInChain != -2)
            break;
        i++;
        e++;
    } while ((uint64_t)i <= (uint64_t)mask);
    it.pHash = self;
    it.Index = i;
    return it;
}
}   // namespace ns_Scaleform_HashSetBase_Begin_Resource

// @f4 0x142128230  Scaleform/kernel/sf_hash.h:637
namespace ns_Scaleform_HashSetBase_Begin_ResourceWeakLib {
// src: reasoned
struct Entry { int64_t NextInChain; int64_t data[3]; };
struct Table { int64_t EntryCount; int64_t SizeMask; };
struct Iterator { void* pHash; int64_t Index; };
struct HashSet { Table* pTable; Iterator Scaleform_HashSetBase_Begin_ResourceWeakLib(); };
Iterator HashSet::Scaleform_HashSetBase_Begin_ResourceWeakLib()
{
    Iterator it;
    HashSet* self = this;
    int64_t i = 0;
    Table* t = self->pTable;
    if (!t) {
        it.pHash = 0;
        it.Index = i;
        return it;
    }
    int64_t mask = t->SizeMask;
    Entry* e = reinterpret_cast<Entry*>(t + 1);
    do {
        if (e->NextInChain != -2)
            break;
        i++;
        e++;
    } while ((uint64_t)i <= (uint64_t)mask);
    it.pHash = self;
    it.Index = i;
    return it;
}
}   // namespace ns_Scaleform_HashSetBase_Begin_ResourceWeakLib

// @f4 0x142128270  Scaleform/gfx/GFx_Resource.cpp:313
namespace ns_Scaleform_GFx_ResourceWeakLib_BindResourceKey {
struct WL { CRITICAL_SECTION* p; };

struct Pending { uint32_t state; uint32_t unk04; void* object; };
struct SharedObject { uint64_t unk00; long refCount; };
struct Entry { uint32_t state; uint32_t unk04; SharedObject* object; uint64_t unk10; uint64_t unk18; };
struct Table { uint64_t unk00; uint64_t mask; uint64_t unk10; uint64_t unk18; Entry entries[1]; };
struct KeyInterface { virtual uint64_t unk00()=0; virtual uint64_t AddRef()=0; virtual uint64_t Release()=0; virtual uint64_t GetKeyType()=0; virtual uint64_t computeHash(void* value)=0; };
struct ResourceKey { KeyInterface* object; void* value; };
struct BindHandle { uint32_t code; uint32_t unk04; void* object; };
struct MemoryHeap { virtual void unk00()=0; virtual void unk08()=0; virtual void unk10()=0; virtual void unk18()=0; virtual void unk20()=0; virtual void unk28()=0; virtual void unk30()=0; virtual void unk38()=0; virtual void unk40()=0; virtual void unk48()=0; virtual void* allocate(uint32_t size, uint32_t flags)=0; };
    struct ResourceWeakLib { uint64_t unk00; uint64_t unk08; uint64_t unk10; CRITICAL_SECTION section; Table* table;
    int BindResourceKey(BindHandle* out, ResourceKey* key);
};
struct WorkItem { void* unk00; };

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
int64_t Scaleform_HashSetBase_findIndexCore_ResourceWeakLib(Table** table, ResourceKey* key, uint64_t mask);
void Scaleform_HashSetBase_RemoveAlt_ResourceWeakLib(Table** table, ResourceKey* key);
SharedObject* Scaleform_GFx_ResourceLib_ResourceSlot_ctor(void* memory, ResourceWeakLib* cache, ResourceKey* key);
void* Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(WorkItem* work, Pending* pending);
void Scaleform_HashSetBase_add_ResourceWeakLib(Table** table, Table** tableAgain, Pending* pending, void* item);
void Scaleform_RefCountImpl_AddRef(SharedObject* object);

int ResourceWeakLib::BindResourceKey(BindHandle* phandle, ResourceKey* k)
{
    WL _sec = { &section };
    EnterCriticalSection(_sec.p);
    Table** _res = &table;
    int status;
    if (*_res != 0)
    {
        uint64_t hash = (uint64_t)(uintptr_t)k->object;
        if (hash != 0) hash = ((KeyInterface*)(uintptr_t)hash)->computeHash(k->value);
        int64_t index = Scaleform_HashSetBase_findIndexCore_ResourceWeakLib(_res, k, hash & (*_res)->mask);
        if (index >= 0)
        {
            Entry* entry = &(*_res)->entries[index];
            if (entry != 0)
            {
                if (entry->state == 0)
                {
                    SharedObject* object = entry->object;
                    long refs = object->refCount;
                    while (refs != 0)
                    {
                        if (_InterlockedCompareExchange(&object->refCount, refs + 1, refs) == refs)
                        {
                            phandle->object = entry->object;
                            status = 1;
                            phandle->code = status;
                            goto finish;
                        }
                        refs = object->refCount;
                    }
                    Scaleform_HashSetBase_RemoveAlt_ResourceWeakLib(_res, k);
                }
                else
                {
                    SharedObject* object = entry->object;
                    phandle->code = 2;
                    phandle->object = object;
                    Scaleform_RefCountImpl_AddRef(object);
                    status = phandle->code;
                    goto finish;
                }
            }
        }
    }

    void* memory = Scaleform_Memory_pGlobalHeap->allocate(0x98, 0);
    if (memory != 0)
    {
        SharedObject* created = Scaleform_GFx_ResourceLib_ResourceSlot_ctor(memory, this, k);
        if (created != 0)
        {
            Pending n;
            WorkItem work;
            status = 1;
            n.state = status;
            n.object = created;
            void* item = Scaleform_GFx_ResourceWeakLib_ResourceNode_HashOp_operator_call(&work, &n);
            Scaleform_HashSetBase_add_ResourceWeakLib(_res, _res, &n, item);
            status = 3;
            phandle->object = created;
            phandle->code = status;
            goto finish;
        }
    }
    status = 4;

finish:
    LeaveCriticalSection(_sec.p);
    return status;
}
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_BindResourceKey

// @f4 0x1421284e0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_Resource {
struct Entry
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Entry entries[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear_Resource(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->entries[i].unknown000 != -2)
                object->buffer->entries[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_Resource

// @f4 0x142128540  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ResourceWeakLib {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace ResourceWeakLib
{
struct ResourceNode
{
    struct HashOp;

    void* m_links[2];
};
}
}

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef Scaleform::GFx::ResourceWeakLib::ResourceNode ResourceNode;
typedef ResourceNode::HashOp ResourceHashOp;
typedef HashsetCachedEntry<ResourceNode, ResourceHashOp> ResourceEntry;

// src: PC_PDB_2019 0x142128540
template <>
void HashSetBase<ResourceNode, ResourceHashOp, ResourceHashOp,
                 AllocatorGH<ResourceNode, 2>, ResourceEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ResourceNode, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_Clear_ResourceWeakLib

// @f4 0x142128600  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_Ptr_Scaleform_GFx_Resource_Destruct {
namespace Scaleform {

namespace GFx {

    class Resource;

    class ResourceWeakLib {
    public:
        virtual ~ResourceWeakLib();
        virtual void RemoveResource(Resource* pres);
    };

    class Resource {
    public:
        virtual ~Resource();

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0) {
                if (pLib) {
                    pLib->RemoveResource(this);
                    pLib = 0;
                }
                delete this;
            }
        }

        long RefCount;
        ResourceWeakLib* pLib;
    };

}  // namespace GFx

template <class C>
class Ptr {
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov {
    static void Destruct(T* p);
};

// src: PC_PDB_2019 0x142128600
template <>
void ConstructorMov<Ptr<GFx::Resource> >::Destruct(Ptr<GFx::Resource>* p)
{
    p->~Ptr();
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Ptr_Scaleform_GFx_Resource_Destruct

// @f4 0x142128650  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_Resource {
// src: PC_PDB_2019 0x142128650
// Scaleform ConstructorMov<Ptr<GFx::Resource>>::DestructArray: drops count resource references, last first; a resource
// whose count reaches zero is removed from its library and deleted.

namespace Scaleform
{
namespace GFx
{
class Resource;

class ResourceLib
{
public:
    virtual void v00();
    virtual void RemoveResource(Resource* pres);
};

class Resource
{
public:
    virtual ~Resource();

    void Release()
    {
        if (_InterlockedDecrement(&RefCount) == 0)
        {
            if (pLib)
            {
                pLib->RemoveResource(this);
                pLib = 0;
            }
            delete this;
        }
    }

    volatile long RefCount;
    ResourceLib* pLib;
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<Ptr<GFx::Resource>>::DestructArray(Ptr<GFx::Resource>* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Ptr();
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Resource

// @f4 0x142128860  Scaleform/gfx/GFx_Resource.cpp:141
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

uint64_t Scaleform_GFx_ResourceLib_ResourceSlot_GetError(UnkObject* obj)
{
    return (obj->unk38 & ~(uint64_t)3) + 0xc;
}

// @f4 0x142128870  Scaleform/gfx/GFx_Resource.cpp:515
extern uint64_t Scaleform_String_BernsteinHashFunction(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_ResourceFileInfo_GetHashCode(int64_t self)
{
  uint64_t bernsteinHashFunction;
  uint64_t *value2;

  value2 = (uint64_t *)(*(uint64_t *)(self + 0x20) & 0xfffffffffffffffc);
  bernsteinHashFunction = Scaleform_String_BernsteinHashFunction((uint64_t)((int64_t)value2 + 0xc), (uint64_t)(*value2 & 0x7fffffffffffffff), (uint64_t)(0x1505));
  return bernsteinHashFunction ^ (int64_t)*(int *)(self + 0x10);
}

// @f4 0x142128bd0  Scaleform/gfx/GFx_Resource.cpp:394
namespace ns_Scaleform_GFx_ResourceWeakLib_IsPinned {
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
class Mutex
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
    CRITICAL_SECTION cs;
};
class Lock : public Mutex
{
};
template <class C, int SID> struct AllocatorGH {};
template <class C, class HashF>
class HashsetEntry
{
public:
    SPInt NextInChain;
    C Value;
};
// src: Scaleform GFx SDK (Kernel/SF_Hash.h)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    template <class K> C* Get(const K& key)
    {
        TableType* table = pTable;
        SPInt index = findIndex(key);
        if (index >= 0)
            return &((Entry*)(table + 1))[index].Value;
        return 0;
    }
private:
    // findIndexCore only reads the table and the key
    template <class K> __declspec(noalias) SPInt findIndexCore(const K& key, UPInt hashValue) const throw();
    template <class K> SPInt findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        UPInt hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }
    TableType* pTable;
};
namespace GFx {
class ResourceLibBase;
class Resource;
// src: Scaleform GFx SDK (GFx/GFx_Resource.h)
class ResourceLib
{
public:
    struct ResourcePtrHashFunc
    {
        UPInt operator()(const Resource* ptr) const { return (((UPInt)ptr) >> 6) ^ (UPInt)ptr; }
    };
    typedef HashSetBase<Resource*, ResourcePtrHashFunc, ResourcePtrHashFunc, AllocatorGH<Resource*, 2>,
                        HashsetEntry<Resource*, ResourcePtrHashFunc> > PinSetType;
    void* vtable;
    volatile long RefCount;
    void* pWeakLib;
    PinSetType PinSet;   // 18
};
// src: PC_PDB_2019 0x142128bd0 (Scaleform/GFx/GFx_Resource.cpp)
class ResourceWeakLib
{
public:
    bool IsPinned(Resource* pres);
    void* vtable;
    volatile long RefCount;
    ResourceLib* pStrongLib;   // 10
    Lock ResourceLock;         // 18
};
// src: PC_PDB_2019 0x142128bd0
bool ResourceWeakLib::IsPinned(Resource* pres)
{
    Lock::Locker lock(&ResourceLock);
    if (pStrongLib && pStrongLib->PinSet.Get(pres))
        return true;
    return false;
}
}
}
}   // namespace ns_Scaleform_GFx_ResourceWeakLib_IsPinned

// @f4 0x142128c60  Scaleform/gfx/GFx_Resource.cpp:147
namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_IsResolved {
// src: PC_PDB_2019 0x142128c60
namespace Scaleform
{
namespace GFx
{

class ResourceWeakLib;

// Owner lock guarding a slot's state; the critical section sits at +0x18 of the weak library.
class SlotLock
{
public:
    class Locker
    {
    public:
        explicit Locker(SlotLock* pLock) : m_pLock(pLock)
        {
            EnterCriticalSection(&m_pLock->m_CriticalSection);
        }
        ~Locker()
        {
            LeaveCriticalSection(&m_pLock->m_CriticalSection);
        }

    private:
        SlotLock* m_pLock;
    };

    CRITICAL_SECTION m_CriticalSection;      // 0x00
};

class ResourceWeakLib
{
public:
    uint8_t unk00[0x18];
    SlotLock OwnerLock;                      // 0x18
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        enum ResolveState
        {
            Resolved_Unresolved = 0,
            Resolved_Resolving,
            Resolved_Resolved
        };

        bool IsResolved() const;

        uint8_t unk00[0x10];
        ResourceWeakLib* pLib;               // 0x10
        volatile ResolveState State;         // 0x18
    };
};

} // namespace GFx
} // namespace Scaleform

bool Scaleform::GFx::ResourceLib::ResourceSlot::IsResolved() const
{
    SlotLock::Locker locker(&pLib->OwnerLock);
    return State != Resolved_Unresolved;
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_IsResolved

// @f4 0x142128d60  Scaleform/kernel/sf_array.h:503
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Resource(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Resource(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Resource((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 8);
_InterlockedExchangeAdd((long *)(value1), 1);
    }
    *value2 = *val;
  }
  return;
}

// @f4 0x142128dc0  Scaleform/kernel/sf_array.h:242
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Resource(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_Resource(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Resource((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 8);
_InterlockedExchangeAdd((long *)(value1), 1);
    }
    *value2 = *val;
  }
  return;
}

// @f4 0x142128e20  Scaleform/gfx/GFx_Resource.cpp:37
namespace ns_Scaleform_GFx_Resource_Release {
struct Resource
{
    virtual void unk00(int flags);
    virtual void unk08(Resource* self);

    long refCount;
    uint32_t unk0c;
    Resource* linked;
    void Release();
};

void Resource::Release()
{
    if (_InterlockedDecrement(&refCount) == 0)
    {
        Resource* linked = this->linked;
        if (linked)
        {
            linked->unk08(this);
            this->linked = 0;
        }
        unk00(1);
    }
}
}   // namespace ns_Scaleform_GFx_Resource_Release

// @f4 0x142128f80  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Resource {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class Resource;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142128f80
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::Resource>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::Resource>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::Resource>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::Resource>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::Resource>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::Resource>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Resource

// @f4 0x142129020  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Resource {
namespace Scaleform {

template<class T, int N> struct AllocatorGH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { class Resource; }

template<class T> class Ptr { public: T* pObject; };

template<class T> struct ConstructorMov
{
    static void DestructArray(T* p, size_t count);
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x142129020
template<>
void ArrayDataBase<Ptr<GFx::Resource>, AllocatorGH<Ptr<GFx::Resource>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        ConstructorMov<Ptr<GFx::Resource> >::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Resource

// @f4 0x1421293e0  Scaleform/gfx/GFx_Resource.cpp:207
namespace ns_Scaleform_GFx_ResourceLib_BindHandle_WaitForResolve {
void Scaleform_Event_Wait(void*, int);
extern "C" void Scaleform_RefCountImpl_Release(void* slot);

namespace Scaleform
{
namespace GFx
{
struct Resource
{
    uint8_t pad0[0x8];
    long RefCount;

    void AddRef()
    {
        _InterlockedExchangeAdd(&RefCount, 1);
    }
};

struct ResourceSlot
{
    uint8_t pad0[0x8];
    long RefCount;
    uint8_t pad1[0x14];
    Resource* volatile pResource;
    uint8_t pad2[0x18];
    uint8_t Event[0x10];
};

namespace ResourceLib
{
class BindHandle
{
public:
    Resource* WaitForResolve();

private:
    int State;
    union
    {
        Resource* volatile pResource;
        ResourceSlot* volatile pSlot;
    };
};

Resource* BindHandle::WaitForResolve()
{
    if (State == 1)
    {
        pResource->AddRef();
        return pResource;
    }
    if (State == 4)
        return 0;

    ResourceSlot* slot = pSlot;
    Scaleform_Event_Wait(&slot->Event, -1);

    if (slot->pResource)
        slot->pResource->AddRef();

    Resource* resolved = slot->pResource;
    if (resolved)
    {
        State = 1;
        pResource = resolved;
        resolved->AddRef();
        Scaleform_RefCountImpl_Release(slot);
        return resolved;
    }

    State = 4;
    return 0;
}
}
}
}
}   // namespace ns_Scaleform_GFx_ResourceLib_BindHandle_WaitForResolve

// @f4 0x142129490  Scaleform/gfx/GFx_Resource.cpp:115
namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_WaitForResolve {
namespace Scaleform {
class Event { public: bool Wait(unsigned delay); };
namespace GFx {
class Resource {
public:
    virtual ~Resource();
    void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
    volatile long RefCount;   // 08
};
class ResourceLib {
public:
    class ResourceSlot {
    public:
        Resource* WaitForResolve();
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        Resource* volatile pResource;   // 20
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        Event ResolveComplete; // 40
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x142129490
Resource* ResourceLib::ResourceSlot::WaitForResolve() {
    ResolveComplete.Wait(0xffffffff);
    if (pResource)
        pResource->AddRef();
    return pResource;
}
}   // namespace ns_Scaleform_GFx_ResourceLib_ResourceSlot_WaitForResolve

// @f4 0x1421294d0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_Resource {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx {
class Resource {};
class ResourceLib {
public:
    struct ResourcePtrHashFunc {
        __forceinline uint64_t operator()(Resource* const& p) const {
            uint64_t v = reinterpret_cast<uint64_t>(p);
            return (v >> 6) ^ v;
        }
    };
};
}

typedef GFx::Resource* ValT;
typedef GFx::ResourceLib::ResourcePtrHashFunc HashT;
typedef HashsetEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421294d0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Resource

// @f4 0x142129600  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ResourceWeakLib {
namespace Scaleform {

// src: reasoned name (Scaleform Kernel AllocInfo; release build keeps only the stat id)
struct AllocInfo
{
    unsigned StatId;

    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

// src: PC_PDB_2019 vtable order of Scaleform::MemoryHeap (the two Alloc overloads are laid out in reverse)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, void* psysAlloc);
    virtual void DestroyArena(uint64_t arena);
    virtual bool ArenaIsEmpty(uint64_t arena);
    virtual MemoryHeap* CreateHeap(const char* pname, const void* pdesc);
    virtual void SetLimitHandler(void* phandler);
    virtual void SetLimit(uint64_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, uint64_t newSize);
    virtual void Free(void* ptr);
};

namespace Alg {
unsigned char UpperBit(uint64_t val);
}

template <class T, class HashF>
class HashsetCachedEntry
{
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, int SID>
struct AllocatorGH
{
};

namespace GFx {

class Resource;

namespace ResourceLib {
class ResourceSlot;
}

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        enum NodeType
        {
            Node_Resource = 0,
            Node_Resolver = 1
        };

        struct HashOp
        {
            uint64_t operator()(const ResourceNode& node) const;
        };

        NodeType Type;
        union
        {
            ResourceLib::ResourceSlot* pResolver;
            Resource* pResource;
        };
    };
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;   // Q14: no default constructor here; setRawCapacity stores pTable = 0 itself, where the game does


    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key)
    {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef GFx::ResourceWeakLib::ResourceNode ValT;
typedef GFx::ResourceWeakLib::ResourceNode::HashOp HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x142129600
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    TargetHashSet newHash;
    {   // Q14: AllocInfo scope opened at the top so its slot is zeroed first and reused after the allocation, as in the game
    AllocInfo info;
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    newHash.pTable = 0;
    info.StatId = 2;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    }
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ResourceWeakLib
