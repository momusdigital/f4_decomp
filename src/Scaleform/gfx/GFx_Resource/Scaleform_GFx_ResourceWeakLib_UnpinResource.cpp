#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// EnterCriticalSection / LeaveCriticalSection import slots
extern "C" void(__stdcall* imp_EnterCriticalSection)(CRITICAL_SECTION*);
extern "C" void(__stdcall* imp_LeaveCriticalSection)(CRITICAL_SECTION*);

// Scaleform::GFx::ResourceWeakLib vftable (no symbol-map name)
extern const void* const Scaleform_GFx_ResourceWeakLib_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // stand-in: only the free slot (0x60) is reached here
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
    // stand-in: only the layout is reached here
    class RefCountImplCore
    {
    public:
        virtual void vf00();

        volatile int RefCount;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        ~Lock();
        void DoLock() { imp_EnterCriticalSection(&cs); }
        void Unlock() { imp_LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    template <class T, int SID>
    struct AllocatorGH
    {
    };

    template <class C, class HashF>
    class HashsetEntry
    {
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct EntryType
        {
            SPInt NextInChain;
            C Value;
        };

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
            EntryType Entries[1];
        };

        template <class K>
        __declspec(noalias) void RemoveAlt(const K& key) throw();

        template <class K>
        const C* Get(const K& key) const
        {
            const SPInt index = findIndex(key);
            if (index >= 0)
                return &pTable->Entries[index].Value;
            return 0;
        }

        template <class K>
        SPInt findIndex(const K& key) const
        {
            if (!pTable)
                return -1;
            const UPInt hashValue = HashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            const UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

    private:
        template <class K>
        __declspec(noalias) SPInt findIndexCore(const K& key, UPInt hashValue) const;
        template <class CRef>
        __declspec(noalias) void add(void* pheapAddr, const CRef& key, UPInt hashValue);

    public:
        TableType* pTable;
    };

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

    namespace GFx
    {
        class ResourceLib;
        class Resource;

        // stand-in: only the release notification (slot 1) is reached here
        class ResourceLibBase
        {
        public:
            virtual void vf00();
            virtual void RemoveResourceOnRelease(Resource* pres) throw();
        };

        class Resource
        {
        public:
            virtual ~Resource() throw();

            void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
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

            void Destroy()
            {
                if (pLib)
                {
                    pLib->RemoveResourceOnRelease(this);
                    pLib = 0;
                }
                delete this;
            }

            volatile long RefCount;
            ResourceLibBase* pLib;
        };


        // stand-in: only the virtual release (slot 8) is reached here
        class ResourceBinding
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
            virtual void Release();
        };

        // stand-in: a cached-entry hash of resource keys to resources
        class ResourceHash
        {
        public:
            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                void Clear() { NextInChain = -2; }

                SPInt NextInChain;
                UPInt HashValue;
                void* Key;
                Resource* pResource;
            };

            struct TableType
            {
                UPInt EntryCount;
                UPInt SizeMask;
                Entry Entries[1];
            };

            class ConstIterator
            {
            public:
                ConstIterator() : pHash(0), Index(0) {}
                ConstIterator(const ResourceHash* phash, SPInt index) : pHash(phash), Index(index) {}

                bool IsEnd() const { return pHash == 0 || pHash->pTable == 0 || Index > (SPInt)pHash->pTable->SizeMask; }
                const Entry& operator*() const { return pHash->E(Index); }
                void operator++()
                {
                    if (Index <= (SPInt)pHash->pTable->SizeMask)
                    {
                        Index++;
                        while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                            Index++;
                    }
                }

                const ResourceHash* pHash;
                SPInt Index;
            };

            ~ResourceHash() { Clear(); }

            Entry& E(UPInt index) const { return pTable->Entries[index]; }

            ConstIterator Begin() const
            {
                if (pTable == 0)
                    return ConstIterator(0, 0);
                UPInt i = 0;
                while (i <= pTable->SizeMask && E(i).IsEmpty())
                    ++i;
                return ConstIterator(this, i);
            }

            void Clear()
            {
                if (pTable)
                {
                    for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
                    {
                        Entry* e = &E(i);
                        if (!e->IsEmpty())
                            e->Clear();
                    }
                    if (pTable)
                        Scaleform_Memory_pGlobalHeap->Free(pTable);
                    pTable = 0;
                }
            }

            TableType* pTable;
        };

        class ResourceLib;
    }

    namespace GFx
    {
        class ResourceLib : public RefCountImplCore
        {
        public:
            struct ResourcePtrHashFunc
            {
                UPInt operator()(const Resource* p) const { return (((UPInt)p) >> 6) ^ (UPInt)p; }
            };

            void* pWeakLib;
            HashSetBase<Resource*, ResourcePtrHashFunc, ResourcePtrHashFunc, AllocatorGH<Resource*, 2>, HashsetEntry<Resource*, ResourcePtrHashFunc> > PinSet;
        };

        class ResourceWeakLib : public RefCountImplCore
        {
        public:
            virtual void PinResource(Resource* pres);
            virtual void UnpinResource(Resource* pres);

            ResourceLib* pStrongLib;
            Lock ResourceLock;
            ResourceHash Resources;
            Ptr<ResourceBinding> pBinding;
        };

        // src: PC_PDB_2019 0x142129350
        void ResourceWeakLib::UnpinResource(Resource* pres)
        {
            Lock::Locker lock(&ResourceLock);
            if (pStrongLib)
            {
                Resource* p = pres;
                pStrongLib->PinSet.RemoveAlt(pres);
                if (_InterlockedDecrement(&p->RefCount) == 0)
                    pres->Destroy();
            }
        }
    }
}
