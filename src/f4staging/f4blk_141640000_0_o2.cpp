// src/f4staging/f4blk_141640000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141640030
namespace f4m_141640030 {
uint64_t FUN_1416315c0(uint64_t, uint64_t, uint64_t);

void FUN_141640030(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        FUN_1416315c0(arg1, arg3, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = arg2;
    }
}
}   // namespace f4m_141640030

// @f4 0x141640070
namespace f4m_141640070 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_141640070(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141640070

// @f4 0x1416400d0
namespace f4m_1416400d0 {
// src: PC_PDB_2019 0x1416400d0
namespace BShkbUtils
{
	// src: PC_PDB_2019 0x1416400d0
	struct SavedManualSelectorGeneratorData
	{
		BSFixedString CurrentGeneratorName;
		short CurrentGeneratorIndex;
		unsigned short ActiveTransitionInfoArrayIndex;
		unsigned short NumActiveTransitions;
	};
}

void FUN_141b41d70(BSFixedString* apDest, const BSFixedString& arSource);

// src: PC_PDB_2019 0x1416400d0
struct BSTScatterTableDefaultKVStorage
{
};

template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry : public TStorage
{
	TKey Key;
	TValue Value;
	BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableScrapAllocator
{
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TScrapAllocator>
struct BSTScatterTableTraits
{
};

template <class TTraits, int N>
struct BSTScatterTableKernel
{
	typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> EntryType;

	static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const BSFixedString& aKey, const BShkbUtils::SavedManualSelectorGeneratorData& aValue)
	{
		if (!apEntry)
			return;

		BShkbUtils::SavedManualSelectorGeneratorData& rValue = apEntry->Value;
		FUN_141b41d70(&apEntry->Key, aKey);
		FUN_141b41d70(&rValue.CurrentGeneratorName, aValue.CurrentGeneratorName);
		rValue.CurrentGeneratorIndex = aValue.CurrentGeneratorIndex;
		rValue.ActiveTransitionInfoArrayIndex = aValue.ActiveTransitionInfoArrayIndex;
		rValue.NumActiveTransitions = aValue.NumActiveTransitions;
		apEntry->pNext = apNext;
	}
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> > > BShkbManualSelectorTraits;

template struct BSTScatterTableKernel<BShkbManualSelectorTraits, 8>;
}   // namespace f4m_1416400d0

// @f4 0x1416401b0
namespace f4m_1416401b0 {
struct ConfiguredObject_1416401b0
{
    uint8_t unk00[0xa0];
    void* unkA0;
};

void FUN_141631820(ConfiguredObject_1416401b0* object, void* a, void* b);

void FUN_1416401b0(ConfiguredObject_1416401b0* object, void* first, void* second, void* third)
{
    if (object == 0)
        return;
    FUN_141631820(object, second, third);
    object->unkA0 = first;
}
}   // namespace f4m_1416401b0

// @f4 0x1416401f0
namespace f4m_1416401f0 {
uint64_t FUN_1416318e0(uint64_t, uint64_t, uint64_t);

void FUN_1416401f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        FUN_1416318e0(arg1, arg3, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = arg2;
    }
}
}   // namespace f4m_1416401f0

// @f4 0x141640230
namespace f4m_141640230 {
// Assigns a source value into a holder's payload slot after releasing its
// previous contents.
extern "C" void FUN_141b41d70(void* destination, const void* source);

// A holder whose payload pointer sits at offset 0x10 and whose discriminator
// byte sits at offset 8.
struct ValueHolder {
    void* unk00;
    uint8_t kind;
    uint8_t pad09[7];
    void* value;
};

void FUN_141640230(ValueHolder* self, void* value, const void* source, const uint8_t* kindSource) {
    if (!self)
        return;

    FUN_141b41d70(self, source);
    uint8_t kind = *kindSource;
    self->value = value;
    self->kind = kind;
}
}   // namespace f4m_141640230

// @f4 0x141640340
namespace f4m_141640340 {
void FUN_141b138c0(void);

void FUN_141640340(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_141640340

// @f4 0x1416403b0
namespace f4m_1416403b0 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void FUN_141b41e60(Object* obj);

void FUN_1416403b0(Object* obj)
{
    obj->field18 = 0;
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_1416403b0

// @f4 0x141640410
namespace f4m_141640410 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void FUN_141b41e60(Object* obj);

void FUN_141640410(Object* obj)
{
    obj->field18 = 0;
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_141640410

// @f4 0x141640450
namespace f4m_141640450 {
uint64_t FUN_141b41e60(uint64_t);

uint64_t FUN_141640450(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
    FUN_141b41e60((arg1 + 8));
    return FUN_141b41e60(arg1);
}
}   // namespace f4m_141640450

// @f4 0x1416404f0
namespace f4m_1416404f0 {
struct Item {
    void* field_0;
    void* field_8;
    void* field_10;
};

// An array with room for its first elements inside itself: the top bit of the capacity word says the elements
// live in the inline storage; otherwise the storage holds a pointer to a heap block.
struct ItemArray {
    uint32_t capacityAndFlags;
    uint32_t field_4;
    union {
        Item* heapItems;
        Item inlineItems[1];
    };

    Item* GetItems() { return (capacityAndFlags & 0x80000000) ? inlineItems : heapItems; }
};

void FUN_141b41e60(void* object);

// Releases the member at +8 of each element in [index, index + count).
void FUN_1416404f0(ItemArray* array, uint32_t index, uint32_t count)
{
    Item* item = &array->GetItems()[index];
    if (count != 0) {
        size_t remaining = count;
        do {
            FUN_141b41e60(&item->field_8);
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1416404f0

// @f4 0x141640550
namespace f4m_141640550 {
// src: PDB 1.10.155

extern "C" void FUN_141b41e60(void* p);

struct FixedStr_141640550 {
    const char* data;
    ~FixedStr_141640550() { FUN_141b41e60(this); }
};

struct Elem_141640550 {
    uint64_t f00;
    FixedStr_141640550 s08;
    uint64_t f10;
    FixedStr_141640550 s18;
    uint64_t f20;
    FixedStr_141640550 s28;
    FixedStr_141640550 s30;
    uint64_t f38;
    uint64_t f40;
};

struct ScrapArr_141640550 {
    void* scrapHeap;
    Elem_141640550* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;

    void DestructItems_141640550(uint32_t start, uint32_t count);
};

void ScrapArr_141640550::DestructItems_141640550(uint32_t start, uint32_t count) {
    Elem_141640550* p = &pData[start];
    for (uint32_t i = 0; i < count; ++i) {
        p[i].~Elem_141640550();
    }
}
}   // namespace f4m_141640550

// @f4 0x1416405c0
namespace f4m_1416405c0 {
extern "C" void FUN_141b41e60(void* apStr);

struct StrWrap_1416405c0 {
    uint64_t data;
    ~StrWrap_1416405c0() { FUN_141b41e60(this); }
};

struct Elem_1416405c0 {
    StrWrap_1416405c0 s0;
    StrWrap_1416405c0 s1;
    uint64_t f10;
};

struct ScrapArr_1416405c0 {
    void* heap;
    Elem_1416405c0* data;
    uint32_t cap;
    uint32_t size;
    void DestructItems(uint32_t idx, uint32_t count);
};

// src: PC_PDB_2019 0x1416405c0
void ScrapArr_1416405c0::DestructItems(uint32_t idx, uint32_t count) {
    Elem_1416405c0* p = &data[idx];
    for (uint32_t i = 0; i < count; ++i) {
        p->~Elem_1416405c0();
        ++p;
    }
}
}   // namespace f4m_1416405c0

// @f4 0x141640610
namespace f4m_141640610 {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedValue {
    BSFixedString name;
    uint64_t value;
};

struct NamedValueArray {
    uint64_t unk00;
    NamedValue* data;
};

// Destroys count entries starting at index.
void FUN_141640610(NamedValueArray* array, uint32_t index, uint32_t count) {
    NamedValue* entry = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        entry[i].~NamedValue();
    }
}
}   // namespace f4m_141640610

// @f4 0x141640660
namespace f4m_141640660 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_141640660
{
    NiRefObject** data;  // 00
};

void FUN_141640660(RefObjectPtrArray_141640660* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_141640660

// @f4 0x1416406b0
namespace f4m_1416406b0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An array of hkRefPtr<T> whose elements live inline at +8 while bit 31 of the first word is set, else behind the
// pointer at +8.  src: reasoned
struct HavokReferenceSmallArray_1416406b0 {
    hkReferencedObject** Data()
    {
        return (sizeAndFlags & 0x80000000) ? inlineData : data;
    }

    uint32_t sizeAndFlags;
    union {
        hkReferencedObject** data;
        hkReferencedObject* inlineData[1];
    };
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_1416406b0(HavokReferenceSmallArray_1416406b0* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->Data() + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_1416406b0

// @f4 0x141640740
namespace f4m_141640740 {
// FUN_141640740: destroys a run of entries of an array (from the given position, the given count): each entry's object
// pointer lets go of its reference. NiRefObject and NiPointer are private stand-ins with CommonLibF4's names
// (NiRefObject.h, NiSmartPointer.h); the array and its entries are in own words.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

struct ObjectEntry
{
    NiPointer<NiRefObject> object;
    uint8_t unknown008[0x8];
};

struct ObjectEntryArray
{
    void FUN_141640740(uint32_t index, uint32_t count);

    ObjectEntry* data;
};

void ObjectEntryArray::FUN_141640740(uint32_t index, uint32_t count)
{
    ObjectEntry* first = data + index;
    for (uint32_t i = 0; i < count; ++i)
        first[i].~ObjectEntry();
}
}   // namespace f4m_141640740

// @f4 0x141640c00
namespace f4m_141640c00 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_14162ad10(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_14162ad10(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_141640c00(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640c00

// @f4 0x141640c60
namespace f4m_141640c60 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_14162ada0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_14162ada0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_141640c60(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640c60

// @f4 0x141640cc0
namespace f4m_141640cc0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_14162aea0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_14162aea0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_141640cc0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640cc0

// @f4 0x141640d20
namespace f4m_141640d20 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_14162af60(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_14162af60(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_141640d20(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640d20

// @f4 0x141640d80
namespace f4m_141640d80 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_14162aff0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_14162aff0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_141640d80(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640d80

// @f4 0x141640de0
namespace f4m_141640de0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_14162b0b0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_14162b0b0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_141640de0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640de0

// @f4 0x141640e40
namespace f4m_141640e40 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_14162b1b0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_14162b1b0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_141640e40(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141640e40

// @f4 0x141640f00
namespace f4m_141640f00 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_141640f00(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141640f00
