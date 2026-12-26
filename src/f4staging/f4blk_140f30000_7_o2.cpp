// src/f4staging/f4blk_140f30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140f37170
namespace f4m_140f37170 {
extern void* DAT_142d47ad8;
extern void* DAT_142c496c8;
extern unsigned int FUN_141b10d80(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void FUN_141b41d70(void* pDst, void* pSrc);

struct Struct_140f37170 {
    unsigned int m_o00;
    unsigned int m_o04;
    void* m_o08;
};

struct Functor_140f37170 {
    void* vftable;
    void* m_o08;
};

unsigned int FUN_140f37170(Struct_140f37170* pThis, void* pSrc) {
    Functor_140f37170 functor;
    functor.vftable = &DAT_142d47ad8;
    functor.m_o08 = pThis;
    unsigned int idx = FUN_141b10d80((char*)pThis + 0x108, &functor, pThis->m_o00 & 0x7FFFFFFF, 8);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        unsigned long long* arr = (pThis->m_o00 & 0x80000000) ? (unsigned long long*)&pThis->m_o08 : (unsigned long long*)pThis->m_o08;
        unsigned long long* elem = arr + idx;
        if (elem) {
            FUN_141b41d70(elem, pSrc);
        }
    }
    return idx;
}
}   // namespace f4m_140f37170

// @f4 0x140f37200
namespace f4m_140f37200 {
extern const void* DAT_142c6ca70;
extern const void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_141b41d70(void* a1, const void* a2);

struct Functor_140f37200 {
    const void* vftable;
    void* allocator;
};

uint32_t FUN_140f37200(void* a1, const void* a2) {
    Functor_140f37200 functor;
    functor.vftable = &DAT_142c6ca70;
    functor.allocator = a1;
    uint32_t cap = *reinterpret_cast<uint32_t*>(a1) & 0x7FFFFFFF;
    uint32_t idx = FUN_141b10d80(static_cast<char*>(a1) + 0x20, &functor, cap, 8);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* base = (*reinterpret_cast<uint32_t*>(a1) & 0x80000000) ? (static_cast<char*>(a1) + 8) : *reinterpret_cast<char**>(static_cast<char*>(a1) + 8);
        char* elem = base + static_cast<uint64_t>(idx) * 8;
        if (elem) {
            FUN_141b41d70(elem, a2);
        }
    }
    return idx;
}
}   // namespace f4m_140f37200

// @f4 0x140f37290
namespace f4m_140f37290 {
extern void* DAT_142c54408;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uSize, uint32_t uElemSize);
extern void FUN_141b41d70(void* pDst, const void* pSrc);

struct AllocatorFunctor_140f37290 {
    void* m_o0;
    void* m_o8;
};

uint32_t FUN_140f37290(void* pThis, const void* pSrc) {
    uint32_t uSize = *(uint32_t*)pThis & 0x7FFFFFFF;
    AllocatorFunctor_140f37290 functor;
    functor.m_o0 = &DAT_142c54408;
    functor.m_o8 = pThis;

    uint32_t uIdx = FUN_141b10d80((char*)pThis + 0x30, &functor, uSize, 8);
    functor.m_o0 = &DAT_142c496c8;

    if (uIdx != 0xFFFFFFFF) {
        void* pData = (*(uint32_t*)pThis & 0x80000000) ? (void*)((char*)pThis + 8) : *(void**)((char*)pThis + 8);
        void* pElem = (char*)pData + (uint64_t)uIdx * 8;
        if (pElem) {
            FUN_141b41d70(pElem, pSrc);
        }
    }
    return uIdx;
}
}   // namespace f4m_140f37290

// @f4 0x140f373b0
namespace f4m_140f373b0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t FUN_140f373b0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140f373b0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_140f373b0

// @f4 0x140f373f0
namespace f4m_140f373f0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
public:
    uint32_t FUN_140f373f0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140f373f0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_140f373f0

// @f4 0x140f37430
namespace f4m_140f37430 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t FUN_140f37430();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140f37430()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f37430

// @f4 0x140f37470
namespace f4m_140f37470 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t FUN_140f37470();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140f37470()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f37470

// @f4 0x140f374b0
namespace f4m_140f374b0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t FUN_140f374b0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140f374b0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f374b0

// @f4 0x140f374f0
namespace f4m_140f374f0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x28>, public BSTArrayBase {
public:
    uint32_t FUN_140f374f0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140f374f0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x28> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f374f0

// @f4 0x140f37530
namespace f4m_140f37530 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t FUN_140f37530();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140f37530()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140f37530

// @f4 0x140f37570
namespace f4m_140f37570 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140f37570(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 256); }
}   // namespace f4m_140f37570

// @f4 0x140f37580
namespace f4m_140f37580 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140f37580(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x100);
}
}   // namespace f4m_140f37580

// @f4 0x140f37590
namespace f4m_140f37590 {
extern "C" {
void FUN_141b41e60(void* elem);
void FUN_141b11be0(void* arr);
}

struct _Elem_140f37590 {
    uint8_t raw[0x8];
    ~_Elem_140f37590() { FUN_141b41e60(this); }
};

struct _SmallArr_140f37590 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x10];
    };
    uint32_t size;

    _Elem_140f37590* Data() {
        return local ? (_Elem_140f37590*)inlineBuf : (_Elem_140f37590*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140f37590* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140f37590();
            ++p;
        }
    }

    void ClearElements_140f37590(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140f37590::ClearElements_140f37590(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140f37590* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140f37590

// @f4 0x140f37610
namespace f4m_140f37610 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void FUN_141b41e60(FixedString* string);

// Small array of strings: up to three inline (top bit of the first word set), otherwise on the heap.
struct FixedStringSmallArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        FixedString* heapItems;
        FixedString localItems[3];
    };              // 0x08
    uint32_t size;  // 0x20

    uint32_t IsLocal() const { return capacityAndFlags >> 31; }
    FixedString* data() { return IsLocal() ? localItems : heapItems; }

    void FUN_140f37610(bool freeMemory);
};

void FUN_141b11be0(FixedStringSmallArray* array);

// Releases every string, optionally frees the heap block, and empties the array.
void FixedStringSmallArray::FUN_140f37610(bool freeMemory)
{
    if (data())
    {
        uint32_t count = size;
        FixedString* items = data();
        for (uint32_t i = 0; i < count; ++i)
            FUN_141b41e60(&items[i]);
        if (freeMemory)
            FUN_141b11be0(this);
        size = 0;
    }
}
}   // namespace f4m_140f37610

// @f4 0x140f37690
namespace f4m_140f37690 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void FUN_141b41e60(FixedString* string);

// Small array of strings: up to five inline (flag bit 31 set), otherwise on the heap.
struct StringSmallArray
{
    uint32_t capacityAndFlags;  // 0x00
    uint32_t pad04;
    union
    {
        FixedString* heapItems;
        FixedString localItems[5];
    };                          // 0x08
    uint32_t size;              // 0x30

    uint32_t IsLocal() const { return capacityAndFlags >> 31; }
    FixedString* data() { return IsLocal() ? localItems : heapItems; }

    void FUN_140f37690(bool freeMemory);
};

void FUN_141b11be0(StringSmallArray* array);

// Releases every string; frees the heap block too when asked, and empties the array.
void StringSmallArray::FUN_140f37690(bool freeMemory)
{
    if (data())
    {
        uint32_t count = size;
        FixedString* items = data();
        for (uint32_t i = 0; i < count; ++i)
            FUN_141b41e60(&items[i]);
        if (freeMemory)
            FUN_141b11be0(this);
        size = 0;
    }
}
}   // namespace f4m_140f37690

// @f4 0x140f37710
namespace f4m_140f37710 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140f37710();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140f37710()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_140f37710

// @f4 0x140f37720
namespace f4m_140f37720 {
// Destroy the elements [index, index + count) of a small-buffer array.
// The high bit of the array's first word marks data stored inline at +8;
// otherwise +8 holds a pointer to the heap block.
// src: reasoned - destroys a range of elements in a small-buffer array
struct SmallBufferArray {
    uint32_t flags;
    uint32_t reserved;
    void* storage;
};

void FUN_141b41e60(void* element);

void DestroySmallArrayElements(SmallBufferArray* array, uint32_t index, uint32_t count) {
    unsigned char* data;
    if (array->flags & 0x80000000u)
        data = reinterpret_cast<unsigned char*>(&array->storage);
    else
        data = static_cast<unsigned char*>(array->storage);

    unsigned char* item = data + (size_t)index * 8;
    if (count != 0) {
        for (size_t n = count; n != 0; --n) {
            FUN_141b41e60(item);
            item += 8;
        }
    }
}
}   // namespace f4m_140f37720

// @f4 0x140f37770
namespace f4m_140f37770 {
void FUN_141b41e60(BSFixedString* item);

class BSFixedStringArray {
public:
    void FUN_140f37770(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::FUN_140f37770(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            FUN_141b41e60(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140f37770

// @f4 0x140f377c0
namespace f4m_140f377c0 {
void FUN_141b41e60(BSFixedString* item);

class BSFixedStringArray {
public:
    void FUN_140f377c0(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::FUN_140f377c0(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            FUN_141b41e60(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140f377c0

// @f4 0x140f378a0
namespace f4m_140f378a0 {
struct Object_140f378a0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint8_t inlineData[8];
        uint8_t* heapData;
    };
};

struct Source_140f378a0 {
    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Writer_140f378a0 {
    virtual void unk00(void* data) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t count) = 0;
};

bool FUN_140f378a0(Writer_140f378a0* writer, Source_140f378a0* source)
{
    uint32_t count = source->unk10;
    writer->unk20(count);
    for (uint32_t i = 0; i < count; i++)
    {
        Object_140f378a0* buffer = (Object_140f378a0*)source;
        uint8_t* data = (buffer->flags & 0x80000000) ? buffer->inlineData : buffer->heapData;
        writer->unk00(data + i * 8);
    }
    return true;
}
}   // namespace f4m_140f378a0

// @f4 0x140f37930
namespace f4m_140f37930 {
// A small array of 8-byte items (two stored inline, flagged by the capacity's high bit).
struct ItemArray_140f37930
{
    uint32_t capacity;          // 0x00
    union
    {
        uint64_t* heap;
        uint64_t local[2];
    };                          // 0x08
    uint32_t size;              // 0x18
};

// Serialization stream.
class SaveStream_140f37930
{
public:
    virtual void WriteItem(const uint64_t* item);     // 0x00
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);          // 0x20
};

// Writes the item count, then every item.
bool FUN_140f37930(SaveStream_140f37930* stream, ItemArray_140f37930* items)
{
    uint32_t count = items->size;
    stream->WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint64_t* data = (items->capacity & 0x80000000) ? items->local : items->heap;
        stream->WriteItem(&data[i]);
    }
    return true;
}
}   // namespace f4m_140f37930

// @f4 0x140f379c0
namespace f4m_140f379c0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;      // 0x00, top bit set while the elements are stored inline
    uint32_t pad04;
    union
    {
        void* heap;
        char local[N];
    };                      // 0x08

    void* Data() const { return (capacity & 0x80000000) ? (void*)&heap : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* Elements() const { return (T*)this->Data(); }
};

class BSPathingStreamWrite
{
public:
    virtual void WriteElement(const void* element);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void WriteCount(uint32_t count);
};

struct BSPathingStream
{
    template <class T> struct Trait;
};

template <>
struct BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> > >
{
    static bool Write(BSPathingStreamWrite& arStream, const BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> >& arVal);
};

// src: PC_PDB_2019 0x140f379c0
bool BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> > >::Write(BSPathingStreamWrite& arStream, const BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> >& arVal)
{
    uint32_t count = arVal.size;
    arStream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        const BSFixedString* data = (arVal.capacity & 0x80000000) ? (const BSFixedString*)&arVal.heap : (const BSFixedString*)arVal.heap;
        arStream.WriteElement(&data[i]);
    }
    return true;
}
}   // namespace f4m_140f379c0

// @f4 0x140f37a50
namespace f4m_140f37a50 {
// addr: 0x140f37a50
// src: public symbol name, PC_PDB_2019 0x140f37a50

class BSFixedString_140f37a50
{
public:
    void* data;
};

class BSPathingStream_140f37a50
{
public:
    virtual bool Write(const BSFixedString_140f37a50& arVal);
    virtual void F1();
    virtual void F2();
    virtual void F3();
    virtual bool WriteCount(unsigned int auiCount);
};

class SmallArray_140f37a50
{
public:
    unsigned int uiCapacity;
    union
    {
        BSFixedString_140f37a50* pHeap;
        char local[32];
    };
    unsigned int uiSize;
};

bool FUN_140f37a50(BSPathingStream_140f37a50& arStream, const SmallArray_140f37a50& arVal)
{
    unsigned int uiCount = arVal.uiSize;
    arStream.WriteCount(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        BSFixedString_140f37a50* pData = (arVal.uiCapacity & 0x80000000) ? (BSFixedString_140f37a50*)arVal.local : arVal.pHeap;
        arStream.Write(pData[i]);
    }
    return true;
}
}   // namespace f4m_140f37a50

// @f4 0x140f37ae0
namespace f4m_140f37ae0 {
// src: reasoned name unknown; kept as the placeholder.
// Hands every element of a small array to a visitor, after telling it how many there are.

class Visitor140f37ae0
{
public:
    virtual void Visit(void* element);
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void Begin(uint32_t count);
};

// A small array of 8-byte elements: stored inline while the high bit of the first word is set.
struct SmallArray140f37ae0
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t* heapData;
    uint8_t unk10[0x30 - 0x10];
    uint32_t size;

    uint64_t* Data() { return (flags & 0x80000000) ? (uint64_t*)&heapData : heapData; }
};

bool FUN_140f37ae0(Visitor140f37ae0* visitor, SmallArray140f37ae0* array)
{
    uint32_t count = array->size;
    visitor->Begin(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint64_t* data = (array->flags & 0x80000000) ? (uint64_t*)&array->heapData : array->heapData;
        visitor->Visit(&data[i]);
    }
    return true;
}
}   // namespace f4m_140f37ae0

// @f4 0x140f37bd0
namespace f4m_140f37bd0 {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementHandlerAgent {
public:
    virtual void Handle() = 0;
};

class __declspec(novtable) HandlerAgentBase_FUN_1424e8480
    : public MovementAgent, public IMovementHandlerAgent {
public:
    HandlerAgentBase_FUN_1424e8480() throw();
};

struct Position {
    float x;
    float y;
    float z;
    Position() {}
    Position(const float& a, const float& b, const float& c) : x(a), y(b), z(c) {}
    void Set(const float& a, const float& b, const float& c) { x = a; y = b; z = c; }
};

struct BSSpinLock_FUN_141b10910 : BSSpinLock {
    BSSpinLock_FUN_141b10910() throw();
};

#pragma pack(push, 4)
struct ZeroBlock_140f37bd0 {
    ZeroBlock_140f37bd0() throw() : a(0), b(0), c(0) {}
    uint64_t a;
    uint32_t b;
    uint64_t c;
};
#pragma pack(pop)

extern const float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;

class MovementHandlerAgentDirectControl : public HandlerAgentBase_FUN_1424e8480 { // src: named vtables
public:
    MovementHandlerAgentDirectControl();
    virtual void Update();
    virtual void Handle();

private:
    Position first;                     // 0x20
    uint32_t firstTag;                  // 0x2c
    Position second;                    // 0x30
    ZeroBlock_140f37bd0 zeros;          // 0x3c
    BSSpinLock_FUN_141b10910 lock;                    // 0x50
    Position third;                     // 0x58
    uint32_t thirdTag;                  // 0x64
    Position fourth;                    // 0x68
};

MovementHandlerAgentDirectControl::MovementHandlerAgentDirectControl()
    : first(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8), firstTag(0),
      second(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8)
{
    third.Set(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
    thirdTag = 0;
    fourth.Set(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
}
}   // namespace f4m_140f37bd0

// @f4 0x140f37d00
namespace f4m_140f37d00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void FUN_140f37d00(UnkObject* self, void* value) {
    self->unk48 = value;
}
}   // namespace f4m_140f37d00

// @f4 0x140f37d10
namespace f4m_140f37d10 {
struct Obj {
    char m_pad_0x0[0x48];
    void* m_value;
};

void FUN_140f37d10(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_140f37d10

// @f4 0x140f37d30
namespace f4m_140f37d30 {
struct Object;
class Type1_10;

struct Member20_Object
{
	char data[0xc];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	char pad18[0x8];
	Member20_Object k20;
	float f2c;
	Member30_Object k30;
};

class Type1_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual float V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(void*);
	virtual void V9(void*);
};

float FUN_1424cbbc0(Type1_10*, float);

void FUN_140f37d30(Object* apThis)
{
	apThis->p10->V9(&apThis->k20);
	float r1 = apThis->p10->V5();
	float r2 = FUN_1424cbbc0(apThis->p10, r1);
	Type1_10* v0 = apThis->p10;
	apThis->f2c = r2;
	v0->V8(&apThis->k30);
}
}   // namespace f4m_140f37d30

// @f4 0x140f37d80
namespace f4m_140f37d80 {
extern int DAT_145ad39d8;
extern unsigned char DAT_145ad39d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be5190();

void* FUN_140f37d80()
{
    if ((DAT_145ad39d8 & 1) == 0)
    {
        DAT_145ad39d8 = DAT_145ad39d8 | 1;
        FUN_141b41d40(DAT_145ad39d0, "Direct Control");
        FUN_142936bcc(FUN_142be5190);
    }
    return DAT_145ad39d0;
}
}   // namespace f4m_140f37d80

// @f4 0x140f37de0
namespace f4m_140f37de0 {
extern int DAT_145ad39d8;
extern unsigned char DAT_145ad39d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be5190();

void* FUN_140f37de0()
{
    if ((DAT_145ad39d8 & 1) == 0)
    {
        DAT_145ad39d8 = DAT_145ad39d8 | 1;
        FUN_141b41d40(DAT_145ad39d0, "Direct Control");
        FUN_142936bcc(FUN_142be5190);
    }
    return DAT_145ad39d0;
}
}   // namespace f4m_140f37de0

// @f4 0x140f37e40
namespace f4m_140f37e40 {
uint8_t FUN_140f37e40()
{
    return 0x84;
}
}   // namespace f4m_140f37e40

// @f4 0x140f37e50
namespace f4m_140f37e50 {
uint8_t FUN_140f37e50()
{
    return 0x84;
}
}   // namespace f4m_140f37e50
