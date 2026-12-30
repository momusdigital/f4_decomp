// Functions of Scaleform/gfx/GFx_FontResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x142305410  Scaleform/kernel/sf_hash.h:741
#pragma push_macro("SF_HASHNODE_ASSIGN_DECLARED")
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ResourceId_GFx_FontResource {
#define SF_HASHNODE_ASSIGN_DECLARED

// src: PC_PDB_2019 0x142305410
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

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
#ifdef SF_HASHNODE_ASSIGN_DECLARED
    HashNode& operator=(const HashNode& src);
#endif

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
    bool IsEmpty() const { return NextInChain == -2; }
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
    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement((long*)&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile int RefCount;
            char Data[1];
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned int Id;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        class Resource
        {
        public:
            void AddRef();
            void Release();
        };

        class ResourceBindData;
        class ImageResource : public Resource
        {
        };

        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer,
                RH_Index
            };

            ResourceHandle(const ResourceHandle& src)
            {
                HType = src.HType;
                pResource = src.pResource;
                if (HType == RH_Pointer && pResource)
                    pResource->AddRef();
            }
            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            HandleType HType;
            union
            {
                Resource* pResource;
                unsigned int BindIndex;
            };
        };

        template <class T>
        class ResourcePtr : public ResourceHandle
        {
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType KeyType;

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
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ResourceId_GFx_FontResource
#pragma pop_macro("SF_HASHNODE_ASSIGN_DECLARED")

// @f4 0x1423058f0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ResourceId_GFx_FontResource_2 {
// src: PC_PDB_2019 0x1423058f0
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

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
    void operator=(const NodeRef& src);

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
    bool IsEmpty() const { return NextInChain == -2; }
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
    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement((long*)&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile int RefCount;
            char Data[1];
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned int Id;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        class Resource
        {
        public:
            void AddRef();
            void Release();
        };

        class ResourceBindData;
        class ImageResource : public Resource
        {
        };

        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer,
                RH_Index
            };

            ResourceHandle(const ResourceHandle& src)
            {
                HType = src.HType;
                pResource = src.pResource;
                if (HType == RH_Pointer && pResource)
                    pResource->AddRef();
            }
            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            HandleType HType;
            union
            {
                Resource* pResource;
                unsigned int BindIndex;
            };
        };

        template <class T>
        class ResourcePtr : public ResourceHandle
        {
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType::NodeRef KeyType;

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
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ResourceId_GFx_FontResource_2

// @f4 0x1423066e0  Scaleform/gfx/GFx_FontResource.cpp:205
namespace ns_Scaleform_GFx_FontData_ctor_char {
typedef unsigned __int64 Scaleform_UPInt;

// strcpy_s (the game calls it through this unnamed CRT thunk)
extern "C" int strcpy_s_2(char* dest, Scaleform_UPInt size, const char* src);

// Scaleform::Render::Font vftable
extern const void* const Scaleform_Render_Font_vftable[];
// Scaleform::GFx::FontData vftable
extern const void* const Scaleform_GFx_FontData_vftable[];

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
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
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

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class K, class V>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class FontCacheHandle;

        template <class T>
        class AtomicValueBase
        {
        public:
            AtomicValueBase() {}
            volatile T Value;
        };

        template <class T>
        class AtomicPtrE : public AtomicValueBase<T*>
        {
        public:
            AtomicPtrE() { this->Value = 0; }
        };

        class FontCacheHandleRef
        {
        public:
            FontCacheHandleRef() : pFont(0) {}

            AtomicPtrE<FontCacheHandle> pFontHandle;
            void* pFont;
        };

        // The game's Render::Font vftable (Scaleform_Render_Font_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) Font : public RefCountBase<Font, 75>
        {
        public:
            Font(unsigned fontFlags = 0)
                : Ascent((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_Font_vftable, 0.0f)), Descent(0), Leading(0), Flags(fontFlags), LowerCaseTop(0), UpperCaseTop(0)
            {
            }

            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            short LowerCaseTop;
            short UpperCaseTop;
            FontCacheHandleRef hRef;
        };
    }

    namespace GFx
    {
        class TextureGlyphData;
        class ShapeDataBase;

        // The game's FontData vftable (Scaleform_GFx_FontData_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) FontData : public Render::Font
        {
        public:
            enum
            {
                FF_NotResolved = 0x2000
            };

            struct AdvanceEntry;
            struct KerningPair;

            FontData(const char* name, unsigned fontFlags);

            char* Name;
            Ptr<TextureGlyphData> pTGData;
            ArrayLH<Ptr<ShapeDataBase>, 261> Glyphs;
            HashLH<unsigned short, unsigned short> CodeTable;
            ArrayLH<AdvanceEntry, 261> AdvanceTable;
            HashLH<KerningPair, float> KerningPairs;
        };

        // src: PC_PDB_2019 0x1423066e0
        FontData::FontData(const char* name, unsigned fontFlags)
            : Render::Font(fontFlags), Name((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_FontData_vftable, (char*)0))
        {
            UPInt len = strlen(name) + 1;
            Name = (char*)Scaleform_Memory_pGlobalHeap->Alloc(len, 0);
            if (Name)
                strcpy_s_2(Name, strlen(name) + 1, name);
            Flags |= FF_NotResolved;
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontData_ctor_char

// @f4 0x142306be0  Scaleform/gfx/GFx_FontResource.cpp:1726
namespace ns_Scaleform_GFx_GFxSystemFontResourceKey_ctor {
// Scaleform::GFx::GFxSystemFontResourceKey vftable
extern const void* const Scaleform_GFx_GFxSystemFontResourceKey_vftable[];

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
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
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

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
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
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        String(const char* data);
        ~String() { GetData()->Release(); }

        void operator=(const String& src);
        String ToLower() const;

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    namespace GFx
    {
        class FontProvider : public RefCountVImpl
        {
        };

        enum
        {
            FF_CreateFont_Mask = 0x3
        };

        // The game's GFxSystemFontResourceKey vftable (Scaleform_GFx_GFxSystemFontResourceKey_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) GFxSystemFontResourceKey : public RefCountBase<GFxSystemFontResourceKey, 261>
        {
        public:
            GFxSystemFontResourceKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider);

            Ptr<FontProvider> pFontProvider;
            String FontName;
            unsigned CreateFontFlags;
        };

        // src: PC_PDB_2019 0x142306be0
        GFxSystemFontResourceKey::GFxSystemFontResourceKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider)
            : pFontProvider((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_GFxSystemFontResourceKey_vftable, (FontProvider*)0))
        {
            FontName = String(pname).ToLower();
            CreateFontFlags = fontFlags & FF_CreateFont_Mask;
            pFontProvider = pfontProvider;
        }
    }
}
}   // namespace ns_Scaleform_GFx_GFxSystemFontResourceKey_ctor

// @f4 0x142306d60  Scaleform/gfx/GFx_FontResource.cpp:35
namespace ns_Scaleform_GFx_TextureGlyphData_ctor_GFx_FontResource {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x142306d60
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
class Stat
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
class SysAlloc : public SysAllocBase
{
};
template<class A, class B>
class SysAllocBase_SingletonSupport : public B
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
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        ;
    inline operator C* () const            ;
};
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T>
class ConstructorCPP
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_CPP : AllocatorBaseGH<SID>, ConstructorCPP<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    void Resize(UPInt newSize);
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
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
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    HashSetBase() : pTable(0)                       {   }
    template<class CRef>
    void Set(void* pmemAddr, const CRef& key);
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
    ConstIterator   Begin() const   { return const_cast<SelfType*>(this)->Begin();     }
    ConstIterator   End() const     { return const_cast<SelfType*>(this)->End();   }
private:
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(this, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
    };
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   Begin() const        { return mHash.Begin(); }
    inline ConstIterator   End() const          { return mHash.End();   }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    template <typename T>
    class Matrix3x4Ref: public Matrix3x4<T>, public RefCountBase<Matrix3x4<T>, Stat_Default_Mem>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform {
namespace GFx {
    class ImageResource;
}
}
namespace Scaleform { namespace Render {
class RenderTargetData;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class GradientRecord
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::NonlocalCloneArg;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class Entry
{
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
enum StateType
{
    State_None,
    State_BlendMode,
    State_Scale9,
    State_Filter,
    State_MaskNode,
    State_ViewMatrix3D,
    State_ProjectionMatrix3D,
    State_UserData,
    State_OrigScale9Parent,
    State_Internal_MaskOwner,
    State_OrigNodeBounds,
    State_Type_Count
};
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeNodeArray
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform { namespace Render {
enum RenderBufferType
{
    RBuffer_None,
    RBuffer_Default,
    RBuffer_User,
    RBuffer_Temporary,
    RBuffer_Texture,
    RBuffer_DepthStencil,
    RBuffer_UserDepthStencil
};
}}
namespace Scaleform { namespace Render {
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class ResourceKey
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceLib : public RefCountBase<ResourceLib, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class FileOpenerBase : public State
{
};
class URLBuilder : public State
{
};
class FontPackParams : public State
{
public:
    struct TextureConfig
    {
        int     NominalSize;
        int     PadPixels;
        int     TextureWidth, TextureHeight;
    };
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding;
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
};
template<class C>
class ResourcePtr : public ResourceHandle
{
};
struct ResourceBindData
{
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
    Ptr<Image>  pImage;
    RectF       UvBounds;
    PointF      UvOrigin;
};
}}
namespace Scaleform {
namespace GFx {
using Render::TextureGlyph;
class TextureGlyphData : public RefCountBaseNTS<TextureGlyphData, StatMD_Fonts_Mem>
{
public:
    typedef FontPackParams::TextureConfig TextureConfig;
private:
    typedef HashLH<ResourceId, ResourcePtr<ImageResource>,
        FixedSizeHash<ResourceId>, StatMD_Fonts_Mem >  ImageResourceHash;
    TextureConfig           PackTextureConfig;
    ArrayLH<TextureGlyph, StatMD_Fonts_Mem>   TextureGlyphs;
    ImageResourceHash       GlyphsTextures;
    bool                    FileCreation;
public:
    TextureGlyphData(const TextureGlyphData& orig);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
class FmtResource
{
};
class Formatter : public FmtResource
{
};
}
namespace Scaleform { namespace GFx {
TextureGlyphData::TextureGlyphData(const TextureGlyphData& orig)
: PackTextureConfig(orig.PackTextureConfig), FileCreation(orig.FileCreation)
{
    TextureGlyphs.Resize(orig.TextureGlyphs.GetSize());
    for (UPInt i = 0, n = orig.TextureGlyphs.GetSize(); i < n; ++i)
    {
        TextureGlyphs[i] = orig.TextureGlyphs[i];
    }
    ImageResourceHash::ConstIterator iter = orig.GlyphsTextures.Begin();
    for (; iter != orig.GlyphsTextures.End(); ++iter)
    {
        GlyphsTextures.Set(iter->First, iter->Second);
    }
}
}}
}   // namespace ns_Scaleform_GFx_TextureGlyphData_ctor_GFx_FontResource

// @f4 0x142309b20  Scaleform/gfx/GFx_FontResource.cpp:1802
namespace ns_Scaleform_GFx_FontResource_CreateFontResource {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void ReleaseOnFree(void* ptr);
    virtual void* Alloc(size_t size, const void* info);
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();

    volatile int RefCount;
};

// Owning pointer: adopts a new object's reference and releases it at scope end.
template <class C>
class Ptr
{
public:
    explicit Ptr(C* object) : pObject(object) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

namespace Render {
class Font : public RefCountVImpl
{
};
}  // namespace Render

namespace GFx {

class FontProvider : public RefCountVImpl
{
public:
    virtual Render::Font* CreateFont(const char* pname, unsigned fontFlags);
};

class ResourceLib;

class Resource
{
public:
    virtual ~Resource();
    void Release();

    volatile int RefCount;
    ResourceLib* pLib;
};

class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(void* hdata);
        virtual void Release(void* hdata);
    };

    ResourceKey(KeyInterface* pki, void* hk);
    ~ResourceKey()
    {
        if (pKeyInterface)
            pKeyInterface->Release(hKey);
    }

    KeyInterface* pKeyInterface;
    void* hKey;
};

class ResourceLib
{
public:
    enum ResolveState
    {
        RS_Unbound,
        RS_Available,
        RS_WaitingResolve,
        RS_NeedsResolve,
        RS_Error
    };

    class ResourceSlot : public RefCountVImpl
    {
    public:
        void Resolve(Resource* pres);
        void CancelResolve(const char* perrorMessage);
    };

    class BindHandle
    {
    public:
        BindHandle() : State(RS_Unbound), pResource(0) {}
        ~BindHandle()
        {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
                pSlot->Release();
        }

        void ResolveResource(Resource* pres) { pSlot->Resolve(pres); }
        void CancelResolve(const char* perrorMessage) { pSlot->CancelResolve(perrorMessage); }
        Resource* WaitForResolve();

        ResolveState State;
        union
        {
            Resource* pResource;
            ResourceSlot* pSlot;
        };
    };
};

class ResourceWeakLib : public ResourceLib
{
public:
    ResolveState BindResourceKey(BindHandle* phandle, const ResourceKey& k);
};

// Key data of a system font resource: the font name, its flags and the provider that creates it.
class GFxSystemFontResourceKey : public RefCountVImpl
{
public:
    GFxSystemFontResourceKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider);

    static ResourceKey CreateKey(const char* pname, unsigned fontFlags, FontProvider* pfontProvider);

    const char* pFontName;
    unsigned FontFlags;
    FontProvider* pFontProvider;
};

class FontResource : public Resource
{
public:
    FontResource(Render::Font* pfont, const ResourceKey& key);

    static FontResource* CreateFontResource(const char* pname, unsigned fontFlags, FontProvider* pprovider,
                                            ResourceWeakLib* plib);

    Render::Font* pFont;
    void* pBinding;
    ResourceKey FontKey;
    unsigned short LowerCaseTop;
    unsigned short UpperCaseTop;
    unsigned HandlerArrayFlag;
};

}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;                          // Memory::pGlobalHeap
extern Scaleform::GFx::ResourceKey::KeyInterface GFxSystemFontResourceKeyInterface_Instance;      // system font key interface

namespace Scaleform {
namespace GFx {

inline ResourceKey GFxSystemFontResourceKey::CreateKey(const char* pname, unsigned fontFlags,
                                                       FontProvider* pfontProvider)
{
    Ptr<GFxSystemFontResourceKey> pdata(
        new (Scaleform_Memory_pGlobalHeap->Alloc(sizeof(GFxSystemFontResourceKey), 0))
            GFxSystemFontResourceKey(pname, fontFlags, pfontProvider));
    return ResourceKey(&GFxSystemFontResourceKeyInterface_Instance, pdata.GetPtr());
}

// src: PC_PDB_2019 0x142309b20
// Finds or creates the shared resource for a system font, creating the font through the provider when the
// library has no resolved entry for it yet.
FontResource* FontResource::CreateFontResource(const char* pname, unsigned fontFlags, FontProvider* pprovider,
                                               ResourceWeakLib* plib)
{
    ResourceKey fontKey = GFxSystemFontResourceKey::CreateKey(pname, fontFlags, pprovider);
    ResourceLib::BindHandle bh;
    FontResource* pfontRes = 0;

    if (plib->BindResourceKey(&bh, fontKey) == ResourceLib::RS_NeedsResolve) {
        Ptr<Render::Font> pfont(pprovider->CreateFont(pname, fontFlags));
        if (pfont)
            pfontRes = new (Scaleform_Memory_pGlobalHeap->Alloc(sizeof(FontResource), 0)) FontResource(pfont, fontKey);
        if (pfontRes)
            bh.ResolveResource(pfontRes);
        else
            bh.CancelResolve("");
    } else {
        pfontRes = static_cast<FontResource*>(bh.WaitForResolve());
    }
    return pfontRes;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontResource_CreateFontResource

// @f4 0x14230a4f0  Scaleform/gfx/GFx_FontResource.cpp:886
namespace ns_Scaleform_GFx_FontData_GetCharRanges {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.cpp:885 (FontData::GetCharRanges)
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.h:218 (FontData), :287 (CodeTableType), Src/Kernel/SF_Array.h (ArrayDataBase, ArrayData, Array, ArrayDefaultPolicy), Src/Kernel/SF_Alg.h (QuickSort/QuickSortSliced), Src/Kernel/SF_Hash.h (HashIdentityLH, HashsetCachedEntry, iterators)
// src: PC_PDB_2019 0x14230a4f0

namespace Scaleform {

typedef size_t    UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned char  UInt8;
typedef unsigned short UInt16;
typedef unsigned long  UInt32;
typedef long           SInt32;

enum StatBasicValues
{
    StatGroup_Default = 0,
    Stat_Mem = StatGroup_Default + 1,
    Stat_Default_Mem = Stat_Mem + 1,
    StatGroup_Core = 16
};
enum StatGroup
{
    StatGroup_Renderer = 1 << 6,
    StatGroup_RenderGen = 2 << 6,
    StatGroup_GFxFontCache = 3 << 6,
    StatGroup_GFxMovieData = 4 << 6,
    StatGroup_GFxMovieView = 5 << 6,
    StatGroup_GFxRenderCache = 6 << 6,
    StatGroup_GFxPlayer = 7 << 6,
    StatGroup_GFxIME = 8 << 6,
    StatGroup_GFxAmp = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
    Stat_DebugHUD_Mem,
    Stat_DebugTracker_Mem,
    Stat_StatBag_Mem
};

// GFx MovieData stat ids (StatMD_Fonts_Mem = 261 in the game's numbering).
namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Fonts_Mem = StatMD_Default + 1
};
}

template <class T> struct IdentityHash {};
template <class C, class HashF> struct HashNode {};

template <class T> class ConstructorMov
{
public:
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void Destruct(T* p) { p->~T(); }
    static bool IsMovable() { return true; }
};
template <class T> class ConstructorPOD
{
public:
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *p = source; }
    static void DestructArray(T* p, UPInt count) {}
};

class SysAllocPaged;
struct AllocInfo
{
    AllocInfo() {}
    AllocInfo(int, int, int) {}
};

// MemoryHeap: GetCharRanges frees the ranges buffer through the font heap's vtable; Free is slot 0x60.
class MemoryHeap
{
public:
    struct HeapDesc {};
    struct LimitHandler {};
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};

class Memory
{
public:
    static MemoryHeap* Scaleform_Memory_pGlobalHeap;
    static void* Alloc(UPInt size, const AllocInfo& info);
    static void* Realloc(void* p, UPInt newSize);
    static void  Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy // src: Kernel/SF_Array.h:33
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {} // src: Kernel/SF_Array.h:36
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

template <int SID = Stat_Default_Mem> class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void* Alloc(const void*, UPInt size, const char*, unsigned) { return Memory::Alloc(size, AllocInfo(StatId, 0, 0)); }
    static void* Realloc(void* p, UPInt newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
    static void  Free(void* p) { if (p) Memory::Free(p); }
};
template <int SID = Stat_Default_Mem> class AllocatorBaseLH { public: enum { StatId = SID }; };
template <int SID = Stat_Default_Mem> class AllocatorBaseDH { public: enum { StatId = SID }; };

template <class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template <class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template <class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template <class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};

// ArrayDataBase: Reserve is an out-of-line game function (0x142310530); only declared here.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;
    typedef SizePolicy SizePolicyType;
    ArrayDataBase() : Data(0), Size(0), Policy() {}
    ~ArrayDataBase() { Allocator::DestructArray(Data, Size); Allocator::Free(Data); }
    UPInt GetCapacity() const { return Policy.GetCapacity(); }
    void  Reserve(const void* pheapAddr, UPInt newCapacity);
    void  ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType* Data;
    UPInt      Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef ArrayData<T, Allocator, SizePolicy>     SelfType;
    void PushBack(const typename BaseType::ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;
    UPInt GetSize() const { return Data.Size; }
    ValueType& operator[](UPInt index) { return Data.Data[index]; }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
protected:
    ArrayDataT Data;
};

template <class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy >
class Array : public ArrayBase< ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase< ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > BaseType;
    typedef T ValueType;
};

namespace Alg {
template <typename T> void Swap(T& a, T& b) { T temp(a); a = b; b = temp; } // src: Kernel/SF_Alg.h:28
// @f4-second-body 0x142304dd0
// src: Kernel/SF_Alg.h:168
template <class ArrayT, class Less>
void QuickSortSliced(ArrayT& arr, UPInt start, UPInt end, Less less)
{
    enum { Threshold = 9 };
    if (end - start < 2) return;
    SPInt  stack[80];
    SPInt* top   = stack;
    SPInt  base  = (SPInt)start;
    SPInt  limit = (SPInt)end;
    for (;;)
    {
        SPInt len = limit - base;
        SPInt i, j, pivot;
        if (len > Threshold)
        {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);
            i = base + 1;
            j = limit - 1;
            if (less(arr[j], arr[i])) Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i])) Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base])) Swap(arr[j], arr[base]);
            for (;;)
            {
                do i++; while (less(arr[i], arr[base]));
                do j--; while (less(arr[base], arr[j]));
                if (i > j) break;
                Swap(arr[i], arr[j]);
            }
            Swap(arr[base], arr[j]);
            if (j - base > limit - i)
            {
                top[0] = base; top[1] = j; base = i;
            }
            else
            {
                top[0] = i; top[1] = limit; limit = j;
            }
            top += 2;
        }
        else
        {
            j = base;
            i = j + 1;
            for (; i < limit; j = i, i++)
            {
                for (; less(arr[j + 1], arr[j]); j--)
                {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) break;
                }
            }
            if (top > stack)
            {
                top -= 2;
                base = top[0];
                limit = top[1];
            }
            else break;
        }
    }
}
template <class ArrayT, class Less>
void QuickSort(ArrayT& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
} // namespace Alg

// ---- Hash (FontData::CodeTable = HashIdentityLH<UInt16,UInt16,StatMD_Fonts_Mem>) ----
// The inlined iterator scans a table of uncached entries: SPInt NextInChain (== -2 empty),
// then the value. Entry stride is 0x10 in the game (HashsetEntry<HashNodePair>, uncached).
template <class C, class HashF>
struct HashsetEntry
{
    SPInt NextInChain;
    C     Value;
    bool  IsEmpty() const { return NextInChain == -2; }
};

template <class C, class U, class HashF>
struct HashNodePair
{
    C First;
    U Second;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
struct HashSetBase
{
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    struct TableType { UPInt EntryCount; UPInt SizeMask; };
    TableType* pTable;
    Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }
    const Entry& E(UPInt index) const { return *(((Entry*)(pTable + 1)) + index); }

    struct ConstIterator
    {
        const C* operator->() const { return &pHash->E(Index).Value; }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }
        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd()) return true;
            return (pHash == it.pHash) && (Index == it.Index);
        }
        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }
        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}
        const SelfType* GetContainer() const { return pHash; }
        SPInt GetIndex() const { return Index; }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };

    struct Iterator : public ConstIterator
    {
        C& operator*() const { return const_cast<SelfType*>(pHash)->E(Index).Value; }
        C* operator->() const { return &(operator*()); }
        Iterator() : ConstIterator(0, 0) {}
        Iterator(const SelfType* h, SPInt index) : ConstIterator(h, index) {}
    };

    // Non-const Begin: the scan (Kernel/SF_Hash.h:631). The const overloads slice
    // the non-const Iterator result down to ConstIterator (Kernel/SF_Hash.h:646).
    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return Iterator(this, (SPInt)i0);
    }
    Iterator End() { return Iterator(0, 0); }
    ConstIterator Begin() const { return const_cast<SelfType*>(this)->Begin(); }
    ConstIterator End() const { return const_cast<SelfType*>(this)->End(); }
    UPInt GetSize() const { return pTable ? pTable->EntryCount : 0; }
};

template <class C, class U, int SID, class HashF = IdentityHash<C> >
struct HashIdentityLH
{
    typedef HashNodePair<C, U, HashF> NodeType;
    typedef HashsetEntry<NodeType, HashF> EntryType;
    typedef HashSetBase<NodeType, HashF, HashF, AllocatorLH<C, SID>, EntryType> HashSetType;
    HashSetType mHash;
    typedef typename HashSetType::ConstIterator ConstIterator;
    typedef typename HashSetType::Iterator Iterator;
    Iterator Begin() { return mHash.Begin(); }
    Iterator End() { return mHash.End(); }
    ConstIterator Begin() const { return mHash.Begin(); }
    ConstIterator End() const { return mHash.End(); }
    UPInt GetSize() const { return mHash.GetSize(); }
};

// @f4-second-body 0x142310530
// src: Kernel/SF_Array.h:111
template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    if (Policy.NeverShrinking() && newCapacity < GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0)
    {
        if (Data)
        {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    }
    else
    {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data)
        {
            if (Allocator::IsMovable())
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, __FILE__, __LINE__);
            }
            else
            {
                T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                UPInt i, s;
                s = (Size < newCapacity) ? Size : newCapacity;
                for (i = 0; i < s; ++i)
                {
                    Allocator::Construct(&newData[i], Data[i]);
                    Allocator::Destruct(&Data[i]);
                }
                for (i = s; i < Size; ++i)
                {
                    Allocator::Destruct(&Data[i]);
                }
                Allocator::Free(Data);
                Data = newData;
            }
        }
        else
        {
            Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
        }
        Policy.SetCapacity(newCapacity);
    }
}

} // namespace Scaleform

namespace Scaleform {

// src: Kernel/SF_String.h:617
class StringDataPtr
{
    const char* pStr;
    UPInt       Size;
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}
    StringDataPtr(const StringDataPtr& p) : pStr(p.pStr), Size(p.Size) {}
    const char* ToCStr() const { return pStr; }
    UPInt GetSize() const { return Size; }
};
// src: Kernel/SF_MsgFormat.h:1672
UPInt Format(const StringDataPtr& sink, const char* fmt, ...);

// String: returned by value from GetCharRanges (hidden out-pointer); BuildStringFromRanges fills it.
class String
{
public:
    struct DataDesc
    {
        UPInt          Size;
        volatile SInt32 RefCount;   // volatile copied from Kernel/SF_String.h:82
        char           Data[1];
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    String() : pData(0) {}
    String(const String& s) : pData(s.pData) {}
    String& operator=(const String& s) { pData = s.pData; return *this; }
    void AppendString(const char* putf8str, SPInt len = -1); // src: Kernel/SF_String.h:219
    void operator += (const char* psrc) { AppendString(psrc); } // src: Kernel/SF_String.h:304
    ~String() { if (pData) Memory::Free((void*)((UPInt)pData & ~(UPInt)3)); }
};

} // namespace Scaleform

namespace Scaleform { namespace GFx {

namespace {
struct Range { UInt16 start, end; };
struct RangeLess { bool operator()(const Range& r1, const Range& r2) const { return r1.start < r2.start; } };
}

// @f4-second-body 0x1423092c0
// src: GFx/GFx_FontResource.cpp:839
// The surviving symbol names the folded GlyphRange array; carried as Scaleform_GFx_BuildStringFromRanges
// so the call binds to that address.
static __declspec(noinline) String Scaleform_GFx_BuildStringFromRanges(const Array<Range>& ranges)
{
    String ret;
    char buff[512];
    int countPrinted = 0;
    bool lastPrinted = true;
    UInt16 start = 0;
    UPInt i = 0;
    for (; i < ranges.GetSize(); ++i)
    {
        if (i == 0)
        {
            start = ranges[i].start;
            lastPrinted = false;
        }
        else
        {
            if (ranges[i].start > ranges[i - 1].end + 1)
            {
                if (start == ranges[i - 1].end)
                    Format(StringDataPtr(buff, sizeof(buff)), "0x{0:x}", start);
                else
                    Format(StringDataPtr(buff, sizeof(buff)), "0x{0:x}-0x{1:x}", start, ranges[i - 1].end);
                lastPrinted = true;
                if (countPrinted)
                    ret += ", ";
                ret += buff;
                countPrinted++;
                if (countPrinted > 4)
                    break;
                start = ranges[i].start;
                lastPrinted = false;
            }
        }
    }
    if (!lastPrinted)
    {
        Format(StringDataPtr(buff, sizeof(buff)), "0x{0:x}-0x{1:x}", start, ranges[ranges.GetSize() - 1].end);
        if (countPrinted)
            ret += ", ";
        ret += buff;
    }
    if (i < ranges.GetSize())
        ret += " (truncated)";
    return ret;
}

class ShapeDataBase;
class TextureGlyphData;

// Scaleform::Render::Font: the polymorphic base FontData derives from. Its vptr is shared by
// FontData (single inheritance), so FontData's own members begin at 0x38 with no added vptr.
class Font
{
public:
    virtual ~Font();
private:
    char _rest[0x30];   // RefCount, Ascent/Descent/Leading/Flags, LowerCaseTop/UpperCaseTop, hRef
};

class FontData : public Font
{
public:
    typedef Scaleform::HashIdentityLH<UInt16, UInt16, StatMD_Fonts_Mem> CodeTableType;

    char*           Name;              // 0x38
    void*           pTGData;           // 0x40  Ptr<TextureGlyphData>
    struct { void* Data; UPInt Size; UPInt Policy; } Glyphs; // 0x48 ArrayLH<Ptr<ShapeDataBase>>
    CodeTableType   CodeTable;         // 0x60

    virtual String GetCharRanges() const;
};

String FontData::GetCharRanges() const
{
    Array<Range> ranges;
    CodeTableType::ConstIterator it = CodeTable.Begin();
    UInt16 rangeStart = 0, prevValue = 0;
    bool rangeStarted = false;
    while (it != CodeTable.End())
    {
        if (!rangeStarted)
        {
            rangeStart = it->First;
            rangeStarted = true;
        }
        else
        {
            if (prevValue != it->First - 1)
            {
                Range range;
                range.start = rangeStart;
                range.end = prevValue;
                ranges.PushBack(range);
                rangeStarted = false;
                continue;
            }
        }
        prevValue = it->First;
        ++it;
    }
    if (rangeStarted)
    {
        Range range;
        range.start = rangeStart;
        range.end = prevValue;
        ranges.PushBack(range);
    }
    Alg::QuickSort(ranges, RangeLess());
    return Scaleform_GFx_BuildStringFromRanges(ranges);
}

}} // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_FontData_GetCharRanges

// @f4 0x14230d7e0  Scaleform/gfx/GFx_FontResource.cpp:1446
namespace ns_Scaleform_GFx_FontDataCompactedGfx_Read {
// src: PC_PDB_2019 0x14230d7e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* fileName, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* p, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* p, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Free)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }
    };

    // src: PDB 1.10.155 (Alloc, Free)
    template <int Stat>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned int)
        {
            return Memory::Alloc(size, AllocInfo(Stat, 0, 0));
        }

        static void Free(void* memory)
        {
            // an empty array has nothing to free
            if (memory)
            {
                Memory::Free(memory);
            }
        }
    };

    // src: PDB 1.10.155 (Alloc, Free)
    template <int Stat>
    class AllocatorBaseLH
    {
    public:
        static void* Alloc(const void* pheapAddr, unsigned __int64 size, const char*, unsigned int)
        {
            return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat, 0, 0));
        }

        static void Free(void* memory) { Memory::Free(memory); }
    };

    // src: PDB 1.10.155 (Construct, ConstructArray, DestructArray)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* p, const T& source)
        {
            T* target = static_cast<T*>(p);
            *target = source;
        }
        static void ConstructArray(T*, unsigned __int64) {}
        static void DestructArray(T*, unsigned __int64) {}
    };

    template <class T, int Stat>
    struct AllocatorGH_POD : AllocatorBaseGH<Stat>, ConstructorPOD<T>
    {
    };

    template <class T, int Stat>
    struct AllocatorLH_POD : AllocatorBaseLH<Stat>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, destructor, Reserve, Resize, PushBack, operator[])
    template <class T, class Allocator>
    class ArrayUnsafeBase
    {
    public:
        ArrayUnsafeBase() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafeBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        void Reserve(unsigned __int64 cap, unsigned __int64 extraTail = 0);

        void Resize(unsigned __int64 size, unsigned __int64 extraTail = 0)
        {
            Reserve(size, extraTail);
            Size = size;
            Allocator::ConstructArray(Data, size);
        }

        void PushBack(const T& value) { Allocator::Construct(&Data[Size++], value); }
        T& operator[](unsigned __int64 index) { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Reserve)
    template <class T, class Allocator>
    inline void ArrayUnsafeBase<T, Allocator>::Reserve(unsigned __int64 cap, unsigned __int64 extraTail)
    {
        Allocator::DestructArray(Data, Size);
        if (cap > Capacity)
        {
            Allocator::Free(Data);
            Capacity = cap + extraTail;
            Data = Capacity ? (T*)Allocator::Alloc(this, Capacity * sizeof(T), 0, 0) : 0;
        }
    }

    template <class T, int Stat>
    class ArrayUnsafePOD : public ArrayUnsafeBase<T, AllocatorGH_POD<T, Stat> >
    {
    };

    template <class T, int Stat>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, Stat> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (slots, members, SetFontMetrics)
        class Font
        {
        public:
            virtual ~Font();
            virtual const char* GetName() const = 0;

            void SetFontMetrics(float leading, float ascent, float descent)
            {
                Leading = leading;
                Ascent = ascent;
                Descent = descent;
            }

            uint8_t unknown008[0x8];
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            uint8_t unknown020[0x18];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (LogParse, LogError)
        template <class T>
        class LogBase
        {
        public:
            void LogParse(const char* fmt, ...) const;
            void LogError(const char* fmt, ...) const;
        };

        // src: PDB 1.10.155 (base, ReadToBuffer)
        class Stream : public LogBase<Stream>
        {
        public:
            int ReadToBuffer(unsigned char* pdestBuf, unsigned int sz);
        };

        // src: PDB 1.10.155 (member)
        struct SWFProcessInfo
        {
            Stream Stream;
        };

        // src: PDB 1.10.155 (members, GetStream)
        class LoadProcess
        {
        public:
            Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }

            uint8_t unknown000[0x50];
            SWFProcessInfo ProcessInfo;
            uint8_t unknown051[0x3c7];
            Stream* pAltStream;
        };

        // src: PDB 1.10.155 (member)
        struct TagInfo
        {
            uint8_t unknown000[0x8];
            int TagLength;
        };

        template <class Container> class CompactedFont;

        // src: PDB 1.10.155 (members, AcquireFont, getters)
        template <>
        class CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> >
        {
        public:
            unsigned int AcquireFont(unsigned int startPos);

            float GetAscent() const { return Ascent; }
            float GetDescent() const { return Descent; }
            float GetLeading() const { return Leading; }
            unsigned int GetFontFlags() const { return Flags; }
            unsigned int GetNominalSize() const { return NominalSize; }

            uint8_t unknown000[0x40];
            unsigned int Flags;
            unsigned int NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // src: PDB 1.10.155 (base, members, Read)
        class FontDataCompactedGfx : public Render::Font
        {
        public:
            void Read(LoadProcess* p, const TagInfo& tagInfo);

            ArrayUnsafeLH_POD<unsigned char, 261> Container;
            CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> > CompactedFontValue;
        };

        void FontDataCompactedGfx::Read(LoadProcess* p, const TagInfo& tagInfo)
        {
            Stream* stream = p->GetStream();

            stream->LogParse("reading DefineCompactedFont:\n");

            // the tag holds the packed font after a 2-byte id
            int dataSize = tagInfo.TagLength - 2;
            ArrayUnsafePOD<unsigned char, 2> buffer;
            buffer.Resize(4096);
            Container.Reserve(dataSize);
            int total = 0;
            do
            {
                int wanted = (4096 < dataSize - total) ? 4096 : dataSize - total;
                int got = stream->ReadToBuffer(&buffer[0], wanted);
                total += got;
                if (got > 0)
                {
                    for (int i = 0; i < got; ++i)
                    {
                        Container.PushBack(buffer[i]);
                    }
                }
                if (got != wanted)
                {
                    stream->LogError("Could not read tag DefineCompactedFont. Broken gfx file.");
                    break;
                }
            } while (total < dataSize);

            CompactedFontValue.AcquireFont(0);
            if (CompactedFontValue.GetNominalSize() <= 0)
            {
                stream->LogError("Invalid nominal size for DefineCompactedFont, font %s. Broken gfx file.", GetName());
                SetFontMetrics(0, 960, 1024 - 960);
            }
            else
            {
                const float scale = 1024.f / CompactedFontValue.GetNominalSize();
                SetFontMetrics(CompactedFontValue.GetLeading() * scale, CompactedFontValue.GetAscent() * scale,
                               CompactedFontValue.GetDescent() * scale);
                stream->LogParse("read font \"%s\"\n", GetName());
                Flags = CompactedFontValue.GetFontFlags();
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_Read

// @f4 0x1423111c0  Scaleform/gfx/GFx_FontResource.cpp:1573
namespace ns_Scaleform_GFx_TextureGlyphBinder_Visit {
// Scaleform::GFx::TextureGlyphBinder::Visit  // src: PC_PDB_2019 0x1423111c0

namespace Scaleform {

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

    Ptr<C>& operator=(const Ptr<C>& aSrc) {
        if (aSrc.pObject)
            aSrc.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = aSrc.pObject;
        return *this;
    }

    __forceinline Ptr<C>& operator=(C* apObject) {
        if (apObject)
            apObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = apObject;
        return *this;
    }

    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render {

class Image {
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

struct TextureGlyph {
    void* pVTable;
    int RefCount;
    Ptr<Image> pImage;    // +0x10
    float UvBounds[4];    // +0x18
    float UvOrigin[2];    // +0x28
    unsigned int pad30[2];
    unsigned int BindIndex; // +0x38
};

}

namespace GFx {

class Resource {
public:
    enum ResourceType { RT_Image = 1 };

    virtual ~Resource();
    virtual void* GetKey(void* result);
    virtual unsigned int GetResourceTypeCode() const;

    void AddRef();
    void Release();

    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xFF00) >> 8); }

    int RefCount;
    void* pLib;
};

class ImageResource : public Resource {
public:
    Render::Image* GetImage() const { return pImage; }

    Render::Image* pImage; // +0x18
};

struct ResourceBindData {
    ResourceBindData() : pBinding(0) {}

    Ptr<Resource> pResource;
    struct ResourceBinding* pBinding;
};

struct ResourceBinding {
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const;

    void GetResourceData(ResourceBindData* pdata, unsigned int index) const {
        if (Frozen && index < ResourceCount)
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }

    void* pHeap;
    volatile unsigned int ResourceCount;  // +0x08
    ResourceBindData* volatile pResources; // +0x10
    char ResourceLock[0x28];
    volatile bool Frozen;        // +0x40
};

class TextureGlyphVisitor {
public:
    virtual ~TextureGlyphVisitor();
    virtual void Visit(unsigned int, Render::TextureGlyph* ptextureGlyph) = 0;
};

class TextureGlyphBinder : public TextureGlyphVisitor {
public:
    virtual void Visit(unsigned int, Render::TextureGlyph* ptextureGlyph);

    ResourceBinding* ResBinding;
};

void TextureGlyphBinder::Visit(unsigned int, Render::TextureGlyph* ptextureGlyph)
{
    if (!ptextureGlyph->pImage.GetPtr() && ptextureGlyph->BindIndex != ~0u) {
        ResourceBindData rdata;
        ResBinding->GetResourceData(&rdata, ptextureGlyph->BindIndex);
        if (rdata.pResource.GetPtr()) {
            if (rdata.pResource.GetPtr()->GetResourceType() == Resource::RT_Image) {
                ImageResource* pimageRes = (ImageResource*)rdata.pResource.GetPtr();
                ptextureGlyph->pImage = pimageRes->GetImage();
                ptextureGlyph->BindIndex = ~0u;
            }
        }
    }
}

}
}
}   // namespace ns_Scaleform_GFx_TextureGlyphBinder_Visit
