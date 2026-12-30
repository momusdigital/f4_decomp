// Functions of bnet/MediaImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>
#include <type_traits>

// @f4 0x14259bbf0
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
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (apWhere) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

// One 0x178-byte entry, ordered by its key.
struct Entry {
    unsigned char acData[0x160];
    int iKey;                       // 0x160
    unsigned char acRest[0x14];
};

// A FixedVector of entries: the heap vector, the count and the entries in place.
struct EntryVector {
    Entry* begin() { return !kHeap.empty() ? &*kHeap.begin() : acStatic; }
    Entry* end() { return !kHeap.empty() ? &*kHeap.begin() + uiCount : acStatic + uiCount; }
    Entry& operator[](unsigned __int64 auiIndex) { return !kHeap.empty() ? kHeap[auiIndex] : acStatic[auiIndex]; }
    unsigned __int64 size() const { return uiCount; }

    std::vector<Entry, bnet::_impl::StdAllocator<Entry> > kHeap;
    unsigned __int64 uiCount;
    Entry acStatic[1];
};

// The owner of the entry list.
struct EntryOwner {
    Entry* bnet_MediaImage_FindFile(int aiKey, int aiMode);

    unsigned char acHeader[0x68];
    EntryVector kEntries;   // 0x68
};

// src: reasoned name 0x14259bbf0: finds the entry for a key: mode 1 the first at or after it (else the last one),
// otherwise the last at or before it, and mode 0 only an exact match.
Entry* EntryOwner::bnet_MediaImage_FindFile(int aiKey, int aiMode) {
    Entry* pFound = 0;
    if (aiMode == 1) {
        for (Entry* pEntry = kEntries.begin(), *pEnd = kEntries.end(); pEntry != pEnd; ++pEntry) {
            pFound = pEntry;
            if (pEntry->iKey >= aiKey)
                break;
        }
    } else {
        for (unsigned __int64 i = kEntries.size(); i != 0;) {
            --i;
            Entry& kEntry = kEntries[i];
            if (kEntry.iKey <= aiKey) {
                pFound = &kEntry;
                break;
            }
        }
        if (aiMode == 0 && pFound && pFound->iKey != aiKey)
            pFound = 0;
    }
    return pFound;
}

// @f4 0x142622740

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// The elements: the storage part has its own cleanup, which also runs when clearing them fails.
struct ElementStorage;
void ClearElementResources(ElementStorage* range);
void std_vector_clear_MediaImageFile(ElementStorage* range);
void std_vector_Tidy_MediaImageFile(ElementStorage* range);

struct ElementStorage
{
    ~ElementStorage() { std_vector_Tidy_MediaImageFile(this); }

    void* first;
    void* last;
    void* limit;
};

// The element range owned by the holder, plus its bookkeeping field.  src: layout from the executable
struct ElementContainer
{
    __forceinline ~ElementContainer()
    {
        if (storage.first == storage.last)
            ClearElementResources(&storage);
        else
            std_vector_clear_MediaImageFile(&storage);
        size = 0;
    }

    ElementStorage storage;
    uint64_t size;
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    void* first;
    void* last;
    void* limit;
};

struct Holder
{
    __forceinline ~Holder() {}

    HeapVector block;
    uint64_t unk18[10];
    ElementContainer elements;      // +0x68
};

void bnet_MediaImage_dtor(Holder* self)
{
    self->~Holder();
}


// @f4 0x1426a97e0
namespace ns_bnet_MediaImage_ctor {
void bnet_impl_detail_FixedString_ctor_char_70(void* object, void* source);
void bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(void* object, const void* source);

class LocalFixedString
{
public:
    LocalFixedString(LocalFixedString&& source)
    {
        bnet_impl_detail_FixedString_ctor_char_70(this, &source);
    }
    ~LocalFixedString();

private:
    uint8_t data[0x68];
};

struct NestedBase
{
    NestedBase()
    {
        value00 = 0;
        value08 = 0;
        value10 = 0;
    }
    ~NestedBase();

    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
};

struct Nested : NestedBase
{
    Nested(const Nested& source) : value18(0)
    {
        bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(this, &source);
    }
    uint64_t value18;
};

struct Object
{
    Object(Object&& source);

    LocalFixedString fixed;
    Nested nested;
};

// src: reasoned name, move constructor of an object containing FixedString and a 0x20-byte member
Object::Object(Object&& source)
    : fixed(static_cast<LocalFixedString&&>(source.fixed))
    , nested(source.nested)
{
}
}   // namespace ns_bnet_MediaImage_ctor

// @f4 0x1426ab890
namespace ns_bnet_MediaImage_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x47];
    unsigned char m68;
};

struct Object2
{
    void* m0;
    void* __restrict m8;
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x47];
    bool m68;
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Object*, Object2*);
void bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1(void*, void*);
void bnet_impl_detail_FixedString_Append_70_uint64(Object*, void*, void*);

Object* bnet_MediaImage_operator_assign(Object* apArg1, Object2* apArg2)
{
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m8)[0] = apArg1->m0;
    void* __restrict value = apArg2->m10;
    Object2* other = apArg2;
    Object* dest = apArg1;
    Object2* src = apArg2;
    if (value != (&other->m0)[0])
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(dest, src);
        apArg1->m18 = (&apArg2->m18)[0];
    }
    else
    {
        void* __restrict second = (&apArg2->m20);
        bnet_impl_detail_FixedString_Append_70_uint64(dest, second, ((apArg2->m18)));
    }
    (&apArg2->m18)[0] = 0;
    (&apArg2->m20)[0] = 0;
    (&apArg2->m8)[0] = apArg2->m0;
    bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1(&apArg1->m68, &apArg2->m68);
    return apArg1;
}
}   // namespace ns_bnet_MediaImage_operator_assign
