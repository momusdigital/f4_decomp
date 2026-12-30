#include "f4_common.h"

// src: PC_PDB_2019 0x1420af8c0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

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
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data_in, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(data_in);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    // src: PDB 1.10.155 (members, NodeHashF, NodeAltHashF, operator==)
    template <class Key, class Item, class Hashing>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
            template <class Arg>
            unsigned __int64 operator()(const Arg& data) const { return Hashing()(data); }
        };

        template <class Arg>
        bool operator==(const Arg& other) const { return First == other; }

        Key First;
        Item Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Node Value;
    };

    // src: PDB 1.10.155 (member, TableType, GetAlt, RemoveAlt, E, findIndexAlt, findIndexCore)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class Arg>
        const T* GetAlt(const Arg& key) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        template <class Arg>
        void RemoveAlt(const Arg& key);

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return (pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }

        template <class Arg>
        __int64 findIndexAlt(const Arg& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = AltHasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Get, Remove)
    template <class Key, class Item, class Hashing, class Allocation, class Node, class EntryType, class Container>
    class Hash
    {
    public:
        bool Get(const Key& key, Item* pvalue) const
        {
            const Node* p = mHash.GetAlt(key);
            if (p)
            {
                if (pvalue)
                {
                    *pvalue = p->Second;
                }
                return true;
            }
            return false;
        }

        void Remove(const Key& key) { mHash.RemoveAlt(key); }

        Container mHash;
    };

    template <class T, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* p) { Memory::Free(p); }
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (member, HasWeakRef, SetNotWeakRef)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                // 0x4000000: a weak proxy refers to the object
                bool HasWeakRef() const { return (RefCount & 0x4000000) != 0; }
                void SetNotWeakRef() const { RefCount &= ~0x4000000; }

                uint8_t unknown000[0x20];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (base, members, NotifyObjectDied, Release)
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void NotifyObjectDied() { pObject = 0; }
                void Release() const
                {
                    if (--RefCount == 0)
                    {
                        delete this;
                    }
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            template <int Id> class RefCountCollector;

            // src: PDB 1.10.155 (members, HandleWeakRef)
            template <>
            class RefCountCollector<328>
            {
            public:
                uint8_t unknown000[0x88];
                Hash<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*>, AllocatorGH<GASRefCountBase*, 2>,
                     HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >,
                     HashsetCachedNodeEntry<HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >,
                                            HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >::NodeHashF>,
                     HashSet<HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >,
                             HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >::NodeHashF,
                             HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >::NodeAltHashF,
                             AllocatorGH<GASRefCountBase*, 2>,
                             HashsetCachedNodeEntry<HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >,
                                                    HashNode<GASRefCountBase*, WeakProxy*, FixedSizeHash<GASRefCountBase*> >::NodeHashF> > >
                    WProxyHash;

            private:
                void HandleWeakRef(const RefCountBaseGC<328>* pcur);
            };

            void RefCountCollector<328>::HandleWeakRef(const RefCountBaseGC<328>* pcur)
            {
                if (pcur->HasWeakRef())
                {
                    // the object is going: its weak proxy, if any, learns it and is dropped
                    pcur->SetNotWeakRef();

                    WeakProxy* proxy = 0;

                    if (WProxyHash.Get((GASRefCountBase*)pcur, &proxy) && proxy)
                    {
                        proxy->NotifyObjectDied();
                        proxy->Release();
                        WProxyHash.Remove((GASRefCountBase*)pcur);
                    }
                }
            }
        }
    }
}
