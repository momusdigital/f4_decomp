#include "f4_common.h"

// src: PC_PDB_2019 0x1420a03e0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, members Data, Size and Policy)
    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, member pNode, the constructors from a node and from another string, the destructor,
        // GetHash, operator==)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            unsigned GetHash() const { return pNode->HashFlags & 0x00FFFFFFu; }
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount); the reference count and state word follows a gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface and Uri, GetKind, GetHash)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        bool operator==(const Namespace& other) const { return (Uri == other.Uri) && (Kind == other.Kind); }
                        int GetKind() const { return static_cast<int>(Kind); }
                        unsigned GetHash() const { return (Uri.GetHash() << 2) ^ GetKind(); }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        unsigned char unknown030[0x8];
                    public:
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject, the default constructor, the copy constructor, the
            // destructor, GetPtr, operator*, AddRef, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                SPtr(const SPtr& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }                T* operator->() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Namespaces, GetNamespaces)
            class NamespaceSet : public GASRefCountBase
            {
            public:
                typedef ArrayLH<SPtr<Instances::fl::Namespace>, 328, ArrayDefaultPolicy> TContainer;

                const TContainer& GetNamespaces() const { return Namespaces; }

                TContainer Namespaces;
            };

            // src: PDB 1.10.155 (class, kind and flags; the conversion to a string)
            class Value
            {
            public:
                operator ASString() const { return ASString(pStr); }

                unsigned int Flags;
                unsigned char unknown004[4];
                unsigned __int64 Bonus;
                ASStringNode* pStr;
                unsigned __int64 unknown018;
            };

            // src: PDB 1.10.155 (class, members Kind, Obj and Name; IsMultiname, GetName, GetNamespace, GetNamespaceSet)
            class Multiname
            {
            public:
                bool IsMultiname() const { return (Kind & 3) == 2; }
                const Value& GetName() const { return Name; }
                Instances::fl::Namespace& GetNamespace() const { return *static_cast<Instances::fl::Namespace*>(Obj.GetPtr()); }
                NamespaceSet& GetNamespaceSet() const { return *static_cast<NamespaceSet*>(Obj.GetPtr()); }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (class template, member pTable, the table header, the entries with their cached hash)
            template <class KeyT, class ValT, class HashFn>
            class HashDH
            {
            public:
                struct Node
                {
                    KeyT First;
                    ValT Second;

                    bool operator==(const KeyT& key) const { return First == key; }
                };

                struct Entry
                {
                    __int64 NextInChain;
                    unsigned __int64 HashValue;
                    Node Value;

                    bool IsEmpty() const { return NextInChain == -2; }
                };

                struct TableType
                {
                    unsigned __int64 EntryCount;
                    unsigned __int64 SizeMask;
                };

                ValT* Get(const KeyT& key)
                {
                    Node* p = GetAlt(key);
                    if (p)
                        return &p->Second;
                    return 0;
                }

            private:
                Node* GetAlt(const KeyT& key) const
                {
                    __int64 index = findIndexAlt(key);
                    if (index >= 0)
                        return &E(index).Value;
                    return 0;
                }

                __int64 findIndexAlt(const KeyT& key) const
                {
                    if (pTable == 0)
                        return -1;
                    unsigned __int64 hashValue = HashFn()(key) & pTable->SizeMask;
                    return findIndexCore(key, hashValue);
                }

                __int64 findIndexCore(const KeyT& key, unsigned __int64 hashValue) const
                {
                    unsigned __int64 index = hashValue;
                    const Entry* e = &E(index);

                    if (e->IsEmpty() || (e->HashValue != index))
                        return -1;

                    while (1)
                    {
                        if (e->HashValue == hashValue && e->Value == key)
                            return index;

                        index = e->NextInChain;
                        if (index == (unsigned __int64)-1)
                            break;

                        e = &E(index);
                    }
                    return -1;
                }

                Entry& E(unsigned __int64 index) const { return *(((Entry*)(pTable + 1)) + index); }

                TableType* pTable;
            };

            // src: PDB 1.10.155 (class template, member Entries and the two lookups)
            template <class ValT, int Tag>
            class MultinameHash
            {
            public:
                ValT* Get(const ASString& name, const Instances::fl::Namespace& ns);
                ValT* Get(const Multiname& mn);

            private:
                struct Key
                {
                    ASString Name;
                    SPtr<const Instances::fl::Namespace> pNs;

                    Key(const ASString& name, const Instances::fl::Namespace* ns) : Name(name), pNs(ns) { }
                    Key(const Key& other) : Name(other.Name), pNs(other.pNs) { }

                    bool operator==(const Key& other) const { return (Name == other.Name) && (*pNs == *other.pNs); }

                    struct HashFunctor
                    {
                        unsigned __int64 operator()(const Key& key) const { return key.Name.GetHash() ^ key.pNs->GetHash(); }
                    };
                };

                HashDH<Key, ValT, typename Key::HashFunctor> Entries;
            };

            // src: PC_PDB_2019 0x1420a02b0 (function name, parameter names)
            // @f4-second-body 0x1420a02b0
            // The class (or nothing) registered under one name in one namespace
            template <>
            ClassTraits::Traits** MultinameHash<ClassTraits::Traits*, 329>::Get(const ASString& name, const Instances::fl::Namespace& ns)
            {
                return Entries.Get(Key(name, &ns));
            }

            // written after the Scaleform GFx 4.3 source: a plain name looks in its one namespace; a name with a namespace
            // set tries each namespace of the set in turn until one finds the class
            template <>
            ClassTraits::Traits** MultinameHash<ClassTraits::Traits*, 329>::Get(const Multiname& mn)
            {
                if (!mn.IsMultiname())
                {
                    return Get(mn.GetName(), mn.GetNamespace());
                }

                const NamespaceSet::TContainer& nsArray = mn.GetNamespaceSet().GetNamespaces();

                ClassTraits::Traits** found = 0;
                const unsigned __int64 size = nsArray.GetSize();
                for (unsigned __int64 i = 0; !found && i < size; ++i)
                {
                    found = Get(mn.GetName(), *nsArray[i]);
                }
                return found;
            }
        }
    }
}
