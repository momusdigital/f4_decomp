// Functions of Scaleform/gfx/GFx_ResourceHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>

// @f4 0x1421ecf10  Scaleform/gfx/GFx_ResourceHandle.cpp:97
namespace ns_Scaleform_GFx_ResourceBinding_GetResourceData_Locked {
namespace Scaleform {
namespace GFx {

class Resource {
public:
    void AddRef();
    void Release();
};

class ResourceBinding;

struct ResourceBindData {
    ResourceBindData() : resource(nullptr), binding(nullptr) {}
    ResourceBindData(const ResourceBindData& other) : resource(nullptr) { *this = other; }
    ~ResourceBindData()
    {
        if (resource)
            resource->Release();
    }

    ResourceBindData& operator=(const ResourceBindData& other)
    {
        if (other.resource)
            other.resource->AddRef();
        if (resource)
            resource->Release();
        resource = other.resource;
        binding = other.binding;
        return *this;
    }

    Resource* resource;
    ResourceBinding* binding;
};

class ResourceBinding {
public:
    void GetResourceData_Locked(ResourceBindData* result, unsigned int index) const;

private:
    class LockGuard {
    public:
        explicit LockGuard(CRITICAL_SECTION& section) : lock(section) { EnterCriticalSection(&lock); }
        ~LockGuard() { LeaveCriticalSection(&lock); }

    private:
        CRITICAL_SECTION& lock;
    };

    void* owner;
    volatile unsigned int resourceCount;
    const ResourceBindData* volatile data;
    mutable CRITICAL_SECTION lock;
};

// src: PC_PDB_2019 0x1421ecf10
void ResourceBinding::GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const
{
    LockGuard guard(lock);
    *pdata = index < resourceCount ? data[index] : ResourceBindData();
}

}
}
}   // namespace ns_Scaleform_GFx_ResourceBinding_GetResourceData_Locked

// @f4 0x1421ed020  Scaleform/gfx/GFx_ResourceHandle.cpp:53
namespace ns_Scaleform_GFx_ResourceBinding_SetBindData {
// src: PC_PDB_2019 0x1421ed020 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, virtual slots, helpers)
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

    // src: PDB 1.10.155 (AllocInHeap, Free)
    class Memory
    {
    public:
        static void* AllocInHeap(MemoryHeap* heap, unsigned __int64 size) { return heap->Alloc(size, 0); }
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock, Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, default constructor, destructor, copy assignment)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        const Ptr& operator=(const Ptr& other)
        {
            if (other.pObject)
            {
                other.pObject->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = other.pObject;
            return *this;
        }

        T* pObject;
    };

    // a placement construction of each element in turn
    template <class T>
    inline void ConstructArray(void* memory, unsigned __int64 count)
    {
        T* item = static_cast<T*>(memory);
        for (unsigned __int64 i = 0; i < count; ++i, ++item)
        {
            ::new (item) T();
        }
    }

    // the destructor of each element in turn
    template <class T>
    inline void DestructArray(T* items, unsigned __int64 count)
    {
        for (unsigned __int64 i = 0; i < count; ++i, ++items)
        {
            items->~T();
        }
    }

    namespace GFx
    {
        class ResourceBinding;

        // src: PDB 1.10.155 (class; AddRef and Release from the shared symbol map)
        class Resource
        {
        public:
            void AddRef();
            void Release();
        };

        // src: PDB 1.10.155 (members, constructors, assignment)
        struct ResourceBindData
        {
            ResourceBindData() { pBinding = 0; }
            ResourceBindData(const ResourceBindData& other)
            {
                pResource = other.pResource;
                pBinding = other.pBinding;
            }
            ResourceBindData& operator=(const ResourceBindData& other)
            {
                pResource = other.pResource;
                pBinding = other.pBinding;
                return *this;
            }

            Ptr<Resource> pResource;
            ResourceBinding* pBinding;
        };

        // src: PDB 1.10.155 (members, volatile where the PDB declares them so)
        class ResourceBinding
        {
        public:
            void SetBindData(unsigned int index, const ResourceBindData& bd);

            MemoryHeap* pHeap;
            volatile unsigned int ResourceCount;
            ResourceBindData* volatile pResources;
            Lock ResourceLock;
            volatile bool Frozen;
            uint8_t unknown048[0x8];
        };

        void ResourceBinding::SetBindData(unsigned int index, const ResourceBindData& bd)
        {
            Lock::Locker lock(&ResourceLock);

            // grow in steps of 16 entries
            unsigned int size = (index + 1 + 15) & ~15u;

            if (size > ResourceCount)
            {
                if (!pResources)
                {
                    pResources = static_cast<ResourceBindData*>(
                        Memory::AllocInHeap(pHeap, size * sizeof(ResourceBindData)));
                    ConstructArray<ResourceBindData>(pResources, size);
                    ResourceCount = size;
                }
                else
                {
                    ResourceBindData* grown = static_cast<ResourceBindData*>(
                        Memory::AllocInHeap(pHeap, size * sizeof(ResourceBindData)));
                    ConstructArray<ResourceBindData>(grown, size);

                    for (unsigned int i = 0; i < ResourceCount; i++)
                    {
                        grown[i] = pResources[i];
                    }

                    DestructArray<ResourceBindData>(pResources, ResourceCount);
                    Memory::Free(pResources);
                    pResources = grown;
                    ResourceCount = size;
                }
            }

            pResources[index] = bd;
        }
    }
}
}   // namespace ns_Scaleform_GFx_ResourceBinding_SetBindData
