// Functions of Scaleform/gfx/GFx_FontMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdarg.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <d3d11.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/TableType.h"
#include "shared/HandleManager.h"
#include "shared/RefObject.h"

// @f4 0x1422e3f30  Scaleform/kernel/sf_stringhash.h:146
namespace ns_Scaleform_StringLH_HashNode_operator_eq_FontMap {
// src: PC_PDB_2019 0x1422e3f30

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

namespace GFx {

// Maps a font name to the font resource created for it.
class FontMap {
public:
    struct MapEntry {
        void* pFont;   // +0x00
        void* pExtra;  // +0x08
    };
};

}  // namespace GFx

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_StringLH_HashNode_operator_eq_FontMap

// @f4 0x1422e4030  Scaleform/kernel/sf_hash.h:283
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_FontMap(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_FontMap(uint64_t self,uint64_t pmemAddr,uint64_t *key)
{
  uint64_t bernsteinHashFunctionCIS;

  bernsteinHashFunctionCIS = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*key & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*key & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_FontMap((uint64_t)(self), (uint64_t)(pmemAddr), (uint64_t)(key), (uint64_t)(bernsteinHashFunctionCIS));
  return;
}

// @f4 0x1422e40c0  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_FontMap {
struct Container {
    uint8_t* data;
};

int64_t Scaleform_HashSetBase_findIndexAlt_FontMap(Container* self);

void* Scaleform_HashSetBase_GetAlt_FontMap(Container* self)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_FontMap(self);
    if (index >= 0)
        return self->data + (index * 5) * 8 + 0x20;
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_FontMap

// @f4 0x1422e40f0  Scaleform/kernel/sf_stringhash.h:272
namespace ns_Scaleform_StringHashLH_GetAlt_FontMap {
struct Container;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct LocalContainer
{
    Object* data;
};
int64_t Scaleform_HashSetBase_findIndexAlt_FontMap(Container*);

void* Scaleform_StringHashLH_GetAlt_GFx(LocalContainer* container)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_FontMap((Container*)container);
    if (index >= 0)
    {
        Object* entry = &container->data[index];
        uint8_t* field = (uint8_t*)entry + 0x20;
        if (field != 0)
            return field + 8;
    }
    return 0;
}
}   // namespace ns_Scaleform_StringHashLH_GetAlt_FontMap

// @f4 0x1422e4140  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_FontMap {
// src: PC_PDB_2019 0x1422e4140
//
// Hash set insert for the font-name map: hashes the entry's name case-insensitively, looks the entry
// up through the cached-hash table, rewrites the value in place when present and otherwise adds it.

namespace Scaleform
{

class String
{
public:
	static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
													 unsigned __int64 seed = 5381);

	void operator=(const String& src);

	struct DataDesc
	{
		unsigned __int64 Size;	// 0x00
		int RefCount;			// 0x08
		char Data[1];			// 0x0C

		unsigned __int64 GetSize() const
		{
			return Size & ~(unsigned __int64(1) << (sizeof(unsigned __int64) * 8 - 1));
		}
	};

	union DataDescUnion
	{
		DataDesc* pData;
		unsigned __int64 HeapTypeBits;
	};

	DataDesc* GetData() const
	{
		DataDescUnion u;
		u.pData = pData;
		u.HeapTypeBits = (u.HeapTypeBits & ~(unsigned __int64)3);
		return u.pData;
	}

	unsigned __int64 GetSize() const
	{
		return GetData()->GetSize();
	}

	operator const char*() const
	{
		return GetData()->Data;
	}

	// Case-insensitive hash functor used by the string-keyed tables.
	struct NoCaseHashFunctor
	{
		unsigned __int64 operator()(const String& data) const
		{
			unsigned __int64 size = data.GetSize();
			return String::BernsteinHashFunctionCIS(data, size);
		}
	};

	union
	{
		DataDesc* pData;		// 0x00
		unsigned __int64 HeapTypeBits;
	};
};

class StringLH : public String
{
public:
	void operator=(const String& src)
	{
		String::operator=(src);
	}
};

namespace GFx
{

class FontMap
{
public:
	enum MapFontFlags
	{
		MFF_Original = 0x0000
	};

	class MapEntry
	{
	public:
		String Name;			// 0x00
		float ScaleFactor;		// 0x08
		MapFontFlags Flags;		// 0x0C

		MapEntry& operator=(const MapEntry& src)
		{
			Name = src.Name;
			ScaleFactor = src.ScaleFactor;
			Flags = src.Flags;
			return *this;
		}
	};
};

}	// namespace GFx

template <class U, class HashF>
struct StringLH_HashNode
{
	StringLH First;	// 0x00
	U Second;		// 0x08

	struct NodeRef
	{
		const String* pFirst;	// 0x00
		const U* pSecond;		// 0x08

		NodeRef(const String& f, const U& s) : pFirst(&f), pSecond(&s) { }
		NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) { }

		unsigned __int64 GetHash() const
		{
			return HashF()(*pFirst);
		}

		operator const String&() const
		{
			return *pFirst;
		}
	};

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
	};

	void operator=(const NodeRef& src)
	{
		First = *src.pFirst;
		Second = *src.pSecond;
	}
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
	int NextInChain;			// 0x00
	unsigned __int64 HashValue;	// 0x08
	C Value;					// 0x10
};

template <class T, int SID>
struct AllocatorLH
{
};

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> FontMapNode;
typedef FontMapNode::NodeHashF FontMapNodeHash;
typedef FontMapNode::NodeAltHashF FontMapNodeAltHash;
typedef AllocatorLH<GFx::FontMap::MapEntry, 2> FontMapAllocator;
typedef HashsetCachedNodeEntry<FontMapNode, FontMapNodeHash> FontMapEntry;

template <class HashNode, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase;

// The font-name table: nodes keyed by their String and holding the map entry.
template <>
class HashSetBase<FontMapNode, FontMapNodeHash, FontMapNodeAltHash, FontMapAllocator, FontMapEntry>
{
public:
	struct TableType
	{
		unsigned __int64 EntryCount;	// 0x00
		unsigned __int64 SizeMask;		// 0x08
	};

	template <class CRef>
	void Set(void* pmemAddr, const CRef& key);

private:
	template <class K>
	__int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

	template <class K>
	void add(void* pmemAddr, const K& key, unsigned __int64 hashValue);

	FontMapEntry& E(unsigned __int64 index)
	{
		return *(((FontMapEntry*)(pTable + 1)) + index);
	}

public:
	TableType* pTable;	// 0x00
};

template <>
void HashSetBase<FontMapNode, FontMapNodeHash, FontMapNodeAltHash, FontMapAllocator, FontMapEntry>::
	Set<FontMapNode::NodeRef>(void* pmemAddr, const FontMapNode::NodeRef& key)
{
	unsigned __int64 hashValue = FontMapNodeHash()(key);
	TableType* table = pTable;
	__int64 index = -1;
	if (table != NULL)
		index = findIndexCore(key, hashValue & table->SizeMask);
	if (index >= 0)
		((FontMapEntry*)(table + 1))[index].Value = key;
	else
		add(pmemAddr, key, hashValue);
}

}	// namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_Set_FontMap

// @f4 0x1422e4560  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_FontMap {
struct String
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey
{
    const String* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);


struct HashSet
{
    TableType* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_FontMap(const NoCaseKey& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_FontMap(const NoCaseKey& key) const;
};

inline uint64_t AltHash(const NoCaseKey& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_FontMap(const NoCaseKey& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_FontMap(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_FontMap

// @f4 0x1422e45d0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_FontMap_MapEntry_NoCaseKey {
// src: PC_PDB_2019 0x1422e45d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, helper and template names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, DataDesc with its Data member (the bytes before it are not read), NoCaseKey with its pStr member, DataDescUnion, the
    // members pData and HeapTypeBits, CompareNoCase, operator==, ToCStr, GetData): a counted string whose data
    // pointer carries the heap type in its low bits
    class String
    {
    public:
        struct DataDesc
        {
            unsigned char unknown000[0xc];
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
        };

        static int CompareNoCase(const char* str1, const char* str2);

        bool operator==(const NoCaseKey& strKey) const
        {
            return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0;
        }

        // the low two bits carry the heap type and are cleared to reach the data
        DataDesc* GetData() const
        {
            DataDescUnion parts;
            parts.pData = pData;
            parts.HeapTypeBits = (parts.HeapTypeBits & ~static_cast<unsigned __int64>(3));
            return parts.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }

        struct NoCaseHashFunctor
        {
        };

    private:
        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class and its base)
    class StringLH : public String
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class with its nested MapEntry and its layout); not read here
        class FontMap
        {
        public:
            class MapEntry
            {
            public:
                unsigned char unknown000[0x10];
            };
        };
    }

    // src: PDB 1.10.155 (struct, members First and Second, the key-equality template, NodeHashF, NodeAltHashF)
    template <class T, class Hashing>
    struct StringLH_HashNode
    {
        template <class Probe>
        bool operator==(const Probe& other) const { return First == other; }

        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
        };

        StringLH First;
        T Second;
    };

    // src: PDB 1.10.155 (struct)
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members NextInChain, HashValue and Value, IsEmpty, GetCachedHash)
    template <class Item, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Item Value;
    };

    // src: PDB 1.10.155 (members pTable, TableType with EntryCount and SizeMask, E, findIndexCore)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;

    private:
        // the entries follow the table's header
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Probe>
        __int64 findIndexCore(const Probe& key, unsigned __int64 hashValue) const;
    };

    typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> MapNode;

    template <>
    template <>
    __int64 HashSetBase<MapNode, MapNode::NodeHashF, MapNode::NodeAltHashF,
                        AllocatorLH<GFx::FontMap::MapEntry, 2>,
                        HashsetCachedNodeEntry<MapNode, MapNode::NodeHashF> >
        ::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const HashsetCachedNodeEntry<MapNode, MapNode::NodeHashF>* entry = &E(index);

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
            if (index == static_cast<unsigned __int64>(-1))
            {
                break;
            }

            entry = &E(index);
        }
        return -1;
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_FontMap_MapEntry_NoCaseKey

// @f4 0x1422e4680  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_StringLH_HashNode_FontMap_MapEntry {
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

namespace GFx
{
namespace FontMap
{
class MapEntry
{
    char storage[16];
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class V, class Hash>
struct StringLH_HashNode
{
    struct NodeRef
    {
        const String* pFirst;
        const GFx::FontMap::MapEntry* pSecond;
    };

    struct NodeHashF
    {
        size_t operator()(const StringLH_HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    String First;
    V Second;
};

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> MapNode;

inline bool operator==(const String& left, const MapNode::NodeRef& right)
{
    return left == *right.pFirst;
}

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

typedef HashsetCachedNodeEntry<MapNode, MapNode::NodeHashF> MapEntrySetEntry;
typedef HashSetBase<MapNode, MapNode::NodeHashF, MapNode::NodeAltHashF,
                    AllocatorLH<GFx::FontMap::MapEntry, 2>, MapEntrySetEntry> MapHashSet;

// src: PC_PDB_2019 0x1422e4680
template <>
template <>
intptr_t MapHashSet::findIndexCore<MapNode::NodeRef>(const MapNode::NodeRef& key, size_t hashValue) const
{
    intptr_t index = hashValue;
    const MapEntrySetEntry* entry = &pTable->Entries()[index];

    if (entry->NextInChain != MapEntrySetEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == MapEntrySetEntry::EndOfChain)
                break;
            entry = &pTable->Entries()[index];
        }
    }

    return MapEntrySetEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_StringLH_HashNode_FontMap_MapEntry

// @f4 0x1422e4750  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_FontMap_MapEntry_String_NoCaseHashFunctor_int64 {
// src: PC_PDB_2019 0x1422e4750
// Scaleform hash-set cached entry for a case-insensitive StringLH -> FontMap entry node: stores the chain link and
// copies the node (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String() {}
    String(const String& src);

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class FontMap
{
public:
    struct MapEntry
    {
        String FontName;
        unsigned int Flags;
        unsigned int ScaleFactorBits;
    };
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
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

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> StringLHMapEntryNode;

template <>
HashsetCachedNodeEntry<StringLHMapEntryNode, StringLHMapEntryNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHMapEntryNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_FontMap_MapEntry_String_NoCaseHashFunctor_int64

// @f4 0x1422e47a0  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_FontMap_MapEntry_String_NoCaseHashFunctor_NodeRef {
// src: PC_PDB_2019 0x1422e47a0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> FontMap entry node, built from a node
// reference: stores the chain link and copies the referenced key and value (the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String() {}
    String(const String& src);

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class FontMap
{
public:
    struct MapEntry
    {
        String FontName;
        unsigned int Flags;
        unsigned int ScaleFactorBits;
    };
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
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

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> StringLHMapEntryNode;

template <>
HashsetCachedNodeEntry<StringLHMapEntryNode, StringLHMapEntryNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHMapEntryNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_FontMap_MapEntry_String_NoCaseHashFunctor_NodeRef

// @f4 0x1422e4800  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontMap {
// src: PC_PDB_2019 0x1422e4800
// Scaleform hash-set cached entry for a case-insensitive StringLH -> FontMap entry node: copy constructor (chain link, cached hash
// value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String() {}
    String(const String& src);

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class FontMap
{
public:
    struct MapEntry
    {
        String FontName;
        unsigned int Flags;
        unsigned int ScaleFactorBits;
    };
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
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

typedef StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor> StringLHMapEntryNode;

template <>
HashsetCachedNodeEntry<StringLHMapEntryNode, StringLHMapEntryNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_GFx_FontMap

// @f4 0x1422e4870  Scaleform/kernel/sf_stringhash.h:137
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_FontMap {
// src: PC_PDB_2019 0x1422e4870
// Copying a hash node copies the string handle and then the entry name and its two words.

namespace Scaleform
{
	class String
	{
	public:
		class NoCaseHashFunctor
		{
		};

		String() {}                     // no code: the handle is set by the helpers
		String(const String& src);      // 0x142122aa0

		void* m_pHandle;                // 0x0
	};

	class StringLH
	{
	public:
		StringLH() {}
		StringLH(const StringLH& src) { CopyConstructHelper(src.m_String); }

	private:
		void CopyConstructHelper(const String& src);    // 0x142124880

		String m_String;                // 0x0
	};

	namespace GFx
	{
		class FontMap
		{
		public:
			class MapEntry
			{
			public:
				String m_Name;          // 0x0
				unsigned int m_uiUnk8;  // 0x8
				unsigned int m_uiUnkC;  // 0xc
			};
		};
	}

	template <class K, class H>
	class StringLH_HashNode
	{
	public:
		StringLH_HashNode(const StringLH_HashNode& src);

		StringLH First;                 // 0x0
		K Second;                       // 0x8
	};

	template <>
	StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>::StringLH_HashNode(
		const StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>& src)
		: First(src.First)
		, Second(src.Second)
	{
	}
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_FontMap

// @f4 0x1422e48c0  Scaleform/kernel/sf_stringhash.h:138
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_FontMap_MapEntry_NodeRef {
// src: PC_PDB_2019 0x1422e48c0
// Same node as 0x1422e4870, built from a pair of pointers to its two members.

namespace Scaleform
{
	class String
	{
	public:
		class NoCaseHashFunctor
		{
		};

		String() {}                     // no code: the handle is set by the helpers
		String(const String& src);      // 0x142122aa0

		void* m_pHandle;                // 0x0
	};

	class StringLH
	{
	public:
		StringLH() {}
		StringLH(const StringLH& src) { CopyConstructHelper(src.m_String); }
		StringLH(const String& src) { CopyConstructHelper(src); }

	private:
		void CopyConstructHelper(const String& src);    // 0x142124880

		String m_String;                // 0x0
	};

	namespace GFx
	{
		class FontMap
		{
		public:
			class MapEntry
			{
			public:
				String m_Name;          // 0x0
				unsigned int m_uiUnk8;  // 0x8
				unsigned int m_uiUnkC;  // 0xc
			};
		};
	}

	template <class K, class H>
	class StringLH_HashNode
	{
	public:
		class NodeRef
		{
		public:
			const String* pFirst;       // 0x0
			const K* pSecond;           // 0x8
		};

		StringLH_HashNode(const StringLH_HashNode& src);
		StringLH_HashNode(const NodeRef& src);

		StringLH First;                 // 0x0
		K Second;                       // 0x8
	};

	template <>
	StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>::StringLH_HashNode(
		const NodeRef& src)
		: First(*src.pFirst)
		, Second(*src.pSecond)
	{
	}
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_FontMap_MapEntry_NodeRef

// @f4 0x1422e4990  Scaleform/gfx/GFx_Loader.h:921
namespace ns_Scaleform_GFx_FontMap_MapEntry_ctor {
struct MapEntry;
struct Object2;

struct MapEntry
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void Scaleform_String_ctor_SF_String(void*, void*);

void* Scaleform_GFx_FontMap_MapEntry_ctor(Object2* apArg1, MapEntry* src)
{
    Scaleform_String_ctor_SF_String(apArg1, src);
    apArg1->m8 = src->m8;
    apArg1->mc = src->mc;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontMap_MapEntry_ctor

// @f4 0x1422e49c0  Scaleform/gfx/GFx_Loader.h:920
namespace ns_Scaleform_GFx_FontMap_MapEntry_ctor_String {
namespace Scaleform {

class String {
public:
    String(const String& src);

    void* pData;
};

namespace GFx {

class FontMap {
public:
    enum MapFontFlags {
        MFF_Original = 0x0010,
        MFF_NoAutoFit = 0x0020
    };

    class MapEntry {
    public:
        MapEntry(const String& name, MapFontFlags flags, float scaleFactor);

        String Name;
        float ScaleFactor;
        MapFontFlags Flags;
    };
};

// src: PC_PDB_2019 0x1422e49c0
FontMap::MapEntry::MapEntry(const String& name, MapFontFlags flags, float scaleFactor)
    : Name(name), ScaleFactor(scaleFactor), Flags(flags) {}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontMap_MapEntry_ctor_String

// @f4 0x1422e4a20  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_FontMap {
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

extern HandleManager* Scaleform_Memory_pGlobalHeap;


struct Slot {
    int64_t key;
    uint64_t unk08;
    uintptr_t ptr1;
    uintptr_t ptr2;
    uint64_t unk20;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_HashSetBase_dtor_FontMap(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefObject* second = (RefObject*)(slot.ptr2 & ~(uintptr_t)3);
                if (_InterlockedDecrement(&second->refCount) == 0)
                    ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(second);
                RefObject* first = (RefObject*)(slot.ptr1 & ~(uintptr_t)3);
                if (_InterlockedDecrement(&first->refCount) == 0)
                    ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(first);
                slot.key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_FontMap

// @f4 0x1422e4ae0
namespace ns_Scaleform_StringLH_HashNode_dtor_FontMap {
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

void Scaleform_StringLH_HashNode_dtor_FontMap(FontMapNode* object)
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
}   // namespace ns_Scaleform_StringLH_HashNode_dtor_FontMap

// @f4 0x1422e4b30  Scaleform/gfx/GFx_FontMap.cpp:40
namespace ns_Scaleform_GFx_FontMap_dtor {
struct FontMap;
struct MemoryHeap;

struct FontMap
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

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
extern unsigned char Scaleform_GFx_State_vftable[];
extern unsigned char Scaleform_GFx_FontMap_vftable[];
void Scaleform_RefCountImplCore_dtor(FontMap*);
void Scaleform_HashSetBase_dtor_FontMap(void*);

void Scaleform_GFx_FontMap_dtor(FontMap* apArg1)
{
    void* value = apArg1->m18;
    apArg1->m0 = Scaleform_GFx_FontMap_vftable;
    if (value != 0)
    {
        Scaleform_HashSetBase_dtor_FontMap(value);
        Scaleform_Memory_pGlobalHeap->Free(value);
    }
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_FontMap_dtor

// @f4 0x1422e4ba0
namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_FontMap {
namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    void operator=(String const& rOther);

    void* m_pNode;                                          // +0x00
};

class StringLH : public String
{
};

namespace GFx
{
namespace FontMap
{
class MapEntry
{
public:
    String m_name;                                          // +0x00
    unsigned int m_uiIndex;                                 // +0x08
    unsigned int m_uiFlags;                                 // +0x0C
};
}
}

template <class Value, class HashFunctor>
struct StringLH_HashNode
{
    StringLH_HashNode& operator=(StringLH_HashNode const& rOther);

    String First;                                           // +0x00
    Value Second;                                           // +0x08
};
}

// src: PC_PDB_2019 0x1422e4ba0
Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry, Scaleform::String::NoCaseHashFunctor>&
Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry, Scaleform::String::NoCaseHashFunctor>::operator=(
    StringLH_HashNode const& rOther)
{
    First = rOther.First;
    Second = rOther.Second;

    return *this;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_FontMap

// @f4 0x1422e4bf0  Scaleform/kernel/sf_stringhash.h:139
extern void Scaleform_String_operator_assign_SF_String(uint64_t, uint64_t);

void Scaleform_StringLH_HashNode_operator_assign_FontMap(int64_t self,uint64_t *src)
{
  int64_t value1;

  Scaleform_String_operator_assign_SF_String((uint64_t)(self), (uint64_t)(*src));
  value1 = src[1];
  Scaleform_String_operator_assign_SF_String((uint64_t)(self + 8), (uint64_t)(value1));
  *(uint32_t *)(self + 0x10) = *(uint32_t *)(value1 + 8);
  *(uint32_t *)(self + 0x14) = *(uint32_t *)(value1 + 0xc);
  return;
}

// @f4 0x1422e4c30  Scaleform/gfx/GFx_Loader.h:923
namespace ns_Scaleform_GFx_FontMap_MapEntry_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void Scaleform_String_operator_assign_SF_String(void*, void*);

void* Scaleform_GFx_FontMap_MapEntry_operator_assign(Object2* apArg1, Object* src)
{
    Scaleform_String_operator_assign_SF_String(apArg1, src);
    apArg1->m8 = src->m8;
    apArg1->mc = src->mc;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontMap_MapEntry_operator_assign

// @f4 0x1422e4c70
namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_FontMap {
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

    namespace GFx
    {
        namespace FontMap
        {
            struct MapEntry
            {
                StringLH Name;  // 00
            };
        }
    }

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        void* Scaleform_StringLH_HashNode_scalar_deleting_dtor_FontMap(unsigned int flags);

        StringLH First;   // 00
        StringLH Second;  // 08
    };

    // Q14: the compiler-generated scalar deleting destructor, written by hand.
    // src: PC_PDB_2019 0x1422e4c70
    template <class C, class HashF>
    void* StringLH_HashNode<C, HashF>::Scaleform_StringLH_HashNode_scalar_deleting_dtor_FontMap(unsigned int flags)
    {
        Second.~StringLH();
        First.~StringLH();
        if (flags & 1)
            operator delete(this);
        return this;
    }

    template struct StringLH_HashNode<GFx::FontMap::MapEntry, String::NoCaseHashFunctor>;
}
}   // namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_FontMap

// @f4 0x1422e4ce0
namespace ns_Scaleform_GFx_FontMap_scalar_deleting_dtor {
extern void* Scaleform_GFx_FontMap_vftable;
extern void* Scaleform_GFx_State_vftable;
extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_FontMap(void* state);
void Scaleform_RefCountImplCore_dtor(void* state);

struct FontMap
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* child;
};

FontMap* Scaleform_GFx_FontMap_scalar_deleting_dtor(FontMap* state, int flags)
{
    void* child = state->child;
    state->vtable = &Scaleform_GFx_FontMap_vftable;
    if (child != 0)
    {
        Scaleform_HashSetBase_dtor_FontMap(child);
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
}   // namespace ns_Scaleform_GFx_FontMap_scalar_deleting_dtor

// @f4 0x1422e4d60
namespace ns_Scaleform_GFx_FontMapImpl_scalar_deleting_dtor {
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
void Scaleform_HashSetBase_dtor_FontMap(void*, int);

void* Scaleform_GFx_FontMapImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_HashSetBase_dtor_FontMap(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontMapImpl_scalar_deleting_dtor

// @f4 0x1422e4da0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_FontMap {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_FontMap(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_FontMap(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_FontMap(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_FontMap(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_FontMap

// @f4 0x1422e4df0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_FontMap {
class MemoryHeap {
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

extern void* Scaleform_Memory_pGlobalHeap;

struct Object {
    uint64_t unk00;
    long refCount;
};

static inline Object* Untag(uintptr_t value)
{
    return (Object*)(value & ~3ull);
}

struct Slot {
    int64_t key;
    uint64_t unk08;
    uintptr_t second;
    uintptr_t first;
    uint64_t unk20;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_HashSetBase_Clear_FontMap(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Object* first = Untag(slot.first);
                if (_InterlockedDecrement(&first->refCount) == 0)
                    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(first);
                Object* second = Untag(slot.second);
                if (_InterlockedDecrement(&second->refCount) == 0)
                    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(second);
                slot.key = -2;
            }
        }
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_FontMap

// @f4 0x1422e4ea0  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_FontMap {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* refCounted);
};

struct Entry
{
    uint64_t unknown000;
    uint8_t CreateArena[0x8];
    void* unknown010;
    void* unknown018;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_FontMap(Entry* object)
{
    void* node = object->unknown018;
    uintptr_t nodeBits = (uintptr_t)node & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(nodeBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->Free((void*)nodeBits);

    void* otherNode = object->unknown010;
    uintptr_t otherBits = (uintptr_t)otherNode & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(otherBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->Free((void*)otherBits);

    object->unknown000 = (uint64_t)-2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_FontMap

// @f4 0x1422e4f20  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_FontMap {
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

void Scaleform_HashsetCachedNodeEntry_Free_FontMap(Entry* object)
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
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_FontMap

// @f4 0x1422e4f90  Scaleform/kernel/sf_stringhash.h:321
namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_FontMap {
namespace Scaleform {

namespace GFx { class FontMap { public: class MapEntry { public: char data[0x10]; }; }; }

class String
{
public:
    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };
    struct DataDesc
    {
        uint64_t GetSize() const { return Size & 0x7fffffffffffffffULL; }
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    struct NoCaseHashFunctor
    {
        uint64_t operator()(const String& data) const
        {
            uint64_t size = data.GetSize();
            return String::BernsteinHashFunctionCIS(data.ToCStr(), size);
        }
    };
    struct NoCaseKey { const String* pStr; };
    static uint64_t BernsteinHashFunctionCIS(const void* data, uint64_t size, uint64_t seed = 5381);
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(uint64_t)HT_Mask); }
    const char* ToCStr() const { return GetData()->Data; }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    union
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
};

class StringLH : public String {};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF
    {
        uint64_t operator()(const String::NoCaseKey& key) const
        {
            uint64_t size = key.pStr->GetSize();
            return String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), size);
        }
    };
    StringLH First;
    C Second;
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

template <class C, int Id>
struct AllocatorLH {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

public:
    template <class K>
    C* GetAlt(const K& key) const
    {
        int64_t index = findIndexAlt(key);
        if (index >= 0)
            return &((Entry*)(pTable + 1))[index].Value;
        return 0;
    }

private:
    template <class K>
    int64_t findIndexAlt(const K& key) const;
    template <class K>
    int64_t findIndexCore(const K& key, uint64_t hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
int64_t HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    if (!pTable)
        return -1;
    uint64_t size = key.pStr->GetSize();
    uint64_t hashValue = String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), size);
    return findIndexCore(key, hashValue & pTable->SizeMask);
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
int64_t HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(const K& key, uint64_t hashValue) const;

template <class C, int Id, class HashF, class Node, class Entry>
class StringHashLH
{
public:
    C* GetCaseInsensitive(const String& key);

    HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<C, Id>, Entry> mHash;
};

// src: PC_PDB_2019 0x1422e4f90
template <class C, int Id, class HashF, class Node, class Entry>
C* StringHashLH<C, Id, HashF, Node, Entry>::GetCaseInsensitive(const String& key)
{
    String::NoCaseKey ikey = { &key };
    Node* pnode = mHash.GetAlt(ikey);
    return pnode ? &pnode->Second : 0;
}

typedef GFx::FontMap::MapEntry MapEntry;
typedef StringLH_HashNode<MapEntry, String::NoCaseHashFunctor> FontNode;
template class StringHashLH<MapEntry, 2, String::NoCaseHashFunctor, FontNode, HashsetCachedNodeEntry<FontNode, FontNode::NodeHashF> >;

}
}   // namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_FontMap

// @f4 0x1422e5010  Scaleform/gfx/GFx_FontMap.cpp:82
namespace ns_Scaleform_GFx_FontMap_GetFontMapping {
namespace Scaleform
{
    struct MemoryHeap
    {
        virtual void vfn00();
        virtual void vfn08();
        virtual void vfn10();
        virtual void vfn18();
        virtual void vfn20();
        virtual void vfn28();
        virtual void vfn30();
        virtual void vfn38();
        virtual void vfn40();
        virtual void vfn48();
        virtual void vfn50();
        virtual void vfn58();
        virtual void Free(void* ptr);
    };

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
            NoCaseKey(const String& str) : pStr(&str) {}
        };

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };

        DataDesc* GetData() const
        {
            return (DataDesc*)(HeapTypeBits & ~(size_t)3);
        }

        void Release();
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_String_ctor_char_SF_String_2(Scaleform::String* self, const char* pstr);
size_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed);
void Scaleform_String_operator_assign_SF_String(Scaleform::String* self, const Scaleform::String& src);

inline void Scaleform::String::Release()
{
    DataDesc* data = GetData();
    if (_InterlockedExchangeAdd(&data->RefCount, -1) - 1 == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(data);
    }
}

namespace Scaleform
{
    namespace GFx
    {
        class State
        {
        public:
            uint64_t vtbl;
            uint64_t refCount;
            uint64_t stateType;
        };

        class FontMapImpl;

        class FontMap : public State
        {
        public:
            enum MapFontFlags
            {
                MFF_Original = 0
            };

            class MapEntry
            {
            public:
                String Name;
                float ScaleFactor;
                MapFontFlags Flags;
            };

            FontMapImpl* pImpl;

            // src: PC_PDB_2019 0x1422e5010
            bool GetFontMapping(MapEntry* pentry, const char* pfontName);
        };

        struct FontMapNode
        {
            uint64_t keyOrNext;
            FontMap::MapEntry value;
            uint64_t pad18;
            uint64_t pad20;
        };

        struct FontMapTable
        {
            uint64_t entryCount;
            size_t sizeMask;
            uint64_t unk10;
            uint64_t unk18;
            FontMapNode entries[1];
        };

        class FontMapImpl
        {
        public:
            FontMapTable* pTable;

            inline FontMap::MapEntry* GetAlt(const String::NoCaseKey& key) const;
            inline FontMap::MapEntry* Get(const String& str) const
            {
                String::NoCaseKey key(str);
                return GetAlt(key);
            }
        };
    }
}

int64_t Scaleform_HashSetBase_findIndexCore_FontMap(const Scaleform::GFx::FontMapImpl* table, const Scaleform::String::NoCaseKey& key, size_t hash);

inline Scaleform::GFx::FontMap::MapEntry* Scaleform::GFx::FontMapImpl::GetAlt(const String::NoCaseKey& key) const
{
    if (pTable == 0)
        return 0;

    String::DataDesc* data = key.pStr->GetData();
    size_t hash = Scaleform_String_BernsteinHashFunctionCIS(data->Data, data->Size & 0x7fffffffffffffffULL, 0x1505);
    int64_t index = Scaleform_HashSetBase_findIndexCore_FontMap(this, key, pTable->sizeMask & hash);
    if (index >= 0)
    {
        FontMapNode* node = &pTable->entries[index];
        return node ? &node->value : 0;
    }
    return 0;
}

bool Scaleform::GFx::FontMap::GetFontMapping(MapEntry* pentry, const char* pfontName)
{
    if (pImpl)
    {
        String fontName;
        Scaleform_String_ctor_char_SF_String_2(&fontName, pfontName);

        MapEntry* found = pImpl->Get(fontName);

        fontName.Release();

        if (found)
        {
            Scaleform_String_operator_assign_SF_String(&pentry->Name, found->Name);
            pentry->ScaleFactor = found->ScaleFactor;
            pentry->Flags = found->Flags;
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_FontMap_GetFontMapping

// @f4 0x1422e54a0  Scaleform/kernel/sf_stringhash.h:207
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_FontMap(void*, void*, void*);

void Scaleform_StringHashLH_Set_GFx(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    Scaleform_HashSetBase_Set_FontMap(apArg1, apArg1, &tmp);
}
