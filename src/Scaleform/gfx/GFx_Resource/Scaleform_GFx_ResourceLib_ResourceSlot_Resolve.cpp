#include "f4_common.h"
#include <intrin.h>
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"

// Win32 (declared by hand: the build has no Windows SDK headers)
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

// src: PC_PDB_2019 0x1421290c0 (Scaleform/GFx/GFx_Resource.cpp)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (Win32 Mutex: a critical section)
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

class Event
{
public:
    void SetEvent() throw();
};

template <class T, int SID> struct AllocatorGH {};

// src: Scaleform SDK (HashsetCachedEntry: chain link, cached hash, value)
template <class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

// src: Scaleform SDK (HashSetBase, reduced to the lookup this function uses)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    template <class K> C* GetAlt(const K& key)
    {
        SPInt index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

private:
    template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const throw();

    template <class K> SPInt findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }

    TableType* pTable;
};

namespace GFx {

class ResourceLibBase;

class Resource
{
public:
    virtual ~Resource();

    void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
    void SetOwnerResourceLib(ResourceLibBase* plib) { pLib = plib; }

    volatile long RefCount;
    ResourceLibBase* pLib;
};

class ResourceKey
{
public:
    typedef void* KeyHandle;

    class KeyInterface
    {
    public:
        virtual ~KeyInterface();
        virtual void AddRef(KeyHandle hdata);
        virtual void Release(KeyHandle hdata);
        virtual const char* GetKeyType(KeyHandle hdata) const;
        virtual UPInt GetHashCode(KeyHandle hdata) const throw();
    };

    UPInt GetHashCode() const
    {
        return pKeyInterface ? pKeyInterface->GetHashCode(hKeyData) : 0;
    }

    KeyInterface* pKeyInterface;
    KeyHandle hKeyData;
};

class ResourceLib;

class ResourceWeakLib
{
public:
    struct ResourceNode
    {
        enum NodeType { Node_Resource, Node_Slot };

        struct HashOp
        {
            UPInt operator()(const ResourceKey& key) const { return key.GetHashCode(); }
        };

        NodeType Type;
        union
        {
            Resource* pResource;
            void* pResolver;
        };
    };

    void* vtable;
    volatile long RefCount;
    ResourceLibBase* pStrongLib;
    Mutex ResourceLock;
    HashSetBase<ResourceNode, ResourceNode::HashOp, ResourceNode::HashOp, AllocatorGH<ResourceNode, 2>, HashsetCachedEntry<ResourceNode, ResourceNode::HashOp> > Resources;
};

class ResourceLib
{
public:
    class ResourceSlot
    {
    public:
        enum ResolveState { Resolve_InProgress, Resolve_Success, Resolve_Fail };

        void Resolve(Resource* pres);

        void* vtable;
        volatile long RefCount;
        ResourceWeakLib* pLib;
        volatile ResolveState State;
        Resource* pResource;
        ResourceKey Key;
        void* ErrorMessage;
        Event ResolveComplete;
    };
};

void ResourceLib::ResourceSlot::Resolve(Resource* pres)
{
    Mutex::Locker lock(&pLib->ResourceLock);

    pres->AddRef();
    pResource = pres;
    State = Resolve_Success;

    ResourceWeakLib::ResourceNode* pnode = pLib->Resources.GetAlt(Key);
    pnode->pResource = pres;
    pnode->Type = ResourceWeakLib::ResourceNode::Node_Resource;
    pres->SetOwnerResourceLib((ResourceLibBase*)pLib);

    ResolveComplete.SetEvent();
}

}
}
