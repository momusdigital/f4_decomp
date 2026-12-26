// src/f4staging/f4blk_140600000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x1406090a0
namespace f4m_1406090a0 {
extern "C" uint32_t FUN_141b10d80(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;

struct FUN_1406090a0_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" uint32_t FUN_1406090a0(FUN_1406090a0_Array* self, const char* str)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = FUN_141b10d80(reinterpret_cast<BSTArrayBase*>(&self->size), functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        void* elem = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (elem != nullptr) {
            FUN_141b41d40(elem, str);
        }
    }
    return index;
}
}   // namespace f4m_1406090a0

// @f4 0x140609160
namespace f4m_140609160 {
// addr: 0x140609160
// src: public symbol BSTArray Add of a keyword form base pointer, PC_PDB_2019 0x140609160
extern unsigned char DAT_142c49db8[];
extern "C" unsigned int FUN_141b10d80(void*, void*, unsigned int, unsigned int);

struct IKeywordFormBase_140609160 { void* vtbl; };
struct TESObjectWEAP_140609160 {
    char pad[0x158];
    IKeywordFormBase_140609160 keywordBase;
};

struct AllocatorFunctor_140609160 {
    void* vtbl;
    void* allocator;
};

struct KeywordArray_140609160 {
    void* allocator;
    const IKeywordFormBase_140609160** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

unsigned int FUN_140609160(KeywordArray_140609160* self, const TESObjectWEAP_140609160* obj) {
    AllocatorFunctor_140609160 functor;
    functor.vtbl = DAT_142c49db8;
    functor.allocator = self;
    unsigned int idx = FUN_141b10d80(&self->size, &functor, self->capacity, 8);
    if (idx != 0xffffffff) {
        new (&self->data[idx]) const IKeywordFormBase_140609160*(obj ? &obj->keywordBase : 0);
    }
    return idx;
}
}   // namespace f4m_140609160

// @f4 0x1406091e0
namespace f4m_1406091e0 {
// src: reasoned -- the engine array's append: the allocator's capacity is handed to
// BSTArrayBase::AddUninitialized and the new index is left in eax.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t FUN_1406091e0(int value);
};

uint32_t IntArray::FUN_1406091e0(int value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(int));
    if (index != UINT32_MAX) {
        int* slot = static_cast<int*>(data) + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace f4m_1406091e0

// @f4 0x140609240
namespace f4m_140609240 {
// Adds a pointer to an array unless it is already there; returns the pointer's index (or -1 when it could not be
// added).

struct PointerArray
{
	uint32_t FUN_140609240(void* const& a_item);

	uint32_t PushBack(void* const& a_item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF) {
			void** slot = &static_cast<void**>(allocator.data)[index];
			if (slot)
				*slot = a_item;
		}
		return index;
	}

	uint32_t IndexOf(void* const& a_item) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && found == 0xFFFFFFFF; ++i) {
			if (static_cast<void**>(allocator.data)[i] == a_item)
				found = i;
		}
		return found;
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

uint32_t PointerArray::FUN_140609240(void* const& a_item)
{
	uint32_t index = IndexOf(a_item);
	if (index == 0xFFFFFFFF)
		index = PushBack(a_item);
	return index;
}
}   // namespace f4m_140609240

// @f4 0x1406093f0
namespace f4m_1406093f0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1406093f0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1406093f0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1406093f0

// @f4 0x140609410
namespace f4m_140609410 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_140609410(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140609410

// @f4 0x1406094b0
namespace f4m_1406094b0 {
struct Item_1406094b0 {
    uint8_t pad00[0x88];
    uint32_t id;
};

struct Ctx_1406094b0 {
    uint32_t* targetId;
    bool* foundOut;
};

struct Array_1406094b0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Item_1406094b0** Data() const { return static_cast<Item_1406094b0**>(data); }

    Item_1406094b0** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Item_1406094b0*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Item_1406094b0** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Item_1406094b0*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx_1406094b0* ctx, bool fastRemove);
};

struct EndIter_1406094b0 {
    Item_1406094b0** ptr;
    EndIter_1406094b0(const Array_1406094b0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_1406094b0() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x1406094b0
void Array_1406094b0::ForEachRemovable(Ctx_1406094b0* ctx, bool fastRemove) {
    (void)ctx;
    Item_1406094b0** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_1406094b0(this).ptr && result == 1) {
        bool removeItem = ((*it)->id == *ctx->targetId);
        *ctx->foundOut = removeItem;
        result = !(*ctx->foundOut);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1406094b0

// @f4 0x140609630
namespace f4m_140609630 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140609630(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140609630

// @f4 0x140609870
namespace f4m_140609870 {
struct ChainTarget;

void FUN_141b42770(void* dest, void* src);
void FUN_141b41d70(ChainTarget*,void*);

struct Entry32_140609870
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint32_t unk1c;
};

struct Owner32_140609870
{
    Entry32_140609870* entries;
};

void FUN_140609870(Owner32_140609870* owner, uint32_t index, uint32_t count, Entry32_140609870* source)
{
    Entry32_140609870* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            FUN_141b42770(entry, source);
            FUN_141b41d70((ChainTarget*)&entry->unk08, (void*)&source->unk08);
            entry->unk10 = source->unk10;
            entry->unk18 = source->unk18;
            entry->unk1c = source->unk1c;
        }
        ++entry;
    }
}
}   // namespace f4m_140609870

// @f4 0x1406098e0
namespace f4m_1406098e0 {
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern uint8_t DAT_142b57d10;

void FUN_141b41d40(void* str, const char* text);
void FUN_141b41d70(void* str, const void* other);
void FUN_142936bcc(void* object);

extern uint8_t DAT_1458d4170[];

struct Slot16_1406098e0
{
    void* unk00;
    uint8_t name[8];
};

struct SlotArrayOwner_1406098e0
{
    Slot16_1406098e0* slots;
};

void FUN_1406098e0(SlotArrayOwner_1406098e0* owner, uint32_t index, uint32_t count, void* arg1)
{
    Slot16_1406098e0* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            uint32_t flags = DAT_1458d4178;
            if ((flags & 1) == 0)
            {
                DAT_1458d4178 = flags | 1;
                FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
                FUN_142936bcc(&DAT_142b57d10);
            }
            slot->unk00 = arg1;
            FUN_141b41d70(&slot->name, &DAT_1458d4170);
        }
        ++slot;
    }
}
}   // namespace f4m_1406098e0

// @f4 0x140609970
namespace f4m_140609970 {
extern BSFixedString* FUN_141b41d40(BSFixedString*, const char*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140609970
void BSTArray<BSFixedString, BSTArrayHeapAllocator>::ConstructItems<const char*>(
    unsigned aiStartIndex, unsigned aiCount, const char* aP0)
{
    BSFixedString* next = static_cast<BSFixedString*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            FUN_141b41d40(next, aP0);
    }
}
}   // namespace f4m_140609970

// @f4 0x140609a30
namespace f4m_140609a30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140609a30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609a30

// @f4 0x140609a80
namespace f4m_140609a80 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140609a80(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609a80

// @f4 0x140609ad0
namespace f4m_140609ad0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140609ad0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609ad0

// @f4 0x140609b20
namespace f4m_140609b20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140609b20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609b20

// @f4 0x140609b70
namespace f4m_140609b70 {
struct SceneNode;

struct SceneNodeArray
{
    SceneNode** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t FUN_140609b70(SceneNode* const& target) const;
};

uint32_t SceneNodeArray::FUN_140609b70(SceneNode* const& target) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (entries[index] == target)
            found = index;
    }
    return found;
}
}   // namespace f4m_140609b70

// @f4 0x140609bc0
namespace f4m_140609bc0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140609bc0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609bc0

// @f4 0x140609c10
namespace f4m_140609c10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140609c10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140609c10

// @f4 0x140609ca0
namespace f4m_140609ca0 {
// The equipment-slot array of a TESRace.  src: PDB 1.10.155
struct EquipSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Find<EquipSlotData, ArrayEqualFunctor<EquipSlotData, BGSEquipSlot const*>,
//      BSTArrayHeapAllocator, BGSEquipSlot const*>  src: PDB 1.10.155
uint32_t FUN_140609ca0(
    const EquipSlotArray* arArray,
    void* const* arValue,
    uint32_t aiStartIndex)
{
    uint32_t iSize = arArray->size;
    uint32_t result = 0xFFFFFFFFu;
    if (aiStartIndex < iSize)
    {
        do
        {
            if (result != 0xFFFFFFFFu)
                break;
            if (*(void**)((const char*)arArray->data + (uint64_t)aiStartIndex * 16) == *arValue)
                result = aiStartIndex;
            ++aiStartIndex;
        } while (aiStartIndex < iSize);
    }
    return result;
}
}   // namespace f4m_140609ca0

// @f4 0x140609cf0
namespace f4m_140609cf0 {
struct Entry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_140609cf0(SearchArray* array, SearchValue* target)
{
    int found = -1;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i].value == target->value)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140609cf0

// @f4 0x140609db0
namespace f4m_140609db0 {
namespace BGSCharacterTint
{
    class Template
    {
    public:
        class Entry
        {
        public:
            uint64_t unknown00, unknown08, unknown10;
            uint32_t unknown18;
            uint16_t usID;
        };
    };
}

typedef BGSCharacterTint::Template::Entry Element;
enum ForEachResult { kStop, kContinue };

struct FindByIDVisitor
{
    const uint16_t& id;
    Element*& found;

    ForEachResult operator()(Element* apElement) const
    {
        if (apElement->usID == id)
            found = apElement;
        return found ? kStop : kContinue;
    }
};

struct ForwardingFunctor
{
    ForEachResult& result;
    const FindByIDVisitor& visitor;

    ForEachResult operator()(Element* const& apElement) const
    {
        result = visitor(apElement);
        return result;
    }
};

class TintTemplateEntryArray
{
public:
    class iterator
    {
    public:
        iterator(Element** apEntry) : entry(apEntry) {}
        Element*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        Element** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult FUN_140609db0(const ForwardingFunctor& functor) const;

    Element** data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x140609db0 (BSTArray<BGSCharacterTint::Template::Entry*>::ForEach<lambda>; placeholder name)
ForEachResult TintTemplateEntryArray::FUN_140609db0(const ForwardingFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140609db0

// @f4 0x140609e30
namespace f4m_140609e30 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data) + size); }
};

namespace BGSCharacterMorph
{
struct Preset
{
    BSFixedString kName;
    BSFixedString kMorphName;
    void* pTextureSet;
    uint8_t uiFlags;
    uint32_t uiID;
};

struct Group
{
    BSFixedString kName;
    BSTArray<Preset> kPresets;
};
}

// Finds the preset with the requested ID in a morph group.
struct FindPresetByIDFunctor
{
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Preset>::const_iterator it = apGroup->kPresets.begin(), last = apGroup->kPresets.end(); it != last; ++it)
        {
            if ((*it).uiID == auiID)
            {
                rpPreset = &*it;
                break;
            }
        }
        return rpPreset == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    const uint32_t& auiID;
    BGSCharacterMorph::Preset*& rpPreset;
};

class GroupArray : public BSTArray<BGSCharacterMorph::Group*>
{
public:
    BSContainer::ForEachResult FUN_140609e30(const FindPresetByIDFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x140609e30
BSContainer::ForEachResult GroupArray::FUN_140609e30(const FindPresetByIDFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), last = end(); it != last; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140609e30

// @f4 0x140609ed0
namespace f4m_140609ed0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apElement) : pElement(apElement) {}

        T& operator*() const { return *pElement; }
        T* operator->() const { return pElement; }
        iterator& operator++()
        {
            ++pElement;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)this->data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class BGSCharacterMorph
{
public:
    struct Morph
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t uiID;
    };

    class Group
    {
    public:
        uint64_t unk00;
        BSTArray<Morph, BSTArrayHeapAllocator> MorphArray;
    };
};

// Finds the morph group that holds the morph with a given ID.
struct FindMorphGroupFunctor_140609ed0
{
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Morph, BSTArrayHeapAllocator>::iterator it = apGroup->MorphArray.begin(), itEnd = apGroup->MorphArray.end(); it != itEnd; ++it)
        {
            if (it->uiID == *pMorphID)
            {
                *ppFoundGroup = apGroup;
                break;
            }
        }
        return (BSContainer::ForEachResult)(*ppFoundGroup == 0);
    }

    const uint32_t* pMorphID;
    BGSCharacterMorph::Group** ppFoundGroup;
};

// src: PC_PDB_2019 0x140609ff0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>::ForEach<FindMorphGroupFunctor_140609ed0>(const FindMorphGroupFunctor_140609ed0& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140609ed0

// @f4 0x140609ff0
namespace f4m_140609ff0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apElement) : pElement(apElement) {}

        T& operator*() const { return *pElement; }
        T* operator->() const { return pElement; }
        iterator& operator++()
        {
            ++pElement;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)this->data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class BGSCharacterMorph
{
public:
    struct Morph
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t uiID;
    };

    class Group
    {
    public:
        uint64_t unk00;
        BSTArray<Morph, BSTArrayHeapAllocator> MorphArray;
    };
};

// Finds the morph group that holds the morph with a given ID.
struct FindMorphGroupFunctor
{
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Morph, BSTArrayHeapAllocator>::iterator it = apGroup->MorphArray.begin(), itEnd = apGroup->MorphArray.end(); it != itEnd; ++it)
        {
            if (it->uiID == *pMorphID)
            {
                *ppFoundGroup = apGroup;
                break;
            }
        }
        return (BSContainer::ForEachResult)(*ppFoundGroup == 0);
    }

    const uint32_t* pMorphID;
    BGSCharacterMorph::Group** ppFoundGroup;
};

// src: PC_PDB_2019 0x140609ff0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>::ForEach<FindMorphGroupFunctor>(const FindMorphGroupFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140609ff0
