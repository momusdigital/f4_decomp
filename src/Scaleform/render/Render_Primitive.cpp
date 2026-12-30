// Functions of Scaleform/render/Render_Primitive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <stddef.h>
#include <intrin.h>
#include <type_traits>
#include <string.h>
#include "shared/GMemoryHeap.h"
#include "shared/Pointer.h"
#include "shared/ObjectSlot.h"
#include "shared/RefObj.h"
#include "shared/StringData.h"
#include "shared/ScaleformHeap.h"
#include "shared/RefCounted.h"
#include "shared/TableEntry.h"
#include "enums/Scaleform_Render.h"

// @f4 0x142329510  Scaleform/kernel/sf_hash.h:933
namespace ns_Scaleform_HashSet_Add_Render {
uint64_t Scaleform_Render_GradientData_GetHashValue(uint64_t, float);
uint64_t Scaleform_HashSetBase_add_GradientImage(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_HashSet_Add_Render(uint64_t self, uint64_t key)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(key);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
    const float value3 = *reinterpret_cast<const float*>(value1 + 0x40);
    const uint64_t callResult1 = Scaleform_Render_GradientData_GetHashValue(value2, value3);
    return Scaleform_HashSetBase_add_GradientImage(self, self, key, callResult1);
}
}   // namespace ns_Scaleform_HashSet_Add_Render

// @f4 0x142329550  Scaleform/kernel/sf_hash.h:283
uint64_t Scaleform_Render_GradientData_GetHashValue(uint64_t, float);
uint64_t Scaleform_HashSetBase_add_GradientImage(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_HashSetBase_Add_GradientImage(uint64_t self, uint64_t pmemAddr, uint64_t key)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(key);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
    const float value3 = *reinterpret_cast<const float*>(value1 + 0x40);
    const uint64_t callResult1 = Scaleform_Render_GradientData_GetHashValue(value2, value3);
    return Scaleform_HashSetBase_add_GradientImage(self, pmemAddr, key, callResult1);
}

// @f4 0x142329650  Scaleform/kernel/sf_hash.h:392
namespace ns_Scaleform_HashSetBase_GetAlt_GradientImage {
struct GradientKey { void* value; float weight; };
struct Entry { void* value; void* field08; void* field10; };
struct Storage { void* field00; uint64_t mask; void* field10; void* field18; Entry entries[1]; };
struct Table { Storage* storage; };
uint64_t Scaleform_Render_GradientData_GetHashValue(void*, float);
int64_t Scaleform_HashSetBase_findIndexCore_GradientImage(Table*, GradientKey*, uint64_t);
bool Scaleform_HashSetBase_GetAlt_GradientImage(Table* table, GradientKey* key, void** pval)
{
    if (table->storage) {
        uint64_t hash = Scaleform_Render_GradientData_GetHashValue(key->value, key->weight);
        int64_t index = Scaleform_HashSetBase_findIndexCore_GradientImage(table, key, table->storage->mask & hash);
        if (index >= 0) {
            if (pval)
                *pval = table->storage->entries[index].value;
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_GradientImage

// @f4 0x1423296d0  Scaleform/kernel/sf_hash.h:392
struct Scaleform_HashSetBase_GetAlt_PrimitiveFill_Key {
    uint32_t first;
    uint32_t second;
    uint8_t lowByte;
    uint8_t highByte;
    char unknown0A[6];
    uint64_t third;
    uint64_t fourth;
    uint32_t* fifth;

    uint64_t Hash() const
    {
        uint32_t bytes = (uint32_t)((highByte << 2) ^ lowByte) << 2;
        return (uint64_t)bytes ^ *fifth ^ (third >> 2) ^ second ^ fourth ^ first;
    }
};

struct Scaleform_HashSetBase_GetAlt_PrimitiveFill_Entry {
    char unknown0[0x10];
    void* value;
};

struct Scaleform_HashSetBase_GetAlt_PrimitiveFill_TableData {
    char unknown0[8];
    uint64_t sizeMask;
    Scaleform_HashSetBase_GetAlt_PrimitiveFill_Entry entries[1];
};

struct Scaleform_HashSetBase_GetAlt_PrimitiveFill_Set {
    Scaleform_HashSetBase_GetAlt_PrimitiveFill_TableData* table;

    int64_t Scaleform_HashSetBase_findIndexCore_PrimitiveFill(const Scaleform_HashSetBase_GetAlt_PrimitiveFill_Key& key, uint64_t hash);
    bool Scaleform_HashSetBase_GetAlt_PrimitiveFill(const Scaleform_HashSetBase_GetAlt_PrimitiveFill_Key& key, void** out);
};

// Looks the key up in the hash table and stores the entry's value in the output when it is present.
bool Scaleform_HashSetBase_GetAlt_PrimitiveFill_Set::Scaleform_HashSetBase_GetAlt_PrimitiveFill(const Scaleform_HashSetBase_GetAlt_PrimitiveFill_Key& key, void** out)
{
    if (table) {
        uint64_t hash = key.Hash();
        hash &= table->sizeMask;
        int64_t index = Scaleform_HashSetBase_findIndexCore_PrimitiveFill(key, hash);
        if (index >= 0) {
            if (out) {
                *out = table->entries[index].value;
            }
            return true;
        }
    }
    return false;
}

// @f4 0x142329780  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_GradientImage {
struct GradientImage
{
	char pad00[0x30];
	void* source;               // 0x30
	char pad38[0x40 - 0x38];
	float scale;                // 0x40
};

struct Entry
{
	int64_t next;               // 0x00: -2 = free slot, -1 = end of chain
	uint64_t bucket;            // 0x08
	void* key;                  // 0x10
};

struct Table
{
	int64_t count;              // 0x00
	uint64_t mask;              // 0x08
	Entry entries[1]; // 0x10
};

struct Map
{
	void Scaleform_HashSetBase_RemoveAlt_GradientImage(GradientImage** key);

	Table* table;
};

uint64_t Scaleform_Render_GradientData_GetHashValue(void* source, float scale) throw();

void Map::Scaleform_HashSetBase_RemoveAlt_GradientImage(GradientImage** key)
{
	if (table)
	{
		GradientImage* object = *key;
		void* source0 = object->source;
		float scale = object->scale;
		uint64_t hash = Scaleform_Render_GradientData_GetHashValue(source0, scale);
		Table* t = table;
		int64_t current = t->mask & hash;
		Entry* entry = &t->entries[current];
		if (entry->next != -2 && entry->bucket == current)
		{
			uint64_t bucket = current;
			int64_t previous = -1;
			for (;;)
			{
				if (entry->bucket == bucket && entry->key == *key)
				{
					if (bucket == current)
					{
						int64_t next = entry->next;
						if (next != -1)
						{
							entry->next = -2;
							Entry* source = &t->entries[next];
							entry->next = source->next;
							entry->bucket = source->bucket;
							entry->key = source->key;
							entry = source;
						}
					}
					else
					{
						t->entries[previous].next = entry->next;
					}
					entry->next = -2;
					--table->count;
					return;
				}
				previous = current;
				current = entry->next;
				if (current == -1)
					return;
				entry = &t->entries[current];
			}
		}
	}
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_GradientImage

// @f4 0x142329870  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_PrimitiveFill {
// src: PC_PDB_2019 0x142329870 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class template, members NextInChain, HashValue, Value)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const HashsetCachedEntry& src) : NextInChain(src.NextInChain), HashValue(src.HashValue), Value(src.Value) {}

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        size_t GetCachedHash(size_t) const { return HashValue; }
        void Clear() { NextInChain = -2; }

        ptrdiff_t NextInChain;
        size_t HashValue;
        ValT Value;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (struct, the fill kind and the colour word)
        enum PrimitiveFillType
        {
            PrimFill_None
        };

        // src: PDB 1.10.155 (struct, member Raw)
        struct Color
        {
            unsigned long ToColor32() const { return Raw; }

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (struct, member Fill)
        struct ImageFillMode
        {
            unsigned char Fill;
        };

        // src: PDB 1.10.155 (class, referred to through pointers only)
        class Texture;

        // src: PDB 1.10.155 (class template, member pObject)
        template <class ObjT>
        class Ptr
        {
        public:
            ObjT* GetPtr() const { return pObject; }

            ObjT* pObject;
        };

        // src: PDB 1.10.155 (class, member Size)
        class VertexFormat
        {
        public:
            unsigned Size;
        };

        // src: PDB 1.10.155 (struct, members Type, SolidColor, FillModes, Textures, pFormat and the comparison)
        struct PrimitiveFillData
        {
            size_t GetHashValue() const
            {
                return Type ^ SolidColor.ToColor32() ^
                       (FillModes[0].Fill << 2) ^ (FillModes[1].Fill << 4) ^
                       (((size_t)Textures[0].GetPtr()) >> 2) ^ ((size_t)Textures[1].GetPtr()) ^
                       pFormat->Size;
            }

            PrimitiveFillType Type;
            Color SolidColor;
            ImageFillMode FillModes[2];
            unsigned char unknown00a[6];
            Ptr<Texture> Textures[2];
            const VertexFormat* pFormat;
        };

        // src: PDB 1.10.155 (class, member Data after the reference-counting head, the hash functor)
        class PrimitiveFill
        {
        public:
            struct PtrHashFunctor
            {
                size_t operator()(const PrimitiveFill* fill) const { return fill->GetHashValue(); }
                size_t operator()(const PrimitiveFillData& data) const { return data.GetHashValue(); }
            };

            size_t GetHashValue() const { return Data.GetHashValue(); }
            const PrimitiveFillData& GetData() const { return Data; }

            unsigned char unknown000[0x10];
            PrimitiveFillData Data;
        };

    }

    // src: PDB 1.10.155 (class template, member pTable, the table header)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class KeyT>
        void RemoveAlt(const KeyT& key);

        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };
        TableType* pTable;

    private:
        EntryT& E(size_t index) { return *(((EntryT*)(pTable + 1)) + index); }
    };

    template <>
    template <>
    void HashSetBase<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor, Render::PrimitiveFill::PtrHashFunctor,
        AllocatorLH<Render::PrimitiveFill*, 2>, HashsetCachedEntry<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> >::
        RemoveAlt<Render::PrimitiveFill*>(Render::PrimitiveFill* const& key)
    {
        typedef HashsetCachedEntry<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> Entry;

        if (pTable == 0)
            return;

        size_t hashValue = Render::PrimitiveFill::PtrHashFunctor()(key);
        ptrdiff_t index = hashValue & pTable->SizeMask;

        Entry* entry = &E(index);
        if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != (size_t)index))
            return;

        ptrdiff_t homeIndex = index;
        ptrdiff_t priorIndex = -1;

        while ((entry->GetCachedHash(pTable->SizeMask) != (size_t)homeIndex) || !(entry->Value == key))
        {
            priorIndex = index;
            index = entry->NextInChain;
            if (index == -1)
                return;
            entry = &E(index);
        }

        if (homeIndex == index)
        {
            if (!entry->IsEndOfChain())
            {
                Entry* follower = &E(entry->NextInChain);
                entry->Clear();
                new (entry) Entry(*follower);
                entry = follower;
            }
        }
        else
        {
            E(priorIndex).NextInChain = entry->NextInChain;
        }

        entry->Clear();
        pTable->EntryCount--;
    }
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_PrimitiveFill

// @f4 0x142329980  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_GradientImage {
extern void Scaleform_HashSetBase_setRawCapacity_GradientImage(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct Entry {
    intptr_t NextInChain;
    size_t HashValue;
    uint64_t Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return ((Entry*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x142329980
void HashSetBase::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_GradientImage(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_GradientImage(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_GradientImage

// @f4 0x142329ad0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_PrimitiveFill {
extern void Scaleform_HashSetBase_setRawCapacity_PrimitiveFill(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct Entry {
    intptr_t NextInChain;
    size_t HashValue;
    uint64_t Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const uint64_t& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return ((Entry*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const uint64_t& key, size_t hashValue);
};

// Inserts an entry into the coalesced Scaleform hash set.
// src: PC_PDB_2019 0x142329ad0
void HashSetBase::add(void* pmemAddr, const uint64_t& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_PrimitiveFill(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_PrimitiveFill(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_PrimitiveFill

// @f4 0x142329c20  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_GradientImage {
// A lookup key: an object to identify and a float value.  src: reasoned name
struct GradientKey {
    void* object;   // +0x00
    float value;    // +0x08
};

uint64_t Scaleform_Render_GradientData_GetHashValue(void* object, float value);
int64_t Scaleform_HashSetBase_findIndexCore_GradientImage(void** table, GradientKey* key, uint64_t filter);

// Looks a key up in the table's hash chain.  src: reasoned name
int64_t Scaleform_HashSetBase_findIndexAlt_GradientImage(void** table, GradientKey* key)
{
    if (*table == NULL)
        return -1;

    uint64_t hash = Scaleform_Render_GradientData_GetHashValue(key->object, key->value);
    uint64_t filter = ((uint64_t*)*table)[1];
    return Scaleform_HashSetBase_findIndexCore_GradientImage(table, key, filter & hash);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_GradientImage

// @f4 0x142329ce0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_GradientImage {
// src: PC_PDB_2019 0x142329ce0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class template, members NextInChain, HashValue, Value)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        size_t GetCachedHash(size_t) const { return HashValue; }

        ptrdiff_t NextInChain;
        size_t HashValue;
        ValT Value;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class, members pMorphTo and the comparison, a kept copy)
        class GradientData
        {
        public:
            bool operator==(const GradientData& other) const;
            const GradientData* GetMorphTo() const { return pMorphTo; }

            unsigned char unknown000[0x28];
            const GradientData* pMorphTo;
        };

        // src: PDB 1.10.155 (struct, members pData and MorphRatio)
        struct GradientKey
        {
            const GradientData* pData;
            float MorphRatio;
        };

        // src: PDB 1.10.155 (class, members pData and MorphRatio, the hash functor; gaps named by offset)
        class GradientImage
        {
        public:
            struct PtrHashFunctor
            {
                size_t operator()(const GradientImage* image) const;
                size_t operator()(const GradientKey& key) const;
            };

            const GradientData* GetGradientData() const { return pData; }
            float GetMorphRatio() const { return MorphRatio; }

            unsigned char unknown000[0x30];
            const GradientData* pData;
            unsigned char unknown038[8];
            float MorphRatio;
        };

        // The image matches a key when the gradient data match and, if the key's data morphs, the morph ratios match too.
        inline bool operator==(const GradientImage* image, const GradientKey& key)
        {
            return (*image->GetGradientData()) == (*key.pData) &&
                   (key.pData->GetMorphTo() == 0 || image->GetMorphRatio() == key.MorphRatio);
        }
    }

    // src: PDB 1.10.155 (class template, member pTable, the table header)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class KeyT>
        ptrdiff_t findIndexCore(const KeyT& key, size_t hashValue) const;

        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };
        TableType* pTable;

    private:
        const EntryT& E(size_t index) const { return *(((const EntryT*)(pTable + 1)) + index); }
    };

    template <>
    template <>
    ptrdiff_t HashSetBase<Render::GradientImage*, Render::GradientImage::PtrHashFunctor, Render::GradientImage::PtrHashFunctor,
        AllocatorLH<Render::GradientImage*, 2>, HashsetCachedEntry<Render::GradientImage*, Render::GradientImage::PtrHashFunctor> >::
        findIndexCore<Render::GradientKey>(const Render::GradientKey& key, size_t hashValue) const
    {
        size_t index = hashValue;
        const HashsetCachedEntry<Render::GradientImage*, Render::GradientImage::PtrHashFunctor>* entry = &E(index);

        if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
        {
            if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                return index;

            index = entry->NextInChain;
            if (index == (size_t)-1)
                break;

            entry = &E(index);
        }
        return -1;
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_GradientImage

// @f4 0x142329da0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_PrimitiveFill {
// Scaleform::HashSetBase<PrimitiveFill*, ...>::findIndexCore<PrimitiveFillData>
// Original source: Scaleform/Render/Render_Primitive.cpp (template in Kernel/SF_Hash.h).

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

template <class T>
class Ptr
{
    T* pObject;

public:
    bool operator==(const Ptr& other) const { return pObject == other.pObject; }
};

namespace Render
{
enum PrimitiveFillType : int;

class Color
{
public:
    unsigned int Raw;

    Color() {}
    Color(const Color& c) { Raw = c.Raw; }
    bool operator==(Color c) const { return Raw == c.Raw; }
};

struct ImageFillMode
{
    unsigned char Fill;

    ImageFillMode() {}
    ImageFillMode(const ImageFillMode& src) : Fill(src.Fill) {}
    bool operator==(ImageFillMode other) const { return Fill == other.Fill; }
};

class Texture;
struct VertexFormat;

// VertexFormat::operator== at 0x14232b6a0 (unnamed in the shared symbol map).
bool Scaleform_Render_VertexFormat_operator_eq(const VertexFormat* a, const VertexFormat* b);

struct PrimitiveFillData
{
    PrimitiveFillType   Type;
    Color               SolidColor;
    ImageFillMode       FillModes[2];
    Ptr<Texture>        Textures[2];
    const VertexFormat* pFormat;

    bool operator==(const PrimitiveFillData& other) const
    {
        return (Type == other.Type) &&
               (SolidColor == other.SolidColor) &&
               (FillModes[0] == other.FillModes[0]) &&
               (FillModes[1] == other.FillModes[1]) &&
               (Textures[0] == other.Textures[0]) &&
               (Textures[1] == other.Textures[1]) &&
               ((pFormat == other.pFormat) || Scaleform_Render_VertexFormat_operator_eq(pFormat, other.pFormat));
    }
};

class PrimitiveFill
{
public:
    struct PtrHashFunctor;

    void*             vfptr;
    unsigned int      RefCount;
    PrimitiveFillData Data;     // +0x10

    const PrimitiveFillData& GetData() const { return Data; }
};
} // namespace Render

template <class T, unsigned LH = 2>
struct AllocatorLH;

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    enum
    {
        FreeMask = -2,
        NullMask = -1
    };

    SPInt NextInChain;
    UPInt HashValue;
    C     Value;

    bool  IsEmpty() const { return NextInChain == FreeMask; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
};

template <class C, class HashF, class AltHashF = HashF,
          class Allocator = AllocatorLH<C>, class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

private:
    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const; // src: PC_PDB_2019 0x142329da0

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
SPInt HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexCore(const K& key, UPInt hashValue) const
{
    // Q14: In Render_Primitive.cpp, VertexFormat::operator== (0x14232b6a0) is visible in the
    // same TU and read-only, so pTable is kept in rbp across the call without reloading this->pTable.
    const TableType* ptable = pTable;
    UPInt index = hashValue;
    const Entry* e = (const Entry*)(ptable + 1) + index;

    if (e->IsEmpty() || (e->GetCachedHash(ptable->SizeMask) != index))
        return -1;

    for (;;)
    {
        if (e->GetCachedHash(ptable->SizeMask) == hashValue && (e->Value->GetData() == key))
            return (SPInt)index;

        index = (UPInt)e->NextInChain;
        if (index == (UPInt)-1)
            break;

        e = (const Entry*)(ptable + 1) + index;
    }
    return -1;
}

typedef HashSetBase<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> PrimitiveFillSet;
template SPInt PrimitiveFillSet::findIndexCore<Render::PrimitiveFillData>(const Render::PrimitiveFillData& key, UPInt hashValue) const;
} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_PrimitiveFill

// @f4 0x14232a180  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_ctor_Render_Primitive {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Mesh_ctor_Render_Primitive(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Mesh_ctor_Render_Primitive(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_ctor_Render_Primitive

// @f4 0x14232a1c0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_ctor_Render_Primitive_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Mesh_ctor_Render_Primitive_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Mesh_ctor_Render_Primitive_2(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_ctor_Render_Primitive_2

// @f4 0x14232a210  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_MeshProvider_ctor {
struct MeshProvider
{
    virtual void unknown000();
    virtual void AddRef();
};


ObjectSlot* Scaleform_Ptr_Scaleform_Render_MeshProvider_ctor(ObjectSlot* slot, MeshProvider* pobj)
{
    if (pobj)
        pobj->AddRef();
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_MeshProvider_ctor

// @f4 0x14232a330  Scaleform/render/Render_Primitive.cpp:952
namespace ns_Scaleform_Render_CacheablePrimitive_ctor {
extern const unsigned char Scaleform_RefCountImplCore_vftable[];
extern const unsigned char Scaleform_Render_CacheablePrimitive_vftable_RefCountBase[];
extern const unsigned char Scaleform_Render_CacheablePrimitive_vftable_RenderQueueItem[];

namespace Scaleform {

class RefCountImplCore {
public:
    void** vftable;
    volatile int RefCount;
};

namespace Render {

template <class T, int Stat>
class RefCountBaseStatImpl : public RefCountImplCore {};

template <class T, int Stat>
class RefCountBase : public RefCountBaseStatImpl<T, Stat> {};

class RenderTarget {
public:
    void** vftable;
};

template <class T>
struct Ptr_32a330 {
    T* pObject;
};

class RenderQueueItem {
public:
    class Interface {
    public:
        void** vftable;
    };
};

class CacheablePrimitive : public RefCountBase<CacheablePrimitive, 67>, public RenderQueueItem::Interface {
public:
    enum CacheState {
        Cache_Uncached = 0
    };

    CacheState Caching;
    Ptr_32a330<RenderTarget> CacheResults[2];
    void* PrimitiveAreaData;
    int64_t PrimitiveAreaSize;
    int64_t PrimitiveAreaCapacity;
    bool MaskPresent;

    CacheablePrimitive(bool masksPresent);
};

}
}

// src: PC_PDB_2019 0x14232a330
Scaleform::Render::CacheablePrimitive::CacheablePrimitive(bool masksPresent)
{
    RefCountImplCore* core = this;
    core->vftable = (void**)Scaleform_RefCountImplCore_vftable;
    core->RefCount = 1;
    core->vftable = (void**)Scaleform_Render_CacheablePrimitive_vftable_RefCountBase;
    ((RenderQueueItem::Interface*)this)->vftable = (void**)Scaleform_Render_CacheablePrimitive_vftable_RenderQueueItem;

    Ptr_32a330<RenderTarget>* pres = CacheResults;
    pres[0].pObject = nullptr;
    pres[1].pObject = nullptr;
    PrimitiveAreaData = nullptr;
    PrimitiveAreaSize = 0;
    PrimitiveAreaCapacity = 0;
    MaskPresent = masksPresent;
    Caching = Cache_Uncached;

    __int64 count = 2;
    while (count != 0) {
        if (pres->pObject != nullptr) {
            ((void(*)(RenderTarget*))pres->pObject->vftable[2])(pres->pObject);
        }
        pres->pObject = nullptr;
        ++pres;
        --count;
    }

    ((void(*)(CacheablePrimitive*, bool))core->vftable[1])(this, false);
}
}   // namespace ns_Scaleform_Render_CacheablePrimitive_ctor

// @f4 0x14232a3d0  Scaleform/render/Render_Primitive.cpp:771
namespace ns_Scaleform_Render_ComplexMesh_ctor {
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshProvider;
class PrimitiveFillManager;
template<typename T> class Matrix2x4;

class MeshBase {
public:
    MeshBase(Renderer2DImpl* renderer, MeshProvider* meshProvider, Matrix2x4<float> const& viewMatrix, float morphRatio, unsigned int layer, unsigned int meshGenFlags);
};

class ComplexMesh_32a3d0 : public MeshBase {
public:
    ComplexMesh_32a3d0(Renderer2DImpl* renderer, MeshProvider* meshProvider, PrimitiveFillManager* fillManager, Matrix2x4<float> const& viewMatrix, float morphRatio, unsigned int layer, unsigned int meshGenFlags);
};
}}

extern const void* const Scaleform_Render_ComplexMesh_vftable_RefCountBase;
extern const void* const Scaleform_Render_ComplexMesh_vftable_MeshStagingNode;

struct Matrix2x4f {
    float M[2][4];
    void SetIdentity() {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};

struct ComplexMeshLayout {
    const void* vtable;
    char pad08[0x08];
    const void* unk10;
    char pad18[0x88];
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    uint8_t unkC0;
    char padC1[0x0f];
    Matrix2x4f VertexMatrix;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
};

// src: PC_PDB_2019 0x14232a3d0
Scaleform::Render::ComplexMesh_32a3d0::ComplexMesh_32a3d0(
    Scaleform::Render::Renderer2DImpl* renderer,
    Scaleform::Render::MeshProvider* meshProvider,
    Scaleform::Render::PrimitiveFillManager* fillManager,
    Scaleform::Render::Matrix2x4<float> const& viewMatrix,
    float morphRatio,
    unsigned int layer,
    unsigned int meshGenFlags)
    : MeshBase(renderer, meshProvider, viewMatrix, morphRatio, layer, meshGenFlags)
{
    ComplexMeshLayout* self = (ComplexMeshLayout*)this;
    self->vtable = &Scaleform_Render_ComplexMesh_vftable_RefCountBase;
    self->unk10 = &Scaleform_Render_ComplexMesh_vftable_MeshStagingNode;
    (&self->unkA0)[0] = 0;
    self->unkA8 = 0;
    self->unkB0 = fillManager;
    self->unkB8 = 0;
    self->unkC0 = 0;
    self->VertexMatrix.SetIdentity();
    self->unkF0 = 0;
    self->unkF8 = 0;
    self->unk100 = 0;
    self->unk108 = 0;
    self->unk110 = 0;
    self->unk118 = 0;
    self->unk120 = 0;
    self->unk128 = 0;
    self->unk130 = 0;
}
}   // namespace ns_Scaleform_Render_ComplexMesh_ctor

// @f4 0x14232a4f0  Scaleform/render/Render_Primitive.cpp:477
namespace ns_Scaleform_Render_FillData_ctor_GradientData {
namespace Scaleform { namespace Render {

class GradientData;
class Image;

class VertexFormat { public: void* pElements; void* pSysFormat; };

extern const VertexFormat Scaleform_Render_VertexXY16iCF32_Format;   // gradient vertex format

enum FillType {};             // 5 = gradient fill
enum PrimitiveFillType {};    // 6 = gradient primitive fill

class ImageFillMode
{
public:
    ImageFillMode() : Fill(0) {}
    explicit ImageFillMode(unsigned char fill) : Fill(fill) {}
    unsigned char Fill;
};

class FillData
{
public:
    FillData(GradientData* p);

    FillType Type;                      // 0x00
    union
    {
        unsigned long Color;            // 0x08
        GradientData* pGradient;
        Image* pImage;
    };
    PrimitiveFillType PrimFill;         // 0x10
    ImageFillMode FillMode;             // 0x14
    const VertexFormat* pVFormat;       // 0x18
};

// src: PC_PDB_2019 0x14232a4f0
FillData::FillData(GradientData* p)
    : Type((FillType)5), pGradient(p), PrimFill((PrimitiveFillType)6), FillMode(3), pVFormat(&Scaleform_Render_VertexXY16iCF32_Format)
{
}

}}
}   // namespace ns_Scaleform_Render_FillData_ctor_GradientData

// @f4 0x14232a520  Scaleform/render/Render_Primitive.cpp:469
namespace ns_Scaleform_Render_FillData_ctor_Image {
struct FillData;
struct Arg2;

struct FillData
{
	unsigned int Type;
	char pad04[0x4];
	unsigned __int64 pGradient;
	unsigned int PrimFill;
	unsigned char FillMode;
	char pad15[0x3];
	char* pVFormat;
};

struct Arg2
{
	unsigned char u0;
};

extern char Scaleform_Render_VertexXY16iCF32_Format[];

FillData* Scaleform_Render_FillData_ctor_Image(FillData* apThis, unsigned __int64 p, Arg2* fm)
{
	apThis->Type = 4;
	apThis->pGradient = p;
	apThis->PrimFill = Scaleform::Render::PrimFill_Texture_EAlpha;
	apThis->FillMode = (unsigned char)fm->u0;
	apThis->pVFormat = Scaleform_Render_VertexXY16iCF32_Format;
	return apThis;
}
}   // namespace ns_Scaleform_Render_FillData_ctor_Image

// @f4 0x14232a550  Scaleform/render/Render_Primitive.cpp:440
namespace ns_Scaleform_Render_FillData_ctor_FillType {
extern uint8_t Scaleform_Render_VertexXY16iCF32_Format;
extern uint8_t Scaleform_Render_VertexXY16i_Format;

struct FillData {
    uint32_t Type;
    uint32_t unk04;
    uint32_t Color;
    uint32_t unk0c;
    uint32_t PrimFill;
    uint8_t FillMode;
    uint8_t pad15[3];
    void* pVFormat;
};

FillData* Scaleform_Render_FillData_ctor_FillType(FillData* self, uint32_t type)
{
    self->Type = type;
    self->Color = 0;
    self->PrimFill = Scaleform::Render::PrimFill_VColor_EAlpha;
    self->FillMode = 0;
    self->pVFormat = &Scaleform_Render_VertexXY16iCF32_Format;

    if (type == Scaleform::Render::Fill_Mask) {
        self->PrimFill = type;
        self->pVFormat = &Scaleform_Render_VertexXY16i_Format;
    }

    return self;
}
}   // namespace ns_Scaleform_Render_FillData_ctor_FillType

// @f4 0x14232a590
int64_t * Scaleform_Render_ComplexMesh_FillRecord_ctor_Render_Primitive(int64_t *self,int64_t *argument2)

{

  int *destination1;

  if (*argument2 != 0) {

    destination1 = (int *)(*argument2 + 8);

    *destination1 = *destination1 + 1;

  }

  *self = *argument2;

  self[1] = argument2[1];

  self[2] = argument2[2];

  *(int *)(self + 3) = (int)argument2[3];

  *(uint32_t *)((int64_t)self + 0x1c) = *(uint32_t *)((int64_t)argument2 + 0x1c);

  self[4] = argument2[4];

  *(int *)(self + 5) = (int)argument2[5];

  *(uint64_t *)((int64_t)self + 0x2c) = *(uint64_t *)((int64_t)argument2 + 0x2c);

  *(uint32_t *)((int64_t)self + 0x34) = *(uint32_t *)((int64_t)argument2 + 0x34);

  return self;

}

// @f4 0x14232a5e0
Pointer* Scaleform_Render_ComplexMesh_FillRecord_ctor_Render_Primitive_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14232a5f0  Scaleform/render/Render_Gradients.h:134
namespace ns_Scaleform_Render_GradientKey_ctor {
struct GradientKey;

struct GradientKey
{
	unsigned __int64 pData;
	float MorphRatio;
};

GradientKey* Scaleform_Render_GradientKey_ctor(GradientKey* apThis, unsigned __int64 data, float morphRatio)
{
	apThis->MorphRatio = morphRatio;
	apThis->pData = data;
	return apThis;
}
}   // namespace ns_Scaleform_Render_GradientKey_ctor

// @f4 0x14232a600  Scaleform/render/Render_MatrixPool.h:312
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_ctor_Render_Primitive {
extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

uint64_t Scaleform_Render_MatrixPoolImpl_HMatrix_ctor_Render_Primitive(uint64_t self, uint64_t other)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(other);
    *reinterpret_cast<uint64_t*>(self) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)) {
        return self;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return self;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_ctor_Render_Primitive

// @f4 0x14232a620  Scaleform/render/Render_MatrixPool.h:310
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_ctor_Render_Primitive_2 {
struct HMatrix {
    void* m_value;
};

extern "C" char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
HMatrix* Scaleform_Render_MatrixPoolImpl_HMatrix_ctor_Render_Primitive_2(HMatrix* self) { self->m_value = &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle; return self; }
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_ctor_Render_Primitive_2

// @f4 0x14232a630
namespace ns_Scaleform_Render_RenderQueueItem_Interface_ctor {
struct Interface {
    void* m_value;
};

extern "C" char Scaleform_Render_RenderQueueItem_Interface_vftable;
Interface* Scaleform_Render_RenderQueueItem_Interface_ctor(Interface* self) { self->m_value = &Scaleform_Render_RenderQueueItem_Interface_vftable; return self; }
}   // namespace ns_Scaleform_Render_RenderQueueItem_Interface_ctor

// @f4 0x14232a640  Scaleform/render/Render_Primitive.cpp:36
namespace ns_Scaleform_Render_Mesh_ctor {
// src: PC_PDB_2019 0x14232a640

extern const void* const Scaleform_Render_Mesh_vftable_RefCountBase[];
extern const void* const Scaleform_Render_Mesh_vftable_MeshStagingNode[];

namespace Scaleform {
namespace Render {

class Renderer2DImpl;
class MeshProvider;

class Matrix2x4Data {
public:
    float M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data {
public:
    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }
};

class ArrayReserveLH_Mov {
public:
    void* pData;
    uint64_t sizeAndCapacity[3];
};

class MeshBase {
public:
    const void* const* objectDispatch;
    uint32_t referenceCount;
    const void* const* renderDispatch;
    uint64_t baseState[17];

    MeshBase(Renderer2DImpl* prenderer, MeshProvider* provider,
             const Matrix2x4<float>& viewMatrix, float morphRatio,
             unsigned layer, unsigned meshGenFlags);
};

class Mesh : public MeshBase {
public:
    ArrayReserveLH_Mov cacheItems;
    Matrix2x4<float> vertexMatrix;
    bool largeMesh;

    Mesh(Renderer2DImpl* prenderer, MeshProvider* provider,
         const Matrix2x4<float>& viewMatrix, float morphRatio,
         unsigned layer, unsigned meshGenFlags);
};

Mesh::Mesh(Renderer2DImpl* prenderer, MeshProvider* provider,
           const Matrix2x4<float>& viewMatrix, float morphRatio,
           unsigned layer, unsigned meshGenFlags)
    : MeshBase(prenderer, provider, viewMatrix, morphRatio, layer, meshGenFlags)
{
    objectDispatch = Scaleform_Render_Mesh_vftable_RefCountBase;
    renderDispatch = Scaleform_Render_Mesh_vftable_MeshStagingNode;
    cacheItems.pData = 0;
    vertexMatrix.SetIdentity();
    largeMesh = false;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Mesh_ctor

// @f4 0x14232a6d0  Scaleform/render/Render_Primitive.h:279
namespace ns_Scaleform_Render_MeshBase_ctor {
extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_MeshBase_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_MeshBase_vftable_MeshStagingNode[];

struct PrimitiveHead
{
    void* volatile vptr;
    volatile int refCount;
};

__int64 Scaleform_Render_MeshBase_ctor(__int64 self, __int64 prenderer, __int64 provider, __int64 viewMatrix, float morphRatio, unsigned int layer, unsigned int meshGenFlags)
{
    __int64 zero;
    unsigned int v0;
    unsigned int v1;
    unsigned int v2;
    unsigned int v3;
    unsigned int v4;
    unsigned int v5;
    unsigned int v6;
    unsigned int v7;
    float ratio;
    zero = 0;
    ((PrimitiveHead*)self)->vptr = Scaleform_RefCountImplCore_vftable;
    ((PrimitiveHead*)self)->refCount = 1;
    *(__int64*)((char*)(self) + 0x28) = zero;
    *(__int64*)((char*)(self) + 0x30) = zero;
    *(__int64*)((char*)(self) + 0x38) = zero;
    *(__int64*)((char*)(self) + 0x40) = zero;
    *(int*)((char*)(self) + 0x48) = (int)zero;
    ((PrimitiveHead*)self)->vptr = Scaleform_Render_MeshBase_vftable_RefCountBase;
    (&*(void**)((char*)(self) + 0x50))[0] = (void*)prenderer;
    (&*(void**)((char*)(self) + 0x10))[0] = Scaleform_Render_MeshBase_vftable_MeshStagingNode;
    if (provider != 0) {
        ((void (*)(__int64))(*(void***)provider)[1])(provider);
    }
    ratio = morphRatio;
    v0 = *(unsigned int*)(viewMatrix);
    *(__int64*)((char*)(self) + 0x58) = provider;
    *(unsigned int*)((char*)(self) + 0x70) = v0;
    v1 = *(unsigned int*)((char*)(viewMatrix) + 4);
    *(__int64*)((char*)(self) + 0x60) = zero;
    *(unsigned int*)((char*)(self) + 0x74) = v1;
    v2 = *(unsigned int*)((char*)(viewMatrix) + 8);
    *(unsigned int*)((char*)(self) + 0x78) = v2;
    v3 = *(unsigned int*)((char*)(viewMatrix) + 12);
    *(unsigned int*)((char*)(self) + 0x7c) = v3;
    v4 = *(unsigned int*)((char*)(viewMatrix) + 16);
    *(unsigned int*)((char*)(self) + 0x80) = v4;
    v5 = *(unsigned int*)((char*)(viewMatrix) + 20);
    *(unsigned int*)((char*)(self) + 0x84) = v5;
    v6 = *(unsigned int*)((char*)(viewMatrix) + 24);
    *(unsigned int*)((char*)(self) + 0x88) = v6;
    v7 = *(unsigned int*)((char*)(viewMatrix) + 28);
    *(unsigned int*)((char*)(self) + 0x8c) = v7;
    *(unsigned int*)((char*)(self) + 0x94) = layer;
    (&*(float*)((char*)(self) + 0x90))[0] = ratio;
    *(unsigned int*)((char*)(self) + 0x98) = meshGenFlags;
    return self;
}
}   // namespace ns_Scaleform_Render_MeshBase_ctor

// @f4 0x14232a7c0
namespace ns_Scaleform_Render_Primitive_MeshEntry_ctor {
// A shared, counted piece of data.
struct SharedData {
    uint64_t unk00;
    int32_t refCount;
};

// The slot through which shared data is reached.
struct SharedSlot {
    SharedData* data;
};

extern SharedSlot Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

// A handle on shared data; the handle on Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle is the empty one and is not counted.
struct SharedHandle {
    SharedHandle(const SharedHandle& other) : slot(other.slot)
    {
        if (slot != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
            ++slot->data->refCount;
        }
    }

    SharedSlot* slot;
};

// A counted object.
struct Counted {
    void Scaleform_RefCountImpl_AddRef();
};

// A counted pointer.
struct CountedPointer {
    CountedPointer(const CountedPointer& other)
    {
        if (other.object) {
            other.object->Scaleform_RefCountImpl_AddRef();
        }
        object = other.object;
    }

    Counted* object;
};

// A handle together with a counted object.
struct HandleAndObject {
    HandleAndObject(const HandleAndObject& other);

    SharedHandle handle;
    CountedPointer object;
};

// Copies the pair, counting a new reference on both parts.
HandleAndObject::HandleAndObject(const HandleAndObject& other) : handle(other.handle), object(other.object)
{
}
}   // namespace ns_Scaleform_Render_Primitive_MeshEntry_ctor

// @f4 0x14232a860  Scaleform/render/Render_Primitive.cpp:490
namespace ns_Scaleform_Render_Primitive_ctor {
extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_Primitive_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_Primitive_vftable_RenderQueueItem[];
extern unsigned char Primitive_CreateCount[];
extern unsigned char Primitive_Total[];

struct PrimitiveHead
{
    void* volatile vptr; // +0x0
    volatile int refCount; // +0x8
};

__int64 Scaleform_Render_Primitive_ctor(__int64 self, __int64 phal, __int64 pfill)
{
    __int64 v1001;
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned char v1008;
    unsigned char v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    v1001 = (__int64)((__int64)Scaleform_RefCountImplCore_vftable);
    ((PrimitiveHead*)self)->vptr = Scaleform_RefCountImplCore_vftable;
    *(__int64*)((char*)((__int64)(self)) + 24) = (__int64)((__int64)(phal));
    v1002 = (__int64)((__int64)Scaleform_Render_Primitive_vftable_RefCountBase);
    ((PrimitiveHead*)self)->refCount = 1;
    ((PrimitiveHead*)self)->vptr = Scaleform_Render_Primitive_vftable_RefCountBase;
    v1003 = (__int64)((__int64)Scaleform_Render_Primitive_vftable_RenderQueueItem);
    *(__int64*)((char*)((__int64)(self)) + 16) = (__int64)(v1003);
    if ((__int64)(pfill) != (__int64)0) {
        *(int*)((char*)((__int64)(pfill)) + 8) += (int)1;
    }
    v1004 = (__int64)((__int64)(self) + (__int64)40);
    *(__int64*)((char*)((__int64)(self)) + 32) = (__int64)((__int64)(pfill));
    *(__int64*)((char*)(v1004)) = (__int64)(v1004);
    *(__int64*)((char*)(v1004) + 8) = (__int64)(v1004);
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(pfill)) + 16));
    v1006 = (unsigned int)(v1005 + (unsigned int)(-5));
    if (v1006 <= (unsigned int)5) {
        v1007 = (unsigned int)(v1005 + (unsigned int)(-9));
        v1008 = (unsigned char)(v1007 <= (unsigned int)1);
        v1009 = (unsigned char)(v1008 + (unsigned char)1);
    } else {
        v1009 = (unsigned char)((unsigned char)0);
    }
    *(int*)Primitive_CreateCount = (int)((int)(*(int*)Primitive_CreateCount) + (int)1);
    *(int*)Primitive_Total = (int)((int)(*(int*)Primitive_Total) + (int)1);
    v1010 = (unsigned char)(v1009 + (unsigned char)1);
    *(unsigned char*)((char*)((__int64)(self)) + 56) = (unsigned char)(v1010);
    v1011 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)(self)) + 64) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)(self)) + 72) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)(self)) + 80) = (__int64)(v1011);
    *(int*)((char*)((__int64)(self)) + 88) = (int)((unsigned int)(v1011));
    v1012 = (__int64)((__int64)(self));
    return (__int64)(v1012);
}
}   // namespace ns_Scaleform_Render_Primitive_ctor

// @f4 0x14232a8f0  Scaleform/render/Render_Primitive.h:508
uint32_t * Scaleform_Render_PrimitiveFillData_ctor_PrimitiveFillType_VertexFormat(uint32_t *self,uint32_t type,uint64_t format)

{

  *self = type;

  self[1] = 0;

  *(uint16_t *)(self + 2) = 0;

  *(uint64_t *)(self + 4) = 0;

  *(uint64_t *)(self + 6) = 0;

  *(uint64_t *)(self + 8) = format;

  return self;

}

// @f4 0x14232a910  Scaleform/render/Render_Primitive.h:516
namespace ns_Scaleform_Render_PrimitiveFillData_ctor_Texture {
void Scaleform_RefCountImpl_AddRef(RefObj* p);   // add ref
void Scaleform_RefCountImpl_Release(RefObj* p);   // release

struct RefPtr
{
    RefPtr() : ptr(0) {}
    RefPtr& operator=(RefObj* p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
        if (ptr)
            Scaleform_RefCountImpl_Release(ptr);
        ptr = p;
        return *this;
    }
    RefObj* ptr;
};

struct Flags
{
    Flags() : first(0), second(0) {}
    uint8_t first;
    uint8_t second;
};

struct Header
{
    explicit Header(int32_t id) : id(id), zero(0) {}
    int32_t id;
    int32_t zero;
};

struct Record_Scaleform_Render_PrimitiveFillData_ctor_Texture
{
    Record_Scaleform_Render_PrimitiveFillData_ctor_Texture(int32_t id, uint64_t extra, RefObj* a,
                         const uint8_t& firstSrc, RefObj* b, const uint8_t& secondSrc);
    Header header;
    Flags flags;
    RefPtr refA;
    RefPtr refB;
    uint64_t extra;
};

Record_Scaleform_Render_PrimitiveFillData_ctor_Texture::Record_Scaleform_Render_PrimitiveFillData_ctor_Texture(int32_t id, uint64_t extra, RefObj* a,
                                           const uint8_t& firstSrc, RefObj* b, const uint8_t& secondSrc)
: header(id), extra(extra)
{
    flags.first = firstSrc;
    flags.second = secondSrc;
    refA = a;
    refB = b;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_ctor_Texture

// @f4 0x14232aa10
namespace ns_Scaleform_ArrayBase_dtor_Image {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GArray {
    struct Item { virtual void fn00(); virtual void fn08(); virtual void Release(); };
    Item** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayBase_dtor_Image(GArray* self) {
    uint64_t n = self->m_size;
    GArray::Item** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            (*p)->Release();
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_Image

// @f4 0x14232aac0
namespace ns_Scaleform_ArrayData_dtor_Image {
// Element: third slot (+0x10) invoked per element.
class RefCountVImpl {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

// Global dispatch object: 13 slots so Slot12 sits at +0x60.
class MemoryHeap {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12(RefCountVImpl**);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    RefCountVImpl** f00;          // +0x00 element array
    uint64_t f08;           // +0x08 count

    void Scaleform_ArrayData_dtor_Image();
};

void Cls::Scaleform_ArrayData_dtor_Image()
{
    uint64_t n = f08;
    RefCountVImpl** p = f00 + n - 1;
    for (uint64_t i = n; i != 0; --p, --i) {
        RefCountVImpl* e = *p;
        if (e) {
            e->Slot2();
        }
    }
    Scaleform_Memory_pGlobalHeap->Slot12(f00);
}
}   // namespace ns_Scaleform_ArrayData_dtor_Image

// @f4 0x14232ab30  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ComplexMesh {
// src: PC_PDB_2019 0x14232ab30
// Scaleform::ArrayDataBase<ComplexMesh::FillRecord,AllocatorLH<...,2>,ArrayDefaultPolicy>::~ArrayDataBase

class RefCounted
{
public:
    void Scaleform_RefCountNTSImpl_Release() const throw();     // Release
};

struct LocalFillRecord
{
    ~LocalFillRecord() throw()
    {
        if (texture)
            texture->Scaleform_RefCountNTSImpl_Release();
    }

    RefCounted* texture;          // 0x00
    uint8_t pad08[0x38 - 8];
};

class MemoryHeap
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ArrayData
{
    LocalFillRecord* data;     // 0x00
    uint64_t size;                  // 0x08

    ~ArrayData() throw();
};

inline void DestructArray(LocalFillRecord* elements, uint64_t count)
{
    elements += count - 1;
    for (uint64_t i = 0; i < count; ++i, --elements)
        elements->~LocalFillRecord();
}

ArrayData::~ArrayData() throw()
{
    DestructArray(data, size);
    Scaleform_Memory_pGlobalHeap->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ComplexMesh

// @f4 0x14232aba0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Primitive {
struct Allocator;

struct EntryHandle {
    void* unk00;
};

struct MeshEntry {
    EntryHandle* unk00;
    void* pMesh;
};

struct Holder {
    MeshEntry* data;
    uint64_t count;
};

struct MemoryHeap {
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
    virtual void unk60(MeshEntry* data);
};

extern EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* ptr);

void Scaleform_ArrayDataBase_dtor_Primitive(Holder* holder)
{
    uint64_t count = holder->count;
    MeshEntry* element = holder->data + count - 1;

    for (; count != 0; --count, --element)
    {
        if (element->pMesh != 0)
            Scaleform_RefCountImpl_Release(element->pMesh);

        if (element->unk00 != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            Scaleform_Render_MatrixPoolImpl_DataHeader_Release(element->unk00->unk00);
    }

    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(holder->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Primitive

// @f4 0x14232ac50  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Image {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GArray {
    struct Item { virtual void fn00(); virtual void fn08(); virtual void Release(); };
    Item** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayDataBase_dtor_Image(GArray* self) {
    uint64_t n = self->m_size;
    GArray::Item** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            (*p)->Release();
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Image

// @f4 0x14232acb0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_MatrixPoolImpl {
// Scaleform_ArrayDataBase_dtor_MatrixPoolImpl: releases every live element of a pointer array, then returns the
// array's backing block to the global allocator through a virtual deallocate.

// An element is a reference-counted polymorphic object; slot 0 of its vtable is
// the release hook used below.
struct ArrayElement {
    void* vtable;
};

// Sentinel address that marks a non-owning / null element.
extern ArrayElement Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* vtable);

// The global allocator singleton.  Its vtable slot 12 frees a data block.
struct MemoryHeap {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void deallocate(void* block) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct PointerArray {
    ArrayElement** data;   // +0x00
    uint64_t count;        // +0x08
};

void Scaleform_ArrayDataBase_dtor_MatrixPoolImpl(PointerArray* array)
{
    uint64_t count = array->count;
    ArrayElement** data = array->data;
    ArrayElement** it = data + (count - 1);

    if (count != 0)
    {
        do
        {
            ArrayElement* element = *it;
            if (element != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
                Scaleform_Render_MatrixPoolImpl_DataHeader_Release(element->vtable);
            --it;
        } while (--count != 0);
    }

    Scaleform_Memory_pGlobalHeap->deallocate(array->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_MatrixPoolImpl

// @f4 0x14232ad60
namespace ns_Scaleform_ArrayLH_dtor_Image {
extern "C" extern GMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GArray {
    struct Item { virtual void fn00(); virtual void fn08(); virtual void Release(); };
    Item** m_data;
    uint64_t m_size;
};

void Scaleform_ArrayLH_dtor_Image(GArray* self) {
    uint64_t n = self->m_size;
    GArray::Item** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            (*p)->Release();
        }
        --p;
        --n;
    }
    Scaleform_Memory_pGlobalHeap->Free(self->m_data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_Image

// @f4 0x14232ae90  Scaleform/render/Render_Primitive.cpp:957
namespace ns_Scaleform_Render_CacheablePrimitive_dtor {
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(StringData* data) throw();

struct StringHandle
{
    StringData* data;
};

extern StringHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;


extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct RenderBuffer
{
    virtual ~RenderBuffer();
    virtual void AddRef();
    virtual void Release();
};

struct ResourceReference
{
    RenderBuffer* resource;

    void Reset()
    {
        if (resource)
            resource->Release();
        resource = 0;
    }

    void Release()
    {
        if (resource)
            resource->Release();
    }
};

struct StringArray
{
    StringHandle** entries;
    size_t count;

    __forceinline void Destroy()
    {
        size_t remaining = count;
        StringHandle** current = entries + remaining - 1;
        if (remaining)
        {
            do
            {
                StringHandle* handle = *current;
                if (handle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
                    Scaleform_Render_MatrixPoolImpl_DataHeader_Release(handle->data);
                --current;
            } while (--remaining);
        }
        Scaleform_Memory_pGlobalHeap->Free(entries);
    }
};

struct CacheablePrimitive
{
    const void* vtable;
    uintptr_t referenceCount;
    const void* providerVtable;
    void* provider;
    ResourceReference resources[2];
    StringArray names;
};

extern const void* Scaleform_Render_CacheablePrimitive_vftable_RefCountBase;
extern const void* Scaleform_Render_CacheablePrimitive_vftable_RenderQueueItem;
extern const void* Scaleform_Render_RenderQueueItem_Interface_vftable;
void Scaleform_RefCountImplCore_dtor(CacheablePrimitive* owner);

void Scaleform_Render_CacheablePrimitive_dtor(CacheablePrimitive* owner)
{
    owner->vtable = &Scaleform_Render_CacheablePrimitive_vftable_RefCountBase;
    owner->providerVtable = &Scaleform_Render_CacheablePrimitive_vftable_RenderQueueItem;

    ResourceReference* resource = owner->resources;
    size_t remaining = 2;
    do
    {
        resource->Reset();
        ++resource;
    } while (--remaining);

    owner->names.Destroy();

    resource = owner->resources + 2;
    int32_t last = 1;
    do
    {
        (--resource)->Release();
    } while (--last >= 0);

    owner->providerVtable = &Scaleform_Render_RenderQueueItem_Interface_vftable;
    return Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace ns_Scaleform_Render_CacheablePrimitive_dtor

// @f4 0x14232af80  Scaleform/render/Render_Primitive.cpp:774
namespace ns_Scaleform_Render_ComplexMesh_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ComplexMesh;
struct Object2;
struct Object3;
struct Object4;
struct RefCountVImpl;
struct MemoryHeap;
struct MeshProvider;

struct ComplexMesh
{
    ~ComplexMesh();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x40];
    MeshProvider* m58; // +0x58
    void* m60; // +0x60
    uint8_t pad68[0x38];
    Object2* ma0; // +0xa0
    Object3* ma8; // +0xa8
    uint8_t padb0[0x8];
    void* mb8; // +0xb8
    uint8_t padc0[0x30];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x17];
    void* m108; // +0x108
    uint8_t pad110[0x10];
    void* m120; // +0x120
    unsigned __int64 m128; // +0x128
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    RefCountVImpl* m0; // +0x0
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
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
    virtual void* vf12(void*);
};

struct MeshProvider
{
    virtual void vf0();
    virtual void AddRef();
    virtual void* Release();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_MeshStagingNode_vftable[];
extern unsigned char Scaleform_Render_ComplexMesh_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_ComplexMesh_vftable_MeshStagingNode[];
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_ArrayDataBase_dtor_ComplexMesh(void*);
void* Scaleform_Render_MeshCacheItem_NotifyMeshRelease(void*, void*);

// src: PC_PDB_2019 0x14232af80
ComplexMesh::~ComplexMesh()
{
    this->m0 = Scaleform_Render_ComplexMesh_vftable_RefCountBase;
    this->m10 = Scaleform_Render_ComplexMesh_vftable_MeshStagingNode;
    if (this->ma0 != 0)
    {
        this->ma0->m8 = this->ma8;
        this->ma8->m0 = this->ma0;
        (*(__int64*)&this->ma0) = -1;
        (*(__int64*)&this->ma8) = -1;
    }
    if (this->mb8 != 0)
    {
        Scaleform_Render_MeshCacheItem_NotifyMeshRelease(this->mb8, this);
    }
    unsigned __int64 value4 = this->m128;
    void* value6 = (uint8_t*)this->m120 + (this->m128 - 1) * 8;
    Object4* cur = (Object4*)value6;
    unsigned __int64 cur2 = value4;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            cur->m0->vf2();
        }
        cur = (Object4*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(this->m120);
    Scaleform_Memory_pGlobalHeap->vf12(this->m108);
    Scaleform_ArrayDataBase_dtor_ComplexMesh(&this->mf0);
    if (this->m60 != 0)
    {
        Scaleform_RefCountImpl_Release(this->m60);
    }
    if (this->m58 != 0)
    {
        this->m58->Release();
    }
    this->m10 = Scaleform_Render_MeshStagingNode_vftable;
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_ComplexMesh_dtor

// @f4 0x14232b0e0  Scaleform/render/Render_Primitive.cpp:40
namespace ns_Scaleform_Render_Mesh_dtor {
struct MeshCacheItem;
struct Mesh;

struct NodeLink
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCountVImpl
{
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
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
    virtual void Deallocate(void* data);
};

struct Mesh
{
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
    NodeLink* prev;
    NodeLink* next;
    uint64_t unk28;
    uint8_t unk30[0x28];
    RefCountVImpl* unk58;
    void* unk60;
    uint8_t unk68[0x38];
    uint64_t count;
    void** first;
    void* second;
};

extern unsigned char Scaleform_Render_MeshStagingNode_vftable[];
extern unsigned char Scaleform_Render_Mesh_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_Mesh_vftable_MeshStagingNode[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_Render_MeshCacheItem_NotifyMeshRelease(MeshCacheItem* item, Mesh* mesh);
extern "C" void Scaleform_RefCountImpl_Release(void* arg);
extern "C" void Scaleform_RefCountImplCore_dtor(Mesh* mesh);

// src: PC_PDB_2019 0x14232b0e0
void Scaleform_Render_Mesh_dtor(Mesh* obj)
{
    void** items;
    uint64_t count = obj->count;
    Mesh* self = obj;

    obj->unk00 = Scaleform_Render_Mesh_vftable_RefCountBase;
    obj->unk10 = Scaleform_Render_Mesh_vftable_MeshStagingNode;

    if (count > 2)
        items = obj->first;
    else
        items = (void **)(&obj->first);

    while (count != 0) {
        MeshCacheItem* item = (MeshCacheItem*)*items;
        --count;
        if (item != 0)
            Scaleform_Render_MeshCacheItem_NotifyMeshRelease(item, self);
        ++items;
    }

    if (self->unk28 != 0) {
        self->prev->unk10 = self->next;
        self->next->unk08 = self->prev;
        self->prev = (NodeLink*)(uintptr_t)-1;
        self->next = (NodeLink*)(uintptr_t)-1;
    }

    if (self->count > 2)
        Scaleform_Memory_pGlobalHeap->Deallocate(self->first);

    if (self->unk60 != 0)
        Scaleform_RefCountImpl_Release(self->unk60);

    if (self->unk58 != 0)
        self->unk58->Release();

    self->unk10 = Scaleform_Render_MeshStagingNode_vftable;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_Mesh_dtor

// @f4 0x14232b1e0
namespace ns_Scaleform_Render_MeshBase_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Render_MeshStagingNode_vftable;

struct MeshBase {
    uint8_t unk00[0x10];
    void* vtable10;
    uint8_t unk18[0x40];
    void* ptr58;
    void* ptr60;
};

extern "C" void Scaleform_Render_MeshBase_dtor(MeshBase* self)
{
    if (self->ptr60 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr60);
    }
    if (self->ptr58 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(self->ptr58);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(self->ptr58);
    }
    self->vtable10 = &Scaleform_Render_MeshStagingNode_vftable;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_MeshBase_dtor

// @f4 0x14232b220
namespace ns_Scaleform_Render_Primitive_MeshEntry_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* self);
extern "C" void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct MeshEntry {
    void* M;
    void* pMesh;
};

extern "C" void Scaleform_Render_Primitive_MeshEntry_dtor(MeshEntry* self)
{
    void* p = self->pMesh;
    if (p != nullptr) {
        Scaleform_RefCountImpl_Release(p);
    }
    void* q = self->M;
    if (q != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*reinterpret_cast<void**>(q));
    }
}
}   // namespace ns_Scaleform_Render_Primitive_MeshEntry_dtor

// @f4 0x14232b270  Scaleform/render/Render_Primitive.cpp:497
namespace ns_Scaleform_Render_Primitive_dtor {
struct EntryLinks
{
    EntryLinks* previous;
    EntryLinks* next;
};

struct LinkedEntry
{
    EntryLinks ownerLinks;
    EntryLinks registrationLinks;
    void* registration;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(LinkedEntry* entry);
};

struct EntryOwner
{
    const void* primaryVtable;
    uintptr_t referenceState;
    const void* secondaryVtable;
    void* ownerContext;
    void* retainedObject;
    EntryLinks entries;
    uintptr_t entryState;
    void* memberStorage;
};

extern int Primitive_Total;
extern const void* const Scaleform_Render_Primitive_vftable_RefCountBase[];
extern const void* const Scaleform_Render_Primitive_vftable_RenderQueueItem[];
extern const void* const Scaleform_Render_RenderQueueItem_Interface_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_Primitive(void* storage);
void Scaleform_RefCountNTSImpl_Release(void* object);
void Scaleform_RefCountImplCore_dtor(EntryOwner* owner);

// src: reasoned name from the owner and registration lists cleared during teardown
void DestroyLinkedEntryOwner(EntryOwner* owner)
{
    --Primitive_Total;
    owner->primaryVtable = Scaleform_Render_Primitive_vftable_RefCountBase;
    EntryLinks* root = &owner->entries;
    owner->secondaryVtable = Scaleform_Render_Primitive_vftable_RenderQueueItem;

    while (root->next != root)
    {
        LinkedEntry* entry = reinterpret_cast<LinkedEntry*>(owner->entries.next);
        EntryLinks* const unlinked = reinterpret_cast<EntryLinks*>(-1);
        entry->ownerLinks.previous->next = entry->ownerLinks.next;
        entry->ownerLinks.next->previous = entry->ownerLinks.previous;
        entry->ownerLinks.previous = unlinked;
        entry->ownerLinks.next = unlinked;

        if (entry->registration)
        {
            entry->registrationLinks.previous->next = entry->registrationLinks.next;
            entry->registrationLinks.next->previous = entry->registrationLinks.previous;
            entry->registrationLinks.previous = unlinked;
            entry->registrationLinks.next = unlinked;
            entry->registration = nullptr;
        }

        Scaleform_Memory_pGlobalHeap->Free(entry);
    }

    Scaleform_ArrayDataBase_dtor_Primitive(&owner->memberStorage);
    if (owner->retainedObject)
        Scaleform_RefCountNTSImpl_Release(owner->retainedObject);

    owner->secondaryVtable = Scaleform_Render_RenderQueueItem_Interface_vftable;
    return Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace ns_Scaleform_Render_Primitive_dtor

// @f4 0x14232b360  Scaleform/render/Render_Primitive.cpp:149
namespace ns_Scaleform_Render_PrimitiveFill_dtor {
extern uint8_t Scaleform_Render_PrimitiveFill_vftable;

void Scaleform_HashSetBase_RemoveAlt_PrimitiveFill(void* target, void** context);
void Scaleform_RefCountImpl_Release(void* item);
void Scaleform_RefCountNTSImplCore_dtor(void* obj);

struct PrimitiveFill
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* items[2];
    void* unk30;
    void* owner;
};

void Scaleform_Render_PrimitiveFill_dtor(PrimitiveFill* object)
{
    object->vtable = &Scaleform_Render_PrimitiveFill_vftable;

    void* owner = object->owner;
    if (owner != 0)
    {
        void* self = object;
        Scaleform_HashSetBase_RemoveAlt_PrimitiveFill((char*)owner + 0x18, &self);
    }

    void** item = &object->unk30;
    for (int i = 1; i >= 0; --i)
    {
        void* current = *--item;
        if (current != 0)
            Scaleform_RefCountImpl_Release(current);
    }

    return Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_dtor

// @f4 0x14232b3d0
namespace ns_Scaleform_Render_PrimitiveFillData_dtor {
struct PrimitiveFillData
{
    uint8_t m_auGap00[0x10];
    void*   m_apField10[2];
};

extern "C" void Scaleform_RefCountImpl_Release(void* p);

void Scaleform_Render_PrimitiveFillData_dtor(PrimitiveFillData* self)
{
    void** p = self->m_apField10 + 2;
    for (int i = 1; i >= 0; --i)
    {
        void* v = *--p;
        if (v)
            Scaleform_RefCountImpl_Release(v);
    }
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_dtor

// @f4 0x14232b470  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_operator_assign_Render_Primitive {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Mesh_operator_assign_Render_Primitive(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Mesh_operator_assign_Render_Primitive(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_operator_assign_Render_Primitive

// @f4 0x14232b4b0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign(Object* src)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign

// @f4 0x14232b4f0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign_2 {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);


extern "C" RefCounted* Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign_2(RefCounted** self, RefCounted** src)
{
    RefCounted* incoming = *src;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = *self;
    if (current != nullptr) {
        Scaleform_RefCountNTSImpl_Release(current);
    }
    *self = *src;
    return reinterpret_cast<RefCounted*>(self);
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_PrimitiveFill_operator_assign_2

// @f4 0x14232b560  Scaleform/render/Render_Primitive.h:533
namespace ns_Scaleform_Render_PrimitiveFillData_operator_eq {
// One (key, value) record. The two objects compared below each point at a run of these,
// and the run is walked pair by pair by the helper underneath.
struct KeyedPair
{
    uint32_t key;   // +0x00
    uint32_t value; // +0x04
};

// Start and end of such a run.
struct KeyedPairRun
{
    const KeyedPair* begin; // +0x00
    const KeyedPair* end;   // +0x08
};

// Two identifiers, two one-byte attributes, two 64-bit fields and, at +0x20, a run of
// keyed pairs the object refers to rather than owns.
struct KeyedPairOwner
{
    uint32_t id;             // +0x00
    uint32_t index;          // +0x04
    uint8_t flags;           // +0x08
    uint8_t kind;            // +0x09
    uint16_t reserved0a;     // +0x0a
    uint32_t reserved0c;     // +0x0c
    uint64_t field10;        // +0x10
    uint64_t field18;        // +0x18
    const KeyedPairRun* pairs; // +0x20
};

extern "C" {
// Walks two keyed-pair runs in step and reports whether every pair matches.
bool Scaleform_Render_VertexFormat_operator_eq(const KeyedPairRun* lhs, const KeyedPairRun* rhs);
}

// Field-by-field equality for two keyed-pair owners. The run at +0x20 counts as equal when
// both objects point at the same one, and otherwise when it holds the same pairs.
bool Scaleform_Render_PrimitiveFillData_operator_eq(const KeyedPairOwner* lhs, const KeyedPairOwner* other)
{
    if (lhs->id != other->id || lhs->index != other->index || lhs->flags != other->flags ||
        lhs->kind != other->kind || lhs->field10 != other->field10 ||
        lhs->field18 != other->field18) {
        return false;
    }

    const KeyedPairRun* lhsPairs = lhs->pairs;
    const KeyedPairRun* rhsPairs = other->pairs;

    if (lhsPairs != rhsPairs) {
        if (!Scaleform_Render_VertexFormat_operator_eq(lhsPairs, rhsPairs)) {
            return false;
        }
    }

    return true;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_operator_eq

// @f4 0x14232b5c0  Scaleform/render/Render_Gradients.h:206
namespace ns_Scaleform_Render_operator_eq_GradientImage {
struct Arg1;
struct Type1_0;
struct Object;

struct Arg1
{
	Type1_0* p0;
	float f8;
};

struct Type1_0
{
	char pad00[0x28];
	unsigned __int64 u28;
};

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	char pad38[0x8];
	float f40;
};

unsigned char Scaleform_Render_GradientData_operator_eq(unsigned __int64, Type1_0*);

unsigned char Scaleform_Render_operator_eq_GradientImage(Object* img, Arg1* key)
{
	unsigned char r0 = Scaleform_Render_GradientData_operator_eq(img->u30, key->p0);
	Type1_0* v2;
	v2 = (Type1_0*)r0;
	if ((unsigned char)r0)
	{
	Type1_0* v0 = key->p0;
	float f402 = img->f40;
	if (!v0->u28 || f402 == key->f8)
	{
	return 1;
	}
	v2 = v0;
	}
	return 0;
}
}   // namespace ns_Scaleform_Render_operator_eq_GradientImage

// @f4 0x14232b620  Scaleform/render/Render_Primitive.h:707
namespace ns_Scaleform_Render_operator_eq_PrimitiveFill {
extern bool Scaleform_Render_VertexFormat_operator_eq(void* object, void* other);

struct Target
{
    uint8_t unknown000[0x10];
    uint32_t first;
    uint32_t second;
    uint8_t third;
    uint8_t fourth;
    uint8_t unknown01a[0x6];
    void* fifth;
    void* sixth;
    void* seventh;
};

struct Source
{
    uint32_t first;
    uint32_t second;
    uint8_t third;
    uint8_t fourth;
    uint8_t unknown00a[0x6];
    void* fifth;
    void* sixth;
    void* seventh;
};

bool Scaleform_Render_operator_eq_PrimitiveFill(Target* fill, Source* data)
{
    if (fill->first != data->first ||
        fill->second != data->second ||
        fill->third != data->third ||
        fill->fourth != data->fourth ||
        fill->fifth != data->fifth ||
        fill->sixth != data->sixth)
    {
        return false;
    }
    if (fill->seventh != data->seventh && !Scaleform_Render_VertexFormat_operator_eq(fill->seventh, data->seventh))
    {
        return false;
    }
    return true;
}
}   // namespace ns_Scaleform_Render_operator_eq_PrimitiveFill

// @f4 0x14232b6a0  Scaleform/render/Render_Vertex.h:176
namespace ns_Scaleform_Render_VertexFormat_operator_eq {
// One (key, value) record.
struct KeyedPair
{
    uint32_t key;   // +0x00
    uint32_t value; // +0x04
};

// One side of the comparison: a run of keyed pairs reached through the pointer at +0x08.
// Nothing here reads +0x00, and the run has no end in view - it stops at the first pair
// whose value is zero.
struct KeyedPairList
{
    uint64_t field00;       // +0x00
    const KeyedPair* pairs; // +0x08
};

// Walks two keyed-pair runs in step and reports whether every pair matches. Bits 4-7 of a
// value hold a kind: 0x70 and 0x80 mark a pair that is stepped over on its own side without
// being compared. A value of zero on either side ends the walk, and the last pair still has
// to match.
bool Scaleform_Render_VertexFormat_operator_eq(const KeyedPairList* lhs, const KeyedPairList* o)
{
    const KeyedPair* left = lhs->pairs;
    const KeyedPair* right = o->pairs;

    while (true) {
        // Zero or 0x10 for kinds 0x70 and 0x80.
        uint32_t leftKind = (left->value & 0xf0) - 0x70;
        if (leftKind == 0 || leftKind == 0x10) {
            ++left;
        }

        uint32_t rightKind = (right->value & 0xf0) - 0x70;
        if (rightKind == 0 || rightKind == 0x10) {
            ++right;
        }

        if (left->value == 0 || right->value == 0) {
            break;
        }

        if (left->key != right->key || left->value != right->value) {
            return false;
        }

        ++left;
        ++right;
    }

    return left->key == right->key && left->value == right->value;
}
}   // namespace ns_Scaleform_Render_VertexFormat_operator_eq

// @f4 0x14232b720  Scaleform/kernel/SF_RefCount.h:431
namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_operator_ne {
struct Object
{
    bool Scaleform_Ptr_Scaleform_Render_Mesh_operator_ne(const void* other) const;

    void* value; // 0x00
};

// Compares the stored pointer.
bool Object::Scaleform_Ptr_Scaleform_Render_Mesh_operator_ne(const void* pother) const
{
    return value != pother;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Mesh_operator_ne

// @f4 0x14232b730  Scaleform/render/Render_Vertex.h:151
// Reasoned: whether two (a, b) pairs differ.
struct Scaleform_Render_VertexElement_operator_ne_Pair
{
    bool Scaleform_Render_VertexElement_operator_ne(const Scaleform_Render_VertexElement_operator_ne_Pair& other) const;
    bool operator==(const Scaleform_Render_VertexElement_operator_ne_Pair& other) const { return a == other.a && b == other.b; }

    uint32_t a;
    uint32_t b;
};

bool Scaleform_Render_VertexElement_operator_ne_Pair::Scaleform_Render_VertexElement_operator_ne(const Scaleform_Render_VertexElement_operator_ne_Pair& other) const
{
    return !(*this == other);
}

// @f4 0x14232b750  Scaleform/kernel/sf_array.h:487
struct Elem { char data[0x38]; };

struct Arr {
    Elem* items;
    Elem* Scaleform_ArrayBase_operator_index_ComplexMesh(uint64_t index);
};

Elem* Arr::Scaleform_ArrayBase_operator_index_ComplexMesh(uint64_t index) { return &items[index]; }

// @f4 0x14232b760  Scaleform/kernel/sf_array.h:487
namespace ns_Scaleform_ArrayBase_operator_index_Matrix2x4 {
struct Item
{
    uint8_t unk00[0x20];
};

struct Object
{
    Item* Scaleform_ArrayBase_operator_index_Matrix2x4(uint64_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::Scaleform_ArrayBase_operator_index_Matrix2x4(uint64_t index) const
{
    return &items[index];
}
}   // namespace ns_Scaleform_ArrayBase_operator_index_Matrix2x4

// @f4 0x14232b770  Scaleform/kernel/sf_array.h:487
// src: REASONED returns the indexed address within the referenced array of pointer-sized words.
const uintptr_t* AddressOfIndirectWordSlot(const uintptr_t* const* values, ptrdiff_t index) {
    return *values + index;
}

// @f4 0x14232b780  Scaleform/kernel/SF_RefCount.h:534
namespace ns_Scaleform_Ptr_operator_Scaleform_Render_UserDataState_Data_ptr64 {
// Record whose first word is the value this accessor returns.
struct Object
{
    void* unk00;   // 0x00
};

// Returns the record's leading word.
void* Scaleform_Ptr_operator_Scaleform_Render_UserDataState_Data_ptr64(Object* self)
{
    return self->unk00;
}
}   // namespace ns_Scaleform_Ptr_operator_Scaleform_Render_UserDataState_Data_ptr64

// @f4 0x14232b790  Scaleform/kernel/SF_RefCount.h:534
__int64 Scaleform_Ptr_operator_Scaleform_Render_Mesh_ptr64(const __int64* value)
{
    return *value;
}

// @f4 0x14232b7a0  Scaleform/kernel/SF_RefCount.h:534
namespace ns_Scaleform_Ptr_operator_Scaleform_Render_MeshProvider_ptr64 {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Ptr_operator_Scaleform_Render_MeshProvider_ptr64(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Ptr_operator_Scaleform_Render_MeshProvider_ptr64

// @f4 0x14232b7b0  Scaleform/kernel/SF_RefCount.h:532
__int64 Scaleform_Ptr_Scaleform_Render_MeshProvider_operator_arrow(const __int64* value)
{
    return *value;
}

// @f4 0x14232b7c0  Scaleform/render/Render_Gradients.h:181
namespace ns_Scaleform_Render_GradientImage_PtrHashFunctor_operator_call_GradientKey {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	float f8;
};

void Scaleform_Render_GradientData_GetHashValue(unsigned __int64, float);

void Scaleform_Render_GradientImage_PtrHashFunctor_operator_call_GradientKey(void*, Arg1* data)
{
	Scaleform_Render_GradientData_GetHashValue(data->u0, data->f8);
}
}   // namespace ns_Scaleform_Render_GradientImage_PtrHashFunctor_operator_call_GradientKey

// @f4 0x14232b7d0  Scaleform/render/Render_Gradients.h:177
namespace ns_Scaleform_Render_GradientImage_PtrHashFunctor_operator_call_Render_Primitive {
struct Arg1;

struct Arg1
{
	char pad00[0x30];
	unsigned __int64 u30;
	char pad38[0x8];
	float f40;
};

void Scaleform_Render_GradientData_GetHashValue(unsigned __int64, float);

void Scaleform_Render_GradientImage_PtrHashFunctor_operator_call_Render_Primitive(void*, Arg1* gr)
{
	Scaleform_Render_GradientData_GetHashValue(gr->u30, gr->f40);
}
}   // namespace ns_Scaleform_Render_GradientImage_PtrHashFunctor_operator_call_Render_Primitive

// @f4 0x14232b7e0  Scaleform/render/Render_Primitive.h:702
// Layout of the data hashed by Scaleform_Render_PrimitiveFill_PtrHashFunctor_operator_call_PrimitiveFillData.
struct HashInput {
    uint32_t field0;   // +0x00
    uint32_t field4;   // +0x04
    uint8_t  field8;   // +0x08
    uint8_t  field9;   // +0x09
    uint64_t field10;  // +0x10
    uint64_t field18;  // +0x18
    uint32_t* field20; // +0x20
};

// Scaleform_Render_PrimitiveFill_PtrHashFunctor_operator_call_PrimitiveFillData: combines several fields of the input into a 64-bit hash.
// The first argument is unused; the input lives in the second argument.
uint64_t Scaleform_Render_PrimitiveFill_PtrHashFunctor_operator_call_PrimitiveFillData(uint64_t /*unused*/, const HashInput* p)
{
    uint32_t t = ((uint32_t)p->field8 ^ ((uint32_t)p->field9 << 2)) << 2;
    uint64_t r = t;
    r ^= (uint64_t)(uint32_t)*p->field20;
    r ^= p->field10 >> 2;
    r ^= (uint64_t)p->field4;
    r ^= p->field18;
    r ^= (uint64_t)p->field0;
    return r;
}

// @f4 0x14232b820  Scaleform/render/Render_Primitive.h:700
struct HashState
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t* unk30;
};

uint64_t Scaleform_Render_PrimitiveFill_PtrHashFunctor_operator_call(void* unused, const HashState* state)
{
    uint32_t mixed = (state->unk19 << 2) ^ state->unk18;
    uint64_t hash = (uint64_t)(mixed << 2);
    hash ^= *state->unk30;
    hash ^= state->unk20 >> 2;
    hash ^= state->unk14;
    uint32_t field10 = (&state->unk10)[0];
    hash ^= (&state->unk28)[0];
    return hash ^ (&field10)[0];
}

// @f4 0x14232b8a0
namespace ns_Scaleform_Render_FillData_default_ctor_closure {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
	void** pVtable18;
};
extern void* Scaleform_Render_VertexXY16iCF32_Format[];

void Scaleform_Render_FillData_default_ctor_closure(Object* apThis)
{
	apThis->u0 = 3;
	apThis->u8 = 0;
	apThis->u10 = 4;
	apThis->u14 = 0;
	apThis->pVtable18 = Scaleform_Render_VertexXY16iCF32_Format;
}
}   // namespace ns_Scaleform_Render_FillData_default_ctor_closure

// @f4 0x14232b8d0
namespace ns_Scaleform_Ptr_Scaleform_Render_Image_scalar_deleting_dtor {
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    void* ptr;
};

extern "C" Cls* Scaleform_Ptr_Scaleform_Render_Image_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Image_scalar_deleting_dtor

// @f4 0x14232b910
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_CacheablePrimitive {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_CacheablePrimitive(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_CacheablePrimitive

// @f4 0x14232b950
namespace ns_Scaleform_RefCountBase_Scaleform_Render_MeshBase_68_scalar_deleting_dtor {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_Scaleform_Render_MeshBase_68_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_Render_MeshBase_68_scalar_deleting_dtor

// @f4 0x14232b990
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Primitive {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Realloc();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Primitive(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Primitive

// @f4 0x14232b9d0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_67 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_67(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_67

// @f4 0x14232ba10
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_68 {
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
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_68(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_68

// @f4 0x14232ba50
namespace ns_Scaleform_Render_CacheablePrimitive_scalar_deleting_dtor {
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
void Scaleform_Render_CacheablePrimitive_dtor(void* apThis);

void* Scaleform_Render_CacheablePrimitive_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_CacheablePrimitive_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_CacheablePrimitive_scalar_deleting_dtor

// @f4 0x14232ba90
namespace ns_Scaleform_Render_ComplexMesh_scalar_deleting_dtor {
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
void Scaleform_Render_ComplexMesh_dtor(void* apThis);

void* Scaleform_Render_ComplexMesh_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_ComplexMesh_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ComplexMesh_scalar_deleting_dtor

// @f4 0x14232bad0
namespace ns_Scaleform_Render_ComplexMesh_FillRecord_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct FillRecord {
    void* unk00;
};

extern "C" FillRecord* Scaleform_Render_ComplexMesh_FillRecord_scalar_deleting_dtor(FillRecord* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountNTSImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_ComplexMesh_FillRecord_scalar_deleting_dtor

// @f4 0x14232bb10
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_scalar_deleting_dtor {
extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);
extern "C" void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

extern "C" void* Scaleform_Render_MatrixPoolImpl_HMatrix_scalar_deleting_dtor(void* self, uint32_t flags)
{
    void** obj = reinterpret_cast<void**>(self);
    void* inner = *obj;
    if (inner != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*reinterpret_cast<void**>(inner));
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_scalar_deleting_dtor

// @f4 0x14232bb60
extern void* Scaleform_Render_RenderQueueItem_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_RenderQueueItem_Interface_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_RenderQueueItem_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x14232bb90
namespace ns_Scaleform_Render_Mesh_scalar_deleting_dtor {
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
void Scaleform_Render_Mesh_dtor(void* apThis);

void* Scaleform_Render_Mesh_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_Mesh_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_Mesh_scalar_deleting_dtor

// @f4 0x14232bbd0
namespace ns_Scaleform_Render_MeshBase_scalar_deleting_dtor {
struct MeshBase;
class MeshProvider;
class MemoryHeap;

struct MeshBase
{
	char pad00[0x10];
	char* p10;
	char pad18[0x40];
	MeshProvider* p58;
	unsigned __int64 u60;
};

class MeshProvider
{

public:
	virtual void V0();
	virtual void AddRef();
	virtual void Release();
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(MeshBase*);
};

extern char Scaleform_Render_MeshStagingNode_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(MeshBase*);

MeshBase* Scaleform_Render_MeshBase_scalar_deleting_dtor(MeshBase* apThis, unsigned int auiArg1)
{
	unsigned __int64 u602 = apThis->u60;
	if (u602)
	{
	Scaleform_RefCountImpl_Release(u602);
	}
	MeshProvider* p582 = apThis->p58;
	if (p582)
	{
	p582->Release();
	}
	apThis->p10 = Scaleform_Render_MeshStagingNode_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_MeshBase_scalar_deleting_dtor

// @f4 0x14232bc40
namespace ns_Scaleform_Render_Primitive_MeshEntry_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* p);
extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* p);
extern "C" void operator_delete_BGSAIWorldLocation(void* p);
extern "C" void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct MeshEntry {
    void** vtable;
    void* unk08;
};

extern "C" MeshEntry* Scaleform_Render_Primitive_MeshEntry_scalar_deleting_dtor(MeshEntry* self, uint32_t flags)
{
    void* p = self->unk08;
    if (p != nullptr) {
        Scaleform_RefCountImpl_Release(p);
    }
    void** vt = self->vtable;
    if (vt != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(vt[0]);
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_Primitive_MeshEntry_scalar_deleting_dtor

// @f4 0x14232bc90
namespace ns_Scaleform_Render_MeshStagingNode_scalar_deleting_dtor {
extern void* Scaleform_Render_MeshStagingNode_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_MeshStagingNode_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_MeshStagingNode_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_MeshStagingNode_scalar_deleting_dtor

// @f4 0x14232bcc0
namespace ns_Scaleform_Render_Primitive_scalar_deleting_dtor {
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
void Scaleform_Render_Primitive_dtor(void* apThis);

void* Scaleform_Render_Primitive_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_Primitive_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_Primitive_scalar_deleting_dtor

// @f4 0x14232bd00
namespace ns_Scaleform_Render_PrimitiveFill_scalar_deleting_dtor {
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
void Scaleform_Render_PrimitiveFill_dtor(void* apThis);

void* Scaleform_Render_PrimitiveFill_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_PrimitiveFill_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_scalar_deleting_dtor

// @f4 0x14232bd60  Scaleform/render/Render_Primitive.cpp:745
struct PendingRange
{
    PendingRange* next;
    PendingRange* previous;
    uint8_t rangeState[0x38];
    uint32_t length;
    uint32_t remaining;
};

struct RangeMetrics
{
    uint8_t rangeState[0x44];
    uint32_t visible;
    uint32_t total;
};

struct RangeEntry
{
    void* range;
    RangeMetrics* metrics;
};

struct RangeCache
{
    uint8_t cacheState[0x28];
    PendingRange* next;
    PendingRange* previous;
    uintptr_t entryState;
    RangeEntry* entries;
    uint32_t total;
    uint32_t capacity;
    uintptr_t updateState;
    uint32_t applied;

    void UpdatePendingRanges()
    {
        uint32_t remaining = total;
        if (applied < remaining)
        {
            PendingRange* sentinel = reinterpret_cast<PendingRange*>(&next);
            for (PendingRange* range = next; range != sentinel; range = range->next)
            {
                remaining -= range->length;
                range->remaining = remaining;
                if (remaining < applied)
                {
                    break;
                }
            }
            applied = total;
        }
    }
};

struct RangeView
{
    uint8_t viewState[0x28];
    uint32_t mode;
    uint8_t displayState[0x14];
    RangeCache* cache;
    uint32_t count;
    uint32_t first;
};

void Scaleform_Render_PrimitiveBatch_CalcMeshSizes(RangeView* view, uint32_t* visibleCount, uint32_t* totalCount)
{
    view->cache->UpdatePendingRanges();
    uint32_t count;
    if (view->mode == 2)
    {
        count = 1;
    }
    else
    {
        count = view->count;
    }
    uint32_t visible = 0;
    uint32_t total = 0;
    if (count)
    {
        const RangeCache* cache = view->cache;
        uint32_t index = view->first;
        const RangeEntry* entries = cache->entries;
        size_t remaining = count;
        do
        {
            const RangeMetrics* metrics = entries[index++].metrics;
            visible += metrics->visible;
            total += metrics->total;
        } while (--remaining);
        *visibleCount = visible;
        *totalCount = total;
    }
    else
    {
        *visibleCount = 0;
        *totalCount = 0;
    }
}

// @f4 0x14232bee0  Scaleform/render/Render_Primitive.cpp:101
namespace ns_Scaleform_Render_PrimitiveFillData_CheckVertexFormat {
// src: PC_PDB_2019 0x14232bee0
namespace Scaleform { namespace Render {
enum PrimitiveFillType { PFT_None = 0 };
enum VertexElementType { VET_C=0x200, VET_E=0x1211, VET_U=0x300, VET_W=0x2211 };
struct VertexElement { unsigned int a; unsigned int field; };
struct VertexFormat {
    unsigned int Size; unsigned int pad0; VertexElement* pElements; char pad1[0x10];
    const VertexElement* GetElement(unsigned int, unsigned int) const;
    bool HasUsage(VertexElementType) const;
};
struct PrimitiveFillData { static bool CheckVertexFormat(PrimitiveFillType, const VertexFormat*); };
extern const char* Scaleform_Render_PrimitiveFill_FormatCheck[];
bool PrimitiveFillData::CheckVertexFormat(PrimitiveFillType fill, const VertexFormat* format)
{
    const VertexElement* e = format->pElements;
    unsigned int field = e->field;
    for (; field; ++e, field = e->field) {
        if ((field & 0xf00) == 0x100) goto found;
    }
    return false;
found:
    const char* s = Scaleform_Render_PrimitiveFill_FormatCheck[(int)fill];
    for (; *s; ++s) {
        switch (*s) {
        case 'C': if (!format->HasUsage((VertexElementType)0x200)) return false; break;
        case 'E': if (!format->GetElement((unsigned int)0x1211, (unsigned int)0xffff)) return false; break;
        case 'U': if (!format->HasUsage((VertexElementType)0x300)) return false; break;
        case 'W': if (!format->GetElement((unsigned int)0x2211, (unsigned int)0xffff)) return false; break;
        default: break;
        }
    }
    return true;
}
} }
}   // namespace ns_Scaleform_Render_PrimitiveFillData_CheckVertexFormat

// @f4 0x14232bfd0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_GradientImage {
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


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_Clear_GradientImage(TableOwner* owner)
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
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_GradientImage

// @f4 0x14232c030  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_PrimitiveFill {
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


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_Clear_PrimitiveFill(TableOwner* owner)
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
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_PrimitiveFill

// @f4 0x14232c090  Scaleform/render/Render_Primitive.h:1093
namespace ns_Scaleform_Render_PrimitiveBatch_ClearCacheItem {
struct PrimitiveBatch {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t next;
    uint64_t prev;
    uint64_t count;
};

extern "C" void Scaleform_Render_PrimitiveBatch_ClearCacheItem(PrimitiveBatch* self)
{
    if (self->count != 0) {
        uint64_t next = self->next;
        uint64_t prev = self->prev;
        *reinterpret_cast<uint64_t*>(next + 8) = prev;
        uint64_t prev2 = self->prev;
        uint64_t next2 = self->next;
        *reinterpret_cast<uint64_t*>(prev2) = next2;
        self->next = 0xFFFFFFFFFFFFFFFFULL;
        self->prev = 0xFFFFFFFFFFFFFFFFULL;
        self->count = 0;
    }
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_ClearCacheItem

// @f4 0x14232c0d0  Scaleform/render/Render_Primitive.h:994
namespace ns_Scaleform_Render_MeshCacheItemUseNode_ClearMeshItem {
struct ListNode
{
    ListNode* prev;
    ListNode* next;
};

struct MeshCacheItemUseNode
{
    ListNode* head;
    ListNode* tail;
    uint64_t count;
    void ClearMeshItem();
};

void MeshCacheItemUseNode::ClearMeshItem()
{
    if (count != 0)
    {
        head->next = tail;
        tail->prev = head;
        head = (ListNode*)-1;
        tail = (ListNode*)-1;
        count = 0;
    }
}
}   // namespace ns_Scaleform_Render_MeshCacheItemUseNode_ClearMeshItem

// @f4 0x14232c110  Scaleform/kernel/sf_allocator.h:321
// Reasoned: clears a pointer slot (the slot may be NULL).
void Scaleform_ConstructorMov_Construct_Render_ComplexMesh_FillRecord_Render_Primitive(void** slot)
{
    if (slot)
        *slot = NULL;
}

// @f4 0x14232c120  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Construct_Render_ComplexMesh_FillRecord_Render_Primitive_2 {
// Non-thread-safe reference-counted object: count at +8.
struct RefCountNTS
{
    void* vtable;
    int refCount;

    void AddRef() { ++refCount; }
};

template <class C>
struct Ptr
{
    C* pObject;

    Ptr(const Ptr& source)
    {
        if (source.pObject)
            source.pObject->AddRef();
        pObject = source.pObject;
    }
};

struct ValuePair
{
    uint32_t first;
    uint32_t second;
};

struct FillRecord
{
    Ptr<RefCountNTS> object;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1C;
    void* unk20;
    uint32_t unk28;
    ValuePair unk2C;
    uint32_t unk34;
};

// Copy-constructs an entry in place.
void Scaleform_ConstructorMov_Construct_Render_ComplexMesh_FillRecord_Render_Primitive_2(void* p, const FillRecord& source)
{
    ::new (p) FillRecord(source);
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_Render_ComplexMesh_FillRecord_Render_Primitive_2

// @f4 0x14232c170  Scaleform/kernel/sf_allocator.h:321
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Primitive_MeshEntry_Construct {
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

void Scaleform_ConstructorMov_Scaleform_Render_Primitive_MeshEntry_Construct(uint64_t* p)
{
    if (p != nullptr)
    {
        *p = (uint64_t)&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
        p[1] = 0;
    }
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Primitive_MeshEntry_Construct

// @f4 0x14232c250  Scaleform/kernel/sf_allocator.h:326
extern "C" void Scaleform_ConstructorMov_Scaleform_Ptr_Scaleform_Render_Image_Construct(void* self, void** src)
{
    if (self == nullptr) {
        return;
    }
    void* value = *src;
    if (value != nullptr) {
        void** vtable = *reinterpret_cast<void***>(value);
        reinterpret_cast<void(*)(void*)>(vtable[1])(value);
    }
    *reinterpret_cast<void**>(self) = *src;
}

// @f4 0x14232c3d0  Scaleform/render/Render_Primitive.cpp:729
namespace ns_Scaleform_Render_PrimitiveBatch_Create {
// src: PC_PDB_2019 0x14232c3d0

struct MemoryHeap {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, void* info = 0) = 0;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

class Primitive;
struct VertexFormat;

typedef struct {
    void* pPrev;
    void* pNext;
    void* pMeshItem;
} MeshCacheItemUseNode;

class PrimitiveBatch {
public:
    enum BatchType {
        Batch_None = 0
    };

    void* pPrev;
    void* pNext;
    MeshCacheItemUseNode MeshNode;
    BatchType Type;
    const VertexFormat* pFormat;
    bool LargeMesh;
    Primitive* pPrimitive;
    unsigned int MeshCount;
    unsigned int MeshIndex;

    static PrimitiveBatch* Create(Primitive* p, BatchType type, unsigned int meshIndex, unsigned int meshCount);
};

PrimitiveBatch* PrimitiveBatch::Create(Primitive* p, BatchType type, unsigned int meshIndex, unsigned int meshCount)
{
    PrimitiveBatch* batch = (PrimitiveBatch*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, sizeof(PrimitiveBatch), 0);
    batch->MeshNode.pMeshItem = 0;
    batch->Type = type;
    batch->pFormat = 0;
    batch->LargeMesh = false;
    batch->pPrimitive = p;
    batch->MeshCount = meshCount;
    batch->MeshIndex = meshIndex;
    return batch;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_PrimitiveBatch_Create

// @f4 0x14232c440  Scaleform/render/Render_Primitive.cpp:203
namespace ns_Scaleform_Render_PrimitiveFillManager_CreateFill_PrimitiveFillData {
// src: PC_PDB_2019 0x14232c440 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
    };

    template <class Parent, int Group>
    class RefCountBaseStatImpl : public Parent
    {
    };

    template <class T, int Group>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Group>
    {
    };

    template <class T, int Group>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Group>
    {
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Hasher>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const T& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedEntry(const HashsetCachedEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, GetAlt, Add, findIndexAlt, findIndexCore, add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        // finds the entry for a key of another type; copies its value out when asked
        template <class Key>
        bool GetAlt(const Key& key, T* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                {
                    *pvalue = E(index).Value;
                }
                return true;
            }
            return false;
        }

        template <class Ref>
        void Add(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            add(pmemAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Key>
        __int64 findIndexAlt(const Key& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = AltHasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class Key>
        __int64 findIndexCore(const Key& key, unsigned __int64 hashValue) const;

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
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

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetLH : public HashSet<T, Hasher, AltHasher, AllocatorLH<T, Id>, EntryType>
    {
    };

    namespace Render
    {
        class Texture;
        class PrimitiveFillManager;

        // src: PDB 1.10.155 (enum type)
        enum PrimitiveFillType : int
        {
        };

        // src: PDB 1.10.155 (member, ToColor32); the PDB's two-member union as the used member plus a gap member
        class Color
        {
        public:
            unsigned long ToColor32() const { return Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (member)
        struct ImageFillMode
        {
            unsigned char Fill;
        };

        // src: PDB 1.10.155 (member)
        struct VertexFormat
        {
            unsigned int Size;
            uint8_t unknown004[0x14];
        };

        // src: PDB 1.10.155 (members, GetHashValue)
        struct PrimitiveFillData
        {
            // the type, colour, fill modes, both textures and the vertex size mixed into one key
            unsigned __int64 GetHashValue() const
            {
                return Type ^ SolidColor.ToColor32() ^ (FillModes[0].Fill << 2) ^ (FillModes[1].Fill << 4) ^
                       (reinterpret_cast<unsigned __int64>(Textures[0].GetPtr()) >> 2) ^
                       reinterpret_cast<unsigned __int64>(Textures[1].GetPtr()) ^ pFormat->Size;
            }

            PrimitiveFillType Type;
            Color SolidColor;
            ImageFillMode FillModes[2];
            Ptr<Texture> Textures[2];
            const VertexFormat* pFormat;
        };

        // src: PDB 1.10.155 (base, members, GetHashValue, SetManager, PtrHashFunctor with its operator())
        class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, 71>
        {
        public:
            unsigned __int64 GetHashValue() const { return Data.GetHashValue(); }
            void SetManager(PrimitiveFillManager* manager) { pManager = manager; }

            struct PtrHashFunctor
            {
                unsigned __int64 operator()(const PrimitiveFill* fill) const { return fill->GetHashValue(); }
                unsigned __int64 operator()(const PrimitiveFillData& data) const { return data.GetHashValue(); }
            };

            const PrimitiveFillData Data;
            PrimitiveFillManager* pManager;
        };

        // src: PDB 1.10.155 (base, slot 0, slot 28)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            virtual ~HAL();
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual PrimitiveFill* CreatePrimitiveFill(const PrimitiveFillData& data);
        };

        // src: PDB 1.10.155 (base, members, CreateFill)
        class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, 71>
        {
        public:
            PrimitiveFill* CreateFill(const PrimitiveFillData& initdata);

            HAL* pHAL;
            HashSetLH<PrimitiveFill*, PrimitiveFill::PtrHashFunctor, PrimitiveFill::PtrHashFunctor, 2,
                      HashsetCachedEntry<PrimitiveFill*, PrimitiveFill::PtrHashFunctor> >
                FillSet;
            uint8_t unknown020[0x8];
        };

        // an existing fill with the same data is shared; otherwise the HAL makes one and the set keeps it
        PrimitiveFill* PrimitiveFillManager::CreateFill(const PrimitiveFillData& initdata)
        {
            PrimitiveFill* fill = 0;

            if (FillSet.GetAlt(initdata, &fill))
            {
                fill->AddRef();
            }
            else
            {
                fill = pHAL->CreatePrimitiveFill(initdata);
                if (!fill)
                {
                    return 0;
                }
                FillSet.Add(fill);
                fill->SetManager(this);
            }
            return fill;
        }
    }
}
}   // namespace ns_Scaleform_Render_PrimitiveFillManager_CreateFill_PrimitiveFillData

// @f4 0x14232cba0  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Primitive_MeshEntry_Destruct {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* self);
extern "C" void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct MeshEntry {
    void* unk00;
    void* unk08;
};

extern "C" void Scaleform_ConstructorMov_Scaleform_Render_Primitive_MeshEntry_Destruct(MeshEntry* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        Scaleform_RefCountImpl_Release(p);
    }
    void* q = self->unk00;
    if (q != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {
        Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*reinterpret_cast<void**>(q));
    }
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_Primitive_MeshEntry_Destruct

// @f4 0x14232cc30  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_ComplexMesh {
namespace Scaleform {

struct RefCountNTSImpl {
    void Release() const;
};

namespace Render {

struct PrimitiveFill : RefCountNTSImpl {};

struct VertexFormat {};

namespace ComplexMesh {

struct FillRecord {
    PrimitiveFill* pFill;             // 0
    const VertexFormat* pFormats[2];  // 8
    unsigned int IndexOffset;         // 24
    unsigned int IndexCount;          // 28
    unsigned __int64 VertexByteOffset;// 32
    unsigned int VertexCount;         // 40
    unsigned int FillMatrixIndex[2];  // 44
    unsigned int MergeFlags;          // 52
};

} // namespace ComplexMesh
} // namespace Render

template<class T>
struct ConstructorMov {
    static void DestructArray(T* p, size_t count);
};

// src: PC_PDB_2019 0x14232cc30
void ConstructorMov<Render::ComplexMesh::FillRecord>::DestructArray(
    Render::ComplexMesh::FillRecord* p, size_t count)
{
    size_t i = count;
    Render::ComplexMesh::FillRecord* cur = p + count;
    while (i) {
        if (cur[-1].pFill)
            cur[-1].pFill->Release();
        --cur;
        --i;
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_ComplexMesh

// @f4 0x14232cc80  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_Primitive {
// An array of 16-byte entries destroyed from the last to the first: each entry releases its object at +8 (when
// set) and then its shared data block at +0 unless it is the global empty block.
struct EntryHandle
{
	void* m_payload;
};

void Scaleform_RefCountImpl_Release(void* a_object);
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void* a_payload);

extern EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct MeshEntry
{
	EntryHandle* m_data;
	void* m_object;

	~MeshEntry()
	{
		if (m_object)
			Scaleform_RefCountImpl_Release(m_object);
		if (m_data != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
			Scaleform_Render_MatrixPoolImpl_DataHeader_Release(m_data->m_payload);
	}
};

void Scaleform_ConstructorMov_DestructArray_Primitive(MeshEntry* p, unsigned long long count)
{
	p += count - 1;
	for (unsigned long long i = 0; i < count; ++i, --p)
		p->~MeshEntry();
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Primitive

// @f4 0x14232cd00  Scaleform/kernel/sf_allocator.h:365
class Releasable {
public:
    virtual void v00();
    virtual void v01();
    virtual void Release();
};

// Releases count objects, last to first.
void Scaleform_ConstructorMov_DestructArray_Image(Releasable** objects, size_t count) {
    Releasable** current = objects + count - 1;
    while (count) {
        if (*current) {
            (*current)->Release();
        }
        --current;
        --count;
    }
}

// @f4 0x14232cd50  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_MatrixPoolImpl {
namespace Scaleform {
namespace Render {
namespace MatrixPoolImpl {

struct DataHeader;

struct EntryHandle {
    DataHeader* pData;
};

struct HMatrix {
    EntryHandle* pHandle;
};

} // namespace MatrixPoolImpl
} // namespace Render
} // namespace Scaleform

using Scaleform::Render::MatrixPoolImpl::DataHeader;
using Scaleform::Render::MatrixPoolImpl::EntryHandle;
using Scaleform::Render::MatrixPoolImpl::HMatrix;

extern EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(DataHeader* p);

// src: PC_PDB_2019 0x14232cd50
void Scaleform_ConstructorMov_DestructArray_MatrixPoolImpl(HMatrix* p, unsigned __int64 count)
{
    HMatrix* it = p + count - 1;
    if (count == 0)
        return;
    unsigned __int64 n = count;
    do {
        EntryHandle* h = it->pHandle;
        if (h != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            Scaleform_Render_MatrixPoolImpl_DataHeader_Release(h->pData);
        --it;
    } while (--n != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_MatrixPoolImpl

// @f4 0x14232cdc0  Scaleform/render/Render_Primitive.cpp:1055
namespace ns_Scaleform_Render_BlendPrimitive_EmitToHAL {
struct Object
{
    uint8_t unknown000[0x40];
    int32_t unknown040;
};

struct Prefix
{
    uint8_t unknown000[0x10];
};

struct Derived : Prefix, Object
{
};

struct RenderQueueProcessor
{
    void* pHAL;
    uint8_t initHAL[0x100];
    void* EmitItemBuffer;
    void* unknown110;
};

struct HAL
{
    virtual void unknown000();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void unknown068();
    virtual void unknown070();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Draw();
    virtual void DrawProcessedPrimitive();
    virtual void DrawProcessedComplexMeshes();
    virtual void PushMask_BeginSubmit();
    virtual void EndMaskSubmit();
    virtual void PopMask();
    virtual void PushBlendMode(Derived* object);
    virtual void PopBlendMode(Object* object);
};

void Scaleform_Render_BlendPrimitive_EmitToHAL(Object* object, Object* item, RenderQueueProcessor* qp)
{
    if (item == qp->EmitItemBuffer)
        return;
    qp->EmitItemBuffer = item;
    qp->unknown110 = nullptr;
    if (object->unknown040 < 0x14)
        ((HAL*)qp->pHAL)->PushBlendMode(static_cast<Derived*>(object));
    else
        ((HAL*)qp->pHAL)->PopBlendMode(object);
}
}   // namespace ns_Scaleform_Render_BlendPrimitive_EmitToHAL

// @f4 0x14232ce10  Scaleform/render/Render_Primitive.cpp:1010
namespace ns_Scaleform_Render_FilterPrimitive_EmitToHAL {
struct EventPrefix
{
    uint8_t unknown000[0x10];
};

struct FilterPrimitive
{
    uint8_t unknown000[0x40];
    uint64_t PrimitiveArea_Data_Policy;
};

struct Event : EventPrefix, FilterPrimitive
{
};

struct HAL
{
    virtual void unknown000();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void unknown068();
    virtual void unknown070();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Draw();
    virtual void DrawProcessedPrimitive();
    virtual void DrawProcessedComplexMeshes();
    virtual void PushMask_BeginSubmit();
    virtual void EndMaskSubmit();
    virtual void PopMask();
    virtual void PushBlendMode();
    virtual void PopBlendMode();
    virtual void applyBlendModeEnable();
    virtual void applyBlendModeImpl();
    virtual void applyBlendModeEnableImpl();
    virtual void shouldRenderTargetBlend();
    virtual void IsRasterModeSupported();
    virtual void PrepareCacheable();
    virtual void PushFilters(Event* event);
    virtual void PopFilters(FilterPrimitive* event);
};

struct RenderQueueProcessor
{
    HAL* pHAL;
    uint8_t initHAL[0x100];
    void* EmitItemBuffer;
    uint64_t unknown110;
};

void Scaleform_Render_FilterPrimitive_EmitToHAL(FilterPrimitive* event, void* item, RenderQueueProcessor* qp)
{
    if (item == qp->EmitItemBuffer)
        return;
    qp->EmitItemBuffer = item;
    qp->unknown110 = 0;
    if (event->PrimitiveArea_Data_Policy != 0)
        qp->pHAL->PushFilters(static_cast<Event*>(event));
    else
        qp->pHAL->PopFilters(event);
}
}   // namespace ns_Scaleform_Render_FilterPrimitive_EmitToHAL

// @f4 0x14232ce60  Scaleform/render/Render_Primitive.h:865
// Does nothing (an empty override or callback).
void Scaleform_Render_RenderQueueItem_Interface_EmitToHAL()
{
}

// @f4 0x14232ce70  Scaleform/render/Render_Primitive.cpp:942
class DispatchInterface_14 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void Scaleform_Render_MaskPrimitive_EmitToHAL(uint64_t self, uint64_t arg2, uint64_t qp)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(qp + 0x30);
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(qp);
    reinterpret_cast<DispatchInterface_14*>(value2)->Invoke((self + 0xfffffffffffffff0ULL));
    return;
}

// @f4 0x14232ce90  Scaleform/render/Render_Primitive.cpp:1095
namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_EmitToHAL {
// src: reasoned - forwards the current selection to one of two sinks.

struct ProjectionMatrix3DPrimitive
{
    char m_pad0[0x10];
    char m_inner[0x40];
    bool m_b50;
};

void Scaleform_Render_HAL_PushProj3D(void* sink, void* inner);
void Scaleform_Render_HAL_PopProj3D(void* sink);

void Scaleform_Render_ProjectionMatrix3DPrimitive_EmitToHAL(ProjectionMatrix3DPrimitive* self, void* unused, void** qp)
{
    if (self->m_b50)
        Scaleform_Render_HAL_PushProj3D(*qp, &self->m_inner);
    else
        Scaleform_Render_HAL_PopProj3D(*qp);
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_EmitToHAL

// @f4 0x14232ceb0  Scaleform/render/Render_Primitive.cpp:1106
class Scaleform_Render_UserDataPrimitive_EmitToHAL_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();    virtual void Attach(void* value); // 0x240
    virtual void Detach(void* value); // 0x248
};

// Reasoned: attaches the value (0x08) to the target, or detaches when there is none.
struct Scaleform_Render_UserDataPrimitive_EmitToHAL_Owner
{
    void Scaleform_Render_UserDataPrimitive_EmitToHAL(void* unused, Scaleform_Render_UserDataPrimitive_EmitToHAL_Target** target);

    uint64_t unk00;
    void*    value; // 0x08
};

void Scaleform_Render_UserDataPrimitive_EmitToHAL_Owner::Scaleform_Render_UserDataPrimitive_EmitToHAL(void* unused, Scaleform_Render_UserDataPrimitive_EmitToHAL_Target** target)
{
    if (value)
        (*target)->Attach(value);
    else
        (*target)->Detach(value);
}

// @f4 0x14232ced0  Scaleform/render/Render_Primitive.cpp:1084
extern "C" {
    extern void Scaleform_Render_HAL_PushView3D(void* rcx, void* rdx);
    extern void Scaleform_Render_HAL_PopView3D(void* rcx);
}

struct Scaleform_Render_ViewMatrix3DPrimitive_EmitToHAL_Target
{
    uint8_t unk00[0x40];
    uint8_t flag_40;
    uint8_t unk41[0x1F];
};

void Scaleform_Render_ViewMatrix3DPrimitive_EmitToHAL(Scaleform_Render_ViewMatrix3DPrimitive_EmitToHAL_Target* rcx, void* rdx, void* r8)
{
    if (rcx->flag_40 != 0)
    {
        void* target_rdx = (void*)((uint8_t*)rcx + 0x10);
        void* r8_ptr = *(void**)r8;
        Scaleform_Render_HAL_PushView3D(r8_ptr, target_rdx);
    }
    else
    {
        void* r8_ptr = *(void**)r8;
        Scaleform_Render_HAL_PopView3D(r8_ptr);
    }
}

// @f4 0x14232cef0  Scaleform/render/render_containers.h:1301
struct SmallArray
{
    uint64_t count;     // 0x00
    union
    {
        void* heap;     // 0x08
        void* inlineData[2];
    };
};

void* Scaleform_Render_ArrayReserveLH_Mov_GetBuffer_MeshCacheItem_Render_Primitive(SmallArray* array)
{
    return array->count > 2 ? array->heap : array->inlineData;
}

// @f4 0x14232cf00  Scaleform/render/render_containers.h:1300
// A buffer of pointers kept in place while it holds up to two, on the heap beyond that.
struct SmallPointerBuffer
{
	unsigned __int64 m_capacity;  // 00
	void** m_heap;                // 08 (the first in-place slot when the capacity is two or less)
	void* m_second;               // 10

	void** Scaleform_Render_ArrayReserveLH_Mov_GetBuffer_MeshCacheItem_Render_Primitive_2();
};

// The start of the storage: the heap block when the capacity exceeds two, else the in-place slots.
void** SmallPointerBuffer::Scaleform_Render_ArrayReserveLH_Mov_GetBuffer_MeshCacheItem_Render_Primitive_2()
{
	return m_capacity > 2 ? m_heap : reinterpret_cast<void**>(&m_heap);
}

// @f4 0x14232cf10  Scaleform/render/Render_Primitive.cpp:963
namespace ns_Scaleform_Render_CacheablePrimitive_GetCacheResults {
struct CacheablePrimitive
{
    uint8_t unknown000[0x20];
    uint64_t unknown020[1];
    void GetCacheResults(uint64_t* dest, uint32_t count) const;
};

void CacheablePrimitive::GetCacheResults(uint64_t* results, uint32_t count) const
{
    uint32_t index = 0;
    if (count == 0)
        return;

    do
    {
        if (index < count)
            results[index] = unknown020[index];
        else
            results[index] = 0;
        ++index;
    } while (index < count);
}
}   // namespace ns_Scaleform_Render_CacheablePrimitive_GetCacheResults

// @f4 0x14232cf40  Scaleform/kernel/sf_hash.h:162
// Owner of an 8-byte pointer at 0x08; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;

    void* Scaleform_HashsetCachedEntry_GetCachedHash_GradientImage();
};

// Returns the pointer stored at 0x08.
void* Unknown::Scaleform_HashsetCachedEntry_GetCachedHash_GradientImage()
{
    return unk08;
}

// @f4 0x14232cf50  Scaleform/kernel/sf_hash.h:162
// Scaleform_HashsetCachedEntry_GetCachedHash_PrimitiveFill: returns the 64-bit value stored at offset 8 of its argument.
int64_t Scaleform_HashsetCachedEntry_GetCachedHash_PrimitiveFill(int64_t* a)
{
    return a[1];
}

// @f4 0x14232cf60  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_ComplexMesh {
// The object's full layout is not known yet; only the field this accessor
// reads has been identified.
struct Unk {
    void* unk00;
    void* unk08;
    void* unk10;
};

static_assert(offsetof(Unk, unk10) == 0x10, "field offset");

// Returns the pointer stored at offset 0x10 of the object.
void* Scaleform_ArrayDataBase_GetCapacity_ComplexMesh(Unk* obj) { return obj->unk10; }
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_ComplexMesh

// @f4 0x14232cf70  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_Primitive {
// Stand-in for the object this getter reads; only the field it uses is known.
struct Unk {
    void* unk00;
    void* unk08;
    void* unk10;

    void* Scaleform_ArrayDataBase_GetCapacity_Primitive();
};

// Returns the pointer stored at offset 0x10.
void* Unk::Scaleform_ArrayDataBase_GetCapacity_Primitive() { return unk10; }
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_Primitive

// @f4 0x14232cf80  Scaleform/kernel/sf_array.h:100
// Object whose layout is not yet recovered; only the field at offset 0x10 is read here.
struct UnkObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

// Returns the pointer stored at offset 0x10 of the object.
void* Scaleform_ArrayDataBase_GetCapacity_Matrix2x4(struct UnkObject* pObject)
{
    return pObject->unk10;
}

// @f4 0x14232cf90  Scaleform/kernel/sf_array.h:100
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNode
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

void* Scaleform_ArrayDataBase_GetCapacity_Image(LinkedNode* node)
{
    return node->unk10;
}

// @f4 0x14232cfa0  Scaleform/kernel/sf_array.h:100
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeB
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

void* Scaleform_ArrayDataBase_GetCapacity_MatrixPoolImpl(LinkedNodeB* node)
{
    return node->unk10;
}

// @f4 0x14232cfb0  Scaleform/render/Render_Primitive.h:690
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeC
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

// Returns the address of the third link of the node.
void* Scaleform_Render_PrimitiveFill_GetData(LinkedNodeC* node)
{
    return &node->unk10;
}

// @f4 0x14232cfc0  Scaleform/render/Render_Vertex.h:204
namespace ns_Scaleform_Render_VertexFormat_GetElement {
struct VertexElement
{
    uint8_t unknown000[4];
    uint32_t unknown004;
};

struct VertexFormat
{
    uint8_t unknown000[8];
    VertexElement* entries;
    VertexElement* GetElement(uint32_t value, uint32_t mask);
};

VertexElement* VertexFormat::GetElement(uint32_t attrValue, uint32_t attrMask)
{
    VertexElement* node = entries;
    uint32_t flags = node->unknown004;
    while (flags != 0)
    {
        if ((flags & attrMask) == attrValue)
            return node;
        flags = node[1].unknown004;
        ++node;
    }
    return nullptr;
}
}   // namespace ns_Scaleform_Render_VertexFormat_GetElement

// @f4 0x14232cff0  Scaleform/render/Render_Queue.h:219
void *Scaleform_Render_RenderQueueProcessor_GetEmitItemBuffer(void *object) {
  return static_cast<char *>(object) + 0x108;
}

// @f4 0x14232d000  Scaleform/render/Render_Primitive.h:1191
namespace ns_Scaleform_Render_ComplexMesh_GetFillCount {
// Scaleform_Render_ComplexMesh_GetFillCount: calls virtual function 10 of the object held at +0x58.
// src: reasoned (name unknown)
class MeshProvider {
public:
    virtual void Unk00();
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void OnEvict();
    virtual void GetIdentityBounds();
    virtual void GetBounds();
    virtual void GetCorrectBounds();
    virtual void HitTestShape();
    virtual void GetLayerCount();
    virtual void GetFillCount();  // 50
};

struct ComplexMesh {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    MeshProvider* inner;  // 58

    void Scaleform_Render_ComplexMesh_GetFillCount();
};

void ComplexMesh::Scaleform_Render_ComplexMesh_GetFillCount()
{
    inner->GetFillCount();
}
}   // namespace ns_Scaleform_Render_ComplexMesh_GetFillCount

// @f4 0x14232d010  Scaleform/render/Render_Gradients.h:170
namespace ns_Scaleform_Render_GradientImage_GetGradientData {
struct GradientImage {
    void* f00;
    void* f08;
    void* pTexture;
    void* pUpdateSync;
    void* pInverseMatrix;
    void* pManager;
    void* pData;
    void* GetGradientData();
};

void* GradientImage::GetGradientData() {
    return pData;
}
}   // namespace ns_Scaleform_Render_GradientImage_GetGradientData

// @f4 0x14232d020  Scaleform/render/Render_Queue.h:200
__int64 Scaleform_Render_RenderQueueProcessor_GetHAL(const __int64* value)
{
    return *value;
}

// @f4 0x14232d030  Scaleform/render/Render_Primitive.h:684
namespace ns_Scaleform_Render_PrimitiveFill_GetHashValue {
// Scaleform::Render::PrimitiveFill::GetHashValue
// v11: read the two adjacent 32-bit fields through a pointer

namespace Scaleform { namespace Render {

struct PrimitiveFill {
    uint64_t field00;        // +0x00
    uint64_t field08;        // +0x08
    uint32_t field10;        // +0x10
    uint32_t field14;        // +0x14
    uint8_t  field18;        // +0x18
    uint8_t  field19;        // +0x19
    uint64_t field20;        // +0x20
    uint64_t field28;        // +0x28
    const uint32_t* field30; // +0x30
    uint64_t GetHashValue() const;
};

uint64_t PrimitiveFill::GetHashValue() const {
    const uint32_t* words = &field10;
    uint64_t result = ((uint32_t)(field18 ^ (field19 << 2)) << 2);
    result ^= *field30;
    result ^= field20 >> 2;
    result ^= words[1];
    result ^= field28;
    result ^= words[0];
    return result;
}

} }
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetHashValue

// @f4 0x14232d070  Scaleform/render/Render_Primitive.h:571
namespace ns_Scaleform_Render_PrimitiveFillData_GetHashValue {
struct PrimitiveFillData {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint16_t unk0a;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" uint64_t Scaleform_Render_PrimitiveFillData_GetHashValue(PrimitiveFillData* self)
{
    uint32_t a = self->unk08;
    uint32_t b = self->unk09;
    uint64_t* p20 = self->unk20;
    uint32_t v20 = *p20;
    uint64_t v10 = self->unk10;
    uint32_t v04 = self->unk04;
    uint64_t v = (uint64_t)((a ^ (b << 2)) << 2);
    v ^= (uint64_t)v20;
    v ^= v10 >> 2;
    v ^= v04;
    v ^= self->unk18;
    v ^= self->unk00;
    return v;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_GetHashValue

// @f4 0x14232d0b0  Scaleform/kernel/sf_list.h:146
__int64 Scaleform_List_GetLast_PrimitiveBatch(const __int64* value)
{
    return *value;
}

// @f4 0x14232d0c0  Scaleform/render/Render_Primitive.cpp:331
// One row of a byte lookup table; a zero key ends the table and holds the default result.
struct ByteLookupEntry {
    uint8_t key;
    uint8_t subKey;
    uint8_t flags;
    uint8_t result;
};

extern ByteLookupEntry FillTypeMergeTable[];

// src: reasoned name (finds the row matching key and flags, the subkey only counting when flag 2 is set)
uint8_t Scaleform_Render_GetMergedFillType(unsigned int key, unsigned int subKey, unsigned int flags)
{
    ByteLookupEntry* entry = FillTypeMergeTable;
    do {
        if (entry->key == key && flags == entry->flags && (entry->subKey == subKey || !(flags & 2)))
            break;
        ++entry;
    } while (entry->key);
    return entry->result;
}

// @f4 0x14232d110  Scaleform/render/Render_Primitive.h:290
namespace ns_Scaleform_Render_MeshBase_GetMeshGenFlags {
struct MeshBase {
    char m_pad[0x98];
    int m_value;
    int GetMeshGenFlags();
};

int MeshBase::GetMeshGenFlags() { return m_value; }
}   // namespace ns_Scaleform_Render_MeshBase_GetMeshGenFlags

// @f4 0x14232d120  Scaleform/render/Render_Gradients.h:172
namespace ns_Scaleform_Render_GradientImage_GetMorphRatio {
struct GradientImage {
    char m_pad[0x40];
    float MorphRatio;
    float GetMorphRatio();
};

float GradientImage::GetMorphRatio() { return MorphRatio; }
}   // namespace ns_Scaleform_Render_GradientImage_GetMorphRatio

// @f4 0x14232d130  Scaleform/render/Render_Gradients.h:81
namespace ns_Scaleform_Render_GradientData_GetMorphTo {
// Owner of an 8-byte pointer at 0x28; the class is not identified yet.
class GradientData {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* pRecords;
    void* unk20;
    void* pMorphTo;

    void* Scaleform_Render_GradientData_GetMorphTo();
};

// Returns the pointer stored at 0x28.
void* GradientData::Scaleform_Render_GradientData_GetMorphTo()
{
    return pMorphTo;
}
}   // namespace ns_Scaleform_Render_GradientData_GetMorphTo

// @f4 0x14232d140  Scaleform/render/Render_Primitive.h:1114
namespace ns_Scaleform_Render_PrimitiveBatch_GetPrev {
struct PrimitiveBatch
{
    uint64_t value; // 0x00
    uint64_t GetPrev() const;
};

// Returns the 64-bit field at offset 0x0.
uint64_t PrimitiveBatch::GetPrev() const
{
    return value;
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_GetPrev

// @f4 0x14232d150  Scaleform/render/Render_Primitive.h:1402
namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_GetProjectionMatrix3D {
struct ProjectionMatrix3DPrimitive {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    char value20;
    void* GetProjectionMatrix3D();
};

void* ProjectionMatrix3DPrimitive::GetProjectionMatrix3D() {
    return &value20;
}
}   // namespace ns_Scaleform_Render_ProjectionMatrix3DPrimitive_GetProjectionMatrix3D

// @f4 0x14232d160  Scaleform/render/Render_Primitive.h:281
namespace ns_Scaleform_Render_MeshBase_GetProvider {
struct MeshBase {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* value58;
    void* GetProvider();
};

void* MeshBase::GetProvider() {
    return value58;
}
}   // namespace ns_Scaleform_Render_MeshBase_GetProvider

// @f4 0x14232d170  Scaleform/kernel/SF_RefCount.h:530
__int64 Scaleform_Ptr_Scaleform_Render_Texture_GetPtr(const __int64* value)
{
    return *value;
}

// @f4 0x14232d180  Scaleform/render/Render_Queue.h:215
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int Scaleform_Render_RenderQueueProcessor_GetQueueEmitFilter(const Record* record)
{
    return record->unk30;
}

// @f4 0x14232d190  Scaleform/kernel/sf_array.h:451
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_ArrayBase_GetSize_Matrix2x4(Getter* self) {
    return self->value08;
}

// @f4 0x14232d1a0  Scaleform/render/render_containers.h:1299
__int64 Scaleform_Render_ArrayReserveLH_Mov_GetSize_MeshCacheItem(const __int64* value)
{
    return *value;
}

// @f4 0x14232d1b0  Scaleform/render/Render_Primitive.cpp:63
struct ShaderPass;
int32_t Scaleform_Render_MeshCacheItem_GetUseStatus(ShaderPass* pass);

struct PassList {
    int32_t Scaleform_Render_Mesh_GetUseStatus();

    uint8_t unk00[0xa0];
    uint64_t count;
    ShaderPass* passes[2];
};

// The highest priority among the passes.
int32_t PassList::Scaleform_Render_Mesh_GetUseStatus() {
    int32_t best = 0;
    uint64_t total = count;
    ShaderPass** items = total > 2 ? *reinterpret_cast<ShaderPass***>(passes) : passes;
    for (uint64_t i = 0; i < total; ++i) {
        int32_t priority = Scaleform_Render_MeshCacheItem_GetUseStatus(items[i]);
        if (priority > best) {
            best = priority;
        }
    }
    return best;
}

// @f4 0x14232d280  Scaleform/render/Render_Vertex.h:215
namespace ns_Scaleform_Render_VertexFormat_HasUsage {
// src: PC_PDB_2019 0x14232d280

namespace Scaleform { namespace Render {

enum VertexElementType : int;

struct VertexElement
{
    uint32_t unk00;
    uint32_t Data;
};

class VertexFormat
{
public:
    uint32_t Size;
    VertexElement* pElements;
    void* pSysFormat;

    bool HasUsage(VertexElementType usage) const;
};

bool VertexFormat::HasUsage(VertexElementType usage) const
{
    VertexElement* e = pElements;
    uint32_t data = e->Data;
    if (data != 0)
    {
loop:
        if ((data & 0xF00) == (uint32_t)usage)
            goto found;
        data = e[1].Data;
        ++e;
        if (data != 0)
            goto loop;
        e = 0;
    }
    else
    {
        e = 0;
    }
found:
    return e != 0;
}

} }
}   // namespace ns_Scaleform_Render_VertexFormat_HasUsage

// @f4 0x14232d2b0  Scaleform/render/Render_Primitive.h:1376
struct ViewMatrix3DPrimitive {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    unsigned char bHasViewMatrix;
    unsigned char HasViewMatrix3D();
};

unsigned char ViewMatrix3DPrimitive::HasViewMatrix3D() {
    return bHasViewMatrix;
}

// @f4 0x14232d2c0  Scaleform/render/Render_Primitive.h:1059
namespace ns_Scaleform_Render_PrimitiveBatch_Init {
struct PrimitiveBatch;

struct PrimitiveBatch
{
	char pad00[0x20];
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned char u38;
	char pad39[0x7];
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
    void Init(unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4);
};

void PrimitiveBatch::Init(unsigned __int64 p, unsigned int type, unsigned int meshIndex, unsigned int meshCount)
{
	u28 = (unsigned int)type;
	u40 = p;
	u20 = 0;
	u30 = 0;
	u38 = 0;
	u4c = (unsigned int)meshIndex;
	u48 = (unsigned int)meshCount;
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_Init

// @f4 0x14232d750  Scaleform/render/Render_Primitive.cpp:990
namespace ns_Scaleform_Render_CacheablePrimitive_Insert {
struct CacheablePrimitive;

struct CacheablePrimitive
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    void Insert();
};

void Scaleform_ArrayBase_InsertAt_MatrixPoolImpl(void*);

void CacheablePrimitive::Insert()
{
    Scaleform_ArrayBase_InsertAt_MatrixPoolImpl(&m30);
}
}   // namespace ns_Scaleform_Render_CacheablePrimitive_Insert

// @f4 0x14232d760  Scaleform/render/Render_Primitive.cpp:932
namespace ns_Scaleform_Render_MaskPrimitive_Insert {
struct MaskPrimitive;

struct MaskPrimitive
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void Insert();
};

void Scaleform_ArrayBase_InsertAt_MatrixPoolImpl(void*);

void MaskPrimitive::Insert()
{
    Scaleform_ArrayBase_InsertAt_MatrixPoolImpl(&m18);
}
}   // namespace ns_Scaleform_Render_MaskPrimitive_Insert

// @f4 0x14232d770  Scaleform/render/Render_Primitive.cpp:506
namespace ns_Scaleform_Render_Primitive_Insert {
struct Batch {
    __int64 m0; // +0x0
    __int64 m8; // +0x8
    __int64 m10; // +0x10
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    int m28; // +0x28
};
struct HAL {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual __int64 s62();
};
struct MemoryHeap {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual __int64 s14(__int64, int, int);
};

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern unsigned char Primitive_Insert[];
void Scaleform_RefCountImpl_AddRef(__int64);
unsigned char Scaleform_RefCountImpl_Release(__int64);
unsigned char Scaleform_ArrayBase_InsertAt_Primitive(__int64, __int64, __int64);
unsigned char Scaleform_Render_MatrixPoolImpl_DataHeader_Release(__int64);

unsigned char Scaleform_Render_Primitive_Insert(__int64 self, unsigned int index, __int64 pmesh, __int64 m)
{
    struct { __int64 q[2]; } e;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned int v1016;
    __int64 v1021;
    __int64 v1030;
    __int64 v1031;
    __int64 v1036;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    unsigned int v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1053;
    __int64 v1054;
    unsigned int v1055;
    __int64 v1060;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    __int64 v1072;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    unsigned char v1105;
    __int64 v1114;
    __int64 v1127;
    __int64 v1128;
    unsigned char v1145;
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 48));
    v1009 = (__int64)((__int64)(self));
    v1010 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 24));
    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
    v1012 = (__int64)((__int64)(m));
    v1013 = (__int64)((__int64)(pmesh));
    v1014 = (unsigned int)((unsigned int)(index));
    v1015 = (unsigned int)((unsigned int)0);
    v1016 = (unsigned int)((unsigned int)0);
    v1021 = (__int64)((HAL*)(v1010))->s62();
    v1030 = (__int64)(v1021 + (__int64)8);
    v1031 = (__int64)(*(__int64*)((char*)(v1021) + 8));
    v1036 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1031) + 16)))((__int64)(v1030));
    v1045 = (__int64)(v1036);
    LocalL:;
    if (v1016 == (unsigned int)(v1014)) {
        if (v1015 != (__int64)0) {
            if ((int)*(int*)((char*)(v1015) + 40) == (int)3) goto LCopy;
        }
        v1046 = (__int64)(v1009 + (__int64)40);
        if (v1008 == v1046) goto LType;
        if ((int)*(int*)((char*)(v1008) + 40) != (int)3) goto LType;
    }
    v1047 = (__int64)(v1009 + (__int64)40);
    if (v1008 == v1047) goto L14232d8c7;
    v1048 = (unsigned int)(*(int*)((char*)(v1008) + 72));
    v1049 = (unsigned int)((unsigned int)(v1014));
    v1050 = (unsigned int)(v1049 - v1016);
    if (v1050 < v1048) goto L14232d868;
    v1015 = (__int64)(v1008);
    v1008 = (__int64)(*(__int64*)((char*)(v1008) + 8));
    v1016 = (unsigned int)(v1016 + v1048);
    goto LocalL;
    LCopy:;
    *(int*)((char*)(v1015) + 72) += (int)1;
    goto L14232d8c7;
    LType:;
    v1051 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
    v1052 = (unsigned int)((unsigned int)0);
    v1053 = (__int64)(v1009);
    v1054 = (__int64)(*(__int64*)((char*)(v1051)));
    v1055 = (unsigned int)(v1052 + (unsigned int)80);
    v1060 = (__int64)((MemoryHeap*)(v1051))->s14((__int64)(v1053), (int)((int)(v1055)), (int)((int)(v1052)));
    *(__int64*)((char*)(v1060) + 32) = (__int64)((__int64)0);
    *(int*)((char*)(v1060) + 40) = (int)((int)3);
    *(__int64*)((char*)(v1060) + 48) = (__int64)((__int64)0);
    *(unsigned char*)((char*)(v1060) + 56) = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)(v1060) + 64) = (__int64)(v1009);
    *(int*)((char*)(v1060) + 72) = (int)((int)1);
    *(int*)((char*)(v1060) + 76) = (int)(v1016);
    v1069 = (__int64)(*(__int64*)((char*)(v1008) + 8));
    v1070 = (__int64)(*(__int64*)((char*)(v1069)));
    *(__int64*)((char*)(v1060) + 8) = (__int64)(v1070);
    v1071 = (__int64)(*(__int64*)((char*)(v1008)));
    *(__int64*)((char*)(v1060)) = (__int64)(v1071);
    v1072 = (__int64)(*(__int64*)((char*)(v1008)));
    *(__int64*)((char*)(v1072) + 8) = (__int64)(v1060);
    *(__int64*)((char*)(v1008)) = (__int64)(v1060);
    goto L14232d8c7;
    L14232d868:;
    *(int*)((char*)(v1008) + 72) += (int)1;
    v1073 = (unsigned int)(*(int*)((char*)(v1008) + 72));
    if ((int)*(int*)((char*)(v1008) + 40) == (int)2) {
        v1074 = (__int64)(*(__int64*)((char*)(v1009) + 64));
        v1075 = (unsigned int)(v1016);
        v1076 = (__int64)(v1075 + v1075);
        if ((__int64)*(__int64*)((char*)(v1074) + (v1076)*8 + 8) == v1013) {
            if (v1073 <= (unsigned int)*(int*)((char*)(v1045) + 48)) goto L14232d8c7;
        }
    }
    Batch* batch = (Batch*)v1008;
    (&batch->m28)[0] = (int)((int)3);
    if ((&batch->m20)[0] != (__int64)0) {
        v1077 = (__int64)(*(__int64*)((char*)(v1008) + 16));
        v1078 = (__int64)(*(__int64*)((char*)(v1008) + 24));
        *(__int64*)((char*)(v1077) + 8) = (__int64)(v1078);
        v1079 = (__int64)(*(__int64*)((char*)(v1008) + 24));
        v1080 = (__int64)(*(__int64*)((char*)(v1008) + 16));
        *(__int64*)((char*)(v1079)) = (__int64)(v1080);
        *(__int64*)((char*)(v1008) + 16) = (__int64)((__int64)(-1));
        *(__int64*)((char*)(v1008) + 24) = (__int64)((__int64)(-1));
        *(__int64*)((char*)(v1008) + 32) = (__int64)((__int64)0);
    }
    L14232d8c7:;
    v1081 = (__int64)(*(__int64*)((char*)(v1012)));
    v1082 = (__int64)((__int64)Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle);
    *(__int64*)((char*)((__int64)&e)) = (__int64)(v1081);
    if (v1081 != v1082) {
        v1083 = (__int64)(*(__int64*)((char*)(v1081)));
        *(int*)((char*)(v1083) + 8) += (int)1;
    }
    if (v1013 != (__int64)0) {
        v1084 = (__int64)(v1013);
        Scaleform_RefCountImpl_AddRef((__int64)(v1084));
    }
    v1098 = (__int64)(v1009 + (__int64)64);
    v1099 = (__int64)((__int64)&e);
    v1100 = (__int64)(v1014);
    *(__int64*)((char*)((__int64)&e) + 8) = (__int64)(v1013);
    v1105 = (unsigned char)Scaleform_ArrayBase_InsertAt_Primitive((__int64)(v1098), (__int64)(v1100), (__int64)(v1099));
    if ((unsigned int)(v1014) < (unsigned int)*(int*)((char*)(v1009) + 88)) {
        *(int*)((char*)(v1009) + 88) = (int)((unsigned int)(v1014));
    }
    v1114 = (__int64)(*(__int64*)((char*)((__int64)&e) + 8));
    *(int*)Primitive_Insert = (int)((int)(*(int*)Primitive_Insert) + (int)1);
    if (v1114 != (__int64)0) {
        v1105 = (unsigned char)Scaleform_RefCountImpl_Release((__int64)(v1114));
    }
    v1127 = (__int64)(*(__int64*)((char*)((__int64)&e)));
    if (v1127 != v1082) {
        v1128 = (__int64)(*(__int64*)((char*)(v1127)));
        v1105 = (unsigned char)Scaleform_Render_MatrixPoolImpl_DataHeader_Release((__int64)(v1128));
    }
    v1145 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1145);
}
}   // namespace ns_Scaleform_Render_Primitive_Insert

// @f4 0x14232da40  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_MatrixPoolImpl {
struct Counted
{
    char pad00[8];
    uint32_t refCount;          // 0x08
};

extern Counted* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;    // shared empty handle slot

// Reference-counting handle; points at a slot holding the counted object.
struct HMatrix
{
    Counted** slot;

    HMatrix() throw() : slot(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {}
    HMatrix(const HMatrix& other) throw() : slot(other.slot)
    {
        if (slot != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            ++(*slot)->refCount;
    }
};

struct HandleArray
{
    HMatrix* data;     // 0x00
    size_t size;                // 0x08

    void Scaleform_ArrayBase_InsertAt_MatrixPoolImpl(size_t index, const HMatrix* value);
};

void* memmove_2(void* dst, const void* src, size_t n);
void Scaleform_ArrayDataBase_ResizeNoConstruct_MatrixPoolImpl(HandleArray* self, HandleArray* same, size_t newSize);

// Inserts a copy of the handle at index, growing the array by one.
void HandleArray::Scaleform_ArrayBase_InsertAt_MatrixPoolImpl(size_t index, const HMatrix* val)
{
    size_t oldSize = size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_MatrixPoolImpl(this, this, oldSize + 1);
    size_t newSize = oldSize + 1;
    if (newSize > oldSize)
    {
        HMatrix* p = data + oldSize;
        for (size_t count = newSize - oldSize; count != 0; --count, ++p)
            new (p) HMatrix();
    }
    size_t last = size - 1;
    if (index < last)
        memmove_2(&data[index + 1], &data[index], (size - index) * sizeof(HMatrix) - sizeof(HMatrix));
    new (&data[index]) HMatrix(*val);
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_MatrixPoolImpl

// @f4 0x14232db60  Scaleform/render/Render_Primitive.h:1158
// Reasoned: whether neither object (0xb8, 0x28) is set.
struct Scaleform_Render_ComplexMesh_IsEvicted_Object
{
    bool Scaleform_Render_ComplexMesh_IsEvicted() const;

    uint8_t unk00[0x28];
    void*   second; // 0x28
    uint8_t unk30[0xb8 - 0x30];
    void*   first;  // 0xb8
};

bool Scaleform_Render_ComplexMesh_IsEvicted_Object::Scaleform_Render_ComplexMesh_IsEvicted() const
{
    if (!first && !second)
        return true;
    return false;
}

// @f4 0x14232db80  Scaleform/render/Render_Primitive.h:418
// Reasoned: whether neither object (0xa0, 0x28) is set.
struct Scaleform_Render_Mesh_IsEvicted_Object
{
    bool Scaleform_Render_Mesh_IsEvicted() const;

    uint8_t unk00[0x28];
    void*   second; // 0x28
    uint8_t unk30[0xa0 - 0x30];
    void*   first;  // 0xa0
};

bool Scaleform_Render_Mesh_IsEvicted_Object::Scaleform_Render_Mesh_IsEvicted() const
{
    if (!first && !second)
        return true;
    return false;
}

// @f4 0x14232dba0  Scaleform/render/Render_Primitive.h:295
namespace ns_Scaleform_Render_MeshBase_IsEvicted {
struct MeshBase
{
    bool Scaleform_Render_MeshBase_IsEvicted() const;

    uint8_t unk00[0x28];
    void* value; // 0x28
};

// Compares the field with zero.
bool MeshBase::Scaleform_Render_MeshBase_IsEvicted() const
{
    return value == NULL;
}
}   // namespace ns_Scaleform_Render_MeshBase_IsEvicted

// @f4 0x14232dbb0  Scaleform/render/Render_Primitive.h:1098
bool Scaleform_Render_PrimitiveBatch_IsInstanced(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x28) == 0x2u;
}

// @f4 0x14232dbc0  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_ComplexMesh()
{
    return true;
}

// @f4 0x14232dbd0  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_Render_Primitive_MeshEntry_IsMovable()
{
    return true;
}

// @f4 0x14232dbe0  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_Render_Matrix2x4_float_IsMovable()
{
    return true;
}

// @f4 0x14232dbf0  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_Ptr_Scaleform_Render_Image_IsMovable()
{
    return true;
}

// @f4 0x14232dc00  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_MatrixPoolImpl()
{
    return true;
}

// @f4 0x14232dc10  Scaleform/kernel/sf_list.h:154
bool Scaleform_List_IsNull_PrimitiveBatch(const void* left, const void* right)
{
    return right == left;
}

// @f4 0x14232dc20  Scaleform/render/Render_MatrixPool.h:331
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_IsNull {
extern void* Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[]; // a vtable

// Reasoned: whether the object is of the class with this vtable.
struct HMatrix
{
    void** vtable;
    bool Scaleform_Render_MatrixPoolImpl_HMatrix_IsNull() const;
};

bool HMatrix::Scaleform_Render_MatrixPoolImpl_HMatrix_IsNull() const
{
    return vtable == Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_IsNull

// @f4 0x14232dc30  Scaleform/render/Render_Primitive.cpp:157
// src: REASONED checks the unsigned upper bound of two.
bool IsIndexAtMostTwo(uint32_t index) {
    return index <= 2;
}

// @f4 0x14232dc40  Scaleform/render/Render_Primitive.h:1097
bool Scaleform_Render_PrimitiveBatch_IsVirtual(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x28) == 0x3u;
}

// @f4 0x14232dc50  Scaleform/render/Render_Primitive.h:376
struct Scaleform_Render_MeshBase_OnEvictProviderNotify_Owner;

class Scaleform_Render_MeshBase_OnEvictProviderNotify_Listener
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Notify(Scaleform_Render_MeshBase_OnEvictProviderNotify_Owner* owner); // 0x20
};

// Reasoned: notifies the listener at 0x58, if any.
struct Scaleform_Render_MeshBase_OnEvictProviderNotify_Owner
{
    void Scaleform_Render_MeshBase_OnEvictProviderNotify();

    uint8_t                  unk00[0x58];
    Scaleform_Render_MeshBase_OnEvictProviderNotify_Listener* listener; // 0x58
};

void Scaleform_Render_MeshBase_OnEvictProviderNotify_Owner::Scaleform_Render_MeshBase_OnEvictProviderNotify()
{
    if (listener)
        listener->Notify(this);
}

// @f4 0x14232dc70  Scaleform/render/Render_Primitive.h:411
namespace ns_Scaleform_Render_Mesh_OnStagingNodeEvict {
struct Outer;

// src: reasoned (a listener notified with the owning object, slot 4)
class MeshProvider
{
public:
    virtual void Unk00();
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void OnReset(Outer* owner); // slot 4
};

// src: reasoned (the first base of the owner)
struct Head
{
    uint8_t unk00[0x10];
};

// src: reasoned (the second base of the owner, at 0x10)
struct Mesh
{
    void Scaleform_Render_Mesh_OnStagingNodeEvict();

    uint8_t             unk00[0x18];
    void*               current;  // 0x18
    uint8_t             unk20[0x28];
    MeshProvider* listener; // 0x48
    uint8_t             unk50[0x40];
    void*               pending;  // 0x90
};

// src: reasoned
struct Outer : Head, Mesh
{
};

// Clears the current item and, when nothing is pending, tells the listener.
void Mesh::Scaleform_Render_Mesh_OnStagingNodeEvict()
{
    current = NULL;
    if (!pending)
    {
        Outer* owner = static_cast<Outer*>(this);
        MeshProvider* l = listener;
        if (l)
            l->OnReset(owner);
    }
}
}   // namespace ns_Scaleform_Render_Mesh_OnStagingNodeEvict

// @f4 0x14232dca0  Scaleform/render/Render_Primitive.h:133
void Scaleform_Render_MeshStagingNode_OnStagingNodeEvict(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x18) = 0;
}

// @f4 0x14232dcb0  Scaleform/render/Render_Primitive.cpp:1069
bool IsInValueSet2_7_13_14(uint32_t value);

class EventTarget;

class StateWatcher;
class WatchedObject;

// Receives state changes.
class EventTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void OnStateChanged(WatchedObject* object, bool primary);
};

class StateWatcher {
public:
    uint32_t Scaleform_Render_BlendPrimitive_Prepare(void* unused, EventTarget** target);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t state;
};

class WatchedObject {
public:
    uint64_t unk00;
    uint64_t unk08;
};

class WatchedOwner : public WatchedObject, public StateWatcher {
};

// Tells target about the owner when the state is 0x15 (primary) or one of 2, 7, 13, 14.
uint32_t StateWatcher::Scaleform_Render_BlendPrimitive_Prepare(void* unused, EventTarget** target) {
    if (state == 0x15) {
        (*target)->OnStateChanged(static_cast<WatchedOwner*>(this), true);
    } else if (IsInValueSet2_7_13_14(state)) {
        (*target)->OnStateChanged(static_cast<WatchedOwner*>(this), false);
    }
    return 0;
}

// @f4 0x14232dd00  Scaleform/render/Render_Primitive.cpp:1024
namespace ns_Scaleform_Render_FilterPrimitive_Prepare {
typedef uint64_t (*MemberCallback_1f)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_3c)(uint64_t, uint64_t, bool);

uint32_t Scaleform_Render_FilterPrimitive_Prepare(uint64_t self, uint64_t arg2, uint64_t qp)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(qp);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value181);
    const uint64_t callResult311 = (*reinterpret_cast<const MemberCallback_1f*>(value241 + 0x250))(value181, self - 0x10);
    if (!(static_cast<uint8_t>(callResult311) == 0)) {
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(qp);
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(self + 0x40);
        const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value411);
        (*reinterpret_cast<const MemberCallback_3c*>(value531 + 0x170))(value411, self - 0x10, value441 == 0);
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_FilterPrimitive_Prepare

// @f4 0x14232dd60  Scaleform/render/Render_Primitive.h:861
// Returns zero.
int Scaleform_Render_RenderQueueItem_Interface_Prepare() { return 0; }

// @f4 0x14232dd70  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Image {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_Image(void* self, void* a, uint64_t count);

struct Cls {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayBase_PushBack_Image(Cls* self, void** val)
{
    uint64_t count = self->size + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Image(self, self, count);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *val;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vt[1])(p);
        }
        *slot = *val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Image

// @f4 0x14232ddd0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Image {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_Image(void* self, void* a, uint64_t count);

struct Cls {
    void** data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayData_PushBack_Image(Cls* self, void** val)
{
    uint64_t count = self->size + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Image(self, self, count);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *val;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vt[1])(p);
        }
        *slot = *val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Image

// @f4 0x14232de40  Scaleform/render/Render_Primitive.cpp:996
namespace ns_Scaleform_Render_CacheablePrimitive_Remove {
void* memmove_2(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

template<class T, class A, class P> struct ArrayDataBase;
template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

namespace Render {

namespace MatrixPoolImpl {
class DataHeader
{
public:
    void Release();
};

struct Handle
{
    DataHeader* pHeader;
};

extern Handle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

class HMatrix
{
public:
    ~HMatrix()
    {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->pHeader->Release();
    }
    Handle* pHandle;
};
}

}

template<class T, class A, class P>
struct ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class D>
struct ArrayBase
{
public:
    typedef Render::MatrixPoolImpl::HMatrix T;
    void RemoveMultipleAt(uint64_t index, uint64_t num)
    {
        if (Data.Size == num)
        {
            Data.ResizeNoConstruct(&Data, 0);
        }
        else
        {
            T* p = Data.Data + (index + num) - 1;
            if (num)
            {
                uint64_t i = num;
                do
                {
                    p->~T();
                    p--;
                } while (--i);
            }
            memmove_2(Data.Data + index, Data.Data + index + num, (Data.Size - index - num) * sizeof(T));
            Data.Size -= num;
        }
    }
    D Data;
};

namespace Render {

class CacheablePrimitive
{
public:
    virtual void v0();
    virtual void RemoveItem(uint64_t index);
    void Remove(uint64_t index, uint64_t count);

    char pad[0x28];
    ArrayBase<ArrayDataBase<MatrixPoolImpl::HMatrix, AllocatorLH<MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy> > PrimitiveArea;
};

// src: PC_PDB_2019 0x14232de40
void CacheablePrimitive::Remove(uint64_t index, uint64_t count)
{
    for (uint64_t i = index; i < count; i++)
        RemoveItem(i);
    PrimitiveArea.RemoveMultipleAt(index, count);
}

}}
}   // namespace ns_Scaleform_Render_CacheablePrimitive_Remove

// @f4 0x14232df20  Scaleform/render/Render_Primitive.cpp:936
namespace ns_Scaleform_Render_MaskPrimitive_Remove {
struct MaskPrimitive;

struct MaskPrimitive
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void Remove();
};

void Scaleform_ArrayBase_RemoveMultipleAt_MatrixPoolImpl(void*);

void MaskPrimitive::Remove()
{
    Scaleform_ArrayBase_RemoveMultipleAt_MatrixPoolImpl(&m18);
}
}   // namespace ns_Scaleform_Render_MaskPrimitive_Remove

// @f4 0x14232df30  Scaleform/render/Render_Primitive.cpp:588
namespace ns_Scaleform_Render_Primitive_Remove {
struct MeshCacheItemUseNode {
    MeshCacheItemUseNode* pPrev;
    MeshCacheItemUseNode* pNext;
};

struct PrimitiveBatch {
    PrimitiveBatch* pPrev;        // +0x00
    PrimitiveBatch* pNext;        // +0x08
    MeshCacheItemUseNode cacheNode;  // +0x10
    void* pCacheItem;                // +0x20
    uint32_t Type;                   // +0x28
    uint8_t pad2C[0x1C];
    uint32_t MeshCount;              // +0x48

    void ClearCacheItem() {
        if (pCacheItem) {
            cacheNode.pPrev->pNext = cacheNode.pNext;
            cacheNode.pNext->pPrev = cacheNode.pPrev;
            cacheNode.pPrev = (MeshCacheItemUseNode*)-1;
            cacheNode.pNext = (MeshCacheItemUseNode*)-1;
            pCacheItem = 0;
        }
    }
};

struct MemoryHeap {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* p); // +0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_RemoveMultipleAt_Primitive(void* meshes, uint64_t index, uint64_t count);

struct Primitive {
    uint8_t pad00[0x28];
    PrimitiveBatch* pPrev; // +0x28 (sentinel head)
    PrimitiveBatch* pNext; // +0x30
    uint8_t pad38[0x08];
    uint8_t Meshes[0x18];     // +0x40
    uint32_t ModifyIndex;     // +0x58

    void Remove(uint32_t index, uint32_t count);
};

void Primitive::Remove(uint32_t index, uint32_t count)
{
    PrimitiveBatch* b = pNext;
    uint32_t remaining = count;
    uint32_t pos = 0;

    do {
        uint32_t bCount = b->MeshCount;
        if (index - pos < bCount) {
            if (index == pos) {
                if (remaining < bCount) {
                    b->MeshCount -= remaining;
                    if (b->Type != 2) {
                        b->Type = 3;
                        b->ClearCacheItem();
                    }
                    break;
                }
                PrimitiveBatch* del = b;
                remaining -= bCount;
                b = del->pNext;
                del->pPrev->pNext = del->pNext;
                del->pNext->pPrev = del->pPrev;
                del->pPrev = (PrimitiveBatch*)-1;
                del->pNext = (PrimitiveBatch*)-1;
                del->ClearCacheItem();
                Scaleform_Memory_pGlobalHeap->Free(del);
                continue;
            } else {
                uint32_t cut = (remaining > (b->MeshCount - (index - pos))) ? (b->MeshCount - (index - pos)) : remaining;
                b->MeshCount = bCount - cut;
                if (b->Type != 2) {
                    b->Type = 3;
                    b->ClearCacheItem();
                }
                remaining -= cut;
                pos += b->MeshCount;
                b = b->pNext;
            }
        } else {
            pos += bCount;
            b = b->pNext;
        }
    } while (remaining != 0 && b != (PrimitiveBatch*)&pPrev);

    Scaleform_ArrayBase_RemoveMultipleAt_Primitive(Meshes, index, count);
    if (index < ModifyIndex) {
        ModifyIndex = index;
    }
}
}   // namespace ns_Scaleform_Render_Primitive_Remove

// @f4 0x14232e0e0  Scaleform/render/Render_Primitive.cpp:737
namespace ns_Scaleform_Render_PrimitiveBatch_RemoveAndFree {
struct Allocator;

struct ListNode
{
    ListNode* prev;
    ListNode* next;
};

struct PrimitiveBatch
{
    ListNode* headA;
    ListNode* tailA;
    ListNode* headB;
    ListNode* tailB;
    uint64_t countB;
    void RemoveAndFree();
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
    virtual void unk60(PrimitiveBatch* object);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

static inline void unlinkList(ListNode** head, ListNode** tail)
{
    (*head)->next = *tail;
    (*tail)->prev = *head;
    *head = (ListNode*)-1;
    *tail = (ListNode*)-1;
}

void PrimitiveBatch::RemoveAndFree()
{
    unlinkList(&headA, &tailA);

    if (countB != 0)
    {
        unlinkList(&headB, &tailB);
        countB = 0;
    }

    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(this);
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_RemoveAndFree

// @f4 0x14232e150  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_Primitive {
extern "C" void *memmove(void *dst, const void *src, size_t count);
extern void Scaleform_ConstructorMov_DestructArray_Primitive(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Primitive(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_RemoveMultipleAt_Primitive(int64_t *self,int64_t index,int64_t num)
{
  if (self[1] == num) {
    Scaleform_ArrayDataBase_ResizeNoConstruct_Primitive((uint64_t)(self), (uint64_t)(self), (uint64_t)(0));
    return;
  }
  Scaleform_ConstructorMov_DestructArray_Primitive((uint64_t)(*self + index * 0x10), (uint64_t)(num));
  memmove((void *)(*self + index * 0x10), (const void *)((index + num) * 0x10 + *self), (size_t)(((self[1] - index) - num) * 0x10));
  self[1] -= num;
  return;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_Primitive

// @f4 0x14232e1f0  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_MatrixPoolImpl {
extern "C" void* memmove_2(void* dst, const void* src, size_t size);
extern uint64_t Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

namespace Render {
namespace MatrixPoolImpl {

struct DataHeader
{
    void Release();
};

void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(DataHeader* self);

struct MatrixHeader
{
    DataHeader* pData;
};

class HMatrix
{
public:
    MatrixHeader* pHeader;

    ~HMatrix()
    {
        if (pHeader != reinterpret_cast<MatrixHeader*>(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle))
        {
            Scaleform_Render_MatrixPoolImpl_DataHeader_Release(pHeader->pData);
        }
    }
};

}
}

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_MatrixPoolImpl(void* self, const void* pheapAddr, uint64_t newSize);

template <class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
{
};

template <class ArrayDataType>
class ArrayBase
{
public:
    ArrayDataType Data;

    void RemoveMultipleAt(uint64_t index, uint64_t num);
};

// src: PC_PDB_2019 0x14232e1f0
template <>
void ArrayBase<ArrayData<Render::MatrixPoolImpl::HMatrix, AllocatorLH<Render::MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy> >::RemoveMultipleAt(uint64_t index, uint64_t num)
{
    if (Data.Size == num)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_MatrixPoolImpl(&Data, &Data, 0);
        return;
    }

    Render::MatrixPoolImpl::HMatrix* p = Data.Data + index + num - 1;
    for (uint64_t i = 0; i < num; ++i, --p)
    {
        p->~HMatrix();
    }

    memmove_2(Data.Data + index, Data.Data + index + num, (Data.Size - index - num) * sizeof(Render::MatrixPoolImpl::HMatrix));
    Data.Size -= num;
}

}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_MatrixPoolImpl

// @f4 0x14232e370  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ComplexMesh {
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
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
class PrimitiveFill;

struct VertexFormat;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
namespace Render {
class ComplexMesh
{
public:
    struct FillRecord
    {
        Scaleform::Ptr<Scaleform::Render::PrimitiveFill> pFill;
        const Scaleform::Render::VertexFormat* pFormats[2];
        unsigned int IndexOffset;
        unsigned int IndexCount;
        unsigned __int64 VertexByteOffset;
        unsigned int VertexCount;
        unsigned int FillMatrixIndex[2];
        unsigned int MergeFlags;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14232e370
template <>
void ArrayDataBase<Scaleform::Render::ComplexMesh::FillRecord, AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::ComplexMesh::FillRecord, 2> Allocator;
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
            Data = (Scaleform::Render::ComplexMesh::FillRecord*)Allocator::Realloc(Data, sizeof(Scaleform::Render::ComplexMesh::FillRecord) * newCapacity);
        } else {
            Data = (Scaleform::Render::ComplexMesh::FillRecord*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::ComplexMesh::FillRecord) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ComplexMesh

// @f4 0x14232e410  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Primitive {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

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
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace Render { namespace Primitive { struct MeshEntry { char pad[16]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x14232e410
template void ArrayDataBase<Render::Primitive::MeshEntry, AllocatorLH<Render::Primitive::MeshEntry, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Primitive

// @f4 0x14232e4b0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Matrix2x4 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace Render { template <class T> struct Matrix2x4 { char data[32]; }; }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14232e4b0
	template <>
	void ArrayDataBase<Render::Matrix2x4<float>, AllocatorLH<Render::Matrix2x4<float>, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<Render::Matrix2x4<float>, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::Matrix2x4<float>*)Alloc::Realloc(Data, sizeof(Render::Matrix2x4<float>) * capacity);
			else
				Data = (Render::Matrix2x4<float>*)Alloc::Alloc(pheapAddr, sizeof(Render::Matrix2x4<float>) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Matrix2x4

// @f4 0x14232e550  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Image {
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
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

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
namespace Render {
class Image;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14232e550
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Image>, AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::Render::Image>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::Render::Image>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::Render::Image>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::Render::Image>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::Render::Image>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Image

// @f4 0x14232e5f0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_MatrixPoolImpl {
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
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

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
namespace Render {
class MatrixPoolImpl
{
public:
    struct EntryHandle;

    class HMatrix
    {
        EntryHandle* pHandle;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14232e5f0
template <>
void ArrayDataBase<Scaleform::Render::MatrixPoolImpl::HMatrix, AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::MatrixPoolImpl::HMatrix, 2> Allocator;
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
            Data = (Scaleform::Render::MatrixPoolImpl::HMatrix*)Allocator::Realloc(Data, sizeof(Scaleform::Render::MatrixPoolImpl::HMatrix) * newCapacity);
        } else {
            Data = (Scaleform::Render::MatrixPoolImpl::HMatrix*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::MatrixPoolImpl::HMatrix) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_MatrixPoolImpl

// @f4 0x14232e690  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_ComplexMesh {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexMesh(void* self, void* a, uint64_t count);

struct Cls {
    uint8_t* data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayBase_Resize_ComplexMesh(Cls* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexMesh(self, self, newSize);
    if (newSize > oldSize) {
        uint8_t* p = self->data + oldSize * 0x38;
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    *reinterpret_cast<uint64_t*>(p) = 0;
                }
                p += 0x38;
            } while (--count);
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_ComplexMesh

// @f4 0x14232e710  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ComplexMesh {
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexMesh(void* self, void* a, uint64_t count);

struct Cls {
    uint8_t* data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayData_Resize_ComplexMesh(Cls* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ComplexMesh(self, self, newSize);
    if (newSize > oldSize) {
        uint8_t* p = self->data + oldSize * 0x38;
        uint64_t count = newSize - oldSize;
        if (count != 0) {
            do {
                if (p != nullptr) {
                    *reinterpret_cast<uint64_t*>(p) = 0;
                }
                p += 0x38;
            } while (--count);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_ComplexMesh

// @f4 0x14232e780  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Primitive {
struct MeshEntry
{
    void* unknown000;
    uint64_t unknown008;
};

struct Object
{
    MeshEntry* entries;
    uint64_t count;
};

extern unsigned char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

void Scaleform_ArrayDataBase_ResizeNoConstruct_Primitive(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_Primitive(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Primitive(object, object, newSize);
    if (newSize > oldCount)
    {
        MeshEntry* entry = object->entries + oldCount;
        newSize -= oldCount;
        while (newSize != 0)
        {
            if (entry)
            {
                entry->unknown000 = &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
                entry->unknown008 = 0;
            }
            ++entry;
            --newSize;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Primitive

// @f4 0x14232e7f0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Matrix2x4 {
namespace Scaleform {
namespace Render {

// src: PDB 1.10.155 (Scaleform::Render::Matrix2x4<float>)
template <class T>
class Matrix2x4 {
public:
    Matrix2x4() {
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
    }
    T m[2][4];
};

} // namespace Render

// src: PDB 1.10.155
template <class T, int N>
struct AllocatorLH {
};

// src: PDB 1.10.155
struct ArrayDefaultPolicy {
};

// src: PDB 1.10.155 (Scaleform::ArrayDataBase)
template <class T, class A, class P>
class ArrayDataBase {
public:
    void Reserve(const void* p, size_t n);

    void* data;
    size_t size;
    size_t capacity;
};

} // namespace Scaleform

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

// src: PDB 1.10.155
void Scaleform_ArrayData_Resize_Matrix2x4(Scaleform::ArrayDataBase<
                       Scaleform::Render::Matrix2x4<float>,
                       Scaleform::AllocatorLH<Scaleform::Render::Matrix2x4<float>, 2>,
                       Scaleform::ArrayDefaultPolicy>* self,
                   size_t newSize)
{
    typedef Scaleform::Render::Matrix2x4<float> Matrix;

    size_t oldSize = self->size;
    if (newSize < oldSize) {
        if (newSize < self->capacity / 2)
            self->Reserve(self, newSize);
    } else {
        if (newSize > self->capacity)
            self->Reserve(self, newSize + newSize / 4);
    }

    self->size = newSize;

    if (newSize > oldSize) {
        Matrix* p = static_cast<Matrix*>(self->data) + oldSize;
        size_t count = newSize - oldSize;
        for (size_t i = 0; i < count; ++i) {
            if (p)
                new (p) Matrix();
            ++p;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_Matrix2x4

// @f4 0x14232e890  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_MatrixPoolImpl {
struct ScriptValue;
extern ScriptValue Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;

struct ScriptValueArray
{
    ScriptValue** values;
    size_t count;
    size_t capacity;

    void Scaleform_ArrayData_Resize_MatrixPoolImpl(size_t newCount);
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_MatrixPoolImpl(ScriptValueArray* array, ScriptValueArray* storage, size_t count);

void ScriptValueArray::Scaleform_ArrayData_Resize_MatrixPoolImpl(size_t newSize)
{
    size_t oldCount = count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_MatrixPoolImpl(this, this, newSize);
    if (newSize > oldCount)
    {
        ScriptValue** slot = values + oldCount;
        for (size_t remaining = newSize - oldCount; remaining; --remaining, ++slot)
        {
            new (slot) ScriptValue*(&Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_MatrixPoolImpl

// @f4 0x14232e9c0  Scaleform/kernel/sf_array.h:176
uint64_t Scaleform_ArrayDataBase_Reserve_Primitive(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_ConstructorMov_DestructArray_Primitive(uint64_t, uint64_t);

void Scaleform_ArrayDataBase_ResizeNoConstruct_Primitive(uint64_t self, uint64_t pheapAddr, uint64_t newSize)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(newSize >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t callResult1 = Scaleform_ConstructorMov_DestructArray_Primitive(((newSize << 4) + value2), (value1 - newSize));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        if (!(newSize >= (value4 >> 1))) {
            Scaleform_ArrayDataBase_Reserve_Primitive(self, pheapAddr, newSize);
            *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
            return;
        }
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(newSize <= value2)) {
        const uint64_t callResult1 = Scaleform_ArrayDataBase_Reserve_Primitive(self, pheapAddr, ((newSize >> 2) + newSize));
        *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = newSize;
    return;
}

// @f4 0x14232ea60  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Matrix2x4 {
// The storage of a growable array: its elements, their count and the capacity.
struct ArrayData {
    void Scaleform_ArrayDataBase_Reserve_Matrix2x4(const void* heapAddress, size_t newCapacity);
    void Scaleform_ArrayDataBase_ResizeNoConstruct_Matrix2x4(const void* heapAddress, size_t newSize);

    void* data;
    size_t size;
    size_t capacity;
};

// Changes the element count without building or destroying elements. Shrinking below half the capacity gives the
// spare storage back; growing past the capacity reserves a quarter more than asked for.
void ArrayData::Scaleform_ArrayDataBase_ResizeNoConstruct_Matrix2x4(const void* pheapAddr, size_t newSize)
{
    if (newSize < size) {
        if (newSize < (capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Matrix2x4(pheapAddr, newSize);
        }
    } else if (newSize > capacity) {
        Scaleform_ArrayDataBase_Reserve_Matrix2x4(pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Matrix2x4

// @f4 0x14232eac0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Image {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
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

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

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
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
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

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
class Image
{
public:
    virtual void vf00();
    virtual void AddRef();
    virtual void Release();
};
}

// src: PC_PDB_2019 0x14232eac0
template void ArrayDataBase<Ptr<Render::Image>, AllocatorLH<Ptr<Render::Image>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Image

// @f4 0x14232eb70  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_MatrixPoolImpl {
namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
namespace MatrixPoolImpl {

class DataHeader
{
public:
    void Release() throw();
};

struct EntryHandle
{
    DataHeader* pHeader;
};

}
}

extern Render::MatrixPoolImpl::EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;      // null handle

namespace Render {
namespace MatrixPoolImpl {

class HMatrix
{
public:
    ~HMatrix() throw()
    {
        if (pHandle != &Scaleform::Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->pHeader->Release();
    }
    EntryHandle* pHandle;
};

}
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x14232eb70
template<>
void ArrayDataBase<Render::MatrixPoolImpl::HMatrix, AllocatorLH<Render::MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
{
    if (newSize < Size)
    {
        uint64_t count = Size - newSize;
        Render::MatrixPoolImpl::HMatrix* p = Data + newSize - 1 + count;
        for (uint64_t n = count; n != 0; --n)
        {
            p->~HMatrix();
            --p;
        }
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_MatrixPoolImpl

// @f4 0x14232ec40  Scaleform/render/Render_Primitive.cpp:974
namespace ns_Scaleform_Render_CacheablePrimitive_SetCacheResults {
struct RenderBuffer
{
    virtual ~RenderBuffer();
    virtual void Retain();
    virtual void Release();
};

struct ResourceSlot
{
    RenderBuffer* resource;

    void Replace(RenderBuffer* incoming)
    {
        if (incoming)
            incoming->Retain();
        if (resource)
            resource->Release();
        resource = incoming;
    }

    void Reset()
    {
        if (resource)
            resource->Release();
        resource = 0;
    }
};

struct CacheablePrimitive
{
    virtual ~CacheablePrimitive();
    virtual void ResetState(uint32_t flags);

    uint64_t ownerState[2];
    uint32_t Caching;
    ResourceSlot slots[2];

    void Scaleform_Render_CacheablePrimitive_SetCacheResults(uint32_t newMode, const ResourceSlot* source, uint32_t count);
};

void CacheablePrimitive::Scaleform_Render_CacheablePrimitive_SetCacheResults(uint32_t state, const ResourceSlot* results, uint32_t count)
{
    Caching = state;
    for (uint32_t index = 0; index < 2; ++index)
    {
        if (index < count && results)
            slots[index].Replace(results[index].resource);
        else
            slots[index].Reset();
    }

    if (state == 0)
        return ResetState(0);
}
}   // namespace ns_Scaleform_Render_CacheablePrimitive_SetCacheResults

// @f4 0x14232ed50  Scaleform/render/Render_Primitive.cpp:662
namespace ns_Scaleform_Render_Primitive_SetMesh {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Primitive.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14232ed50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
private:
    ListNode<B> Root;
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
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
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
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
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
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class HAL;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct AttributeType
{
};
struct VertexElement
{
};
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
class MeshCacheItem;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class Mesh : public MeshBase
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueProcessor;
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
    friend class PrimitiveBatch;
public:
    HAL*                    pHAL;
    Ptr<PrimitiveFill>      pFill;
    List<PrimitiveBatch>    Batches;
    const UByte             MatricesPerMesh;
    struct MeshEntry
    {
        HMatrix   M;
        Ptr<Mesh> pMesh;
    };
    ArrayLH<MeshEntry> Meshes;
    void        SetMesh(unsigned index, Mesh* pmesh);
};
struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
{
    MeshCacheItem* pMeshItem;
    void        ClearMeshItem()
    {
        if (pMeshItem)
        {
            RemoveNode();
            pMeshItem = 0;
        }
    }
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
    friend class Primitive;
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_Virtual,
        DP_Failed,
        DP_None,
        DP_DrawableCount = DP_Instanced+1,
    };
    MeshCacheItemUseNode MeshNode;
    BatchType            Type;
    const VertexFormat*  pFormat;
    bool                 LargeMesh;
protected:
    Primitive*  pPrimitive;
    unsigned    MeshCount;
public:
    void        ClearCacheItem()                { MeshNode.ClearMeshItem(); }
    PrimitiveBatch* GetNext()                { return pNext; }
};
}}
namespace Scaleform { namespace Render {
void Primitive::SetMesh(unsigned index, Mesh* pmesh)
{
    if (Meshes[index].pMesh == pmesh)
        return;
    Meshes[index].pMesh = pmesh;
    PrimitiveBatch *pbatch = Batches.GetFirst();
    unsigned        i = 0;
    while(index >= (i + pbatch->MeshCount))
    {
        i += pbatch->MeshCount;
        pbatch = pbatch->GetNext();
    }
    pbatch->Type = PrimitiveBatch::DP_Virtual;
    pbatch->ClearCacheItem();
}
}}
}   // namespace ns_Scaleform_Render_Primitive_SetMesh

// @f4 0x14232ef90  Scaleform/render/Render_Primitive.h:1300
// Always false (a trivial override).
bool Scaleform_Render_CacheablePrimitive_isExemptFromCaching()
{
    return false;
}

// @f4 0x14232efa0  Scaleform/render/Render_Primitive.cpp:176
namespace ns_Scaleform_Render_PrimitiveFillManager_removeFill {
struct Member {
    uint64_t value;
};
struct PrimitiveFillManager {
    uint8_t pad00[0x18];
    Member FillSet;   // 0x18
    void removeFill(void* item);
};
void Scaleform_HashSetBase_RemoveAlt_PrimitiveFill(Member* member, void* const* item);

void PrimitiveFillManager::removeFill(void* fill)
{
    Scaleform_HashSetBase_RemoveAlt_PrimitiveFill(&FillSet, &fill);
}
}   // namespace ns_Scaleform_Render_PrimitiveFillManager_removeFill

// @f4 0x14232efc0  Scaleform/render/Render_Primitive.cpp:181
namespace ns_Scaleform_Render_PrimitiveFillManager_removeGradient {
struct Member {
    uint64_t value;
};
struct PrimitiveFillManager {
    uint8_t pad00[0x20];
    Member Gradients;   // 0x20
    void removeGradient(void* item);
};
void Scaleform_HashSetBase_RemoveAlt_GradientImage(Member* member, void* const* item);

void PrimitiveFillManager::removeGradient(void* img)
{
    Scaleform_HashSetBase_RemoveAlt_GradientImage(&Gradients, &img);
}
}   // namespace ns_Scaleform_Render_PrimitiveFillManager_removeGradient

// @f4 0x14232efe0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_GradientImage {
// Scaleform-style open hash set resize: allocates a table of the next power of two
// on the UI heap, marks every slot empty, moves the used slots across, frees the old table.

struct AllocInfo
{
	AllocInfo(uint32_t a_statId) : statId(a_statId) {}
	uint32_t statId;
};

class MemoryHeap
{
public:
	virtual void V00();
	virtual void V08();
	virtual void V10();
	virtual void V18();
	virtual void V20();
	virtual void V28();
	virtual void V30();
	virtual void V38();
	virtual void V40();
	virtual void V48();
	virtual void V50();
	virtual void* Realloc(void* a_old, size_t a_size);
	virtual void Free(void* a_mem);
	virtual void V68();
	virtual void* AllocAutoHeap(const void* a_heapAddr, size_t a_size, const AllocInfo* a_info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HashEntry
{
	int64_t next;
	uint64_t hash;
	void* value;
};

struct HashTable
{
	uint64_t entryCount;
	uint64_t sizeMask;
	HashEntry entries[1];
};

struct HashSet
{
	HashTable* pTable;

	void Scaleform_HashSetBase_setRawCapacity_GradientImage(const void* a_heapAddr, size_t a_newSize);
};

int Scaleform_Alg_UpperBit(size_t a_value);
void Scaleform_HashSetBase_Clear_GradientImage(HashSet* a_set);
void Scaleform_HashSetBase_Add_GradientImage(HashSet* a_set, const void* a_heapAddr, void** a_value);

void HashSet::Scaleform_HashSetBase_setRawCapacity_GradientImage(const void* pheapAddr, size_t a_newSize)
{
	if (a_newSize == 0) {
		Scaleform_HashSetBase_Clear_GradientImage(this);
		return;
	}

	size_t count;
	if (a_newSize < 8)
		count = 8;
	else
		count = (size_t)1 << (Scaleform_Alg_UpperBit(a_newSize - 1) + 1);

	HashSet newHash;
	AllocInfo info(2);
	newHash.pTable = 0;
	newHash.pTable = (HashTable*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, count * sizeof(HashEntry) + 0x10, &info);
	newHash.pTable->entryCount = 0;
	newHash.pTable->sizeMask = count - 1;
	for (size_t i = 0; i < count; ++i)
		newHash.pTable->entries[i].next = -2;

	if (pTable) {
		size_t mask = pTable->sizeMask;
		for (size_t i = 0; i <= mask; ++i) {
			HashEntry* e = &pTable->entries[i];
			if (e->next != -2) {
				Scaleform_HashSetBase_Add_GradientImage(&newHash, pheapAddr, &e->value);
				e->next = -2;
			}
		}
		Scaleform_Memory_pGlobalHeap->Free(pTable);
	}
	pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GradientImage

// @f4 0x14232f110  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_PrimitiveFill {
// src: PC_PDB_2019 0x14232f110
// Scaleform::HashSetBase<PrimitiveFill*, PtrHashFunctor, PtrHashFunctor, AllocatorLH<PrimitiveFill*, 2>,
//                        HashsetCachedEntry<PrimitiveFill*, PtrHashFunctor> >::setRawCapacity

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void Free(void* ptr);                                              // +0x60
        virtual void v13();
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const void* info); // +0x70
    };

    struct AllocInfo
    {
        unsigned int StatId;
        AllocInfo(unsigned int statId) : StatId(statId) {}
    };

    struct VertexFormat;

    struct PrimitiveFillData
    {
        int Type;
        const VertexFormat* pFormat;

        size_t GetHashValue() const;
    };

    struct RefCountImplCore
    {
        void* vtable;
        volatile int RefCount;
    };

    struct PrimitiveFill
    {
        RefCountImplCore base;
        PrimitiveFillData Data; // +0x10
    };

    struct FillEntry
    {
        intptr_t NextInChain;
        size_t HashValue;
        PrimitiveFill* Value;

        bool IsEmpty() const { return NextInChain == -2; }
        void Clear() { NextInChain = -2; }
    };

    struct FillTable
    {
        size_t EntryCount;
        size_t SizeMask;
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

unsigned char Scaleform_Alg_UpperBit(uint64_t value);
size_t Scaleform_Render_PrimitiveFillData_GetHashValue(const Scaleform::PrimitiveFillData* data);
void Scaleform_HashSetBase_Clear_PrimitiveFill(void* set);

struct PrimitiveFillHashSet
{
    Scaleform::FillTable* pTable;

    Scaleform::FillEntry& E(size_t index)
    {
        return reinterpret_cast<Scaleform::FillEntry*>(pTable + 1)[index];
    }

    void Scaleform_HashSetBase_add_PrimitiveFill(void* pheapAddr, Scaleform::PrimitiveFill* const& key, size_t hashValue);
    void Scaleform_HashSetBase_setRawCapacity_PrimitiveFill(void* pheapAddr, size_t newSize);
};

void PrimitiveFillHashSet::Scaleform_HashSetBase_setRawCapacity_PrimitiveFill(void* pheapAddr, size_t newSize)
{
    if (newSize == 0)
    {
        Scaleform_HashSetBase_Clear_PrimitiveFill(this);
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform_Alg_UpperBit(newSize - 1) + 1;
        newSize = size_t(1) << bits;
    }

    PrimitiveFillHashSet newHash;
    newHash.pTable = 0;
    Scaleform::AllocInfo info(2);
    newHash.pTable = static_cast<Scaleform::FillTable*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(Scaleform::FillTable) + sizeof(Scaleform::FillEntry) * newSize,
                                     &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    size_t i, n;
    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Scaleform::FillEntry* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Scaleform_HashSetBase_add_PrimitiveFill(pheapAddr, e->Value, Scaleform_Render_PrimitiveFillData_GetHashValue(&e->Value->Data));
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_PrimitiveFill

// @f4 0x14232f260  Scaleform/render/Render_Primitive.h:1295
// Does nothing (an empty override or callback).
void Scaleform_Render_CacheablePrimitive_uncachePrimitive()
{
}

// @f4 0x14232f740  Scaleform/render/Render_Primitive.cpp:701
void Scaleform_Render_Primitive_updateMeshIndicies_Impl(int64_t self)

{

  uint64_t *value1;

  uint32_t value2;

  value2 = *(uint32_t *)(self + 0x48);

  if (*(uint32_t *)(self + 0x58) < value2) {

    for (value1 = *(uint64_t **)(self + 0x28); value1 != (uint64_t *)(self + 0x28);

        value1 = (uint64_t *)*value1) {

      value2 = value2 - *(int *)(value1 + 9);

      *(uint32_t *)((int64_t)value1 + 0x4c) = value2;

      if (value2 < *(uint32_t *)(self + 0x58)) break;

    }

    *(uint32_t *)(self + 0x58) = *(uint32_t *)(self + 0x48);

  }

  return;

}

// @f4 0x142b24920  Scaleform/kernel/SF_RefCount.h:402
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Render_Primitive()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
