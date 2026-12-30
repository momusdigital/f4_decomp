// Functions of bnet/FixedVector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <algorithm>
#include <vector>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <cstring>
#include <assert.h>
#include <xutility>
#include <winsock2.h>
#include <memory>
#include <string.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <cstdint>
#include <xmemory>
#include <stdexcept>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSTArray.h"
#include <bitset>
#include <stddef.h>
#include <cstddef>
#include <stdarg.h>
#include <cstdarg>
#include "shared/FixedVectorBase.h"

// @f4 0x1425a9140
namespace ns_bnet_impl_FixedVector_dtor_StringCountryPair {
struct Obj {
    void* m_value;
};

void bnet_impl_FixedVector_dtor_StringCountryPair(Obj* self) { self->m_value = 0; }
}   // namespace ns_bnet_impl_FixedVector_dtor_StringCountryPair

// @f4 0x1425a9150
namespace ns_bnet_impl_FixedVector_operator_assign_StringCountryPair {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    uint64_t count;
    Entry entries[1];
};

Array* bnet_impl_FixedVector_operator_assign_StringCountryPair(Array* destination, Array* source)
{
    destination->count = 0;
    for (uint64_t index = 0; index < source->count; ++index)
    {
        Entry* entry = &destination->entries[index];
        if (entry)
            *entry = source->entries[index];
    }
    destination->count = source->count;
    source->count = 0;
    return destination;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_StringCountryPair

// @f4 0x1425aba80
// Does nothing (an empty override or callback).
void bnet_impl_FixedVector_ClearStaticBuffer_StringCountryPair()
{
}

// @f4 0x1425aba90
// Does nothing (an empty override or callback).
void bnet_impl_FixedVector_CopyStaticToDynamic_StringCountryPair()
{
}

// @f4 0x1425ac860
namespace ns_bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0 {
struct Elem {
    uint64_t a;
    uint64_t b;
};

struct Container {
    uint32_t count;
    uint32_t pad;
    Elem items[1];
};

Elem* bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0(Container* self, size_t index) {
    return &self->items[index];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0

// @f4 0x1425ac870
namespace ns_bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2 {
struct bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2_Entry
{
    uint8_t data[0x10];
};

// Reasoned: the entry at an index of the inline array at 0x8.
struct bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2_Table
{
    bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2_Entry* bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2(uint64_t index);

    uint8_t      unk00[0x8];
    bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2_Entry entries[1]; // 0x8
};

bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2_Entry* bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2_Table::bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2(uint64_t index)
{
    return &entries[index];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_StringCountryPair_237_0_2

// @f4 0x1425ac880
struct C {
    long long unk00;
    char unk08;
};

void* bnet_impl_FixedVector_begin_StringCountryPair_237_0(C* self)
{
    return &self->unk08;
}

// @f4 0x1425ac890
namespace ns_bnet_impl_FixedVector_begin_StringCountryPair_237_0_2 {
struct C {
    long long unk00;
    char unk08;
};

void* bnet_impl_FixedVector_begin_StringCountryPair_237_0_2(C* self)
{
    return &self->unk08;
}
}   // namespace ns_bnet_impl_FixedVector_begin_StringCountryPair_237_0_2

// @f4 0x1425ac8c0
int bnet_impl_FixedVector_capacity_StringCountryPair()
{
    return 237;
}

// @f4 0x1425ac8e0
namespace ns_bnet_impl_FixedVector_clear_StringCountryPair {
struct Obj {
    void* m_value;
};

void bnet_impl_FixedVector_clear_StringCountryPair(Obj* self) { self->m_value = 0; }
}   // namespace ns_bnet_impl_FixedVector_clear_StringCountryPair

// @f4 0x1425ac940
namespace ns_bnet_impl_FixedVector_end_StringCountryPair_237_0 {
// A 16-byte entry.
struct InlineEntry16
{
	void* m_key;    // 00
	void* m_value;  // 08
};

// A count followed by its entries in place.
struct InlineEntries
{
	unsigned long long m_count;     // 00
	InlineEntry16 m_entries[1]; // 08

	InlineEntry16* bnet_impl_FixedVector_end_StringCountryPair_237_0();
};

// The end of the entries: one past the last.
InlineEntry16* InlineEntries::bnet_impl_FixedVector_end_StringCountryPair_237_0()
{
	return m_entries + m_count;
}
}   // namespace ns_bnet_impl_FixedVector_end_StringCountryPair_237_0

// @f4 0x1425ac950
namespace ns_bnet_impl_FixedVector_end_StringCountryPair_237_0_2 {
// A 16-byte entry.
struct InlineEntry16
{
	void* m_key;    // 00
	void* m_value;  // 08
};

// A count followed by its entries in place.
struct InlineEntries
{
	unsigned long long m_count;     // 00
	InlineEntry16 m_entries[1]; // 08

	InlineEntry16* bnet_impl_FixedVector_end_StringCountryPair_237_0_2();
};

// The end of the entries: one past the last.
InlineEntry16* InlineEntries::bnet_impl_FixedVector_end_StringCountryPair_237_0_2()
{
	return m_entries + m_count;
}
}   // namespace ns_bnet_impl_FixedVector_end_StringCountryPair_237_0_2

// @f4 0x1425ac970
namespace ns_bnet_impl_FixedVector_push_back_StringCountryPair {
struct Cls {
    uint64_t count;
};

extern "C" void bnet_impl_FixedVector_push_back_StringCountryPair(Cls* self, const void* src)
{
    uint64_t idx = self->count + 1;
    if (idx <= 0xed) {
        uint8_t* dst = reinterpret_cast<uint8_t*>(self) - 8 + (idx << 4);
        if (dst != nullptr) {
            *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<const uint64_t*>(src);
            *reinterpret_cast<uint64_t*>(dst + 8) = *reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(src) + 8);
        }
        ++self->count;
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_StringCountryPair

// @f4 0x1425ac9d0
__int64 bnet_impl_FixedVector_size_StringCountryPair(const __int64* value)
{
    return *value;
}

// @f4 0x1425e9390
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* allocation);

struct ByteBuffer
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t readOffset;
};

void bnet_impl_FixedVector_dtor_OneToManyObserver(ByteBuffer* buffer)
{
    char* allocation = buffer->begin;
    if (allocation != buffer->end)
        buffer->end = allocation;

    buffer->readOffset = 0;
    if (allocation)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(allocation);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}

// @f4 0x1425e93e0
namespace ns_bnet_impl_FixedVector_dtor_ConfigurationEntry_40 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_ConfigurationEntry_40(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_ConfigurationEntry_40

// @f4 0x1425e9f60
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ConfigurationEntry_40 {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_bnet_ConfigurationEntry(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_ConfigurationEntry(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_bnet_ConfigurationEntry(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_ConfigurationEntry(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_ConfigurationEntry(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ConfigurationEntry_40

// @f4 0x1425ea560
void* bnet_impl_FixedVector_GetRefDynamicBuffer_OneToManyObserver_ConfigurationEntry_10(void* value)
{
    return value;
}

// @f4 0x1425ea570
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_OneToManyObserver_ConfigurationEntry_10_2(void* object)
{
    return object;
}

// @f4 0x1425ea580
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ConfigurationEntry_40(void* value)
{
    return value;
}

// @f4 0x1425ea590
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ConfigurationEntry_40_2(void* value)
{
    return value;
}

// @f4 0x1425eb5c0
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ConfigurationEntry_40(void* self, uint64_t newCap);
extern void std_vector_push_back_bnet_ConfigurationEntry_2(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_ConfigurationEntry_40(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x28) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ConfigurationEntry_40(self, nextCount);
            std_vector_push_back_bnet_ConfigurationEntry_2(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_bnet_ConfigurationEntry_2(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1425ec180
namespace ns_bnet_impl_FixedVector_ctor_UniquePtr {

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_UniquePtr(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_UniquePtr(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_UniquePtr

// @f4 0x1425ec370
namespace ns_bnet_impl_FixedVector_dtor_UniquePtr {
// src: PDB 1.10.155 0x1425ec370
// A fixed-vector destructor: clear the owned elements, then hand the object
// to the base destructor for buffer release.

void bnet_impl_FixedVector_clear_UniquePtr(void* self);
void std_vector_Tidy_Job(void* self);

struct ElementGuard
{
    void* unused;
    ~ElementGuard()
    {
        std_vector_Tidy_Job(this);
    }
};

struct FixedVector
{
    ElementGuard elements;
    ~FixedVector()
    {
        bnet_impl_FixedVector_clear_UniquePtr(this);
    }
};

void bnet_impl_FixedVector_dtor_UniquePtr(FixedVector* self)
{
    self->FixedVector::~FixedVector();
}
}   // namespace ns_bnet_impl_FixedVector_dtor_UniquePtr

// @f4 0x1425ec420
namespace ns_bnet_impl_FixedVector_operator_assign_UniquePtr {
struct OwnedEntry
{
    void* object;
    void (*release)(void* object);

    explicit OwnedEntry(OwnedEntry* source)
        : object(source->object), release(source->release)
    {
        source->object = 0;
        source->release = 0;
    }
};

struct InlineEntryArray;
void bnet_impl_FixedVector_clear_UniquePtr(InlineEntryArray* array);
void std_vector_Tidy_Job(InlineEntryArray* array);

struct InlineEntryArray
{
    OwnedEntry* heapBegin;
    OwnedEntry* heapEnd;
    OwnedEntry* heapCapacityEnd;
    size_t inlineCount;

    OwnedEntry* InlineEntries() { return reinterpret_cast<OwnedEntry*>(this + 1); }
    InlineEntryArray* bnet_impl_FixedVector_operator_assign_UniquePtr(InlineEntryArray& source);
};

InlineEntryArray* InlineEntryArray::bnet_impl_FixedVector_operator_assign_UniquePtr(InlineEntryArray& source)
{
    bnet_impl_FixedVector_clear_UniquePtr(this);
    if (source.heapBegin == source.heapEnd)
    {
        for (size_t index = 0; index < source.inlineCount; ++index)
            new (InlineEntries() + index) OwnedEntry(source.InlineEntries() + index);
        inlineCount = source.inlineCount;
        bnet_impl_FixedVector_clear_UniquePtr(&source);
    }
    else
    {
        if (this != &source)
        {
            std_vector_Tidy_Job(this);
            heapBegin = source.heapBegin;
            heapEnd = source.heapEnd;
            heapCapacityEnd = source.heapCapacityEnd;
            source.heapBegin = 0;
            source.heapEnd = 0;
            source.heapCapacityEnd = 0;
        }
        inlineCount = source.inlineCount;
        source.inlineCount = 0;
    }
    return this;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_UniquePtr

// @f4 0x1425eca10
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UniquePtr {
// One registered slot: a value and the callback that was registered with it.  src: reasoned name
struct CallbackSlot {
    void* value;                    // 0x00
    void (*callback)(void* value);  // 0x08
};

// A fixed-capacity table of callback slots.  src: reasoned name
struct CallbackTable {
    char pad00[0x18];
    uint64_t count;         // 0x18
    CallbackSlot slots[1];  // 0x20
};

// Fires every registered callback with its value, then clears the value.  src: reasoned name
void CallbackTable_Flush(CallbackTable* self)
{
    for (uint64_t i = 0; i < self->count; ++i) {
        CallbackSlot* slot = &self->slots[i];
        if (slot->callback != NULL)
            slot->callback(slot->value);
        slot->value = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UniquePtr

// @f4 0x1425eca70
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UniquePtr {
struct CallbackItem
{
    void* arg;
    void (*callback)(void*);
};

struct CallbackQueue
{
    CallbackItem* first;
    CallbackItem* last;
    CallbackItem* endCap;
    uint64_t count;
    CallbackItem items[1];
};

extern char str_vector_T_too_long;
extern void (*imp_Xlength_error_std_YAXPEBD_Z)(const char*);

void std_vector_Reallocate_Job(CallbackQueue* queue, uint64_t size);
void std_vector_Reserve_Job(CallbackQueue* queue, int flag);

void bnet_impl_FixedVector_CopyStaticToDynamic_UniquePtr(CallbackQueue* queue, uint64_t size)
{
    uint64_t capacity = queue->endCap - queue->first;
    if (capacity < size)
    {
        if (size > 0x0fffffffffffffffULL)
        {
            imp_Xlength_error_std_YAXPEBD_Z(&str_vector_T_too_long);
            __assume(0);
        }
        std_vector_Reallocate_Job(queue, size);
    }

    for (uint64_t i = 0; i < queue->count; ++i)
    {
        CallbackItem* item = &queue->items[i];
        CallbackItem* last = queue->last;
        if (item < last && queue->first <= item)
        {
            uint64_t index = ((uintptr_t)item - (uintptr_t)queue->first) / sizeof(CallbackItem);
            if (last == queue->endCap)
                std_vector_Reserve_Job(queue, 1);
            CallbackItem* dst = queue->last;
            CallbackItem* src = queue->first + index;
            if (dst)
            {
                *dst = *src;
                src->arg = 0;
                src->callback = 0;
            }
        }
        else
        {
            if (last == queue->endCap)
                std_vector_Reserve_Job(queue, 1);
            CallbackItem* dst = queue->last;
            if (dst)
            {
                *dst = *item;
                item->arg = 0;
                item->callback = 0;
            }
        }
        ++queue->last;
    }

    for (uint64_t j = 0; j < queue->count; ++j)
    {
        CallbackItem* item = &queue->items[j];
        if (item->callback)
            item->callback(item->arg);
        item->arg = 0;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_UniquePtr

// @f4 0x1425eccc0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_UniquePtr_Job_10(void* object)
{
    return object;
}

// @f4 0x1425eccd0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_UniquePtr_Job_10_2(void* object)
{
    return object;
}

// @f4 0x1425ecd10
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_UniquePtr()
{
    return true;
}

// @f4 0x1425ecd20
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UniquePtr {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_UniquePtr();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_UniquePtr()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UniquePtr

// @f4 0x1425ecd30
void* bnet_impl_FixedVector_MoveDynamicBuffer_UniquePtr(void* value)
{
    return value;
}

// @f4 0x1425ed090
namespace ns_bnet_impl_FixedVector_clear_UniquePtr {
// Job smart pointer: the object plus the function that destroys it.
struct UniquePtrJob
{
    void* object;
    void (*destroy)(void*);
};

// bnet::_impl::FixedVector<bnet::UniquePtr<bnet::Job>, 10, 1,
//     bnet::_impl::StdAllocator<bnet::UniquePtr<bnet::Job>>>  // src: PDB 1.10.155
class FixedVector
{
public:
    UniquePtrJob* first;     // heap storage begin
    UniquePtrJob* last;      // heap storage end
    UniquePtrJob* allocated; // heap storage capacity end
    size_t inlineCount;
    UniquePtrJob inlineItems[10];
};

// std::vector<bnet::UniquePtr<bnet::Job>, bnet::_impl::StdAllocator<...>>::clear
void std_vector_clear_UniquePtr();

// Empties the vector's heap storage when it spilled, otherwise destroys the
// objects in the inline slots one by one.  // src: PDB 1.10.155
void bnet_impl_FixedVector_clear_UniquePtr(FixedVector* a)
{
    if (a->first == a->last)
    {
        size_t i = 0;
        if (i < a->inlineCount)
        {
            UniquePtrJob* item = a->inlineItems;
            do
            {
                if (item->destroy != nullptr)
                    item->destroy(item->object);
                item->object = nullptr;
                ++i;
                ++item;
            } while (i < a->inlineCount);
        }
        else
        {
            a->inlineCount = 0;
            return;
        }
        a->inlineCount = 0;
    }
    else
    {
        std_vector_clear_UniquePtr();
        a->inlineCount = 0;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_UniquePtr

// @f4 0x1425ed330
namespace ns_bnet_impl_FixedVector_push_back_UniquePtr {
// src: reasoned name unknown; kept as the placeholder.

// A movable pair of pointers: moving leaves the source empty.
struct Element {
    void* first;
    void* second;

    Element(Element& arOther) : first(arOther.first), second(arOther.second)
    {
        arOther.first = 0;
        arOther.second = 0;
    }
};

// Up to ten elements live inline; past that they move to a heap vector.
struct SmallVector {
    Element* heapBegin;
    Element* heapEnd;
    Element* heapCapacity;
    size_t count;
    uint8_t inlineStorage[10 * sizeof(Element)];

    void bnet_impl_FixedVector_push_back_UniquePtr(Element& arElement);
};

void bnet_impl_FixedVector_CopyStaticToDynamic_UniquePtr(SmallVector* apVector, size_t auiCount);
void std_vector_push_back_Job(SmallVector* apVector, Element& arElement);

// Appends an element, moving it into the inline storage while it fits.
void SmallVector::bnet_impl_FixedVector_push_back_UniquePtr(Element& arElement)
{
    if (heapBegin != heapEnd) {
        std_vector_push_back_Job(this, arElement);
    } else {
        size_t newCount = count + 1;
        if (newCount > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_UniquePtr(this, newCount);
            std_vector_push_back_Job(this, arElement);
        } else {
            new (reinterpret_cast<Element*>(inlineStorage) + newCount - 1) Element(arElement);
            ++count;
            return;
        }
    }
    count = heapEnd - heapBegin;
}
}   // namespace ns_bnet_impl_FixedVector_push_back_UniquePtr

// @f4 0x1425ed450
namespace ns_bnet_impl_FixedVector_reserve_UniquePtr {
struct Item {
    uint8_t data[0x10];
};

extern "C" void __fastcall std_vector_Reallocate_Job(void* v, size_t n);

struct Vec {
    Item* first;
    Item* last;
    Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0xfffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_Job(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 10;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct Helper {
    // src: reasoned name
    static void EnsureVecCap(Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void Helper::EnsureVecCap(Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_UniquePtr

// @f4 0x1425ed4f0
namespace ns_bnet_impl_FixedVector_resize_UniquePtr {
// Callback table with a small inline buffer of sixteen slots.
struct CallbackSlot {
    void* object;
    void (*release)(void*);
};

inline void ClearSlot(CallbackSlot* slot) {
    if (slot) {
        slot->object = 0;
        slot->release = 0;
    }
}

struct CallbackTable {
    CallbackSlot* begin;
    CallbackSlot* end;
    CallbackSlot* capacity;
    uint64_t count;
    CallbackSlot slots[1];
};

extern void std_vector_resize_UniquePtr(CallbackTable* table, uint64_t count);
extern void bnet_impl_FixedVector_CopyStaticToDynamic_UniquePtr(CallbackTable* table, uint64_t count);

void bnet_impl_FixedVector_resize_UniquePtr(CallbackTable* table, uint64_t count)
{
    if (table->begin != table->end) {
        std_vector_resize_UniquePtr(table, count);
        table->count = static_cast<uint64_t>(table->end - table->begin);
        return;
    }

    if (count > table->count) {
        if (count > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_UniquePtr(table, count);
            std_vector_resize_UniquePtr(table, count);
            table->count = static_cast<uint64_t>(table->end - table->begin);
            return;
        }
        const uint64_t current = table->count;
        for (uint64_t i = current; i < count; ++i) {
            ClearSlot(&table->slots[i]);
        }
    } else {
        for (uint64_t i = count; i < table->count; ++i) {
            CallbackSlot& slot = table->slots[i];
            if (slot.release)
                slot.release(slot.object);
            slot.object = 0;
        }
    }
    table->count = count;
}
}   // namespace ns_bnet_impl_FixedVector_resize_UniquePtr

// @f4 0x1425f2680
namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_operator_assign {
// src: reasoned name unknown; kept as the placeholder.
// Assignment of a small-buffer array of 32-bit values: the heap part is copied by std_vector_int_bnet_impl_StdAllocator_int_operator_assign, and when the source
// keeps its values inline those are copied element by element.

struct SmallArray
{
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;
    size_t count;
    uint32_t local[1];

    void std_vector_int_bnet_impl_StdAllocator_int_operator_assign(const SmallArray& other);
    SmallArray& bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_operator_assign(const SmallArray& other);
};

SmallArray& SmallArray::bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_operator_assign(const SmallArray& other)
{
    if (first != last)
        last = first;
    count = 0;
    std_vector_int_bnet_impl_StdAllocator_int_operator_assign(other);
    if (other.first == other.last)
    {
        for (size_t i = 0; i < other.count; ++i)
            new (&local[i]) uint32_t(other.local[i]);
    }
    count = other.count;
    return *this;
}
}   // namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_operator_assign

// @f4 0x1425f2700
namespace ns_bnet_impl_FixedVector_operator_assign_uint64 {
// Element block that lives inside the owning object.
struct InlineArray {
    void* data;           // 0x00
    void* storage;        // 0x08
    uint32_t capacity;    // 0x10
    uint32_t unused;      // 0x14
    uint64_t count;       // 0x18
    uint64_t items[1];    // 0x20
};

void std_vector_operator_assign_uint64(InlineArray* self, const InlineArray* src);

InlineArray* bnet_impl_FixedVector_operator_assign_uint64(InlineArray* self, const InlineArray* src)
{
    if (self->data != self->storage)
        self->storage = self->data;
    self->count = 0;
    std_vector_operator_assign_uint64(self, src);
    if (src->data == src->storage) {
        for (uint64_t i = 0; i < src->count; ++i)
            new (&self->items[i]) uint64_t(src->items[i]);
    }
    self->count = src->count;
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_uint64

// @f4 0x1425f3b00
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_int_4 {
struct Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_int_bnet_impl_StdAllocator_int_Reallocate(Holder* self, size_t n);
extern "C" void __fastcall std_vector_int_bnet_impl_StdAllocator_int_Reserve(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_int_4

// @f4 0x1425f3bf0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_OneToManyObserver {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_OneToManyObserver(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_OneToManyObserver(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_OneToManyObserver(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_OneToManyObserver(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_OneToManyObserver(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_OneToManyObserver

// @f4 0x1425f3ce0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_BNetErrorResult {
struct VectorEntry
{
    uint8_t storage[0x118];
};

struct EntryVector
{
    VectorEntry* begin;
    VectorEntry* end;
    VectorEntry* capacityEnd;
};

struct EntryBatch
{
    EntryVector output;
    size_t pendingCount;
    const VectorEntry* Pending() const
    {
        return reinterpret_cast<const VectorEntry*>(this + 1);
    }
};

void std_vector_Reallocate_BNetErrorResult(EntryVector* vector, size_t capacity);
void std_vector_push_back_bnet_BNetErrorResult(EntryVector* vector, const VectorEntry& value);

void bnet_impl_FixedVector_CopyStaticToDynamic_BNetErrorResult(EntryBatch* batch, size_t capacity)
{
    EntryVector& output = batch->output;
    if (static_cast<size_t>(output.capacityEnd - output.begin) < capacity)
    {
        if (capacity > SIZE_MAX / sizeof(VectorEntry))
        {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_BNetErrorResult(&output, capacity);
    }

    for (size_t index = 0; index < batch->pendingCount; ++index)
    {
        std_vector_push_back_bnet_BNetErrorResult(&output, batch->Pending()[index]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_BNetErrorResult

// @f4 0x1425f3d80
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_4_1 {
extern const char str_vector_T_too_long[];  // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Storage layout of bnet::_impl::FixedVector<unsigned __int64,4,1,StdAllocator<unsigned __int64> > (src: PDB 1.10.155)
struct FixedVectorU64
{
    unsigned __int64* first;            // 0x00
    unsigned __int64* lastElt;          // 0x08
    unsigned __int64* storageEnd;       // 0x10
    size_t staticCount;                 // 0x18
    unsigned __int64 staticData[4];     // 0x20
};

extern "C" void std_vector_Reallocate_bnet(FixedVectorU64* self, size_t n);  // _Reallocate  // src: PDB 1.10.155
extern "C" void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(FixedVectorU64* self, size_t n);  // _Reserve     // src: PDB 1.10.155

// CopyStaticToDynamic (src: PDB 1.10.155)
void bnet_impl_FixedVector_CopyStaticToDynamic_4_1(FixedVectorU64* self, size_t n)
{
    if ((size_t)(self->storageEnd - self->first) < n)
    {
        if (n > 0x1FFFFFFFFFFFFFFFULL)
            std::_Xlength_error(str_vector_T_too_long);
        std_vector_Reallocate_bnet(self, n);
    }

    for (size_t i = 0; i < self->staticCount; ++i)
    {
        unsigned __int64* staticPtr = self->staticData + i;
        unsigned __int64* lastPtr = self->lastElt;
        if (staticPtr < lastPtr && self->first <= staticPtr)
        {
            size_t index = staticPtr - self->first;
            if (lastPtr == self->storageEnd)
                std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(self, 1);
            if (self->lastElt != nullptr)
                *self->lastElt = self->first[index];
        }
        else
        {
            if (lastPtr == self->storageEnd)
                std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(self, 1);
            if (self->lastElt != nullptr)
                *self->lastElt = *staticPtr;
        }
        ++self->lastElt;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_4_1

// @f4 0x1425f7860
namespace ns_bnet_impl_FixedVector_erase {
namespace bnet {

struct NetworkErrorEntry {
    unsigned __int64 uiCode;
    unsigned __int64 uiReserved;
    unsigned __int64 uiLength;
    char acText[0x100];
};

}  // namespace bnet

typedef std::vector<bnet::NetworkErrorEntry> NetworkErrorVector;

bnet::NetworkErrorEntry* std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(
    bnet::NetworkErrorEntry* apFirst,
    bnet::NetworkErrorEntry* apLast,
    bnet::NetworkErrorEntry* apDest,
    std::_Nonscalar_ptr_iterator_tag);

template <class InIt, class OutIt>
inline OutIt MoveNetworkErrors(InIt apFirst, InIt apLast, OutIt apDest)
{
    return std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(apFirst, apLast, apDest, std::_Ptr_cat(apFirst, apDest));
}

struct NetworkErrorFixedVector {
    bool IsUsingStaticBuffer() const { return kHeap._Myfirst == kHeap._Mylast; }
    bnet::NetworkErrorEntry* begin() { return !IsUsingStaticBuffer() ? &*kHeap.begin() : acStatic; }
    bnet::NetworkErrorEntry* end() { return !IsUsingStaticBuffer() ? &*kHeap.begin() + uiCount : acStatic + uiCount; }
    bnet::NetworkErrorEntry* erase(const bnet::NetworkErrorEntry* apFirst, const bnet::NetworkErrorEntry* apLast);

    NetworkErrorVector::iterator EraseHeap(NetworkErrorVector::const_iterator akFirst, NetworkErrorVector::const_iterator akLast)
    {
        if (akFirst == kHeap.begin() && akLast == kHeap.end()) {
            kHeap.clear();
        } else if (akFirst != akLast) {
            NetworkErrorVector::iterator kFirst = kHeap._Make_iter(akFirst);
            NetworkErrorVector::iterator kLast = kHeap._Make_iter(akLast);
            if (kFirst != kLast) {
                bnet::NetworkErrorEntry* pEnd = MoveNetworkErrors(kLast._Ptr, kHeap._Mylast, kFirst._Ptr);
                kHeap._Mylast = pEnd;
            }
        }
        return kHeap._Make_iter(akFirst);
    }

    NetworkErrorVector kHeap;
    unsigned __int64 uiCount;
    bnet::NetworkErrorEntry acStatic[3];
};

// src: reasoned name 0x1425f7860: bnet::_impl::FixedVector<NetworkErrorEntry, 3>::erase(first, last)
bnet::NetworkErrorEntry* NetworkErrorFixedVector::erase(const bnet::NetworkErrorEntry* apFirst, const bnet::NetworkErrorEntry* apLast)
{
    if (!IsUsingStaticBuffer()) {
        NetworkErrorVector::iterator kIt = EraseHeap(kHeap.begin() + (apFirst - &*kHeap.begin()), kHeap.begin() + (apLast - &*kHeap.begin()));
        bnet::NetworkErrorEntry* pResult = begin() + (kIt - kHeap.begin());
        uiCount = kHeap.size();
        return pResult;
    }

    // Q14: separate pointer for the static base matches the register assignment of the base and position.
    bnet::NetworkErrorEntry* const pStatic = acStatic;
    bnet::NetworkErrorEntry* pPosition = acStatic + (apFirst - pStatic);
    if (apFirst == pStatic && apLast == acStatic + uiCount) {
        uiCount = 0;
    } else if (apFirst != apLast) {
        const unsigned __int64 uiErased = apLast - apFirst;
        // Q14: explicit temporaries for the move range match the argument register schedule.
        bnet::NetworkErrorEntry* pLast = pPosition + uiErased;
        bnet::NetworkErrorEntry* pEnd = end();
        MoveNetworkErrors(pLast, pEnd, pPosition);
        uiCount -= uiErased;
    }
    return pPosition;
}
}   // namespace ns_bnet_impl_FixedVector_erase

// @f4 0x1425f7a20
namespace ns_bnet_impl_FixedVector_erase_2 {
struct BNetErrorResult
{
	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
};

struct MoveTag
{
};

BNetErrorResult* std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(BNetErrorResult* a_first, BNetErrorResult* a_last, BNetErrorResult* a_dest, MoveTag a_tag);

struct ElementCursor
{
	BNetErrorResult* ptr;
};

struct FixedVector
{
	BNetErrorResult* m_begin;
	BNetErrorResult* m_end;
	unsigned long long unk10;
	long long m_count;
	BNetErrorResult m_inline;

	BNetErrorResult* bnet_impl_FixedVector_erase_2(BNetErrorResult* a_where);
};

BNetErrorResult* bnet_impl_FixedVector_erase(FixedVector* a_vector, BNetErrorResult* a_first, BNetErrorResult* a_last);

BNetErrorResult* FixedVector::bnet_impl_FixedVector_erase_2(BNetErrorResult* a_where)
{
	if (m_begin != m_end) {
		ElementCursor element = { &m_begin[a_where - m_begin] };
		MoveTag tag;
		std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(element.ptr + 1, m_end, element.ptr, tag);
		--m_end;
		BNetErrorResult* data = m_begin;
		if (m_begin == m_end)
			data = &m_inline;
		m_count = m_end - m_begin;
		return data + (element.ptr - m_begin);
	}
	return bnet_impl_FixedVector_erase(this, a_where, a_where + 1);
}
}   // namespace ns_bnet_impl_FixedVector_erase_2

// @f4 0x1425f7f00
namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_push_back {
extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_int_4(void* self, uint64_t count);
extern "C" void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(void* self, void* value);

struct Cls {
    void* begin;
    void* end;
    uint64_t unk10;
    uint64_t count;
    uint8_t unk20[0x1c];
    uint32_t inlineData[4];
};

extern "C" void bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_push_back(Cls* self, void* value)
{
    if (self->begin == self->end) {
        uint64_t n = self->count + 1;
        if (n > 4) {
            bnet_impl_FixedVector_CopyStaticToDynamic_int_4(self, n);
            std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(self, value);
            self->count = (static_cast<uint8_t*>(self->end) - static_cast<uint8_t*>(self->begin)) >> 2;
            return;
        }
        uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c + n * 4);
        if (slot != nullptr) {
            *slot = *static_cast<uint32_t*>(value);
        }
        ++self->count;
        return;
    }
    std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(self, value);
    self->count = (static_cast<uint8_t*>(self->end) - static_cast<uint8_t*>(self->begin)) >> 2;
}
}   // namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_push_back

// @f4 0x1425f7f80
extern void bnet_impl_FixedVector_CopyStaticToDynamic_OneToManyObserver(void* self, uint64_t newCap);
extern void std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry_2(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_OneToManyObserver(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0xa) {
            bnet_impl_FixedVector_CopyStaticToDynamic_OneToManyObserver(self, nextCount);
            std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry_2(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry_2(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1425f8000
namespace ns_bnet_impl_FixedVector_push_back_BNetErrorResult {
namespace bnet
{
	namespace _impl
	{
		template <class T>
		class StdAllocator
		{
		};

		namespace _detail
		{
			template <class CharT, size_t N, int A, int B, class Alloc>
			class FixedString
			{
			public:
				FixedString() : uiLength(0) { Buffer[0] = 0; }

				const CharT* data() const { return Buffer; }
				size_t size() const { return uiLength; }

			private:
				void Append(const CharT* apString, size_t auiLength);

			public:
				FixedString& operator=(const FixedString& arString);
				FixedString(const FixedString& arString) : uiLength(0)
				{
					Buffer[0] = 0;
					Append(arString.data(), arString.size());
				}

				CharT* pHeap;
				size_t uiLength;
				CharT Buffer[N];
			};
		}
	}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > BnetString;

// A key and its string value (0x118 bytes).
struct KeyedString
{
	unsigned __int64 uiKey;
	BnetString Value;
};

// A vector of KeyedString that keeps up to three elements inline before moving to the heap.
class KeyedStringSmallVector
{
public:
	void bnet_impl_FixedVector_push_back_BNetErrorResult(const KeyedString& arElement);
	void std_vector_push_back_bnet_BNetErrorResult_2(const KeyedString& arElement);
	void bnet_impl_FixedVector_CopyStaticToDynamic_BNetErrorResult(size_t auiCount);

	KeyedString* pBegin;
	KeyedString* pEnd;
	KeyedString* pCapacityEnd;
	size_t uiSize;
	KeyedString Inline[3];
};

void KeyedStringSmallVector::bnet_impl_FixedVector_push_back_BNetErrorResult(const KeyedString& arElement)
{
	if (pBegin != pEnd)
	{
		std_vector_push_back_bnet_BNetErrorResult_2(arElement);
		uiSize = pEnd - pBegin;
	}
	else
	{
		const size_t newSize = uiSize + 1;
		if (newSize > 3)
		{
			bnet_impl_FixedVector_CopyStaticToDynamic_BNetErrorResult(newSize);
			std_vector_push_back_bnet_BNetErrorResult_2(arElement);
			uiSize = pEnd - pBegin;
		}
		else
		{
			KeyedString* pSlot = &Inline[newSize - 1];
			new (pSlot) KeyedString(arElement);
			++uiSize;
		}
	}
}
}   // namespace ns_bnet_impl_FixedVector_push_back_BNetErrorResult

// @f4 0x1425f80e0
extern void bnet_impl_FixedVector_CopyStaticToDynamic_4_1(void* self, uint64_t newCap);
extern void std_vector_push_back_uint64_bnet_2(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_uint64(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x4) {
            bnet_impl_FixedVector_CopyStaticToDynamic_4_1(self, nextCount);
            std_vector_push_back_uint64_bnet_2(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_uint64_bnet_2(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1425f85d0
namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_reserve {
struct Item {
    uint8_t data[0x4];
};

extern "C" void __fastcall std_vector_int_bnet_impl_StdAllocator_int_Reallocate(void* v, size_t n);

struct Vec {
    Item* first;
    Item* last;
    Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x3fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_int_bnet_impl_StdAllocator_int_Reallocate(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 4;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct Helper {
    // src: reasoned name
    static void EnsureVecCap(Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void Helper::EnsureVecCap(Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_reserve

// @f4 0x1425f8630
namespace ns_bnet_impl_FixedVector_reserve_4 {
struct Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_bnet(void* v, size_t n);

struct Vec {
    Item* first;
    Item* last;
    Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_bnet(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 4;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct Helper {
    // src: reasoned name
    static void EnsureVecCap(Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void Helper::EnsureVecCap(Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_4

// @f4 0x1425fcf30
namespace ns_bnet_impl_FixedVector_StaticBuffer_UniquePtr {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_UniquePtr(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_UniquePtr

// @f4 0x14260bb00
namespace ns_bnet_impl_FixedVector_wchar_t_3_1_bnet_impl_StdAllocator_wchar_t_dtor {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_wchar_t_3_1_bnet_impl_StdAllocator_wchar_t_dtor(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_wchar_t_3_1_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x14260bb50
namespace ns_bnet_impl_FixedVector_dtor_JsonBuilder {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_JsonBuilder(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_JsonBuilder

// @f4 0x14260bba0
namespace ns_bnet_impl_FixedVector_dtor_NetString {

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct HeapVector;
// bnet_impl_FixedVector_dtor_NetString: destroy the live element range, then release the backing block.
// The catch keeps a cleared state if element destruction throws.
// src: the RTTI-named DestroyRange callee and the field layout of its element stride.
struct Elem;
void bnet_impl_FixedVector_ClearStaticBuffer_HttpHeader(HeapVector* self);
void std_vector_Destroy_NetString(HeapVector* self, Elem* first, Elem* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            std_vector_Destroy_NetString(this, first, last);
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Elem* first;
    Elem* last;
    Elem* limit;
};

struct VectorState
{
    __forceinline ~VectorState()
    {
        Elem* first = heap.first;
        Elem* last = heap.last;
        if (first == last)
            bnet_impl_FixedVector_ClearStaticBuffer_HttpHeader(&heap);
        else
        {
            std_vector_Destroy_NetString(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void bnet_impl_FixedVector_dtor_NetString(VectorState* self)
{
    self->~VectorState();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_NetString

// @f4 0x14260d770
// Does nothing (an empty override or callback).
void bnet_impl_FixedVector_ClearStaticBuffer_wchar_t()
{
}

// @f4 0x14260d780
// Does nothing (an empty override or callback).
void bnet_impl_FixedVector_ClearStaticBuffer_JsonBuilder()
{
}

// @f4 0x14260d790
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_HttpHeader {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* object);

struct ResourcePair {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x68];
    void* unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint8_t unk98[0x1FA8];
};

struct ResourceTable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    ResourcePair entries[1];
};

void bnet_impl_FixedVector_ClearStaticBuffer_HttpHeader(ResourceTable* table)
{
    for (uint64_t i = 0; i < table->count; ++i) {
        ResourcePair* entry = &table->entries[i];
        if (entry->unk80 != 0) {
            bnet_impl_detail_ToValue_ctor_helper(entry->unk80);
            entry->unk80 = 0;
            entry->unk88 = 0;
            entry->unk90 = 0;
        }
        if (entry->unk00 != 0) {
            bnet_impl_detail_ToValue_ctor_helper(entry->unk00);
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_HttpHeader

// @f4 0x14260e0f0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t {
// bnet::_impl::FixedVector<wchar_t*,3,1,bnet::_impl::StdAllocator<wchar_t*>>::CopyStaticToDynamic // src: PDB 1.10.155
struct FixedVectorStorage
{
    wchar_t** first;
    wchar_t** last;
    wchar_t** end;
    unsigned __int64 staticSize;
    wchar_t* staticValues[3];
    void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(unsigned __int64 requestedSize);
};

extern const char str_vector_T_too_long[];
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}
extern "C"
{
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate();
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(FixedVectorStorage*, int);
}

void FixedVectorStorage::bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(unsigned __int64 requestedSize)
{
    FixedVectorStorage* vector = this;
    if (static_cast<unsigned __int64>(vector->end - vector->first) < requestedSize)
    {
        if (requestedSize > 0x1FFFFFFFFFFFFFFFULL)
            std::_Xlength_error(str_vector_T_too_long);
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate();
    }

    unsigned __int64 index = 0;
    if (vector->staticSize > index)
    {
        wchar_t** staticElement = vector->staticValues;
        do
        {
            wchar_t** last = vector->last;
            if (staticElement >= last || vector->first > staticElement)
            {
                if (last == vector->end)
                    std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(vector, 1);
                wchar_t** destination = vector->last;
                if (destination != nullptr)
                    *destination = *staticElement;
            }
            else
            {
                unsigned __int64 sourceIndex = static_cast<unsigned __int64>(staticElement - vector->first);
                if (last == vector->end)
                    std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(vector, 1);
                wchar_t** destination = vector->last;
                if (destination != nullptr)
                    *destination = vector->first[sourceIndex];
            }
            vector->last += 1;
            ++index;
            ++staticElement;
        } while (index < vector->staticSize);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t

// @f4 0x14260e1e0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_NetString {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

extern "C" void std_vector_Reallocate_NetString(void* self, size_t count);
extern "C" void std_vector_push_back_NetString(void* self, void* slot);

struct Slot {
    void* data00;
    void* finish00;
    void* capacity00;
    uint8_t pad18[0x68];
    void* data80;
    void* finish80;
    void* capacity80;
    uint8_t pad98[0x1fa8];
};

struct Pool {
    void* begin;
    void* end;
    void* limit;
    size_t slotCount;
    Slot slots[1];
};

extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_HttpHeader(Pool* self, size_t count)
{
    size_t capacity = (static_cast<char*>(self->limit) - static_cast<char*>(self->begin)) / 0x2040;
    if (capacity < count) {
        if (count > 0x7f01fc07f01fcULL)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_NetString(self, count);
    }

    for (size_t i = 0; i < self->slotCount; ++i)
        std_vector_push_back_NetString(self, reinterpret_cast<char*>(self) + 0x20 + i * 0x2040);

    size_t j = 0;
    if (self->slotCount > 0) {
        Slot* slot = reinterpret_cast<Slot*>(reinterpret_cast<char*>(self) + 0xa0);
        do {
            if (slot->data00) {
                bnet_impl_detail_ToValue_ctor_helper(slot->data00);
                slot->data00 = 0;
                slot->finish00 = 0;
                slot->capacity00 = 0;
            }
            if (reinterpret_cast<Slot*>(reinterpret_cast<char*>(slot) - 0x80)->data00) {
                bnet_impl_detail_ToValue_ctor_helper(reinterpret_cast<Slot*>(reinterpret_cast<char*>(slot) - 0x80)->data00);
                reinterpret_cast<Slot*>(reinterpret_cast<char*>(slot) - 0x80)->data00 = 0;
                reinterpret_cast<Slot*>(reinterpret_cast<char*>(slot) - 0x80)->finish00 = 0;
                reinterpret_cast<Slot*>(reinterpret_cast<char*>(slot) - 0x80)->capacity00 = 0;
            }
            slot = reinterpret_cast<Slot*>(reinterpret_cast<char*>(slot) + 0x2040);
            ++j;
        } while (j < self->slotCount);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_NetString

// @f4 0x14260e910
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_wchar_t_3(void* object)
{
    return object;
}

// @f4 0x14260e920
void* bnet_impl_FixedVector_GetRefDynamicBuffer_wchar_t_3_2(void* value)
{
    return value;
}

// @f4 0x14260e930
void* bnet_impl_FixedVector_GetRefDynamicBuffer_JsonBuilder(void* value)
{
    return value;
}

// @f4 0x14260e940
void* bnet_impl_FixedVector_GetRefDynamicBuffer_HttpHeader_NetString_48(void* value)
{
    return value;
}

// @f4 0x14260e950
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_HttpHeader_NetString_48_2(void* object)
{
    return object;
}

// @f4 0x14260eaa0
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_wchar_t()
{
    return true;
}

// @f4 0x14260eab0
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_NetString()
{
    return true;
}

// @f4 0x14260eb50
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_wchar_t {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_wchar_t();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_wchar_t()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_wchar_t

// @f4 0x14260eb60
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_NetString {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_NetString();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_NetString()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_NetString

// @f4 0x14260f3c0
uintptr_t bnet_impl_FixedVector_StaticBuffer_wchar_t(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x14260f3d0
uintptr_t bnet_impl_FixedVector_StaticBuffer_JsonBuilder(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x14260f3e0
namespace ns_bnet_impl_FixedVector_StaticBuffer_NetString {
struct Entry {
    char data[0x2040];
};
struct Object {
    char pad00[0x20];
    Entry entries[1];  // 20
};

// Returns entry index of the array at +0x20 (0x2040-byte entries).
Entry* bnet_impl_FixedVector_StaticBuffer_NetString(Object* object, size_t index)
{
    return &object->entries[index];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_NetString

// @f4 0x14260ff60
namespace ns_bnet_impl_FixedVector_clear_HttpHeader {
// bnet_impl_FixedVector_clear_HttpHeader: empties a container: when its range is empty bnet_impl_FixedVector_ClearStaticBuffer_HttpHeader runs, otherwise the range goes to
// std_vector_Destroy_NetString and is closed; the count goes to 0 either way. The container and its items are
// private stand-ins in own words.

struct Item;

struct Container
{
    void bnet_impl_FixedVector_clear_HttpHeader();
    void bnet_impl_FixedVector_ClearStaticBuffer_HttpHeader();
    void std_vector_Destroy_NetString(Item* first, Item* last);

    Item* first;
    Item* last;
    uint8_t unknown010[0x8];
    uint64_t count;
};

void Container::bnet_impl_FixedVector_clear_HttpHeader()
{
    if (first == last)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_HttpHeader();
    }
    else
    {
        std_vector_Destroy_NetString(first, last);
        last = first;
    }
    count = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_HttpHeader

// @f4 0x142610450
extern void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(void* self, uint64_t newCap);
extern void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_wchar_t_3_1(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x3) {
            bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(self, nextCount);
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1426104d0
namespace ns_bnet_impl_FixedVector_push_back_NetString {
namespace bnet
{
    // Wide fixed-capacity string (name part of an HTTP header, 0x80 bytes).
    class HeaderName
    {
    public:
        HeaderName(HeaderName&& arOther) { bnet_impl_detail_FixedString_ctor_wchar_t_48(this, &arOther); }
        ~HeaderName();

        static void bnet_impl_detail_FixedString_ctor_wchar_t_48(HeaderName* apThis, HeaderName* apOther);

        void* pBegin;        // 00
        void* pEnd;          // 08
        void* pCapacity;     // 10
        unsigned __int64 uiLength;  // 18
        wchar_t Local[48];   // 20
    };

    // Wide fixed-capacity string (value part of an HTTP header, 0x1FC0 bytes).
    class HeaderValue
    {
    public:
        HeaderValue(HeaderValue&& arOther) { bnet_impl_detail_FixedString_ctor_wchar_t_4048(this, &arOther); }
        ~HeaderValue();

        static void bnet_impl_detail_FixedString_ctor_wchar_t_4048(HeaderValue* apThis, HeaderValue* apOther);

        void* pBegin;        // 00
        void* pEnd;          // 08
        void* pCapacity;     // 10
        unsigned __int64 uiLength;  // 18
        wchar_t Local[4048]; // 20
    };

    struct HttpHeader
    {
        __forceinline HttpHeader(HttpHeader&& arOther) : Name(static_cast<HeaderName&&>(arOther.Name)), Value(static_cast<HeaderValue&&>(arOther.Value)) {}

        HeaderName Name;     // 0000
        HeaderValue Value;   // 0080
    };

    class HttpHeaderVector
    {
    public:
        void push_back(HttpHeader&& arHeader) { std_vector_push_back_NetString(this, &arHeader); }
        static void std_vector_push_back_NetString(HttpHeaderVector* apThis, HttpHeader* apHeader);

        HttpHeader* pBegin;     // 00
        HttpHeader* pEnd;       // 08
        HttpHeader* pCapacity;  // 10
    };

    class HttpHeaderList
    {
    public:
        enum { LOCAL_CAPACITY = 16 };

        void PushBack(HttpHeader&& arHeader);
        void MoveToHeap(unsigned __int64 auiCapacity) { bnet_impl_FixedVector_CopyStaticToDynamic_HttpHeader(this, auiCapacity); }
        static void bnet_impl_FixedVector_CopyStaticToDynamic_HttpHeader(HttpHeaderList* apThis, unsigned __int64 auiCapacity);

        HttpHeaderVector Heap;          // 00
        unsigned __int64 uiSize;        // 18
        HttpHeader* GetLocal() { return reinterpret_cast<HttpHeader*>(LocalStorage); }
        char LocalStorage[LOCAL_CAPACITY * sizeof(HttpHeader)];  // 20
    };

    // src: reasoned name (append to a header list with 16 in-place slots that spills into a vector)
    void HttpHeaderList::PushBack(HttpHeader&& arHeader)
    {
        if (Heap.pBegin != Heap.pEnd)
        {
            Heap.push_back(static_cast<HttpHeader&&>(arHeader));
            uiSize = Heap.pEnd - Heap.pBegin;
            return;
        }

        unsigned __int64 uiNewSize = uiSize + 1;
        if (uiNewSize > LOCAL_CAPACITY)
        {
            MoveToHeap(uiNewSize);
            Heap.push_back(static_cast<HttpHeader&&>(arHeader));
            uiSize = Heap.pEnd - Heap.pBegin;
        }
        else
        {
            new (&GetLocal()[uiNewSize - 1]) HttpHeader(static_cast<HttpHeader&&>(arHeader));
            ++uiSize;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_NetString

// @f4 0x14261af00
namespace ns_bnet_impl_FixedVector_ctor_uchar {
// src: PC_PDB_2019 0x14261af00
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_uchar(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_uchar(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_uchar

// @f4 0x14261b710
namespace ns_bnet_impl_FixedVector_dtor_uchar_1049600 {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_FixedVector_dtor_uchar_1049600(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_uchar_1049600

// @f4 0x14261b760
namespace ns_bnet_impl_FixedVector_dtor_uchar_32 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_uchar_32(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_uchar_32

// @f4 0x14261bc40
namespace ns_bnet_impl_FixedVector_operator_assign_uchar {
extern "C" void std_vector_operator_assign_uchar(void* self);

struct Cls {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[1];
};

extern "C" Cls* bnet_impl_FixedVector_operator_assign_uchar(Cls* self, Cls* other)
{
    void* rax = self->unk00;
    if (rax != self->unk08) {
        self->unk08 = rax;
    }
    self->unk18 = 0;
    std_vector_operator_assign_uchar(self);
    if (other->unk00 == other->unk08 && other->unk18 > 0) {
        uint64_t i = 0;
        do {
            uint8_t* dest = self->unk20 + i;
            if (dest != nullptr) {
                *dest = other->unk20[i];
            }
            ++i;
        } while (i < other->unk18);
    }
    self->unk18 = other->unk18;
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_uchar

// @f4 0x14261c920
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_1049600 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem;

struct DynArray;
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(DynArray* self, size_t count);
extern void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { if (dst) *dst = src; }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_1049600

// @f4 0x14261d560
void* bnet_impl_FixedVector_GetRefDynamicBuffer_uchar_1049600(void* value)
{
    return value;
}

// @f4 0x14261d570
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_uchar_1049600_2(void* object)
{
    return object;
}

// @f4 0x14261d580
void* bnet_impl_FixedVector_GetRefDynamicBuffer_uchar_32(void* value)
{
    return value;
}

// @f4 0x14261d590
void* bnet_impl_FixedVector_GetRefDynamicBuffer_uchar_32_2(void* value)
{
    return value;
}

// @f4 0x14261d5a0
void* bnet_impl_FixedVector_GetRefDynamicBuffer_CdpChunk_5(void* value)
{
    return value;
}

// @f4 0x14261d670
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_uchar_1049600()
{
    return true;
}

// @f4 0x14261d680
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_uchar_1049600 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_uchar_1049600();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_uchar_1049600()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_uchar_1049600

// @f4 0x14261d690
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_uchar_32 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_uchar_32();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_uchar_32()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_uchar_32

// @f4 0x14261d6a0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_CdpChunk {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_CdpChunk();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_CdpChunk()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_CdpChunk

// @f4 0x14261ee00
namespace ns_bnet_impl_FixedVector_resize_uchar_1049600 {
// bnet_impl_FixedVector_resize_uchar_1049600: 148 bytes.  // src: reasoned (DynArray family; siblings 0x14261c920/0x14261eea0)

class LocalDynArray {
public:
    void MigrateToDynamic(unsigned __int64);
};

extern "C" void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(void* self, unsigned __int64 n);

typedef struct {
    char* begin;
    char* end;
    char* cap;
    unsigned __int64 size;
    char inlineData[0x100400];
} DynArrayT;

// bnet_impl_FixedVector_resize_uchar_1049600
void bnet_impl_FixedVector_resize_uchar_1049600(DynArrayT* self, unsigned __int64 n)
{
    if (self->begin != self->end) {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(self, n);
        self->size = self->end - self->begin;
        return;
    }
    unsigned __int64 sz = self->size;
    if (n > sz) {
        if (n > 0x100400) {
            ((LocalDynArray*)self)->MigrateToDynamic(n);
        } else {
            for (unsigned __int64 i = sz; i < n; ++i) {
                char* p = &self->inlineData[i];
                if (p) *p = 0;
            }
            self->size = n;
            return;
        }
    } else {
        self->size = n;
        return;
    }
    std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(self, n);
    self->size = self->end - self->begin;
}
}   // namespace ns_bnet_impl_FixedVector_resize_uchar_1049600

// @f4 0x1426220c0
namespace ns_bnet_impl_FixedVector_dtor_AssociatedMedia {

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct HeapVector;
struct Element;
void bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(HeapVector* self, Element* first, Element* last);
void std_vector_Destroy_AssociatedMedia(HeapVector* self, Element* first, Element* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            std_vector_Destroy_AssociatedMedia(this, first, last);
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Element* first;
    Element* last;
    Element* limit;
};

struct Ctx
{
    __forceinline ~Ctx()
    {
        Element* first = heap.first;
        Element* last = heap.last;
        if (first == last)
            bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(&heap, first, last);
        else
        {
            std_vector_Destroy_AssociatedMedia(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void bnet_impl_FixedVector_dtor_AssociatedMedia(Ctx* self)
{
    self->~Ctx();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_AssociatedMedia

// @f4 0x142622140
namespace ns_bnet_impl_FixedVector_dtor_MediaImage {
struct bnet_impl_FixedVector_dtor_MediaImage_State;
struct bnet_impl_FixedVector_dtor_MediaImage_Slot
{
    void* value;
};

struct Alloc
{
};

void bnet_impl_FixedVector_ClearStaticBuffer_MediaImage(bnet_impl_FixedVector_dtor_MediaImage_State* state);
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(void* first, void* last, void* out, Alloc alloc);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* value);

// The block of elements; freed with whatever is still in it.
struct ElementBlock
{
    void* first;
    void* last;
    void* unk10;

    ~ElementBlock()
    {
        if (first != nullptr)
        {
            bnet_impl_FixedVector_dtor_MediaImage_Slot out;
            Alloc alloc;
            std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(first, last, &out, alloc);
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = nullptr;
            last = nullptr;
            unk10 = nullptr;
        }
    }
};

struct bnet_impl_FixedVector_dtor_MediaImage_State : ElementBlock
{
    void* unk18;

    ~bnet_impl_FixedVector_dtor_MediaImage_State();
};

bnet_impl_FixedVector_dtor_MediaImage_State::~bnet_impl_FixedVector_dtor_MediaImage_State()
{
    if (first == last)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_MediaImage(this);
    }
    else
    {
        bnet_impl_FixedVector_dtor_MediaImage_Slot out;
        Alloc alloc;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(first, last, &out, alloc);
        last = first;
    }
    unk18 = nullptr;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_MediaImage

// @f4 0x1426221d0
namespace ns_bnet_impl_FixedVector_dtor_MediaImageFile {
struct ElementHeapStorage;
void std_vector_Tidy_MediaImageFile(ElementHeapStorage*);
struct ElementHeapStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~ElementHeapStorage() { std_vector_Tidy_MediaImageFile(this); }
};

struct ElementContainer {
    ElementHeapStorage heap;
    size_t inlineSize;
    ~ElementContainer();
};
void ClearElementResources(ElementContainer*);
void std_vector_clear_MediaImageFile(ElementContainer*);

// src: reasoned from inline and heap element destruction followed by storage release
ElementContainer::~ElementContainer() {
    if (heap.begin == heap.end)
        ClearElementResources(this);
    else
        std_vector_clear_MediaImageFile(this);
    inlineSize = 0;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_MediaImageFile

// @f4 0x142622210
namespace ns_bnet_impl_FixedVector_dtor_MediaLink {

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct HeapVector;
struct Elem;
void bnet_impl_FixedVector_ClearStaticBuffer_MediaLink(HeapVector* self);
void DestroyRange(HeapVector* self, Elem* first, Elem* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DestroyRange(this, first, last);
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Elem* first;
    Elem* last;
    Elem* limit;
};

struct FixedVectorMediaLink
{
    __forceinline ~FixedVectorMediaLink()
    {
        Elem* first = heap.first;
        Elem* last = heap.last;
        if (first == last)
            bnet_impl_FixedVector_ClearStaticBuffer_MediaLink(&heap);
        else
        {
            DestroyRange(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void bnet_impl_FixedVector_ClearStaticBuffer_MediaLink(FixedVectorMediaLink* self)
{
    self->~FixedVectorMediaLink();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_MediaLink

// @f4 0x142622290
namespace ns_bnet_impl_FixedVector_dtor_Price {
struct bnet_impl_FixedVector_dtor_MediaImage_State;
struct bnet_impl_FixedVector_dtor_MediaImage_Slot
{
    void* value;
};

struct Alloc
{
};

void bnet_impl_FixedVector_ClearStaticBuffer_Price(bnet_impl_FixedVector_dtor_MediaImage_State* state);
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(void* first, void* last, void* out, Alloc alloc);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* value);

// The block of elements; freed with whatever is still in it.
struct ElementBlock
{
    void* first;
    void* last;
    void* unk10;

    ~ElementBlock()
    {
        if (first != nullptr)
        {
            bnet_impl_FixedVector_dtor_MediaImage_Slot out;
            Alloc alloc;
            std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(first, last, &out, alloc);
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = nullptr;
            last = nullptr;
            unk10 = nullptr;
        }
    }
};

struct bnet_impl_FixedVector_dtor_MediaImage_State : ElementBlock
{
    void* unk18;

    ~bnet_impl_FixedVector_dtor_MediaImage_State();
};

bnet_impl_FixedVector_dtor_MediaImage_State::~bnet_impl_FixedVector_dtor_MediaImage_State()
{
    if (first == last)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_Price(this);
    }
    else
    {
        bnet_impl_FixedVector_dtor_MediaImage_Slot out;
        Alloc alloc;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(first, last, &out, alloc);
        last = first;
    }
    unk18 = nullptr;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_Price

// @f4 0x142622320
namespace ns_bnet_impl_FixedVector_dtor_UgcContent {

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Record;
void bnet_UgcContent_dtor(Record* element);
struct HeapVector;
void bnet_impl_FixedVector_clear_UgcContent(HeapVector* self);

struct Record
{
    ~Record() { bnet_UgcContent_dtor(this); }

    char data[0xbfe0];
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            Record* const end = last;
            for (Record* item = first; item != end; ++item)
            {
                if (item)
                    item->~Record();
            }
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Record* first;
    Record* last;
    Record* limit;
};

struct RecordHolder
{
    __forceinline ~RecordHolder() { bnet_impl_FixedVector_clear_UgcContent(&records); }

    HeapVector records;
};

void bnet_impl_FixedVector_dtor_UgcContent(RecordHolder* self)
{
    self->~RecordHolder();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_UgcContent

// @f4 0x1426223a0
namespace ns_bnet_impl_FixedVector_dtor_UgcReleaseNote {
extern "C" void bnet_impl_FixedVector_clear_UgcReleaseNote(void* self);
extern "C" void bnet_UgcReleaseNote_dtor(void* self);
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Container {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void bnet_impl_FixedVector_dtor_UgcReleaseNote(Container* self)
{
    bnet_impl_FixedVector_clear_UgcReleaseNote(self);
    uint8_t* begin = self->begin;
    if (begin != nullptr) {
        uint8_t* end = self->end;
        while (begin != end) {
            if (begin != nullptr) {
                bnet_UgcReleaseNote_dtor(begin);
            }
            begin += 0x330;
        }
        bnet_impl_detail_ToValue_ctor_helper_address(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_UgcReleaseNote

// @f4 0x1426234b0
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t unk00[0x18];
    uint64_t count;
};

extern "C" void bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x120;
        do {
            void* p1 = *reinterpret_cast<void**>(rbx - 0x10);
            if (p1 != nullptr) {
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p1);
                *reinterpret_cast<void**>(rbx - 0x10) = nullptr;
                *reinterpret_cast<void**>(rbx - 8) = nullptr;
                *reinterpret_cast<void**>(rbx) = nullptr;
            }
            void* p2 = *reinterpret_cast<void**>(rbx - 0xf8);
            if (p2 != nullptr) {
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p2);
                *reinterpret_cast<void**>(rbx - 0xf8) = nullptr;
                *reinterpret_cast<void**>(rbx - 0xf0) = nullptr;
                *reinterpret_cast<void**>(rbx - 0xe8) = nullptr;
            }
            ++i;
            rbx += 0x4f8;
        } while (i < self->count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia

// @f4 0x142623550
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_MediaImage {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { if (ptr) ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString70
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[70];
};

struct FixedString300
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[300];
};

struct MediaImageFile
{
    FixedString300 m_url;
    int m_format;
    unsigned __int64 m_fileSize;
    unsigned __int64 m_size;
    unsigned __int64 m_width;
    unsigned __int64 m_height;
};
}

typedef std::vector<bnet::MediaImageFile, bnet::_impl::StdAllocator<bnet::MediaImageFile> > MediaImageFileVec;

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

struct MediaImageFileVector : MediaImageFileVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1128];

    void std_vector_clear_MediaImageFile();

    void ClearStaticBuffer()
    {
        for (size_t i = 0; i < m_size; ++i)
            ((bnet::MediaImageFile*)m_buffer)[i].~MediaImageFile();
    }

    void Clear()
    {
        if (this->_Myfirst == this->_Mylast)
            ClearStaticBuffer();
        else
            std_vector_clear_MediaImageFile();
        m_size = 0;
    }

    ~MediaImageFileVector() { Clear(); }
};

struct MediaImage
{
    bnet::FixedString70 m_name;
    MediaImageFileVector m_files;
};

typedef std::vector<MediaImage, bnet::_impl::StdAllocator<MediaImage> > MediaImageVec;

struct MediaImageVector : MediaImageVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[12640];

    void bnet_impl_FixedVector_ClearStaticBuffer_MediaImage();
};

void MediaImageVector::bnet_impl_FixedVector_ClearStaticBuffer_MediaImage()
{
    for (size_t i = 0; i < m_size; ++i)
        ((MediaImage*)m_buffer)[i].~MediaImage();
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_MediaImage

// @f4 0x142623690
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_MediaImageFile {
// The callback that frees an element's owned resource.  src: reasoned name
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* resource);

// One 0x178-byte element: three owned pointers followed by inline payload.  src: reasoned name
struct ArrayElement {
    void* resource;        // 0x00
    void* field08;         // 0x08
    void* field10;         // 0x10
    char payload[0x160];   // 0x18
};

// The owning container: a count at 0x18 and the elements at 0x20.  src: reasoned name
struct ElementContainer {
    char pad00[0x18];
    uint64_t count;        // 0x18
    ArrayElement elements[1];
};

// Releases every element's resource and clears its pointers.  src: reasoned name
void ClearElementResources(ElementContainer* self)
{
    for (uint64_t i = 0; i < self->count; ++i)
    {
        ArrayElement* element = &self->elements[i];
        if (element->resource != NULL)
        {
            bnet_impl_detail_ToValue_ctor_helper(element->resource);
            element->resource = NULL;
            element->field08 = NULL;
            element->field10 = NULL;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_MediaImageFile

// @f4 0x142623700
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_MediaLink {
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct bnet_impl_FixedVector_ClearStaticBuffer_MediaLink_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    uint8_t unk20[0x70];
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
};

extern "C" void bnet_impl_FixedVector_ClearStaticBuffer_MediaLink(bnet_impl_FixedVector_ClearStaticBuffer_MediaLink_Struct* self)
{
    uint64_t i = 0;
    if (self->count > 0)
    {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x90;
        do
        {
            void* a = *reinterpret_cast<void**>(p);
            if (a != nullptr)
            {
                bnet_impl_detail_ToValue_ctor_helper(a);
                *reinterpret_cast<void**>(p) = nullptr;
                *reinterpret_cast<void**>(p + 8) = nullptr;
                *reinterpret_cast<void**>(p + 0x10) = nullptr;
            }
            void* b = *reinterpret_cast<void**>(p - 0x70);
            if (b != nullptr)
            {
                bnet_impl_detail_ToValue_ctor_helper(b);
                *reinterpret_cast<void**>(p - 0x70) = nullptr;
                *reinterpret_cast<void**>(p - 0x68) = nullptr;
                *reinterpret_cast<void**>(p - 0x60) = nullptr;
            }
            ++i;
            p += 0x1c0;
        } while (i < self->count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_MediaLink

// @f4 0x142623790
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Price {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { if (ptr) ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString16
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[16];
};

struct FixedString80
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[80];
};

struct FixedString200
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[200];
};

struct FixedString1000
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[1000];
};

struct CurrencyInfo
{
    FixedString16 m_currency;
    FixedString16 m_currencyType;
    unsigned __int64 m_currencyId;
    FixedString80 m_currencyExternalId;
};

struct OptionalCurrencyInfo
{
    std::_Align_type<double, 216> m_data;
    bool m_hasData;

    ~OptionalCurrencyInfo()
    {
        if (m_hasData)
        {
            ((CurrencyInfo*)&m_data)->~CurrencyInfo();
            m_hasData = false;
        }
    }
};

struct AssociatedMedia
{
    unsigned __int64 m_id;
    FixedString200 m_tag;
    FixedString1000 m_url;
};
}

struct AssociatedMediaVec
{
    bnet::AssociatedMedia* _Myfirst;
    bnet::AssociatedMedia* _Mylast;
    bnet::AssociatedMedia* _Myend;

    void std_vector_Destroy_AssociatedMedia(bnet::AssociatedMedia* first, bnet::AssociatedMedia* last);

    ~AssociatedMediaVec()
    {
        if (_Myfirst)
        {
            std_vector_Destroy_AssociatedMedia(_Myfirst, _Mylast);
            bnet::_impl::StdAllocator<bnet::AssociatedMedia>().deallocate(_Myfirst, 0);
            _Myfirst = 0;
            _Mylast = 0;
            _Myend = 0;
        }
    }
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

struct AssociatedMediaVector : AssociatedMediaVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1272];

    void bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia();

    void Clear()
    {
        if (this->_Myfirst == this->_Mylast)
            bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia();
        else
        {
            std_vector_Destroy_AssociatedMedia(this->_Myfirst, this->_Mylast);
            this->_Mylast = this->_Myfirst;
        }
        m_size = 0;
    }

    ~AssociatedMediaVector() { Clear(); }
};

struct Price
{
    unsigned __int64 m_id;
    unsigned __int64 m_amount;
    unsigned __int64 m_originalAmount;
    bool m_isOnSale;
    bnet::FixedString200 m_tag;
    __int64 m_startTime;
    __int64 m_endTime;
    AssociatedMediaVector m_media;
    bnet::OptionalCurrencyInfo m_currencyInfo;
};

typedef std::vector<Price, bnet::_impl::StdAllocator<Price> > PriceVec;

struct PriceVector : PriceVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[14464];

    void bnet_impl_FixedVector_ClearStaticBuffer_Price();
};

void PriceVector::bnet_impl_FixedVector_ClearStaticBuffer_Price()
{
    for (size_t i = 0; i < m_size; ++i)
        ((Price*)m_buffer)[i].~Price();
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Price

// @f4 0x1426238f0
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcContent {
void bnet_UgcContent_dtor(void* pEntry);

// One 0xBFE0-byte entry of the array this function tears down.  src: reasoned name
struct EntryBlock
{
    uint8_t m_uiData[0xBFE0];
};

// A counted array of entry blocks.  src: reasoned name
struct EntryArray
{
    uint8_t m_uiUnk00[0x18];
    uint64_t m_uiCount;         // 0x18
    EntryBlock m_kEntries[1];   // 0x20
};

// Releases everything the entry blocks still hold.  src: reasoned name
void ClearEntryArray(EntryArray* pArray)
{
    for (uint64_t i = 0; i < pArray->m_uiCount; ++i)
        bnet_UgcContent_dtor(&pArray->m_kEntries[i]);
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcContent

// @f4 0x142623940
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcReleaseNote {
extern "C" void bnet_UgcReleaseNote_dtor(void* self);

struct bnet_impl_FixedVector_ClearStaticBuffer_UgcReleaseNote_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    uint8_t  data[0x330];
};

extern "C" void bnet_impl_FixedVector_ClearStaticBuffer_UgcReleaseNote(bnet_impl_FixedVector_ClearStaticBuffer_UgcReleaseNote_Struct* self)
{
    uint64_t i = 0;
    if (self->count > i) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            bnet_UgcReleaseNote_dtor(p);
            ++i;
            p += 0x330;
        } while (i < self->count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcReleaseNote

// @f4 0x142623a20
void* bnet_impl_FixedVector_GetRefDynamicBuffer_VCCS_AssociatedMedia(void* value)
{
    return value;
}

// @f4 0x142623a30
void* bnet_impl_FixedVector_GetRefDynamicBuffer_VCCS_AssociatedMedia_2(void* value)
{
    return value;
}

// @f4 0x142623a40
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_MediaImage(void* object)
{
    return object;
}

// @f4 0x142623a50
void* bnet_impl_FixedVector_GetRefDynamicBuffer_MediaImageFile(void* value)
{
    return value;
}

// @f4 0x142623a60
void* bnet_impl_FixedVector_GetRefDynamicBuffer_MediaLink_10(void* value)
{
    return value;
}

// @f4 0x142623a70
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_MediaLink_10_2(void* object)
{
    return object;
}

// @f4 0x142623a80
void* bnet_impl_FixedVector_GetRefDynamicBuffer_Price(void* value)
{
    return value;
}

// @f4 0x142623a90
void* bnet_impl_FixedVector_GetRefDynamicBuffer_UgcContent(void* value)
{
    return value;
}

// @f4 0x142623aa0
void* bnet_impl_FixedVector_GetRefDynamicBuffer_UgcReleaseNote(void* value)
{
    return value;
}

// @f4 0x142623ad0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_AssociatedMedia {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_AssociatedMedia();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_AssociatedMedia()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_AssociatedMedia

// @f4 0x142623ae0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_MediaLink {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_MediaLink();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_MediaLink()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_MediaLink

// @f4 0x142623cf0
namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_AssociatedMedia_1 {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_VCCS_AssociatedMedia_1(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x4f8; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_AssociatedMedia_1

// @f4 0x142623d00
namespace ns_bnet_impl_FixedVector_StaticBuffer_MediaImage {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_MediaImage(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x4f0; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_MediaImage

// @f4 0x142623d10
namespace ns_bnet_impl_FixedVector_StaticBuffer_MediaImageFile {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_MediaImageFile(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x178; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_MediaImageFile

// @f4 0x142623d20
namespace ns_bnet_impl_FixedVector_StaticBuffer_MediaLink {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_MediaLink(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x1c0; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_MediaLink

// @f4 0x142623d30
namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Price_8 {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_VCCS_Price_8(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x710; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Price_8

// @f4 0x142623d40
namespace ns_bnet_impl_FixedVector_StaticBuffer_UgcContent {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_UgcContent(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0xbfe0; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_UgcContent

// @f4 0x142623d50
namespace ns_bnet_impl_FixedVector_StaticBuffer_UgcReleaseNote {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_UgcReleaseNote(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x330; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_UgcReleaseNote

// @f4 0x1426242b0
namespace ns_bnet_impl_FixedVector_clear_AssociatedMedia {
struct Vector {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(Vector* vector, void* first, void* last);
void std_vector_Destroy_AssociatedMedia(Vector* vector, void* first, void* last);

// Clears the container: bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia when empty, else std_vector_Destroy_AssociatedMedia and a reset end; +0x18 is cleared.
void bnet_impl_FixedVector_clear_AssociatedMedia(Vector* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_Destroy_AssociatedMedia(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace ns_bnet_impl_FixedVector_clear_AssociatedMedia

// @f4 0x142624300
namespace ns_bnet_impl_FixedVector_clear_MediaImage {
struct Elem;
struct LocalQ
{
    Elem* first;
    Elem* last;
    void* unk10;
    unsigned long long size;
};

struct Alloc { char unk; };

void bnet_impl_FixedVector_ClearStaticBuffer_MediaImage(LocalQ* q);
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(Elem* first, Elem* last, Alloc* al, Alloc tag);

void bnet_impl_FixedVector_clear_MediaImage(LocalQ* q)
{
    if (q->first == q->last)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_MediaImage(q);
        q->size = 0;
        return;
    }
    Alloc al;
    std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(q->first, q->last, &al, al);
    q->size = 0;
    q->last = q->first;
}
}   // namespace ns_bnet_impl_FixedVector_clear_MediaImage

// @f4 0x142624350
void bnet_impl_FixedVector_ClearStaticBuffer_MediaImageFile();
void std_vector_clear_MediaImageFile(void* a1);

void bnet_impl_FixedVector_clear_MediaImageFile(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_MediaImageFile();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_MediaImageFile(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}

// @f4 0x142624390
namespace ns_bnet_impl_FixedVector_clear_MediaLink {
struct Vector {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void bnet_impl_FixedVector_ClearStaticBuffer_MediaLink(Vector* vector, void* first, void* last);
void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(Vector* vector, void* first, void* last);

// Clears the container: bnet_impl_FixedVector_ClearStaticBuffer_MediaLink when empty, else std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy and a reset end; +0x18 is cleared.
void bnet_impl_FixedVector_clear_MediaLink(Vector* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        bnet_impl_FixedVector_ClearStaticBuffer_MediaLink(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace ns_bnet_impl_FixedVector_clear_MediaLink

// @f4 0x1426243e0
namespace ns_bnet_impl_FixedVector_clear_Price {
// Stand-in for the object whose active range is being discarded.
struct WorkRange {
    void*    m_first;      // +0x00
    void*    m_last;       // +0x08
    uint64_t m_reserved;   // +0x10
    uint64_t m_count;      // +0x18
};

// One byte of call state handed to the range walker.
struct RangeFlag {
    unsigned char value;
    RangeFlag() {}
};

void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(void* first, void* last, unsigned char* flagOut, unsigned char flag);
void bnet_impl_FixedVector_ClearStaticBuffer_Price(void* range);

// bnet_impl_FixedVector_clear_Price: 80 bytes.
void bnet_impl_FixedVector_clear_Price(WorkRange* self)
{
    RangeFlag flag;
    if (self->m_first == self->m_last) {
        bnet_impl_FixedVector_ClearStaticBuffer_Price(self);
        self->m_count = 0;
    } else {
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(self->m_first, self->m_last, &flag.value, flag.value);
        self->m_count = 0;
        self->m_last = self->m_first;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_Price

// @f4 0x142624430
namespace ns_bnet_impl_FixedVector_clear_UgcContent {
struct Item
{
    char data[0xbfe0];
};

void bnet_UgcContent_dtor(Item* item);

class Pool
{
public:
    void bnet_impl_FixedVector_clear_UgcContent();
    void std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_clear();

    void* head;                 // 0x00
    void* tail;                 // 0x08
    char pad10[8];
    uint64_t count;             // 0x18
    Item items[1];    // 0x20
};

void Pool::bnet_impl_FixedVector_clear_UgcContent()
{
    if (head == tail)
    {
        for (uint64_t i = 0; i < count; ++i)
            bnet_UgcContent_dtor(&items[i]);
    }
    else
        std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_clear();
    count = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_UgcContent

// @f4 0x1426244b0
namespace ns_bnet_impl_FixedVector_clear_UgcReleaseNote {
// One stored item; its contents are opaque here.
struct Slot {
    uint64_t storage[0x66];
};

void bnet_UgcReleaseNote_dtor(Slot* slot) throw();

struct Pool;
void std_vector_clear_UgcReleaseNote(Pool* pool) throw();

struct Pool {
    void bnet_impl_FixedVector_clear_UgcReleaseNote() throw();

    void* first;
    void* second;
    uint64_t unk10;
    uint64_t count;
    Slot slots[1];
};

// Destroys the stored items when the pool still uses its own storage, otherwise lets the helper release it; then empties the pool.
void Pool::bnet_impl_FixedVector_clear_UgcReleaseNote() throw()
{
    if (first == second) {
        for (uint64_t i = 0; i < count; ++i) {
            bnet_UgcReleaseNote_dtor(&slots[i]);
        }
    } else {
        std_vector_clear_UgcReleaseNote(this);
    }
    count = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_UgcReleaseNote

// @f4 0x142625b90
struct BufferStorage
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
    size_t size;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* buffer);

void bnet_impl_FixedVector_dtor_ElementNode_64(BufferStorage* storage)
{
    uint8_t* buffer = storage->begin;
    if (buffer != storage->end)
    {
        storage->end = buffer;
    }
    storage->size = 0;
    if (buffer)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(buffer);
        storage->begin = 0;
        storage->end = 0;
        storage->capacityEnd = 0;
    }
}

// @f4 0x142625be0
// The heap part of a small-buffer array of 0x68-byte elements.
struct HeapPart_std_vector_Tidy_Count {
    void* pBegin;
    void* pEnd;
    void* pCapacity;

    ~HeapPart_std_vector_Tidy_Count();
    void std_vector_clear_Count();  // destroys the elements, keeps the storage
};

// A small-buffer array: elements live in the heap part once it is used, otherwise inline.
struct HeapHolder : HeapPart_std_vector_Tidy_Count {
    ~HeapHolder() {}
};

struct SmallArray_bnet_impl_FixedVector_dtor_Count {
    HeapHolder heap;
    uint64_t uiInlineCount;

    ~SmallArray_bnet_impl_FixedVector_dtor_Count();
    void bnet_impl_FixedVector_ClearStaticBuffer_Count();  // destroys the inline elements
};

SmallArray_bnet_impl_FixedVector_dtor_Count::~SmallArray_bnet_impl_FixedVector_dtor_Count()
{
    if (heap.pBegin == heap.pEnd)
        bnet_impl_FixedVector_ClearStaticBuffer_Count();
    else
        heap.std_vector_clear_Count();
    uiInlineCount = 0;
}

// @f4 0x142626420
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Count {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct ResourceSlot
{
    void* handle;
    uint64_t unk08;
    uint64_t pLib_pObject;
    uint8_t unk18[0x50];
};

struct ResourceTable
{
    uint8_t unk00[0x18];
    uint64_t count;
    ResourceSlot slots[1];
};

void bnet_impl_FixedVector_ClearStaticBuffer_Count(ResourceTable* table)
{
    for (uint64_t i = 0; i < table->count; ++i)
    {
        ResourceSlot* slot = &table->slots[i];
        if (slot->handle != 0)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(slot->handle);
            slot->handle = 0;
            slot->unk08 = 0;
            slot->pLib_pObject = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Count

// @f4 0x142626480
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_64 {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_ElementNode(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_ElementNode(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_64

// @f4 0x142626570
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Count {
struct BufferedEntry
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
    size_t length;
    uint8_t inlineBuffer[64];
    uint32_t tag;
};

struct EntryCollection
{
    BufferedEntry* begin;
    BufferedEntry* end;
    BufferedEntry* capacityEnd;
    size_t pendingCount;

    BufferedEntry* Pending()
    {
        return reinterpret_cast<BufferedEntry*>(this + 1);
    }
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* buffer);
void std_vector_Reallocate_Count(EntryCollection* collection, size_t capacity);
void std_vector_push_back_Count(EntryCollection* collection, BufferedEntry* entry);

void bnet_impl_FixedVector_CopyStaticToDynamic_Count(EntryCollection* collection, size_t desiredCapacity)
{
    if (static_cast<size_t>(collection->capacityEnd - collection->begin) < desiredCapacity)
    {
        if (desiredCapacity > size_t(-1) / sizeof(BufferedEntry))
        {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_Count(collection, desiredCapacity);
    }

    for (size_t index = 0; index < collection->pendingCount; ++index)
    {
        std_vector_push_back_Count(collection, &collection->Pending()[index]);
    }

    for (size_t index = 0; index < collection->pendingCount; ++index)
    {
        BufferedEntry& entry = collection->Pending()[index];
        if (entry.begin)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(entry.begin);
            entry.begin = 0;
            entry.end = 0;
            entry.capacityEnd = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Count

// @f4 0x1426266e0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_64(void* object)
{
    return object;
}

// @f4 0x1426266f0
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_64_2(void* value)
{
    return value;
}

// @f4 0x142626700
void* bnet_impl_FixedVector_GetRefDynamicBuffer_Count_FixedString_64(void* value)
{
    return value;
}

// @f4 0x142626710
void* bnet_impl_FixedVector_GetRefDynamicBuffer_Count_FixedString_64_2(void* value)
{
    return value;
}

// @f4 0x142626740
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_ElementNode_64()
{
    return true;
}

// @f4 0x142626750
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_Count()
{
    return true;
}

// @f4 0x142626770
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_64 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_64();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_64()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_64

// @f4 0x142626780
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Count {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_Count();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_Count()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Count

// @f4 0x1426269a0
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_64_1(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x1426269b0
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_64_1_2(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x1426269c0
struct bnet_impl_FixedVector_StaticBuffer_Count_Entry
{
    uint8_t data[0x68];
};

// Reasoned: the entry at an index of the inline array at 0x20.
struct bnet_impl_FixedVector_StaticBuffer_Count_Table
{
    bnet_impl_FixedVector_StaticBuffer_Count_Entry* bnet_impl_FixedVector_StaticBuffer_Count(uint64_t index);

    uint8_t      unk00[0x20];
    bnet_impl_FixedVector_StaticBuffer_Count_Entry entries[1]; // 0x20
};

bnet_impl_FixedVector_StaticBuffer_Count_Entry* bnet_impl_FixedVector_StaticBuffer_Count_Table::bnet_impl_FixedVector_StaticBuffer_Count(uint64_t index)
{
    return &entries[index];
}

// @f4 0x1426270e0
namespace ns_bnet_impl_FixedVector_clear_Count {
struct BufferWriter
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t pendingCount;
};

void bnet_impl_FixedVector_ClearStaticBuffer_Count(BufferWriter* writer);
void std_vector_clear_Count(BufferWriter* writer);

void bnet_impl_FixedVector_clear_Count(BufferWriter* writer)
{
    if (writer->begin == writer->end)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_Count(writer);
        writer->pendingCount = 0;
    }
    else
    {
        std_vector_clear_Count(writer);
        writer->pendingCount = 0;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_Count

// @f4 0x142627380
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_64(void* self, uint64_t newCap);
extern void std_vector_push_back_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_ElementNode_64(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x40) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_64(self, nextCount);
            std_vector_push_back_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x142627400
namespace ns_bnet_impl_FixedVector_push_back_Count {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);

    ~FixedString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<64,true,true,bnet::_impl::StdAllocator<char> > NameString;

namespace bnet {
template<class T> struct Count {
    T value;
    unsigned int count;
    Count(Count&& source) : value(std::move(source.value)), count(source.count) {}
};
}
typedef bnet::Count<NameString> Element;
static_assert(sizeof(Element) == 104, "counted name stride");

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
public:
    void push_back(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineCountVector {
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_Count(size_t capacity);
    void bnet_impl_FixedVector_push_back_Count(Element&& item);
private:
    bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[40];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineCountVector::bnet_impl_FixedVector_push_back_Count(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 40) {
            bnet_impl_FixedVector_CopyStaticToDynamic_Count(required);
            dynamic.push_back(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_Count

// @f4 0x142627640
namespace ns_bnet_impl_FixedVector_reserve_ElementNode_64 {
struct Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_ElementNode(void* v, size_t n);

struct Vec {
    Item* first;
    Item* last;
    Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_ElementNode(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 64;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct Helper {
    // src: reasoned name
    static void EnsureVecCap(Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void Helper::EnsureVecCap(Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_ElementNode_64

// @f4 0x14262d2f0
namespace ns_bnet_impl_FixedVector_StaticBuffer_FixedString_32 {
struct bnet_impl_FixedVector_StaticBuffer_FixedString_32_Entry
{
    uint8_t data[0x40];
};

// Reasoned: the entry at an index of the inline array at 0x20.
struct bnet_impl_FixedVector_StaticBuffer_FixedString_32_Table
{
    bnet_impl_FixedVector_StaticBuffer_FixedString_32_Entry* bnet_impl_FixedVector_StaticBuffer_FixedString_32(uint64_t index);

    uint8_t      unk00[0x20];
    bnet_impl_FixedVector_StaticBuffer_FixedString_32_Entry entries[1]; // 0x20
};

bnet_impl_FixedVector_StaticBuffer_FixedString_32_Entry* bnet_impl_FixedVector_StaticBuffer_FixedString_32_Table::bnet_impl_FixedVector_StaticBuffer_FixedString_32(uint64_t index)
{
    return &entries[index];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_FixedString_32

// @f4 0x14262f930
namespace ns_bnet_impl_FixedVector_dtor_JsonSubString_40 {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_impl_FixedVector_dtor_JsonSubString_40(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_JsonSubString_40

// @f4 0x142630130
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_40 {
// src: reasoned name unknown; kept as the placeholder.

struct Elem
{
	uint64_t unk00;
	uint64_t unk08;
};

// Layout of a std::vector<Elem>: first, last, end of storage.
struct Vec
{
	Elem* first;   // 00
	Elem* last;    // 08
	Elem* end;     // 10

	inline void push_back(const Elem& item);
};

void std_vector_Reallocate_JsonSubString(Vec* vec, uint64_t count);   // reallocates to exactly count elements
void std_vector_Reserve_JsonSubString(Vec* vec, uint64_t count);   // grows so that count more elements fit

inline void Construct(Elem* where, const Elem& item)
{
	::new ((void*)where) Elem(item);
}

inline void Vec::push_back(const Elem& item)
{
	if (&item < last && first <= &item)
	{
		ptrdiff_t idx = &item - first;
		if (last == end)
			std_vector_Reserve_JsonSubString(this, 1);
		Construct(last, first[idx]);
		++last;
	}
	else
	{
		if (last == end)
			std_vector_Reserve_JsonSubString(this, 1);
		Construct(last, item);
		++last;
	}
}

// A vector followed by a counted inline array; copies the inline items into the vector.
struct Holder
{
	Vec items;              // 00
	uint64_t count;                  // 18
	Elem inlineItems[1];    // 20

	void bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_40(uint64_t reserveCount);
};

void Holder::bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_40(uint64_t reserveCount)
{
	if ((uint64_t)(items.end - items.first) < reserveCount)
	{
		if (reserveCount > 0x0fffffffffffffffull)
			std::_Xlength_error("vector<T> too long");
		std_vector_Reallocate_JsonSubString(&items, reserveCount);
	}
	for (uint64_t i = 0; i < count; ++i)
		items.push_back(inlineItems[i]);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_40

// @f4 0x142630320
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_JsonSubString_40(void* object)
{
    return object;
}

// @f4 0x142630330
void* bnet_impl_FixedVector_GetRefDynamicBuffer_JsonSubString_40_2(void* value)
{
    return value;
}

// @f4 0x142630370
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_JsonSubString_40()
{
    return true;
}

// @f4 0x142630390
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_40 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_40();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_40()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_40

// @f4 0x1426305b0
namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_40_1 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_JsonSubString_40_1(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_40_1

// @f4 0x142630a40
namespace ns_bnet_impl_FixedVector_push_back_JsonSubString_40 {
struct Element
{
    uint64_t a;
    uint64_t b;
};

class SmallVector
{
public:
    void bnet_impl_FixedVector_push_back_JsonSubString_40(const Element* value);
    void bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_40(uint64_t newCount) throw();
    void std_vector_push_back_bnet_JsonSubString_2(const Element* value) throw();

    Element* first;       // 0x00
    Element* last;        // 0x08
    Element* end;         // 0x10
    uint64_t count;                 // 0x18
    Element inlineData[0x28];     // 0x20
};

void SmallVector::bnet_impl_FixedVector_push_back_JsonSubString_40(const Element* value)
{
    if (first == last)
    {
        uint64_t newCount = count + 1;
        if (newCount > 0x28)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_40(newCount);
            std_vector_push_back_bnet_JsonSubString_2(value);
            count = last - first;
        }
        else
        {
            new (&inlineData[newCount - 1]) Element(*value);
            ++count;
        }
    }
    else
    {
        std_vector_push_back_bnet_JsonSubString_2(value);
        count = last - first;
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_JsonSubString_40

// @f4 0x142630bc0
namespace ns_bnet_impl_FixedVector_reserve_JsonSubString_40 {
extern const char str_vector_T_too_long[]; // "vector<T> too long"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// Element stored by the fixed-capacity substring vector (16 bytes).  // src: PDB 1.10.155
struct JsonSubString
{
    const char* text; // 0x00
    size_t length;    // 0x08
};

// bnet::_impl::FixedVector<bnet::JsonSubString,40,1,bnet::_impl::StdAllocator<bnet::JsonSubString>>  // src: PDB 1.10.155
struct FixedVector
{
    JsonSubString* first;       // 0x00
    JsonSubString* last;        // 0x08
    JsonSubString* capacityEnd; // 0x10
};

// Grows the vector's storage to hold the requested element count.  // src: PDB 1.10.155
size_t std_vector_Reallocate_JsonSubString(FixedVector* self, size_t count);

// reserve(count) for the fixed-capacity substring vector.  // src: PDB 1.10.155
size_t bnet_impl_FixedVector_reserve_JsonSubString_40(FixedVector* self, size_t count)
{
    JsonSubString* first = self->first;
    size_t capacity;
    if (first != self->last)
        capacity = self->capacityEnd - first;
    else
        capacity = 40;

    if (count > capacity)
    {
        capacity = self->capacityEnd - first;
        if (capacity < count)
        {
            if (count > 0x0FFFFFFFFFFFFFFFULL)
            {
                std::_Xlength_error(str_vector_T_too_long);
                __debugbreak();
            }
            return std_vector_Reallocate_JsonSubString(self, count);
        }
    }
    return capacity;
}
}   // namespace ns_bnet_impl_FixedVector_reserve_JsonSubString_40

// @f4 0x142630c60
namespace ns_bnet_impl_FixedVector_resize_64_40 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};
}

typedef std::vector<bnet::FixedString64, bnet::_impl::StdAllocator<bnet::FixedString64> > StringVec;

struct StringVector : StringVec
{
    void std_vector_clear_FixedString_64();
    void std_vector_Destroy_FixedString_64(bnet::FixedString64* first, bnet::FixedString64* last);
    void std_vector_Reserve_FixedString_64(size_t count);
    void std_vector_resize_FixedString_64(size_t _Newsize);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper_address(ptr);
}

struct FixedString64Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];

    FixedString64Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedStringVector40 : StringVector
{
    unsigned __int64 m_size;
    unsigned char m_buffer[3840];

    void bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_64(size_t count);
    void bnet_impl_FixedVector_resize_64_40(size_t _Newsize);
};

void FixedStringVector40::bnet_impl_FixedVector_resize_64_40(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_resize_FixedString_64(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 40)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_64(_Newsize);
            std_vector_resize_FixedString_64(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((FixedString64Slot*)m_buffer)[i]) FixedString64Slot();
        m_size = _Newsize;
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((FixedString64Slot*)m_buffer)[i].~FixedString64Slot();
        m_size = _Newsize;
    }
}
}   // namespace ns_bnet_impl_FixedVector_resize_64_40

// @f4 0x142631b70
// bnet_impl_FixedVector_dtor_JsonSubString_16: releases a buffer-backed vector: empties it, resets its counter and frees its
// storage through the installed free callback.

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* a_block);

struct CallbackVector
{
    void bnet_impl_FixedVector_dtor_JsonSubString_16();

    char* begin;
    char* end;
    char* capacityEnd;
    unsigned long long counter;
};

void CallbackVector::bnet_impl_FixedVector_dtor_JsonSubString_16()
{
    char* first = begin;
    if (first != end) {
        end = first;
    }
    counter = 0;
    if (first) {
        bnet_impl_detail_ToValue_ctor_helper(first);
        begin = 0;
        end = 0;
        capacityEnd = 0;
    }
}

// @f4 0x142632440
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_32 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);


struct Elem {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x28];
};

struct DynArray;
extern void std_vector_Reallocate_FixedString_32(DynArray* self, size_t count);
extern void std_vector_push_back_FixedString_32(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x3ffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_FixedString_32(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_FixedString_32(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_32

// @f4 0x142632500
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_16 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem { uint64_t v[2]; };

struct DynArray;
extern void std_vector_Reallocate_JsonSubString(DynArray* self, size_t count);
extern void std_vector_Reserve_JsonSubString(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { new (dst) Elem(src); }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_JsonSubString(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_Reserve_JsonSubString(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_Reserve_JsonSubString(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_16

// @f4 0x142632670
void* bnet_impl_FixedVector_GetRefDynamicBuffer_JsonSubString_16(void* value)
{
    return value;
}

// @f4 0x142632680
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_JsonSubString_16_2(void* object)
{
    return object;
}

// @f4 0x1426326b0
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_FixedString_32()
{
    return true;
}

// @f4 0x1426326c0
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_JsonSubString_16()
{
    return true;
}

// @f4 0x1426326e0
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_16 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_16();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_16()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_16

// @f4 0x1426328f0
namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_16 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_JsonSubString_16(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_16

// @f4 0x142632d50
namespace ns_bnet_impl_FixedVector_push_back_JsonSubString_16 {
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void std_vector_push_back_bnet_JsonSubString_2(void* vector, const PairItem* item);

// A vector that keeps up to 16 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector16 {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[16];

    void bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_16(size_t needed);
    void bnet_impl_FixedVector_push_back_JsonSubString_16(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector16::bnet_impl_FixedVector_push_back_JsonSubString_16(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 16) {
            bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_16(needed);
            std_vector_push_back_bnet_JsonSubString_2(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        std_vector_push_back_bnet_JsonSubString_2(this, item);
        count = end - begin;
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_JsonSubString_16

// @f4 0x142632e80
namespace ns_bnet_impl_FixedVector_reserve_JsonSubString_16 {
// 16-byte-element vector block: begin, end, capend (signed so the stride shift is sar).
struct Vec206 {
    int64_t f00;            // +0x00 begin
    int64_t f08;            // +0x08 end
    int64_t f10;            // +0x10 capend
};

extern uint64_t std_vector_Reallocate_JsonSubString(void*, uint64_t);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

uint64_t bnet_impl_FixedVector_reserve_JsonSubString_16(Vec206* v, uint64_t n)
{
    uint64_t cap;
    if (v->f00 != v->f08) {
        cap = (uint64_t)((v->f10 - v->f00) >> 4);
    } else {
        cap = 0x10;
    }
    if (n <= cap) {
        return cap;
    }
    uint64_t cap2 = (uint64_t)((v->f10 - v->f00) >> 4);
    if (cap2 >= n) {
        return cap2;
    }
    if (n > 0x0FFFFFFFFFFFFFFFull) {
        std::_Xlength_error("vector<T> too long");
    }
    return std_vector_Reallocate_JsonSubString(v, n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_JsonSubString_16

// @f4 0x142632fa0
namespace ns_bnet_impl_FixedVector_resize_32_16 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString32
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[32];
};
}

typedef std::vector<bnet::FixedString32, bnet::_impl::StdAllocator<bnet::FixedString32> > StringVec;

struct StringVector : StringVec
{
    void std_vector_clear_FixedString_32();
    void std_vector_Destroy_FixedString_32(bnet::FixedString32* first, bnet::FixedString32* last);
    void std_vector_Reallocate_FixedString_32(size_t count);
    void std_vector_resize_FixedString_32(size_t _Newsize);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

struct FixedString32Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[32];

    FixedString32Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedStringVector16 : StringVector
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1024];

    void bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_32(size_t count);
    void bnet_impl_FixedVector_resize_32_16(size_t _Newsize);
};

void FixedStringVector16::bnet_impl_FixedVector_resize_32_16(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_resize_FixedString_32(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 16)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_32(_Newsize);
            std_vector_resize_FixedString_32(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((FixedString32Slot*)m_buffer)[i]) FixedString32Slot();
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((FixedString32Slot*)m_buffer)[i].~FixedString32Slot();
    }
    m_size = _Newsize;
}
}   // namespace ns_bnet_impl_FixedVector_resize_32_16

// @f4 0x142633ae0
namespace ns_bnet_impl_FixedVector_dtor_JsonSubString_8 {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_FixedVector_dtor_JsonSubString_8(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_JsonSubString_8

// @f4 0x142634260
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_8 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem { uint64_t v[2]; };

struct DynArray;
extern void std_vector_Reallocate_JsonSubString(DynArray* self, size_t count);
extern void std_vector_Reserve_JsonSubString(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { new (dst) Elem(src); }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_JsonSubString(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_Reserve_JsonSubString(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_Reserve_JsonSubString(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_8

// @f4 0x1426343d0
void* bnet_impl_FixedVector_GetRefDynamicBuffer_JsonSubString_8(void* value)
{
    return value;
}

// @f4 0x1426343e0
void* bnet_impl_FixedVector_GetRefDynamicBuffer_JsonSubString_8_2(void* value)
{
    return value;
}

// @f4 0x142634410
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_JsonSubString_8()
{
    return true;
}

// @f4 0x142634430
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_8 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_8();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_8()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_JsonSubString_8

// @f4 0x1426347c0
namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_8 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* bnet_impl_FixedVector_StaticBuffer_JsonSubString_8(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_JsonSubString_8

// @f4 0x1426347d0
namespace ns_bnet_impl_FixedVector_begin_JsonSubString {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_begin_JsonSubString(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_begin_JsonSubString

// @f4 0x1426347e0
namespace ns_bnet_impl_FixedVector_capacity_JsonSubString_8 {
struct bnet_impl_FixedVector_capacity_JsonSubString_8_Target
{
    void* ptr00;
    void* ptr08;
    uintptr_t unk10;
};

extern "C" int64_t bnet_impl_FixedVector_capacity_JsonSubString_8(bnet_impl_FixedVector_capacity_JsonSubString_8_Target* self)
{
    void* ptr00 = self->ptr00;
    void* ptr08 = self->ptr08;

    if (ptr00 != ptr08)
    {
        int64_t res = static_cast<int64_t>(self->unk10 - reinterpret_cast<uintptr_t>(ptr00));
        return res >> 4;
    }

    return 8;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_JsonSubString_8

// @f4 0x142634800
namespace ns_bnet_impl_FixedVector_clear_JsonSubString_8 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_JsonSubString_8(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_JsonSubString_8

// @f4 0x142634840
namespace ns_bnet_impl_FixedVector_end_JsonSubString {
struct Entry {
    char data[0x10];
};
struct Object {
    Entry* begin;      // 00
    Entry* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
Entry* bnet_impl_FixedVector_end_JsonSubString(Object* object)
{
    Entry* begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_end_JsonSubString

// @f4 0x142634880
namespace ns_bnet_impl_FixedVector_push_back_JsonSubString_8 {
struct Element {
    uint64_t unk00;
    uint64_t unk08;
};

struct ElementVector {
    Element* first;
    Element* last;
    Element* end;

    void std_vector_push_back_bnet_JsonSubString_2(const Element& element);
};

struct ElementList {
    ElementVector heap;
    size_t count;
    Element items[8];

    void bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_8(size_t capacity);
    void bnet_impl_FixedVector_push_back_JsonSubString_8(const Element& element);
};

// Appends an element: into the inline buffer while it fits, otherwise into the heap vector.
void ElementList::bnet_impl_FixedVector_push_back_JsonSubString_8(const Element& element)
{
    if (heap.first != heap.last) {
        heap.std_vector_push_back_bnet_JsonSubString_2(element);
        count = heap.last - heap.first;
    } else {
        size_t required = count + 1;
        if (required > 8) {
            bnet_impl_FixedVector_CopyStaticToDynamic_JsonSubString_8(required);
            heap.std_vector_push_back_bnet_JsonSubString_2(element);
            count = heap.last - heap.first;
        } else {
            new (&items[required - 1]) Element(element);
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_JsonSubString_8

// @f4 0x142634900
namespace ns_bnet_impl_FixedVector_reserve_JsonSubString_8 {
struct VectorPair
{
    void* key;
    void* value;
};

struct PairVector
{
    VectorPair* first;
    VectorPair* last;
    VectorPair* limit;

    void bnet_impl_FixedVector_reserve_JsonSubString_8(size_t requested);
};

void std_vector_Reallocate_JsonSubString(PairVector* vector, size_t capacity);

void PairVector::bnet_impl_FixedVector_reserve_JsonSubString_8(size_t requested)
{
    const size_t threshold = first != last ? limit - first : 8;
    if (requested > threshold && size_t(limit - first) < requested)
    {
        if (requested > size_t(-1) / sizeof(VectorPair))
            std::_Xlength_error("vector<T> too long");
        return std_vector_Reallocate_JsonSubString(this, requested);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_JsonSubString_8

// @f4 0x1426349e0
// src: reasoned name from the inline storage and heap range
struct SmallUIntArray {
    uint32_t* heapBegin;
    uint32_t* heapEnd;
    uint32_t* heapCapacityEnd;
    size_t size;
    uint32_t inlineItems[10];

    void Resize(size_t newSize);
};

void bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(SmallUIntArray* array, size_t newSize);
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_resize(SmallUIntArray* array, size_t newSize);

// src: reasoned name from changing the size and initializing new elements
void SmallUIntArray::Resize(size_t newSize)
{
    if (heapBegin == heapEnd) {
        const size_t oldSize = size;
        if (newSize > oldSize) {
            if (newSize > 10) {
                bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(this, newSize);
            } else {
                if (oldSize < newSize) {
                    uint32_t* item = inlineItems + oldSize;
                    size_t remaining = newSize - oldSize;
                    do {
                        new (item) uint32_t();
                        ++item;
                    } while (--remaining != 0);
                }
                size = newSize;
                return;
            }
        } else {
            size = newSize;
            return;
        }
    } else {
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_resize(this, newSize);
        size = heapEnd - heapBegin;
        return;
    }

    std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_resize(this, newSize);
    size = heapEnd - heapBegin;
}

// @f4 0x142635910
namespace ns_bnet_impl_FixedVector_dtor_128_8 {
// A std::vector-based container (bnet): its destructor empties the vector, clears the count, then destroys the vector.
void std_vector_Tidy_FixedString_128(void* v); // std::vector::~vector

struct Vector
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear_FixedString_128(); // std::vector::clear
    ~Vector() { std_vector_Tidy_FixedString_128(this); }
};

struct Obj
{
    Vector items;
    unsigned __int64 count;
    ~Obj();
};

void bnet_impl_FixedVector_ClearStaticBuffer_128_8(Obj* self);

Obj::~Obj()
{
    if (items.empty())
        bnet_impl_FixedVector_ClearStaticBuffer_128_8(this);
    else
        items.std_vector_clear_FixedString_128();
    count = 0;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_128_8

// @f4 0x142636160
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_128_8 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* object);

struct ChunkedEntry {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

struct EntryTable {
    uint64_t pContext;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t count;
    ChunkedEntry entries[1];
};

void bnet_impl_FixedVector_ClearStaticBuffer_128_8(EntryTable* table)
{
    for (uint64_t i = 0; i < table->count; ++i) {
        ChunkedEntry* entry = &table->entries[i];
        if (entry->unk00 != 0) {
            bnet_impl_detail_ToValue_ctor_helper(entry->unk00);
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_128_8

// @f4 0x1426361d0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_128_8 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);


struct Elem {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x88];
};

struct DynArray;
extern void std_vector_Reallocate_FixedString_128(DynArray* self, size_t count);
extern void std_vector_push_back_FixedString_128(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x199999999999999ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_FixedString_128(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_FixedString_128(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_128_8

// @f4 0x142636320
void* bnet_impl_FixedVector_GetRefDynamicBuffer_FixedString_128_char(void* value)
{
    return value;
}

// @f4 0x142636330
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_FixedString_128_char_2(void* object)
{
    return object;
}

// @f4 0x142636360
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_128_8()
{
    return true;
}

// @f4 0x142636380
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_128_8 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_128_8();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_128_8()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_FixedString_128_8

// @f4 0x142636590
// Address of entry a_index in a run of 160-byte entries that starts 0x20 bytes into the owner.
void* bnet_impl_FixedVector_StaticBuffer_FixedString_128(void* a_owner, unsigned __int64 a_index)
{
	return static_cast<char*>(a_owner) + 0x20 + a_index * 160;
}

// @f4 0x142636900
void bnet_impl_FixedVector_ClearStaticBuffer_128_8();
void std_vector_clear_FixedString_128(void* a1);

void bnet_impl_FixedVector_clear_128_8(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_128_8();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_FixedString_128(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}

// @f4 0x142636c60
namespace ns_bnet_impl_FixedVector_resize_128_8 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString128
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[128];
};
}

typedef std::vector<bnet::FixedString128, bnet::_impl::StdAllocator<bnet::FixedString128> > StringVec;

struct DynArray : StringVec
{
    void MigrateToDynamic(unsigned __int64 count);
    void std_vector_resize_FixedString_128(size_t _Newsize);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

struct FixedString128Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[128];

    FixedString128Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedStringVector8 : DynArray
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1280];

    void bnet_impl_FixedVector_resize_128_8(size_t _Newsize);
};

void FixedStringVector8::bnet_impl_FixedVector_resize_128_8(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_resize_FixedString_128(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 8)
        {
            MigrateToDynamic(_Newsize);
            std_vector_resize_FixedString_128(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((FixedString128Slot*)m_buffer)[i]) FixedString128Slot();
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((FixedString128Slot*)m_buffer)[i].~FixedString128Slot();
    }
    m_size = _Newsize;
}
}   // namespace ns_bnet_impl_FixedVector_resize_128_8

// @f4 0x142637530
namespace ns_bnet_impl_FixedVector_dtor_UgcAuthor {
struct EntryStorage;
void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy(EntryStorage*);
struct EntryStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~EntryStorage() { std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy(this); }
};

struct InlineEntryList {
    EntryStorage heap;
    size_t inlineSize;
    ~InlineEntryList();
};
void bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor(InlineEntryList*);
void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear(InlineEntryList*);

// src: reasoned from inline and heap element destruction followed by storage release
InlineEntryList::~InlineEntryList() {
    if (heap.begin == heap.end)
        bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor(this);
    else
        std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear(this);
    inlineSize = 0;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_UgcAuthor

// @f4 0x142637c00
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Cls {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x48];
};

extern "C" void bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            void* ptr = *reinterpret_cast<void**>(p);
            if (ptr != nullptr) {
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(ptr);
                *reinterpret_cast<void**>(p) = nullptr;
                *reinterpret_cast<void**>(p + 8) = nullptr;
                *reinterpret_cast<void**>(p + 0x10) = nullptr;
            }
            ++i;
            p += 0x48;
        } while (i < self->count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor

// @f4 0x142637cd0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_UgcAuthor_20(void* object)
{
    return object;
}

// @f4 0x142637ce0
void* bnet_impl_FixedVector_GetRefDynamicBuffer_UgcAuthor_20_2(void* value)
{
    return value;
}

// @f4 0x142637d20
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcAuthor {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcAuthor();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcAuthor()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcAuthor

// @f4 0x142637f30
// Address of entry a_index in a run of 72-byte entries that starts 0x20 bytes into the owner.
void* bnet_impl_FixedVector_StaticBuffer_UgcAuthor(void* a_owner, unsigned __int64 a_index)
{
	return static_cast<char*>(a_owner) + 0x20 + a_index * 72;
}

// @f4 0x142638030
void bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor();
void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear(void* a1);

void bnet_impl_FixedVector_clear_UgcAuthor(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_UgcAuthor();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}

// @f4 0x142638850
namespace ns_bnet_impl_FixedVector_dtor_UgcNotification {
void bnet_UgcNotification_dtor(void* entry);
void bnet_impl_FixedVector_clear_UgcNotification(void* owner);

// One 512-byte entry.
struct Entry {
    ~Entry() { bnet_UgcNotification_dtor(this); }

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
};

// The library's release hook for heap blocks.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* block);

// Destroys an object in place.
template <class T>
inline void DestroyObject(T* object)
{
    if (object) {
        object->~T();
    }
}

// Destroys the objects in [first, last).
template <class T>
inline void DestroyRange(T* first, T* last)
{
    for (; first != last; ++first) {
        DestroyObject(first);
    }
}

// Owns an array of entries.
class EntryList {
public:
    void Release();

    Entry* first;
    Entry* last;
    Entry* end;
};

// src: reasoned name (destroys every entry and frees the array)
// Releases the list and every entry in it.
void EntryList::Release()
{
    bnet_impl_FixedVector_clear_UgcNotification(this);
    if (first) {
        DestroyRange(first, last);
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_UgcNotification

// @f4 0x142639050
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcNotification {
extern "C" void bnet_UgcNotification_dtor(void* self);

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
};

extern "C" void bnet_impl_FixedVector_ClearStaticBuffer_UgcNotification(Container* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            bnet_UgcNotification_dtor(p);
            ++i;
            p += 0x200;
        } while (i < self->count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_UgcNotification

// @f4 0x142639260
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcNotification {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcNotification();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcNotification()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_UgcNotification

// @f4 0x142639470
namespace ns_bnet_impl_FixedVector_StaticBuffer_UgcNotification {
struct bnet_impl_FixedVector_StaticBuffer_UgcNotification_Entry
{
    uint8_t data[0x200];
};

// Reasoned: the entry at an index of the inline array at 0x20.
struct bnet_impl_FixedVector_StaticBuffer_UgcNotification_Table
{
    bnet_impl_FixedVector_StaticBuffer_UgcNotification_Entry* bnet_impl_FixedVector_StaticBuffer_UgcNotification(uint64_t index);

    uint8_t      unk00[0x20];
    bnet_impl_FixedVector_StaticBuffer_UgcNotification_Entry entries[1]; // 0x20
};

bnet_impl_FixedVector_StaticBuffer_UgcNotification_Entry* bnet_impl_FixedVector_StaticBuffer_UgcNotification_Table::bnet_impl_FixedVector_StaticBuffer_UgcNotification(uint64_t index)
{
    return &entries[index];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_UgcNotification

// @f4 0x142639540
namespace ns_bnet_impl_FixedVector_clear_UgcNotification {
struct Block
{
    char data[0x200];
};

struct BlockRange
{
    void* begin;                // 0x00
    void* end;                  // 0x08
    char pad10[8];
    size_t count;               // 0x18
    Block blocks[1];  // 0x20
};

void bnet_UgcNotification_dtor(Block* block);
void std_vector_clear_UgcNotification(BlockRange* range);

void bnet_impl_FixedVector_clear_UgcNotification(BlockRange* range)
{
    if (range->begin == range->end)
    {
        for (size_t i = 0; i < range->count; ++i)
            bnet_UgcNotification_dtor(&range->blocks[i]);
    }
    else
    {
        std_vector_clear_UgcNotification(range);
    }
    range->count = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_UgcNotification

// @f4 0x14263bd30
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_16 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);


struct Elem {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x18];
};

struct DynArray;
extern void std_vector_Reallocate_FixedString_10(DynArray* self, size_t count);
extern void std_vector_push_back_FixedString_10(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x555555555555555ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_FixedString_10(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_FixedString_10(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_FixedString_16

// @f4 0x14263be80
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_FixedString_10()
{
    return true;
}

// @f4 0x14263c4d0
namespace ns_bnet_impl_FixedVector_push_back_FixedString_16 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<10,true,true,bnet::_impl::StdAllocator<char> > Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void std_vector_push_back_FixedString_10(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[16];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_FixedString_10(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 16) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back_FixedString_10(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_FixedString_16

// @f4 0x1426464e0
namespace ns_bnet_impl_FixedVector_dtor_NetworkLoop {
struct CompositeEntryStorage;
void std_vector_Tidy_NetworkLoop(CompositeEntryStorage*);
struct CompositeEntryStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~CompositeEntryStorage() { std_vector_Tidy_NetworkLoop(this); }
};

struct CompositeEntryList {
    CompositeEntryStorage heap;
    size_t inlineSize;
    ~CompositeEntryList();
};
void bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop(CompositeEntryList*);
void std_vector_clear_NetworkLoop(CompositeEntryList*);

// src: reasoned from inline and heap element destruction followed by storage release
CompositeEntryList::~CompositeEntryList() {
    if (heap.begin == heap.end)
        bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop(this);
    else
        std_vector_clear_NetworkLoop(this);
    inlineSize = 0;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_NetworkLoop

// @f4 0x142646790
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString256
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[256];
};

struct FixedString260
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[260];
};

struct FixedString2048
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[2048];
};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

struct ConnectionList
{
    void* m_first;
    void* m_last;
    void* m_end;

    void bnet_HttpConnection_dtor();

    ~ConnectionList() { bnet_HttpConnection_dtor(); }
};

struct ConnectionServer
{
    bnet::FixedString256 m_first;
    bnet::FixedString260 m_second;
    bnet::FixedString2048 m_third;
};

struct Connection
{
    ConnectionServer m_server;
    ConnectionList m_list;
};

typedef std::vector<Connection, bnet::_impl::StdAllocator<Connection> > ConnectionVec;

struct ConnectionVector : ConnectionVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[53760];

    void bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop();
};

void ConnectionVector::bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop()
{
    for (size_t i = 0; i < m_size; ++i)
        ((Connection*)m_buffer)[i].~Connection();
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop

// @f4 0x142646870
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_NetworkLoop {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0xa80];
};

struct DynArray;
extern void std_vector_Reallocate_NetworkLoop(DynArray* self, size_t count);
extern void std_vector_push_back_NetworkLoop(DynArray* self, const Elem& val);
extern void bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop(DynArray* self);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x18618618618618ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_NetworkLoop(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_NetworkLoop(this, m_inlineBuf[i]);
    }
    bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop(this);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_NetworkLoop

// @f4 0x142647060
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_NetworkLoop_Connection_20(void* object)
{
    return object;
}

// @f4 0x142647070
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_NetworkLoop_Connection_20_2(void* object)
{
    return object;
}

// @f4 0x142647730
void bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop();
void std_vector_clear_NetworkLoop(void* a1);

void bnet_impl_FixedVector_clear_NetworkLoop(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_NetworkLoop(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}

// @f4 0x142647920
namespace ns_bnet_impl_FixedVector_push_back_NetworkLoop {
namespace bnet {
struct ConnectionSettings;
void bnet_ConnectionInfo_Server_ctor(ConnectionSettings*, const ConnectionSettings*);
struct ConnectionSettings {
    unsigned char storage[0xa68];
    ConnectionSettings(const ConnectionSettings& source) { bnet_ConnectionInfo_Server_ctor(this, &source); }
    ~ConnectionSettings();
};
struct ConnectionHandle;
void bnet_HttpConnection_ctor(ConnectionHandle*, const ConnectionHandle*);
struct ConnectionHandle {
    ConnectionHandle() {}
    void* object;
    void* owner;
    bool active;
    ConnectionHandle(const ConnectionHandle& source) { bnet_HttpConnection_ctor(this, &source); }
};
struct NetworkLoop {
    struct Connection {
        ConnectionSettings settings;
        ConnectionHandle handle;
        Connection(Connection&& source)
            : settings(source.settings)
        {
            const ConnectionHandle* srcHandle = &source.handle;
            ConnectionHandle* dstHandle = &handle;
            bnet_HttpConnection_ctor(dstHandle, srcHandle);
        }
    };
};
}
static_assert(sizeof(bnet::NetworkLoop::Connection) == 0xa80, "connection stride");

typedef bnet::NetworkLoop::Connection Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicVector {
public:
    void std_vector_push_back_NetworkLoop(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray {
public:
    void MigrateToDynamic(size_t capacity);
    void bnet_impl_FixedVector_push_back_NetworkLoop(Element&& item);
private:
    DynamicVector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray::bnet_impl_FixedVector_push_back_NetworkLoop(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_NetworkLoop(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back_NetworkLoop(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_NetworkLoop

// @f4 0x142652890
namespace ns_bnet_impl_FixedVector_dtor_LegalDocument {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Record;
void bnet_LegalDocument_dtor(Record* element);
void bnet_impl_FixedVector_clear_LegalDocument();

struct Record
{
    ~Record() { bnet_LegalDocument_dtor(this); }

    char data[0x128];
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            Record* const end = last;
            for (Record* item = first; item != end; ++item)
            {
                if (item)
                    item->~Record();
            }
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Record* first;
    Record* last;
    Record* limit;
};

struct Object
{
    __forceinline ~Object() { bnet_impl_FixedVector_clear_LegalDocument(); }

    HeapVector records;
};

void bnet_impl_FixedVector_dtor_LegalDocument(Object* apArg1, void* apArg2)
{
    apArg1->~Object();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_LegalDocument

// @f4 0x142653120
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_LegalDocument {
extern "C" void bnet_LegalDocument_dtor(void* self);

struct Cls {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x108];
};

extern "C" void bnet_impl_FixedVector_ClearStaticBuffer_LegalDocument(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            bnet_LegalDocument_dtor(p);
            ++i;
            p += 0x128;
        } while (i < self->count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_LegalDocument

// @f4 0x142653940
namespace ns_bnet_impl_FixedVector_clear_LegalDocument {
struct Entry {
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
};

struct ElementArray {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    Entry entries[1];
};

void bnet_LegalDocument_dtor(Entry* entry);
void std_vector_clear_LegalDocument(ElementArray* table);

void bnet_impl_FixedVector_clear_LegalDocument(ElementArray* table)
{
    if (table->unk00 == table->unk08) {
        for (uint64_t i = 0; i < table->count; ++i)
            bnet_LegalDocument_dtor(&table->entries[i]);
    } else {
        std_vector_clear_LegalDocument(table);
    }
    table->count = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_LegalDocument

// @f4 0x142664e20
namespace ns_bnet_impl_FixedVector_ctor_ElementNode {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* bnet_impl_FixedVector_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace ns_bnet_impl_FixedVector_ctor_ElementNode

// @f4 0x142664e40
namespace ns_bnet_impl_FixedVector_ctor_ExternalIdAccountInfo {
// src: PC_PDB_2019 0x142664e40
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_resize_ExternalIdAccountInfo(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_resize_ExternalIdAccountInfo(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_ExternalIdAccountInfo

// @f4 0x1426653d0
namespace ns_bnet_impl_FixedVector_dtor_ElementNode_32 {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_impl_FixedVector_dtor_ElementNode_32(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_ElementNode_32

// @f4 0x142665420
namespace ns_bnet_impl_FixedVector_dtor_ExternalIdAccountInfo {

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct HeapVector;
// bnet_impl_FixedVector_dtor_ExternalIdAccountInfo: destroy the live element range, then release the backing block.
// The catch keeps a cleared state if element destruction throws.
// src: the RTTI-named DestroyRange callee and the field layout of its element stride.
struct Elem;
void bnet_impl_FixedVector_ClearStaticBuffer_ExternalIdAccountInfo(HeapVector* self);
void std_vector_Destroy_ExternalIdAccountInfo(HeapVector* self, Elem* first, Elem* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            std_vector_Destroy_ExternalIdAccountInfo(this, first, last);
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Elem* first;
    Elem* last;
    Elem* limit;
};

struct VectorState
{
    __forceinline ~VectorState()
    {
        Elem* first = heap.first;
        Elem* last = heap.last;
        if (first == last)
            bnet_impl_FixedVector_ClearStaticBuffer_ExternalIdAccountInfo(&heap);
        else
        {
            std_vector_Destroy_ExternalIdAccountInfo(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void bnet_impl_FixedVector_dtor_ExternalIdAccountInfo(VectorState* self)
{
    self->~VectorState();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_ExternalIdAccountInfo

// @f4 0x1426661a0
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_ExternalIdAccountInfo {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Buf
{
    void* data;
    void* size;
    void* capacity;

    void Release()
    {
        if (data)
        {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Elem
{
    Buf first;        // 0x00
    char pad18[0x48 - 0x18];
    Buf second;       // 0x48
    char pad60[0xa8 - 0x60];
};

struct Table
{
    char pad00[0x18];
    uint64_t count;             // 0x18
    Elem elems[1];    // 0x20

    void bnet_impl_FixedVector_ClearStaticBuffer_ExternalIdAccountInfo();
};

void Table::bnet_impl_FixedVector_ClearStaticBuffer_ExternalIdAccountInfo()
{
    for (uint64_t i = 0; i < count; ++i)
    {
        Elem* e = &elems[i];
        e->second.Release();
        e->first.Release();
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_ExternalIdAccountInfo

// @f4 0x142666220
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_32 {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_ElementNode(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_ElementNode(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_32

// @f4 0x142666310
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ExternalIdAccountInfo {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// A heap buffer released through the allocator's free function.
struct Buffer {
    void* data;
    uint64_t size;
    uint64_t capacity;

    void Release()
    {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

// 168-byte record: two buffers and other data.
struct Record {
    Buffer first;
    uint8_t pad18[0x30];
    Buffer second;
    uint8_t pad60[0xa8 - 0x60];
};

struct RecordVector {
    Record* first;
    Record* last;
    Record* end;
};

struct RecordSet;

void std_vector_Reallocate_ExternalIdAccountInfo(RecordSet* set, uint64_t count);
void std_vector_push_back_ExternalIdAccountInfo(RecordSet* set, Record* record);

struct RecordSet {
    RecordVector records;
    uint64_t count;
    Record pending[1];

    void Reserve(uint64_t wanted)
    {
        if ((uint64_t)(records.end - records.first) < wanted) {
            if (0x186186186186186ULL < wanted)
                std::_Xlength_error("vector<T> too long");
            std_vector_Reallocate_ExternalIdAccountInfo(this, wanted);
        }
    }
};

// Reserves room for the given number of records, moves every pending record into the vector and then releases the
// pending records' buffers.
void bnet_impl_FixedVector_CopyStaticToDynamic_ExternalIdAccountInfo(RecordSet* set, uint64_t wanted)
{
    set->Reserve(wanted);
    for (uint64_t i = 0; i < set->count; ++i)
        std_vector_push_back_ExternalIdAccountInfo(set, &set->pending[i]);
    for (uint64_t i = 0; i < set->count; ++i) {
        Record* record = &set->pending[i];
        record->second.Release();
        record->first.Release();
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ExternalIdAccountInfo

// @f4 0x1426664a0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_32(void* object)
{
    return object;
}

// @f4 0x1426664b0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_32_2(void* object)
{
    return object;
}

// @f4 0x1426664c0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ExternalIdAccountInfo_4(void* object)
{
    return object;
}

// @f4 0x1426664d0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ExternalIdAccountInfo_4_2(void* object)
{
    return object;
}

// @f4 0x142666500
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_ElementNode_32()
{
    return true;
}

// @f4 0x142666510
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_ExternalIdAccountInfo()
{
    return true;
}

// @f4 0x142666540
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_32 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_32();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_32()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_32

// @f4 0x142666550
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ExternalIdAccountInfo {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_ExternalIdAccountInfo();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_ExternalIdAccountInfo()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ExternalIdAccountInfo

// @f4 0x142666780
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_32(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x142666790
namespace ns_bnet_impl_FixedVector_StaticBuffer_ExternalIdAccountInfo {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_ExternalIdAccountInfo(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0xa8; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_ExternalIdAccountInfo

// @f4 0x142666cb0
namespace ns_bnet_impl_FixedVector_clear_ExternalIdAccountInfo {
struct Vector {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void bnet_impl_FixedVector_ClearStaticBuffer_ExternalIdAccountInfo(Vector* vector, void* first, void* last);
void std_vector_Destroy_ExternalIdAccountInfo(Vector* vector, void* first, void* last);

// Clears the container: bnet_impl_FixedVector_ClearStaticBuffer_ExternalIdAccountInfo when empty, else std_vector_Destroy_ExternalIdAccountInfo and a reset end; +0x18 is cleared.
void bnet_impl_FixedVector_clear_ExternalIdAccountInfo(Vector* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        bnet_impl_FixedVector_ClearStaticBuffer_ExternalIdAccountInfo(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_Destroy_ExternalIdAccountInfo(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace ns_bnet_impl_FixedVector_clear_ExternalIdAccountInfo

// @f4 0x142666f80
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_32(void* self, uint64_t newCap);
extern void std_vector_push_back_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_ElementNode_32(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x20) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_32(self, nextCount);
            std_vector_push_back_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x1426670e0
namespace ns_bnet_impl_FixedVector_reserve_ElementNode_32 {
struct Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_ElementNode(void* v, size_t n);

struct Vec {
    Item* first;
    Item* last;
    Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_ElementNode(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 32;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct Helper {
    // src: reasoned name
    static void EnsureVecCap(Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void Helper::EnsureVecCap(Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_ElementNode_32

// @f4 0x142667220
namespace ns_bnet_impl_FixedVector_resize_ExternalIdAccountInfo {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString40
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};

struct ExternalIdAccountInfo
{
    FixedString40 m_accountId;
    FixedString64 m_externalId;
};
}

typedef std::vector<bnet::ExternalIdAccountInfo, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountVec;

struct AccountVectorBase : AccountVec
{
    void bnet_impl_FixedVector_CopyStaticToDynamic_ExternalIdAccountInfo(size_t count);
    void std_vector_resize_ExternalIdAccountInfo(size_t _Newsize);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

struct FixedString40Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];

    FixedString40Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedString64Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];

    FixedString64Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct AccountInfoSlot
{
    FixedString40Slot m_accountId;
    FixedString64Slot m_externalId;
};

struct AccountFixedVector4 : AccountVectorBase
{
    unsigned __int64 m_size;
    unsigned char m_buffer[672];

    void bnet_impl_FixedVector_resize_ExternalIdAccountInfo(size_t _Newsize);
};

void AccountFixedVector4::bnet_impl_FixedVector_resize_ExternalIdAccountInfo(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_resize_ExternalIdAccountInfo(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 4)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_ExternalIdAccountInfo(_Newsize);
            std_vector_resize_ExternalIdAccountInfo(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((AccountInfoSlot*)m_buffer)[i]) AccountInfoSlot();
        m_size = _Newsize;
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((AccountInfoSlot*)m_buffer)[i].~AccountInfoSlot();
        m_size = _Newsize;
    }
}
}   // namespace ns_bnet_impl_FixedVector_resize_ExternalIdAccountInfo

// @f4 0x1426674f0
// Owner of an 8-byte pointer at 0x18; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;

    void* bnet_impl_FixedVector_size_ElementNode();
};

// Returns the pointer stored at 0x18.
void* Unknown::bnet_impl_FixedVector_size_ElementNode()
{
    return unk18;
}

// @f4 0x1426685b0
namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_StaticBuffer {
struct Object
{
    uint32_t* bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_StaticBuffer(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object::bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_StaticBuffer(uint64_t index)
{
    return &items[index];
}
}   // namespace ns_bnet_impl_FixedVector_int_16_1_bnet_impl_StdAllocator_int_StaticBuffer

// @f4 0x142670550
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_ctor {
// src: PC_PDB_2019 0x142670550
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_ctor

// @f4 0x1426705b0
namespace ns_bnet_impl_FixedVector_ctor_Platform_8 {
// src: PC_PDB_2019 0x1426705b0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_Platform_8(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_Platform_8(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_Platform_8

// @f4 0x142670cd0
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_dtor {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_dtor(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_dtor

// @f4 0x142670d20
namespace ns_bnet_impl_FixedVector_dtor_Platform_8 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_Platform(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_Platform_8

// @f4 0x142671080
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign {
struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    uint32_t m20;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
};

extern "C" void std_vector_int_bnet_impl_StdAllocator_int_operator_assign(Object* a, Object2* b);

Object& bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign(Object* a, Object2* b)
{
    void* first = a->m0;
    if (first != a->m8)
        a->m8 = first;
    uint64_t i = 0;
    a->m18 = (void*)i;
    std_vector_int_bnet_impl_StdAllocator_int_operator_assign(a, b);
    void* end = b->m8;
    if (b->m0 == end && i < (uint64_t)b->m18)
    {
        uint32_t* dst = (uint32_t*)((uint8_t*)a + 0x20);
        uint64_t delta = (uint8_t*)b - (uint8_t*)a;
        do
        {
            if (dst)
            {
                uint32_t value = *(uint32_t*)((uint8_t*)dst + delta);
                *dst = value;
            }
            ++i;
            dst = (uint32_t*)((uint8_t*)dst + 4);
        } while (i < (uint64_t)b->m18);
    }
    a->m18 = b->m18;
    return *a;
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_operator_assign

// @f4 0x142671100
namespace ns_bnet_impl_FixedVector_operator_assign_Platform_8 {
struct Container
{
    Container* bnet_impl_FixedVector_operator_assign_Platform_8(const Container& other);

    char* begin;                // 0x00
    char* end;                  // 0x08
    char pad10[8];
    uint64_t count;             // 0x18
    uint32_t items[1];          // 0x20
};

void std_vector_operator_assign_Platform(Container* self, const Container& other);

Container* Container::bnet_impl_FixedVector_operator_assign_Platform_8(const Container& other)
{
    if (begin != end)
        end = begin;
    count = 0;
    std_vector_operator_assign_Platform(this, other);
    if (other.begin == other.end)
    {
        for (uint64_t i = 0; i < other.count; ++i)
            new (&items[i]) uint32_t(other.items[i]);
    }
    count = other.count;
    return this;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_Platform_8

// @f4 0x142671be0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_int_8(void* object)
{
    return object;
}

// @f4 0x142671bf0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_int_8_2(void* object)
{
    return object;
}

// @f4 0x142671c00
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_Platform_8(void* object)
{
    return object;
}

// @f4 0x142671c10
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_Platform_8_2(void* object)
{
    return object;
}

// @f4 0x142671c40
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_int_8 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_int_8();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_int_8()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_int_8

// @f4 0x142671c50
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Platform_8 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_Platform_8();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_Platform_8()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Platform_8

// @f4 0x142671e80
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_StaticBuffer {
struct Object
{
    uint32_t* bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_StaticBuffer(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object::bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_StaticBuffer(uint64_t index)
{
    return &items[index];
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_StaticBuffer

// @f4 0x142671e90
namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_StaticBuffer_2 {
struct Object
{
    uint32_t* bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_StaticBuffer_2(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object::bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_StaticBuffer_2(uint64_t index)
{
    return &items[index];
}
}   // namespace ns_bnet_impl_FixedVector_int_8_1_bnet_impl_StdAllocator_int_StaticBuffer_2

// @f4 0x142671ea0
namespace ns_bnet_impl_FixedVector_StaticBuffer_Platform_8_1 {
struct Object
{
    uint32_t* bnet_impl_FixedVector_StaticBuffer_Platform_8_1(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object::bnet_impl_FixedVector_StaticBuffer_Platform_8_1(uint64_t index)
{
    return &items[index];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_Platform_8_1

// @f4 0x142671eb0
namespace ns_bnet_impl_FixedVector_StaticBuffer_Platform_8_1_2 {
struct Object
{
    uint32_t* bnet_impl_FixedVector_StaticBuffer_Platform_8_1_2(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object::bnet_impl_FixedVector_StaticBuffer_Platform_8_1_2(uint64_t index)
{
    return &items[index];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_Platform_8_1_2

// @f4 0x142675b10
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonBuilder {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_JsonBuilder(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_JsonBuilder(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_JsonBuilder(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_JsonBuilder(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_JsonBuilder(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_JsonBuilder

// @f4 0x142675d40
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_JsonBuilder()
{
    return true;
}

// @f4 0x1426767f0
extern void bnet_impl_FixedVector_CopyStaticToDynamic_JsonBuilder(void* self, uint64_t newCap);
extern void std_vector_push_back_JsonBuilder(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_JsonBuilder(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x6) {
            bnet_impl_FixedVector_CopyStaticToDynamic_JsonBuilder(self, nextCount);
            std_vector_push_back_JsonBuilder(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_JsonBuilder(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x14267dc90
namespace ns_bnet_impl_FixedVector_wchar_t_3_1_bnet_impl_StdAllocator_wchar_t_ctor {
// src: PC_PDB_2019 0x14267dc90
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_wchar_t(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_wchar_t(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_wchar_t_3_1_bnet_impl_StdAllocator_wchar_t_ctor

// @f4 0x14267e4a0
namespace ns_bnet_impl_FixedVector_operator_assign_wchar_t {
// Element block that lives inside the owning object.
struct InlineArray {
    void* data;           // 0x00
    void* storage;        // 0x08
    uint32_t capacity;    // 0x10
    uint32_t unused;      // 0x14
    uint64_t count;       // 0x18
    uint64_t items[1];    // 0x20
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign_2(InlineArray* self, const InlineArray* src);

InlineArray* bnet_impl_FixedVector_operator_assign_wchar_t(InlineArray* self, const InlineArray* src)
{
    if (self->data != self->storage)
        self->storage = self->data;
    self->count = 0;
    std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign_2(self, src);
    if (src->data == src->storage) {
        for (uint64_t i = 0; i < src->count; ++i)
            new (&self->items[i]) uint64_t(src->items[i]);
    }
    self->count = src->count;
    return self;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_wchar_t

// @f4 0x142680020
namespace ns_bnet_impl_FixedVector_resize_uchar_1000 {
// Byte array with 1000 bytes of inline storage used until it grows past them.
class DynArray
{
public:
    char* first;
    char* last;
    char* capacityEnd;
    size_t size;
    char inlineData[1000];

    void MigrateToDynamic(size_t newSize);
    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(size_t newSize);
    void bnet_impl_FixedVector_resize_uchar_1000(size_t newSize);
};

void DynArray::bnet_impl_FixedVector_resize_uchar_1000(size_t newSize)
{
    if (first == last)
    {
        if (newSize > size)
        {
            if (newSize > 1000)
            {
                MigrateToDynamic(newSize);
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(newSize);
                size = last - first;
                return;
            }
            else
            {
                for (size_t i = size; i < newSize; ++i)
                    ::new (&inlineData[i]) char(0);
                size = newSize;
                return;
            }
        }
        else
        {
            size = newSize;
            return;
        }
    }
    else
    {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(newSize);
        size = last - first;
    }
}
}   // namespace ns_bnet_impl_FixedVector_resize_uchar_1000

// @f4 0x142681e10
namespace ns_bnet_impl_FixedVector_dtor_HttpHeader_BasicSubString {
extern unsigned __int64 bnet_impl_detail_ToValue_ctor_helper_address;

struct FixedVectorHeader
{
    void *begin;
    void *end;
    void *capacity;
    __int64 size;
};

void bnet_impl_FixedVector_dtor_HttpHeader_BasicSubString(FixedVectorHeader *thisPtr)
{
    void *begin = thisPtr->begin;
    if (begin != thisPtr->end)
        thisPtr->end = begin;
    thisPtr->size = 0;
    if (begin != nullptr)
    {
        ((void(*)(void *))bnet_impl_detail_ToValue_ctor_helper_address)(begin);
        thisPtr->begin = nullptr;
        thisPtr->end = nullptr;
        thisPtr->capacity = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_HttpHeader_BasicSubString

// @f4 0x1426824e0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_HttpHeader_BasicSubString {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem { uint64_t v[4]; };

struct DynArray;
extern void std_vector_Reallocate_HttpHeader_BasicSubString(DynArray* self, size_t count);
extern void std_vector_Reserve_HttpHeader(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { new (dst) Elem(src); }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x7ffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_HttpHeader_BasicSubString(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_Reserve_HttpHeader(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_Reserve_HttpHeader(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_HttpHeader_BasicSubString

// @f4 0x142682e50
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_BasicSubString()
{
    return true;
}

// @f4 0x142682e80
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BasicSubString {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_BasicSubString();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_BasicSubString()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_BasicSubString

// @f4 0x1426835f0
namespace ns_bnet_impl_FixedVector_StaticBuffer_HttpHeader_BasicSubString_char {
struct Entry {
    char data[0x20];
};

// Returns the entry after entry index.
Entry* bnet_impl_FixedVector_StaticBuffer_HttpHeader_BasicSubString_char(Entry* entries, size_t index)
{
    return &entries[index + 1];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_HttpHeader_BasicSubString_char

// @f4 0x142683600
namespace ns_bnet_impl_FixedVector_StaticBuffer_HttpHeader_BasicSubString_char_2 {
struct Entry {
    char data[0x20];
};

// Returns the entry after entry index.
Entry* bnet_impl_FixedVector_StaticBuffer_HttpHeader_BasicSubString_char_2(Entry* entries, size_t index)
{
    return &entries[index + 1];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_HttpHeader_BasicSubString_char_2

// @f4 0x142683b40
namespace ns_bnet_impl_FixedVector_push_back_HttpHeader_BasicSubString {
struct Element
{
    Element(const Element& o) throw() : a(o.a), b(o.b), c(o.c), d(o.d) {}
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct DynArray
{
    void MigrateToDynamic(uint64_t count) throw();

    Element* first;       // 0x00
    Element* last;        // 0x08
    uint64_t pad10;
    uint64_t count;                 // 0x18
    Element inlineData[32];   // 0x20

    void bnet_impl_FixedVector_push_back_HttpHeader_BasicSubString(const Element* element);
};

void std_vector_push_back_HttpHeader_BasicSubString(DynArray* self, const Element* element) throw();

void DynArray::bnet_impl_FixedVector_push_back_HttpHeader_BasicSubString(const Element* element)
{
    if (first == last)
    {
        uint64_t needed = count + 1;
        if (needed > 0x20)
        {
            MigrateToDynamic(needed);
            std_vector_push_back_HttpHeader_BasicSubString(this, element);
            count = last - first;
            return;
        }
        new (&inlineData[needed - 1]) Element(*element);
        ++count;
        return;
    }
    std_vector_push_back_HttpHeader_BasicSubString(this, element);
    count = last - first;
}
}   // namespace ns_bnet_impl_FixedVector_push_back_HttpHeader_BasicSubString

// @f4 0x142683d80
namespace ns_bnet_impl_FixedVector_reserve_HttpHeader {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x20];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_HttpHeader_BasicSubString(Vector* vector, size_t count);

// Reserves room for count 0x20-byte elements.
inline void Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_HttpHeader_BasicSubString(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (32 when empty).
void bnet_impl_FixedVector_reserve_HttpHeader(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 32;
    if (count > capacity) {
        Reserve(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_HttpHeader

// @f4 0x142686a70
namespace ns_bnet_impl_FixedVector_ctor_32_0 {
// src: PC_PDB_2019 0x142686a70
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_assign_FixedString(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_assign_FixedString(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_32_0

// @f4 0x142687c40
namespace ns_bnet_impl_FixedVector_assign_FixedString {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {

namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* bnet_Logger_s_logFct;          // the log sink, when one is set
extern int bnet_Logger_s_minSeverity;            // the most severe level that is logged
extern int bnet_Logger_s_maxDetail;            // the logging threshold
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];   // the library's log category

unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* apText);   // std::char_traits<char>::length

// The map's DynFixedString: a FixedString of 32 characters.
class DynFixedString {
public:
    DynFixedString(const char* apText) : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
        Append(apText);
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    void Append(const char* apText)
    {
        if (!apText) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= bnet::kLoggerSeverity_Error && bnet_Logger_s_maxDetail >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        } else {
            Append(apText, bnet_impl_StringUtil_CodePointLength_char(apText));
        }
    }
    void Append(const char* apText, unsigned __int64 auiLength);

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[0x20];
};

typedef std::vector<DynFixedString, bnet::_impl::StdAllocator<DynFixedString> > StringVector;

// A FixedVector of four fixed strings: the heap vector, the count and the strings in place.
struct StringArray {
    bool IsUsingStaticBuffer() const { return &*kHeap.begin() == &*kHeap.end(); }

    StringVector kHeap;
    unsigned __int64 uiCount;
    DynFixedString acStatic[4];
};

void bnet_impl_FixedVector_ClearStaticBuffer_32_0(StringArray* apArray);                                         // destroys the strings in place
void std_vector_clear_32_0(StringVector* apHeap);                                         // the heap vector's clear
void std_vector_Insert_32_0(StringVector* apHeap, DynFixedString* apWhere, const char* const* apFirst,
    const char* const* apLast, std::random_access_iterator_tag);                            // the heap vector's range insert

// src: reasoned name 0x142687c40: FixedVector<FixedString<32>, 4>::assign over a range of C strings.
void bnet_impl_FixedVector_assign_FixedString(StringArray* apArray, const char* const* apFirst, const char* const* apLast)
{
    if (apArray->IsUsingStaticBuffer())
        bnet_impl_FixedVector_ClearStaticBuffer_32_0(apArray);
    else
        std_vector_clear_32_0(&apArray->kHeap);
    apArray->uiCount = 0;

    const unsigned __int64 uiCount = apLast - apFirst;
    if (uiCount > (!apArray->kHeap.empty() ? apArray->kHeap.capacity() : 4)) {
        std_vector_clear_32_0(&apArray->kHeap);
        std_vector_Insert_32_0(&apArray->kHeap, &*apArray->kHeap.begin(), apFirst, apLast, std::_Iter_cat(apFirst));
    } else if (uiCount != 0) {
        DynFixedString* pString = apArray->acStatic;
        unsigned __int64 i = uiCount;
        while (i != 0) {
            std::_Construct(pString, *apFirst);
            ++pString;
            ++apFirst;
            --i;
        }
    }
    apArray->uiCount = uiCount;
}
}   // namespace ns_bnet_impl_FixedVector_assign_FixedString

// @f4 0x142688c70
namespace ns_bnet_impl_FixedVector_char_4_1_bnet_impl_StdAllocator_char_dtor {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_impl_FixedVector_char_4_1_bnet_impl_StdAllocator_char_dtor(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_char_4_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142688cc0
namespace ns_bnet_impl_FixedVector_dtor_0_4 {
struct RecordStorage;
void std_vector_Tidy_32_0(RecordStorage*);
struct RecordStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~RecordStorage() { std_vector_Tidy_32_0(this); }
};

struct InlineRecordList {
    RecordStorage heap;
    size_t inlineSize;
    ~InlineRecordList();
};
void bnet_impl_FixedVector_ClearStaticBuffer_32_0(InlineRecordList*);
void std_vector_clear_32_0(InlineRecordList*);

// src: reasoned from inline and heap element destruction followed by storage release
InlineRecordList::~InlineRecordList() {
    if (heap.begin == heap.end)
        bnet_impl_FixedVector_ClearStaticBuffer_32_0(this);
    else
        std_vector_clear_32_0(this);
    inlineSize = 0;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_0_4

// @f4 0x142689480
// Does nothing (an empty override or callback).
void bnet_impl_FixedVector_ClearStaticBuffer_char_4()
{
}

// @f4 0x142689490
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_32_0 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);   // free routine

struct Buffer
{
    void* data;                 // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10
    char pad[0x28];             // 0x18
};

struct Owner
{
    char pad[0x18];
    uint64_t count;             // 0x18
    Buffer buffers[1];// 0x20

    void bnet_impl_FixedVector_ClearStaticBuffer_32_0();
};

void Owner::bnet_impl_FixedVector_ClearStaticBuffer_32_0()
{
    for (uint64_t i = 0; i < count; ++i)
    {
        Buffer& b = buffers[i];
        if (b.data)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(b.data);
            b.data = 0;
            b.size = 0;
            b.capacity = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_32_0

// @f4 0x1426895b0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_char_4 {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_char_bnet_impl_StdAllocator_char_Reallocate(Holder* self, size_t n);
extern "C" void __fastcall std_vector_char_bnet_impl_StdAllocator_char_Reserve(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_char_bnet_impl_StdAllocator_char_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_char_bnet_impl_StdAllocator_char_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_char_4

// @f4 0x14268a170
void bnet_impl_FixedVector_ClearStaticBuffer_32_0();
void std_vector_clear_32_0(void* a1);

void bnet_impl_FixedVector_clear_32_0(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_32_0();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_32_0(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}

// @f4 0x14268a4b0
extern void bnet_impl_FixedVector_CopyStaticToDynamic_char_4(void* self, uint64_t newCap);
extern void std_vector_char_bnet_impl_StdAllocator_char_push_back(void* self, const uint64_t* val);

void bnet_impl_FixedVector_char_4_1_bnet_impl_StdAllocator_char_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x4) {
            bnet_impl_FixedVector_CopyStaticToDynamic_char_4(self, nextCount);
            std_vector_char_bnet_impl_StdAllocator_char_push_back(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_char_bnet_impl_StdAllocator_char_push_back(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x14268bd60
namespace ns_bnet_impl_FixedVector_dtor_Catalog {
// bnet_impl_FixedVector_dtor_Catalog: destructor of a bnet HTTP response/context container.
// src: reasoned from disassembly + PDB RTTI neighborhood (Context ctor).

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct HeapVector;
struct Elem;
void bnet_impl_FixedVector_ClearStaticBuffer_Catalog(HeapVector* self, Elem* first, Elem* last);
void DestroyRange(HeapVector* self, Elem* first, Elem* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DestroyRange(this, first, last);
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Elem* first;
    Elem* last;
    Elem* limit;
};

struct Target
{
    ~Target();

    HeapVector heap;
    uint64_t count;
};

Target::~Target()
{
    Elem* first = heap.first;
    Elem* last = heap.last;
    if (first == last)
        bnet_impl_FixedVector_ClearStaticBuffer_Catalog(&heap, first, last);
    else
    {
        DestroyRange(&heap, first, last);
        heap.last = heap.first;
    }
    count = 0;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_Catalog

// @f4 0x14268bde0
namespace ns_bnet_impl_FixedVector_dtor_Fulfillment {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct HeapVector;
struct Element;
void bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment(HeapVector* self);
void std_vector_Destroy_Fulfillment(HeapVector* self, Element* first, Element* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            std_vector_Destroy_Fulfillment(this, first, last);
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Element* first;
    Element* last;
    Element* limit;
};

struct ObjList
{
    __forceinline ~ObjList()
    {
        Element* first = heap.first;
        Element* last = heap.last;
        if (first == last)
            bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment(&heap);
        else
        {
            std_vector_Destroy_Fulfillment(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void bnet_impl_FixedVector_dtor_Fulfillment(ObjList* self)
{
    self->~ObjList();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_Fulfillment

// @f4 0x14268c8c0
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Catalog {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x48];
    void* ptr68;
    void* ptr70;
    void* ptr78;
};

extern "C" void bnet_impl_FixedVector_ClearStaticBuffer_Catalog(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x68;
        do {
            void* p = *reinterpret_cast<void**>(rbx);
            if (p != nullptr) {
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p);
                *reinterpret_cast<void**>(rbx) = nullptr;
                *reinterpret_cast<void**>(rbx + 8) = nullptr;
                *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
            }
            void* q = *reinterpret_cast<void**>(rbx - 0x48);
            if (q != nullptr) {
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(q);
                *reinterpret_cast<void**>(rbx - 0x48) = nullptr;
                *reinterpret_cast<void**>(rbx - 0x40) = nullptr;
                *reinterpret_cast<void**>(rbx - 0x38) = nullptr;
            }
            ++i;
            rbx += 0x198;
        } while (i < self->count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Catalog

// @f4 0x14268c940
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment {

extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
}
void bnet_VCCS_Fulfillment_Details_dtor(void* details);

struct Details {
    ~Details() { bnet_VCCS_Fulfillment_Details_dtor(this); }

    uint8_t data[0x258];
};

struct HeapText {
    ~HeapText()
    {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* data;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (flag290)
            flag290 = 0;
    }

    uint64_t unk00;
    HeapText text;        // 008
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Details details;      // 038
    uint8_t flag290;      // 290
};

struct Owner {
    uint64_t unk00, unk08, unk10;
    size_t m_count;
    Element m_elems[1];
};

void bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment(Owner* owner)
{
    for (size_t i = 0; i < owner->m_count; ++i)
        owner->m_elems[i].~Element();
}

}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment

// @f4 0x14268cac0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_VCCS_Catalog_LocalizationData(void* object)
{
    return object;
}

// @f4 0x14268cad0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_VCCS_Catalog_LocalizationData_2(void* object)
{
    return object;
}

// @f4 0x14268cae0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_VCCS_Fulfillment(void* object)
{
    return object;
}

// @f4 0x14268cb30
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Catalog {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_Catalog();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_Catalog()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Catalog

// @f4 0x14268cd60
namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Catalog_LocalizationData {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_VCCS_Catalog_LocalizationData(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x198; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Catalog_LocalizationData

// @f4 0x14268cd70
namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Fulfillment_Item {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_VCCS_Fulfillment_Item(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x298; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Fulfillment_Item

// @f4 0x14268cf40
namespace ns_bnet_impl_FixedVector_clear_Catalog {
struct Vector {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void bnet_impl_FixedVector_ClearStaticBuffer_Catalog(Vector* vector, void* first, void* last);
void std_vector_Destroy_LocalizationData(Vector* vector, void* first, void* last);

// Clears the container: bnet_impl_FixedVector_ClearStaticBuffer_Catalog when empty, else std_vector_Destroy_LocalizationData and a reset end; +0x18 is cleared.
void bnet_impl_FixedVector_clear_Catalog(Vector* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        bnet_impl_FixedVector_ClearStaticBuffer_Catalog(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_Destroy_LocalizationData(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace ns_bnet_impl_FixedVector_clear_Catalog

// @f4 0x14268cf90
namespace ns_bnet_impl_FixedVector_clear_Fulfillment {
struct Vector {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment(Vector* vector, void* first, void* last);
void std_vector_Destroy_Fulfillment(Vector* vector, void* first, void* last);

// Clears the container: bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment when empty, else std_vector_Destroy_Fulfillment and a reset end; +0x18 is cleared.
void bnet_impl_FixedVector_clear_Fulfillment(Vector* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment(vector, first, last);
        vector->extra = 0;
        return;
    }
    std_vector_Destroy_Fulfillment(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace ns_bnet_impl_FixedVector_clear_Fulfillment

// @f4 0x14268e810
namespace ns_bnet_impl_FixedVector_ctor_AssociatedMedia {
// src: PC_PDB_2019 0x14268e810
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_AssociatedMedia(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_AssociatedMedia(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_AssociatedMedia

// @f4 0x14268e850
namespace ns_bnet_impl_FixedVector_ctor_Catalog {
// src: PC_PDB_2019 0x14268e850
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_Catalog(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_Catalog(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_Catalog

// @f4 0x14268e890
namespace ns_bnet_impl_FixedVector_ctor_Fulfillment {
// src: PC_PDB_2019 0x14268e890
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_Fulfillment(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_Fulfillment(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_Fulfillment

// @f4 0x14268e8d0
namespace ns_bnet_impl_FixedVector_ctor_VCCS_Price_8 {
// src: PC_PDB_2019 0x14268e8d0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_VCCS_Price_8(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_VCCS_Price_8(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_VCCS_Price_8

// @f4 0x14268fb70
namespace ns_bnet_impl_FixedVector_operator_assign_AssociatedMedia {
// bnet_impl_FixedVector_operator_assign_AssociatedMedia: copy-assignment of a vector of 0x4f8-byte records with an inline buffer for the first few;
// the heap part goes through the vector's own assignment, the inline records are copy-constructed in place.
// Name unknown (no symbol or string for it): kept as bnet_impl_FixedVector_operator_assign_AssociatedMedia.

struct InlineRecord;

void bnet_VCCS_AssociatedMedia_ctor(InlineRecord* apThis, const InlineRecord* apOther);

// One record of the container (0x4f8 bytes; only its copy constructor is used here).
struct InlineRecord
{
    InlineRecord(const InlineRecord& arOther) { bnet_VCCS_AssociatedMedia_ctor(this, &arOther); }

    char cData[0x4f8];
};

struct InlineRecordVector;

void bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(InlineRecordVector* apThis);
void std_vector_Destroy_AssociatedMedia(InlineRecordVector* apThis, InlineRecord* apFirst, InlineRecord* apLast);
InlineRecordVector& std_vector_operator_assign_AssociatedMedia(InlineRecordVector* apThis, const InlineRecordVector& arOther);

struct InlineRecordVector
{
    InlineRecord* pFirst;          // 00
    InlineRecord* pLast;           // 08
    InlineRecord* pEnd;            // 10
    size_t uiInlineCount;          // 18
    InlineRecord InlineRecords[4]; // 20 (inline capacity not visible in this function)

    InlineRecordVector& bnet_impl_FixedVector_operator_assign_AssociatedMedia(const InlineRecordVector& arOther);
};

InlineRecordVector& InlineRecordVector::bnet_impl_FixedVector_operator_assign_AssociatedMedia(const InlineRecordVector& arOther)
{
    if (pFirst == pLast) {
        bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(this);
    } else {
        std_vector_Destroy_AssociatedMedia(this, pFirst, pLast);
        pLast = pFirst;
    }
    uiInlineCount = 0;
    std_vector_operator_assign_AssociatedMedia(this, arOther);
    if (arOther.pFirst == arOther.pLast) {
        for (size_t i = 0; i < arOther.uiInlineCount; ++i) {
            InlineRecord* pDest = &InlineRecords[i];
            new (pDest) InlineRecord(arOther.InlineRecords[i]);
        }
    }
    uiInlineCount = arOther.uiInlineCount;
    return *this;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_AssociatedMedia

// @f4 0x14268fc30
namespace ns_bnet_impl_FixedVector_operator_assign_Catalog {
// bnet::FixedVector<T,N>::operator= (src: RTTI names FixedVector<UgcContent,25> in the same library): clears both the
// inline elements and the overflow vector, copies the overflow vector, then copy-constructs the source's inline
// elements in place when it has no overflow, and takes its inline count.

// The 0x198-byte element (two heap strings among its members).
struct Elem;

// Destroys [apFirst, apLast) of the overflow vector (the allocator comes first).
void DestroyRange(void* apAllocator, Elem* apFirst, Elem* apLast);

// The element's copy constructor.
void bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(Elem* apThis, const Elem* apSource);

struct Elem
{
    Elem(const Elem& akSource) { bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(this, &akSource); }

    char acData[0x198];
};

namespace bnet
{
    // The overflow storage: a std::vector-shaped heap array.
    template <class T>
    struct OverflowVector
    {
        bool empty() const { return m_pFirst == m_pLast; }
        void clear()
        {
            DestroyRange(this, m_pFirst, m_pLast);
            m_pLast = m_pFirst;
        }

        T* m_pFirst;   // 00
        T* m_pLast;    // 08
        T* m_pEnd;     // 10
    };

    template <class T, unsigned int N>
    class FixedVector;

    // FixedVector::DestroyInline (destroys the inline elements)
    void bnet_impl_FixedVector_ClearStaticBuffer_Catalog(FixedVector<Elem, 1>* apThis);
    // the overflow vector's copy assignment
    void std_vector_operator_assign_Catalog(OverflowVector<Elem>* apThis, const OverflowVector<Elem>* apSource);

    template <class T, unsigned int N>
    class FixedVector
    {
    public:
        FixedVector& operator=(const FixedVector& akOther);

        OverflowVector<T> m_kOverflow;   // 00
        unsigned __int64  m_uiCount;     // 18
        T*                GetInline() { return (T*)m_acInline; }
        const T*          GetInline() const { return (const T*)m_acInline; }
        char              m_acInline[N * sizeof(T)];   // 20
    };

    template <class T, unsigned int N>
    FixedVector<T, N>& FixedVector<T, N>::operator=(const FixedVector& akOther)
    {
        if (m_kOverflow.empty())
            bnet_impl_FixedVector_ClearStaticBuffer_Catalog(this);
        else
            m_kOverflow.clear();
        m_uiCount = 0;

        std_vector_operator_assign_Catalog(&m_kOverflow, &akOther.m_kOverflow);
        if (akOther.m_kOverflow.empty())
        {
            for (unsigned __int64 i = 0; i < akOther.m_uiCount; ++i)
                new (&GetInline()[i]) T(akOther.GetInline()[i]);
        }
        m_uiCount = akOther.m_uiCount;
        return *this;
    }

    template class FixedVector<Elem, 1>;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_Catalog

// @f4 0x14268fcf0
namespace ns_bnet_impl_FixedVector_operator_assign_Fulfillment {
// element of 0x298 bytes; copy ctor bnet_VCCS_Fulfillment_Item_ctor
class Element_bnet_VCCS_Fulfillment_Item_ctor
{
public:
    Element_bnet_VCCS_Fulfillment_Item_ctor(const Element_bnet_VCCS_Fulfillment_Item_ctor& other);
    char data[0x298];
};

// std::vector<Element> storage (VS2012 layout); _Destroy and operator= are out of line
struct Vec
{
    void std_vector_Destroy_Fulfillment(Element_bnet_VCCS_Fulfillment_Item_ctor* first, Element_bnet_VCCS_Fulfillment_Item_ctor* last);   // _Destroy
    Vec& std_vector_operator_assign_Fulfillment(const Vec& right);                       // operator=

    bool empty() const { return _Myfirst == _Mylast; }
    void clear()
    {
        std_vector_Destroy_Fulfillment(_Myfirst, _Mylast);
        _Mylast = _Myfirst;
    }

    Element_bnet_VCCS_Fulfillment_Item_ctor* _Myfirst;
    Element_bnet_VCCS_Fulfillment_Item_ctor* _Mylast;
    Element_bnet_VCCS_Fulfillment_Item_ctor* _Myend;
};

// bnet-style fixed array: vector storage + count + inline buffer
class FixedArray
{
public:
    FixedArray& bnet_impl_FixedVector_operator_assign_Fulfillment(const FixedArray& that);   // operator=

private:
    void bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment();   // destroys the inline buffer elements

    static void construct(Element_bnet_VCCS_Fulfillment_Item_ctor* p, const Element_bnet_VCCS_Fulfillment_Item_ctor& v)
    {
        ::new (p) Element_bnet_VCCS_Fulfillment_Item_ctor(v);
    }

    void clear()
    {
        if (m_data.empty())
            bnet_impl_FixedVector_ClearStaticBuffer_Fulfillment();
        else
            m_data.clear();
        m_size = 0;
    }

    Vec m_data;               // 0x00
    size_t m_size;                      // 0x18
    Element_bnet_VCCS_Fulfillment_Item_ctor m_buffer[1];  // 0x20
};

FixedArray& FixedArray::bnet_impl_FixedVector_operator_assign_Fulfillment(const FixedArray& that)
{
    clear();
    m_data.std_vector_operator_assign_Fulfillment(that.m_data);
    if (that.m_data.empty())
    {
        for (size_t i = 0; i < that.m_size; ++i)
            construct(&m_buffer[i], that.m_buffer[i]);
    }
    m_size = that.m_size;
    return *this;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_Fulfillment

// @f4 0x14268fdb0
namespace ns_bnet_impl_FixedVector_operator_assign_VCCS_Price_8 {
class RequestRecord
{
public:
    RequestRecord(const RequestRecord& akOther);   // src: symbol map 0x14268f600
    unsigned char ucData[0x710];                   // layout unknown; size from the element stride
};

struct Vec
{
    RequestRecord* pBegin;
    RequestRecord* pEnd;
    RequestRecord* pCapacity;
    size_t uiCount;
    RequestRecord kStorage[1];   // inline storage, used while no heap block is held; real count unknown

    Vec& Assign(const Vec& akOther);   // 0x1426905c0
};

struct RecordAllocator {};
struct NonscalarTag {};
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(RequestRecord* pFirst, RequestRecord* pLast, RecordAllocator* pAlloc, NonscalarTag kTag);
void bnet_impl_FixedVector_ClearStaticBuffer_Price(Vec* pThis);

// Placement copy construction, as the standard allocator does it.
static inline void Construct(RequestRecord* pPtr, const RequestRecord& akVal)
{
    ::new ((void*)pPtr) RequestRecord(akVal);
}

// Copy assignment of a vector with inline storage: clear, copy the heap part, then copy the inline items.
Vec* bnet_impl_FixedVector_operator_assign_VCCS_Price_8(Vec* pThis, const Vec* pOther)
{
    if (pThis->pBegin == pThis->pEnd)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_Price(pThis);
    }
    else
    {
        RecordAllocator kAlloc;
        NonscalarTag kTag;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(pThis->pBegin, pThis->pEnd, &kAlloc, kTag);
        pThis->pEnd = pThis->pBegin;
    }
    pThis->uiCount = 0;
    pThis->Assign(*pOther);
    if (pOther->pBegin == pOther->pEnd)
    {
        for (size_t i = 0; i < pOther->uiCount; ++i)
            Construct(&pThis->kStorage[i], pOther->kStorage[i]);
    }
    pThis->uiCount = pOther->uiCount;
    return pThis;
}
}   // namespace ns_bnet_impl_FixedVector_operator_assign_VCCS_Price_8

// @f4 0x1426919d0
namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_AssociatedMedia_1_2 {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_VCCS_AssociatedMedia_1_2(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x4f8; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_AssociatedMedia_1_2

// @f4 0x1426919e0
namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Catalog_LocalizationData_2 {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_VCCS_Catalog_LocalizationData_2(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x198; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Catalog_LocalizationData_2

// @f4 0x1426919f0
namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Fulfillment_Item_2 {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_VCCS_Fulfillment_Item_2(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x298; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Fulfillment_Item_2

// @f4 0x142691a00
namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Price_8_2 {
struct Obj {
    char m_pad[1];
};
void* bnet_impl_FixedVector_StaticBuffer_VCCS_Price_8_2(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x710; }
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_VCCS_Price_8_2

// @f4 0x142693770
namespace ns_bnet_impl_FixedVector_dtor_ElementNode_5 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_ElementNode_5(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_ElementNode_5

// @f4 0x1426937c0
namespace ns_bnet_impl_FixedVector_dtor_CMS {
extern "C" void bnet_impl_FixedVector_clear_CMS(void* self);
extern "C" void bnet_CMS_Message_dtor(void* self);
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* unk10;
};

extern "C" void bnet_impl_FixedVector_dtor_CMS(Cls* self)
{
    bnet_impl_FixedVector_clear_CMS(self);
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    bnet_CMS_Message_dtor(rbx);
                }
                rbx += 0x448;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_CMS

// @f4 0x142693f80
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_CMS {
// A 0x448-byte element; bnet_CMS_Message_dtor is its per-element operation.
struct Element {
    char data[0x448];
};
void bnet_CMS_Message_dtor(Element* element);

struct ElementSet {
    char pad00[0x18];
    uint64_t count;               // 18
    Element elements[1]; // 20

    void bnet_impl_FixedVector_ClearStaticBuffer_CMS();
};

// Apply bnet_CMS_Message_dtor to every element.
void ElementSet::bnet_impl_FixedVector_ClearStaticBuffer_CMS()
{
    for (uint64_t i = 0; i < count; ++i)
    {
        bnet_CMS_Message_dtor(&elements[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_CMS

// @f4 0x142693fd0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_5 {
// A vector of pointers, laid out and behaving as the standard vector of this compiler's library; its two growing
// functions are out of line in the game.
struct PointerVector {
    void std_vector_Reallocate_ElementNode(size_t count);
    void std_vector_Reserve_ElementNode(size_t count);

    size_t capacity() const { return end - first; }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(void*); }
    bool Inside(void* const* item) const { return item < last && first <= item; }

    void reserve(size_t count)
    {
        if (capacity() < count) {
            if (max_size() < count) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_ElementNode(count);
        }
    }

    void push_back(void* const& value)
    {
        if (Inside(&value)) {
            size_t index = &value - first;
            if (last == end) {
                std_vector_Reserve_ElementNode(1);
            }
            new (last) void*(first[index]);
            ++last;
        } else {
            if (last == end) {
                std_vector_Reserve_ElementNode(1);
            }
            new (last) void*(value);
            ++last;
        }
    }

    void** first;
    void** last;
    void** end;
};

// A list that keeps its first pointers inside itself and can move them into a vector.
struct SmallPointerList {
    void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_5(size_t capacity);

    PointerVector vector;
    size_t inlineCount;
    void* inlineItems[1];  // the first of the inline pointers; how many there is room for is not known
};

// Moves to vector storage: reserves room for the given number of pointers and appends the inline ones.
void SmallPointerList::bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_5(size_t capacity)
{
    vector.reserve(capacity);
    for (size_t i = 0; i < inlineCount; ++i) {
        vector.push_back(inlineItems[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_5

// @f4 0x1426940c0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_CMS {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem {
    uint8_t raw[0x448];
};

struct DynArray;
extern void std_vector_Reallocate_CMS(DynArray* self, size_t count);
extern void std_vector_push_back_CMS(DynArray* self, const Elem& val);
extern void bnet_CMS_Message_dtor(Elem* elem);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x3bcbadc7f10d14ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_CMS(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_CMS(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        bnet_CMS_Message_dtor(&m_inlineBuf[i]);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_CMS

// @f4 0x142694210
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_5(void* object)
{
    return object;
}

// @f4 0x142694220
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_5_2(void* object)
{
    return object;
}

// @f4 0x142694240
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_ElementNode_5()
{
    return true;
}

// @f4 0x142694250
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_CMS()
{
    return true;
}

// @f4 0x142694270
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_5 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_5();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_5()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode_5

// @f4 0x142694480
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_5_1(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x142694490
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_5_1_2(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x142694810
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride448(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x448;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x448 + base;
    }
    return offset - 0x428 + reinterpret_cast<uintptr_t>(fields);
}

// @f4 0x142694850
namespace ns_bnet_impl_FixedVector_capacity_ElementNode_5 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t bnet_impl_FixedVector_capacity_ElementNode_5() const;
};

// The count from first to third, or 5 when the span is empty.
int64_t Span::bnet_impl_FixedVector_capacity_ElementNode_5() const
{
    return first != second ? third - first : 5;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_ElementNode_5

// @f4 0x142694870
namespace ns_bnet_impl_FixedVector_capacity_CMS {
struct Entry {
    char data[0x448];
};
struct Object {
    Entry* begin;     // 00
    Entry* end;       // 08
    Entry* capacity;  // 10
};

// The capacity in entries, or 5 when the array is empty.
size_t bnet_impl_FixedVector_capacity_CMS(Object* object)
{
    Entry* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 5;
}
}   // namespace ns_bnet_impl_FixedVector_capacity_CMS

// @f4 0x1426948e0
namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_5 {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_cbegin_ElementNode_5(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_cbegin_ElementNode_5

// @f4 0x1426948f0
namespace ns_bnet_impl_FixedVector_cend_ElementNode_5 {
struct Object {
    void** begin;     // 00
    void** end;       // 08
    char pad10[8];
    size_t count;     // 18
    void* inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
void** bnet_impl_FixedVector_cend_ElementNode_5(Object* object)
{
    void** begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace ns_bnet_impl_FixedVector_cend_ElementNode_5

// @f4 0x142694910
namespace ns_bnet_impl_FixedVector_clear_ElementNode_5 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_ElementNode_5(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_ElementNode_5

// @f4 0x142694930
namespace ns_bnet_impl_FixedVector_clear_CMS {
struct Element
{
    char data[0x448];
};

void bnet_CMS_Message_dtor(Element* element);

struct Container
{
    void* head;                 // 0x00
    void* tail;                 // 0x08
    char pad10[8];
    unsigned __int64 count;     // 0x18
    Element elements[1];  // 0x20

    void std_vector_clear_CMS();
    void bnet_impl_FixedVector_clear_CMS();
};

void Container::bnet_impl_FixedVector_clear_CMS()
{
    if (head == tail)
    {
        for (unsigned __int64 i = 0; i < count; ++i)
            bnet_CMS_Message_dtor(&elements[i]);
    }
    else
    {
        std_vector_clear_CMS();
    }
    count = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_CMS

// @f4 0x142694aa0
namespace ns_bnet_impl_FixedVector_emplace_back_CMS {
struct Elem
{
    char data[0x448];
};

Elem* bnet_CMS_Message_ctor_2(Elem* elem);

class DynArray
{
public:
    void MigrateToDynamic(unsigned __int64 newCount);

    Elem* pBegin;     // 0x00
    Elem* pCurrent;   // 0x08
    Elem* pEnd;       // 0x10
    unsigned __int64 count;     // 0x18
    Elem inlineData[5];   // 0x20
};

void std_vector_Reserve_CMS(DynArray* self, unsigned int n);

Elem* bnet_impl_FixedVector_emplace_back_CMS(DynArray* self)
{
    if (self->pBegin != self->pCurrent)
    {
        if (self->pCurrent == self->pEnd)
            std_vector_Reserve_CMS(self, 1);
        if (self->pCurrent)
            bnet_CMS_Message_ctor_2(self->pCurrent);
        self->pCurrent += 1;
        self->count = self->pCurrent - self->pBegin;
        return self->pCurrent - 1;
    }
    unsigned __int64 n = self->count;
    ++n;
    if (n > 5)
    {
        self->MigrateToDynamic(n);
        if (self->pCurrent == self->pEnd)
            std_vector_Reserve_CMS(self, 1);
        if (self->pCurrent)
            bnet_CMS_Message_ctor_2(self->pCurrent);
        self->pCurrent += 1;
        self->count = self->pCurrent - self->pBegin;
        return self->pCurrent - 1;
    }
    Elem* p = &self->inlineData[n - 1];
    Elem* result;
    if (p)
        result = bnet_CMS_Message_ctor_2(p);
    else
        result = 0;
    ++self->count;
    return result;
}
}   // namespace ns_bnet_impl_FixedVector_emplace_back_CMS

// @f4 0x142694c40
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_5(void* self, uint64_t newCap);
extern void std_vector_push_back_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_ElementNode_5(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x5) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_5(self, nextCount);
            std_vector_push_back_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x142694db0
namespace ns_bnet_impl_FixedVector_reserve_ElementNode_5 {
struct Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_ElementNode(void* v, size_t n);

struct Vec {
    Item* first;
    Item* last;
    Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_ElementNode(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 5;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct Helper {
    // src: reasoned name
    static void EnsureVecCap(Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void Helper::EnsureVecCap(Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace ns_bnet_impl_FixedVector_reserve_ElementNode_5

// @f4 0x142695950
namespace ns_bnet_impl_FixedVector_dtor_Status {

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct HeapVector;
struct Elem;
void bnet_impl_FixedVector_ClearStaticBuffer_Status(HeapVector* self);
void DestroyRange(HeapVector* self, Elem* first, Elem* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            DestroyRange(this, first, last);
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Elem* first;
    Elem* last;
    Elem* limit;
};

struct ElementContainer
{
    __forceinline ~ElementContainer()
    {
        Elem* first = heap.first;
        Elem* last = heap.last;
        if (first == last)
            bnet_impl_FixedVector_ClearStaticBuffer_Status(&heap);
        else
        {
            DestroyRange(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

// src: reasoned name from the container layout; the target itself stays anonymous.
void bnet_impl_FixedVector_dtor_Status(ElementContainer* owner)
{
    owner->~ElementContainer();
}

}   // namespace ns_bnet_impl_FixedVector_dtor_Status

// @f4 0x142696090
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Status {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Buffer
{
    void* data;                 // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10

    void Clear()
    {
        if (data)
        {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Entry
{
    Buffer first;     // 0x00
    char pad18[0x60 - 0x18];
    Buffer second;    // 0x60
    char pad78[0xc0 - 0x78];
};

struct Container
{
    char pad00[0x18];
    uint64_t count;             // 0x18
    Entry entries[1]; // 0x20

    void bnet_impl_FixedVector_ClearStaticBuffer_Status();
};

void Container::bnet_impl_FixedVector_ClearStaticBuffer_Status()
{
    uint64_t i = 0;
    for (; i < count; ++i)
    {
        Entry* e = &entries[i];
        e->second.Clear();
        e->first.Clear();
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_Status

// @f4 0x142696430
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Status {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// A vector with a small inline buffer; its heap block goes back through the free hook.
template <int N>
struct InlineVector {
    void* first;
    void* last;
    void* end;
    void* unk18;
    char buffer[N];

    void Release()
    {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Element {
    InlineVector<0x38> keys;
    uint32_t unk58;
    InlineVector<0x40> values;

    void Destroy()
    {
        values.Release();
        keys.Release();
    }
};

struct ElementVector {
    Element* first;
    Element* last;
    Element* end;

    void std_vector_Reallocate_Status(size_t count);
    void std_vector_push_back_Status(const Element& element);
};

struct ElementList {
    ElementVector heap;
    size_t count;
    Element items[4];

    void bnet_impl_FixedVector_CopyStaticToDynamic_Status(size_t capacity);
};

// Moves the inline elements into the heap vector once more than four are needed.
void ElementList::bnet_impl_FixedVector_CopyStaticToDynamic_Status(size_t capacity)
{
    if (static_cast<size_t>(heap.end - heap.first) < capacity) {
        if (capacity > static_cast<size_t>(-1) / sizeof(Element)) {
            std::_Xlength_error("vector<T> too long");
        }
        heap.std_vector_Reallocate_Status(capacity);
    }
    for (size_t i = 0; i < count; ++i) {
        heap.std_vector_push_back_Status(items[i]);
    }
    for (size_t i = 0; i < count; ++i) {
        items[i].Destroy();
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Status

// @f4 0x1426965a0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_Status(void* object)
{
    return object;
}

// @f4 0x1426965c0
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_Status()
{
    return true;
}

// @f4 0x142696850
namespace ns_bnet_impl_FixedVector_StaticBuffer_Status {
struct Entry
{
    unsigned char payload[0xc0];
};

struct EntryArrayHeader
{
    unsigned char metadata[0x20];

    Entry* bnet_impl_FixedVector_StaticBuffer_Status(size_t index);
};

Entry* EntryArrayHeader::bnet_impl_FixedVector_StaticBuffer_Status(size_t index)
{
    Entry* entries = reinterpret_cast<Entry*>(this + 1);
    return entries + index;
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_Status

// @f4 0x142696ca0
namespace ns_bnet_impl_FixedVector_clear_Status {
struct Range
{
    char* first;                // 0x00
    char* last;                 // 0x08
    char* end;                  // 0x10
    uint64_t marker;            // 0x18
};

void bnet_impl_FixedVector_ClearStaticBuffer_Status(Range* range, char* first, char* last);
void std_vector_Destroy_Status(Range* range, char* first, char* last);

// Empties the range: an empty range goes through bnet_impl_FixedVector_ClearStaticBuffer_Status, otherwise its items are destroyed by std_vector_Destroy_Status.
void bnet_impl_FixedVector_clear_Status(Range* range)
{
    if (range->first == range->last)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_Status(range, range->first, range->last);
    }
    else
    {
        std_vector_Destroy_Status(range, range->first, range->last);
        range->last = range->first;
    }
    range->marker = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_Status

// @f4 0x142696e70
namespace ns_bnet_impl_FixedVector_push_back_Status {
// small-buffer container of bnet::Status::ExtServerStatusResult::StatusEntry: add
namespace bnet { namespace Status { class ExtServerStatusResult {
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& rhs);
        char data[0xc0];
    };
}; } }

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

class StatusEntryVector
{
public:
    bool _Inside(const StatusEntry* _Ptr) const
    {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }
    std::allocator<StatusEntry> _Getal() const { return std::allocator<StatusEntry>(); }
    void std_vector_Reserve_Status(unsigned __int64 _Count); // _Reserve
    void std_vector_push_back_Status(const StatusEntry& _Val);  // push_back
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    bool empty() const { return _Myfirst == _Mylast; }

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

class StatusEntryList
{
public:
    void bnet_impl_FixedVector_CopyStaticToDynamic_Status(unsigned __int64 auiCount); // move the inline entries to the vector
    void bnet_impl_FixedVector_push_back_Status(const StatusEntry& arEntry);

    StatusEntryVector kVector;        // +0x00
    unsigned __int64 uiCount;         // +0x18
    StatusEntry kInline[4];           // +0x20
};

void StatusEntryList::bnet_impl_FixedVector_push_back_Status(const StatusEntry& arEntry)
{
    if (!kVector.empty())
    {
        kVector.std_vector_push_back_Status(arEntry);
        uiCount = kVector.size();
    }
    else
    {
        unsigned __int64 uiNew = uiCount + 1;
        if (uiNew > 4)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_Status(uiNew);
            kVector.std_vector_push_back_Status(arEntry);
            uiCount = kVector.size();
        }
        else
        {
            std::allocator<StatusEntry>().construct(&kInline[uiNew - 1], arEntry);
            ++uiCount;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_Status

// @f4 0x14269aa10
namespace ns_bnet_impl_FixedVector_dtor_ElementNode_1 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_FixedVector_dtor_ElementNode_1(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_ElementNode_1

// @f4 0x14269aa60
namespace ns_bnet_impl_FixedVector_dtor_CdpChunk {
// A std::vector-based container (bnet): its destructor empties the vector, clears the count, then destroys the vector.
void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy(void* v); // std::vector::~vector

struct Vector
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear(); // std::vector::clear
    ~Vector() { std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy(this); }
};

struct Obj
{
    Vector items;
    unsigned __int64 count;
    ~Obj();
};

void bnet_impl_FixedVector_ClearStaticBuffer_CdpChunk(Obj* self);

Obj::~Obj()
{
    if (items.empty())
        bnet_impl_FixedVector_ClearStaticBuffer_CdpChunk(this);
    else
        items.std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear();
    count = 0;
}
}   // namespace ns_bnet_impl_FixedVector_dtor_CdpChunk

// @f4 0x14269b340
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_CdpChunk {
struct ResourceEntry
{
    void* handle;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x40];
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

struct ResourceTable
{
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x10];
    ResourceEntry entries[1];
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_FixedVector_ClearStaticBuffer_CdpChunk(ResourceTable* table)
{
    for (uint64_t i = 0; i < table->count; ++i)
    {
        ResourceEntry* entry = &table->entries[i];
        if (entry->handle)
        {
            bnet_impl_detail_ToValue_ctor_helper(entry->handle);
            entry->handle = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_CdpChunk

// @f4 0x14269b3a0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_1 {
struct Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_Reallocate_ElementNode(Holder* self, size_t n);
extern "C" void __fastcall std_vector_Reserve_ElementNode(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_Reserve_ElementNode(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_1

// @f4 0x14269b490
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_CdpChunk {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

extern "C" void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate(void* self, size_t count);
extern "C" void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_push_back(void* self, void* slot);

struct Slot {
    void* data00;
    void* finish00;
    void* capacity00;
};

struct Pool {
    void* begin;
    void* end;
    void* limit;
    size_t slotCount;
    Slot slots[1];
};

extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_CdpChunk(Pool* self, size_t count)
{
    size_t capacity = (static_cast<char*>(self->limit) - static_cast<char*>(self->begin)) / 0x70;
    if (capacity < count) {
        if (count > 0x249249249249249ULL)
            std::_Xlength_error("vector<T> too long");
        std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate(self, count);
    }

    for (size_t i = 0; i < self->slotCount; ++i)
        std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_push_back(self, reinterpret_cast<char*>(self) + 0x20 + i * 0x70);

    size_t j = 0;
    if (self->slotCount > 0) {
        Slot* slot = reinterpret_cast<Slot*>(reinterpret_cast<char*>(self) + 0x30);
        do {
            if (slot->data00) {
                bnet_impl_detail_ToValue_ctor_helper(slot->data00);
                slot->data00 = 0;
                slot->finish00 = 0;
                slot->capacity00 = 0;
            }
            slot = reinterpret_cast<Slot*>(reinterpret_cast<char*>(slot) + 0x70);
            ++j;
        } while (j < self->slotCount);
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_CdpChunk

// @f4 0x14269bb90
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode(void* object)
{
    return object;
}

// @f4 0x14269bba0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_ElementNode_2(void* object)
{
    return object;
}

// @f4 0x14269bbb0
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_CdpChunk_5_2(void* object)
{
    return object;
}

// @f4 0x14269bbd0
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_ElementNode()
{
    return true;
}

// @f4 0x14269bbe0
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_CdpChunk()
{
    return true;
}

// @f4 0x14269bc00
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_ElementNode

// @f4 0x14269be10
uintptr_t bnet_impl_FixedVector_StaticBuffer_ElementNode_1(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}

// @f4 0x14269be20
namespace ns_bnet_impl_FixedVector_StaticBuffer_CdpChunk {
struct Entry {
    char data[0x70];
};
struct Object {
    char pad00[0x20];
    Entry entries[1];  // 20
};

// Returns entry index of the array at +0x20 (0x70-byte entries).
Entry* bnet_impl_FixedVector_StaticBuffer_CdpChunk(Object* object, size_t index)
{
    return &object->entries[index];
}
}   // namespace ns_bnet_impl_FixedVector_StaticBuffer_CdpChunk

// @f4 0x14269c310
void bnet_impl_FixedVector_ClearStaticBuffer_CdpChunk();
void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear(void* a1);

void bnet_impl_FixedVector_clear_CdpChunk(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_CdpChunk();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}

// @f4 0x14269c5a0
extern void bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_1(void* self, uint64_t newCap);
extern void std_vector_push_back_ElementNode(void* self, const uint64_t* val);

void bnet_impl_FixedVector_push_back_ElementNode_1(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x1) {
            bnet_impl_FixedVector_CopyStaticToDynamic_ElementNode_1(self, nextCount);
            std_vector_push_back_ElementNode(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_ElementNode(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}

// @f4 0x14269c710
namespace ns_bnet_impl_FixedVector_reserve_ElementNode {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x8];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_ElementNode(Vector* vector, size_t count);

// Reserves room for count 0x8-byte elements.
inline void Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (1 when empty).
void bnet_impl_FixedVector_reserve_ElementNode(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 1;
    if (count > capacity) {
        Reserve(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_ElementNode

// @f4 0x14269c7d0
namespace ns_bnet_impl_FixedVector_resize_CdpChunk {
namespace bnet
{
struct CdpChunk
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
};

namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<bnet::CdpChunk, bnet::_impl::StdAllocator<bnet::CdpChunk> > ChunkVec;

struct ChunkVector : ChunkVec
{
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear();
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Destroy(bnet::CdpChunk* first, bnet::CdpChunk* last);
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reserve(size_t count);
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_resize(size_t _Newsize);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

struct FixedString64Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];

    FixedString64Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct CdpChunkSlot
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    FixedString64Slot m_name;

    CdpChunkSlot() : unk00(0), unk08(0) {}
};

struct FixedChunkVector5 : ChunkVector
{
    unsigned __int64 m_size;
    unsigned char m_buffer[560];

    void bnet_impl_FixedVector_CopyStaticToDynamic_CdpChunk(size_t count);
    void bnet_impl_FixedVector_resize_CdpChunk(size_t _Newsize);
};

void FixedChunkVector5::bnet_impl_FixedVector_resize_CdpChunk(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_resize(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 5)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_CdpChunk(_Newsize);
            std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_resize(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((CdpChunkSlot*)m_buffer)[i]) CdpChunkSlot();
        m_size = _Newsize;
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((CdpChunkSlot*)m_buffer)[i].~CdpChunkSlot();
        m_size = _Newsize;
    }
}
}   // namespace ns_bnet_impl_FixedVector_resize_CdpChunk

// @f4 0x14269d230
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* buffer);

struct BufferedCollection
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
    size_t pendingCount;

    void bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_dtor();
};

void BufferedCollection::bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_dtor()
{
    if (begin != end)
        end = begin;
    pendingCount = 0;

    if (begin)
    {
        bnet_impl_detail_ToValue_ctor_helper(begin);
        begin = 0;
        end = 0;
        capacityEnd = 0;
    }
}

// @f4 0x14269db00
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_32 {
// A byte vector laid out as the standard library's (first, last, end).
struct ByteVector {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;

    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(size_t count);
    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(size_t count);

    bool Inside(const uint8_t* item) const { return item < last && first <= item; }

    void reserve(size_t count)
    {
        if (static_cast<size_t>(end - first) < count) {
            if (static_cast<size_t>(-1) / sizeof(uint8_t) < count)
                std::_Xlength_error("vector<T> too long");
            std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(count);
        }
    }

    void push_back(const uint8_t& value)
    {
        if (Inside(&value)) {
            size_t index = &value - first;
            if (last == end)
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(1);
            ::new (static_cast<void*>(last)) uint8_t(first[index]);
            ++last;
        } else {
            if (last == end)
                std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(1);
            ::new (last) uint8_t(value);
            ++last;
        }
    }
};

// Bytes kept in a 32-byte inline buffer until they outgrow it, then in the vector.
struct PendingBytes {
    ByteVector bytes;
    size_t count;
    uint8_t buffer[32];

    void bnet_impl_FixedVector_CopyStaticToDynamic_uchar_32(size_t capacity);
};

// Reserves room for the requested capacity and copies the pending bytes into the vector.
void PendingBytes::bnet_impl_FixedVector_CopyStaticToDynamic_uchar_32(size_t capacity)
{
    bytes.reserve(capacity);
    for (size_t i = 0; i < count; ++i)
        bytes.push_back(buffer[i]);
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_uchar_32

// @f4 0x14269dbe0
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_int_32 {
struct Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_int_bnet_impl_StdAllocator_int_Reallocate(Holder* self, size_t n);
extern "C" void __fastcall std_vector_int_bnet_impl_StdAllocator_int_Reserve(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_int_bnet_impl_StdAllocator_int_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_int_32

// @f4 0x14269de20
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_int_32(void* object)
{
    return object;
}

// @f4 0x14269de30
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_int_32_2(void* object)
{
    return object;
}

// @f4 0x14269de50
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_uchar_32()
{
    return true;
}

// @f4 0x14269de60
// Always true (a trivial override).
bool bnet_impl_FixedVector_IsOverflowEnabled_int()
{
    return true;
}

// @f4 0x14269de80
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_int_32 {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_int_32();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_int_32()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_int_32

// @f4 0x14269e090
namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_StaticBuffer {
struct Object
{
    uint32_t* bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_StaticBuffer(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object::bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_StaticBuffer(uint64_t index)
{
    return &items[index];
}
}   // namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_StaticBuffer

// @f4 0x14269e0a0
namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_StaticBuffer_2 {
struct Object
{
    uint32_t* bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_StaticBuffer_2(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object::bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_StaticBuffer_2(uint64_t index)
{
    return &items[index];
}
}   // namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_StaticBuffer_2

// @f4 0x14269e0b0
struct bnet_impl_FixedVector_capacity_uchar_Target
{
    void* ptr00;
    void* ptr08;
    uintptr_t unk10;
};

extern "C" uintptr_t bnet_impl_FixedVector_capacity_uchar(bnet_impl_FixedVector_capacity_uchar_Target* self)
{
    void* ptr00 = self->ptr00;
    void* ptr08 = self->ptr08;

    if (ptr00 != ptr08)
    {
        return self->unk10 - reinterpret_cast<uintptr_t>(ptr00);
    }

    return 0x20;
}

// @f4 0x14269e0d0
namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_capacity {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_capacity() const;
};

// The count from first to third, or 32 when the span is empty.
int64_t Span::bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_capacity() const
{
    return first != second ? third - first : 32;
}
}   // namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_capacity

// @f4 0x14269e0f0
namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_cbegin {
struct StandInStruct {
    void* first;
    void* second;

};

void* bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_cbegin(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_cbegin

// @f4 0x14269e100
namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_cend {
struct Buf
{
    uint32_t* data;       // 0x00
    uint32_t* inlineData; // 0x08
    char pad[8];
    int64_t index;        // 0x18
    uint32_t* bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_cend();
};

uint32_t* Buf::bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_cend()
{
    if (data != inlineData)
        return data + index;
    return (uint32_t*)this + (index + 8);
}
}   // namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_cend

// @f4 0x14269e120
namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_clear {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_clear(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_clear

// @f4 0x14269e150
namespace ns_bnet_impl_FixedVector_push_back_uchar_32 {
extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_uchar_32(void* self, uint64_t count);
extern "C" void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(void* self, void* value);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_push_back_uchar_32(Cls* self, uint8_t* value)
{
    uint64_t rax = self->unk08;
    if (self->unk00 != rax) {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(self, value);
    } else {
        uint64_t count = self->unk18 + 1;
        if (count > 0x20) {
            bnet_impl_FixedVector_CopyStaticToDynamic_uchar_32(self, count);
            std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(self, value);
        } else {
            uint8_t* dest = reinterpret_cast<uint8_t*>(self) + 0x1f + count;
            if (dest != nullptr) {
                *dest = *value;
            }
            self->unk18 += 1;
            return;
        }
    }
    self->unk18 = self->unk08 - self->unk00;
}
}   // namespace ns_bnet_impl_FixedVector_push_back_uchar_32

// @f4 0x14269e1c0
namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_push_back {
struct UIntVector
{
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(const uint32_t& value);
};

struct SmallUIntVector : UIntVector
{
    size_t count;
    uint32_t local[0x20];

    void bnet_impl_FixedVector_CopyStaticToDynamic_int_32(size_t capacity);
    void bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_push_back(const uint32_t& value);
};

void SmallUIntVector::bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_push_back(const uint32_t& value)
{
    if (first == last)
    {
        size_t required = count + 1;
        if (required > 0x20)
        {
            bnet_impl_FixedVector_CopyStaticToDynamic_int_32(required);
            std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(value);
            count = last - first;
        }
        else
        {
            new (&local[required - 1]) uint32_t(value);
            ++count;
        }
    }
    else
    {
        std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(value);
        count = last - first;
    }
}
}   // namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_push_back

// @f4 0x14269e240
namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_reserve {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_int_bnet_impl_StdAllocator_int_Reallocate(Vector* vector, size_t count);

// Reserves room for count 0x4-byte elements.
inline void Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_int_bnet_impl_StdAllocator_int_Reallocate(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (32 when empty).
void bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_reserve(Vector* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 32;
    if (count > capacity) {
        Reserve(vector, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_int_32_1_bnet_impl_StdAllocator_int_reserve

// @f4 0x14269f1d0
namespace ns_bnet_impl_FixedVector_dtor_BasicSubString_char {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedVector_dtor_BasicSubString_char(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_BasicSubString_char

// @f4 0x14269f540
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_BasicSubString_char {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem { uint64_t v[2]; };

struct DynArray;
extern void std_vector_Reallocate_BasicSubString_char(DynArray* self, size_t count);
extern void std_vector_Reserve_BasicSubString_char(DynArray* self, size_t count);

static inline void Construct(Elem* dst, const Elem& src) { new (dst) Elem(src); }

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_BasicSubString_char(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                std_vector_Reserve_BasicSubString_char(this, 1);
            }
            Construct(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                std_vector_Reserve_BasicSubString_char(this, 1);
            }
            Construct(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_BasicSubString_char

// @f4 0x1426a0910
namespace ns_bnet_impl_FixedVector_push_back_BasicSubString_char {
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void std_vector_push_back_BasicSubString_char(void* vector, const PairItem* item);

// A vector that keeps up to 10 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[10];

    void bnet_impl_FixedVector_CopyStaticToDynamic_BasicSubString(size_t needed);
    void bnet_impl_FixedVector_push_back_BasicSubString_char(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector::bnet_impl_FixedVector_push_back_BasicSubString_char(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_BasicSubString(needed);
            std_vector_push_back_BasicSubString_char(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        std_vector_push_back_BasicSubString_char(this, item);
        count = end - begin;
    }
}
}   // namespace ns_bnet_impl_FixedVector_push_back_BasicSubString_char

// @f4 0x1426a0a10
namespace ns_bnet_impl_FixedVector_reserve_uchar {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(Bytes* bytes, size_t count);

// Reserves room for count bytes.
inline void Reserve(Bytes* bytes, size_t count)
{
    if (static_cast<size_t>(bytes->end - bytes->first) < count) {
        if (count > static_cast<size_t>(-1)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(bytes, count);
    }
}

// Grows the buffer when count exceeds its capacity (1000 when empty).
void bnet_impl_FixedVector_reserve_uchar(Bytes* bytes, size_t count)
{
    size_t capacity = bytes->first != bytes->last ? bytes->end - bytes->first : 1000;
    if (count > capacity) {
        Reserve(bytes, count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_reserve_uchar

// @f4 0x1426a92f0
namespace ns_bnet_impl_FixedVector_ctor_FixedString_16 {
// src: PC_PDB_2019 0x1426a92f0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_FixedString_16(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_FixedString_16(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_FixedString_16

// @f4 0x1426a9330
namespace ns_bnet_impl_FixedVector_ctor_64_40 {
// src: PC_PDB_2019 0x1426a9330
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_64_40(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_64_40(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_64_40

// @f4 0x1426a9370
namespace ns_bnet_impl_FixedVector_ctor_128_16 {
// src: PC_PDB_2019 0x1426a9370
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_128_16(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_128_16(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_128_16

// @f4 0x1426a93d0
namespace ns_bnet_impl_FixedVector_ctor_MediaImage {
// src: PC_PDB_2019 0x1426a93d0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_MediaImage(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_MediaImage(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_MediaImage

// @f4 0x1426a9410
namespace ns_bnet_impl_FixedVector_ctor_MediaImageFile {
// src: PC_PDB_2019 0x1426a9410
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_MediaImageFile

// @f4 0x1426a9450
namespace ns_bnet_impl_FixedVector_ctor_MediaLink {
// src: PC_PDB_2019 0x1426a9450
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_MediaLink(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_MediaLink(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_MediaLink

// @f4 0x1426a9490
namespace ns_bnet_impl_FixedVector_ctor_VCCS_Price_8_2 {
// src: PC_PDB_2019 0x1426a9490
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_VCCS_Price_8_2(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_VCCS_Price_8_2(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_VCCS_Price_8_2

// @f4 0x1426a94d0
namespace ns_bnet_impl_FixedVector_ctor_UgcReleaseNote {
// src: PC_PDB_2019 0x1426a94d0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_UgcReleaseNote(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_UgcReleaseNote(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_UgcReleaseNote

// @f4 0x1426a9510
namespace ns_bnet_impl_FixedVector_ctor_Platform {
// src: PC_PDB_2019 0x1426a9510
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl(void* apFirst, void* apLast);
};

void bnet_impl_FixedVector_operator_assign_Platform_10(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl::FixedVectorImpl(void* apFirst, void* apLast)
{
	m_p3 = 0;
	bnet_impl_FixedVector_operator_assign_Platform_10(this, apFirst, apLast);
}
}   // namespace ns_bnet_impl_FixedVector_ctor_Platform

// @f4 0x1426aa3c0
namespace ns_bnet_impl_FixedVector_dtor_ElementNode_10 {
struct OwnedBlock
{
    void* data;
    void* end;
    void* unk10;
    void* capacity;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_FixedVector_dtor_ElementNode_10(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_dtor_ElementNode_10
