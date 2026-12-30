// Functions of bsplatform/BSAsyncRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdarg.h>
#include <vector>
#include <stdint.h>
#include <xutility>
#include <cstdarg>
#include <intrin.h>
#include <algorithm>
#include <string.h>
#include <cstring>
#include <atomic>
#include <utility>
#include <memory>
#include <type_traits>
#include <cstdint>
#include <winsock2.h>
#include "Setting.h"
#include "shared/NonscalarPtrIteratorTag.h"
#include "shared/RefCounted.h"

// @f4 0x1425e5d10
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_reserve {
uint64_t std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager();

extern unsigned char str_vector_T_too_long[];

uint64_t std_vector_char_bnet_impl_StdAllocator_char_reserve(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!((value1 - value2) >= arg2)) {
        if (!(arg2 <= 0xffffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(str_vector_T_too_long)));
        }
        return std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager();
    }
    return (value1 - value2);
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_reserve

// @f4 0x1425e5f50  bsplatform/BSAsyncRequest.cpp:55
struct BSUploadRequest;
struct Arg1;

struct BSUploadRequest
{
	void** pVtable;
	char pad08[0x58];
	unsigned __int64 upSource;
	unsigned __int64 uiUploadDataSize;
	unsigned __int64 upChunkBuffer;
	unsigned __int64 uiCurrentChunkSize;
	unsigned __int64 uiTotalChunks;
	unsigned __int64 uiTotalBytesUploaded;
	unsigned __int64 uiTotalChunksUploaded;
};

struct Arg1
{
	char pad00[0x60];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
};

extern void* BSPlatform_BSUploadRequest_vftable[];
void BSPlatform_BSAsyncRequest_ctor();

BSUploadRequest* BSPlatform_BSUploadRequest_ctor_BSAsyncRequest(BSUploadRequest* apThis, Arg1* apArg1)
{
	BSPlatform_BSAsyncRequest_ctor();
	apThis->pVtable = BSPlatform_BSUploadRequest_vftable;
	unsigned __int64 u602 = apArg1->u60;
	apArg1->u60 = 0;
	apThis->upSource = u602;
	apThis->uiUploadDataSize = apArg1->u68;
	unsigned __int64 u702 = apArg1->u70;
	apArg1->u70 = 0;
	apThis->upChunkBuffer = u702;
	apThis->uiCurrentChunkSize = apArg1->u78;
	apThis->uiTotalChunks = apArg1->u80;
	apThis->uiTotalBytesUploaded = apArg1->u88;
	apThis->uiTotalChunksUploaded = apArg1->u90;
	apArg1->u68 = 0;
	apArg1->u78 = 0;
	apArg1->u80 = 0;
	apArg1->u88 = 0;
	apArg1->u90 = 0;
	return apThis;
}

// @f4 0x1425e79f0
namespace ns_std_Adjust_heap_ConfigurationEntry {
typedef bool (*HeapCompare)(void* left, void* right);

// std::_Adjust_heap<bnet::ConfigurationEntry**>  // src: PDB 1.10.155
void std_Adjust_heap_ConfigurationEntry(void** heap, int64_t hole, int64_t count, void** value, HeapCompare compare)
{
    int64_t top = hole;
    int64_t child = hole * 2 + 2;
    int64_t parent;

    while (child < count) {
        if (compare(heap[child], heap[child - 1]))
            child--;
        heap[hole] = heap[child];
        hole = child;
        child = child * 2 + 2;
    }

    if (child == count) {
        heap[hole] = heap[count - 1];
        hole = count - 1;
    }

    parent = (hole - 1) / 2;
    while (top < hole && compare(heap[parent], *value)) {
        heap[hole] = heap[parent];
        hole = parent;
        parent = (parent - 1) / 2;
    }

    heap[hole] = *value;
}
}   // namespace ns_std_Adjust_heap_ConfigurationEntry

// @f4 0x1425e7bb0
namespace ns_std_Insertion_sort1_ConfigurationEntry {
class SortedItem;

// Insertion-sorts [first, last) by less (the standard library's insertion sort for pointer ranges).
void std_Insertion_sort1_ConfigurationEntry(SortedItem** first, SortedItem** last, bool (*less)(SortedItem*, SortedItem*)) {
    if (first != last) {
        for (SortedItem** next = first; ++next != last;) {
            SortedItem** next1 = next;
            SortedItem* value = *next;
            if (less(value, *first)) {
                std::move_backward(first, next, ++next1);
                *first = value;
            } else {
                for (SortedItem** first1 = next1; less(value, *--first1); next1 = first1) {
                    *next1 = *first1;
                }
                *next1 = value;
            }
        }
    }
}
}   // namespace ns_std_Insertion_sort1_ConfigurationEntry

// @f4 0x1425e7cb0
namespace ns_std_Lower_bound_ConfigurationEntry {
struct SortedRecord;
typedef bool (*RecordLess)(const SortedRecord* entry, const SortedRecord* key);

SortedRecord* const* std_Lower_bound_ConfigurationEntry(SortedRecord* const* first, SortedRecord* const* last,
                                   SortedRecord* const& key, RecordLess less)
{
    ptrdiff_t count = last - first;
    while (count > 0)
    {
        const ptrdiff_t half = count / 2;
        SortedRecord* const* middle = first + half;
        if (less(*middle, key))
        {
            first = middle + 1;
            count -= half + 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}
}   // namespace ns_std_Lower_bound_ConfigurationEntry

// @f4 0x1425e7d40
namespace ns_std_Make_heap_ConfigurationEntry {
// Configuration entry managed by the Bethesda.net configuration heap.
struct ConfigurationEntry;

typedef bool (*PredFn)(ConfigurationEntry*, ConfigurationEntry*);

// Move the hole at _Hole toward _Bottom, then push _Val into it.
static void adjustHeap(ConfigurationEntry** first, __int64 hole, __int64 bottom,
                       ConfigurationEntry* val, PredFn pred)
{
    __int64 top = hole;
    __int64 idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2)
    {
        if (pred(first[idx], first[idx - 1]))
            --idx;
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == bottom)
    {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    for (__int64 parent = (hole - 1) / 2; top < hole; parent = (parent - 1) / 2)
    {
        if (!pred(first[parent], val))
            break;
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = val;
}

// Rearrange the range [first, last) into a heap using the supplied predicate.
// src: PDB 1.10.155 (std::_Make_heap<ConfigurationEntry**, __int64, ...>)
void MakeConfigurationHeap(ConfigurationEntry** first, ConfigurationEntry** last,
                   bool (*pred)(ConfigurationEntry*, ConfigurationEntry*),
                   __int64* formalDiff, ConfigurationEntry** formalVal)
{
    __int64 bottom = last - first;
    for (__int64 hole = bottom / 2; hole > 0; )
    {
        --hole;
        ConfigurationEntry* val = first[hole];
        adjustHeap(first, hole, bottom, val, pred);
    }
}
}   // namespace ns_std_Make_heap_ConfigurationEntry

// @f4 0x1425e7e60
namespace ns_std_Med3_ConfigurationEntry {
struct Item;

typedef bool (*Less)(Item* left, Item* right);

inline void Swap(Item*& left, Item*& right)
{
    Item* temp = left;
    left = right;
    right = temp;
}

// Sorts three items in place with the given ordering.
void std_Med3_ConfigurationEntry(Item** first, Item** second, Item** third, Less less)
{
    if (less(*second, *first))
    {
        Swap(*second, *first);
    }
    if (less(*third, *second))
    {
        Swap(*third, *second);
        if (less(*second, *first))
        {
            Swap(*second, *first);
        }
    }
}
}   // namespace ns_std_Med3_ConfigurationEntry

// @f4 0x1425e7ee0
namespace ns_std_Median_ConfigurationEntry {
typedef void* Predicate;
struct Entry;
typedef Entry* EP;
void std_Med3_ConfigurationEntry(EP*, EP*, EP*, Predicate);
void std_Median_ConfigurationEntry(EP* first, EP* middle, EP* last, Predicate pred) {
    if (40 < last-first) {
        ptrdiff_t step=(last-first+1)/8;
        std_Med3_ConfigurationEntry(first,first+step,first+2*step,pred);
        std_Med3_ConfigurationEntry(middle-step,middle,middle+step,pred);
        std_Med3_ConfigurationEntry(last-2*step,last-step,last,pred);
        std_Med3_ConfigurationEntry(first+step,middle,last-step,pred);
    } else std_Med3_ConfigurationEntry(first,middle,last,pred);
}
}   // namespace ns_std_Median_ConfigurationEntry

// @f4 0x1425e7fd0
// Copies [first, last) of 8-byte elements so the range ends at dest (overlap-safe); returns the new start.
uint64_t* std_Move_backward_bnet_ConfigurationEntry_bnet_ConfigurationEntry(uint64_t* first, uint64_t* last, uint64_t* dest)
{
    ptrdiff_t count = last - first;
    memmove(dest - count, first, count * sizeof(*first));
    return dest - count;
}

// @f4 0x1425e8000
uint64_t* std_Move_backward_bnet_ConfigurationEntry_bnet_ConfigurationEntry_Scalar_ptr_iterator_tag(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    uint64_t* target = destination - count;
    memmove(target, sourceBegin, count * sizeof(uint64_t));
    return target;
}

// @f4 0x1425e8060
namespace ns_std_Pop_heap_0_ConfigurationEntry {
typedef bool (*SiftCompare)(void* lhs, void* rhs);

void std_Pop_heap_0_ConfigurationEntry(void** first, void** last, SiftCompare compare)
{
    void* pivot = last[-1];
    int64_t count = (int64_t)((char*)last - (char*)first - 8) >> 3;
    int64_t child = 2;
    int64_t hole = 0;

    last[-1] = first[0];

    while (child < count)
    {
        if (compare(first[child], first[child - 1]))
            --child;
        first[hole] = first[child];
        hole = child;
        child = child * 2 + 2;
    }

    if (child == count)
    {
        first[hole] = first[count - 1];
        hole = count - 1;
    }

    int64_t parent = (hole - 1) / 2;
    while (hole > 0 && compare(first[parent], pivot))
    {
        first[hole] = first[parent];
        hole = parent;
        parent = (parent - 1) / 2;
    }

    first[hole] = pivot;
}
}   // namespace ns_std_Pop_heap_0_ConfigurationEntry

// @f4 0x1425e8160
namespace ns_std_Push_heap_ConfigurationEntry {
struct HeapItem;

typedef bool (*HeapItemLess)(HeapItem* left, HeapItem* right);

// Heap push step (std::_Push_heap): moves the hole up past parents that order before value, then fills it.
void std_Push_heap_ConfigurationEntry(HeapItem** first, ptrdiff_t hole, ptrdiff_t top, HeapItem*& value, HeapItemLess less)
{
    for (ptrdiff_t index = (hole - 1) / 2; top < hole && less(first[index], value); index = (hole - 1) / 2)
    {
        first[hole] = first[index];
        hole = index;
    }
    first[hole] = value;
}
}   // namespace ns_std_Push_heap_ConfigurationEntry

// @f4 0x1425e8210
namespace ns_std_Sort_ConfigurationEntry {
struct ConfigurationEntry;

typedef bool (*ConfigurationLess)(ConfigurationEntry*, ConfigurationEntry*);

std::pair<ConfigurationEntry**, ConfigurationEntry**> std_Unguarded_partition_ConfigurationEntry(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess);
void std_Insertion_sort1_ConfigurationEntry(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess, ConfigurationEntry** ppValue);
void std_Sort_heap_ConfigurationEntry(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess);
void MakeConfigurationHeap(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess, __int64* piDiff, ConfigurationEntry** ppValue);

void std_Sort_ConfigurationEntry(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, __int64 iIdeal, ConfigurationLess pfnLess)
{
    __int64 iCount;
    for (; 32 < (iCount = ppLast - ppFirst) && 0 < iIdeal;) {
        std::pair<ConfigurationEntry**, ConfigurationEntry**> kMid = std_Unguarded_partition_ConfigurationEntry(ppFirst, ppLast, pfnLess);
        iIdeal /= 2;
        iIdeal += iIdeal / 2;
        if (kMid.first - ppFirst < ppLast - kMid.second) {
            std_Sort_ConfigurationEntry(ppFirst, kMid.first, iIdeal, pfnLess);
            ppFirst = kMid.second;
        } else {
            std_Sort_ConfigurationEntry(kMid.second, ppLast, iIdeal, pfnLess);
            ppLast = kMid.first;
        }
    }
    if (32 < iCount) {
        if (1 < ppLast - ppFirst)
            MakeConfigurationHeap(ppFirst, ppLast, pfnLess, 0, 0);
        std_Sort_heap_ConfigurationEntry(ppFirst, ppLast, pfnLess);
    } else if (1 < iCount) {
        std_Insertion_sort1_ConfigurationEntry(ppFirst, ppLast, pfnLess, 0);
    }
}
}   // namespace ns_std_Sort_ConfigurationEntry

// @f4 0x1425e8350
namespace ns_std_Sort_heap_ConfigurationEntry {
struct SortItem;

typedef bool (*ItemLess)(SortItem* left, SortItem* right);

void std_Pop_heap_0_ConfigurationEntry(SortItem** first, SortItem** last, ItemLess less, SortItem** valueType);

// std::_Sort_heap: repeatedly pops the largest item to the end of the shrinking heap.
void std_Sort_heap_ConfigurationEntry(SortItem** first, SortItem** last, ItemLess less)
{
    for (; 1 < last - first; --last)
        std_Pop_heap_0_ConfigurationEntry(first, last, less, 0);
}
}   // namespace ns_std_Sort_heap_ConfigurationEntry

// @f4 0x1425e83c0
namespace ns_std_vector_Umove_bnet_ConfigurationEntry {
struct WrappedAllocator {};

void* std_Uninit_move_bnet_ConfigurationEntry(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move_bnet_ConfigurationEntry(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_vector_Umove_bnet_ConfigurationEntry

// @f4 0x1425e8400
namespace ns_std_Unguarded_partition_ConfigurationEntry {
struct ConfigurationEntry;

typedef bool (*ConfigurationLess)(ConfigurationEntry*, ConfigurationEntry*);

void std_Median_ConfigurationEntry(ConfigurationEntry** ppFirst, ConfigurationEntry** ppMid, ConfigurationEntry** ppLast, ConfigurationLess pfnLess);

std::pair<ConfigurationEntry**, ConfigurationEntry**> std_Unguarded_partition_ConfigurationEntry(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess)
{
    ConfigurationEntry** ppMid = ppFirst + (ppLast - ppFirst) / 2;
    std_Median_ConfigurationEntry(ppFirst, ppMid, ppLast - 1, pfnLess);
    ConfigurationEntry** ppPfirst = ppMid;
    ConfigurationEntry** ppPlast = ppPfirst + 1;
    while (ppFirst < ppPfirst && !pfnLess(*(ppPfirst - 1), *ppPfirst) && !pfnLess(*ppPfirst, *(ppPfirst - 1)))
        --ppPfirst;
    while (ppPlast < ppLast && !pfnLess(*ppPlast, *ppPfirst) && !pfnLess(*ppPfirst, *ppPlast))
        ++ppPlast;
    ConfigurationEntry** ppGfirst = ppPlast;
    ConfigurationEntry** ppGlast = ppPfirst;
    for (;;) {
        for (; ppGfirst < ppLast; ++ppGfirst) {
            if (pfnLess(*ppPfirst, *ppGfirst))
                ;
            else if (pfnLess(*ppGfirst, *ppPfirst))
                break;
            else
                std::iter_swap(ppPlast++, ppGfirst);
        }
        for (; ppFirst < ppGlast; --ppGlast) {
            if (pfnLess(*(ppGlast - 1), *ppPfirst))
                ;
            else if (pfnLess(*ppPfirst, *(ppGlast - 1)))
                break;
            else
                std::iter_swap(--ppPfirst, ppGlast - 1);
        }
        if (ppGlast == ppFirst && ppGfirst == ppLast)
            return std::pair<ConfigurationEntry**, ConfigurationEntry**>(ppPfirst, ppPlast);
        if (ppGlast == ppFirst) {
            if (ppPlast != ppGfirst)
                std::iter_swap(ppPfirst, ppPlast);
            ++ppPlast;
            std::iter_swap(ppPfirst++, ppGfirst++);
        } else if (ppGfirst == ppLast) {
            if (--ppGlast != --ppPfirst)
                std::iter_swap(ppGlast, ppPfirst);
            std::iter_swap(ppPfirst, --ppPlast);
        } else {
            std::iter_swap(ppGfirst++, --ppGlast);
        }
    }
}
}   // namespace ns_std_Unguarded_partition_ConfigurationEntry

// @f4 0x1425e85f0
namespace ns_std_Uninit_move_ConfigurationEntry_Nonscalar_ptr_iterator_tag {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_bnet_ConfigurationEntry(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace ns_std_Uninit_move_ConfigurationEntry_Nonscalar_ptr_iterator_tag

// @f4 0x1425e8630
namespace ns_std_Uninit_move_ConfigurationEntry_Scalar_ptr_iterator_tag {
void* std_Uninit_move_bnet_ConfigurationEntry(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_bnet_ConfigurationEntry(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_ConfigurationEntry_Scalar_ptr_iterator_tag

// @f4 0x1425e8650
namespace ns_std_Uninitialized_move_bnet_ConfigurationEntry {
void* std_Uninit_move_bnet_ConfigurationEntry(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_bnet_ConfigurationEntry(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninitialized_move_bnet_ConfigurationEntry

// @f4 0x1425e8800
namespace ns_std_lower_bound_ConfigurationEntry {
void std_Lower_bound_ConfigurationEntry(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void std_lower_bound_ConfigurationEntry(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	std_Lower_bound_ConfigurationEntry(auiArg0, auiArg1, auiArg2, auiArg3, 0);
}
}   // namespace ns_std_lower_bound_ConfigurationEntry

// @f4 0x1425e8820
void std_Make_heap_ConfigurationEntry(void* first, void* last, void* extra, uint64_t flags, uint64_t options);

void std_make_heap(uint8_t* first, uint8_t* last, void* extra)
{
    int64_t count = (last - first) & ~7;
    if (count > 8)
        std_Make_heap_ConfigurationEntry(first, last, extra, 0, 0);
}

// @f4 0x1425e9560
namespace ns_std_vector_dtor_OneToManyObserver {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_OneToManyObserver(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_OneToManyObserver

// @f4 0x1425e9590
namespace ns_std_vector_dtor_bnet_ConfigurationEntry {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_bnet_ConfigurationEntry(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_bnet_ConfigurationEntry

// @f4 0x1425eb100
namespace ns_std_vector_Reallocate_bnet_ConfigurationEntry {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t byteCount); // allocation hook
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)bnet_impl_Memory_s_allocator(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { bnet_impl_detail_ToValue_ctor_helper_address(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** std_Uninit_move_bnet_ConfigurationEntry(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate_bnet_ConfigurationEntry(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate_bnet_ConfigurationEntry(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_bnet_ConfigurationEntry(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace ns_std_vector_Reallocate_bnet_ConfigurationEntry

// @f4 0x1425eb190
namespace ns_std_vector_Reserve_bnet_ConfigurationEntry {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate_bnet_ConfigurationEntry(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Reserve_ConfigurationEntry(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        std_vector_Reallocate_bnet_ConfigurationEntry(vec, cap);
    }
}
}   // namespace ns_std_vector_Reserve_bnet_ConfigurationEntry

// @f4 0x1425eb220
namespace ns_std_vector_Tidy_OneToManyObserver {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_OneToManyObserver(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_OneToManyObserver

// @f4 0x1425eb250
namespace ns_std_vector_Tidy_bnet_ConfigurationEntry {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_bnet_ConfigurationEntry(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_bnet_ConfigurationEntry

// @f4 0x1425eb290
// std_vector_Xlen_bnet_ConfigurationEntry: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_bnet_ConfigurationEntry()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1425eb640
namespace ns_std_vector_push_back_bnet_ConfigurationEntry {
struct ListedItem;

// std::vector<ListedItem*>; the member below is its push_back (VS2012 <vector>).
struct ItemPointerVector : std::vector<ListedItem*>
{
    void std_vector_push_back_bnet_ConfigurationEntry(ListedItem* const& value);
};

void std_vector_Reserve_ConfigurationEntry(ItemPointerVector* vector, size_t count);

// push_back(value): handles value aliasing an element by re-reading it after the storage may have moved.
void ItemPointerVector::std_vector_push_back_bnet_ConfigurationEntry(ListedItem* const& value)
{
    if (_Inside(&value))
    {
        size_type index = &value - this->_Myfirst;
        if (this->_Mylast == this->_Myend)
            std_vector_Reserve_ConfigurationEntry(this, 1);
        this->_Getal().construct(this->_Mylast, this->_Myfirst[index]);
        ++this->_Mylast;
    }
    else
    {
        if (this->_Mylast == this->_Myend)
            std_vector_Reserve_ConfigurationEntry(this, 1);
        this->_Getal().construct(this->_Mylast, value);
        ++this->_Mylast;
    }
}
}   // namespace ns_std_vector_push_back_bnet_ConfigurationEntry

// @f4 0x1425eb6d0
namespace ns_std_vector_push_back_bnet_ConfigurationEntry_2 {
struct Item;

// A vector of pointers laid out as the standard library's (first, last, end).
struct Vector
{
    void std_vector_push_back_bnet_ConfigurationEntry_2(Item* const& value);
    void std_vector_Reserve_ConfigurationEntry(uint64_t count); // reserves room for count more items

    Item** first; // 0x00
    Item** last;  // 0x08
    Item** end;   // 0x10
};

// push_back: the value may live inside the vector itself, so it is copied by index after growing.
void Vector::std_vector_push_back_bnet_ConfigurationEntry_2(Item* const& value)
{
    if (&value < last && first <= &value)
    {
        uint64_t index = &value - first;
        if (last == end)
        {
            std_vector_Reserve_ConfigurationEntry(1);
        }
        if (last)
        {
            new (last) Item*(first[index]);
        }
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_Reserve_ConfigurationEntry(1);
        }
        if (last)
        {
            new (last) Item*(value);
        }
        ++last;
    }
}
}   // namespace ns_std_vector_push_back_bnet_ConfigurationEntry_2

// @f4 0x1425eb760
namespace ns_std_vector_reserve_bnet_ConfigurationEntry {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate_bnet_ConfigurationEntry(Vector* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve_bnet_ConfigurationEntry(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_bnet_ConfigurationEntry(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_bnet_ConfigurationEntry

// @f4 0x1425eb900
namespace ns_std_vector_Insert_UniquePtr {
struct JobOwner
{
	void* m_object;
	void (*m_deleter)(void*);
};
struct NonscalarPtrTag
{
};
struct JobOwnerAlloc
{
};
struct JobOwnerIter
{
	JobOwner* ptr;
};
struct JobOwnerVector
{
	JobOwner* first;
	JobOwner* last;
	JobOwner* end;
};

inline NonscalarPtrTag PtrCat(JobOwner*&, JobOwner*&)
{
	NonscalarPtrTag cat;
	return cat;
}
inline JobOwner* ValType(JobOwner*)
{
	return 0;
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

JobOwner* std_Uninit_move_Job(JobOwner* first, JobOwner* last, JobOwner* dest, JobOwnerAlloc& al, JobOwner* valType, NonscalarPtrTag tag);
JobOwner* std_Uninit_copy_UniquePtr(JobOwnerIter first, JobOwnerIter last, JobOwner* dest, JobOwnerAlloc& al, NonscalarPtrTag tag);
void std_Rotate_bnet_UniquePtr_bnet_Job_int64_bnet_UniquePtr_bnet_Job(JobOwner* first, JobOwner* mid, JobOwner* last, long long* dist, JobOwner* valType);

struct CallbackEntry;
void ClearCallbackRange(void* owner, CallbackEntry* first, CallbackEntry* last);

inline void Rotate(JobOwner* first, JobOwner* mid, JobOwner* last)
{
	if (first != mid && mid != last)
		std_Rotate_bnet_UniquePtr_bnet_Job_int64_bnet_UniquePtr_bnet_Job(first, mid, last, 0, 0);
}

inline size_t GrowTo(const JobOwnerVector* self, size_t count)
{
	size_t capacity = self->end - self->first;
	capacity = 0xfffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
	if (capacity < count)
		capacity = count;
	return capacity;
}

void std_vector_Insert_UniquePtr(JobOwnerVector* self, JobOwnerIter where, JobOwnerIter first, JobOwnerIter last)
{
	size_t count = last.ptr - first.ptr;
	if (count == 0)
		;
	else if ((size_t)(self->end - self->last) < count)
	{
		if (0xfffffffffffffffull - (size_t)(self->last - self->first) < count)
			std::_Xlength_error("vector<T> too long");
		size_t capacity = GrowTo(self, (size_t)(self->last - self->first) + count);
		JobOwner* newvec = (JobOwner*)bnet_impl_Memory_s_allocator(capacity * sizeof(JobOwner));
		JobOwner* ptr = newvec;
		JobOwner* oldFirst = self->first;
		JobOwnerAlloc al;
		try
		{
			ptr = std_Uninit_move_Job(oldFirst, where.ptr, newvec, al, ValType(oldFirst), PtrCat(oldFirst, newvec));
			ptr = std_Uninit_copy_UniquePtr(first, last, ptr, al, PtrCat(first.ptr, ptr));
			std_Uninit_move_Job(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
		}
		catch (...)
		{
			ClearCallbackRange(self, (CallbackEntry*)newvec, (CallbackEntry*)ptr);
			bnet_impl_detail_ToValue_ctor_helper_address(newvec);
			throw;
		}
		count += self->last - self->first;
		if (self->first != 0)
		{
			ClearCallbackRange(self, (CallbackEntry*)self->first, (CallbackEntry*)self->last);
			bnet_impl_detail_ToValue_ctor_helper_address(self->first);
		}
		self->end = newvec + capacity;
		self->last = newvec + count;
		self->first = newvec;
	}
	else
	{
		JobOwnerAlloc al;
		std_Uninit_copy_UniquePtr(first, last, self->last, al, PtrCat(first.ptr, self->last));
		Rotate(where.ptr, self->last, self->last + count);
		self->last += count;
	}
}
}   // namespace ns_std_vector_Insert_UniquePtr

// @f4 0x1425ebb40
namespace ns_std_Move_bnet_UniquePtr_bnet_Job_bnet_UniquePtr_bnet_Job {
struct Element {
    void* ptr;
    void (*deleter)(void*);
};

extern "C" Element* std_Move_bnet_UniquePtr_bnet_Job_bnet_UniquePtr_bnet_Job(Element* first, Element* last, Element* dest)
{
    if (first != last) {
        do {
            void (*tmpDeleter)(void*) = dest->deleter;
            dest->deleter = first->deleter;
            first->deleter = tmpDeleter;

            void* tmpPtr = dest->ptr;
            dest->ptr = first->ptr;
            first->ptr = tmpPtr;

            void (*deleter)(void*) = first->deleter;
            if (deleter != nullptr) {
                deleter(first->ptr);
            }
            first->ptr = nullptr;

            first += 1;
            dest += 1;
        } while (first != last);
    }

    return dest;
}
}   // namespace ns_std_Move_bnet_UniquePtr_bnet_Job_bnet_UniquePtr_bnet_Job

// @f4 0x1425ebbd0
namespace ns_std_Rotate_bnet_UniquePtr_bnet_Job {
void std_Rotate_bnet_UniquePtr_bnet_Job_int64_bnet_UniquePtr_bnet_Job(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_UniquePtr_bnet_Job(void* apA, void* apB, void* apC)
{
	std_Rotate_bnet_UniquePtr_bnet_Job_int64_bnet_UniquePtr_bnet_Job(apA, apB, apC, 0, 0);
}
}   // namespace ns_std_Rotate_bnet_UniquePtr_bnet_Job

// @f4 0x1425ebbf0
namespace ns_std_Rotate_bnet_UniquePtr_bnet_Job_int64_bnet_UniquePtr_bnet_Job {
struct UniquePtr {
    uint8_t data[0x10];
};

extern void std_swap_bnet_UniquePtr_bnet_Job(UniquePtr* a, UniquePtr* b);

void std_Rotate_bnet_UniquePtr_bnet_Job_int64_bnet_UniquePtr_bnet_Job(UniquePtr* _First, UniquePtr* _Mid, UniquePtr* _Last, int64_t* pDiff, UniquePtr* pTy)
{
    int64_t _Shift = _Mid - _First;
    int64_t _Count = _Last - _First;

    for (int64_t _Factor = _Shift; _Factor != 0; )
    {
        int64_t _Tmp = _Count % _Factor;
        _Count = _Factor;
        _Factor = _Tmp;
    }

    if (_Count < _Last - _First && 0 < _Count)
    {
        for (; 0 < _Count; --_Count)
        {
            UniquePtr* _Hole = _First + _Count;
            UniquePtr* _Next = _Hole;
            UniquePtr* _Next1 = _Next + _Shift == _Last ? _First : _Next + _Shift;
            for (; ; )
            {
                std_swap_bnet_UniquePtr_bnet_Job(_Next, _Next1);
                _Next = _Next1;
                if (_Shift < _Last - _Next1)
                    _Next1 += _Shift;
                else
                    _Next1 = _First + (_Shift - (_Last - _Next1));
                if (_Next1 == _Hole)
                    break;
            }
        }
    }
}
}   // namespace ns_std_Rotate_bnet_UniquePtr_bnet_Job_int64_bnet_UniquePtr_bnet_Job

// @f4 0x1425ebcd0
namespace ns_std_vector_Ucopy_UniquePtr {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_UniquePtr(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_UniquePtr(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectorebcd0
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_UniquePtr(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectorebcd0::std_vector_Ucopy_UniquePtr(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_UniquePtr

// @f4 0x1425ebd10
namespace ns_std_vector_Umove_Job {
struct Tag
{
};
void std_Uninit_move_Job(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_Job(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_Job(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_Job

// @f4 0x1425ebd60
namespace ns_std_Uninit_copy_UniquePtr {
struct OwnedHandle
{
    void* pointer;
    void (*destroy)(void*);
    OwnedHandle(OwnedHandle&& other) : pointer(other.pointer), destroy(other.destroy)
    {
        other.pointer = 0;
        other.destroy = 0;
    }
    ~OwnedHandle()
    {
        if (destroy)
            destroy(pointer);
        pointer = 0;
    }
};

struct MoveIterator
{
    OwnedHandle* m_current;
    OwnedHandle& operator*() const { return *m_current; }
    MoveIterator& operator++() { ++m_current; return *this; }
    bool operator!=(const MoveIterator& a_other) const { return m_current != a_other.m_current; }
};

OwnedHandle* std_Uninit_copy_UniquePtr(MoveIterator first, MoveIterator last, OwnedHandle* output, void* a_alloc)
{
    OwnedHandle* next = output;
    try {
        for (; first != last; ++output, ++first)
            new (output) OwnedHandle(static_cast<OwnedHandle&&>(*first));
    } catch (...) {
        for (; next != output; ++next) {
            if (next)
                next->~OwnedHandle();
        }
        throw;
    }
    return output;
}
}   // namespace ns_std_Uninit_copy_UniquePtr

// @f4 0x1425ebde0
namespace ns_std_Uninit_def_fill_n_UniquePtr {
struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);

    UniquePtr() : ptr(0), deleter(0) {}
    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
};

void std_Uninit_def_fill_n_UniquePtr(UniquePtr* apItems, size_t auiCount) {
    UniquePtr* pFirst = apItems;
    try {
        for (; auiCount; --auiCount) {
            ::new (apItems) UniquePtr();
            ++apItems;
        }
    } catch (...) {
        for (; pFirst != apItems; ++pFirst) {
            if (pFirst) {
                pFirst->~UniquePtr();
            }
        }
        throw;
    }
}
}   // namespace ns_std_Uninit_def_fill_n_UniquePtr

// @f4 0x1425ebe20
namespace ns_std_Uninit_move_Job {
// 16-byte element moved as a pair of pointers; the second member is a
// release callback invoked with the first when an element is destroyed.
// src: PDB 1.10.155 (std::_Uninit_move<bnet::UniquePtr<bnet::BaseCallback>*...>)
struct MoveElement {
    void* value;
    void (*release)(void*);
};

// std::_Uninit_move over bnet::UniquePtr<bnet::BaseCallback>
// src: PDB 1.10.155
MoveElement* std_Uninit_move_Job(MoveElement* first, MoveElement* last, MoveElement* dest)
{
    MoveElement* constructed = dest;
    try {
        while (first != last) {
            if (dest != nullptr) {
                dest->value = first->value;
                dest->release = first->release;
                first->value = nullptr;
                first->release = nullptr;
            }
            ++dest;
            ++first;
        }
    } catch (...) {
        for (MoveElement* item = constructed; item != dest; ++item) {
            if (item != nullptr) {
                if (item->release != nullptr)
                    item->release(item->value);
                item->value = nullptr;
            }
        }
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_Job

// @f4 0x1425ebe80
namespace ns_std_Uninitialized_copy_UniquePtr {
struct Tag
{
};
void std_Uninit_copy_UniquePtr(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_UniquePtr(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_UniquePtr(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_UniquePtr

// @f4 0x1425ebea0
namespace ns_std_Uninitialized_default_fill_n_UniquePtr {
struct Tag
{
};
void std_Uninit_def_fill_n_UniquePtr(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_UniquePtr(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n_UniquePtr(apA, apB, apC, 0, kTag);
}
}   // namespace ns_std_Uninitialized_default_fill_n_UniquePtr

// @f4 0x1425ebec0
namespace ns_std_Uninitialized_move_Job {
// std_Uninitialized_move_Job: passes its four arguments on to std_Uninit_move_Job with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_Job(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_Job(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_Job(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_Job

// @f4 0x1425ebf10
namespace ns_std_vector_assign_UniquePtr {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag
{
};

// An element of the array (only its address is used here).
struct Element
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator
{
	const Element* m_ptr;
};

inline ForwardIteratorTag IteratorCategory(const ElementIterator&)
{
	ForwardIteratorTag category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector
{
	Element* m_begin;
	Element* m_last;
	Element* m_end;

	void std_vector_clear_UniquePtr();
	void std_vector_Insert_UniquePtr(Element* a_where, ElementIterator a_first, ElementIterator a_last, ForwardIteratorTag a_category);
	void Insert(Element* a_where, ElementIterator a_first, ElementIterator a_last)
	{
		std_vector_Insert_UniquePtr(a_where, a_first, a_last, IteratorCategory(a_first));
	}
	void std_vector_assign_UniquePtr(ElementIterator a_first, ElementIterator a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector::std_vector_assign_UniquePtr(ElementIterator a_first, ElementIterator a_last)
{
	std_vector_clear_UniquePtr();
	Insert(m_begin, a_first, a_last);
}
}   // namespace ns_std_vector_assign_UniquePtr

// @f4 0x1425ebfd0
namespace ns_std_vector_insert_UniquePtr {
struct JobOwner
{
	void* m_object;
	void (*m_deleter)(void*);
};

struct InsertTag
{
};

struct JobIterator
{
	JobOwner* m_ptr;
	JobIterator(JobOwner* a_ptr) : m_ptr(a_ptr) {}
};

struct MoveIterator
{
	JobOwner* m_current;
};

struct JobVector
{
	JobOwner* m_first;
	JobOwner* m_last;
	JobOwner* m_end;

	void std_vector_Insert_UniquePtr(JobIterator a_where, MoveIterator a_first, MoveIterator a_last, InsertTag a_tag);
	JobIterator std_vector_insert_UniquePtr(JobIterator a_where, MoveIterator a_first, MoveIterator a_last);
};

JobIterator JobVector::std_vector_insert_UniquePtr(JobIterator a_where, MoveIterator a_first, MoveIterator a_last)
{
	unsigned long long offset = a_where.m_ptr - m_first;
	InsertTag tag;
	std_vector_Insert_UniquePtr(a_where, a_first, a_last, tag);
	return JobIterator(m_first + offset);
}
}   // namespace ns_std_vector_insert_UniquePtr

// @f4 0x1425ec080
namespace ns_std_rotate_bnet_UniquePtr_bnet_Job {
// src: reasoned (16-byte element)
struct Element16
{
    uint64_t a;
    uint64_t b;
};

void std_Rotate_bnet_UniquePtr_bnet_Job_int64_bnet_UniquePtr_bnet_Job(Element16* first, Element16* mid, Element16* last, void* unused1, void* unused2);

// std::rotate-style: rotates [first, last) so mid comes first; returns where the old first element now lives.
Element16* std_rotate_bnet_UniquePtr_bnet_Job(Element16* first, Element16* mid, Element16* last)
{
    if (first != mid && mid != last)
    {
        std_Rotate_bnet_UniquePtr_bnet_Job_int64_bnet_UniquePtr_bnet_Job(first, mid, last, NULL, NULL);
    }
    return first + (last - mid);
}
}   // namespace ns_std_rotate_bnet_UniquePtr_bnet_Job

// @f4 0x1425ec0d0
namespace ns_std_swap_bnet_UniquePtr_bnet_Job {
struct UniquePtr {
    void* ptr;
    void (*del)(void*);

    void reset() { if (del) del(ptr); }
    ~UniquePtr() { reset(); }
    UniquePtr(UniquePtr&& rhs) : ptr(rhs.ptr), del(rhs.del) { rhs.ptr = 0; rhs.del = 0; }
    void Swap(UniquePtr& rhs) {

        void (*td)(void*) = del; del = rhs.del; rhs.del = td;
        void* tp = ptr; ptr = rhs.ptr; rhs.ptr = tp;
        rhs.reset();
    }
    UniquePtr& operator=(UniquePtr&& rhs) {

        void (*td)(void*) = del; del = rhs.del; rhs.del = td;
        ptr = rhs.ptr; rhs.ptr = 0;
        rhs.reset();
        return *this;
    }
};

void std_swap_bnet_UniquePtr_bnet_Job(UniquePtr& x, UniquePtr& y) {
    UniquePtr tmp((UniquePtr&&)x);
    x.Swap(y);
    y = (UniquePtr&&)tmp;
}
}   // namespace ns_std_swap_bnet_UniquePtr_bnet_Job

// @f4 0x1425ec570
namespace ns_std_vector_operator_assign_UniquePtr {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy_Job(Value* object);

Value* std_vector_operator_assign_UniquePtr(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy_Job(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace ns_std_vector_operator_assign_UniquePtr

// @f4 0x1425ece70
namespace ns_std_vector_Reallocate_Job {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);


struct OwnedResource {
    void* object;
    void (*destroy)(void*);
    ~OwnedResource() {
        if (destroy) destroy(object);
        object = nullptr;
    }
};
typedef OwnedResource Element;
static_assert(sizeof(Element) == 16, "resource stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_Job(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_Job(begin, end, out, alloc, nullptr, tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_Job(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_Job(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_Job

// @f4 0x1425ecf50
namespace ns_std_vector_Reserve_Job {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x10];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_Job(Vector* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xFFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x10-byte elements (reallocation by std_vector_Reallocate_Job).
void std_vector_Reserve_Job(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_Job(vector, GrowTo(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_Job

// @f4 0x1425ecfe0
namespace ns_std_vector_Unused_capacity {
// A 16-byte element.
struct Element16
{
	void* unk00;
	void* unk08;
};

// An object holding a range of 16-byte elements as begin (+8) and end (+0x10) pointers.
struct ElementRange
{
	void* unk00;
	Element16* m_begin;  // 08
	Element16* m_end;    // 10

	__int64 std_vector_Unused_capacity() const;
};

// Returns the number of elements in the range.
__int64 ElementRange::std_vector_Unused_capacity() const
{
	return m_end - m_begin;
}
}   // namespace ns_std_vector_Unused_capacity

// @f4 0x1425ecff0
// std_vector_Xlen_Job: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_Job()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1425ed130
namespace ns_std_vector_clear_UniquePtr {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void std_vector_clear_UniquePtr(Object* apArg1)
{
    Object2* end = (Object2*)apArg1->m8;
    Object2* cur = (Object2*)apArg1->m0;
    if (cur != end)
    {
        do
        {
            if (cur != 0)
            {
                if (cur->m8 != 0)
                {
                    ((void* (*)(void*))cur->m8)(cur->m0);
                }
                cur->m0 = 0;
            }
            ++cur;
        } while (cur != end);
    }
    apArg1->m8 = apArg1->m0;
}
}   // namespace ns_std_vector_clear_UniquePtr

// @f4 0x1425ed250
namespace ns_std_vector_erase_Job {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator std_vector_erase_Job(Iterator from, Iterator to);
};

Entry* std_Move_bnet_UniquePtr_bnet_Job_bnet_UniquePtr_bnet_Job(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void std_vector_Destroy_Job(EntryArray* array, Entry* from, Entry* to);
void std_vector_clear_UniquePtr(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_erase_Job(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        std_vector_clear_UniquePtr(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = std_Move_bnet_UniquePtr_bnet_Job_bnet_UniquePtr_bnet_Job(to.position, last, from.position, from);
        std_vector_Destroy_Job(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace ns_std_vector_erase_Job

// @f4 0x1425ed3c0
namespace ns_std_vector_push_back_Job {
extern "C" void std_vector_Reserve_Job(void* self, int32_t flag);

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_push_back_Job(Container* self, uint64_t param)
{
    uint64_t end = self->unk08;
    uint64_t ptr;

    if (param < end && self->unk00 <= param) {
        ptr = param - self->unk00;
        if (end == self->unk10) {
            std_vector_Reserve_Job(self, 1);
        }
        ptr = (ptr & 0xFFFFFFFFFFFFFFF0ULL) + self->unk00;
    } else {
        if (end == self->unk10) {
            std_vector_Reserve_Job(self, 1);
        }
        ptr = param;
    }

    uint64_t dst = self->unk08;
    if (dst != 0) {
        *(uint64_t*)dst = *(uint64_t*)ptr;
        *(uint64_t*)(dst + 8) = *(uint64_t*)(ptr + 8);
        *(uint64_t*)ptr = 0;
        *(uint64_t*)(ptr + 8) = 0;
    }
    self->unk08 += 0x10;
}
}   // namespace ns_std_vector_push_back_Job

// @f4 0x1425ed4b0
namespace ns_std_vector_reserve_UniquePtr {
uint64_t std_vector_Reallocate_Job();

extern unsigned char str_vector_T_too_long[];

uint64_t std_vector_reserve_UniquePtr(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 4)) >= arg2)) {
        if (!(arg2 <= 0xfffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(str_vector_T_too_long)));
        }
        return std_vector_Reallocate_Job();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 4));
}
}   // namespace ns_std_vector_reserve_UniquePtr

// @f4 0x1425ed610
namespace ns_std_vector_resize_UniquePtr {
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

    void construct(T* ptr, const T& value) { ::new (ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

// src: PDB 1.10.155
class Job;

template <class T>
class UniquePtr
{
    void* unk00;
    void* unk08;
};

typedef UniquePtr<Job> UniquePtrJob;
}

typedef std::vector<bnet::UniquePtrJob, bnet::_impl::StdAllocator<bnet::UniquePtrJob> > JobVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::UniquePtrJob> > JobAlloc;

bnet::UniquePtrJob* std_Move_bnet_UniquePtr_bnet_Job_bnet_UniquePtr_bnet_Job(bnet::UniquePtrJob* first, bnet::UniquePtrJob* last, bnet::UniquePtrJob* dest,
                                   std::_Nonscalar_ptr_iterator_tag tag);
void std_Uninit_def_fill_n_UniquePtr(bnet::UniquePtrJob* first, size_t count, JobAlloc& al, bnet::UniquePtrJob* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::UniquePtrJob* first, size_t count, JobAlloc& al)
{
    std_Uninit_def_fill_n_UniquePtr(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct JobVector : JobVec
{
    void std_vector_clear_UniquePtr();
    void std_vector_Tidy_Job();  // _Tidy
    void std_vector_Destroy_Job(bnet::UniquePtrJob* first, bnet::UniquePtrJob* last);
    void std_vector_Reallocate_Job(size_t count);
    void std_vector_resize_UniquePtr(size_t _Newsize);
};

// src: PDB 1.10.155
// std::vector<bnet::UniquePtr<bnet::Job>, bnet::_impl::StdAllocator<bnet::UniquePtr<bnet::Job> > >::resize
void JobVector::std_vector_resize_UniquePtr(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::UniquePtrJob* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            std_vector_clear_UniquePtr();
        else if (newLast != this->_Mylast)
        {
            bnet::UniquePtrJob* ptr = std_Move_bnet_UniquePtr_bnet_Job_bnet_UniquePtr_bnet_Job(this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            std_vector_Destroy_Job(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            std_vector_Reallocate_Job(capacity);
        }
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_Tidy_Job();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_resize_UniquePtr

// @f4 0x1425edae0
namespace ns_std_shared_ptr_SECURITY_FUNCTION_TABLE_A_ctor_HINSTANCE {

// A reference passed by value (the caller adds the reference).
struct Ref
{
    RefCounted* object;
};

struct Source
{
    void*                 unk00;
    RefCounted* object; // 0x08
};

struct Object;
void std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0(Object* object, void* value, Ref ref);

struct Object
{
    Object* std_shared_ptr_SECURITY_FUNCTION_TABLE_A_ctor_HINSTANCE(const Source* source, void* value); // constructor

    void* unk00; // 0x00
    void* unk08; // 0x08
};

Object* Object::std_shared_ptr_SECURITY_FUNCTION_TABLE_A_ctor_HINSTANCE(const Source* source, void* value)
{
    unk00 = NULL;
    unk08 = NULL;
    Ref ref;
    ref.object = source->object;
    if (ref.object)
    {
        _InterlockedIncrement(&ref.object->refCount);
    }
    std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0(this, value, ref);
    return this;
}
}   // namespace ns_std_shared_ptr_SECURITY_FUNCTION_TABLE_A_ctor_HINSTANCE

// @f4 0x1425edb20
namespace ns_std_shared_ptr_HINSTANCE_ctor_weak_ptr {
extern "C" {
    void std_Ptr_base_HINSTANCE_Reset_HINSTANCE(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* std_shared_ptr_HINSTANCE_ctor_weak_ptr(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    std_Ptr_base_HINSTANCE_Reset_HINSTANCE(self);

    return self;
}
}   // namespace ns_std_shared_ptr_HINSTANCE_ctor_weak_ptr

// @f4 0x1425edb40
namespace ns_std_shared_ptr_HINSTANCE_ctor_ModuleDeleter {
extern "C" {
    void std_shared_ptr_Resetp_ModuleDeleter(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* std_shared_ptr_HINSTANCE_ctor_ModuleDeleter(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    std_shared_ptr_Resetp_ModuleDeleter(self);

    return self;
}
}   // namespace ns_std_shared_ptr_HINSTANCE_ctor_ModuleDeleter

// @f4 0x1425edb60
namespace ns_std_shared_ptr_SECURITY_FUNCTION_TABLE_A_ctor_bnet {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A(Object*, unsigned int);

Object* std_shared_ptr_SECURITY_FUNCTION_TABLE_A_ctor_bnet(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A(apThis, 0);
	return apThis;
}
}   // namespace ns_std_shared_ptr_SECURITY_FUNCTION_TABLE_A_ctor_bnet

// @f4 0x1425edb90
namespace ns_std_shared_ptr_HINSTANCE_ctor_MemoryDeleter {
extern "C" {
    void std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter(void* self, uint32_t param);
}

struct TargetObject {
    uint64_t field_0;
    uint64_t field_8;
};

void* std_shared_ptr_HINSTANCE_ctor_MemoryDeleter(void* self) {
    TargetObject* obj = (TargetObject*)self;
    obj->field_0 = 0;
    obj->field_8 = 0;
    std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter(self, 0);
    return self;
}
}   // namespace ns_std_shared_ptr_HINSTANCE_ctor_MemoryDeleter

// @f4 0x1425edff0
namespace ns_std_weak_ptr_HINSTANCE_operator_assign {
struct RefCounted {
    void* vtable;
    uint32_t unk08;
    volatile long refCount;
};

struct Ptr {
    void* ptr;
    RefCounted* ref;
};

extern "C" Ptr* std_weak_ptr_HINSTANCE_operator_assign(Ptr* self, Ptr* src)
{
    RefCounted* newRef = src->ref;
    void* newPtr = src->ptr;
    if (newRef != nullptr) {
        _InterlockedIncrement(&newRef->refCount);
    }
    RefCounted* oldRef = self->ref;
    if (oldRef != nullptr) {
        if (_InterlockedDecrement(&oldRef->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(oldRef);
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(oldRef);
        }
    }
    self->ptr = newPtr;
    self->ref = newRef;
    return self;
}
}   // namespace ns_std_weak_ptr_HINSTANCE_operator_assign

// @f4 0x1425eee10
namespace ns_std_Copy_impl_int_int {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Copy_impl_int_int(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace ns_std_Copy_impl_int_int

// @f4 0x1425eee50
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *MoveRange(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}

// @f4 0x1425eee90
namespace ns_std_Copy_impl_unsigned_int64_unsigned_int64 {
extern void* (*imp_memmove)(void* destination, const void* source, uint64_t count);

uint64_t* std_Copy_impl_unsigned_int64_unsigned_int64(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    uint64_t count = sourceEnd - sourceBegin;
    imp_memmove(destination, sourceBegin, count * sizeof(uint64_t));
    return destination + count;
}
}   // namespace ns_std_Copy_impl_unsigned_int64_unsigned_int64

// @f4 0x1425eeed0
extern void* (*imp_memmove)(void* destination, const void* source, uint64_t count);

uint64_t* std_Copy_impl_unsigned_int64_unsigned_int64_Scalar_ptr_iterator_tag(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    uint64_t count = sourceEnd - sourceBegin;
    imp_memmove(destination, sourceBegin, count * sizeof(uint64_t));
    return destination + count;
}

// @f4 0x1425eef10
namespace ns_std_Destroy_range_bnet_UniquePtr_BaseCallback {
struct Element {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void std_Destroy_range_bnet_UniquePtr_BaseCallback(Element* begin, Element* end)
{
    if (begin == end) {
        return;
    }
    Element* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace ns_std_Destroy_range_bnet_UniquePtr_BaseCallback

// @f4 0x1425eef60
namespace ns_std_Destroy_range_UniquePtr_BaseCallback_Nonscalar_ptr_iterator_tag {
struct Element {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void std_Destroy_range_UniquePtr_BaseCallback_Nonscalar_ptr_iterator_tag(Element* begin, Element* end)
{
    if (begin == end) {
        return;
    }
    Element* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace ns_std_Destroy_range_UniquePtr_BaseCallback_Nonscalar_ptr_iterator_tag

// @f4 0x1425f2130
namespace ns_std_shared_ptr_SECURITY_FUNCTION_TABLE_A_dtor {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void std_shared_ptr_SECURITY_FUNCTION_TABLE_A_dtor(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace ns_std_shared_ptr_SECURITY_FUNCTION_TABLE_A_dtor

// @f4 0x1425f2170
namespace ns_std_shared_ptr_HINSTANCE_dtor {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void std_shared_ptr_HINSTANCE_dtor(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace ns_std_shared_ptr_HINSTANCE_dtor

// @f4 0x1425f21c0
namespace ns_std_vector_dtor_BNetErrorResult {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_BNetErrorResult(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_BNetErrorResult

// @f4 0x1425f21f0
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_dtor

// @f4 0x1425f2220
namespace ns_std_weak_ptr_HINSTANCE_dtor {
struct RefCounted {
  virtual void Unknown00();
  virtual void Unknown08();
};

struct Holder {
  void *unk00;
  RefCounted *object;
};

void std_weak_ptr_HINSTANCE_dtor(Holder *holder) {
  RefCounted *object = holder->object;
  if (object) {
    long *count =
        reinterpret_cast<long *>(reinterpret_cast<char *>(object) + 0xc);
    if (_InterlockedDecrement(count) == 0) {
      object->Unknown08();
    }
  }
}
}   // namespace ns_std_weak_ptr_HINSTANCE_dtor

// @f4 0x1425f2640
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char std_Ref_count_base_vftable[];
}

void std_Ref_count_base_dtor(void* self)
{
    *(void**)self = std_Ref_count_base_vftable;
}

// @f4 0x1425f2800
namespace ns_std_shared_ptr_HINSTANCE_operator_assign {
struct Foo { int x; };

typedef std::shared_ptr<Foo> FooPtr;

FooPtr& std_shared_ptr_HINSTANCE_operator_assign(FooPtr& left, FooPtr&& right)
{
    left = std::move(right);
    return left;
}
}   // namespace ns_std_shared_ptr_HINSTANCE_operator_assign

// @f4 0x1425f28a0
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_operator_assign {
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

    void construct(T* ptr, const T& value) { ::new (ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* a_ptr);

template <>
inline void bnet::_impl::StdAllocator<int>::deallocate(int* ptr, size_t)
{
    bnet_impl_detail_ToValue_ctor_helper_address(ptr);
}

typedef std::vector<int, bnet::_impl::StdAllocator<int> > IntVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<int> > IntAlloc;

int* std_Copy_impl_int_int(int* first, int* last, int* dest);
int* std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag(int* first, int* last, int* dest, IntAlloc& al,
                             std::_Scalar_ptr_iterator_tag tag);

inline int* _Uninit_copy(int* first, int* last, int* dest, IntAlloc& al,
                                   std::_Scalar_ptr_iterator_tag tag)
{
    return std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag(first, last, dest, al, tag);
}

struct IntVectorAssign : IntVec
{
    bool std_vector_int_bnet_impl_StdAllocator_int_Buy(size_t count);
    IntVectorAssign& std_vector_int_bnet_impl_StdAllocator_int_operator_assign(const IntVectorAssign& _Right);
};

IntVectorAssign& IntVectorAssign::std_vector_int_bnet_impl_StdAllocator_int_operator_assign(const IntVectorAssign& _Right)
{
    if (this != &_Right)
    {
        if (_Right.empty())
        {
            clear();
        }
        else if (_Right.size() <= size())
        {
            std::_Copy_impl(_Right._Myfirst, _Right._Mylast, this->_Myfirst, std::_Ptr_cat(_Right._Myfirst, this->_Myfirst));
            this->_Mylast = this->_Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            int* _Ptr = _Right._Myfirst + size();
            std_Copy_impl_int_int(_Right._Myfirst, _Ptr, this->_Myfirst);
            _Alty _Alval(this->_Getal());
            this->_Mylast = _Uninit_copy(_Ptr, _Right._Mylast, this->_Mylast, _Alval, std::_Scalar_ptr_iterator_tag());
        }
        else
        {
            if (this->_Myfirst != 0)
            {
                _Alty _Alval(this->_Getal());
                _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
            }
            if (std_vector_int_bnet_impl_StdAllocator_int_Buy(_Right.size()))
            {
                _Alty _Alval(this->_Getal());
                try
                {
                    this->_Mylast = _Uninit_copy(_Right._Myfirst, _Right._Mylast, this->_Myfirst, _Alval, std::_Scalar_ptr_iterator_tag());
                }
                catch (...)
                {
                    _Tidy();
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_operator_assign

// @f4 0x1425f29d0
namespace ns_std_vector_operator_assign_uint64 {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
}

typedef struct BnetPtrTag {} BnetPtrTag;
typedef struct BnetPtrAlloc {} BnetPtrAlloc;
struct BnetPtrVector;

extern "C" void** std_Copy_impl_unsigned_int64_unsigned_int64(void**, void**, void**) throw(...);
extern "C" void** std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(void**, void**, void**, const BnetPtrAlloc&, BnetPtrTag) throw(...);
extern "C" bool std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Buy(BnetPtrVector*, size_t) throw(...);
extern "C" void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Tidy(BnetPtrVector*) throw();

inline void** copy_impl(void** _First, void** _Last, void** _Dest) {
    ptrdiff_t _Count = _Last - _First;
    memmove(_Dest, _First, _Count * sizeof(void*));
    return _Dest + _Count;
}

typedef struct BnetPtrVector {
    void** _Myfirst;
    void** _Mylast;
    void** _Myend;

    BnetPtrAlloc _Getal() const {
        return BnetPtrAlloc();
    }

    size_t size() const {
        return (size_t)(_Mylast - _Myfirst);
    }

    size_t capacity() const {
        return (size_t)(_Myend - _Myfirst);
    }

    bool empty() const {
        return _Myfirst == _Mylast;
    }

    void clear() {
        _Mylast = _Myfirst;
    }
} BnetPtrVector;

// src: reasoned (std::vector<void*, bnet::_impl::StdAllocator<void*>>::operator= via "vector<T> too long" in std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Buy and bnet_impl_detail_ToValue_ctor_helper_address)
BnetPtrVector& std_vector_operator_assign_uint64(BnetPtrVector* self, const BnetPtrVector& _Right) {
    if (self != &_Right) {
        if (_Right.empty()) {
            self->clear();
        } else {
            size_t rsize = _Right.size();
            if (rsize <= self->size()) {
                copy_impl(_Right._Myfirst, _Right._Mylast, self->_Myfirst);
                self->_Mylast = self->_Myfirst + _Right.size();
            } else if (rsize <= self->capacity()) {
                void** _Ptr = _Right._Myfirst + self->size();
                std_Copy_impl_unsigned_int64_unsigned_int64(_Right._Myfirst, _Ptr, self->_Myfirst);
                self->_Mylast = std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(_Ptr, _Right._Mylast, self->_Mylast, self->_Getal(), BnetPtrTag());
            } else {
                if (self->_Myfirst != 0) {
                    bnet_impl_detail_ToValue_ctor_helper_address(self->_Myfirst);
                }
                if (std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Buy(self, _Right.size())) {
                    try {
                        self->_Mylast = std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(_Right._Myfirst, _Right._Mylast, self->_Myfirst, self->_Getal(), BnetPtrTag());
                    } catch (...) {
                        std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Tidy(self);
                        throw;
                    }
                }
            }
        }
    }
    return *self;
}
}   // namespace ns_std_vector_operator_assign_uint64

// @f4 0x1425f3220
namespace ns_std_Ref_count_HINSTANCE_scalar_deleting_dtor {
struct DispatchReleaser { const void* dispatch; };
extern const char std_Ref_count_base_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* std_Ref_count_HINSTANCE_scalar_deleting_dtor(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = std_Ref_count_base_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_std_Ref_count_HINSTANCE_scalar_deleting_dtor

// @f4 0x1425f3250
namespace ns_std_Ref_count_del_alloc_scalar_deleting_dtor_SECURITY_FUNCTION_TABLE_A {
struct DispatchReleaser { const void* dispatch; };
extern const char std_Ref_count_base_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* std_Ref_count_del_alloc_scalar_deleting_dtor_SECURITY_FUNCTION_TABLE_A(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = std_Ref_count_base_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_std_Ref_count_del_alloc_scalar_deleting_dtor_SECURITY_FUNCTION_TABLE_A

// @f4 0x1425f3280
namespace ns_std_Ref_count_del_alloc_scalar_deleting_dtor_HINSTANCE_MemoryDeleter {
struct DispatchReleaser { const void* dispatch; };
extern const char std_Ref_count_base_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* std_Ref_count_del_alloc_scalar_deleting_dtor_HINSTANCE_MemoryDeleter(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = std_Ref_count_base_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_std_Ref_count_del_alloc_scalar_deleting_dtor_HINSTANCE_MemoryDeleter

// @f4 0x1425f32b0
namespace ns_std_Ref_count_del_alloc_scalar_deleting_dtor_ModuleDeleter {
struct DispatchReleaser { const void* dispatch; };
extern const char std_Ref_count_base_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* std_Ref_count_del_alloc_scalar_deleting_dtor_ModuleDeleter(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = std_Ref_count_base_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_std_Ref_count_del_alloc_scalar_deleting_dtor_ModuleDeleter

// @f4 0x1425f33a0
namespace ns_std_Ref_count_base_scalar_deleting_dtor {
struct DispatchReleaser { const void* dispatch; };
extern const char std_Ref_count_base_vftable[];
void operator_delete_BGSAIWorldLocation(DispatchReleaser* self);

DispatchReleaser* std_Ref_count_base_scalar_deleting_dtor(DispatchReleaser* self, uint32_t flags)
{
    self->dispatch = std_Ref_count_base_vftable;
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_std_Ref_count_base_scalar_deleting_dtor

// @f4 0x1425f33d0
// The CRT exception destructor's import slot.  src: symbol (__imp_??1exception@std@@UEAA@XZ)
extern "C" void* imp_1exception_std_UEAA_XZ;

// Returns the block to the engine heap.  src: symbol (?FreeDefaultAlignedAllocation@@YAXPEAX@Z)
void FreeDefaultAlignedAllocation(void* aBlock);

// Destroys the base sub-object and frees the block when the flag asks for it.
// src: reasoned name
void* std_bad_weak_ptr_scalar_deleting_dtor(void* self, unsigned int aFlags)
{
    ((void (*)(void*))imp_1exception_std_UEAA_XZ)(self);
    if (aFlags & 1)
        FreeDefaultAlignedAllocation(self);
    return self;
}

// @f4 0x142b43290
namespace ns_init_std_Error_objects_int_System_object_9 {
void atexit_std_Error_objects_int_System_object_10();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_10);
}
}   // namespace ns_init_std_Error_objects_int_System_object_9

// @f4 0x142b432a0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_9 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_9()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_9

// @f4 0x142b432b0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_9 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_9()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_9

// @f4 0x142b432c0
namespace ns_init_std_Error_objects_int_Generic_object_8 {
extern char atexit_std_Error_objects_int_Generic_object_8;
void atexit_atonexit(void *object);

void init_std_Error_objects_int_Generic_object() { atexit_atonexit(&atexit_std_Error_objects_int_Generic_object_8); }
}   // namespace ns_init_std_Error_objects_int_Generic_object_8

// @f4 0x142b432d0
namespace ns_init_std_Error_objects_int_Iostream_object_8 {
void atexit_std_Error_objects_int_Iostream_object_8();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_8);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_8

// @f4 0x142b432e0
namespace ns_init_std_Error_objects_int_System_object_10 {
void atexit_std_Error_objects_int_System_object_11();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_11);
}
}   // namespace ns_init_std_Error_objects_int_System_object_10

// @f4 0x142b432f0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_10 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_10()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_10

// @f4 0x142b43300
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_10 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_10()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_10

// @f4 0x142b43310
namespace ns_init_std_Error_objects_int_Generic_object_9 {
void atexit_std_Error_objects_int_Generic_object_9();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_9);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_9

// @f4 0x142b43320
namespace ns_init_std_Error_objects_int_Iostream_object_9 {
void atexit_std_Error_objects_int_Iostream_object_9();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_9);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_9

// @f4 0x142b43330
namespace ns_init_std_Error_objects_int_System_object_11 {
void atexit_std_Error_objects_int_System_object_12();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_12);
}
}   // namespace ns_init_std_Error_objects_int_System_object_11

// @f4 0x142b43340
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_11()
{
    std_num_put_id_char = 0;
}

// @f4 0x142b43350
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_11 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_11()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_11

// @f4 0x142b43360
namespace ns_init_std_Error_objects_int_Generic_object_10 {
void atexit_std_Error_objects_int_Generic_object_10();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_10);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_10

// @f4 0x142b43370
namespace ns_init_std_Error_objects_int_Iostream_object_10 {
void atexit_std_Error_objects_int_Iostream_object_10();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_10);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_10

// @f4 0x142b43380
namespace ns_init_std_Error_objects_int_System_object_12 {
void atexit_std_Error_objects_int_System_object_13();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_13);
}
}   // namespace ns_init_std_Error_objects_int_System_object_12

// @f4 0x142b43390
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_12 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_12()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_12

// @f4 0x142b433a0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_12 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_12()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_12

// @f4 0x142b433b0  VC/xmemory0:627
namespace ns_init_std_Error_objects_int_Iostream_object_BSAsyncRequest {
void atexit_std_Error_objects_int_Iostream_object_BSAsyncRequest();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSAsyncRequest);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_BSAsyncRequest

// @f4 0x142b433c0  bscore/bscoremath.h:46
namespace ns_init_DEG_10_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_41200000;
extern float DEG_10_BSAsyncRequest;

void init_DEG_10_BSAsyncRequest()
{
	DEG_10_BSAsyncRequest = real_41200000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_10_BSAsyncRequest

// @f4 0x142b433e0  bscore/bscoremath.h:53
namespace ns_init_DEG_120_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_42f00000;
extern float DEG_120_BSAsyncRequest;

void init_DEG_120_BSAsyncRequest()
{
	DEG_120_BSAsyncRequest = real_42f00000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_120_BSAsyncRequest

// @f4 0x142b43400  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_43070000;
extern float DEG_135_BSAsyncRequest;

void init_DEG_135_BSAsyncRequest()
{
	DEG_135_BSAsyncRequest = real_43070000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_135_BSAsyncRequest

// @f4 0x142b43420  bscore/bscoremath.h:55
namespace ns_init_DEG_150_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_43160000;
extern float DEG_150_BSAsyncRequest;

void init_DEG_150_BSAsyncRequest()
{
	DEG_150_BSAsyncRequest = real_43160000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_150_BSAsyncRequest

// @f4 0x142b43440  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_41700000;
extern float DEG_15_BSAsyncRequest;

void init_DEG_15_BSAsyncRequest()
{
	DEG_15_BSAsyncRequest = real_41700000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_15_BSAsyncRequest

// @f4 0x142b43460  bscore/bscoremath.h:56
namespace ns_init_DEG_180_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_43340000;
extern float DEG_180_BSAsyncRequest;

void init_DEG_180_BSAsyncRequest()
{
	DEG_180_BSAsyncRequest = real_43340000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_180_BSAsyncRequest

// @f4 0x142b43480  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSAsyncRequest {
extern float DEG_TO_RAD_BSAsyncRequest;
extern float DEG_1_BSAsyncRequest;

void init_DEG_1_BSAsyncRequest()
{
    DEG_1_BSAsyncRequest = DEG_TO_RAD_BSAsyncRequest;
}
}   // namespace ns_init_DEG_1_BSAsyncRequest

// @f4 0x142b434a0  bscore/bscoremath.h:57
namespace ns_init_DEG_270_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_43870000;
extern float DEG_270_BSAsyncRequest;

void init_DEG_270_BSAsyncRequest()
{
	DEG_270_BSAsyncRequest = real_43870000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_270_BSAsyncRequest

// @f4 0x142b434c0  bscore/bscoremath.h:48
extern float DEG_1_BSAsyncRequest;
extern float real_41f00000;
extern float DEG_30_BSAsyncRequest;

void init_DEG_30_BSAsyncRequest()
{
	DEG_30_BSAsyncRequest = real_41f00000 * DEG_1_BSAsyncRequest;
}

// @f4 0x142b434e0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_43b40000;
extern float DEG_360_BSAsyncRequest;

void init_DEG_360_BSAsyncRequest()
{
	DEG_360_BSAsyncRequest = real_43b40000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_360_BSAsyncRequest

// @f4 0x142b43500  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_42340000;
extern float DEG_45_BSAsyncRequest;

void init_DEG_45_BSAsyncRequest()
{
	DEG_45_BSAsyncRequest = real_42340000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_45_BSAsyncRequest

// @f4 0x142b43520  bscore/bscoremath.h:45
namespace ns_init_DEG_5_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_40a00000;
extern float DEG_5_BSAsyncRequest;

void init_DEG_5_BSAsyncRequest()
{
	DEG_5_BSAsyncRequest = real_40a00000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_5_BSAsyncRequest

// @f4 0x142b43540  bscore/bscoremath.h:50
namespace ns_init_DEG_60_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_42700000;
extern float DEG_60_BSAsyncRequest;

void init_DEG_60_BSAsyncRequest()
{
	DEG_60_BSAsyncRequest = real_42700000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_60_BSAsyncRequest

// @f4 0x142b43560  bscore/bscoremath.h:51
namespace ns_init_DEG_75_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_42960000;
extern float DEG_75_BSAsyncRequest;

void init_DEG_75_BSAsyncRequest()
{
	DEG_75_BSAsyncRequest = real_42960000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_75_BSAsyncRequest

// @f4 0x142b43580  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSAsyncRequest {
extern float DEG_1_BSAsyncRequest;
extern float real_42b40000;
extern float DEG_90_BSAsyncRequest;

void init_DEG_90_BSAsyncRequest()
{
	DEG_90_BSAsyncRequest = real_42b40000 * DEG_1_BSAsyncRequest;
}
}   // namespace ns_init_DEG_90_BSAsyncRequest

// @f4 0x142b435a0
namespace ns_init_DEG_90_5 {
extern void atexit_DEG_90_7();
int atexit_atonexit(void (*cleanup)());

int init_DEG_90()
{
    return atexit_atonexit(atexit_DEG_90_7);
}
}   // namespace ns_init_DEG_90_5

// @f4 0x142b435b0
namespace ns_init_DEG_90_6 {
void atexit_DEG_90_8();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_DEG_90_8);
}
}   // namespace ns_init_DEG_90_6

// @f4 0x142b435c0
namespace ns_init_std_Error_objects_int_System_object_13 {
void atexit_std_Error_objects_int_System_object_14();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_14);
}
}   // namespace ns_init_std_Error_objects_int_System_object_13

// @f4 0x142b435d0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_13 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_13()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_13

// @f4 0x142b435e0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_13 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_13()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_13

// @f4 0x142b435f0
namespace ns_init_std_Error_objects_int_Generic_object_11 {
void atexit_std_Error_objects_int_Generic_object_11();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_11);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_11

// @f4 0x142b43600
namespace ns_init_std_Error_objects_int_Iostream_object_11 {
void atexit_std_Error_objects_int_Iostream_object_11();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_11);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_11

// @f4 0x142b43610
namespace ns_init_std_Error_objects_int_System_object_14 {
void atexit_std_Error_objects_int_System_object_15();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_15);
}
}   // namespace ns_init_std_Error_objects_int_System_object_14

// @f4 0x142b43620
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_14 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_14()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_14

// @f4 0x142b43630
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_14()
{
    std_num_put_id_wchar_t = 0;
}

// @f4 0x142b43640
namespace ns_init_std_Error_objects_int_Generic_object_12 {
void atexit_std_Error_objects_int_Generic_object_12();
int atexit_atonexit(void (*cleanup)());

void init_std_Error_objects_int_Generic_object_2()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_12);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_12

// @f4 0x142b43650
namespace ns_init_std_Error_objects_int_Iostream_object_12 {
void atexit_std_Error_objects_int_Iostream_object_12();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_12);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_12

// @f4 0x142b43660
namespace ns_init_std_Error_objects_int_System_object_15 {
void atexit_std_Error_objects_int_System_object_16();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_16);
}
}   // namespace ns_init_std_Error_objects_int_System_object_15

// @f4 0x142b43670
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_15 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_15()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_15

// @f4 0x142b43680
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_15 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_15()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_15

// @f4 0x142b43690
namespace ns_init_std_Error_objects_int_Generic_object_13 {
void atexit_std_Error_objects_int_Generic_object_13();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_13);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_13

// @f4 0x142b436a0
namespace ns_init_std_Error_objects_int_Iostream_object_13 {
void atexit_std_Error_objects_int_Iostream_object_13();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_13);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_13

// @f4 0x142b436b0
namespace ns_init_std_Error_objects_int_System_object_16 {
void atexit_std_Error_objects_int_System_object_17();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_17);
}
}   // namespace ns_init_std_Error_objects_int_System_object_16

// @f4 0x142b436c0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_16 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_16()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_16

// @f4 0x142b436d0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_16 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_16()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_16

// @f4 0x142b436e0
namespace ns_init_std_Error_objects_int_Generic_object_14 {
void atexit_std_Error_objects_int_Generic_object_14();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_14);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_14

// @f4 0x142b436f0
namespace ns_init_std_Error_objects_int_Iostream_object_14 {
void atexit_std_Error_objects_int_Iostream_object_14();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_14);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_14

// @f4 0x142b43700
namespace ns_init_std_Error_objects_int_System_object_17 {
void atexit_std_Error_objects_int_System_object_18();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_18);
}
}   // namespace ns_init_std_Error_objects_int_System_object_17

// @f4 0x142b43710
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_17 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_17()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_17

// @f4 0x142b43720
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_17 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_17()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_17

// @f4 0x142b43730
void atexit_std_Error_objects_int_Generic_object_15();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_15);
}

// @f4 0x142b43740
namespace ns_init_std_Error_objects_int_Iostream_object_15 {
void atexit_std_Error_objects_int_Iostream_object_15();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_15);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_15

// @f4 0x142b43750
namespace ns_init_std_Error_objects_int_System_object_18 {
void atexit_std_Error_objects_int_System_object_19();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_19);
}
}   // namespace ns_init_std_Error_objects_int_System_object_18

// @f4 0x142b43760
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_18 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_18()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_18

// @f4 0x142b43770
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_18 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_18()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_18

// @f4 0x142b43780
namespace ns_init_std_Error_objects_int_Generic_object_16 {
void atexit_std_Error_objects_int_Generic_object_16();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_16);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_16

// @f4 0x142b43790
namespace ns_init_std_Error_objects_int_Iostream_object_16 {
void atexit_std_Error_objects_int_Iostream_object_16();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_16);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_16

// @f4 0x142c04cb0
namespace ns_atexit_std_Error_objects_int_System_object_10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_10()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_10

// @f4 0x142c04cc0
namespace ns_atexit_std_Error_objects_int_Generic_object_8 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_8()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_8

// @f4 0x142c04cd0
namespace ns_atexit_std_Error_objects_int_Iostream_object_8 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_8()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_8

// @f4 0x142c04ce0
namespace ns_atexit_std_Error_objects_int_System_object_11 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_11()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_11

// @f4 0x142c04cf0
namespace ns_atexit_std_Error_objects_int_Generic_object_9 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_9()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_9

// @f4 0x142c04d00
namespace ns_atexit_std_Error_objects_int_Iostream_object_9 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_9()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_9

// @f4 0x142c04d10
namespace ns_atexit_std_Error_objects_int_System_object_12 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_12()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_12

// @f4 0x142c04d20
namespace ns_atexit_std_Error_objects_int_Generic_object_10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_10()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_10

// @f4 0x142c04d30
namespace ns_atexit_std_Error_objects_int_Iostream_object_10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_10()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_10

// @f4 0x142c04d40
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_13()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}

// @f4 0x142c04d50
namespace ns_atexit_std_Error_objects_int_Iostream_object_BSAsyncRequest {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSAsyncRequest()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_BSAsyncRequest

// @f4 0x142c04d60
namespace ns_atexit_DEG_90_7 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_DEG_90_7()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_DEG_90_7

// @f4 0x142c04d70
namespace ns_atexit_DEG_90_8 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_DEG_90_8()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_DEG_90_8

// @f4 0x142c04d80
namespace ns_atexit_std_Error_objects_int_System_object_14 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_14()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_14

// @f4 0x142c04d90
namespace ns_atexit_std_Error_objects_int_Generic_object_11 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_11()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_11

// @f4 0x142c04da0
namespace ns_atexit_std_Error_objects_int_Iostream_object_11 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_11()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_11

// @f4 0x142c04db0
namespace ns_atexit_std_Error_objects_int_System_object_15 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_15()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_15

// @f4 0x142c04dc0
namespace ns_atexit_std_Error_objects_int_Generic_object_12 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_12()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_12

// @f4 0x142c04dd0
namespace ns_atexit_std_Error_objects_int_Iostream_object_12 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_12()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_12

// @f4 0x142c04de0
namespace ns_atexit_std_Error_objects_int_System_object_16 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_16()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_16

// @f4 0x142c04df0
namespace ns_atexit_std_Error_objects_int_Generic_object_13 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_13()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_13

// @f4 0x142c04e00
namespace ns_atexit_std_Error_objects_int_Iostream_object_13 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_13()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_13

// @f4 0x142c04e10
namespace ns_atexit_std_Error_objects_int_System_object_17 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_17()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_17

// @f4 0x142c04e20
namespace ns_atexit_std_Error_objects_int_Generic_object_14 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_14()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_14

// @f4 0x142c04e30
namespace ns_atexit_std_Error_objects_int_Iostream_object_14 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_14()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_14

// @f4 0x142c04e40
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_18()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}

// @f4 0x142c04e50
namespace ns_atexit_std_Error_objects_int_Generic_object_15 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_15()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_15

// @f4 0x142c04e60
namespace ns_atexit_std_Error_objects_int_Iostream_object_15 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_15()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_15

// @f4 0x142c04e70
namespace ns_atexit_std_Error_objects_int_System_object_19 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_19()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_19

// @f4 0x142c04e80
namespace ns_atexit_std_Error_objects_int_Generic_object_16 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_16()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_16

// @f4 0x142c04e90
namespace ns_atexit_std_Error_objects_int_Iostream_object_16 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_16()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_16

// @f4 0x142c04ea0
namespace ns_atexit_std_Error_objects_int_System_object_20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_20()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_20

// @f4 0x142c04eb0
namespace ns_atexit_std_Error_objects_int_Generic_object_17 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_17()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_17

// @f4 0x142c04ec0
namespace ns_atexit_std_Error_objects_int_Iostream_object_17 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_17()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_17

// @f4 0x142c04ed0
namespace ns_atexit_std_Error_objects_int_System_object_21 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_21()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_21

// @f4 0x142c04ee0
namespace ns_atexit_std_Error_objects_int_Generic_object_18 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_18()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_18

// @f4 0x142c04ef0
namespace ns_atexit_std_Error_objects_int_Iostream_object_18 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_18()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_18

// @f4 0x142c04f00
namespace ns_atexit_std_Error_objects_int_System_object_22 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_22()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_22

// @f4 0x142c04f10
namespace ns_atexit_std_Error_objects_int_Generic_object_19 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_19()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_19

// @f4 0x142c04f20
namespace ns_atexit_std_Error_objects_int_Iostream_object_19 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_19()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_19

// @f4 0x142c04f30
namespace ns_atexit_std_Error_objects_int_System_object_23 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_23()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_23

// @f4 0x142c04f40
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_20()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c04f50
namespace ns_atexit_std_Error_objects_int_Iostream_object_20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_20()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_20

// @f4 0x142c04f60
namespace ns_atexit_std_Error_objects_int_System_object_24 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_24()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_24

// @f4 0x142c04f70
namespace ns_atexit_std_Error_objects_int_Generic_object_21 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_21()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_21

// @f4 0x142c04f80
namespace ns_atexit_std_Error_objects_int_Iostream_object_21 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_21()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_21

// @f4 0x142c04f90
namespace ns_atexit_std_Error_objects_int_System_object_25 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_25()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_25

// @f4 0x142c04fa0
namespace ns_atexit_std_Error_objects_int_Generic_object_22 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_22()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_22

// @f4 0x142c04fb0
namespace ns_atexit_std_Error_objects_int_Iostream_object_22 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_22()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_22

// @f4 0x142c04fc0
namespace ns_atexit_std_Error_objects_int_System_object_26 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_26()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_26

// @f4 0x142c04fd0
namespace ns_atexit_DEG_90_9 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_DEG_90_9()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_DEG_90_9

// @f4 0x142c04fe0
namespace ns_atexit_DEG_90_10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_DEG_90_10()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_DEG_90_10

// @f4 0x142c04ff0
namespace ns_atexit_std_Error_objects_int_System_object_27 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_27()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_27

// @f4 0x142c05000
namespace ns_atexit_std_Error_objects_int_Generic_object_23 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_23()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_23

// @f4 0x142c05010
namespace ns_atexit_std_Error_objects_int_Iostream_object_23 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_23()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_23

// @f4 0x142c05020
namespace ns_atexit_std_Error_objects_int_System_object_28 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_28()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_28

// @f4 0x142c05030
namespace ns_atexit_std_Error_objects_int_Generic_object_24 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_24()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_24

// @f4 0x142c05040
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_24()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c05050
namespace ns_atexit_std_Error_objects_int_System_object_29 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_29()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_29

// @f4 0x142c05060
namespace ns_atexit_std_Error_objects_int_Generic_object_25 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_25()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_25

// @f4 0x142c05070
namespace ns_atexit_std_Error_objects_int_Iostream_object_25 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_25()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_25

// @f4 0x142c05080
namespace ns_atexit_std_Error_objects_int_System_object_30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_30()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_30

// @f4 0x142c05090
namespace ns_atexit_std_Error_objects_int_Generic_object_26 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_26()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_26

// @f4 0x142c050a0
namespace ns_atexit_std_Error_objects_int_Iostream_object_26 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_26()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_26

// @f4 0x142c050b0
namespace ns_atexit_std_Error_objects_int_System_object_31 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_31()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_31

// @f4 0x142c050c0
namespace ns_atexit_std_Error_objects_int_Generic_object_27 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_27()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_27

// @f4 0x142c050d0
namespace ns_atexit_std_Error_objects_int_Iostream_object_27 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_27()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_27

// @f4 0x142c050e0
namespace ns_atexit_std_Error_objects_int_System_object_32 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_32()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_32

// @f4 0x142c050f0
namespace ns_atexit_std_Error_objects_int_Generic_object_28 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_28()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_28

// @f4 0x142c05100
namespace ns_atexit_std_Error_objects_int_Iostream_object_28 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_28()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_28

// @f4 0x142c05110
namespace ns_atexit_std_Error_objects_int_System_object_33 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_33()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_33

// @f4 0x142c05120
namespace ns_atexit_std_Error_objects_int_Generic_object_29 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_29()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_29

// @f4 0x142c05130
namespace ns_atexit_std_Error_objects_int_Iostream_object_29 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_29()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_29

// @f4 0x142c05140
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_34()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}

// @f4 0x142c05150
namespace ns_atexit_std_Error_objects_int_Generic_object_30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_30()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_30

// @f4 0x142c05160
namespace ns_atexit_std_Error_objects_int_Iostream_object_30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_30()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_30

// @f4 0x142c05170
namespace ns_atexit_std_Error_objects_int_System_object_35 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_35()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_35

// @f4 0x142c05180
namespace ns_atexit_std_Error_objects_int_Generic_object_31 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_31()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_31

// @f4 0x142c05190
namespace ns_atexit_std_Error_objects_int_Iostream_object_31 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_31()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_31

// @f4 0x142c051a0
namespace ns_atexit_std_Error_objects_int_System_object_36 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_36()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_36

// @f4 0x142c051b0
namespace ns_atexit_std_Error_objects_int_Generic_object_32 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_32()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_32

// @f4 0x142c051c0
namespace ns_atexit_std_Error_objects_int_Iostream_object_32 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_32()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_32

// @f4 0x142c051d0
namespace ns_atexit_std_Error_objects_int_System_object_37 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_37()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_37

// @f4 0x142c051e0
namespace ns_atexit_std_Error_objects_int_Generic_object_33 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_33()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_33

// @f4 0x142c051f0
namespace ns_atexit_std_Error_objects_int_Iostream_object_33 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_33()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_33

// @f4 0x142c05200
namespace ns_atexit_std_Error_objects_int_System_object_38 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_38()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_38

// @f4 0x142c05210
namespace ns_atexit_std_Error_objects_int_Generic_object_34 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_34()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_34

// @f4 0x142c05220
namespace ns_atexit_std_Error_objects_int_Iostream_object_34 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_34()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_34

// @f4 0x142c05230
namespace ns_atexit_std_Error_objects_int_System_object_39 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_39()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_39

// @f4 0x142c05240
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_35()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c05250
namespace ns_atexit_std_Error_objects_int_Iostream_object_35 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_35()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_35

// @f4 0x142c05260
namespace ns_atexit_std_Error_objects_int_System_object_40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_40()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_40

// @f4 0x142c05270
namespace ns_atexit_std_Error_objects_int_Generic_object_36 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_36()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_36

// @f4 0x142c05280
namespace ns_atexit_std_Error_objects_int_Iostream_object_36 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_36()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_36

// @f4 0x142c05290
namespace ns_atexit_std_Error_objects_int_System_object_41 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_41()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_41

// @f4 0x142c052a0
namespace ns_atexit_std_Error_objects_int_Generic_object_37 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_37()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_37

// @f4 0x142c052b0
namespace ns_atexit_std_Error_objects_int_Iostream_object_37 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_37()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_37

// @f4 0x142c052c0
namespace ns_atexit_std_Error_objects_int_System_object_42 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_42()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_42

// @f4 0x142c052d0
namespace ns_atexit_std_Error_objects_int_Generic_object_38 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_38()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_38

// @f4 0x142c052e0
namespace ns_atexit_std_Error_objects_int_Iostream_object_38 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_38()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_38

// @f4 0x142c052f0
namespace ns_atexit_std_Error_objects_int_System_object_43 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_43()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_43

// @f4 0x142c05300
namespace ns_atexit_std_Error_objects_int_Generic_object_39 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_39()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_39

// @f4 0x142c05310
namespace ns_atexit_std_Error_objects_int_Iostream_object_39 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_39()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_39

// @f4 0x142c05320
namespace ns_atexit_std_Error_objects_int_System_object_44 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_44()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_44

// @f4 0x142c05330
namespace ns_atexit_std_Error_objects_int_Generic_object_40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_40()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_40

// @f4 0x142c05340
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_40()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c05350
namespace ns_atexit_std_Error_objects_int_System_object_45 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_45()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_45

// @f4 0x142c05360
namespace ns_atexit_std_Error_objects_int_Generic_object_41 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_41()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_41

// @f4 0x142c05370
namespace ns_atexit_std_Error_objects_int_Iostream_object_41 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_41()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_41

// @f4 0x142c05380
namespace ns_atexit_std_Error_objects_int_System_object_46 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_46()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_46

// @f4 0x142c05390
namespace ns_atexit_std_Error_objects_int_Generic_object_42 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_42()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_42

// @f4 0x142c053a0
namespace ns_atexit_std_Error_objects_int_Iostream_object_42 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_42()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_42

// @f4 0x142c053b0
namespace ns_atexit_std_Error_objects_int_System_object_47 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_47()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_47

// @f4 0x142c053c0
namespace ns_atexit_std_Error_objects_int_Generic_object_43 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_43()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_43

// @f4 0x142c053d0
namespace ns_atexit_std_Error_objects_int_Iostream_object_43 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_43()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_43

// @f4 0x142c053e0
namespace ns_atexit_std_Error_objects_int_System_object_48 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_48()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_48

// @f4 0x142c053f0
namespace ns_atexit_std_Error_objects_int_Generic_object_44 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_44()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_44

// @f4 0x142c05400
namespace ns_atexit_std_Error_objects_int_Iostream_object_44 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_44()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_44

// @f4 0x142c05410
namespace ns_atexit_std_Error_objects_int_System_object_49 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_49()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_49

// @f4 0x142c05420
namespace ns_atexit_std_Error_objects_int_Generic_object_45 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_45()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_45

// @f4 0x142c05430
namespace ns_atexit_std_Error_objects_int_Iostream_object_45 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_45()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_45

// @f4 0x142c05440
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_50()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}

// @f4 0x142c05450
namespace ns_atexit_std_Error_objects_int_Generic_object_46 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_46()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_46

// @f4 0x142c05460
namespace ns_atexit_std_Error_objects_int_Iostream_object_46 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_46()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_46

// @f4 0x142c05470
namespace ns_atexit_std_Error_objects_int_System_object_51 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_51()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_51

// @f4 0x142c05480
namespace ns_atexit_std_Error_objects_int_Generic_object_47 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_47()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_47

// @f4 0x142c05490
namespace ns_atexit_std_Error_objects_int_Iostream_object_47 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_47()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_47

// @f4 0x142c054a0
namespace ns_atexit_std_Error_objects_int_System_object_52 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_52()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_52

// @f4 0x142c054b0
namespace ns_atexit_std_Error_objects_int_Generic_object_48 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_48()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_48

// @f4 0x142c054c0
namespace ns_atexit_std_Error_objects_int_Iostream_object_48 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_48()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_48

// @f4 0x142c054d0
namespace ns_atexit_std_Error_objects_int_System_object_53 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_53()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_53

// @f4 0x142c054e0
namespace ns_atexit_std_Error_objects_int_Generic_object_49 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_49()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_49

// @f4 0x142c054f0
namespace ns_atexit_std_Error_objects_int_Iostream_object_49 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_49()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_49

// @f4 0x142c05500
namespace ns_atexit_std_Error_objects_int_System_object_54 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_54()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_54

// @f4 0x142c05510
namespace ns_atexit_std_Error_objects_int_Generic_object_50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_50()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_50

// @f4 0x142c05520
namespace ns_atexit_std_Error_objects_int_Iostream_object_50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_50()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_50

// @f4 0x142c05530
namespace ns_atexit_std_Error_objects_int_System_object_55 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_55()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_55

// @f4 0x142c05540
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_51()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c05550
namespace ns_atexit_std_Error_objects_int_Iostream_object_51 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_51()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_51

// @f4 0x142c05560
namespace ns_atexit_std_Error_objects_int_System_object_56 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_56()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_56

// @f4 0x142c05570
namespace ns_atexit_std_Error_objects_int_Generic_object_52 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_52()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_52

// @f4 0x142c05580
namespace ns_atexit_std_Error_objects_int_Iostream_object_52 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_52()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_52

// @f4 0x142c05590
namespace ns_atexit_std_Error_objects_int_System_object_57 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_57()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_57

// @f4 0x142c055a0
namespace ns_atexit_std_Error_objects_int_Generic_object_53 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_53()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_53

// @f4 0x142c055b0
namespace ns_atexit_std_Error_objects_int_Iostream_object_53 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_53()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_53

// @f4 0x142c055c0
namespace ns_atexit_std_Error_objects_int_System_object_58 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_58()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_58

// @f4 0x142c055d0
namespace ns_atexit_std_Error_objects_int_Generic_object_54 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_54()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_54

// @f4 0x142c055e0
namespace ns_atexit_std_Error_objects_int_Iostream_object_54 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_54()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_54

// @f4 0x142c055f0
namespace ns_atexit_std_Error_objects_int_System_object_59 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_59()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_59

// @f4 0x142c05600
namespace ns_atexit_std_Error_objects_int_Generic_object_55 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_55()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_55

// @f4 0x142c05610
namespace ns_atexit_std_Error_objects_int_Iostream_object_55 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_55()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_55

// @f4 0x142c05620
namespace ns_atexit_std_Error_objects_int_System_object_60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_60()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_60

// @f4 0x142c05630
namespace ns_atexit_std_Error_objects_int_Generic_object_56 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_56()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_56

// @f4 0x142c05640
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_56()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c05650
namespace ns_atexit_std_Error_objects_int_System_object_61 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_61()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_61

// @f4 0x142c05660
namespace ns_atexit_std_Error_objects_int_Generic_object_57 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_57()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_57

// @f4 0x142c05670
namespace ns_atexit_std_Error_objects_int_Iostream_object_57 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_57()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_57

// @f4 0x142c05680
namespace ns_atexit_std_Error_objects_int_System_object_62 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_62()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_62

// @f4 0x142c05690
namespace ns_atexit_std_Error_objects_int_Generic_object_58 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_58()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_58

// @f4 0x142c056a0
namespace ns_atexit_std_Error_objects_int_Iostream_object_58 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_58()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_58

// @f4 0x142c056b0
namespace ns_atexit_std_Error_objects_int_System_object_63 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_63()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_63
