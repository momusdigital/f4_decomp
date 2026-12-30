// Functions of Scaleform/gfx/GFx_FontCompactor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <new>
#include <stddef.h>
#include <string.h>
#include "shared/AllocInfo.h"
#include "shared/TwoPointers.h"
#include "shared/MemoryHeap.h"

// @f4 0x142423e50  Scaleform/kernel/sf_hash.h:355
namespace ns_Scaleform_HashSetBase_Get_ushort {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_ushort();

void* Scaleform_HashSetBase_Get_ushort(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_ushort();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_ushort

// @f4 0x142423e80  Scaleform/kernel/sf_hash.h:355
namespace ns_Scaleform_HashSetBase_Get_FontCompactor_ContourKeyType {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x10];
};

struct Object
{
    Element* unknown000;
};

struct ContourKeyType
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

int64_t Scaleform_HashSetBase_findIndexCore_FontCompactor_ContourKeyType(Object* object, const ContourKeyType* source, uint64_t mask);

Element* Scaleform_HashSetBase_Get_FontCompactor_ContourKeyType(Object* object, const ContourKeyType* key)
{
    if (object->unknown000)
    {
        uint64_t mask = key->unknown008 & object->unknown000->unknown008;
        int64_t index = Scaleform_HashSetBase_findIndexCore_FontCompactor_ContourKeyType(object, key, mask);
        if (index >= 0)
            return &object->unknown000[index + 1];
    }
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_FontCompactor_ContourKeyType

// @f4 0x142423ec0  Scaleform/kernel/sf_hash.h:355
namespace ns_Scaleform_HashSetBase_Get_GlyphKeyType {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x10];
};

struct Object
{
    Element* unknown000;
};

struct GlyphKeyType
{
    uint8_t unknown000[8];
    uint32_t HashValue;
};

int64_t Scaleform_HashSetBase_findIndexCore_GlyphKeyType(Object* object, const GlyphKeyType* source, uint64_t mask);

Element* Scaleform_HashSetBase_Get_GlyphKeyType(Object* object, const GlyphKeyType* key)
{
    if (object->unknown000)
    {
        uint64_t mask = key->HashValue & object->unknown000->unknown008;
        int64_t index = Scaleform_HashSetBase_findIndexCore_GlyphKeyType(object, key, mask);
        if (index >= 0)
            return &object->unknown000[index + 1];
    }
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_GlyphKeyType

// @f4 0x142424390  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_ushort_HashsetCachedEntry {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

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
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = &data;
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

typedef uint16_t ValT;
typedef FixedSizeHash<uint16_t> HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x142424390
template <>
template <>
void TargetHashSet::add<uint16_t >(void* pmemAddr, const uint16_t& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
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
}
}   // namespace ns_Scaleform_HashSetBase_add_ushort_HashsetCachedEntry

// @f4 0x1424244e0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_FontCompactor_ContourKeyType {
// Open-addressed hash set with cached hash values (the Scaleform HashSetBase layout): a table header of entry count
// and size mask; the 32-byte entries follow the header. NextInChain is -2 for an empty slot and -1 for the end of a chain.
struct ContourKeyType
{
	unsigned long long m_first;
	unsigned long long m_second;
};

struct HashEntry
{
	long long m_nextInChain;
	unsigned long long m_hashValue;
	ContourKeyType m_value;

	HashEntry(const ContourKeyType& a_value, long long a_next) :
		m_nextInChain(a_next), m_value(a_value) {}
	HashEntry(const HashEntry& a_other) :
		m_nextInChain(a_other.m_nextInChain), m_hashValue(a_other.m_hashValue), m_value(a_other.m_value) {}

	bool IsEmpty() const { return m_nextInChain == -2; }
	unsigned long long GetCachedHash() const { return m_hashValue; }
	void SetCachedHash(unsigned long long a_hash) { m_hashValue = a_hash; }
};

struct HashTable
{
	unsigned long long m_entryCount;
	unsigned long long m_sizeMask;
};

struct HashSet
{
	HashTable* m_table;

	HashEntry& E(unsigned long long a_index) { return reinterpret_cast<HashEntry*>(m_table + 1)[a_index]; }

	void Scaleform_HashSetBase_setRawCapacity_FontCompactor_ContourKeyType(void* a_heap, unsigned long long a_newSize);

	void CheckExpand(void* a_heap)
	{
		if (m_table == 0)
			Scaleform_HashSetBase_setRawCapacity_FontCompactor_ContourKeyType(a_heap, 8);
		else if (m_table->m_entryCount * 5 > (m_table->m_sizeMask + 1) * 4)
			Scaleform_HashSetBase_setRawCapacity_FontCompactor_ContourKeyType(a_heap, (m_table->m_sizeMask + 1) * 2);
	}

	void Scaleform_HashSetBase_add_FontCompactor_ContourKeyType(void* a_heap, const ContourKeyType& a_key, unsigned long long a_hashValue);
};

void HashSet::Scaleform_HashSetBase_add_FontCompactor_ContourKeyType(void* pmemAddr, const ContourKeyType& key, unsigned long long hashValue)
{
	CheckExpand(pmemAddr);

	hashValue &= m_table->m_sizeMask;
	m_table->m_entryCount++;

	long long index = hashValue;
	HashEntry* naturalEntry = &E(index);

	if (naturalEntry->IsEmpty())
	{
		::new (naturalEntry) HashEntry(key, -1);
	}
	else
	{
		long long blankIndex = index;
		do
		{
			blankIndex = (blankIndex + 1) & m_table->m_sizeMask;
		} while (!E(blankIndex).IsEmpty());

		HashEntry* blankEntry = &E(blankIndex);

		if (naturalEntry->GetCachedHash() == (unsigned long long)index)
		{
			::new (blankEntry) HashEntry(*naturalEntry);
			naturalEntry->m_value = key;
			naturalEntry->m_nextInChain = blankIndex;
		}
		else
		{
			long long collidedIndex = naturalEntry->GetCachedHash();
			for (;;)
			{
				HashEntry* e = &E(collidedIndex);
				if (e->m_nextInChain == index)
				{
					::new (blankEntry) HashEntry(*naturalEntry);
					e->m_nextInChain = blankIndex;
					break;
				}
				collidedIndex = e->m_nextInChain;
			}
			naturalEntry->m_value = key;
			naturalEntry->m_nextInChain = -1;
		}
	}

	naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_FontCompactor_ContourKeyType

// @f4 0x142424660  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_GlyphKeyType {
// Open-addressed hash set with cached hash values (the Scaleform HashSetBase layout): a table header of entry count
// and size mask; the 32-byte entries follow the header. NextInChain is -2 for an empty slot and -1 for the end of a chain.
struct GlyphKeyType
{
	unsigned long long m_first;
	unsigned long long m_second;
};

struct HashEntry
{
	long long m_nextInChain;
	unsigned long long m_hashValue;
	GlyphKeyType m_value;

	HashEntry(const GlyphKeyType& a_value, long long a_next) :
		m_nextInChain(a_next), m_value(a_value) {}
	HashEntry(const HashEntry& a_other) :
		m_nextInChain(a_other.m_nextInChain), m_hashValue(a_other.m_hashValue), m_value(a_other.m_value) {}

	bool IsEmpty() const { return m_nextInChain == -2; }
	unsigned long long GetCachedHash() const { return m_hashValue; }
	void SetCachedHash(unsigned long long a_hash) { m_hashValue = a_hash; }
};

struct HashTable
{
	unsigned long long m_entryCount;
	unsigned long long m_sizeMask;
};

struct HashSet
{
	HashTable* m_table;

	HashEntry& E(unsigned long long a_index) { return reinterpret_cast<HashEntry*>(m_table + 1)[a_index]; }

	void Scaleform_HashSetBase_setRawCapacity_GlyphKeyType(void* a_heap, unsigned long long a_newSize);

	void CheckExpand(void* a_heap)
	{
		if (m_table == 0)
			Scaleform_HashSetBase_setRawCapacity_GlyphKeyType(a_heap, 8);
		else if (m_table->m_entryCount * 5 > (m_table->m_sizeMask + 1) * 4)
			Scaleform_HashSetBase_setRawCapacity_GlyphKeyType(a_heap, (m_table->m_sizeMask + 1) * 2);
	}

	void Scaleform_HashSetBase_add_GlyphKeyType(void* a_heap, const GlyphKeyType& a_key, unsigned long long a_hashValue);
};

void HashSet::Scaleform_HashSetBase_add_GlyphKeyType(void* pmemAddr, const GlyphKeyType& key, unsigned long long hashValue)
{
	CheckExpand(pmemAddr);

	hashValue &= m_table->m_sizeMask;
	m_table->m_entryCount++;

	long long index = hashValue;
	HashEntry* naturalEntry = &E(index);

	if (naturalEntry->IsEmpty())
	{
		::new (naturalEntry) HashEntry(key, -1);
	}
	else
	{
		long long blankIndex = index;
		do
		{
			blankIndex = (blankIndex + 1) & m_table->m_sizeMask;
		} while (!E(blankIndex).IsEmpty());

		HashEntry* blankEntry = &E(blankIndex);

		if (naturalEntry->GetCachedHash() == (unsigned long long)index)
		{
			::new (blankEntry) HashEntry(*naturalEntry);
			naturalEntry->m_value = key;
			naturalEntry->m_nextInChain = blankIndex;
		}
		else
		{
			long long collidedIndex = naturalEntry->GetCachedHash();
			for (;;)
			{
				HashEntry* e = &E(collidedIndex);
				if (e->m_nextInChain == index)
				{
					::new (blankEntry) HashEntry(*naturalEntry);
					e->m_nextInChain = blankIndex;
					break;
				}
				collidedIndex = e->m_nextInChain;
			}
			naturalEntry->m_value = key;
			naturalEntry->m_nextInChain = -1;
		}
	}

	naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_GlyphKeyType

// @f4 0x1424247e0  Scaleform/kernel/sf_hash.h:681
namespace ns_Scaleform_HashSetBase_findIndex_ushort {
// src: PC_PDB_2019 0x1424247e0
// Scaleform HashSetBase<unsigned short>::findIndex: -1 for an empty table, otherwise hashes the key bytes and
// returns the index of the matching entry in its bucket chain, or -1.

namespace Scaleform
{
template <class C>
class FixedSizeHash
{
public:
    unsigned __int64 operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        unsigned __int64 size = sizeof(C);
        unsigned __int64 h = 5381;
        while (size > 0)
        {
            size--;
            h = ((h << 16) + (h << 6) - h) + (unsigned __int64)p[size];
        }
        return h;
    }
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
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
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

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

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

template <>
template <>
__int64 HashSetBase<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>, AllocatorGH<unsigned short, 2>,
                    HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >::findIndex<unsigned short>(const unsigned short& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = FixedSizeHash<unsigned short>()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_ushort

// @f4 0x142424870  Scaleform/kernel/sf_hash.h:681
namespace ns_Scaleform_HashSetBase_findIndex_FontCompactor_ContourKeyType {
struct Holder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct ContourKeyType
{
    uint8_t unknown000[0x8];
    uint32_t value;
};

struct Object
{
    Holder* holder;
};

int64_t Scaleform_HashSetBase_findIndexCore_FontCompactor_ContourKeyType(Object* object, ContourKeyType* argument, uint64_t masked);

int64_t Scaleform_HashSetBase_findIndex_FontCompactor_ContourKeyType(Object* object, ContourKeyType* key)
{
    Holder* holder = object->holder;
    if (holder == 0)
        return -1;
    uint64_t masked = key->value & holder->mask;
    return Scaleform_HashSetBase_findIndexCore_FontCompactor_ContourKeyType(object, key, masked);
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_FontCompactor_ContourKeyType

// @f4 0x142424890  Scaleform/kernel/sf_hash.h:681
namespace ns_Scaleform_HashSetBase_findIndex_GlyphKeyType {
struct Holder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct GlyphKeyType
{
    uint8_t unknown000[0x8];
    uint32_t HashValue;
};

struct Object
{
    Holder* holder;
};

int64_t Scaleform_HashSetBase_findIndexCore_GlyphKeyType(Object* object, GlyphKeyType* argument, uint64_t masked);

int64_t Scaleform_HashSetBase_findIndex_GlyphKeyType(Object* object, GlyphKeyType* key)
{
    Holder* holder = object->holder;
    if (holder == 0)
        return -1;
    uint64_t masked = key->HashValue & holder->mask;
    return Scaleform_HashSetBase_findIndexCore_GlyphKeyType(object, key, masked);
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_GlyphKeyType

// @f4 0x1424248b0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_ushort_FixedSizeHash {
// src: reasoned - chained hash lookup returning the entry index.

struct Node
{
    long long m_link;
    long long m_hash;
    unsigned short m_value;
    char m_pad[6];
};

struct Table
{
    char m_header[0x10];
    Node m_nodes[1];
};

struct Self
{
    Table* m_table;
};

long long Scaleform_HashSetBase_findIndexCore_ushort_FixedSizeHash(Self* self, const unsigned short* key, long long hashValue)
{
    Table* table = self->m_table;
    long long previous = hashValue;
    Node* node = &table->m_nodes[hashValue];

    if (node->m_link == -2)
        goto fail;
    if (node->m_hash != hashValue)
        goto fail;

    for (;;)
    {
        if (node->m_hash == hashValue && node->m_value == *key)
            return previous;

        previous = node->m_link;
        if (previous == -1)
            goto fail;

        node = &table->m_nodes[previous];
    }

fail:
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_ushort_FixedSizeHash

// @f4 0x142424900  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_FontCompactor_ContourKeyType {
// Scaleform_HashSetBase_findIndexCore_FontCompactor_ContourKeyType: finds the index of a key in a chained hash set, starting at the slot of the given hash value. An
// empty slot (next index -2) or a slot that holds another chain's entry answers -1; otherwise the chain is followed
// (next index -1 ends it) until an entry with the same hash value and an equal key (Scaleform_GFx_FontCompactor_PathsEqual compares the two
// texts with their lengths) is found, whose index is the answer. The set, its entries and the key are private
// stand-ins in own words.

bool Scaleform_GFx_FontCompactor_PathsEqual(const char* text, uint32_t length, const char* otherText, uint32_t otherLength);

struct ContourKeyType
{
    const char* text;
    uint8_t unknown008[0x4];
    uint32_t length;
};

inline bool operator==(const ContourKeyType& key, const ContourKeyType& other)
{
    return Scaleform_GFx_FontCompactor_PathsEqual(key.text, key.length, other.text, other.length);
}

struct HashEntry
{
    bool IsEmpty() const { return next == -2; }

    intptr_t next;   // the next entry of the chain, -1 at its end, -2 when the slot is empty
    uintptr_t hash;
    ContourKeyType value;
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashEntry entries[1];
};

class HashSet
{
public:
    intptr_t Scaleform_HashSetBase_findIndexCore_FontCompactor_ContourKeyType(const ContourKeyType& key, uintptr_t hash) const;

    HashTable* table;
};

intptr_t HashSet::Scaleform_HashSetBase_findIndexCore_FontCompactor_ContourKeyType(const ContourKeyType& key, uintptr_t hashValue) const
{
    intptr_t index = hashValue;
    const HashEntry* entry = &table->entries[index];
    if (entry->IsEmpty() || entry->hash != static_cast<uintptr_t>(index))
        return -1;
    for (;;)
    {
        if (entry->hash == hashValue && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            break;
        entry = &table->entries[index];
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_FontCompactor_ContourKeyType

// @f4 0x1424249a0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_GlyphKeyType {
// src: PDB 1.10.155
// Scaleform::HashSetBase<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::AllocatorGH<Scaleform::GFx::FontCompactor::ContourKeyType,261>,Scaleform::HashsetCachedEntry<Scaleform::GFx::FontCompactor::GlyphKeyType,Scaleform::GFx::FontCompactor::GlyphKeyType> >::findIndexCore<Scaleform::GFx::FontCompactor::GlyphKeyType>

struct Scaleform_HashSetBase_findIndexCore_GlyphKeyType_TableType
{
	unsigned __int64 EntryCount;
	unsigned __int64 SizeMask;
};

struct Scaleform_HashSetBase_findIndexCore_GlyphKeyType_HashSetBase
{
	Scaleform_HashSetBase_findIndexCore_GlyphKeyType_TableType* pTable;
};

struct GlyphKeyType
{
	void* pFont;
	unsigned int HashValue;
	unsigned int DataStart;
};

extern "C" bool Scaleform_GFx_FontCompactor_GlyphsEqual(void* fontCompactor, unsigned int glyphIndex, void* pFont, unsigned int dataStart);

unsigned __int64 Scaleform_HashSetBase_findIndexCore_GlyphKeyType(Scaleform_HashSetBase_findIndexCore_GlyphKeyType_HashSetBase* thisPtr, const GlyphKeyType* key, unsigned __int64 hashValue)
{
	Scaleform_HashSetBase_findIndexCore_GlyphKeyType_TableType* entry = &thisPtr->pTable[2 * hashValue + 1];
	unsigned __int64 entryCount = hashValue;

	if (entry->EntryCount == (unsigned __int64)-2 || entry->SizeMask != hashValue)
	{
		return (unsigned __int64)-1;
	}

	while (entry->SizeMask != hashValue ||
		!Scaleform_GFx_FontCompactor_GlyphsEqual((void*)entry[1].EntryCount, ((unsigned int*)&entry[1].SizeMask)[1], key->pFont, key->DataStart))
	{
		entryCount = entry->EntryCount;
		if (entry->EntryCount == (unsigned __int64)-1)
		{
			return (unsigned __int64)-1;
		}
		entry = &thisPtr->pTable[2 * entryCount + 1];
	}

	return entryCount;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_GlyphKeyType

// @f4 0x142424cc0  Scaleform/gfx/GFx_FontCompactor.cpp:32
namespace ns_Scaleform_GFx_FontCompactor_ctor {
// src: PC_PDB_2019 0x142424cc0
//
// Scaleform::GFx::FontCompactor::FontCompactor: builds a font compactor around
// the path data array the caller owns. The encoder and the decoder both work on
// that array; every table the compactor keeps starts out empty.

// The compactor's virtual table in the game image.
extern void* Scaleform_GFx_FontCompactor_vftable;

namespace Scaleform {

// Array whose elements are grouped in pages of PageSize, allocated on demand.
template <class T, int PageShift, int PageSize, int Stat>
class ArrayPagedPOD
{
public:
    ArrayPagedPOD() : Size(0), PageCount(0), Reserved(0), pPages(0) {}

private:
    void*    pAllocator;   // 0x00
    uint64_t Size;         // 0x08
    uint64_t PageCount;    // 0x10
    uint64_t Reserved;     // 0x18
    T**      pPages;       // 0x20
};

// Paged array the compacted path data is written to.
template <class T, int PageShift, int PageSize, int Stat>
class ArrayPagedLH_POD
{
public:
    void Clear() { Size = 0; }

private:
    void*    pAllocator;   // 0x00
    uint64_t Size;         // 0x08
};

// Writes path data into the array it is bound to.
template <class Array>
class PathDataEncoder
{
public:
    PathDataEncoder(Array* data) : pData(data) {}

private:
    Array* pData;          // 0x00
};

// Reads path data back from the array it is bound to.
template <class Array>
class PathDataDecoder
{
public:
    PathDataDecoder(Array* data) : pData(data) {}

private:
    Array* pData;          // 0x00
};

// A hash set of one table; a set with no table is empty.
class HashSet
{
public:
    HashSet() : pTable(0) {}

private:
    void* pTable;          // 0x00
};

namespace GFx {

struct VertexType { short x; short y; };
struct ContourType { unsigned int DataStart; unsigned int DataSize; };
struct GlyphInfoType { unsigned int Data[4]; };
struct KerningPairType { unsigned short First; unsigned short Second; short Adjust; };

// The reference-counted base of game objects: the object's virtual table
// pointer followed by its reference count.
template <class C, int Stat>
class RefCountBaseNTS
{
public:
    explicit RefCountBaseNTS(void* vtable) : RefCount(1) { pVTable = vtable; }

protected:
    void* pVTable;           // 0x00
private:
    unsigned int RefCount;   // 0x08
};

class FontCompactor : public RefCountBaseNTS<FontCompactor, 261>
{
public:
    FontCompactor(ArrayPagedLH_POD<unsigned char, 12, 256, 261>& data);

private:
    PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Encoder;   // 0x10
    PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;   // 0x18
    HashSet ContourHash;                                          // 0x20
    HashSet GlyphHash;                                            // 0x28
    ArrayPagedPOD<VertexType, 5, 64, 261>      TmpVertices;       // 0x30
    ArrayPagedPOD<ContourType, 5, 64, 261>     TmpContours;       // 0x58
    ArrayPagedPOD<VertexType, 5, 64, 261>      TmpContour;        // 0x80
    HashSet GlyphCodes;                                           // 0xa8
    ArrayPagedPOD<GlyphInfoType, 5, 64, 261>   GlyphInfoTable;    // 0xb0
    ArrayPagedPOD<KerningPairType, 5, 64, 261> KerningTable;      // 0xd8
    unsigned int FontMetricsPos;       // 0x100
    unsigned int FontNumGlyphs;        // 0x104
    unsigned int FontTotalGlyphBytes;  // 0x108
    unsigned int FontStartGlyphs;      // 0x10c
};

FontCompactor::FontCompactor(ArrayPagedLH_POD<unsigned char, 12, 256, 261>& data)
    : RefCountBaseNTS<FontCompactor, 261>(&Scaleform_GFx_FontCompactor_vftable), Encoder(&data), Decoder(&data)
{
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontCompactor_ctor

// @f4 0x142424d70  Scaleform/gfx/GFx_FontCompactor.h:577
// A record of a pointer and two 32-bit values.
struct PointerAndPair
{
	void* m_pointer;        // 00
	unsigned int m_first;   // 08
	unsigned int m_second;  // 0C

	PointerAndPair* Scaleform_GFx_FontCompactor_GlyphKeyType_ctor_ulong(void* a_pointer, unsigned int a_first, unsigned int a_second);
};

// Sets the pointer and both values; returns this record.
PointerAndPair* PointerAndPair::Scaleform_GFx_FontCompactor_GlyphKeyType_ctor_ulong(void* a_pointer, unsigned int a_first, unsigned int a_second)
{
	m_pointer = a_pointer;
	m_first = a_first;
	m_second = a_second;
	return this;
}

// @f4 0x142424d80  Scaleform/gfx/GFx_FontCompactor.h:575
TwoPointers* Scaleform_GFx_FontCompactor_GlyphKeyType_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x142424d90  Scaleform/kernel/sf_arraypaged.h:143
void Scaleform_ArrayPagedBase_ClearAndRelease_ContourType();

void Scaleform_ArrayPagedBase_dtor_ContourType(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_ContourType();
    return;
}

// @f4 0x142424da0  Scaleform/kernel/sf_arraypaged.h:143
void Scaleform_ArrayPagedBase_ClearAndRelease_GlyphInfoType();

void Scaleform_ArrayPagedBase_dtor_GlyphInfoType(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_GlyphInfoType();
    return;
}

// @f4 0x142424db0  Scaleform/kernel/sf_arraypaged.h:143
void Scaleform_ArrayPagedBase_ClearAndRelease_KerningPairType();

void Scaleform_ArrayPagedBase_dtor_KerningPairType(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_KerningPairType();
    return;
}

// @f4 0x142424dc0  Scaleform/kernel/sf_arraypaged.h:143
void Scaleform_ArrayPagedBase_ClearAndRelease_VertexType();

void Scaleform_ArrayPagedBase_dtor_VertexType(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_VertexType();
    return;
}

// @f4 0x142424dd0
void Scaleform_ArrayPagedBase_ClearAndRelease_ContourType();

void Scaleform_ArrayPagedPOD_dtor_ContourType(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_ContourType();
    return;
}

// @f4 0x142424de0
void Scaleform_ArrayPagedBase_ClearAndRelease_GlyphInfoType();

void Scaleform_ArrayPagedPOD_dtor_GlyphInfoType(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_GlyphInfoType();
    return;
}

// @f4 0x142424df0
void Scaleform_ArrayPagedBase_ClearAndRelease_KerningPairType();

void Scaleform_ArrayPagedPOD_dtor_KerningPairType(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_KerningPairType();
    return;
}

// @f4 0x142424e00
void Scaleform_ArrayPagedBase_ClearAndRelease_VertexType();

void Scaleform_ArrayPagedPOD_dtor_VertexType(void)
{
    Scaleform_ArrayPagedBase_ClearAndRelease_VertexType();
    return;
}

// @f4 0x142424e10  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_ushort_FixedSizeHash {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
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

void Scaleform_HashSet_dtor_ushort_FixedSizeHash(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_ushort_FixedSizeHash

// @f4 0x142424e70  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_FontCompactor_ContourKeyType {
extern "C" {
extern void* Scaleform_Memory_pGlobalHeap;
}

struct AllocVtbl {
    void* reserved[12];
    void (*deallocate)(void*, void*);
};

struct Allocator {
    AllocVtbl* vtbl;
};

struct Element {
    int64_t index;
    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
};

struct Block {
    void* unk00;
    uint64_t count;
    Element elements[1];
};

struct Target {
    Block* data;
};

void Scaleform_HashSet_dtor_FontCompactor_ContourKeyType(Target* self)
{
    if (self->data) {
        uint64_t n = self->data->count;
        for (uint64_t i = 0; i <= n; ++i) {
            if (self->data->elements[i].index != -2) {
                self->data->elements[i].index = -2;
            }
        }
        if (self->data) {
            Allocator* alloc = (Allocator*)Scaleform_Memory_pGlobalHeap;
            alloc->vtbl->deallocate(alloc, self->data);
        }
        self->data = nullptr;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_FontCompactor_ContourKeyType

// @f4 0x142424ed0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_GlyphKeyType {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class MemoryHeap
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry entries[1];
};

struct WideTableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_GlyphKeyType(WideTableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_GlyphKeyType

// @f4 0x142424f30  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ushort_AllocatorGH {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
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

void Scaleform_HashSetBase_dtor_ushort_AllocatorGH(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ushort_AllocatorGH

// @f4 0x142424f90  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_FontCompactor_ContourKeyType {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class MemoryHeap
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry entries[1];
};

struct WideTableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_FontCompactor_ContourKeyType(WideTableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_FontCompactor_ContourKeyType

// @f4 0x142424ff0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_GlyphKeyType {
struct ResourceHeap;
struct ResourceHeapDispatch
{
    void* allocationMethods[12];
    void (*free)(ResourceHeap* heap, void* memory);
};

struct ResourceHeap
{
    const ResourceHeapDispatch* dispatch;
    void Free(void* memory) { dispatch->free(this, memory); }
};

extern ResourceHeap* Scaleform_Memory_pGlobalHeap;

struct ResourceHashEntry
{
    static const intptr_t Empty = -2;
    intptr_t next;
    size_t hash;
    const void* key;
    void* value;

    void Clear()
    {
        if (next != Empty)
            next = Empty;
    }
};

struct ResourceHashStorage
{
    size_t count;
    size_t bucketMask;
    ResourceHashEntry entries[1];
};

struct ResourceHash
{
    ResourceHashStorage* storage;

    void Scaleform_HashSetBase_dtor_GlyphKeyType();
};

void ResourceHash::Scaleform_HashSetBase_dtor_GlyphKeyType()
{
    if (storage)
    {
        const size_t mask = storage->bucketMask;
        for (size_t index = 0; index <= mask; ++index)
            storage->entries[index].Clear();

        ResourceHashStorage* allocation = storage;
        if (allocation)
            Scaleform_Memory_pGlobalHeap->Free(allocation);
        storage = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_GlyphKeyType

// @f4 0x142425060  Scaleform/gfx/GFx_FontCompactor.cpp:37
namespace ns_Scaleform_GFx_FontCompactor_dtor {
class MemoryHeap
{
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

extern const char Scaleform_GFx_FontCompactor_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct TableHeader
{
    uint64_t entryCount;
    uint64_t sizeMask;
};

struct TableEntry18
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct TableEntry20
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Table18
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry18 entries[1];
};

struct Table20
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry20 entries[1];
};

struct TableRef18
{
    TableHeader* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->sizeMask;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry18* e = (TableEntry18*)(table + 1) + index;
                if (e->key != -2)
                    e->key = -2;
            }
            if (table)
            {
                MemoryHeap* manager = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
                manager->unk60(table);
            }
            table = 0;
        }
    }
};

struct TableRef20
{
    TableHeader* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->sizeMask;
            for (uint64_t index = 0; index <= last; ++index)
            {
                TableEntry20* base = (TableEntry20*)(table + 1);
                if (base[index].key != -2)
                    base[index].key = -2;
            }
            if (table)
            {
                MemoryHeap* manager = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
                manager->unk60(table);
            }
            table = 0;
        }
    }
};

extern "C" void Scaleform_ArrayPagedBase_ClearAndRelease_KerningPairType(void* member);
extern "C" void Scaleform_ArrayPagedBase_ClearAndRelease_GlyphInfoType(void* field);
extern "C" void Scaleform_ArrayPagedBase_ClearAndRelease_VertexType(void* field);
extern "C" void Scaleform_ArrayPagedBase_ClearAndRelease_ContourType(void* field);
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* object);

struct FontCompactor
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TableRef20 first;
    TableRef20 second;
    uint8_t member30[0x28];
    uint8_t member58[0x28];
    uint8_t member80[0x28];
    TableRef18 third;
    uint8_t memberB0[0x28];
    uint64_t memberD8;
};

// src: PC_PDB_2019 0x142425060
void Scaleform_GFx_FontCompactor_dtor(FontCompactor* object)
{
    object->vtable = &Scaleform_GFx_FontCompactor_vftable;
    Scaleform_ArrayPagedBase_ClearAndRelease_KerningPairType(&object->memberD8);
    Scaleform_ArrayPagedBase_ClearAndRelease_GlyphInfoType(&object->memberB0);
    object->third.Clear();
    Scaleform_ArrayPagedBase_ClearAndRelease_VertexType(&object->member80);
    Scaleform_ArrayPagedBase_ClearAndRelease_ContourType(&object->member58);
    Scaleform_ArrayPagedBase_ClearAndRelease_VertexType(&object->member30);
    object->second.Clear();
    object->first.Clear();
    Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace ns_Scaleform_GFx_FontCompactor_dtor

// @f4 0x1424252d0  Scaleform/kernel/sf_hash.h:94
int64_t Scaleform_FixedSizeHash_unsigned_short_operator_call(uint64_t self,int64_t data)

{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  value2 = 0x1505;

  value3 = 2;

  do {

    value1 = value3 + -1;

    value3 = value3 + -1;

    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + data);

  } while (value3 != 0);

  return value2;

}

// @f4 0x142425300  Scaleform/gfx/GFx_FontCompactor.h:559
namespace ns_Scaleform_GFx_FontCompactor_ContourKeyType_operator_call {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
};
int Scaleform_GFx_FontCompactor_ContourKeyType_operator_call(const void* context, const Record* data)
{
    return data->unk08;
}
}   // namespace ns_Scaleform_GFx_FontCompactor_ContourKeyType_operator_call

// @f4 0x142425310  Scaleform/gfx/GFx_FontCompactor.h:580
namespace ns_Scaleform_GFx_FontCompactor_GlyphKeyType_operator_call {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
};
int Scaleform_GFx_FontCompactor_GlyphKeyType_operator_call(const void* context, const Record* data)
{
    return data->unk08;
}
}   // namespace ns_Scaleform_GFx_FontCompactor_GlyphKeyType_operator_call

// @f4 0x142425320
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontCompactor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontCompactor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_FontCompactor

// @f4 0x142425360
namespace ns_Scaleform_GFx_FontCompactor_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_FontCompactor_dtor(void* apThis);

void* Scaleform_GFx_FontCompactor_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_FontCompactor_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_FontCompactor_scalar_deleting_dtor

// @f4 0x1424253a0  Scaleform/gfx/GFx_FontCompactor.cpp:568
namespace ns_Scaleform_GFx_FontCompactor_AddKerningPair {
// src: PC_PDB_2019 0x1424253a0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseGH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedGH_POD : AllocatorBaseGH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedGH_POD<T, Id> >
    {
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class Elem>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* buffer, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(buffer);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const Elem& data) const { return SDBM_Hash(&data, sizeof(Elem)); }
    };

    template <class Elem, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <class Elem, class Hashing>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Elem Value;
    };

    // src: PDB 1.10.155 (member, TableType, Get, E, findIndex, findIndexCore)
    template <class Elem, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class Arg>
        const Elem* Get(const Arg& key) const
        {
            __int64 index = findIndex(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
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
        __int64 findIndex(const Arg& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = Hasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }
    };

    // src: PDB 1.10.155 (base)
    template <class Elem, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<Elem, Hasher, AltHasher, Allocation, EntryType>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, KerningPairType, AddKerningPair)
        class FontCompactor
        {
        public:
            struct KerningPairType
            {
                unsigned short Char1;
                unsigned short Char2;
                int Adjustment;
            };

            void AddKerningPair(unsigned char1, unsigned char2, int adjustment);

            uint8_t unknown000[0xa8];
            HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>, AllocatorGH<unsigned short, 2>,
                    HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > > GlyphCodes;
            uint8_t unknown0b0[0x28];
            ArrayPagedPOD<KerningPairType, 6, 64, 261> KerningTable;
        };

        void FontCompactor::AddKerningPair(unsigned char1, unsigned char2, int adjustment)
        {
            // Keep the pair only when the font has both glyphs.
            if (GlyphCodes.Get((unsigned short)char1) && GlyphCodes.Get((unsigned short)char2))
            {
                KerningPairType kp;
                kp.Char1 = (unsigned short)char1;
                kp.Char2 = (unsigned short)char2;
                kp.Adjustment = adjustment;
                KerningTable.PushBack(kp);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontCompactor_AddKerningPair

// @f4 0x142425570  Scaleform/kernel/sf_allocator.h:242
namespace ns_Scaleform_AllocatorBaseGH_261_Alloc {
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_AllocatorBaseGH_261_Alloc(uint64_t arg1, uint64_t size, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    const uint64_t value1 = Scaleform_Memory_pGlobalHeap;
    outputValue1 = 0x105;
    const uint64_t callResult1 = reinterpret_cast<MemoryHeap*>(value1)->Invoke(size, reinterpret_cast<uintptr_t>(&outputValue1), arg4);
    return callResult1;
}
}   // namespace ns_Scaleform_AllocatorBaseGH_261_Alloc

// @f4 0x1424255a0  Scaleform/gfx/GFx_FontCompactor.cpp:552
void Scaleform_GFx_FontCompactor_AssignGlyphAdvance(uint64_t self, uint64_t glyphIndex, uint64_t advanceX)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xb8);
    if (!(static_cast<uint64_t>(static_cast<uint32_t>(glyphIndex)) >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0xd0);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + ((static_cast<uint64_t>(static_cast<uint32_t>(glyphIndex)) >> 6) * 8));
        *reinterpret_cast<uint16_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(glyphIndex) & 0x3f)) * 8) + 0x2) = static_cast<uint16_t>(advanceX);
    }
}

// @f4 0x1424255d0  Scaleform/gfx/GFx_FontCompactor.cpp:541
namespace ns_Scaleform_GFx_FontCompactor_AssignGlyphCode {
// src: PC_PDB_2019 0x1424255d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    template <class Item> class FixedSizeHash;
    template <class Item, int Id> struct AllocatorGH;
    template <class Item, class Hasher> class HashsetCachedEntry;
    template <class Item, class Hasher, class AltHasher, class Heap, class Slot> class HashSetBase;
    template <class Item, class Hasher, class AltHasher, class Heap, class Slot> class HashSet;

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <>
    class FixedSizeHash<unsigned short>
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data, unsigned __int64 size, unsigned __int64 seed)
        {
            const unsigned char* bytes = static_cast<const unsigned char*>(data);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                --size;
                hash = (hash << 16) + (hash << 6) - hash + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const unsigned short& data) const
        {
            return SDBM_Hash(&data, sizeof(data), 5381);
        }
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <>
    class HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> >
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        unsigned short Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, findIndex, findIndexCore, Add, add)
    template <>
    class HashSetBase<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                      AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
    {
    public:
        typedef HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > Element;

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        Element& E(unsigned __int64 index) const { return reinterpret_cast<Element*>(pTable + 1)[index]; }

        unsigned short* Get(const unsigned short& key)
        {
            __int64 index = findIndex(key);
            if (index >= 0)
            {
                return &E(index).Value;
            }
            return 0;
        }

        __int64 findIndex(const unsigned short& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = FixedSizeHash<unsigned short>()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        __int64 findIndexCore(const unsigned short& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const Element* entry = &E(index);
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

        void Add(void* heapAddr, const unsigned short& key)
        {
            unsigned __int64 hashValue = FixedSizeHash<unsigned short>()(key);
            add(heapAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        template <class Ref>
        void add(void* heapAddr, const Ref& key, unsigned __int64 hashValue);
    };

    // src: PDB 1.10.155 (base, Add)
    template <>
    class HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                  AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
        : public HashSetBase<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                             AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
    {
    public:
        void Add(const unsigned short& key) { HashSetBase::Add(this, key); }
    };

    // src: PDB 1.10.155 (empty bases)
    template <int Id> struct AllocatorBaseGH
    {
    };

    template <class Item> struct ConstructorPagedPOD
    {
    };

    template <class Item, int Id>
    struct AllocatorPagedGH_POD : public AllocatorBaseGH<Id>, public ConstructorPagedPOD<Item>
    {
    };

    // src: PDB 1.10.155 (base, members, GetSize, operator[])
    template <class Item, int Shift, int PoolStep, class Heap>
    class ArrayPagedBase : public Heap
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        Item& operator[](unsigned __int64 index)
        {
            // pages hold 64 items each
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Item** Pages;
    };

    template <class Item, int Shift, int PoolStep, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<Item, Shift, PoolStep, AllocatorPagedGH_POD<Item, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members up to GlyphInfoTable, nested type, AssignGlyphCode)
        class FontCompactor
        {
        public:
            struct GlyphInfoType
            {
                unsigned short GlyphCode;
                short AdvanceX;
                unsigned int GlobalOffset;
            };

            void AssignGlyphCode(unsigned int glyphIndex, unsigned int glyphCode);

        private:
            uint8_t unknown000[0xa8];
            HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>, AllocatorGH<unsigned short, 2>,
                    HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
                GlyphCodes;
            ArrayPagedPOD<GlyphInfoType, 6, 64, 261> GlyphInfoTable;
        };

        void FontCompactor::AssignGlyphCode(unsigned int glyphIndex, unsigned int glyphCode)
        {
            if (glyphIndex < GlyphInfoTable.GetSize())
            {
                GlyphInfoTable[glyphIndex].GlyphCode = (unsigned short)glyphCode;
                // remember each code once
                if (GlyphCodes.Get((unsigned short)glyphCode) == 0)
                {
                    GlyphCodes.Add((unsigned short)glyphCode);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontCompactor_AssignGlyphCode

// @f4 0x142425700  Scaleform/gfx/GFx_FontCompactor.cpp:528
namespace ns_Scaleform_GFx_FontCompactor_AssignGlyphInfo {
// src: PC_PDB_2019 0x142425700 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        // multiplicative hash over the value's bytes, last byte first
        unsigned __int64 operator()(const T& value) const
        {
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&value);
            unsigned __int64 remaining = sizeof(T);
            unsigned __int64 hash = 5381;
            while (remaining > 0)
            {
                remaining--;
                hash = hash * 65599 + bytes[remaining];
            }
            return hash;
        }
    };

    template <class T, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members, IsEmpty, GetCachedHash)
    template <class T, class Hasher>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, Get, Add, findIndex, findIndexCore, add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class Key>
        T* Get(const Key& key)
        {
            __int64 found = findIndex(key);
            if (found >= 0)
            {
                return &E(found).Value;
            }
            return 0;
        }

        template <class Ref>
        void Add(void* pmemAddr, const Ref& key)
        {
            add(pmemAddr, key, Hasher()(key));
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const
        {
            return reinterpret_cast<const EntryType*>(pTable + 1)[index];
        }

        template <class Key>
        __int64 findIndex(const Key& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            return findIndexCore(key, Hasher()(key) & pTable->SizeMask);
        }

        // walks the chain that starts at the key's natural slot
        template <class Key>
        __int64 findIndexCore(const Key& key, unsigned __int64 home) const
        {
            unsigned __int64 slot = home;
            const EntryType* entry = &E(slot);
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != slot)
            {
                return -1;
            }
            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == home && entry->Value == key)
                {
                    return slot;
                }
                slot = entry->NextInChain;
                if (slot == static_cast<unsigned __int64>(-1))
                {
                    return -1;
                }
                entry = &E(slot);
            }
        }

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hash);
    };

    // src: PDB 1.10.155 (base, Add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    public:
        template <class Ref>
        void Add(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>::Add(this, key);
        }
    };

    template <class T, int Id>
    struct AllocatorPagedGH_POD
    {
    };

    // src: PDB 1.10.155 (base, members, GetSize, operator[])
    template <class T, int Shift, int PoolGrowth, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index)
        {
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedGH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, GlyphInfoType, AssignGlyphInfo)
        class FontCompactor
        {
        public:
            // src: PDB 1.10.155 (members)
            struct GlyphInfoType
            {
                unsigned short GlyphCode;
                short AdvanceX;
                unsigned int GlobalOffset;
            };

            void AssignGlyphInfo(unsigned int glyphIndex, unsigned int glyphCode, int advanceX);

            uint8_t unknown000[0xa8];
            HashSet<unsigned short, FixedSizeHash<unsigned short>, FixedSizeHash<unsigned short>,
                    AllocatorGH<unsigned short, 2>, HashsetCachedEntry<unsigned short, FixedSizeHash<unsigned short> > >
                GlyphCodes;
            ArrayPagedPOD<GlyphInfoType, 6, 64, 261> GlyphInfoTable;
            uint8_t unknown0d8[0x38];
        };

        void FontCompactor::AssignGlyphInfo(unsigned int glyphIndex, unsigned int glyphCode, int advanceX)
        {
            if (glyphIndex >= GlyphInfoTable.GetSize())
            {
                return;
            }

            GlyphInfoType& info = GlyphInfoTable[glyphIndex];
            info.GlyphCode = static_cast<unsigned short>(glyphCode);
            info.AdvanceX = static_cast<short>(advanceX);

            // remember each glyph code once
            if (!GlyphCodes.Get(static_cast<unsigned short>(glyphCode)))
            {
                GlyphCodes.Add(static_cast<unsigned short>(glyphCode));
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontCompactor_AssignGlyphInfo

// @f4 0x142425a10  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ushort_AllocatorGH {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[0x10];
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

void Scaleform_HashSetBase_Clear_ushort_AllocatorGH(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        if (object->buffer != NULL)
            Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_ushort_AllocatorGH

// @f4 0x142425a70  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_FontCompactor_ContourKeyType {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry entries[1];
};

struct WideTableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_Clear_FontCompactor_ContourKeyType(WideTableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_FontCompactor_ContourKeyType

// @f4 0x142425ad0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_GlyphKeyType {
// Clears every slot of an open-addressed table (marks it empty) and frees the table block.

class MemoryHeap
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct WideTableEntry
{
    unsigned long long key;
    void* value;
    void* extra;
    void* next;
};

struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    WideTableEntry entries[1];
};

struct WideTableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_Clear_GlyphKeyType(WideTableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        if (owner->data != 0)
        {
            Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        }
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GlyphKeyType

// @f4 0x142425b70  Scaleform/gfx/GFx_FontCompactor.cpp:42
namespace ns_Scaleform_GFx_FontCompactor_Clear {
struct Entry {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Entry entries[1];
};

struct Inner {
    uint64_t unk00;
    uint64_t value;
};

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

class HandleManager;
extern HandleManager* Scaleform_Memory_pGlobalHeap;

struct FontCompactor {
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t field38;
    uint64_t TmpVertices_NumPages;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t field60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    Table* table;
    uint64_t unkb0;
    uint64_t fieldB8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t fieldE0;
    void Clear();
};

void FontCompactor::Clear()
{
    inner->value = 0;
    field38 = 0;
    (&field60)[0] = 0;

    if (this->table)
    {
        uint64_t last = this->table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Table* table = this->table;
            if (table->entries[index].key != -2)
                table->entries[index].key = -2;
        }
        if (this->table)
        {
            HandleManager* manager = Scaleform_Memory_pGlobalHeap;
            ((MemoryHeap*)manager)->unk60(this->table);
        }
        this->table = 0;
    }

    fieldB8 = 0;
    fieldE0 = 0;
}
}   // namespace ns_Scaleform_GFx_FontCompactor_Clear

// @f4 0x142425c30  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_ContourType {
// Scaleform_ArrayPagedBase_ClearAndRelease_ContourType: empties a paged array and gives its memory back: every page from the last to the first, then the
// page table, goes to the global heap in Scaleform_Memory_pGlobalHeap (its virtual at +0x60); all counts and the table pointer are
// reset. Written after the Scaleform GFx source (private reference); the array and the heap are private stand-ins with
// names of our own.

class MemoryHeap
{
public:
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
    virtual void unknown060(void* block);   // gives a block back
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // the global heap

inline void FreeBlock(void* block)
{
    if (block)
        Scaleform_Memory_pGlobalHeap->unknown060(block);
}

struct PagedArray
{
    void Scaleform_ArrayPagedBase_ClearAndRelease_ContourType();

    uint8_t unknown000[0x8];
    uint64_t size;
    uint64_t pageCount;
    uint64_t pageCapacity;
    void** pages;
};

void PagedArray::Scaleform_ArrayPagedBase_ClearAndRelease_ContourType()
{
    if (pageCount)
    {
        void** page = pages + pageCount - 1;
        while (pageCount--)
        {
            FreeBlock(*page);
            --page;
        }
        FreeBlock(pages);
    }
    pageCapacity = 0;
    pageCount = 0;
    size = 0;
    pages = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_ContourType

// @f4 0x142425cb0  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_GlyphInfoType {
struct MemoryHeap {
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void Fn06();
    virtual void Fn07();
    virtual void Fn08();
    virtual void Fn09();
    virtual void Fn0A();
    virtual void Fn0B();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct PointerStack {
    uint64_t unk00;
    uint64_t capacity;
    uint64_t count;
    uint64_t unk18;
    void** data;
};

void Scaleform_ArrayPagedBase_ClearAndRelease_GlyphInfoType(PointerStack* stack)
{
    if (stack->count) {
        void** item = &stack->data[stack->count - 1];
        while (stack->count--) {
            if (*item) {
                Scaleform_Memory_pGlobalHeap->Deallocate(*item);
            }
            --item;
        }
        if (stack->data) {
            Scaleform_Memory_pGlobalHeap->Deallocate(stack->data);
        }
    }
    stack->unk18 = 0;
    stack->count = 0;
    stack->capacity = 0;
    stack->data = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_GlyphInfoType

// @f4 0x142425d30  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_KerningPairType {
// Paged array of KerningPairType entries, six entries per page (GFx font compaction).
struct ArrayPagedBase {
    char allocator[0x08];      // +0x00 paged allocator subobject
    unsigned __int64 Size;     // +0x08 number of live entries
    unsigned __int64 NumPages; // +0x10 number of allocated pages
    unsigned __int64 MaxPages; // +0x18 capacity in pages
    void** Pages;              // +0x20 page pointer table
};


extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::KerningPairType,6,64,
//     Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::KerningPairType,261> >::ClearAndRelease
// src: PDB 1.10.155
// Frees every page from the last one down, then the page table, and resets the array.
void Scaleform_ArrayPagedBase_ClearAndRelease_KerningPairType(ArrayPagedBase* self)
{
    if (self->NumPages != 0)
    {
        void** page = &self->Pages[self->NumPages - 1];
        while (self->NumPages != 0)
        {
            --self->NumPages;
            if (*page != nullptr)
                Scaleform_Memory_pGlobalHeap->Free(*page);
            --page;
        }
        void** pages = self->Pages;
        --self->NumPages;
        if (pages != nullptr)
            Scaleform_Memory_pGlobalHeap->Free(pages);
    }
    self->MaxPages = 0;
    self->NumPages = 0;
    self->Size = 0;
    self->Pages = nullptr;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_KerningPairType

// @f4 0x142425db0  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_VertexType {
struct ResourceHeap;
struct ResourceHeapDispatch
{
    void* allocationMethods[12];
    void (*free)(ResourceHeap* heap, void* memory);
};

struct ResourceHeap
{
    ResourceHeapDispatch* dispatch;

    void Free(void* memory) { dispatch->free(this, memory); }
};

extern ResourceHeap* Scaleform_Memory_pGlobalHeap;

struct ResourceArray
{
    void* owner;
    size_t capacity;
    size_t count;
    size_t growth;
    void** entries;

    void Scaleform_ArrayPagedBase_ClearAndRelease_VertexType();
};

void ResourceArray::Scaleform_ArrayPagedBase_ClearAndRelease_VertexType()
{
    if (count)
    {
        void** cursor = entries + (count - 1);
        while (count--)
        {
            void* entry = *cursor;
            if (entry)
                Scaleform_Memory_pGlobalHeap->Free(entry);
            --cursor;
        }

        void** storage = entries;
        if (storage)
            Scaleform_Memory_pGlobalHeap->Free(storage);
    }

    growth = 0;
    count = 0;
    capacity = 0;
    entries = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_VertexType

// @f4 0x142425e30  Scaleform/gfx/GFx_FontCompactor.cpp:323
namespace ns_Scaleform_GFx_FontCompactor_ComputeGlyphHash {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned int UInt32;
    typedef unsigned __int64 UPInt;

    template <class T, int SH, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD
    {
    public:
        enum { PageShift = SH, PageSize = 1 << SH, PageMask = PageSize - 1 };

        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }

        char pad00[0x20];
        T** Pages;              // 0x20
    };

    namespace GFx
    {
        template <class ContainerType>
        class PathDataDecoder
        {
        public:
            const ContainerType* Data;
        };

        typedef ArrayPagedLH_POD<UByte, 12, 256, 261> ContainerType;

        class FontCompactor
        {
        public:
            unsigned long ComputeGlyphHash(unsigned pos) const;

        private:
            unsigned navigateToEndGlyph(unsigned pos) const;

        public:
            char pad00[0x10];
            void* Encoder;                              // 0x10
            PathDataDecoder<ContainerType> Decoder;     // 0x18
        };
    }
}

// src: PC_PDB_2019 0x142425e30
unsigned long Scaleform::GFx::FontCompactor::ComputeGlyphHash(unsigned pos) const
{
    unsigned long hash = 0;
    unsigned endGlyph = navigateToEndGlyph(pos);
    for (; pos < endGlyph; ++pos)
        hash = (hash * 33) ^ (*Decoder.Data)[pos];
    return hash;
}
}   // namespace ns_Scaleform_GFx_FontCompactor_ComputeGlyphHash

// @f4 0x142426140  Scaleform/gfx/GFx_FontCompactor.cpp:595
namespace ns_Scaleform_GFx_FontCompactor_EndFont {
// src: PC_PDB_2019 0x142426140 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Elem, int PageBits, int PoolGrowth, int HeapId>
    class ArrayPagedPOD
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        // the page from the high bits of the index, the slot from the low ones
        Elem& operator[](unsigned __int64 index) { return Pages[index >> PageBits][index & ((1 << PageBits) - 1)]; }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Elem** Pages;
    };

    template <class Elem, int PageBits, int PoolGrowth, int HeapId>
    class ArrayPagedLH_POD
    {
    };

    namespace Alg
    {
        template <class Seq, class Pred>
        void QuickSortSliced(Seq& items, unsigned __int64 first, unsigned __int64 last, Pred before);

        // src: PDB 1.10.155 (QuickSort: the whole range)
        template <class Seq, class Pred>
        void QuickSort(Seq& items, Pred before)
        {
            QuickSortSliced(items, 0, items.GetSize(), before);
        }
    }

    namespace GFx
    {
        template <class Store> class PathDataEncoder;

        // src: PDB 1.10.155 (writers)
        template <>
        class PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >
        {
        public:
            void WriteUInt16fixlen(unsigned int v);
            void WriteSInt16fixlen(int v);
            void WriteUInt32fixlen(unsigned int v);
            unsigned int WriteUInt30(unsigned int v);

            ArrayPagedLH_POD<unsigned char, 12, 256, 261>* Data;
        };

        // src: PDB 1.10.155 (members, GlyphInfoType, KerningPairType, EndFont)
        class FontCompactor
        {
        public:
            struct GlyphInfoType
            {
                unsigned short GlyphCode;
                short AdvanceX;
                unsigned int GlobalOffset;
            };

            struct KerningPairType
            {
                unsigned short Char1;
                unsigned short Char2;
                int Adjustment;
            };

            void EndFont();

            uint8_t unknown000[0x10];
            PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Encoder;
            uint8_t unknown018[0x98];
            ArrayPagedPOD<GlyphInfoType, 6, 64, 261> GlyphInfoTable;
            ArrayPagedPOD<KerningPairType, 6, 64, 261> KerningTable;
            unsigned int FontMetricsPos;
            unsigned int FontNumGlyphs;
            unsigned int FontTotalGlyphBytes;
            unsigned int FontStartGlyphs;
        };

        // the kerning pairs' sort order (the map has no name at this address)
        bool Scaleform_GFx_FontCompactor_cmpKerningPairs(const FontCompactor::KerningPairType& a, const FontCompactor::KerningPairType& b);

        void FontCompactor::EndFont()
        {
            unsigned int n;

            for (n = 0; n < GlyphInfoTable.GetSize(); ++n)
            {
                const GlyphInfoType& glyph = GlyphInfoTable[n];
                Encoder.WriteUInt16fixlen(glyph.GlyphCode);
                Encoder.WriteSInt16fixlen(glyph.AdvanceX);
                Encoder.WriteUInt32fixlen(glyph.GlobalOffset);
            }

            // the kerning table goes out sorted, after its length
            Alg::QuickSort(KerningTable, Scaleform_GFx_FontCompactor_cmpKerningPairs);
            Encoder.WriteUInt30((unsigned int)KerningTable.GetSize());
            for (n = 0; n < KerningTable.GetSize(); ++n)
            {
                const KerningPairType& pair = KerningTable[n];
                Encoder.WriteUInt16fixlen(pair.Char1);
                Encoder.WriteUInt16fixlen(pair.Char2);
                Encoder.WriteSInt16fixlen(pair.Adjustment);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontCompactor_EndFont

// @f4 0x142426270  Scaleform/gfx/GFx_FontCompactor.cpp:561
namespace ns_Scaleform_GFx_FontCompactor_EndGlyph_uint {
struct FontCompactor;

struct FontCompactor
{
	char pad00[0xb8];
	unsigned int ub8;
    void EndGlyph(unsigned int auiArg1, int auiArg2, bool auiArg3);
};

void Scaleform_GFx_FontCompactor_EndGlyph(FontCompactor*, unsigned int);
void Scaleform_GFx_FontCompactor_AssignGlyphInfo(FontCompactor*, unsigned int, unsigned int, unsigned int);

void FontCompactor::EndGlyph(unsigned int glyphCode, int advanceX, bool mergeContours)
{
	Scaleform_GFx_FontCompactor_EndGlyph(this, (unsigned char)mergeContours);
	Scaleform_GFx_FontCompactor_AssignGlyphInfo(this, ub8 - 1, (unsigned int)glyphCode, (unsigned int)advanceX);
}
}   // namespace ns_Scaleform_GFx_FontCompactor_EndGlyph_uint

// @f4 0x1424262c0  Scaleform/gfx/GFx_FontCompactor.cpp:407
namespace ns_Scaleform_GFx_FontCompactor_EndGlyph {
namespace Scaleform {
extern void Scaleform_ArrayPagedBase_allocatePage_GlyphInfoType(void *, size_t);
template <class T, unsigned Shift> struct PagedArray {
    void *heap;
    size_t Size, NumPages, MaxPages;
    T **Pages;
    void pushBack(const T &item) {
        size_t page = Size >> Shift;
        if (page >= NumPages)
            Scaleform_ArrayPagedBase_allocatePage_GlyphInfoType(this, page);
        Pages[page][Size & ((1u << Shift) - 1)] = item;
        ++Size;
    }
    T &operator[](size_t i) const { return Pages[i >> Shift][i & ((1u << Shift) - 1)]; }
};

template <class T, unsigned Shift, unsigned PageCount, unsigned Stat>
class ArrayPagedLH_POD : public PagedArray<T, Shift> {};

namespace GFx {
template <class Buffer> class PathDataEncoder {
public:
    Buffer *bytes;
    unsigned WriteSInt15(int v);
    unsigned WriteUInt15(unsigned v);
    unsigned WriteUInt30(unsigned v);
    unsigned WriteQuad(int cx, int cy, int ax, int ay);
    unsigned WriteVLine(int y);
    unsigned WriteHLine(int x);
    unsigned WriteLine(int x, int y);

    void cutAt(size_t pos) {
        if (pos < bytes->Size)
            bytes->Size = pos;
    }
    void updateUInt32(unsigned pos, unsigned value) {
        (*bytes)[pos] = static_cast<unsigned char>(value);
        (*bytes)[pos + 1] = static_cast<unsigned char>(value >> 8);
        (*bytes)[pos + 2] = static_cast<unsigned char>(value >> 16);
        (*bytes)[pos + 3] = static_cast<unsigned char>(value >> 24);
    }
};

class FontCompactor {
    // The low bit of x marks a quadratic control point.
    struct VertexType {
        short x, y;
        int getX() const { return x >> 1; }
        bool isControl() const { return (x & 1) != 0; }
    };
    struct ContourType {
        unsigned Start, Count;
    };
    struct GlyphInfoType {
        unsigned short GlyphCode;
        short Advance;
        unsigned GlobalOffset;
    };
    struct Key {
        const FontCompactor *font;
        unsigned hash, pos;
    };
    struct Entry {
        ptrdiff_t next;
        size_t bucket;
        Key key;
    };
    struct Table {
        size_t count, mask;
        Entry entries[1];
    };
    struct Hash {
        Table *table;
    };
    virtual ~FontCompactor();
    unsigned RefCount;
    PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261>> Encoder;
    const void *Decoder;
    Hash ContourHash, GlyphHash;
    PagedArray<VertexType, 6> TmpVertices;
    PagedArray<ContourType, 6> TmpContours;
    PagedArray<VertexType, 6> TmpContour;
    void *GlyphCodes;
    PagedArray<GlyphInfoType, 6> GlyphInfoTable;
    struct KerningPairType;
    PagedArray<KerningPairType, 6> KerningTable;
    unsigned FontMetricsPos, FontNumGlyphs, FontTotalGlyphBytes, FontStartGlyphs;

    void normalizeLastContour();
    void computeBounds(int *, int *, int *, int *) const;

public:
    unsigned long ComputePathHash(unsigned) const;
    unsigned long ComputeGlyphHash(unsigned) const;
    bool PathsEqual(unsigned, const FontCompactor &, unsigned) const;
    void EndGlyph(bool mergeContours);

private:
    __forceinline const Key *findPath(unsigned hash, unsigned pos) const {
        if (!ContourHash.table)
            return 0;
        size_t bucket = hash & ContourHash.table->mask;
        ptrdiff_t index = bucket;
        const Entry *entry = &ContourHash.table->entries[index];
        if (entry->next == -2 || entry->bucket != bucket)
            return 0;
        for (;;) {
            if (entry->bucket == bucket && entry->key.font->PathsEqual(entry->key.pos, *this, pos))
                break;
            index = entry->next;
            if (index == -1)
                return 0;
            entry = &ContourHash.table->entries[index];
        }
        return index < 0 ? 0 : &ContourHash.table->entries[index].key;
    }
};

extern ptrdiff_t Scaleform_HashSetBase_findIndexCore_GlyphKeyType(void *self, void *key, size_t hashValue);
extern void Scaleform_HashSetBase_add_FontCompactor_ContourKeyType(void *self, void *pmemAddr, void *key, size_t hashValue);
extern void Scaleform_HashSetBase_add_GlyphKeyType(void *self, void *pmemAddr, void *key, size_t hashValue);

// src: PC_PDB_2019 0x1424262c0
void FontCompactor::EndGlyph(bool mergeContours) {
    GlyphInfoType glyphInfo;
    glyphInfo.GlyphCode = static_cast<unsigned short>(FontNumGlyphs);
    glyphInfo.Advance = 0;
    unsigned start = static_cast<unsigned>(Encoder.bytes->Size);
    glyphInfo.GlobalOffset = start;
    if (TmpContours.Size)
        normalizeLastContour();
    {
        int x1, y1, x2, y2;
        computeBounds(&x1, &y1, &x2, &y2);
        Encoder.WriteSInt15(x1);
        Encoder.WriteSInt15(y1);
        Encoder.WriteSInt15(x2);
        Encoder.WriteSInt15(y2);
    }
    Encoder.WriteUInt15(static_cast<unsigned>(TmpContours.Size));

    bool newContour = false;
    if (TmpContours.Size) {
        for (unsigned i = 0; i < TmpContours.Size; ++i) {
            const ContourType &contour = TmpContours[i];
            unsigned edges = 0;
            for (unsigned j = 1; j < contour.Count; ++j) {
                ++edges;
                if (TmpVertices[contour.Start + j].isControl())
                    ++j;
            }
            const VertexType &first = TmpVertices[contour.Start];
            int x = first.getX(), y = first.y;
            Encoder.WriteSInt15(x);
            Encoder.WriteSInt15(y);
            unsigned pos = static_cast<unsigned>(Encoder.bytes->Size);
            Encoder.WriteUInt30(edges << 1);
            for (unsigned j = 1; j < contour.Count; ++j) {
                const VertexType &vertex = TmpVertices[contour.Start + j];
                const short encodedX = vertex.x;
                if (encodedX & 1) {
                    const VertexType &anchor = TmpVertices[contour.Start + ++j];
                    int cx = encodedX >> 1;
                    int cy = vertex.y;
                    int ax = anchor.getX();
                    int ay = anchor.y;
                    Encoder.WriteQuad(cx - x, cy - y, ax - cx, ay - cy);
                    x = ax;
                    y = ay;
                } else {
                    int ax = encodedX >> 1, ay = vertex.y;
                    if (ax == x)
                        Encoder.WriteVLine(ay - y);
                    else if (ay == y)
                        Encoder.WriteHLine(ax - x);
                    else
                        Encoder.WriteLine(ax - x, ay - y);
                    x = ax;
                    y = ay;
                }
            }
            if (mergeContours) {
                Key key;
                key.font = this;
                unsigned hash = ComputePathHash(pos);
                key.hash = hash;
                key.pos = pos;
                const Key *found = findPath(hash, pos);
                if (found) {
                    Encoder.cutAt(pos);
                    Encoder.WriteUInt30((found->pos << 1) | 1);
                } else {
                    Scaleform_HashSetBase_add_FontCompactor_ContourKeyType(&ContourHash, &ContourHash, &key, hash);
                    newContour = true;
                }
            }
        }
    }

    ++FontNumGlyphs;
    if (mergeContours && !newContour) {
        Key key;
        key.font = this;
        unsigned hash = ComputeGlyphHash(start);
        key.hash = hash;
        key.pos = start;
        ptrdiff_t index =
            GlyphHash.table ? Scaleform_HashSetBase_findIndexCore_GlyphKeyType(&GlyphHash, &key, hash & GlyphHash.table->mask) : -1;
        const Key *found = index < 0 ? 0 : &GlyphHash.table->entries[index].key;
        if (found) {
            Encoder.cutAt(start);
            glyphInfo.GlobalOffset = found->pos;
        } else
            Scaleform_HashSetBase_add_GlyphKeyType(&GlyphHash, &GlyphHash, &key, hash);
    }

    FontTotalGlyphBytes += static_cast<unsigned>(Encoder.bytes->Size) - start;
    Encoder.updateUInt32(FontStartGlyphs, FontNumGlyphs);
    Encoder.updateUInt32(FontStartGlyphs + 4, FontTotalGlyphBytes);
    GlyphInfoTable.pushBack(glyphInfo);
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontCompactor_EndGlyph

// @f4 0x1424269a0  Scaleform/gfx/GFx_FontCompactor.cpp:335
namespace ns_Scaleform_GFx_FontCompactor_GlyphsEqual {
namespace Scaleform {
namespace GFx {

class FontCompactor
{
public:
    bool GlyphsEqual(unsigned int pos, const FontCompactor& cmpFont, unsigned int cmpPos) const;

private:
    unsigned int navigateToEndGlyph(unsigned int pos) const;

    struct PathDataStorage
    {
        size_t Size;
        size_t NumPages;
        size_t MaxPages;
        void* Heap;
        unsigned char** Pages;
    };

    struct PathDataDecoder
    {
        PathDataStorage* Data;

        unsigned char ReadByte(unsigned int index) const
        {
            return Data->Pages[index >> 12][index & 0xFFF];
        }
    };

    void* Vtable;
    int32_t RefCount;
    void* Encoder;
    PathDataDecoder Decoder;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1424269a0
bool Scaleform::GFx::FontCompactor::GlyphsEqual(
    unsigned int pos,
    const Scaleform::GFx::FontCompactor& cmpFont,
    unsigned int cmpPos) const
{
    unsigned int endPos = navigateToEndGlyph(pos);
    unsigned int cmpEndPos = cmpFont.navigateToEndGlyph(cmpPos);

    if (endPos - pos != cmpEndPos - cmpPos)
    {
        return false;
    }

    if (pos < endPos)
    {
        const PathDataStorage* const& data = Decoder.Data;

        while (pos < endPos)
        {
            unsigned char cmpByte = cmpFont.Decoder.Data->Pages[cmpPos >> 12][cmpPos & 0xFFF];
            if (data->Pages[pos >> 12][pos & 0xFFF] != cmpByte)
            {
                return false;
            }
            ++pos;
            ++cmpPos;
        }
    }

    return true;
}
}   // namespace ns_Scaleform_GFx_FontCompactor_GlyphsEqual

// @f4 0x142426a90  Scaleform/gfx/GFx_FontCompactor.cpp:249
namespace ns_Scaleform_GFx_FontCompactor_LineTo {
// src: PC_PDB_2019 0x142426a90

extern "C" void Scaleform_ArrayPagedBase_allocatePage_VertexType(void* array, uint64_t page);

namespace Scaleform
{

// Paged array of POD elements: PageSize elements per page, pages allocated on demand.
template <class T, int PageShift, int PageSize>
class ArrayPagedPOD
{
public:
    T& operator[](uint64_t index)
    {
        return pPages[index >> PageShift][index & (PageSize - 1)];
    }

    uint64_t GetSize() const { return Size; }

    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value)
    {
        uint64_t page = Size >> PageShift;
        if (page >= PageCount)
            Scaleform_ArrayPagedBase_allocatePage_VertexType(this, page);
        pPages[page][Size & (PageSize - 1)] = value;
        Size++;
    }

private:
    void*    pAllocator;   // 0x00
    uint64_t Size;         // 0x08
    uint64_t PageCount;    // 0x10
    uint64_t Reserved;     // 0x18
    T**      pPages;       // 0x20
};

namespace GFx
{

struct VertexType
{
    short x;
    short y;
};

struct ContourType
{
    unsigned int DataStart;
    unsigned int DataSize;
};

class FontCompactor
{
public:
    void LineTo(short x, short y);

private:
    uint8_t Base[16];                                  // 0x00 RefCountBaseNTS state
    void*   Encoder;                                   // 0x10
    void*   Decoder;                                   // 0x18
    void*   ContourHash;                               // 0x20
    void*   GlyphHash;                                 // 0x28
    ArrayPagedPOD<VertexType, 6, 64>  TmpVertices;     // 0x30
    ArrayPagedPOD<ContourType, 6, 64> TmpContours;     // 0x58
};

// Appends the vertex of a line segment to the contour being built. A segment
// that repeats the previous vertex is dropped.
void FontCompactor::LineTo(short x, short y)
{
    VertexType v;
    if (TmpContours.Back().DataSize != 0)
    {
        v = TmpVertices.Back();
        if (x == (v.x >> 1) && y == v.y)
            return;
    }
    v.y = y;
    v.x = (short)(x * 2);
    TmpVertices.PushBack(v);
    TmpContours.Back().DataSize++;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontCompactor_LineTo

// @f4 0x142426b70  Scaleform/gfx/GFx_FontCompactor.cpp:232
namespace ns_Scaleform_GFx_FontCompactor_MoveTo {
// A deque of 64-element blocks: a block table and an element count.
template <class T>
struct BlockQueue {
    uint64_t unk00;
    size_t count;
    size_t blockCapacity;
    uint64_t unk18;
    T** blocks;
};

struct DrawRange {
    uint32_t start;
    uint32_t count;
};

struct DrawCommand {
    uint16_t offset;
    uint16_t value;
};

void Scaleform_ArrayPagedBase_allocatePage_ContourType(BlockQueue<DrawRange>* queue, size_t block);
void Scaleform_ArrayPagedBase_allocatePage_VertexType(BlockQueue<DrawCommand>* queue, size_t block);

inline void PushBack(BlockQueue<DrawRange>* queue, const DrawRange& item) {
    size_t block = queue->count >> 6;
    if (block >= queue->blockCapacity) {
        Scaleform_ArrayPagedBase_allocatePage_ContourType(queue, block);
    }
    queue->blocks[block][queue->count & 0x3f] = item;
    ++queue->count;
}

inline void PushBack(BlockQueue<DrawCommand>* queue, const DrawCommand& item) {
    size_t block = queue->count >> 6;
    if (block >= queue->blockCapacity) {
        Scaleform_ArrayPagedBase_allocatePage_VertexType(queue, block);
    }
    queue->blocks[block][queue->count & 0x3f] = item;
    ++queue->count;
}

struct FontCompactor {
    uint8_t unk00[0x30];
    BlockQueue<DrawCommand> commands;
    BlockQueue<DrawRange> ranges;
    void MoveTo(short offset, short value);
};

void Scaleform_GFx_FontCompactor_normalizeLastContour(FontCompactor* list);

// Starts a new range at the current command and appends the command (offset doubled).
void FontCompactor::MoveTo(short offset, short y) {
    if (ranges.count) {
        Scaleform_GFx_FontCompactor_normalizeLastContour(this);
    }
    DrawRange c;
    c.start = static_cast<uint32_t>(commands.count);
    c.count = 1;
    PushBack(&ranges, c);
    DrawCommand command;
    command.offset = offset * 2;
    command.value = y;
    PushBack(&commands, command);
}
}   // namespace ns_Scaleform_GFx_FontCompactor_MoveTo

// @f4 0x142426e10  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_uchar {
// Paged byte sink: cursor at +0x08, page count at +0x10, page table at +0x20.
// Each page is 4096 bytes.  src: reasoned from the page index (cursor >> 12) and the byte store.
class PagedByteSink {
public:
    void* unk00;
    uint64_t cursor;
    uint64_t pageCount;
    void* unk18;
    uint8_t** pages;

    void Scaleform_ArrayPagedBase_PushBack_uchar(const uint8_t* byte);
};

void Scaleform_ArrayPagedBase_allocatePage_uchar(PagedByteSink* self, uint64_t page);

void PagedByteSink::Scaleform_ArrayPagedBase_PushBack_uchar(const uint8_t* val) {
    uint64_t page = cursor >> 12;
    if (page >= pageCount)
        Scaleform_ArrayPagedBase_allocatePage_uchar(this, page);
    pages[page][cursor & 0xFFFu] = *val;
    ++cursor;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_uchar

// @f4 0x142426e70  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_ContourType {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_ContourType(void* self, uint64_t index);

struct Container {
    uint64_t unk00;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
    uint64_t* blocks;
};

extern "C" void Scaleform_ArrayPagedBase_PushBack_ContourType(Container* self, uint64_t* val)
{
    uint64_t index = self->count >> 6;
    if (index >= self->capacity) {
        Scaleform_ArrayPagedBase_allocatePage_ContourType(self, index);
    }
    uint64_t offset = self->count & 0x3f;
    uint64_t* block = reinterpret_cast<uint64_t*>(self->blocks[index]);
    block[offset] = *val;
    ++self->count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_ContourType

// @f4 0x142426ed0  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_GlyphInfoType {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_GlyphInfoType(void* self, uint64_t index);

struct Container {
    uint64_t unk00;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
    uint64_t* blocks;
};

extern "C" void Scaleform_ArrayPagedBase_PushBack_GlyphInfoType(Container* self, uint64_t* val)
{
    uint64_t index = self->count >> 6;
    if (index >= self->capacity) {
        Scaleform_ArrayPagedBase_allocatePage_GlyphInfoType(self, index);
    }
    uint64_t offset = self->count & 0x3f;
    uint64_t* block = reinterpret_cast<uint64_t*>(self->blocks[index]);
    block[offset] = *val;
    ++self->count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_GlyphInfoType

// @f4 0x142426f30  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_KerningPairType {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_KerningPairType(void* self, uint64_t index);

struct Container {
    uint64_t unk00;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
    uint64_t* blocks;
};

extern "C" void Scaleform_ArrayPagedBase_PushBack_KerningPairType(Container* self, uint64_t* val)
{
    uint64_t index = self->count >> 6;
    if (index >= self->capacity) {
        Scaleform_ArrayPagedBase_allocatePage_KerningPairType(self, index);
    }
    uint64_t offset = self->count & 0x3f;
    uint64_t* block = reinterpret_cast<uint64_t*>(self->blocks[index]);
    block[offset] = *val;
    ++self->count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_KerningPairType

// @f4 0x142426f90  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_VertexType {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    uint32_t** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_VertexType(Object* object, uint64_t blockIndex);

void Scaleform_ArrayPagedBase_PushBack_VertexType(Object* object, const uint32_t* val)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->blockCount)
        Scaleform_ArrayPagedBase_allocatePage_VertexType(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0x3f;
    object->blocks[blockIndex][slot] = *val;
    object->count++;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_VertexType

// @f4 0x142426ff0  Scaleform/gfx/GFx_FontCompactor.cpp:268
namespace ns_Scaleform_GFx_FontCompactor_QuadTo {
// src: PC_PDB_2019 0x142426ff0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseGH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedGH_POD : AllocatorBaseGH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, Back, acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

        T& Back()
        {
            unsigned __int64 last = Size - 1;
            return Pages[last >> Shift][last & ((1 << Shift) - 1)];
        }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedGH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members used here; the reference-count base, encoder, decoder and hash sets as an offset gap)
        class FontCompactor
        {
        public:
            struct VertexType
            {
                short x;
                short y;
            };

            struct ContourType
            {
                unsigned int DataStart;
                unsigned int DataSize;
            };

            void LineTo(short x, short y);
            void QuadTo(short cx, short cy, short ax, short ay);

            uint8_t unknown000[0x30];
            ArrayPagedPOD<VertexType, 6, 64, 261> TmpVertices;
            ArrayPagedPOD<ContourType, 6, 64, 261> TmpContours;
        };

        void FontCompactor::QuadTo(short cx, short cy, short ax, short ay)
        {
            ContourType& contour = TmpContours.Back();
            VertexType v;
            if (contour.DataSize)
            {
                // a curve whose control point is almost on the chord from the last point is stored as a line
                v = TmpVertices.Back();
                v.x >>= 1;
                int cross = int(cx - ax) * int(ay - v.y) - int(cy - ay) * int(ax - v.x);
                if (cross < 0)
                    cross = -cross;
                if (cross <= 5)
                {
                    LineTo(ax, ay);
                    return;
                }
            }
            // curve points carry a set low bit in x
            v.x = (cx << 1) | 1;
            v.y = cy;
            TmpVertices.PushBack(v);
            v.x = (ax << 1) | 1;
            v.y = ay;
            TmpVertices.PushBack(v);
            TmpContours.Back().DataSize += 2;
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontCompactor_QuadTo

// @f4 0x1424271f0  Scaleform/gfx/GFx_FontCompactor.cpp:202
namespace ns_Scaleform_GFx_FontCompactor_StartFont {
// src: PC_PDB_2019 0x1424271f0
// Scaleform::GFx::FontCompactor::StartFont

// Callees (bound by address from the pack's symbol map).
extern "C" void Scaleform_GFx_PathDataEncoder_WriteSInt16fixlen(void* self, int v);              // WriteSInt16fixlen
extern "C" void Scaleform_GFx_PathDataEncoder_WriteUInt16fixlen(void* self, unsigned v);         // WriteUInt16fixlen
extern "C" void Scaleform_GFx_PathDataEncoder_WriteUInt32fixlen(void* self, unsigned v);         // WriteUInt32fixlen
extern "C" void Scaleform_ArrayPagedBase_allocatePage_uchar(void* self, unsigned long long nb); // allocatePage

extern "C" void* Scaleform_Memory_pGlobalHeap;  // global heap object

namespace Scaleform { namespace GFx {

// Paged byte container. Size/NumPages/MaxPages/Pages as the build lays them out.
struct Container {
    unsigned long long _prefix;    // 0x00
    unsigned long long Size;       // 0x08
    unsigned long long NumPages;   // 0x10
    unsigned long long MaxPages;   // 0x18
    void**             Pages;      // 0x20

    void PushBack(unsigned char v) {
        unsigned long long np = Size >> 12;
        if (np >= NumPages)
            Scaleform_ArrayPagedBase_allocatePage_uchar(this, np);
        ((unsigned char*)Pages[np])[Size & 0xFFF] = v;
        ++Size;
    }
};

struct PathDataEncoder {
    Container* Data;
};

class FontCompactor {
public:
    char            _base[16];          // 0x00 RefCountBaseNTS
    PathDataEncoder Encoder;            // 0x10
    PathDataEncoder Decoder;            // 0x18
    void*           ContourHash;        // 0x20
    void*           GlyphHash;          // 0x28
    char            TmpVertices[40];    // 0x30
    char            TmpContours[40];    // 0x58
    char            TmpContour[40];     // 0x80
    void*           GlyphCodes;         // 0xa8
    Container       GlyphInfoTable;     // 0xb0
    Container       KerningTable;       // 0xd8
    unsigned        FontMetricsPos;     // 0x100
    unsigned        FontNumGlyphs;      // 0x104
    unsigned        FontTotalGlyphBytes;// 0x108
    unsigned        FontStartGlyphs;    // 0x10c

    void StartFont(const char* name, unsigned flags, unsigned nominalSize,
                   int ascent, int descent, int leading);
};

void FontCompactor::StartFont(const char* name, unsigned flags, unsigned nominalSize,
                              int ascent, int descent, int leading)
{
    while (*name)
        Encoder.Data->PushBack((unsigned char)*name++);
    Encoder.Data->PushBack(0);
    FontMetricsPos = (unsigned)Encoder.Data->Size;
    Scaleform_GFx_PathDataEncoder_WriteUInt16fixlen(&Encoder, flags);
    Scaleform_GFx_PathDataEncoder_WriteUInt16fixlen(&Encoder, nominalSize);
    Scaleform_GFx_PathDataEncoder_WriteSInt16fixlen(&Encoder, ascent);
    Scaleform_GFx_PathDataEncoder_WriteSInt16fixlen(&Encoder, descent);
    Scaleform_GFx_PathDataEncoder_WriteSInt16fixlen(&Encoder, leading);
    FontNumGlyphs       = 0;
    FontTotalGlyphBytes = 0;
    FontStartGlyphs     = (unsigned)Encoder.Data->Size;
    Scaleform_GFx_PathDataEncoder_WriteUInt32fixlen(&Encoder, 0);
    Scaleform_GFx_PathDataEncoder_WriteUInt32fixlen(&Encoder, 0);

    // GlyphCodes.Clear()
    if (GlyphCodes) {
        for (unsigned long long i = 0, n = ((unsigned long long*)GlyphCodes)[1]; i <= n; ++i) {
            unsigned long long* e = (unsigned long long*)((char*)GlyphCodes + 16 + i * 24);
            if (*e != (unsigned long long)-2)
                *e = (unsigned long long)-2;
        }
        if (GlyphCodes) {
            void* heap = Scaleform_Memory_pGlobalHeap;
            void** vptr = *(void***)heap;
            ((void (*)(void*, void*))vptr[12])(heap, GlyphCodes);
        }
        GlyphCodes = 0;
    }
    GlyphInfoTable.Size = 0;
    KerningTable.Size   = 0;
}

}} // Scaleform::GFx
}   // namespace ns_Scaleform_GFx_FontCompactor_StartFont

// @f4 0x1424273b0  Scaleform/gfx/GFx_FontCompactor.cpp:225
namespace ns_Scaleform_GFx_FontCompactor_StartGlyph {
struct FontCompactor
{
    void Scaleform_GFx_FontCompactor_StartGlyph();

    uint8_t unk00[0x38];
    void* first; // 0x38
    uint8_t unk40[0x20];
    void* second; // 0x60
};

// Clears both pointers.
void FontCompactor::Scaleform_GFx_FontCompactor_StartGlyph()
{
    first = NULL;
    second = NULL;
}
}   // namespace ns_Scaleform_GFx_FontCompactor_StartGlyph

// @f4 0x1424273c0  Scaleform/gfx/GFx_FontCompactor.cpp:581
namespace ns_Scaleform_GFx_FontCompactor_UpdateFlags {
// src: reasoned (a buffer of 4 KB pages)
struct PagedData
{
    uint8_t   unk00[0x20];
    uint8_t** pages; // 0x20
};

// src: reasoned
struct FontCompactor
{
    uint8_t& At(uint32_t offset) { return data->pages[offset >> 12][offset & 0xFFF]; }
    void     Scaleform_GFx_FontCompactor_UpdateFlags(int32_t value);

    uint8_t              unk00[0x10];
    PagedData* data;     // 0x10
    uint8_t              unk18[0xE8];
    uint32_t             position; // 0x100
};

// Writes a 16-bit value (little endian) at the current position, without moving it.
void FontCompactor::Scaleform_GFx_FontCompactor_UpdateFlags(int32_t flags)
{
    uint32_t p = position;
    At(p) = (uint8_t)flags;
    At(p + 1) = (uint8_t)(flags >> 8);
}
}   // namespace ns_Scaleform_GFx_FontCompactor_UpdateFlags

// @f4 0x142427420  Scaleform/gfx/GFx_FontCompactor.cpp:587
namespace ns_Scaleform_GFx_FontCompactor_UpdateMetrics {
struct PagedBuffer {
    char unk00[0x20];
    unsigned char** m_pages;
};

struct FontCompactor {
    char unk00[0x10];
    PagedBuffer* m_buf;
    char unk18[0xe8];
    unsigned int m_pos;

    void WriteByte(unsigned int idx, unsigned char v) {
        m_buf->m_pages[idx >> 12][idx & 0xfff] = v;
    }

    void UpdateMetrics(int a1, int a2, int a3);
};

// src: PC_PDB_2019 0x142427420
void FontCompactor::UpdateMetrics(int ascent, int descent, int leading) {
    unsigned int p = m_pos + 4;
    WriteByte(p, (unsigned char)ascent);
    WriteByte(p + 1, (unsigned char)(ascent >> 8));
    unsigned int p2 = m_pos + 6;
    WriteByte(p2, (unsigned char)descent);
    WriteByte(p2 + 1, (unsigned char)(descent >> 8));
    unsigned int p3 = m_pos + 8;
    WriteByte(p3, (unsigned char)leading);
    WriteByte(p3 + 1, (unsigned char)(leading >> 8));
}
}   // namespace ns_Scaleform_GFx_FontCompactor_UpdateMetrics

// @f4 0x142427590  Scaleform/gfx/gfx_pathdatastorage.h:303
void Scaleform_GFx_PathDataEncoder_UpdateUInt32fixlen(uint64_t self, uint32_t pos, uint32_t v)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + ((static_cast<uint64_t>(pos) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((pos & 0xfff)) + value3) = static_cast<uint8_t>(v);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x20);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + ((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(pos) + 0x1)) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(pos) + 0x1) & 0xfff)) + value7) = static_cast<uint8_t>((v >> 8));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value9 + 0x20);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + ((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(pos) + 0x2)) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(pos) + 0x2) & 0xfff)) + value11) = static_cast<uint8_t>((v >> 16));
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(value13 + 0x20);
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value14 + ((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(pos) + 0x3)) >> 12) * 8));
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(pos) + 0x3) & 0xfff)) + value15) = static_cast<uint8_t>((v >> 0x18));
    return;
}

// @f4 0x142427650  Scaleform/gfx/gfx_pathdatastorage.h:173
namespace ns_Scaleform_GFx_PathDataEncoder_WriteChar {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_uchar(void* self, uint64_t index);

struct Cls {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void Scaleform_GFx_PathDataEncoder_WriteChar(Cls* self, uint8_t v)
{
    Cls* obj = static_cast<Cls*>(self->unk00);
    uint64_t index = obj->unk08 >> 12;
    if (index >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(obj, index);
    }
    uint32_t offset = static_cast<uint32_t>(obj->unk08) & 0xFFF;
    uint8_t* block = static_cast<uint8_t*>(obj->unk20);
    uint8_t* slot = *reinterpret_cast<uint8_t**>(block + index * 8);
    slot[offset] = v;
    ++obj->unk08;
}
}   // namespace ns_Scaleform_GFx_PathDataEncoder_WriteChar

// @f4 0x142427820  Scaleform/gfx/gfx_pathdatastorage.h:450
namespace ns_Scaleform_GFx_PathDataEncoder_WriteLine {
struct PagedBytes;
void Scaleform_ArrayPagedBase_allocatePage_uchar(PagedBytes* bytes, size_t page);

struct PagedBytes {
    void* allocator;
    size_t size, pageCount, pageCapacity;
    uint8_t** pages;

    void Put(const uint8_t& byte) {
        size_t page = size >> 12;
        if (page >= pageCount)
            Scaleform_ArrayPagedBase_allocatePage_uchar(this, page);
        pages[page][size & 0xfff] = byte;
        ++size;
    }
};
struct EdgeEncoder { PagedBytes* output; };
// Write a straight edge using the smallest signed coordinate width that fits both deltas.
uint32_t Scaleform_GFx_PathDataEncoder_WriteLine(EdgeEncoder* encoder, int32_t x, int32_t y) {
    if (x >= -32 && x <= 31 && y >= -32 && y <= 31) {
        encoder->output->Put(uint8_t(4 | (uint8_t(x) << 4)));
        encoder->output->Put(uint8_t(((x >> 4) & 3) | (uint8_t(y) << 2)));
        return 2;
    }
    if (x >= -512 && x <= 511 && y >= -512 && y <= 511) {
        encoder->output->Put(uint8_t(5 | (uint8_t(x) << 4)));
        encoder->output->Put(uint8_t(((x >> 4) & 63) | (uint8_t(y) << 6)));
        encoder->output->Put(uint8_t(y >> 2));
        return 3;
    }
    if (x >= -8192 && x <= 8191 && y >= -8192 && y <= 8191) {
        encoder->output->Put(uint8_t(6 | (uint8_t(x) << 4)));
        encoder->output->Put(uint8_t(x >> 4));
        encoder->output->Put(uint8_t(((x >> 12) & 3) | (uint8_t(y) << 2)));
        encoder->output->Put(uint8_t(y >> 6));
        return 4;
    }
    encoder->output->Put(uint8_t(7 | (uint8_t(x) << 4)));
    encoder->output->Put(uint8_t(x >> 4));
    encoder->output->Put(uint8_t(((x >> 12) & 63) | (uint8_t(y) << 6)));
    encoder->output->Put(uint8_t(y >> 2));
    encoder->output->Put(uint8_t(y >> 10));
    return 5;
}
}   // namespace ns_Scaleform_GFx_PathDataEncoder_WriteLine

// @f4 0x142428b80  Scaleform/gfx/gfx_pathdatastorage.h:277
namespace ns_Scaleform_GFx_PathDataEncoder_WriteSInt16fixlen {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_uchar(void* self, uint64_t index);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    void** unk20;
};

extern "C" void Scaleform_GFx_PathDataEncoder_WriteSInt16fixlen(Cls** self, uint32_t v)
{
    Cls* b = *self;
    uint64_t idx = b->unk08 >> 0xc;
    if (idx >= b->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(b, idx);
    }
    uint32_t ecx = static_cast<uint32_t>(b->unk08) & 0xfff;
    uint8_t* rax = static_cast<uint8_t*>(b->unk20[idx]);
    rax[ecx] = static_cast<uint8_t>(v);
    ++b->unk08;

    Cls* b2 = *self;
    uint64_t idx2 = b2->unk08 >> 0xc;
    int32_t shifted = static_cast<int32_t>(v) >> 8;
    if (idx2 >= b2->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(b2, idx2);
    }
    uint32_t ecx2 = static_cast<uint32_t>(b2->unk08) & 0xfff;
    uint8_t* rax2 = static_cast<uint8_t*>(b2->unk20[idx2]);
    rax2[ecx2] = static_cast<uint8_t>(shifted);
    ++b2->unk08;
}
}   // namespace ns_Scaleform_GFx_PathDataEncoder_WriteSInt16fixlen

// @f4 0x142428c20  Scaleform/gfx/gfx_pathdatastorage.h:331
namespace ns_Scaleform_GFx_PathDataEncoder_WriteUInt15 {
struct ArrayPagedBytes  // src: PDB 1.10.155
{
    void* pAllocator;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    unsigned char** Pages;
};

struct PathDataEncoder  // src: PDB 1.10.155
{
    ArrayPagedBytes* Data;
    unsigned __int64 WriteUInt15(unsigned int v);
};

void Scaleform_ArrayPagedBase_allocatePage_uchar(ArrayPagedBytes* pages, unsigned __int64 pageIndex);

unsigned __int64 PathDataEncoder::WriteUInt15(unsigned int v)
{
    ArrayPagedBytes* data = Data;
    unsigned __int64 written;
    if (v <= 0x7F)
    {
        unsigned __int64 page = data->Size >> 12;
        unsigned char value = (unsigned char)(2 * v);
        if (page >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_uchar(data, page);
        data->Pages[page][data->Size & 0xFFF] = value;
        written = 1;
    }
    else
    {
        unsigned __int64 page = data->Size >> 12;
        unsigned char low = (unsigned char)((2 * v) | 1);
        if (page >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_uchar(data, page);
        unsigned int high = v >> 7;
        data->Pages[page][data->Size & 0xFFF] = low;
        ++data->Size;
        data = Data;
        unsigned __int64 page2 = Data->Size >> 12;
        if (page2 >= Data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_uchar(Data, Data->Size >> 12);
        data->Pages[page2][data->Size & 0xFFF] = (unsigned char)high;
        written = 2;
    }
    ++data->Size;
    return written;
}
}   // namespace ns_Scaleform_GFx_PathDataEncoder_WriteUInt15

// @f4 0x142428d10  Scaleform/gfx/gfx_pathdatastorage.h:259
namespace ns_Scaleform_GFx_PathDataEncoder_WriteUInt16fixlen {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_uchar(void* self, uint64_t index);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    uint8_t** unk20;
};

extern "C" void Scaleform_GFx_PathDataEncoder_WriteUInt16fixlen(Cls** self, uint32_t value)
{
    Cls* b = *self;
    uint64_t idx = b->unk08 >> 0xc;
    if (idx >= b->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(b, idx);
    }
    uint32_t off = static_cast<uint32_t>(b->unk08) & 0xfff;
    b->unk20[idx][off] = static_cast<uint8_t>(value);
    ++b->unk08;

    Cls* b2 = *self;
    uint64_t idx2 = b2->unk08 >> 0xc;
    uint32_t v = value >> 8;
    if (idx2 >= b2->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(b2, idx2);
    }
    uint32_t off2 = static_cast<uint32_t>(b2->unk08) & 0xfff;
    b2->unk20[idx2][off2] = static_cast<uint8_t>(v);
    ++b2->unk08;
}
}   // namespace ns_Scaleform_GFx_PathDataEncoder_WriteUInt16fixlen

// @f4 0x142429050  Scaleform/gfx/gfx_pathdatastorage.h:267
namespace ns_Scaleform_GFx_PathDataEncoder_WriteUInt32fixlen {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_uchar(void* self, uint64_t index);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    void** unk20;
};

extern "C" void Scaleform_GFx_PathDataEncoder_WriteUInt32fixlen(Cls** self, uint32_t value)
{
    Cls* obj = *self;
    uint64_t idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(obj, idx);
    }
    uint32_t off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    uint8_t* base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(value);
    ++obj->unk08;

    uint32_t v = value >> 8;
    obj = *self;
    idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(obj, idx);
    }
    off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(v);
    ++obj->unk08;

    v = value >> 16;
    obj = *self;
    idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(obj, idx);
    }
    off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(v);
    ++obj->unk08;

    v = value >> 24;
    obj = *self;
    idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(obj, idx);
    }
    off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(v);
    ++obj->unk08;
}
}   // namespace ns_Scaleform_GFx_PathDataEncoder_WriteUInt32fixlen

// @f4 0x1424292e0  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_uchar {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_uchar(void* self, uint64_t index);

struct Cls {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Scaleform_ArrayPagedBase_acquireDataPtr_uchar(Cls* self)
{
    uint64_t index = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) >> 12;
    if (index >= self->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_uchar(self, index);
    }
    uint32_t offset = self->unk08 & 0xFFF;
    return reinterpret_cast<uint8_t*>(self->unk20[index]) + offset;
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_uchar

// @f4 0x142429320  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_ContourType {
struct ContourType
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    ContourType** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_ContourType(Object* object, uint64_t blockIndex);

ContourType* Scaleform_ArrayPagedBase_acquireDataPtr_ContourType(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        Scaleform_ArrayPagedBase_allocatePage_ContourType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0x3f;
    ContourType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_ContourType

// @f4 0x142429360  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_GlyphInfoType {
struct GlyphInfoType
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    GlyphInfoType** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_GlyphInfoType(Object* object, uint64_t blockIndex);

GlyphInfoType* Scaleform_ArrayPagedBase_acquireDataPtr_GlyphInfoType(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        Scaleform_ArrayPagedBase_allocatePage_GlyphInfoType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0x3f;
    GlyphInfoType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_GlyphInfoType

// @f4 0x1424293a0  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_KerningPairType {
struct KerningPairType
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    KerningPairType** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_KerningPairType(Object* object, uint64_t blockIndex);

KerningPairType* Scaleform_ArrayPagedBase_acquireDataPtr_KerningPairType(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        Scaleform_ArrayPagedBase_allocatePage_KerningPairType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0x3f;
    KerningPairType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_KerningPairType

// @f4 0x1424293e0  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_VertexType {
struct VertexType
{
    uint32_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    VertexType** blocks;
};

void Scaleform_ArrayPagedBase_allocatePage_VertexType(Object* object, uint64_t blockIndex);

VertexType* Scaleform_ArrayPagedBase_acquireDataPtr_VertexType(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        Scaleform_ArrayPagedBase_allocatePage_VertexType(object, blockIndex);
    }
    uint32_t count = (uint32_t)object->count;
    VertexType* block = object->blocks[blockIndex];
    return &block[count & 0x3f];
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_VertexType

// @f4 0x1424294c0  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_ContourType {
struct MemoryHeap {
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot9();
    virtual void* Allocate(size_t size, uint32_t* flags);
    virtual void* Reallocate(void* block, size_t size);
};
struct BlockTable {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

static inline void* AllocateBlock()
{
    uint32_t flags = 0x105;
    return Scaleform_Memory_pGlobalHeap->Allocate(0x200, &flags);
}

// Appends a freshly allocated block at the given index, growing the table first when needed.
void Scaleform_ArrayPagedBase_allocatePage_ContourType(BlockTable* table, size_t nb)
{
    if (nb >= table->capacity) {
        void** grown;
        if (table->blocks) {
            grown = static_cast<void**>(Scaleform_Memory_pGlobalHeap->Reallocate(table->blocks, table->capacity * 8 + 0x200));
        } else {
            grown = static_cast<void**>(AllocateBlock());
        }
        table->capacity += 0x40;
        table->blocks = grown;
    }
    table->blocks[nb] = AllocateBlock();
    ++table->count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_ContourType

// @f4 0x142429550  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_GlyphInfoType {
struct MemoryHeap {
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot9();
    virtual void* Allocate(size_t size, uint32_t* flags);
    virtual void* Reallocate(void* block, size_t size);
};
struct BlockTable {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

static inline void* AllocateBlock()
{
    uint32_t flags = 0x105;
    return Scaleform_Memory_pGlobalHeap->Allocate(0x200, &flags);
}

// Appends a freshly allocated block at the given index, growing the table first when needed.
void Scaleform_ArrayPagedBase_allocatePage_GlyphInfoType(BlockTable* table, size_t nb)
{
    if (nb >= table->capacity) {
        void** grown;
        if (table->blocks) {
            grown = static_cast<void**>(Scaleform_Memory_pGlobalHeap->Reallocate(table->blocks, table->capacity * 8 + 0x200));
        } else {
            grown = static_cast<void**>(AllocateBlock());
        }
        table->capacity += 0x40;
        table->blocks = grown;
    }
    table->blocks[nb] = AllocateBlock();
    ++table->count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_GlyphInfoType

// @f4 0x1424295e0  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_KerningPairType {
struct MemoryHeap {
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(size_t size, uint32_t* flags);
    virtual void* Reallocate(void* block, size_t size);
};
struct BlockTable {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

static inline void* AllocateBlock()
{
    uint32_t flags = 0x105;
    return Scaleform_Memory_pGlobalHeap->Allocate(0x200, &flags);
}

// Appends a freshly allocated block at the given index, growing the table first when needed.
void Scaleform_ArrayPagedBase_allocatePage_KerningPairType(BlockTable* table, size_t nb)
{
    if (nb >= table->capacity) {
        void** grown;
        if (table->blocks) {
            grown = static_cast<void**>(Scaleform_Memory_pGlobalHeap->Reallocate(table->blocks, table->capacity * 8 + 0x200));
        } else {
            grown = static_cast<void**>(AllocateBlock());
        }
        table->capacity += 0x40;
        table->blocks = grown;
    }
    table->blocks[nb] = AllocateBlock();
    ++table->count;
}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_KerningPairType

// @f4 0x142429670  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_VertexType {
// Stand-in for the Scaleform global heap and its vtable layout.
struct MemoryHeap
{
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void reserved9() = 0;
    virtual void* Alloc(size_t bytes, const uint32_t* category) = 0;   // src: PDB 1.10.155
    virtual void* Realloc(void* ptr, size_t bytes) = 0;                // src: PDB 1.10.155
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

// Layout of the paged array object.
struct PageArray
{
    size_t field0;
    size_t field1;
    size_t numPages;   // src: PDB 1.10.155
    size_t maxPages;   // src: PDB 1.10.155
    void** pages;      // src: PDB 1.10.155
};

// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::VertexType,6,64,
//     Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::VertexType,261>>::allocatePage
// src: PDB 1.10.155
void Scaleform_ArrayPagedBase_allocatePage_VertexType(PageArray* array, size_t nb)
{
    uint32_t category;
    if (nb >= array->maxPages)
    {
        void** newPages;
        if (array->pages)
            newPages = static_cast<void**>(((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Realloc(array->pages, (array->maxPages + 64) * sizeof(void*)));
        else
        {
            category = 261;
            newPages = static_cast<void**>(((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Alloc(64 * sizeof(void*), &category));
        }
        array->maxPages += 64;
        array->pages = newPages;
    }
    category = 261;
    array->pages[nb] = (((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Alloc(256, &category));
    ++array->numPages;
}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_VertexType

// @f4 0x142429700  Scaleform/gfx/GFx_FontCompactor.h:602
namespace ns_Scaleform_GFx_FontCompactor_cmpKerningPairs {
namespace Scaleform { namespace GFx {

class FontCompactor
{
public:
    struct KerningPairType
    {
        uint16_t char1;
        uint16_t char2;
        int16_t adjustment;
    };
};

// src: reasoned name (the order in which FontCompactor::EndFont sorts the kerning pairs)
bool KerningPairLess(const FontCompactor::KerningPairType& a, const FontCompactor::KerningPairType& b)
{
    if (a.char1 != b.char1)
        return a.char1 < b.char1;
    return a.char2 < b.char2;
}

} }
}   // namespace ns_Scaleform_GFx_FontCompactor_cmpKerningPairs

// @f4 0x142429720  Scaleform/gfx/GFx_FontCompactor.cpp:149
namespace ns_Scaleform_GFx_FontCompactor_computeBounds {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontCompactor.cpp, FontCompactor::computeBounds
// src: PC_PDB_2019 0x142429720

extern "C" float floorf(float);

namespace Scaleform {
typedef size_t UPInt;
typedef short SInt16;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e { PageShift = PageSh, PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
private:
    void*       pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

namespace Render { namespace Math2D {
typedef float CoordType;
inline void PointOnQuadCurve(CoordType x1, CoordType y1,
                             CoordType x2, CoordType y2,
                             CoordType x3, CoordType y3,
                             CoordType t,
                             CoordType* x, CoordType* y)
{
    CoordType x12  = x1  + t*(x2  - x1);
    CoordType y12  = y1  + t*(y2  - y1);
    CoordType x23  = x2  + t*(x3  - x2);
    CoordType y23  = y2  + t*(y3  - y2);
                *x = x12 + t*(x23 - x12);
                *y = y12 + t*(y23 - y12);
}
inline CoordType QuadCurveExtremum(CoordType x1, CoordType x2, CoordType x3)
{
    CoordType dx = 2 * x2 - x1 - x3;
    return (dx == 0) ? -1 : (x2 - x1) / dx;
}
}}

namespace GFx {

class FontCompactor
{
public:
    void computeBounds(int* x1, int* y1, int* x2, int* y2) const;
private:
    struct VertexType { SInt16 x, y; };
    struct ContourType { unsigned DataStart; unsigned DataSize; };
    static inline void extendBounds(int* x1, int* y1, int* x2, int* y2, int x, int y);

    char pad0[48];
    ArrayPaged<VertexType, 6, 64>  TmpVertices;
    ArrayPaged<ContourType, 6, 64> TmpContours;
    ArrayPaged<VertexType, 6, 64>  TmpContour;
    char pad1[144];
};

inline void FontCompactor::extendBounds(int* x1, int* y1, int* x2, int* y2,
                                        int x, int y)
{
    if (x < *x1) *x1 = x;
    if (y < *y1) *y1 = y;
    if (x > *x2) *x2 = x;
    if (y > *y2) *y2 = y;
}

void FontCompactor::computeBounds(int* x1, int* y1, int* x2, int* y2) const
{
    *x1 =  16383;
    *y1 =  16383;
    *x2 = -16383;
    *y2 = -16383;

    unsigned i, j;
    for (i = 0; i < TmpContours.GetSize(); ++i)
    {
        const ContourType& c = TmpContours[i];
        VertexType v1 = TmpVertices[c.DataStart];
        v1.x >>= 1;
        extendBounds(x1, y1, x2, y2, v1.x, v1.y);
        for (j = 1; j < c.DataSize; ++j)
        {
            const VertexType& v2 = TmpVertices[c.DataStart + j];
            if(v2.x & 1)
            {
                const VertexType& v3 = TmpVertices[++j + c.DataStart];

                float t, x, y;
                t = Render::Math2D::QuadCurveExtremum(float(v1.x), float(v2.x >> 1), float(v3.x >> 1));
                if (t > 0 && t < 1)
                {
                    Render::Math2D::PointOnQuadCurve(float(v1.x),      float(v1.y),
                                                  float(v2.x >> 1), float(v2.y),
                                                  float(v3.x >> 1), float(v3.y),
                                                  t, &x, &y);
                    extendBounds(x1, y1, x2, y2, int(floorf(x) + 0.5f), int(floorf(y) + 0.5f));
                }
                t = Render::Math2D::QuadCurveExtremum(float(v1.y), float(v2.y), float(v3.y));
                if (t > 0 && t < 1)
                {
                    Render::Math2D::PointOnQuadCurve(float(v1.x),      float(v1.y),
                                                  float(v2.x >> 1), float(v2.y),
                                                  float(v3.x >> 1), float(v3.y),
                                                  t, &x, &y);
                    extendBounds(x1, y1, x2, y2, int(floorf(x) + 0.5f), int(floorf(y) + 0.5f));
                }
                v1 = v3;
            }
            else
                v1 = v2;

            v1.x >>= 1;
            extendBounds(x1, y1, x2, y2, v1.x, v1.y);
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_FontCompactor_computeBounds

// @f4 0x142429e50  Scaleform/gfx/GFx_FontCompactor.cpp:53
namespace ns_Scaleform_GFx_FontCompactor_normalizeLastContour {
namespace Scaleform {
namespace Render {

struct AllocInfo {
    uint32_t StatId;
    explicit AllocInfo(uint32_t statId) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void vfunc8() = 0;
    virtual void vfunc9() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
};

struct PackedVertex {
    int16_t x;
    int16_t y;

    bool operator==(const PackedVertex& other) const {
        return x == other.x && y == other.y;
    }
};

struct PackedContour {
    uint32_t StartVertex;
    uint32_t NumVertices;
};

template <class T>
struct PagedArray64;

}  // namespace Render
}  // namespace Scaleform

extern Scaleform::Render::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ArrayPagedBase_allocatePage_VertexType(Scaleform::Render::PagedArray64<Scaleform::Render::PackedVertex>* arr, size_t pageIdx);

namespace Scaleform {
namespace Render {

// Paged array with 64 elements per page (PageShift = 6) and pointer-pool growth of 64 pages.
template <class T>
struct PagedArray64 {
    void* Allocator;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;

    const T& operator[](size_t i) const {
        return Pages[i >> 6][i & 0x3f];
    }

    T& operator[](size_t i) {
        return Pages[i >> 6][i & 0x3f];
    }

    const T& Last() const {
        return (*this)[Size - 1];
    }

    T& Last() {
        return (*this)[Size - 1];
    }

    void CutAt(size_t size) {
        if (size < Size) {
            Size = size;
        }
    }

    void PopBack() {
        if (Size) {
            --Size;
        }
    }

    void Clear() {
        Size = 0;
    }

    void WriteAtEnd(size_t pageIdx, const T& val) {
        Pages[pageIdx][Size & 0x3f] = val;
        ++Size;
    }

    void PushBack(const T& val) {
        size_t pageIdx = Size >> 6;
        if (pageIdx >= NumPages) {
            Scaleform_ArrayPagedBase_allocatePage_VertexType(this, pageIdx);
        }
        WriteAtEnd(pageIdx, val);
    }

    // Inlined page allocation used when appending normalized vertices back into the contour buffer.
    void AllocPageInline(size_t pageIdx) {
        if (pageIdx >= MaxPages) {
            if (Pages) {
                Pages = (T**)Scaleform_Memory_pGlobalHeap->Realloc(Pages, (MaxPages + 64) * sizeof(T*));
            } else {
                AllocInfo info(0x105);
                Pages = (T**)Scaleform_Memory_pGlobalHeap->Alloc(64 * sizeof(T*), &info);
            }
            MaxPages += 64;
        }
        AllocInfo info(0x105);
        Pages[pageIdx] = (T*)Scaleform_Memory_pGlobalHeap->Alloc(64 * sizeof(T), &info);
        ++NumPages;
    }

    void PushBackDirect(const T& val) {
        size_t pageIdx = Size >> 6;
        if (pageIdx >= NumPages) {
            AllocPageInline(pageIdx);
        }
        WriteAtEnd(pageIdx, val);
    }
};

class ShapePathPacker {
public:
    size_t unk00;
    size_t unk08;
    size_t unk10;
    size_t unk18;
    size_t unk20;
    size_t unk28;
    PagedArray64<PackedVertex> Vertices;
    PagedArray64<PackedContour> Contours;
    PagedArray64<PackedVertex> TempVertices;

    void CloseLastContour();
};

// Close and normalize the current contour: drop a duplicate closing vertex, discard contours
// with fewer than 3 vertices, or rotate so the contour begins at its lexicographically minimum vertex.
void ShapePathPacker::CloseLastContour() {  // src: reasoned
    PackedVertex v1;
    PackedContour& contour = Contours.Last();
    PackedVertex lastVertex = Vertices.Last();
    if ((lastVertex.x & 1) == 0) {
        v1 = Vertices[contour.StartVertex];
        if (v1 == lastVertex) {
            --contour.NumVertices;
            Vertices.PopBack();
        }
    }

    if (contour.NumVertices < 3) {
        Vertices.CutAt(contour.StartVertex);
        Contours.PopBack();
        return;
    }

    int minX = Vertices[contour.StartVertex].x >> 1;
    int minY = Vertices[contour.StartVertex].y;
    uint32_t minIdx = 0;

    for (uint32_t i = 1; i < contour.NumVertices; ++i) {
        v1 = Vertices[contour.StartVertex + i];
        if (v1.x & 1) {
            ++i;
            continue;
        }
        if (v1.y < minY) {
            minY = v1.y;
            minIdx = i;
        } else if (v1.y == minY) {
            if ((v1.x >> 1) < minX) {
                minX = v1.x;
                minIdx = i;
            }
        }
    }

    if (minIdx == 0) {
        return;
    }

    TempVertices.Clear();
    v1 = Vertices[contour.StartVertex + minIdx];
    v1.x &= ~1;
    TempVertices.PushBack(v1);

    uint32_t pos = minIdx;
    for (uint32_t i = 1; i < contour.NumVertices; ++i) {
        ++pos;
        v1 = Vertices[contour.StartVertex + (pos % contour.NumVertices)];
        if (v1.x & 1) {
            ++i;
            ++pos;
            PackedVertex vNext = Vertices[contour.StartVertex + (pos % contour.NumVertices)];
            TempVertices.PushBack(v1);
            TempVertices.PushBack(vNext);
        } else {
            if ((TempVertices.Last().x >> 1) != (v1.x >> 1) || v1.y != TempVertices.Last().y) {
                TempVertices.PushBack(v1);
            }
        }
    }

    Vertices.CutAt(contour.StartVertex);
    for (uint32_t i = 0; i < TempVertices.Size; ++i) {
        Vertices.PushBackDirect(TempVertices[i]);
    }
    contour.NumVertices = (uint32_t)TempVertices.Size;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontCompactor_normalizeLastContour

// @f4 0x14242a2c0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ushort_AllocatorGH {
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

typedef uint16_t ValT;
typedef FixedSizeHash<uint16_t> HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorGH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14242a2c0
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

    TargetHashSet newHash;
    {
        AllocInfo info;
        info.StatId = 2;
        newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    }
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
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ushort_AllocatorGH

// @f4 0x14242a410  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_FontCompactor_ContourKeyType {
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
class FontCompactor {
public:
    struct ContourKeyType {
        uint64_t unk00;
        uint32_t HashValue;
        uint32_t unk0c;
        __forceinline uint64_t operator()(const ContourKeyType& data) const {
            return data.HashValue;
        }
    };
};
}

typedef GFx::FontCompactor::ContourKeyType ValT;
typedef HashsetCachedEntry<ValT, ValT> EntryT;
typedef HashSetBase<ValT, ValT, ValT, AllocatorGH<ValT, 0x105>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14242a410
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
    info.StatId = 0x105;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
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
        if (pTable) { Scaleform_Memory_pGlobalHeap->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_FontCompactor_ContourKeyType

// @f4 0x14242a540  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_GlyphKeyType {
struct AllocInfo
{
    uint32_t statId;
    AllocInfo(uint32_t id) : statId(id) {}
};

class MemoryHeap
{
public:
    virtual void v00(); virtual void Size(); virtual void GetMemoryStats(); virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl(); virtual void DeallocateAlignImpl(); virtual void TryAllocateImpl(); virtual void GetName();
    virtual void Allocate(); virtual void Deallocate();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);    // +0x50
    virtual void TotalSize();
    virtual void Free(void* p);                                            // +0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Value
{
    void* key;
    uint32_t hash;
};

struct Entry
{
    int64_t nextInChain;        // 0x00
    uint64_t pad08;             // 0x08
    Value value;      // 0x10

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear() { nextInChain = -2; }
};

struct Table
{
    uint64_t entryCount;        // 0x00
    uint64_t sizeMask;          // 0x08
};

uint64_t Scaleform_Alg_UpperBit(uint64_t value);

struct HashSet
{
    Table* table;

    HashSet() : table(0) {}

    Entry& E(uint64_t index)
    {
        return ((Entry*)(table + 1))[index];
    }

    void Scaleform_HashSetBase_Clear_GlyphKeyType();
    void Scaleform_HashSetBase_add_GlyphKeyType(void* heap, const Value& value, uint64_t hash);
    void Scaleform_HashSetBase_setRawCapacity_GlyphKeyType(void* heap, uint64_t newSize);
    void Add(void* heap, const Value& value)
    {
        uint64_t hash = value.hash;
        Scaleform_HashSetBase_add_GlyphKeyType(heap, value, hash);
    }
};

void HashSet::Scaleform_HashSetBase_setRawCapacity_GlyphKeyType(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0)
    {
        Scaleform_HashSetBase_Clear_GlyphKeyType();
        return;
    }
    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = (int)Scaleform_Alg_UpperBit(newSize - 1) + 1;
        newSize = (uint64_t)1 << bits;
    }

    HashSet newHash;
    AllocInfo info(0x105);
    newHash.table = (Table*)Scaleform_Memory_pGlobalHeap->Alloc(sizeof(Table) + sizeof(Entry) * newSize, &info);
    newHash.table->entryCount = 0;
    newHash.table->sizeMask = newSize - 1;
    for (uint64_t i = 0; i < newSize; ++i)
        newHash.E(i).nextInChain = -2;

    if (table)
    {
        for (uint64_t i = 0, n = table->sizeMask; i <= n; ++i)
        {
            Entry* e = &E(i);
            if (!e->IsEmpty())
            {
                newHash.Add(pheapAddr, e->value);
                e->Clear();
            }
        }
        if (table)
            Scaleform_Memory_pGlobalHeap->Free(table);
    }
    table = newHash.table;
    newHash.table = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GlyphKeyType
