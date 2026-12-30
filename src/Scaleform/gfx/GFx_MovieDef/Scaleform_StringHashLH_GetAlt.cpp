#include "f4_common.h"

// src: PC_PDB_2019 0x1421edfc0
// Scaleform StringHashLH<ResourceHandle, NoCaseHashFunctor>::GetAlt<String::NoCaseKey> (const): looks the name up
// case-insensitively; when found, optionally copies the resource handle out (adjusting resource references) and
// returns true, otherwise returns false.

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    struct NoCaseKey
    {
        const String* pStr;
    };

protected:
    void* pData;
};

class StringLH : public String
{
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
    void Release();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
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

    template <class K>
    const C* GetAlt(const K& key) const
    {
        __int64 index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const;

    TableType* pTable;
};

template <class U, int SID, class HashF, class HashNode, class Entry>
class StringHashLH
{
public:
    template <class K>
    bool GetAlt(const K& key, U* pvalue) const;

    HashSetBase<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, AllocatorLH<U, SID>, Entry> mHash;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;
typedef HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;

template <>
template <>
bool StringHashLH<GFx::ResourceHandle, 2, String::NoCaseHashFunctor, ResourceNode, ResourceEntry>::GetAlt<
    String::NoCaseKey>(const String::NoCaseKey& key, GFx::ResourceHandle* pvalue) const
{
    const ResourceNode* p = mHash.GetAlt(key);
    if (p)
    {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}
