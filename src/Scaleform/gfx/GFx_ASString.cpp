// Functions of Scaleform/gfx/GFx_ASString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "shared/AllocInfo.h"

// @f4 0x1421aadb0  Scaleform/kernel/sf_hash.h:392
namespace ns_Scaleform_HashSetBase_GetAlt_ASStringKey {
// src: PC_PDB_2019 0x1421aadb0
// Scaleform HashSetBase<ASStringNode*>::GetAlt<ASStringKey>: looks a string key up by its precomputed hash; when found,
// optionally stores the node and returns true, otherwise returns false.

namespace Scaleform
{
namespace GFx
{
struct ASStringNode;

struct ASStringKey
{
    const char* pStr;
    unsigned __int64 HashValue;
    unsigned __int64 Length;
};

template <class T>
class ASStringNodeHashFunc
{
public:
    unsigned __int64 operator()(const ASStringKey& key) const { return key.HashValue; }
};
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
class HashsetEntry
{
public:
    __int64 NextInChain;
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

    template <class K>
    bool GetAlt(const K& key, C* pval) const;

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef GFx::ASStringNodeHashFunc<GFx::ASStringNode*> NodeHashFunc;
typedef HashSetBase<GFx::ASStringNode*, NodeHashFunc, NodeHashFunc, AllocatorLH<GFx::ASStringNode*, 324>,
                    HashsetEntry<GFx::ASStringNode*, NodeHashFunc> >
    StringNodeSetBase;

template <>
template <>
bool StringNodeSetBase::GetAlt<GFx::ASStringKey>(const GFx::ASStringKey& key, GFx::ASStringNode** pval) const
{
    __int64 index = findIndexAlt(key);
    if (index >= 0)
    {
        if (pval)
            *pval = E(index).Value;
        return true;
    }
    return false;
}
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ASStringKey

// @f4 0x1421aae20  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_ASStringNode {
// src: PC_PDB_2019 0x1421aae20
// Scaleform::HashSetBase<ASStringNode*, ASStringNodeHashFunc, ..., HashsetEntry>::RemoveAlt<ASStringNode*>
// (Scaleform/GFx/GFx_ASString.cpp): removes a string node from the string manager's node set, keeping the
// collision chain intact.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
struct AllocatorLH
{
};

// src: Scaleform SDK (HashsetEntry: an uncached entry, the hash is recomputed from the value)
template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void Clear() { NextInChain = -2; }

    SPInt NextInChain;   // 00
    C Value;             // 08
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    template <class K>
    void RemoveAlt(const K& key)
    {
        if (pTable == 0)
            return;

        UPInt hashValue = AltHashF()(key);
        SPInt index = hashValue & pTable->SizeMask;

        Entry* e = &E(index);

        // If empty node or occupied by collider, we have nothing to remove.
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != (UPInt)index))
            return;

        SPInt naturalIndex = index;
        SPInt prevIndex = -1;

        while ((e->GetCachedHash(pTable->SizeMask) != (UPInt)naturalIndex) || !(e->Value == key)) {
            // Keep looking through the chain.
            prevIndex = index;
            index = e->NextInChain;
            if (index == -1)
                return;
            e = &E(index);
        }

        // Found it: our item is at index.
        if (naturalIndex == index) {
            // If we have a follower, move it to us.
            if (!e->IsEndOfChain()) {
                Entry* enext = &E(e->NextInChain);
                e->Clear();
                new (e) Entry(*enext);
                e = enext;
            }
        } else {
            // Not at the natural index: unlink us from the previous entry.
            E(prevIndex).NextInChain = e->NextInChain;
        }

        // Clear us, or the follower cell that was moved.
        e->Clear();
        pTable->EntryCount--;
    }

    TableType* pTable;
};

namespace GFx {

// src: Scaleform SDK (ASStringNode)
struct ASStringNode
{
    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned long RefCount;     // 18
    unsigned long HashFlags;    // 1C
    unsigned int Size;          // 20
};

// src: Scaleform SDK (ASStringNodeHashFunc)
template <class T>
class ASStringNodeHashFunc
{
public:
    UPInt operator()(const T& data) const { return data->HashFlags; }
};

}

template void HashSetBase<GFx::ASStringNode*, GFx::ASStringNodeHashFunc<GFx::ASStringNode*>,
                          GFx::ASStringNodeHashFunc<GFx::ASStringNode*>, AllocatorLH<GFx::ASStringNode*, 324>,
                          HashsetEntry<GFx::ASStringNode*, GFx::ASStringNodeHashFunc<GFx::ASStringNode*> > >::
    RemoveAlt<GFx::ASStringNode*>(GFx::ASStringNode* const& key);

}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_ASStringNode

// @f4 0x1421aaf10  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_ASStringNodeHashFunc_HashsetEntry {
// src: PC_PDB_2019 0x1421aaf10
// Scaleform/GFx/GFx_ASString.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        template <class C>
        class ASStringNodeHashFunc
        {
        public:
            UPInt operator()(const C& node) const { return node->HashFlags; }
        };
    }
}

typedef Scaleform::HashSetBase<Scaleform::GFx::ASStringNode*, Scaleform::GFx::ASStringNodeHashFunc<Scaleform::GFx::ASStringNode*>, Scaleform::GFx::ASStringNodeHashFunc<Scaleform::GFx::ASStringNode*>,
                               Scaleform::AllocatorLH<Scaleform::GFx::ASStringNode*, 324>,
                               Scaleform::HashsetEntry<Scaleform::GFx::ASStringNode*, Scaleform::GFx::ASStringNodeHashFunc<Scaleform::GFx::ASStringNode*> > > HashSetType;
typedef Scaleform::GFx::ASStringNode* NodeType;
typedef NodeType KeyType;

template <>
inline void HashSetType::CheckExpand(void* pmemAddr)
{
    if (pTable == 0)
    {
        setRawCapacity(pmemAddr, 8);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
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
}   // namespace ns_Scaleform_HashSetBase_add_ASStringNodeHashFunc_HashsetEntry

// @f4 0x1421ab070  Scaleform/kernel/sf_hash.h:700
__int64 strncmp_2(__int64, __int64, __int64, __int64);

__int64 Scaleform_HashSetBase_findIndexCore_ASStringKey(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 value3;
    __int64 result;
    ptr = *(__int64*)obj;
    ptr2 = ((value + 1) << 4) + ptr;
    value2 = value;
    if (*(__int64*)ptr2 != -2) {
        ptr3 = *(__int64*)(ptr2 + 8);
        if (((unsigned int)*(int*)(ptr3 + 0x1c) & *(__int64*)(ptr + 8)) == value2) {
            again:
            ptr4 = *(__int64*)(ptr2 + 8);
            ptr3 = (unsigned int)*(int*)(ptr4 + 0x1c) & *(__int64*)(ptr + 8);
            if (ptr3 == value) {
                value3 = *(__int64*)(obj2 + 0x10);
                ptr3 = (unsigned int)*(int*)(ptr4 + 0x20);
                if (ptr3 == value3) {
                    ptr3 = strncmp_2(*(__int64*)ptr4, *(__int64*)obj2, value3, ptr);
                    if ((unsigned int)ptr3 == 0) goto done;
                }
            }
            value2 = *(__int64*)ptr2;
            if (value2 == -1) goto done2;
            ptr = *(__int64*)obj;
            ptr2 = ((value2 + 1) << 4) + ptr;
            goto again;
            done:
            result = value2;
            return result;
        }
    }
    done2:
    result = ptr3 | -1;
    return result;
}

// @f4 0x1421ab2e0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_ASStringNode_324 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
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

void Scaleform_HashSet_dtor_ASStringNode_324(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_ASStringNode_324

// @f4 0x1421ab340  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ASStringNode_ASStringNodeHashFunc {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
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

void Scaleform_HashSetBase_dtor_ASStringNode_ASStringNodeHashFunc(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ASStringNode_ASStringNodeHashFunc

// @f4 0x1421ab3a0  Scaleform/kernel/sf_hash.h:1082
namespace ns_Scaleform_HashSetUncachedLH_dtor_ASStringNode {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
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

void Scaleform_HashSetUncachedLH_dtor_ASStringNode(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetUncachedLH_dtor_ASStringNode

// @f4 0x1421ab6b0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_ASString {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_ASString(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LogState_operator_assign_GFx_ASString

// @f4 0x1421ab6f0  Scaleform/gfx/GFx_ASString.cpp:239
namespace ns_Scaleform_GFx_ASString_operator_assign_char {
namespace Scaleform { namespace GFx {

struct ASStringNode;

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, size_t len);
};

struct ASStringNode
{
    char pad00[8];
    ASStringManager* pManager;          // 0x08
    char pad10[8];
    int32_t RefCount;                   // 0x18
    void ReleaseNode();
};

class ASString
{
public:
    // src: PC_PDB_2019 0x1421ab6f0
    void operator=(const char* pstr);
    ASStringNode* pNode;
};

void ASString::operator=(const char* pstr)
{
    ASStringManager* pmgr = pNode->pManager;
    size_t len = strlen(pstr);
    ASStringNode* pnew = pmgr->CreateStringNode(pstr, len);
    ++pnew->RefCount;
    ASStringNode* pold = pNode;
    if (--pold->RefCount == 0)
        pold->ReleaseNode();
    pNode = pnew;
}

} }
}   // namespace ns_Scaleform_GFx_ASString_operator_assign_char

// @f4 0x1421ab750  Scaleform/gfx/GFx_ASString.cpp:557
namespace ns_Scaleform_GFx_operator_eq {
// src: PC_PDB_2019 0x1421ab750
namespace Scaleform { namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

struct ASStringKey {
    const char* pStr;
    unsigned __int64 HashValue;
    unsigned __int64 Length;
};

extern "C" int strncmp(const char* a, const char* b, size_t n);

bool operator==(ASStringNode* pnode, const ASStringKey& str)
{
    unsigned __int64 length = str.Length;
    if (pnode->Size != length)
        return false;
    if (!strncmp(pnode->pData, str.pStr, length))
        return true;
    return false;
}

}}
}   // namespace ns_Scaleform_GFx_operator_eq

// @f4 0x1421ab780  Scaleform/gfx/GFx_ASString.cpp:262
namespace ns_Scaleform_GFx_ASString_operator_add {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    int m20;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

Object4* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64(void*, void*, uint64_t, void*, uint64_t);

void* Scaleform_GFx_ASString_operator_add(Object* apArg1, Object3* apArg2, Object* str)
{
    auto t1 = apArg1->m0->m8;
    void* result = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64(t1, (&apArg1->m0->m0)[0], (uint64_t)(uint32_t)apArg1->m0->m20, str->m0->m0, (uint64_t)(uint32_t)str->m0->m20);
    apArg2->m0 = result;
    ++((Object4*)result)->m18;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_ASString_operator_add

// @f4 0x1421ab7c0  Scaleform/gfx/GFx_ASString.cpp:256
namespace ns_Scaleform_GFx_ASString_operator_add_char {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: symbol map
        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;

            void AddRef() { RefCount++; }
        };

        // src: PC_PDB_2019
        class ASStringManager
        {
        public:
            // src: PC_PDB_2019 0x1421ac1a0
            ASStringNode* CreateStringNode(const char* pstr1, size_t l1, const char* pstr2, size_t l2);
        };

        // src: PC_PDB_2019
        class ASConstString
        {
        public:
            ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            ASStringNode* pNode;
        };

        // src: PC_PDB_2019 0x1421ab7c0
        class ASString : public ASConstString
        {
        public:
            ASString(ASStringNode* pnode) : ASConstString(pnode) {}

            ASString operator+(const char* pstr) const;
        };

        // src: PC_PDB_2019 0x1421ab7c0
        ASString ASString::operator+(const char* pstr) const
        {
            ASStringManager* pmanager = pNode->pManager;
            return ASString(pmanager->CreateStringNode(pNode->pData, pNode->Size, pstr, strlen(pstr)));
        }
    }
}
}   // namespace ns_Scaleform_GFx_ASString_operator_add_char

// @f4 0x1421ab810  Scaleform/gfx/GFx_ASString.cpp:42
namespace ns_Scaleform_GFx_ASString_operator_lt {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned int m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned int m20; // +0x20
};

int memcmp_2(void*, void*, int);

bool Scaleform_GFx_ASString_operator_lt(Object* apArg1, Object2* str)
{
    if (apArg1->m0 == (void*)str->m0)
    {
        return false;
    }
    int value = str->m0->m20;
    int value2 = apArg1->m0->m20;
    int result = memcmp_2(apArg1->m0->m0, str->m0->m0, (apArg1->m0->m20 < str->m0->m20 ? apArg1->m0->m20 : str->m0->m20));
    if (result != 0)
    {
        return ((int)result < 0);
    }
    return ((unsigned int)value2 < (unsigned int)value);
}
}   // namespace ns_Scaleform_GFx_ASString_operator_lt

// @f4 0x1421ab8a0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ASStringManager {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_ASStringManager(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ASStringManager

// @f4 0x1421ab8e0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_324 {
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
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_324(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_324

// @f4 0x1421ab920
namespace ns_Scaleform_GFx_ASStringManager_scalar_deleting_dtor {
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
void Scaleform_GFx_ASStringManager_dtor(void*, int);

void* Scaleform_GFx_ASStringManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_ASStringManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ASStringManager_scalar_deleting_dtor

// @f4 0x1421ab960  Scaleform/gfx/GFx_ASString.h:750
namespace ns_Scaleform_GFx_ASStringManager_AllocStringNode {
// src: PC_PDB_2019 0x1421ab960
//
// Hands back one string node from the manager's free list, filling the list
// first when it is empty. The node is unlinked from the list before it is
// returned.

namespace Scaleform { namespace GFx {

class ASStringManager;

// The block behind a string: its text, the manager that owns it, the node next
// in the free list and the number of strings pointing at it.
class ASStringNode
{
public:
    const char*      pData;        // +0x00
    ASStringManager* pManager;     // +0x08
    ASStringNode*    pNextAlloc;   // +0x10 the next free node; the lowercase text otherwise
    unsigned         RefCount;     // +0x18
    unsigned         HashFlags;    // +0x1c
    unsigned         Size;         // +0x20
};

// The counted base the engine's memory-side objects start from: a table of
// virtual functions and a reference count.
template <unsigned SID>
class RefCountBase
{
public:
    const void* vfptr;      // +0x00
    unsigned    RefCount;   // +0x08
    unsigned    Reserved;   // +0x0c
};

// Owns every string node of a movie: the set of the strings still in use and
// the pages the nodes and their text come from.
class ASStringManager : public RefCountBase<324>
{
public:
    ASStringNode* AllocStringNode();

private:
    void AllocateStringNodes();

    void*         StringSet;         // +0x10 the set of the strings kept alive
    void*         pHeap;             // +0x18
    ASStringNode* pFreeStringNodes;  // +0x20 the nodes handed out next
    void*         pStringNodePages;  // +0x28
    void*         pFreeTextBuffers;  // +0x30
    void*         pTextBufferPages;  // +0x38
    ASStringNode  EmptyStringNode;   // +0x40
    ASStringNode  NullStringNode;    // +0x68
    void*         pLog;              // +0x90
    void*         FileName;          // +0x98
};

ASStringNode* ASStringManager::AllocStringNode()
{
    if (!pFreeStringNodes)
        AllocateStringNodes();

    // The free list itself is the working pointer here: the head is read once,
    // and the node that follows it becomes the new head.
    ASStringNode*& pfree = pFreeStringNodes;
    ASStringNode* pnode = pfree;
    if (pnode)
        pfree = pnode->pNextAlloc;
    return pnode;
}

}}
}   // namespace ns_Scaleform_GFx_ASStringManager_AllocStringNode

// @f4 0x1421aba20  Scaleform/gfx/GFx_ASString.cpp:503
namespace ns_Scaleform_GFx_ASStringManager_AllocTextBuffer {
struct ASStringManager;
struct MemoryHeap;

struct ASStringManager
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
    virtual void* vf10(unsigned __int64, int);
    uint8_t pad8[0x10];
    MemoryHeap* m18;
    uint8_t pad20[0x10];
    void* m30;
    void* AllocTextBuffer(unsigned __int64 apArg2);
};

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
    virtual void* DestroyArena(unsigned __int64, int);
};

void Scaleform_GFx_ASStringManager_AllocateTextBuffers(ASStringManager*, unsigned __int64);

void* ASStringManager::AllocTextBuffer(unsigned __int64 length)
{
    if ((length) < 0x10)
    {
        if (m30 == 0)
        {
            Scaleform_GFx_ASStringManager_AllocateTextBuffers(this, length);
        }
        void* result = 0;
        void* entry = m30;
        if (entry != 0)
        {
            result = entry;
            (&m30)[0] = *(void**)entry;
        }
        return result;
    }
    else
    {
        return m18->DestroyArena(length + 1, 0);
    }
}
}   // namespace ns_Scaleform_GFx_ASStringManager_AllocTextBuffer

// @f4 0x1421aba80  Scaleform/gfx/GFx_ASString.cpp:442
namespace ns_Scaleform_GFx_ASStringManager_AllocateStringNodes {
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
    virtual void* unk50(uint32_t size, uint32_t alignment);
};

struct Node
{
    Node* unk00;
    void* owner;
    void* unk10;
    uint8_t unk18[0x13c0];
    Node* unk13d8;
};

struct ASStringManager
{
    uint8_t unk00[0x18];
    MemoryHeap* allocator;
    Node* unk20;
    Node* unk28;
};

void Scaleform_GFx_ASStringManager_AllocateStringNodes(ASStringManager* owner)
{
    Node* block = (Node*)owner->allocator->unk50(0x13e0, 0);
    if (block == 0)
        return;

    block->unk13d8 = owner->unk28;
    owner->unk28 = block;

    Node* node = block;
    for (uint32_t i = 0; i < 0x7f; ++i)
    {
        node->unk00 = 0;
        node->owner = owner;
        node->unk10 = owner->unk20;
        owner->unk20 = node;
        node = (Node*)((uint8_t*)node + 0x28);
    }
}
}   // namespace ns_Scaleform_GFx_ASStringManager_AllocateStringNodes

// @f4 0x1421abaf0  Scaleform/gfx/GFx_ASString.cpp:472
namespace ns_Scaleform_GFx_ASStringManager_AllocateTextBuffers {
namespace Scaleform {
namespace GFx {
struct MemoryHeap {
    virtual void vf0() {} virtual void vf1() {} virtual void vf2() {}
    virtual void vf3() {} virtual void vf4() {} virtual void vf5() {}
    virtual void vf6() {} virtual void vf7() {} virtual void vf8() {}
    virtual void vf9() {}
    virtual void* Alloc(size_t size, unsigned flags) { return 0; }
};
struct TextPage {
    struct Entry { Entry* pNext; unsigned char pad[8]; };
    Entry Entries[126];
    TextPage* pNext;
    void* pRaw;
};
class ASStringManager {
    unsigned char pad0[0x18];
    MemoryHeap* pHeap;
    unsigned char pad1[0x10];
    TextPage::Entry* pFreeTextBuffers;
    TextPage* pTextBufferPages;
    void AllocateTextBuffers();
};
// src: PC_PDB_2019 0x1421abaf0
void ASStringManager::AllocateTextBuffers()
{
    void* raw = pHeap->Alloc(0x7f8, 0);
    TextPage* page = (TextPage*)(((uintptr_t)raw + 7) & ~(uintptr_t)7);
    if (!page) return;
    page->pRaw = raw;
    page->pNext = pTextBufferPages;
    pTextBufferPages = page;
    TextPage::Entry* e = page->Entries;
    for (int i = 0; i < 21; ++i) {
        TextPage::Entry* a = e+0;
        TextPage::Entry* b = e+1;
        TextPage::Entry* c = e+2;
        TextPage::Entry* d = e+3;
        TextPage::Entry* f = e+4;
        TextPage::Entry* g = e+5;
        a->pNext = pFreeTextBuffers;
        b->pNext = a;
        c->pNext = b;
        d->pNext = c;
        f->pNext = d;
        g->pNext = f;
        pFreeTextBuffers = g;
        e += 6;
    }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ASStringManager_AllocateTextBuffers

// @f4 0x1421abb80  Scaleform/gfx/GFx_ASString.cpp:250
namespace ns_Scaleform_GFx_ASString_Append {
struct ASString;
struct Object2;
struct ASStringNode;
struct Object4;
struct Object5;

struct ASString
{
    ASStringNode* m0; // +0x0
};

struct Object2
{
    Object4* m0; // +0x0
};

struct ASStringNode
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned int m20; // +0x20
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

Object5* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64(void*, void*, int, void*, __int64);
void* Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_ASString_Append(Object2* apArg1, ASString* str)
{
    auto t1 = apArg1->m0->m8;
    Object5* result = (Object5*)(Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64(t1, apArg1->m0->m0, apArg1->m0->m20, str->m0->m0, str->m0->m20));
    ++result->m18;
    void* value2 = apArg1->m0;
    if (--apArg1->m0->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value2);
    }
    apArg1->m0 = (Object4*)result;
}
}   // namespace ns_Scaleform_GFx_ASString_Append

// @f4 0x1421abbe0  Scaleform/gfx/GFx_ASString.cpp:244
namespace ns_Scaleform_GFx_ASString_Append_char {
struct ASString;
struct ASStringNode;
struct Object3;

struct ASString
{
    ASStringNode* m0;
    void Append(void* apArg2, uint64_t apArg3);
};

struct ASStringNode
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    int m18;
    uint8_t pad1c[0x4];
    unsigned int m20;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

void* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64(void*, void*, uint64_t, void*, uint64_t);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void ASString::Append(void* str, uint64_t len)
{
    void* hoist0 = m0->m8;
    Object3* result = (Object3*)(Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64(hoist0, m0->m0, m0->m20, str, len));
    ++result->m18;
    void* value2 = m0;
    if (--m0->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value2);
        m0 = (ASStringNode*)result;
        return;
    }
    m0 = (ASStringNode*)result;
}
}   // namespace ns_Scaleform_GFx_ASString_Append_char

// @f4 0x1421abcd0  Scaleform/gfx/GFx_ASString.cpp:268
namespace ns_Scaleform_GFx_ASConstString_AppendStringNode {
struct ASConstString;
struct Object2;
struct Object3;
struct ASStringNode;
struct Object5;

struct ASConstString
{
    Object3* m0; // +0x0
    Object5* AppendStringNode(Object2* apArg2);
};

struct Object2
{
    ASStringNode* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0xc];
    int m1c; // +0x1c
    int m20; // +0x20
};

struct ASStringNode
{
    void* m0; // +0x0
    uint8_t pad8[0x14];
    int m1c; // +0x1c
    unsigned int m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};

Object5* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64(void*, void*, int, void*, __int64);

Object5* ASConstString::AppendStringNode(Object2* str)
{
    void* hoist0 = m0->m8;
    Object5* result = (Object5*)(Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64(hoist0, m0->m0, m0->m20, str->m0->m0, str->m0->m20));
    if ((m0->m1c & 0x8000000) != 0 && (str->m0->m1c & 0x8000000) != 0)
    {
        result->m1c |= 0x8000000;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_ASConstString_AppendStringNode

// @f4 0x1421abd80  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ASStringNode_ASStringNodeHashFunc {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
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

void Scaleform_HashSetBase_Clear_ASStringNodeHashFunc_324(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_ASStringNode_ASStringNodeHashFunc

// @f4 0x1421abdf0  Scaleform/gfx/GFx_ASString.cpp:37
namespace ns_Scaleform_GFx_ASString_Clear {
namespace Scaleform { namespace GFx {

struct ASStringNode;

struct ASStringNodeData
{
    const char* pData;                  // 0x00
    class ASStringManager* pManager;    // 0x08
    char pad10[8];
    int32_t RefCount;                   // 0x18
    char pad1c[4];
    uint32_t Size;                      // 0x20
    char pad24[4];
};

struct ASStringNode : ASStringNodeData
{
    void ReleaseNode();
};

class ASStringManager
{
public:
    char pad00[0x40];
    ASStringNode EmptyStringNode;       // 0x40
};

class ASString
{
public:
    // src: PC_PDB_2019 0x1421abdf0
    void Clear();
    ASStringNode* pNode;
};

void ASString::Clear()
{
    ASStringNode* pempty = &pNode->pManager->EmptyStringNode;
    ++pempty->RefCount;
    ASStringNode* pold = pNode;
    if (--pold->RefCount == 0)
        pold->ReleaseNode();
    pNode = pempty;
}

} }
}   // namespace ns_Scaleform_GFx_ASString_Clear

// @f4 0x1421abe30  Scaleform/gfx/GFx_ASString.h:808
extern uint64_t Scaleform_GFx_ASStringManager_CreateConstStringNode(uint64_t, uint64_t, uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASStringManager_CreateConstString(uint64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5)
{
  int64_t createConstStringNode;

  createConstStringNode = Scaleform_GFx_ASStringManager_CreateConstStringNode((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5));
  *argument2 = createConstStringNode;
  *(int *)(createConstStringNode + 0x18) = *(int *)(createConstStringNode + 0x18) + 1;
  return argument2;
}

// @f4 0x1421abe60  Scaleform/gfx/GFx_ASString.cpp:565
namespace ns_Scaleform_GFx_ASStringManager_CreateConstStringNode {
namespace Scaleform
{
class MemoryHeap;

// src: PC_PDB_2019 0x142124630
class String
{
public:
    static size_t BernsteinHashFunctionCIS(const void* data, size_t size, size_t seed);
};

namespace GFx
{
class ASStringManager;

// src: PC_PDB_2019 0x1421abe60
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: reasoned field names for the data, hash and length of a string lookup.
struct ASStringKey
{
    const char* pData;
    size_t Hash;
    size_t Length;
};

// src: PC_PDB_2019 0x1421ab070
template <class T>
class ASStringNodeHashFunc;
}

template <class T, int StatId>
struct AllocatorLH;

template <class T, class Hash>
class HashsetEntry
{
public:
    intptr_t NextInChain; // src: reasoned name for the chain link preceding the value.
    T Value;
};

// src: PC_PDB_2019 0x1421ab070
template <class T, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
    struct Table
    {
        size_t EntryCount;
        size_t SizeMask;
    };

    Table* pTable;

    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t bucket) const;

    template <class Value>
    void add(void* heapAddress, const Value& value, size_t hash);

public:
    template <class Key>
    bool GetAlt(const Key& key, T* value) const
    {
        if (pTable)
        {
            const intptr_t index = findIndexCore(key, pTable->SizeMask & key.Hash);
            if (index >= 0)
            {
                *value = reinterpret_cast<const Entry*>(pTable + 1)[index].Value;
                return true;
            }
        }
        return false;
    }

    void Add(const T& value, const T node)
    {
        add(this, value, node->HashFlags);
    }
};

namespace GFx
{
// src: PC_PDB_2019 0x1421abe60
class ASStringManager
{
    // src: reasoned layout of the reference-counted base.
    virtual ~ASStringManager();
    long RefCount;

    typedef ASStringNodeHashFunc<ASStringNode*> NodeHash;
    HashSetBase<ASStringNode*, NodeHash, NodeHash, AllocatorLH<ASStringNode*, 324>,
        HashsetEntry<ASStringNode*, NodeHash> > StringSet;
    MemoryHeap* pHeap;
    ASStringNode* pFreeStringNodes;
    struct StringNodePage;
    StringNodePage* pStringNodePages;
    struct TextPage;
    void* pFreeTextBuffers;
    TextPage* pTextBufferPages;
    ASStringNode EmptyStringNode;

    void AllocateStringNodes(); // src: PC_PDB_2019 0x1421aba80

    ASStringNode* AllocStringNode() // src: reasoned name for taking a node from the free list.
    {
        if (!pFreeStringNodes)
            AllocateStringNodes();
        ASStringNode* pnode = pFreeStringNodes;
        if (pnode)
            pFreeStringNodes = pnode->pNextAlloc;
        return pnode;
    }

public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);
};

// src: PC_PDB_2019 0x1421abe60
ASStringNode* ASStringManager::CreateConstStringNode(
    const char* pstr, size_t length, unsigned long stringFlags)
{
    const unsigned long HashMask = 0x00ffffff; // src: reasoned name for the hash bits.
    const unsigned long ConstData = 0x40000000; // src: reasoned name for the constant-data flag.

    ASStringKey key;
    key.pData = pstr;
    const size_t hash = String::BernsteinHashFunctionCIS(pstr, length, 5381) & HashMask;
    key.Hash = hash;
    key.Length = length;

    ASStringNode* existing;
    if (StringSet.GetAlt(key, &existing))
    {
        existing->HashFlags |= stringFlags;
        return existing;
    }

    // Q14: Keep the inserted value separate from the pointer used to initialize the node.
    ASStringNode* const entry = AllocStringNode();
    ASStringNode* pnode = entry;
    if (pnode)
    {
        ASStringNode& node = *entry;
        ASStringNode*& lower = entry->pLower;
        pnode->RefCount = 0;
        node.Size = static_cast<unsigned int>(length);
        node.pData = pstr;
        node.HashFlags = static_cast<unsigned long>(hash) | stringFlags | ConstData;
        lower = 0;
        StringSet.Add(entry, pnode);
        return pnode;
    }
    return &EmptyStringNode;
}
}
}
}   // namespace ns_Scaleform_GFx_ASStringManager_CreateConstStringNode

// @f4 0x1421abf60  Scaleform/gfx/GFx_ASString.cpp:629
namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_char {
// src: PC_PDB_2019 0x1421abf60
// Scaleform::GFx::ASStringManager::CreateStringNode

namespace Scaleform { namespace GFx {

class ASStringManager;

struct ASStringNode
{
    const char* pData;              // 0x00
    ASStringManager* pManager;      // 0x08
    ASStringNode* pNextAlloc;       // 0x10
    unsigned long RefCount;         // 0x18
    unsigned long HashFlags;        // 0x1C
    unsigned int Size;              // 0x20
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr);
    ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);

private:
    unsigned char m_state[0x40];    // 0x00
    ASStringNode EmptyStringNode;   // 0x40
};

ASStringNode* ASStringManager::CreateStringNode(const char* pstr)
{
    if (!pstr)
        return &EmptyStringNode;
    return CreateStringNode(pstr, strlen(pstr));
}

} } // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_char

// @f4 0x1421abf80  Scaleform/gfx/GFx_ASString.cpp:694
namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64 {
// Scaleform::GFx::ASStringManager vftable
extern const void* const Scaleform_GFx_ASStringManager_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, const void* pinfo = 0);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    namespace Memory
    {
        inline void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    }

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    class String
    {
    public:
        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    public:
        __int64 NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        template <class K>
        bool GetAlt(const K& key, C* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                    *pvalue = E(index).Value;
                return true;
            }
            return false;
        }

    private:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        template <class K>
        __int64 findIndexAlt(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        __declspec(noalias) __int64 findIndexCore(const K& key, UPInt hashValue) const;

        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, int SID>
    class HashSetUncachedLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
    {
    public:
        template <class CRef>
        void Add(const CRef& key) { HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >::Add(this, key); }
    };

    namespace GFx
    {
        class ASStringManager;
        class LogState;

        struct ASStringNode
        {
            enum
            {
                Flag_HashMask = 0xFFFFFF,
                Flag_Builtin = 0x80000000,
                Flag_ConstData = 0x40000000,
                Flag_IsNull = 0x08000000
            };

            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        struct ASStringKey
        {
            ASStringKey() {}
            ASStringKey(const char* pstr, UPInt hashValue, UPInt length)
                : pStr(pstr), HashValue(hashValue), Length(length)
            {
            }

            const char* pStr;
            UPInt HashValue;
            UPInt Length;
        };

        template <class C>
        class ASStringNodeHashFunc
        {
        public:
            UPInt operator()(const C& data) const { return data->HashFlags; }
            UPInt operator()(const ASStringKey& str) const { return str.HashValue; }
        };

        class ASStringManager;
    }

    // The ASStringManager vftable (Scaleform_GFx_ASStringManager_vftable, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<GFx::ASStringManager, 324>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ASStringManager_vftable;
    }

    namespace GFx
    {
        // The game's ASStringManager vftable (Scaleform_GFx_ASStringManager_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringNodePage;
            struct TextPage
            {
                enum
                {
                    BuffSize = 16,
                    TextBufferCount = 126
                };

                struct Entry
                {
                    union
                    {
                        Entry* pNextAlloc;
                        char Buff[BuffSize];
                    };
                };

                Entry Entries[TextBufferCount];
                TextPage* pNext;
                void* pMem;
            };

            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASStringNode* CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2);
            ASStringNode* CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2, const char* pstr3, UPInt l3);

            char* AllocTextBuffer(UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    if (!pFreeTextBuffers)
                        AllocateTextBuffers();
                    char* pbuffer = 0;
                    if (pFreeTextBuffers)
                    {
                        pbuffer = pFreeTextBuffers->Buff;
                        pFreeTextBuffers = pFreeTextBuffers->pNextAlloc;
                    }
                    return pbuffer;
                }
                return (char*)pHeap->Alloc(length + 1);
            }

            void FreeTextBuffer(char* pbuffer, UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    TextPage::Entry* pentry = (TextPage::Entry*)pbuffer;
                    pentry->pNextAlloc = pFreeTextBuffers;
                    pFreeTextBuffers = pentry;
                }
                else
                {
                    Memory::Free(pbuffer);
                }
            }

            ASStringNode* AllocStringNode()
            {
                if (!pFreeStringNodes)
                    AllocateStringNodes();
                ASStringNode* pnode = pFreeStringNodes;
                if (pnode)
                    pFreeStringNodes = pnode->pNextAlloc;
                return pnode;
            }

        private:
            void AllocateStringNodes();
            void AllocateTextBuffers();
            void FreeStringNode(ASStringNode* pnode);
            char* AllocTextBuffer(const char* pbuffer, UPInt length);

        public:

            HashSetUncachedLH<ASStringNode*, ASStringNodeHashFunc<ASStringNode*>, ASStringNodeHashFunc<ASStringNode*>, 324> StringSet;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPage::Entry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            Ptr<LogState> pLog;
            StringLH FileName;
        };

        // src: PC_PDB_2019 0x1421abf80
        ASStringNode* ASStringManager::CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2, const char* pstr3, UPInt l3)
        {
            ASStringNode* pnode;
            UPInt length = l1 + l2 + l3;
            char* pbuffer = AllocTextBuffer(length);

            if (!pbuffer)
                return &EmptyStringNode;

            if (pstr1 && l1)
                memcpy(pbuffer, pstr1, l1);
            if (pstr2 && l2)
                memcpy(pbuffer + l1, pstr2, l2);
            if (pstr3 && l3 > 0)
                memcpy(pbuffer + l1 + l2, pstr3, l3);
            pbuffer[length] = 0;

            ASStringKey key;
            key.pStr = pbuffer;
            UPInt hashValue = String::BernsteinHashFunctionCIS(pbuffer, length) & ASStringNode::Flag_HashMask;
            key.HashValue = hashValue;
            key.Length = length;

            if (StringSet.GetAlt(key, &pnode))
            {
                FreeTextBuffer(pbuffer, length);
                return pnode;
            }

            if ((pnode = AllocStringNode()) != 0)
            {
                ASStringNode* result = pnode;
                pnode->RefCount = 0;
                pnode->Size = (unsigned)length;
                pnode->pData = pbuffer;
                pnode->HashFlags = (unsigned)hashValue;
                pnode->pLower = 0;
                StringSet.Add(pnode);
                return result;
            }
            FreeTextBuffer(pbuffer, length);
            return &EmptyStringNode;
        }
    }
}
}   // namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64

// @f4 0x1421ac1a0  Scaleform/gfx/GFx_ASString.cpp:649
namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2 {
// Scaleform::GFx::ASStringManager vftable
extern const void* const Scaleform_GFx_ASStringManager_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, const void* pinfo = 0);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    namespace Memory
    {
        inline void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    }

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    class String
    {
    public:
        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    public:
        __int64 NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        template <class K>
        bool GetAlt(const K& key, C* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                    *pvalue = E(index).Value;
                return true;
            }
            return false;
        }

    private:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        template <class K>
        __int64 findIndexAlt(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        __declspec(noalias) __int64 findIndexCore(const K& key, UPInt hashValue) const;

        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, int SID>
    class HashSetUncachedLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
    {
    public:
        template <class CRef>
        void Add(const CRef& key) { HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >::Add(this, key); }
    };

    namespace GFx
    {
        class ASStringManager;
        class LogState;

        struct ASStringNode
        {
            enum
            {
                Flag_HashMask = 0xFFFFFF,
                Flag_Builtin = 0x80000000,
                Flag_ConstData = 0x40000000,
                Flag_IsNull = 0x08000000
            };

            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        struct ASStringKey
        {
            ASStringKey() {}
            ASStringKey(const char* pstr, UPInt hashValue, UPInt length)
                : pStr(pstr), HashValue(hashValue), Length(length)
            {
            }

            const char* pStr;
            UPInt HashValue;
            UPInt Length;
        };

        template <class C>
        class ASStringNodeHashFunc
        {
        public:
            UPInt operator()(const C& data) const { return data->HashFlags; }
            UPInt operator()(const ASStringKey& str) const { return str.HashValue; }
        };

        class ASStringManager;
    }

    // The ASStringManager vftable (Scaleform_GFx_ASStringManager_vftable, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<GFx::ASStringManager, 324>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ASStringManager_vftable;
    }

    namespace GFx
    {
        // The game's ASStringManager vftable (Scaleform_GFx_ASStringManager_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringNodePage;
            struct TextPage
            {
                enum
                {
                    BuffSize = 16,
                    TextBufferCount = 126
                };

                struct Entry
                {
                    union
                    {
                        Entry* pNextAlloc;
                        char Buff[BuffSize];
                    };
                };

                Entry Entries[TextBufferCount];
                TextPage* pNext;
                void* pMem;
            };

            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASStringNode* CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2);

            char* AllocTextBuffer(UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    if (!pFreeTextBuffers)
                        AllocateTextBuffers();
                    char* pbuffer = 0;
                    if (pFreeTextBuffers)
                    {
                        pbuffer = pFreeTextBuffers->Buff;
                        pFreeTextBuffers = pFreeTextBuffers->pNextAlloc;
                    }
                    return pbuffer;
                }
                return (char*)pHeap->Alloc(length + 1);
            }

            void FreeTextBuffer(char* pbuffer, UPInt length)
            {
                if (length < TextPage::BuffSize)
                {
                    TextPage::Entry* pentry = (TextPage::Entry*)pbuffer;
                    pentry->pNextAlloc = pFreeTextBuffers;
                    pFreeTextBuffers = pentry;
                }
                else
                {
                    Memory::Free(pbuffer);
                }
            }

            ASStringNode* AllocStringNode()
            {
                if (!pFreeStringNodes)
                    AllocateStringNodes();
                ASStringNode* pnode = pFreeStringNodes;
                if (pnode)
                    pFreeStringNodes = pnode->pNextAlloc;
                return pnode;
            }

        private:
            void AllocateStringNodes();
            void AllocateTextBuffers();
            void FreeStringNode(ASStringNode* pnode);
            char* AllocTextBuffer(const char* pbuffer, UPInt length);

        public:

            HashSetUncachedLH<ASStringNode*, ASStringNodeHashFunc<ASStringNode*>, ASStringNodeHashFunc<ASStringNode*>, 324> StringSet;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPage::Entry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            Ptr<LogState> pLog;
            StringLH FileName;
        };

        // src: PC_PDB_2019 0x1421ac1a0
        ASStringNode* ASStringManager::CreateStringNode(const char* pstr1, UPInt l1, const char* pstr2, UPInt l2)
        {
            ASStringNode* pnode;
            UPInt length = l1 + l2;
            char* pbuffer = AllocTextBuffer(length);

            if (!pbuffer)
                return &EmptyStringNode;

            if (pstr1 && l1)
                memcpy(pbuffer, pstr1, l1);
            if (pstr2 && l2)
                memcpy(pbuffer + l1, pstr2, l2);
            pbuffer[length] = 0;

            ASStringKey key;
            key.pStr = pbuffer;
            UPInt hashValue = String::BernsteinHashFunctionCIS(pbuffer, length) & ASStringNode::Flag_HashMask;
            key.HashValue = hashValue;
            key.Length = length;

            if (StringSet.GetAlt(key, &pnode))
            {
                FreeTextBuffer(pbuffer, length);
                return pnode;
            }

            if ((pnode = AllocStringNode()) != 0)
            {
                ASStringNode* result = pnode;
                pnode->RefCount = 0;
                pnode->Size = (unsigned)length;
                pnode->pData = pbuffer;
                pnode->HashFlags = (unsigned)hashValue;
                pnode->pLower = 0;
                StringSet.Add(pnode);
                return result;
            }
            FreeTextBuffer(pbuffer, length);
            return &EmptyStringNode;
        }
    }
}
}   // namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2

// @f4 0x1421ac390  Scaleform/gfx/GFx_ASString.cpp:595
namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_3 {
// Scaleform::GFx::ASStringManager vftable
extern const void* const Scaleform_GFx_ASStringManager_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    class String
    {
    public:
        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    public:
        __int64 NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        template <class K>
        bool GetAlt(const K& key, C* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                    *pvalue = E(index).Value;
                return true;
            }
            return false;
        }

    private:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        template <class K>
        __int64 findIndexAlt(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        __declspec(noalias) __int64 findIndexCore(const K& key, UPInt hashValue) const;

        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, int SID>
    class HashSetUncachedLH : public HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
    {
    public:
        template <class CRef>
        void Add(const CRef& key) { HashSetBase<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >::Add(this, key); }
    };

    namespace GFx
    {
        class ASStringManager;
        class LogState;

        struct ASStringNode
        {
            enum
            {
                Flag_HashMask = 0xFFFFFF,
                Flag_Builtin = 0x80000000,
                Flag_ConstData = 0x40000000,
                Flag_IsNull = 0x08000000
            };

            const char* pData;
            ASStringManager* pManager;
            union
            {
                ASStringNode* pLower;
                ASStringNode* pNextAlloc;
            };
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        struct ASStringKey
        {
            ASStringKey() {}
            ASStringKey(const char* pstr, UPInt hashValue, UPInt length)
                : pStr(pstr), HashValue(hashValue), Length(length)
            {
            }

            const char* pStr;
            UPInt HashValue;
            UPInt Length;
        };

        template <class C>
        class ASStringNodeHashFunc
        {
        public:
            UPInt operator()(const C& data) const { return data->HashFlags; }
            UPInt operator()(const ASStringKey& str) const { return str.HashValue; }
        };

        class ASStringManager;
    }

    // The ASStringManager vftable (Scaleform_GFx_ASStringManager_vftable, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<GFx::ASStringManager, 324>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ASStringManager_vftable;
    }

    namespace GFx
    {
        // The game's ASStringManager vftable (Scaleform_GFx_ASStringManager_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringNodePage;
            struct TextPage
            {
                struct Entry;
            };

            ASStringNode* CreateStringNode(const char* pstr, UPInt length);

            ASStringNode* AllocStringNode()
            {
                if (!pFreeStringNodes)
                    AllocateStringNodes();
                ASStringNode* pnode = pFreeStringNodes;
                if (pnode)
                    pFreeStringNodes = pnode->pNextAlloc;
                return pnode;
            }

        private:
            void AllocateStringNodes();
            void FreeStringNode(ASStringNode* pnode);
            char* AllocTextBuffer(const char* pbuffer, UPInt length);

        public:

            HashSetUncachedLH<ASStringNode*, ASStringNodeHashFunc<ASStringNode*>, ASStringNodeHashFunc<ASStringNode*>, 324> StringSet;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPage::Entry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            Ptr<LogState> pLog;
            StringLH FileName;
        };

        // src: PC_PDB_2019 0x1421ac390
        ASStringNode* ASStringManager::CreateStringNode(const char* pstr, UPInt length)
        {
            ASStringNode* pnode;

            if (!pstr || length == 0)
                return &EmptyStringNode;

            ASStringKey key;
            key.pStr = pstr;
            UPInt hashValue = String::BernsteinHashFunctionCIS(pstr, length) & ASStringNode::Flag_HashMask;
            key.HashValue = hashValue;
            key.Length = length;

            if (StringSet.GetAlt(key, &pnode))
                return pnode;

            if ((pnode = AllocStringNode()) != 0)
            {
                pnode->pData = AllocTextBuffer(pstr, length);
                if (pnode->pData)
                {
                    ASStringNode* result = pnode;
                    pnode->RefCount = 0;
                    pnode->Size = (unsigned)length;
                    pnode->HashFlags = (unsigned)hashValue;
                    pnode->pLower = 0;
                    StringSet.Add(pnode);
                    return result;
                }
                FreeStringNode(pnode);
            }
            return &EmptyStringNode;
        }
    }
}
}   // namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_3

// @f4 0x1421ac4c0  Scaleform/gfx/GFx_ASString.cpp:637
namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t {
struct FreeList;

struct String {
    uint64_t data;
};

struct StringData {
    uint32_t uiAliasID;
    uint32_t uiFullNameFormID;
    long refCount;
    char text[1];
};

extern FreeList* Scaleform_Memory_pGlobalHeap;

void Scaleform_String_ctor_SF_String_2(String* output);
void Scaleform_String_AppendString_wchar_t(String* output, void* source, void* extra);
void* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* target, const char* text, uint64_t length);

void* Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t(void* target, void* pwstr, void* len)
{
    String strBuff;
    Scaleform_String_ctor_SF_String_2(&strBuff);
    Scaleform_String_AppendString_wchar_t(&strBuff, pwstr, len);

    StringData* data = (StringData*)(strBuff.data & ~(uint64_t)3);
    uint64_t length = *(uint64_t*)data & 0x7fffffffffffffff;
    void* result = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(target, data->text, length);

    data = (StringData*)(strBuff.data & ~(uint64_t)3);
    if (_InterlockedDecrement(&data->refCount) == 0)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtable = *(void***)manager;
        ((void(*)(void*, void*))vtable[12])(manager, data);
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_ASStringManager_CreateStringNode_wchar_t

// @f4 0x1421ac580  Scaleform/gfx/GFx_ASString.h:761
namespace ns_Scaleform_GFx_ASStringManager_FreeStringNode {
struct ASStringNode
{
    ASStringNode* pData;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t flags;
    uint32_t unk20;
    uint32_t unk24;
};

struct ASStringManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    uint64_t unk28;
    ASStringNode* unk30;
    void FreeStringNode(ASStringNode* node);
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
    virtual void unk60(void* node);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void ASStringManager::FreeStringNode(ASStringNode* pnode)
{
    ASStringNode* old = pnode->pData;
    if (old != 0)
    {
        if ((pnode->flags & 0x40000000) == 0)
        {
            if (pnode->unk20 < 0x10)
            {
                old->pData = unk30;
                unk30 = old;
            }
            else
            {
                MemoryHeap* freeList = Scaleform_Memory_pGlobalHeap;
                freeList->unk60(old);
            }
        }
        pnode->pData = 0;
    }

    pnode->unk10 = unk20;
    unk20 = pnode;
}
}   // namespace ns_Scaleform_GFx_ASStringManager_FreeStringNode

// @f4 0x1421ac610  Scaleform/gfx/GFx_ASString.cpp:67
namespace ns_Scaleform_GFx_ASConstString_GetCharAt {
// unsigned long Scaleform::GFx::ASConstString::GetCharAt(unsigned int index) const
// src: PC_PDB_2019 0x1421ac610
namespace Scaleform {
namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char** putf8Buffer); }
namespace GFx {

class ASStringNode
{
public:
    const char* pData;
    char pad[0x14];
    unsigned int HashFlags;
    enum { Flag_IsAsciiString = 0x8000000 };
    bool IsAscii() const { return (HashFlags & Flag_IsAsciiString) != 0; }
};

class ASConstString
{
public:
    ASStringNode* pNode;
    unsigned long GetCharAt(unsigned int index) const;
};

// src: PC_PDB_2019 0x1421ac610
unsigned long ASConstString::GetCharAt(unsigned int index) const
{
    ASStringNode* node = pNode;
    if (node->HashFlags & ASStringNode::Flag_IsAsciiString)
        return node->pData[index];
    const char* buf = node->pData;
    unsigned long c;
    do
    {
        c = UTF8Util::DecodeNextChar_Advance0(&buf);
    } while ((int)--index >= 0);
    return c;
}

}}
}   // namespace ns_Scaleform_GFx_ASConstString_GetCharAt

// @f4 0x1421ac650  Scaleform/gfx/GFx_ASString.cpp:98
namespace ns_Scaleform_GFx_ASConstString_GetFirstCharAt {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer) throw();
}
namespace GFx {

struct ASStringNode
{
    const char* pData;          // 0x00
    char pad08[0x18];
    uint32_t Size;              // 0x20
};

class ASStringNodeHolder
{
public:
    ASStringNode* pNode;
};

class ASConstString : public ASStringNodeHolder
{
public:
    // src: PC_PDB_2019 0x1421ac650
    unsigned long GetFirstCharAt(uint64_t index, const char** offset) const;
};

unsigned long ASConstString::GetFirstCharAt(uint64_t index, const char** offset) const
{
    const char* buf = pNode->pData;
    const char* end = buf + pNode->Size;
    unsigned long c = 0;
    int64_t i = (int64_t)index;
    do
    {
        c = UTF8Util::DecodeNextChar_Advance0(&buf);
        i--;
        if (buf >= end)
            return c;
    } while (i >= 0);
    *offset = buf;
    return c;
}

}
}
}   // namespace ns_Scaleform_GFx_ASConstString_GetFirstCharAt

// @f4 0x1421ac6b0  Scaleform/gfx/GFx_ASString.cpp:54
extern uint64_t Scaleform_UTF8Util_GetLength(uint64_t, uint64_t);

uint64_t Scaleform_GFx_ASConstString_GetLength(int64_t *self)
{
  uint32_t value1;
  uint64_t *value2;
  uint64_t length;

  value2 = (uint64_t *)*self;
  value1 = *(uint32_t *)(value2 + 4);
  if ((*(uint32_t *)((int64_t)value2 + 0x1c) & 0x8000000) != 0) {
    return (uint64_t)value1;
  }
  length = Scaleform_UTF8Util_GetLength((uint64_t)(*value2), (uint64_t)((uint64_t)value1));
  if ((uint32_t)length == value1) {
    *(uint32_t *)(*self + 0x1c) = *(uint32_t *)(*self + 0x1c) | 0x8000000;
  }
  return length;
}

// @f4 0x1421ac700  Scaleform/gfx/GFx_ASString.cpp:123
namespace ns_Scaleform_GFx_ASConstString_GetNextChar {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(char const ** chars);
}
namespace GFx {

class ASConstString
{
public:
    unsigned long GetNextChar(char const ** chars) const;

    unsigned char unknown000[0x8];
};

struct FlagHolder
{
    unsigned char unknown000[0x1c];
    uint32_t flags;
};

}

unsigned long GFx::ASConstString::GetNextChar(char const ** offset) const
{
    FlagHolder* holder = (FlagHolder*)*(void**)this;
    if (holder->flags & 0x8000000)
    {
        char const* current = *offset;
        unsigned long result = (signed char)*current;
        *offset = current + 1;
        return result;
    }
    unsigned long result = UTF8Util::DecodeNextChar_Advance0(offset);
    if (result == 0)
        --*offset;
    return result;
}

}
}   // namespace ns_Scaleform_GFx_ASConstString_GetNextChar

// @f4 0x1421ac750  Scaleform/gfx/GFx_ASString.cpp:31
// addr: 0x1421ac750
// src: public symbol map name at this address

extern "C" unsigned __int64 Scaleform_String_BernsteinHashFunctionCIS(void const* data, unsigned __int64 length, unsigned __int64 init);

unsigned __int64 Scaleform_GFx_ASConstString_HashFunction(char const* data, unsigned __int64 length)
{
    return Scaleform_String_BernsteinHashFunctionCIS(data, length, 0x1505u) & 0xFFFFFFu;
}

// @f4 0x1421ac770  Scaleform/gfx/GFx_ASString.cpp:739
namespace ns_Scaleform_GFx_ASStringManager_InitBuiltinArray {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t RefCount;                   // 0x18
    void ReleaseNode() throw();
    void ResolveLowercase_Impl() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        if (--pNode->RefCount == 0)
            pNode->ReleaseNode();
    }

    ASStringNode* pNode;
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;                // 0x00

    void Assign(const ASString& str) throw()
    {
        pNode = str.pNode;
        ++pNode->RefCount;
    }
};

class ASStringManager
{
public:
    void InitBuiltinArray(ASStringNodeHolder* nodes, const char** strings, unsigned int count);
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long flags) throw();
};

// src: PC_PDB_2019 0x1421ac770
void ASStringManager::InitBuiltinArray(ASStringNodeHolder* nodes, const char** strings, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        ASString str(CreateConstStringNode(strings[i], strlen(strings[i]), 0x80000000));
        nodes[i].Assign(str);
        nodes[i].pNode->ResolveLowercase_Impl();
    }
}

}}
}   // namespace ns_Scaleform_GFx_ASStringManager_InitBuiltinArray

// @f4 0x1421ac9b0  Scaleform/gfx/GFx_ASString.cpp:752
namespace ns_Scaleform_GFx_ASStringManager_ReleaseBuiltinArray {
struct RefCounted;

struct LocalRefCounted
{
    uint8_t unk00[0x18];
    int refCount;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

void Scaleform_GFx_ASStringManager_ReleaseBuiltinArray(void* unused, LocalRefCounted** nodes, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    LocalRefCounted** current = nodes;
    do
    {
        LocalRefCounted* object = *current;
        if (--object->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)object);
        *current = 0;
        ++current;
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_Scaleform_GFx_ASStringManager_ReleaseBuiltinArray

// @f4 0x1421aca00  Scaleform/gfx/GFx_ASString.cpp:336
namespace ns_Scaleform_GFx_ASStringNode_ReleaseNode {
// src: PC_PDB_2019 0x1421aca00

namespace Scaleform {
namespace GFx {

struct ASStringNode;

struct ASStringManager
{
    char pad0[0x10];           // +0x00
    char hashset[0x10];        // +0x10
    ASStringNode* pAllocList;  // +0x20
    char pad1[0x08];           // +0x28
    void* pFreeList;           // +0x30
};

struct ASStringNode
{
    const char* pData;             // +0x00
    ASStringManager* pManager;     // +0x08
    ASStringNode* pNextAlloc;      // +0x10 (union with pLower)
    unsigned long RefCount;        // +0x18
    unsigned long HashFlags;       // +0x1c
    unsigned int Size;             // +0x20

    void ReleaseNode();
};

} // namespace GFx
} // namespace Scaleform

// The hashset's RemoveAlt member. Its exact decorated name binds to 0x1421aae20.
extern "C" void Scaleform_HashSetBase_RemoveAlt_ASStringNode(void* hashset, void* const* node);

// Global allocator pointer at 0x146577eb0.
extern "C" void* const Scaleform_Memory_pGlobalHeap;

void Scaleform::GFx::ASStringNode::ReleaseNode()
{
    // Recursive decrement of the lower-case twin, if distinct and non-null.
    ASStringNode* pLower = pNextAlloc;
    if (pLower != this && pLower != 0)
    {
        if (--pLower->RefCount == 0)
            pLower->ReleaseNode();
    }

    // Remove this node from the manager's hashset at +0x10.
    ASStringManager* mgr = pManager;
    ASStringNode* node = this;
    Scaleform_HashSetBase_RemoveAlt_ASStringNode(&mgr->hashset, (void* const*)&node);

    char* buf = (char*)pData;
    ASStringManager* mgr2 = pManager;
    if (buf != 0)
    {
        if ((HashFlags & 0x40000000) == 0)
        {
            if (Size < 0x10)
            {
                // Push the small buffer onto the manager's free list at +0x30.
                *(void**)buf = mgr2->pFreeList;
                mgr2->pFreeList = buf;
            }
            else
            {
                // Free the buffer through the global allocator's virtual method at +0x60.
                void* alloc = Scaleform_Memory_pGlobalHeap;
                void** vtable = *(void***)alloc;
                ((void (*)(void*, void*))vtable[0x60 / 8])(alloc, buf);
            }
        }
        pData = 0;
    }

    // Unlink from the manager's allocation list at +0x20.
    pNextAlloc = mgr2->pAllocList;
    mgr2->pAllocList = this;
}
}   // namespace ns_Scaleform_GFx_ASStringNode_ReleaseNode

// @f4 0x1421acab0  Scaleform/gfx/GFx_ASString.cpp:322
namespace ns_Scaleform_GFx_ASStringNode_ResolveLowercase_Impl {
struct FreeList;

// The shared, reference-counted buffer behind a Scaleform string; its text starts at +0xc.
struct StringData
{
    uint64_t Size;
    long RefCount;
    char Data[4];
};

// A Scaleform string: a pointer to its buffer with two flag bits in the low bits.
struct String
{
    uintptr_t HeapTypeBits;

    StringData* GetData() const { return (StringData*)(HeapTypeBits & ~(uintptr_t)3); }
};

struct FreeListVtbl
{
    void* slots0[12];
    void (*unk60)(struct LocalFreeList* self, void* memory);
};

struct LocalFreeList
{
    FreeListVtbl* vtbl;
};

extern FreeList* Scaleform_Memory_pGlobalHeap;

String* Scaleform_String_ctor_uint64(String* self, const char* data, uint64_t size);
String* Scaleform_String_ToLower(const String* self, String* result);
void* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void*, const char*, uint64_t);

static inline void ReleaseStringData(StringData* data)
{
    if (_InterlockedDecrement(&data->RefCount) == 0)
    {
        (*reinterpret_cast<LocalFreeList**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<LocalFreeList**>(&Scaleform_Memory_pGlobalHeap)), data);
    }
}

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

struct Object
{
    const char* pData;
    ASStringManager* pManager;
    Object* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ResolveLowercase_Impl();
};

class ASStringManager
{
public:
    uint8_t pad00[0x40];
    Object EmptyStringNode;
};

// src: PC_PDB_2019 0x1421acab0
void Object::ResolveLowercase_Impl()
{
    String str;
    {
        String source;
        Scaleform_String_ToLower(Scaleform_String_ctor_uint64(&source, pData, Size), &str);
        ReleaseStringData(source.GetData());
    }
    StringData* data = str.GetData();
    Object* lower = (Object*)Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(pManager, data->Data, data->Size & 0x7fffffffffffffffULL);
    if (lower != &pManager->EmptyStringNode)
    {
        pLower = lower;
        if (lower != this)
        {
            lower->RefCount++;
        }
    }
    ReleaseStringData(str.GetData());
}
}
}
}   // namespace ns_Scaleform_GFx_ASStringNode_ResolveLowercase_Impl

// @f4 0x1421acb90  Scaleform/gfx/GFx_ASString.cpp:436
namespace ns_Scaleform_GFx_ASStringManager_SetLeakReportLog {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_String_operator_assign_char(void* string, const char* text);

extern const char str_empty;

struct ASStringManager
{
    char unk00[0x90];
    void* object;
    char text[0x08];
    void SetLeakReportLog(void* object, const char* text);
};

void ASStringManager::SetLeakReportLog(void* plog, const char* pfilename)
{
    if (plog != 0)
        Scaleform_RefCountImpl_AddRef(plog);

    if (this->object != 0)
        Scaleform_RefCountImpl_Release(this->object);

    const char* source = pfilename != 0 ? pfilename : &str_empty;
    this->object = plog;
    Scaleform_String_operator_assign_char(this->text, source);
}
}   // namespace ns_Scaleform_GFx_ASStringManager_SetLeakReportLog

// @f4 0x1421acc00  Scaleform/gfx/GFx_ASString.cpp:162
namespace ns_Scaleform_GFx_ASConstString_SubstringNode {
namespace Scaleform
{
	namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char** putf8Buffer); }

	namespace GFx
	{
		struct ASStringNode;

		class ASStringManager
		{
		public:
			ASStringNode* CreateStringNode(const char* pstr, size_t length);
			ASStringNode* GetEmptyStringNode() { return reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(this) + 0x40); }
		};

		struct ASStringNode
		{
			const char* pData;          // 00
			ASStringManager* pManager;  // 08
		};

		class ASConstString
		{
		public:
			ASStringNode* SubstringNode(int start, int end) const;
			ASStringNode* pNode;
		};

		// src: PC_PDB_2019 0x1421acc00
		ASStringNode* ASConstString::SubstringNode(int start, int end) const
		{
			if (start == end)
				return pNode->pManager->GetEmptyStringNode();

			const char* p = pNode->pData;
			const char* pstart = p;
			const char* pend = p;
			int i = 0;
			unsigned long c;
			for (;;) {
				if (i == start)
					pstart = p;
				c = UTF8Util::DecodeNextChar_Advance0(&p);
				if (c == 0)
					p--;
				i++;
				if (i == end) {
					pend = p;
					break;
				}
				if (c == 0) {
					if (i < end)
						pend = p;
					break;
				}
			}
			if (pend < pstart)
				pend = pstart;
			ASStringManager* pmgr = pNode->pManager;
			return pmgr->CreateStringNode(pstart, static_cast<int>(pend - pstart));
		}
	}
}
}   // namespace ns_Scaleform_GFx_ASConstString_SubstringNode

// @f4 0x1421accc0  Scaleform/gfx/GFx_ASString.cpp:230
// addr: 0x1421accc0
// src: reasoned from game routine layout

struct DataHolder
{
    void* unk00;
    void* unk08;
    void* unk10;

    void Scaleform_GFx_ASStringNode_ResolveLowercase_Impl();
};

struct Wrapper
{
    DataHolder* data;
};

void* Scaleform_GFx_ASConstString_ToLowerNode(Wrapper* wrapper)
{
    DataHolder* data = wrapper->data;
    if (data->unk10 == 0)
        data->Scaleform_GFx_ASStringNode_ResolveLowercase_Impl();

    data = wrapper->data;
    if (data->unk10 != 0)
        return data->unk10;

    return (uint8_t*)data->unk08 + 0x40;
}

// @f4 0x1421acdb0  Scaleform/gfx/GFx_ASString.cpp:212
namespace ns_Scaleform_GFx_ASConstString_TruncateWhitespaceNode {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421acdb0
extern "C" int strncmp(const char* a, const char* b, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
inline int __cdecl SFstrncmp(const char* ws1, const char* ws2, UPInt size)
{
    return strncmp(ws1, ws2, size);
}
}
namespace Scaleform {
class String
{
};
class StringDataPtr
{
public:
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    StringDataPtr GetTruncateWhitespace() const;
    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
            (other.pStr == pStr ||
            (pStr && other.pStr && SFstrncmp(pStr, other.pStr, Size) == 0)));
    }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    ASStringManager*   GetManager() const
    {
        return pManager;
    }
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    const char* ToCStr() const          { return pNode->pData; }
    unsigned    GetSize() const         { return pNode->Size; }
    ASStringNode*       GetNode() const    { return pNode; }
    ASStringManager*    GetManager() const { return pNode->GetManager(); }
    ASStringNode*   TruncateWhitespaceNode() const;
};
template<class C>
class ASStringNodeHashFunc
{
};
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
public:
    ASStringNode*  CreateStringNode(const char* pstr, UPInt length);
};
}}
namespace Scaleform { namespace GFx {
ASStringNode* ASConstString::TruncateWhitespaceNode() const
{
    const StringDataPtr s(ToCStr(), GetSize());
    StringDataPtr ts = s.GetTruncateWhitespace();
    if (ts == s)
        return GetNode();
    return GetManager()->CreateStringNode(ts.ToCStr(), ts.GetSize());
}
}}
}   // namespace ns_Scaleform_GFx_ASConstString_TruncateWhitespaceNode

// @f4 0x1421ace40  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodeHashFunc {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual void ContainsBlockImpl() = 0;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl() = 0;
    virtual void TryAllocateImpl() = 0;
    virtual void GetName() = 0;
    virtual void Allocate() = 0;
    virtual void Deallocate() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void TotalSize() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void ShouldTrySmallBlockPools() = 0;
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
struct ASStringNode {
    uint8_t unk00[0x1c];
    uint32_t HashFlags;
};
template <class C>
class ASStringNodeHashFunc {
public:
    __forceinline uint64_t operator()(const C& data) const {
        return data->HashFlags;
    }
};
}

typedef GFx::ASStringNode* ValT;
typedef GFx::ASStringNodeHashFunc<ValT> HashT;
typedef HashsetEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorLH<ValT, 0x144>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ace40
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
    info.StatId = 0x144;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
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
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodeHashFunc
