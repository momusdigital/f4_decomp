// src/f4staging/f4blk_1400b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1400b2110
namespace f4m_1400b2110 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1400b2110_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_1400b2110(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        const uint32_t atomicValue261 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue261 != 0)) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1400b2110_23*>(value131)->Invoke();
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
}
}   // namespace f4m_1400b2110

// @f4 0x1400b2150
namespace f4m_1400b2150 {
void FUN_1400362b0(const uint32_t& key, const uint32_t& value);

struct CombinedRefEntry_1400b2150 {
    uint32_t key;
    uint32_t value;
    CombinedRefEntry_1400b2150* next;
};

struct CombinedRefMap_1400b2150 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    char unk18[0x10];
    CombinedRefEntry_1400b2150* entries;
};

struct CombinedRefKeys_1400b2150 {
    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class ExtraCombinedRefs {
public:
    void Clear();

    char unk00[0x18];
    CombinedRefMap_1400b2150 CombinedRefIDMap;
    CombinedRefKeys_1400b2150 KeyA;
};

// src: PC_PDB_2019 0x1400b2150
void ExtraCombinedRefs::Clear()
{
    KeyA.Clear();
    CombinedRefEntry_1400b2150* entry = CombinedRefIDMap.entries;
    if (entry) {
        for (uint32_t remaining = CombinedRefIDMap.capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                FUN_1400362b0(entry->key, entry->value);
                entry->next = 0;
            }
        }
    } else {
        CombinedRefIDMap.capacity = 0;
    }
    CombinedRefIDMap.freeCount = CombinedRefIDMap.capacity;
    CombinedRefIDMap.lastFree = CombinedRefIDMap.capacity;
}
}   // namespace f4m_1400b2150

// @f4 0x1400b21e0
namespace f4m_1400b21e0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
struct S { char pad[0x18]; void* field18; };

void FUN_1400b21e0(S* self)
{
    void* p = self->field18;
    if (p) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    }
    self->field18 = nullptr;
}
}   // namespace f4m_1400b21e0

// @f4 0x1400b2250
namespace f4m_1400b2250 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
struct S { char pad[0x18]; void* field18; };

void FUN_1400b2250(S* self)
{
    void* p = self->field18;
    if (p) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    }
    self->field18 = nullptr;
}
}   // namespace f4m_1400b2250

// @f4 0x1400b22c0
namespace f4m_1400b22c0 {
struct Entry {
    void* unk00;
    void* unk08;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t count;
    uint32_t field_28;
    uint32_t field_2c;
    uint64_t unk30;
    uint64_t unk38;
    Entry* entries;
};

void FUN_1400b3790(Entry* a, Entry* b);

void FUN_1400b22c0(Owner* owner)
{
    Entry* entry = owner->entries;
    if (entry) {
        uint32_t n = owner->count;
        if (n) {
            void* zero = nullptr;
            do {
                --n;
                if (entry->unk08 != zero) {
                    FUN_1400b3790(entry, entry);
                    entry->unk08 = zero;
                }
                ++entry;
            } while (n);
        }
    } else {
        owner->count = 0;
    }
    uint32_t c = owner->count;
    owner->field_28 = c;
    owner->field_2c = c;
}
}   // namespace f4m_1400b22c0

// @f4 0x1400b2340
namespace f4m_1400b2340 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
extern "C" void FUN_1400aa980(void*);
struct S { char pad[0x18]; void* field18; };
void FUN_1400b2340(S* self)
{
    void* p = self->field18;
    if (p) {
        FUN_1400aa980((char*)p + 0x10);
        FUN_1400aa980(p);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    }
    self->field18 = nullptr;
}
}   // namespace f4m_1400b2340

// @f4 0x1400b23d0
namespace f4m_1400b23d0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t* base;
    uint8_t unknown010[0x20];
    uint8_t* cursor;
    int32_t remaining;
};

void FUN_140035180(uint8_t* buffer);
void FUN_1400b55a0(Object* object, uint8_t flag);

void FUN_1400b23d0(Object* object, uint8_t flag)
{
    FUN_140035180(object->cursor);
    uint8_t* limit = object->base + 0xe00;
    object->cursor += 0x70;
    if (object->cursor >= limit)
        FUN_1400b55a0(object, flag);
    --object->remaining;
}
}   // namespace f4m_1400b23d0

// @f4 0x1400b2420
namespace f4m_1400b2420 {
struct TreePage
{
    TreePage* parent;
    TreePage* leftSibling;
    TreePage* rightSibling;
    uint64_t keyMask;
    TreePage* nextFree;
};

struct PageTree
{
    void* allocator;
    uint32_t count;
    uint32_t allocatedBytes;
    TreePage* root;
    TreePage* freePages;

    void FUN_1400b2420(bool releasePages);
};

struct PageReleaseContext {};

void FUN_1400a40f0(PageTree* tree, TreePage** root, PageReleaseContext* releaseContext, bool releasePages);
void FUN_141b138c0(PageTree* tree, TreePage* page);

void PageTree::FUN_1400b2420(bool releasePages)
{
    PageReleaseContext context;
    FUN_1400a40f0(this, &root, &context, releasePages);
    if (releasePages)
    {
        TreePage* page = freePages;
        while (page)
        {
            TreePage* releasedPage = page;
            page = page->nextFree;
            FUN_141b138c0(this, releasedPage);
        }
    }
    count = 0;
}
}   // namespace f4m_1400b2420

// @f4 0x1400b24a0
namespace f4m_1400b24a0 {
// Does nothing (an empty override or callback).
void FUN_1400b24a0()
{
}
}   // namespace f4m_1400b24a0

// @f4 0x1400b24b0
namespace f4m_1400b24b0 {
class ExtraActivateText : public BSExtraData
{
public:
    bool FUN_1400b24b0(const BSExtraData& other) const;
private:
    const char* activateText;
};

bool ExtraActivateText::FUN_1400b24b0(const BSExtraData& other) const
{
    return static_cast<const ExtraActivateText&>(other).activateText != activateText;
}
}   // namespace f4m_1400b24b0

// @f4 0x1400b24c0
namespace f4m_1400b24c0 {
// Does nothing (an empty override or callback).
void FUN_1400b24c0()
{
}
}   // namespace f4m_1400b24c0

// @f4 0x1400b24d0
namespace f4m_1400b24d0 {
// Does nothing (an empty override or callback).
void FUN_1400b24d0()
{
}
}   // namespace f4m_1400b24d0

// @f4 0x1400b24e0
namespace f4m_1400b24e0 {
// Does nothing (an empty override or callback).
void FUN_1400b24e0()
{
}
}   // namespace f4m_1400b24e0

// @f4 0x1400b24f0
namespace f4m_1400b24f0 {
struct Holder16 {
    void* data;
};

void FUN_1400b24f0(Holder16* holder, uint32_t index, uint32_t count)
{
    uint8_t* p = (uint8_t*)holder->data + (uint64_t)index * 16;
    if (count) {
        uint64_t n = count;
        do {
            if (p) {
                *(uint64_t*)p = 0;
                p[8] = 0;
            }
            p += 16;
        } while (--n);
    }
}
}   // namespace f4m_1400b24f0

// @f4 0x1400b2520
namespace f4m_1400b2520 {
struct Holder8 {
    void* data;
};

void FUN_1400b2520(Holder8* holder, uint32_t index, uint32_t count)
{
    uint8_t* p = (uint8_t*)holder->data + (uint64_t)index * 8;
    if (count) {
        uint64_t n = count;
        do {
            if (p)
                *(uint32_t*)p = 0;
            p += 8;
        } while (--n);
    }
}
}   // namespace f4m_1400b2520

// @f4 0x1400b2550
namespace f4m_1400b2550 {
// Does nothing (an empty override or callback).
void FUN_1400b2550()
{
}
}   // namespace f4m_1400b2550

// @f4 0x1400b2560
namespace f4m_1400b2560 {
void FUN_1414a5ba0(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_1400b2560(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_1414a5ba0(current);
        ++current;
    }
}
}   // namespace f4m_1400b2560

// @f4 0x1400b25f0
namespace f4m_1400b25f0 {
void FUN_1402f7b50(void* item, uint32_t unused1, uint32_t unused2);

struct Item16
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner16
{
    Item16* items;
};

void FUN_1400b25f0(Owner16* owner, uint32_t index, uint32_t count)
{
    Item16* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item)
            FUN_1402f7b50(item, 0, 0);
        ++item;
    }
}
}   // namespace f4m_1400b25f0

// @f4 0x1400b2640
namespace f4m_1400b2640 {
struct Array824 {
    void* data;
};

void FUN_1400b2640(Array824* self, unsigned int index, unsigned int count)
{
    uint64_t* p = (uint64_t*)((char*)self->data + (uint64_t)index * 24);
    if (count) {
        size_t n = count;
        do {
            if (p) {
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
            }
            p += 3;
        } while (--n);
    }
}
}   // namespace f4m_1400b2640

// @f4 0x1400b2680
namespace f4m_1400b2680 {
struct Holder680 {
    int code;       // 0x0
    uint64_t value; // 0x8
};

void FUN_1400b2680(Holder680* self, uint64_t value, int* src)
{
    if (self) {
        int code = *src;
        self->value = value;
        self->code = code;
    }
}
}   // namespace f4m_1400b2680

// @f4 0x1400b2690
namespace f4m_1400b2690 {
struct Record_1400b2690
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
};
void FUN_1400b2690(Record_1400b2690* destination, const Record_1400b2690* source)
{
    destination->unk18 = source->unk18;
}
}   // namespace f4m_1400b2690

// @f4 0x1400b26a0
namespace f4m_1400b26a0 {
struct Record6a0 {
    uint64_t first;  // 0x0
    uint32_t second; // 0x8
    uint8_t third;   // 0xc
};

void FUN_1400b26a0(Record6a0* dst, Record6a0* src)
{
    dst->first = src->first;
    dst->second = src->second;
    dst->third = src->third;
}
}   // namespace f4m_1400b26a0

// @f4 0x1400b26c0
namespace f4m_1400b26c0 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1400b26c0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1400b26c0()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_1400b26c0

// @f4 0x1400b26d0
namespace f4m_1400b26d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_1400b26d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400b26d0

// @f4 0x1400b2710
namespace f4m_1400b2710 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_1400b2710(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400b2710

// @f4 0x1400b2750
namespace f4m_1400b2750 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_1400b2750(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400b2750

// @f4 0x1400b2790
namespace f4m_1400b2790 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_1400b2790(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400b2790

// @f4 0x1400b27d0
namespace f4m_1400b27d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_1400b27d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400b27d0

// @f4 0x1400b2830
namespace f4m_1400b2830 {
extern "C" void FUN_141b138c0(void* owner, void* entry);

// src: reasoned name from the release call and free-list insertion.
void ReleaseOrRecycleEntry(void* owner, void* entry, bool release)
{
    uint8_t* const ownerBytes = static_cast<uint8_t*>(owner);
    if (release) {
        FUN_141b138c0(owner, entry);
        *reinterpret_cast<uint32_t*>(ownerBytes + 0x0c) -= 8;
        return;
    }

    void*& freeList = *reinterpret_cast<void**>(ownerBytes + 0x18);
    void* const previousHead = freeList;
    uint8_t* const entryBytes = static_cast<uint8_t*>(entry);
    *reinterpret_cast<uint32_t*>(entryBytes + 0x68) = 0;
    *reinterpret_cast<void**>(entryBytes + 0x20) = previousHead;
    freeList = entry;
}
}   // namespace f4m_1400b2830

// @f4 0x1400b28c0
namespace f4m_1400b28c0 {
void FUN_1400b28c0()
{
}
}   // namespace f4m_1400b28c0

// @f4 0x1400b28d0
namespace f4m_1400b28d0 {
// Does nothing (an empty override or callback).
void FUN_1400b28d0()
{
}
}   // namespace f4m_1400b28d0

// @f4 0x1400b28e0
namespace f4m_1400b28e0 {
// Does nothing (an empty override or callback).
void FUN_1400b28e0()
{
}
}   // namespace f4m_1400b28e0

// @f4 0x1400b28f0
namespace f4m_1400b28f0 {
// Does nothing (an empty override or callback).
void FUN_1400b28f0()
{
}
}   // namespace f4m_1400b28f0

// @f4 0x1400b2900
namespace f4m_1400b2900 {
// Does nothing (an empty override or callback).
void FUN_1400b2900()
{
}
}   // namespace f4m_1400b2900

// @f4 0x1400b2910
namespace f4m_1400b2910 {
// Does nothing (an empty override or callback).
void FUN_1400b2910()
{
}
}   // namespace f4m_1400b2910

// @f4 0x1400b2920
namespace f4m_1400b2920 {
// Does nothing (an empty override or callback).
void FUN_1400b2920()
{
}
}   // namespace f4m_1400b2920

// @f4 0x1400b2930
namespace f4m_1400b2930 {
// Does nothing (an empty override or callback).
void FUN_1400b2930()
{
}
}   // namespace f4m_1400b2930

// @f4 0x1400b2940
namespace f4m_1400b2940 {
// Does nothing (an empty override or callback).
void FUN_1400b2940()
{
}
}   // namespace f4m_1400b2940

// @f4 0x1400b2950
namespace f4m_1400b2950 {
// Does nothing (an empty override or callback).
void FUN_1400b2950()
{
}
}   // namespace f4m_1400b2950

// @f4 0x1400b2960
namespace f4m_1400b2960 {
// Does nothing (an empty override or callback).
void FUN_1400b2960()
{
}
}   // namespace f4m_1400b2960

// @f4 0x1400b2b70
namespace f4m_1400b2b70 {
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

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void FUN_1400b2b70(RefObjectPtrArray* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_1400b2b70

// @f4 0x1400b2bd0
namespace f4m_1400b2bd0 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

struct Entry
{
    uint64_t key;
    RefCountedObject* object;
};

struct EntryArray
{
    Entry* data;
};

void FUN_1400b2bd0(EntryArray* array, uint32_t start, uint32_t count)
{
    Entry* entries = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = entries[i].object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace f4m_1400b2bd0

// @f4 0x1400b2c20
namespace f4m_1400b2c20 {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::~BSFixedString  // src: modding community (Buffout 4 PDB)
    void FUN_141b41e60();

    uint8_t bytes[8];
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSFixedStringArray::DestructItems(uint32_t start, uint32_t count)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_141b41e60();
        ++item;
    }
}
}   // namespace f4m_1400b2c20

// @f4 0x1400b2c60
namespace f4m_1400b2c60 {
struct Ref { virtual void f0(); virtual void f1(); long refs; };
struct Entry { Ref* obj; void* pad8; void* pad10; };
struct Arr { Entry* data; };
void FUN_1400b2c60(Arr* arr, unsigned int start, unsigned int count)
{
    Entry* e = arr->data + start;
    if (!count) return;
    unsigned __int64 n = count;
    do {
        Ref* o = e->obj;
        if (o && _InterlockedDecrement(&o->refs) == 0) o->f1();
        ++e;
    } while (--n);
}
}   // namespace f4m_1400b2c60

// @f4 0x1400b2cb0
namespace f4m_1400b2cb0 {
void FUN_1400b2cb0()
{
}
}   // namespace f4m_1400b2cb0

// @f4 0x1400b2cc0
namespace f4m_1400b2cc0 {
struct Source2cc0 {
    uint64_t unk00; // 0x0
    uint64_t unk08; // 0x8
    uint64_t unk10; // 0x10
    void* entry;    // 0x18
    uint64_t unk20; // 0x20
    uint64_t cap;   // 0x28
};

struct Result2cc0 {
    uint64_t value; // 0x0
    uint64_t zero;  // 0x8
};

Result2cc0* FUN_1400b2cc0(Source2cc0* self, Result2cc0* out)
{
    uint64_t value = self->cap;
    void* entry = self->entry;
    if (entry) {
        uint64_t* p = (uint64_t*)((char*)entry + 0x100);
        if (value >= (uint64_t)p) {
            uint64_t candidate = *p;
            if (candidate) value = candidate;
        }
    }
    out->value = value;
    out->zero = 0;
    return out;
}
}   // namespace f4m_1400b2cc0

// @f4 0x1400b2d00
namespace f4m_1400b2d00 {
class Element;

struct List
{
    void* unk00;
    void* unk08;
    void* unk10;
    Element* head;
};

class Element
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void Visit(void* context);

    Element* next;
};

void FUN_1400b2d00(List* self, void* context)
{
    for (Element* e = self->head; e != nullptr; e = e->next)
        e->Visit(context);
}
}   // namespace f4m_1400b2d00

// @f4 0x1400b2d60
namespace f4m_1400b2d60 {
// src: reasoned name
bool FindValueForKey(const void* table, uint32_t key, uint32_t* value)
{
    typedef uint32_t Entry[2];

    const uint8_t* bytes = static_cast<const uint8_t*>(table);
    const uint32_t count = *reinterpret_cast<const uint32_t*>(bytes + 0x28);
    bool found = false;

    for (uint32_t index = 0; index < count; ++index) {
        const Entry* entries;
        if (*reinterpret_cast<const uint32_t*>(bytes + 0x18) & 0x80000000u)
            entries = reinterpret_cast<const Entry*>(bytes + 0x20);
        else
            entries = *reinterpret_cast<const Entry* const*>(bytes + 0x20);

        const uint32_t entryIndex = index;
        if (entries[index][0] == key) {
            index = count;
            found = true;
            *value = entries[entryIndex][1];
        }
    }

    return found;
}
}   // namespace f4m_1400b2d60

// @f4 0x1400b2e00
namespace f4m_1400b2e00 {
extern "C" void* FUN_140152c90(int x);
void FUN_1400b2e00(void* self)
{
    void* p = FUN_140152c90(*(int*)((char*)self + 0x34));
    if (!p) return;
    void** vt = (void**)(*(void**)p);
    ((void (*)(void*))vt[51])(p);
}
}   // namespace f4m_1400b2e00

// @f4 0x1400b2e80
namespace f4m_1400b2e80 {
extern "C" void* FUN_140152c90(int x);
void FUN_1400b2e80(void* self)
{
    void* p = FUN_140152c90(*(int*)((char*)self + 0x30));
    if (!p) return;
    void** vt = (void**)(*(void**)p);
    ((void (*)(void*))vt[51])(p);
}
}   // namespace f4m_1400b2e80

// @f4 0x1400b2fd0
namespace f4m_1400b2fd0 {
class MagicCaster;

// src: RTTI and CommonLibF4, MagicCaster::GetIsDualCasting, slot 0x17.
extern "C" bool FUN_1400b2fd0(const MagicCaster*)
{
    return false;
}
}   // namespace f4m_1400b2fd0

// @f4 0x1400b2fe0
namespace f4m_1400b2fe0 {
struct Self2fe0 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    unsigned int unk2a8 : 20;
    unsigned int flag : 1;
    unsigned int rest2a8 : 11;
};

struct Other2fe0 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    unsigned int unk110 : 20;
    unsigned int flag : 1;
    unsigned int rest110 : 11;
};

bool FUN_1400b2fe0(Self2fe0* s, Other2fe0* o) { bool b = o ? o->flag : s->flag; return b == false; }
}   // namespace f4m_1400b2fe0
