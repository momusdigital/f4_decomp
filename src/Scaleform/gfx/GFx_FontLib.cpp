// Functions of Scaleform/gfx/GFx_FontLib in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "shared/ObjectSlot.h"

// @f4 0x1422e7d30  Scaleform/kernel/sf_hash.h:283
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_HashNode_AllocatorGH(uint64_t self,uint64_t pmemAddr,uint64_t *key)
{
  uint64_t bernsteinHashFunctionCIS;

  bernsteinHashFunctionCIS = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*key & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*key & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry((uint64_t)(self), (uint64_t)(pmemAddr), (uint64_t)(key), (uint64_t)(bernsteinHashFunctionCIS));
  return;
}

// @f4 0x1422e7da0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_String_NoCaseHashFunctor {
// src: PC_PDB_2019 0x1422e7da0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    //     class String;

    template <class ElemT, int StatTag>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (class String: the data word, the string data header, the size, the hash function)
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            int RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        DataDesc* GetData() const
        {
            union DataWord
            {
                DataDesc* pData;
                UPInt HeapTypeBits;
            } word;
            word.pData = pData;
            word.HeapTypeBits = word.HeapTypeBits & ~(UPInt)3;
            return word.pData;
        }
        UPInt GetSize() const { return GetData()->GetSize(); }
        operator const char*() const { return GetData()->Data; }

        void operator=(const String& src);
        bool operator==(const String& other) const { return strcmp(GetData()->Data, other.GetData()->Data) == 0; }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        // src: PDB 1.10.155 (struct, the case-insensitive hash functor)
        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS(data, size);
            }
        };

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (struct template of the library's hash node, its nested reference and functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        KeyT First;
        ValT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const ValT* pSecond;

            NodeRef(const KeyT& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const KeyT&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }
        UPInt GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return HashNode<KeyT, ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
    template <class ValT, class HashT>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

        SPInt NextInChain;
        UPInt HashValue;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
            {
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;
    };

    typedef HashNode<String, String, String::NoCaseHashFunctor> NoCaseNode;
    typedef HashSetBase<NoCaseNode, NoCaseNode::NodeHashF, NoCaseNode::NodeAltHashF,
        AllocatorGH<String, 2>, HashsetCachedNodeEntry<NoCaseNode, NoCaseNode::NodeHashF> > NoCaseSetBase;

    template void NoCaseSetBase::Set<NoCaseNode::NodeRef>(void*, const NoCaseNode::NodeRef&);
}
}   // namespace ns_Scaleform_HashSetBase_Set_String_NoCaseHashFunctor

// @f4 0x1422e7e70  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_GFx_FontLib {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

namespace Render {
class Font;
}
}

void Scaleform_RefCountImpl_AddRef(Scaleform::Render::Font* p) throw();   // RefCountVImpl::AddRef
void Scaleform_RefCountImpl_Release(Scaleform::Render::Font* p) throw();   // RefCountVImpl::Release

namespace Scaleform {

template <class C>
class Ptr
{
public:
    C* pObject;

    Ptr<C>& operator=(const Ptr<C>& src)
    {
        C* p = src.pObject;
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = src.pObject;
        return *this;
    }
};

inline UPInt SDBM_Hash(const void* dataIn, UPInt size, UPInt seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt)data[size];
    }
    return h;
}

template <class C>
class FixedSizeHash
{
public:
    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class T, int Align>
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

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    template <class CRef>
    void Set(void* pmemAddr, const CRef& key);

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }
    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    SPInt FindIndex(const C& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.pObject == key.pObject)
                return index;
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef HashSetBase<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> >, FixedSizeHash<Ptr<Render::Font> >, AllocatorGH<Ptr<Render::Font>, 2>, HashsetCachedEntry<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> > > > FontSet;

// src: PC_PDB_2019 0x1422e7e70
template <>
template <>
void FontSet::Set<Ptr<Render::Font> >(void* pmemAddr, const Ptr<Render::Font>& key)
{
    UPInt hashValue = FixedSizeHash<Ptr<Render::Font> >()(key);
    if (pTable)
    {
        SPInt index = FindIndex(key, hashValue & pTable->SizeMask);
        if (index >= 0)
        {
            E(index).Value = key;
            return;
        }
    }
    add(pmemAddr, key, hashValue);
}

}
}   // namespace ns_Scaleform_HashSetBase_Set_GFx_FontLib

// @f4 0x1422e8240  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_String_NodeRef {
namespace Scaleform
{

class String
{
public:
    struct NoCaseHashFunctor
    {
        size_t operator()(const String& key) const
        {
            return static_cast<size_t>(key.HeapTypeBits);
        }
    };

    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

    const char* ToCStr() const { return GetData()->Data; }

    bool operator==(const String& other) const
    {
        return strcmp(ToCStr(), other.ToCStr()) == 0;
    }

private:
    uintptr_t HeapTypeBits;
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return HashF()(node.First); }
    };

    struct NodeAltHashF;

    C First;
    U Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<String, String, String::NoCaseHashFunctor> StringNode;
typedef HashsetCachedNodeEntry<StringNode, StringNode::NodeHashF> StringEntry;
typedef HashSetBase<StringNode, StringNode::NodeHashF, StringNode::NodeAltHashF,
                    AllocatorGH<String, 2>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x1422e8240
template <>
template <>
intptr_t StringHashSet::findIndexCore<StringNode::NodeRef>(const StringNode::NodeRef& key, size_t hashValue) const
{
    intptr_t index = hashValue;
    const StringEntry* entry = &pTable->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == *key.pFirst)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &pTable->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_String_NodeRef

// @f4 0x1422e8330  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_String_NoCaseHashFunctor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_ctor_SF_String(void*, void*);

void* Scaleform_HashNode_ctor_String_NoCaseHashFunctor(Object2* apArg1, Object* src)
{
    Scaleform_String_ctor_SF_String(apArg1, src);
    Scaleform_String_ctor_SF_String(&apArg1->m8, &src->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_String_NoCaseHashFunctor

// @f4 0x1422e8360  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_String_NoCaseHashFunctor_NodeRef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_ctor_SF_String(void*, void*);

void* Scaleform_HashNode_ctor_String_NoCaseHashFunctor_NodeRef(Object2* apArg1, Object* src)
{
    Scaleform_String_ctor_SF_String(apArg1, src->m0);
    Scaleform_String_ctor_SF_String(&apArg1->m8, src->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_String_NoCaseHashFunctor_NodeRef

// @f4 0x1422e83b0  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_String_NoCaseHashFunctor_int64 {
namespace Scaleform {

class String
{
public:
    struct NoCaseHashFunctor {};
    String(const String& src);
    void* pData;
};

template <class C, class T, class HashF>
struct HashNode
{
    struct NodeHashF {};
    C First;
    T Second;
};

template <class C, class HashF>
struct HashsetCachedNodeEntry
{
    intptr_t NextInChain;
    uintptr_t HashValue;
    C Value;
    HashsetCachedNodeEntry(const C& key, intptr_t next);
};

typedef HashNode<String, String, String::NoCaseHashFunctor> Node;

// src: PC_PDB_2019 0x1422e83b0
template <>
HashsetCachedNodeEntry<Node, Node::NodeHashF>::HashsetCachedNodeEntry(const Node& key, intptr_t next)
    : NextInChain(next), Value(key)
{
}

}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_String_NoCaseHashFunctor_int64

// @f4 0x1422e8400  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_String_NoCaseHashFunctor_NodeRef {
// src: PC_PDB_2019 0x1422e8400
// Scaleform hash-set cached entry for a case-insensitive String -> String node, built from a node reference: stores
// the chain link and copies the referenced key and value (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, String, String::NoCaseHashFunctor> StringStringNoCaseNode;

template <>
HashsetCachedNodeEntry<StringStringNoCaseNode, StringStringNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringStringNoCaseNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_String_NoCaseHashFunctor_NodeRef

// @f4 0x1422e8450  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_String_NoCaseHashFunctor {
// src: PC_PDB_2019 0x1422e8450
// Scaleform hash-set cached entry for a case-insensitive String -> String node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, String, String::NoCaseHashFunctor> StringStringNoCaseNode;

template <>
HashsetCachedNodeEntry<StringStringNoCaseNode, StringStringNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_String_NoCaseHashFunctor

// @f4 0x1422e84c0  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_GFx_Resource_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDataDef_ctor_GFx_FontLib(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_GFx_Resource_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x1422e8500  Scaleform/gfx/GFx_FontLib.h:99
namespace ns_Scaleform_GFx_DefaultFontLibNameState_ctor {
extern uint8_t Scaleform_RefCountImplCore_vftable;
extern uint8_t Scaleform_GFx_DefaultFontLibNameState_vftable;

struct Child {
    uint64_t unk00;
    uint64_t unk08;
};

struct DefaultFontLibNameState {
    void* vptr;
    volatile uint32_t refCount;
    uint32_t unk0c;
    uint32_t SType;
    uint32_t unk14;
    Child Name;
};

void Scaleform_StringLH_ctor_SF_String(Child* child);

DefaultFontLibNameState* Scaleform_GFx_DefaultFontLibNameState_ctor(DefaultFontLibNameState* self)
{
    self->vptr = &Scaleform_RefCountImplCore_vftable;
    self->refCount = 1;
    self->SType = 0x15;
    self->vptr = &Scaleform_GFx_DefaultFontLibNameState_vftable;
    Scaleform_StringLH_ctor_SF_String(&self->Name);
    return self;
}
}   // namespace ns_Scaleform_GFx_DefaultFontLibNameState_ctor

// @f4 0x1422e85d0
// src: PC_PDB_2019 0x1422e85d0
struct StringStub
{
    unsigned char pad[8];
};

extern "C" void Scaleform_String_ctor_SF_String_2(StringStub* self);

struct FontLibStub
{
    uint64_t data;
    uint64_t sizeAndCapacity;
    uint64_t spare;
    StringStub file;
};

FontLibStub* Scaleform_GFx_FontLibImpl_ctor(FontLibStub* self)
{
    self->data = 0;
    self->sizeAndCapacity = 0;
    self->spare = 0;
    Scaleform_String_ctor_SF_String_2(&self->file);
    return self;
}

// @f4 0x1422e8610
namespace ns_Scaleform_HashNode_dtor_String {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* refCounted);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct FontMapNode
{
    void* entry;
    void* hashLink;
};

void Scaleform_HashNode_dtor_String(FontMapNode* object)
{
    void* hashLink = object->hashLink;
    uintptr_t alignedBits = (uintptr_t)hashLink & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(alignedBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060((void*)alignedBits);
    void* entry = object->entry;
    uintptr_t entryBits = (uintptr_t)entry & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(entryBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060((void*)entryBits);
}
}   // namespace ns_Scaleform_HashNode_dtor_String

// @f4 0x1422e8660  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry {
class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern void* Scaleform_Memory_pGlobalHeap;

struct RefBlock {
    uint64_t unk00;
    long refCount;
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t refA;
    uint64_t refB;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_HashSetBase_dtor_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefBlock* refB = (RefBlock*)(slot.refB & ~(uint64_t)3);
                if (_InterlockedDecrement(&refB->refCount) == 0)
                    ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(refB);

                RefBlock* refA = (RefBlock*)(slot.refA & ~(uint64_t)3);
                if (_InterlockedDecrement(&refA->refCount) == 0)
                    ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(refA);

                slot.key = -2;
            }
        }
        if (*self)
            ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry

// @f4 0x1422e8730  Scaleform/gfx/GFx_FontLib.h:100
namespace ns_Scaleform_GFx_DefaultFontLibNameState_dtor {
extern void* Scaleform_GFx_DefaultFontLibNameState_vftable;
extern void* Scaleform_GFx_State_vftable;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImplCore_dtor(void* self);

struct DefaultFontLibNameState
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t Name;
};

void Scaleform_GFx_DefaultFontLibNameState_dtor(DefaultFontLibNameState* self)
{
    uint64_t* ref = (uint64_t*)((uintptr_t)self->Name & ~(uintptr_t)3);
    self->vtable = &Scaleform_GFx_DefaultFontLibNameState_vftable;

    if (_InterlockedDecrement((long*)((char*)ref + 8)) == 0)
    {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)mgr;
        ((void(__fastcall*)(void*))vtbl[12])(mgr);
    }

    self->vtable = &Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_GFx_DefaultFontLibNameState_dtor

// @f4 0x1422e8780  Scaleform/gfx/GFx_FontLib.cpp:60
namespace ns_Scaleform_GFx_FontLib_dtor {
struct FontLib;
struct MemoryHeap;

struct FontLib
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
extern unsigned char Scaleform_GFx_FontLib_vftable[];
void Scaleform_RefCountImplCore_dtor(FontLib*);
void Scaleform_GFx_FontLibImpl_dtor(void*);

void Scaleform_GFx_FontLib_dtor(FontLib* apArg1)
{
    void* value = apArg1->m18;
    apArg1->m0 = Scaleform_GFx_FontLib_vftable;
    if (value != 0)
    {
        Scaleform_GFx_FontLibImpl_dtor(value);
        Scaleform_Memory_pGlobalHeap->vf12(value);
    }
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_FontLib_dtor

// @f4 0x1422e87e0
namespace ns_Scaleform_GFx_FontLibImpl_dtor {
struct FontLibImpl;
struct Object2;
struct MemoryHeap;
struct Object4;

struct FontLibImpl
{
    void* FontMovies_Data_Data; // +0x0
    unsigned __int64 FontMovies_Data_Size; // +0x8
    uint8_t pad10[0x8];
    void* FileToSubstitute; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object4
{
    void* m0; // +0x0
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_Resource_Release(void*);

void Scaleform_GFx_FontLibImpl_dtor(FontLibImpl* apArg1)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->FileToSubstitute) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    unsigned __int64 value2 = apArg1->FontMovies_Data_Size;
    void* value4 = (uint8_t*)apArg1->FontMovies_Data_Data + (apArg1->FontMovies_Data_Size - 1) * 8;
    Object4* cur = (Object4*)value4;
    unsigned __int64 cur2 = value2;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur->m0);
        }
        cur = (Object4*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    if (apArg1->FontMovies_Data_Data != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->FontMovies_Data_Data);
    }
}
}   // namespace ns_Scaleform_GFx_FontLibImpl_dtor

// @f4 0x1422e8860  Scaleform/gfx/GFx_FontLib.cpp:108
namespace ns_Scaleform_GFx_FontLib_FontResult_dtor {
void Scaleform_GFx_Resource_Release(void* ptr);

struct FontResult
{
    void* first;
    void* second;
};

void Scaleform_GFx_FontLib_FontResult_dtor(FontResult* self)
{
    if (self->first)
        Scaleform_GFx_Resource_Release(self->first);
    if (self->second)
        Scaleform_GFx_Resource_Release(self->second);
}
}   // namespace ns_Scaleform_GFx_FontLib_FontResult_dtor

// @f4 0x1422e8890
namespace ns_Scaleform_HashNode_operator_assign_String_NoCaseHashFunctor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_operator_assign_SF_String(void*, void*);

void* Scaleform_HashNode_operator_assign_String_NoCaseHashFunctor(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_operator_assign_SF_String(apArg1, apArg2);
    Scaleform_String_operator_assign_SF_String(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_String_NoCaseHashFunctor

// @f4 0x1422e88c0  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_String_NoCaseHashFunctor_NodeRef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_operator_assign_SF_String(void*, void*);

void Scaleform_HashNode_operator_assign_String_NoCaseHashFunctor_NodeRef(Object2* apArg1, Object* src)
{
    Scaleform_String_operator_assign_SF_String(apArg1, src->m0);
    Scaleform_String_operator_assign_SF_String(&apArg1->m8, src->m8);
}
}   // namespace ns_Scaleform_HashNode_operator_assign_String_NoCaseHashFunctor_NodeRef

// @f4 0x1422e8940
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_String_NoCaseHashFunctor {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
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
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };
}

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };

        struct NoCaseHashFunctor
        {
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        void* Scaleform_HashNode_scalar_deleting_dtor_String_NoCaseHashFunctor(unsigned int flags);

        String First;   // 00
        String Second;  // 08
    };

    // Q14: the compiler-generated scalar deleting destructor, written by hand.
    // src: PC_PDB_2019 0x1422e8940
    template <class C, class U, class HashF>
    void* HashNode<C, U, HashF>::Scaleform_HashNode_scalar_deleting_dtor_String_NoCaseHashFunctor(unsigned int flags)
    {
        Second.~String();
        First.~String();
        if (flags & 1)
            operator delete(this);
        return this;
    }

    template struct HashNode<String, String, String::NoCaseHashFunctor>;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_String_NoCaseHashFunctor

// @f4 0x1422e89b0
namespace ns_Scaleform_GFx_DefaultFontLibNameState_scalar_deleting_dtor {
struct DataDesc
{
    uint64_t Size;
    long RefCount;
};

struct DefaultFontLibNameState
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    DataDesc* Name;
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
    virtual void unk60(void* p);
};

extern void* Scaleform_GFx_DefaultFontLibNameState_vftable;
extern void* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_GFx_State_vftable;
void Scaleform_RefCountImplCore_dtor(void*);

DefaultFontLibNameState* Scaleform_GFx_DefaultFontLibNameState_scalar_deleting_dtor(DefaultFontLibNameState* state, int flags)
{
    DataDesc* block = state->Name;
    block = reinterpret_cast<DataDesc*>(reinterpret_cast<uintptr_t>(block) & ~(uintptr_t)3);
    state->vtable = &Scaleform_GFx_DefaultFontLibNameState_vftable;

    if (_InterlockedDecrement(&block->RefCount) == 0)
    {
        MemoryHeap* allocator = *reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap);
        allocator->unk60(block);
    }

    state->vtable = &Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(state);

    if (flags & 1)
    {
        MemoryHeap* allocator = *reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap);
        allocator->unk60(state);
    }

    return state;
}
}   // namespace ns_Scaleform_GFx_DefaultFontLibNameState_scalar_deleting_dtor

// @f4 0x1422e8a20
namespace ns_Scaleform_GFx_FontLib_scalar_deleting_dtor {
extern void* Scaleform_GFx_FontLib_vftable;
extern void* Scaleform_GFx_State_vftable;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_FontLibImpl_dtor(void* state);
void Scaleform_RefCountImplCore_dtor(void* state);

struct FontLib
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* child;
};

FontLib* Scaleform_GFx_FontLib_scalar_deleting_dtor(FontLib* state, int flags)
{
    void* child = state->child;
    state->vtable = &Scaleform_GFx_FontLib_vftable;
    if (child != 0)
    {
        Scaleform_GFx_FontLibImpl_dtor(child);
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, child);
    }
    state->vtable = &Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(state);
    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(manager);
        reinterpret_cast<void (*)(void*, void*)>(vtbl[0x60 / 8])(manager, state);
    }
    return state;
}
}   // namespace ns_Scaleform_GFx_FontLib_scalar_deleting_dtor

// @f4 0x1422e8aa0
namespace ns_Scaleform_GFx_FontLibImpl_scalar_deleting_dtor {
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
void Scaleform_GFx_FontLibImpl_dtor(void*, int);

void* Scaleform_GFx_FontLibImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_FontLibImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontLibImpl_scalar_deleting_dtor

// @f4 0x1422e8ae0  Scaleform/gfx/GFx_FontLib.cpp:65
namespace ns_Scaleform_GFx_FontLib_AddFontsFrom {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_Resource_AddRef(uint64_t);
extern void Scaleform_GFx_Resource_Release(uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDataDef(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_FontLib_AddFontsFrom(int64_t self,int64_t md,bool pin)
{
  int64_t value1;
  int64_t *value2;

  if ((*(int64_t *)(self + 0x18) != 0) && (md != 0)) {
    value1 = *(int64_t *)(*(int64_t *)(md + 0x38) + 0x18);
    if (value1 != 0) {
      Scaleform_GFx_Resource_AddRef((uint64_t)(value1));
    }
    value2 = *(int64_t **)(self + 0x18);
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDataDef((uint64_t)(value2), (uint64_t)(value2), (uint64_t)(value2[1] + 1));
    value2 = (int64_t *)(*value2 + (value2[1] + -1) * 8);
    if (value2 != (int64_t *)0x0) {
      if (value1 != 0) {
        Scaleform_GFx_Resource_AddRef((uint64_t)(value1));
      }
      *value2 = value1;
    }
    if (value1 != 0) {
      Scaleform_GFx_Resource_Release((uint64_t)(value1));
    }
    if ((pin != '\0') && (value2 = *(int64_t **)(md + 0x10), value2 != (int64_t *)0x0)) {
      ((Callback2V)(*(uint64_t *)(*value2 + 0x10)))((uint64_t)(value2), (uint64_t)(md));
    }
  }
  return;
}
}   // namespace ns_Scaleform_GFx_FontLib_AddFontsFrom

// @f4 0x1422e8bf0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_String_NoCaseHashFunctor_AllocatorGH {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_String_NoCaseHashFunctor_AllocatorGH(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_String_NoCaseHashFunctor_AllocatorGH

// @f4 0x1422e8c40  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry {
class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern void* Scaleform_Memory_pGlobalHeap;

struct RefBlock {
    uint64_t unk00;
    long refCount;
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint64_t refA;
    uint64_t refB;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_HashSetBase_Clear_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefBlock* refB = (RefBlock*)(slot.refB & ~(uint64_t)3);
                if (_InterlockedDecrement(&refB->refCount) == 0)
                    ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(refB);

                RefBlock* refA = (RefBlock*)(slot.refA & ~(uint64_t)3);
                if (_InterlockedDecrement(&refA->refCount) == 0)
                    ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(refA);

                slot.key = -2;
            }
        }
        if (*self)
            ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedNodeEntry

// @f4 0x1422e8d00  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_String_NoCaseHashFunctor {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* refCounted);
};

struct Entry
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    void* unknown010;
    void* unknown018;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_String_NoCaseHashFunctor(Entry* object)
{
    void* node = object->unknown018;
    uintptr_t nodeBits = (uintptr_t)node & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(nodeBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060((void*)nodeBits);

    void* otherNode = object->unknown010;
    uintptr_t otherBits = (uintptr_t)otherNode & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(otherBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060((void*)otherBits);

    object->unknown000 = (uint64_t)-2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_String_NoCaseHashFunctor

// @f4 0x1422e8d60  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Construct_Ptr_MovieDataDef {
void Scaleform_GFx_Resource_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct_Ptr_MovieDataDef(ReferenceHolder* p, ReferenceHolder* source)
{
    if (p == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        Scaleform_GFx_Resource_AddRef(value);
    p->unknown000 = source->unknown000;
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_Ptr_MovieDataDef

// @f4 0x1422e91c0  Scaleform/gfx/GFx_FontLib.cpp:288
namespace ns_Scaleform_GFx_StateBag_GetDefaultFontLibName {
struct StateBag {
    virtual void GetStateBagImpl() = 0;
    virtual void unk08() = 0;
    virtual void SetState() = 0;
    virtual void* GetStateAddRef(int index) = 0;
    void* GetDefaultFontLibName();
};

void* Scaleform_RefCountImpl_Release(void* obj);

void* StateBag::GetDefaultFontLibName()
{
    void* result = GetStateAddRef(0x15);
    if (result != 0) {
        uint64_t flags = *(uint64_t*)((char*)result + 0x18) & 0xfffffffffffffffc;
        Scaleform_RefCountImpl_Release(result);
        return (void*)(flags + 0xc);
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetDefaultFontLibName

// @f4 0x1422e94e0  Scaleform/gfx/GFx_FontLib.cpp:242
namespace ns_Scaleform_GFx_FontLib_LoadFonts {
struct ChainNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ChainNode* next;
};

struct Middle {
    uint8_t pad[0x120];
    ChainNode* head;
};

struct Element {
    uint8_t pad[0x40];
    Middle* middle;
};

struct FontLibImpl {
    Element** FontMovies_Data_Data;
    uint64_t FontMovies_Data_Size;
};

struct FontLib {
    uint8_t pad[0x18];
    FontLibImpl* array;
    void LoadFonts(void* context);
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForLoadFinish(void* object);
void Scaleform_HashSetBase_Set_GFx_FontLib(void* context, void* contextAgain, void* data);

void FontLib::LoadFonts(void* fonts)
{
    if (array == 0)
        return;

    for (uint32_t i = 0; i < array->FontMovies_Data_Size; ++i)
    {
        Element* element = array->FontMovies_Data_Data[i];
        Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForLoadFinish(element->middle);
        ChainNode* node = element->middle->head;
        while (node != 0)
        {
            Scaleform_HashSetBase_Set_GFx_FontLib(fonts, fonts, &node->unk08);
            node = node->next;
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontLib_LoadFonts

// @f4 0x1422e9590  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Ptr_MovieDataDef {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDataDef(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayBase_PushBack_Ptr_MovieDataDef(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDataDef(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_GFx_Resource_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Ptr_MovieDataDef

// @f4 0x1422e95f0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Ptr_MovieDataDef {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDataDef(Object* object, Object* target, uint64_t count);
void Scaleform_GFx_Resource_AddRef(void* source);

void Scaleform_ArrayData_PushBack_MovieDataDef(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDataDef(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_GFx_Resource_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Ptr_MovieDataDef

// @f4 0x1422e9650  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_MovieDataDef {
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
class MovieDataDef;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422e9650
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDataDef>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDataDef>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::MovieDataDef>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::MovieDataDef>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_MovieDataDef

// @f4 0x1422e96f0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDataDef {
namespace Scaleform {

typedef size_t UPInt;

namespace GFx {
class Resource {
public:
    void Release();
};
class MovieDataDef : public Resource {
};
} // namespace GFx

template <class C>
class Ptr {
public:
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }

    C* pObject;
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorGH {
    static void DestructArray(T* first, UPInt count) {
        first += count - 1;
        for (UPInt i = 0; i < count; ++i, --first) {
            first->~T();
        }
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x1422e96f0
template void ArrayDataBase<Ptr<GFx::MovieDataDef>, AllocatorGH<Ptr<GFx::MovieDataDef>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, UPInt newSize);

} // namespace Scaleform
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_MovieDataDef

// @f4 0x1422e97a0  Scaleform/kernel/sf_hash.h:1295
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_String_AllocatorGH(void*, void*, void*);

void Scaleform_Hash_Set_String(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    Scaleform_HashSetBase_Set_String_AllocatorGH(apArg1, apArg1, &tmp);
}

// @f4 0x1422e97d0  Scaleform/gfx/GFx_FontLib.cpp:278
namespace ns_Scaleform_GFx_StateBag_SetDefaultFontLibName {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1422e97d0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_GFx_DefaultFontLibNameState_vftable[];
uint8_t* Scaleform_StringLH_ctor_SF_String(uint8_t*);
void Scaleform_RefCountImpl_Release(uint8_t*);
void Scaleform_String_operator_assign_char(uint8_t*, uint8_t*);

struct Vol_0_uint64_t
{
    uint64_t volatile f;
};

void Scaleform_GFx_StateBag_SetDefaultFontLibName(uint8_t* self, uint8_t* defaultFontLib)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x20, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        ((Vol_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)Scaleform_RefCountImplCore_vftable;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x8) = 1;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)Scaleform_GFx_DefaultFontLibNameState_vftable;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x10) = 0x15;
        Scaleform_StringLH_ctor_SF_String((uint8_t*)(r2 + (uint64_t)0x18));
        Scaleform_String_operator_assign_char((uint8_t*)(r2 + (uint64_t)0x18), defaultFontLib);
        v0 = r2;
    } else {
        v0 = 0;
    }
    ((void (*)(uint8_t*, uint32_t, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x10))(self, 0x15, v0);
    if ((v0 != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)v0);
        return;
    } else {
        return;
    }
}
}   // namespace ns_Scaleform_GFx_StateBag_SetDefaultFontLibName

// @f4 0x1422e9890  Scaleform/gfx/GFx_FontLib.cpp:92
namespace ns_Scaleform_GFx_FontLib_FontResult_SetResult {
namespace Scaleform { namespace GFx {

class Resource
{
public:
    void AddRef() throw();
    void Release() throw();
};

class MovieDef : public Resource {};
class FontResource : public Resource {};

class FontLib
{
public:
    class FontResult
    {
    public:
        void SetResult(MovieDef* pmovieDef, FontResource* pfont);

        MovieDef* pMovieDef;            // 0x00
        FontResource* pFontResource;    // 0x08
    };
};

// src: PC_PDB_2019 0x1422e9890
void FontLib::FontResult::SetResult(MovieDef* pmovieDef, FontResource* pfont)
{
    if (pmovieDef)
        pmovieDef->AddRef();
    if (pfont)
        pfont->AddRef();
    if (pMovieDef)
        pMovieDef->Release();
    if (pFontResource)
        pFontResource->Release();
    pMovieDef = pmovieDef;
    pFontResource = pfont;
}

} }
}   // namespace ns_Scaleform_GFx_FontLib_FontResult_SetResult

// @f4 0x142b243a0  Scaleform/kernel/sf_hash.h:518
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_FontLib()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
